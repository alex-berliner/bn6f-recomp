/*
 * text/chatbox_actions.c
 * Text script commands that act on the game: jumps, speed, colour, mugshot, items, sounds, shops and mail.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── chatbox_F0_jump ── */
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);
RngStep advance_rng_GetRNG(void);
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);

/* chatbox_F0_jump: 08041ADC-08041BA4 THUMB, bn6f chatbox.s:4406 */

enum {
    CHAT_NO_SCRIPT = 0xFF, /* empty script slot */

    SUBCOMMAND_JUMP = 0,       /* jump to the script named in the command */
    SUBCOMMAND_JUMP_SAVED = 1, /* jump to the saved script */
    SUBCOMMAND_SAVE = 2,       /* save the script named in the command */

    TARGET_BYTE = 2,          /* position of the script ID in the command */
    TARGET_COMMAND_BYTES = 3, /* length of a command that names a script */
    SAVED_COMMAND_BYTES = 2,  /* length of the jump-to-saved command */

    /* Random jump: the subcommand byte holds the weight count and a flag bit. */
    WEIGHT_COUNT_MASK = 0x3F,
    FLAG_SLOT_SHIFT = 7,
    FIRST_WEIGHT = 2,   /* position of the first weight byte */
    ROLL_DRAW_MASK = 3, /* frame bits that vary the number of RNG draws */
    MIN_ROLL_DRAWS = 2,
    ROLL_MASK = 0x3FF
};

/* What the jump leaves for the text interpreter. */
typedef struct {
    u32 lookup_offset;      /* saved-script field offset, or the length of a random command's weight list */
    u32 running_weight;     /* weight sum at the chosen entry of a random jump */
    const void *next_entry; /* where the script continues */
    u32 flag_slot;          /* 1 when EVENT_1709 shifts the weights of a random jump */
    u32 chosen_entry;       /* position picked by a random jump */
} ChatboxJump;

/* Starts the named script. An empty ID just skips the command at `command`. */
static ChatboxJump dispatch_script_id(const u8 *command, Chatbox *chat, u32 script_id, ChatboxJump jump) {
    if (script_id == CHAT_NO_SCRIPT) {
        jump.next_entry = command + TARGET_COMMAND_BYTES;
    } else {
        u32 config_detail;
        jump.next_entry = chatbox_config(chat, script_id, &config_detail);
    }
    return jump;
}

static ChatboxJump chatbox_F0_jump_body(u8 *script, Chatbox *chat, u32 lookup_offset, u32 running_weight, u32 flag_slot,
                                        u32 chosen_entry) {
    u32 type = script[1];
    ChatboxJump jump = {lookup_offset, running_weight, script, flag_slot, chosen_entry};

    if (type == SUBCOMMAND_SAVE) {
        /* Store the script ID as pending (unless empty), then skip the command. */
        u32 script_id = script[TARGET_BYTE];
        if (script_id != CHAT_NO_SCRIPT) {
            chat->SavedScriptIdx = script_id;
            jump.lookup_offset = offsetof(Chatbox, SavedScriptIdx);
        }
        jump.next_entry = script + TARGET_COMMAND_BYTES;
        return jump;
    }

    if (type == SUBCOMMAND_JUMP_SAVED) {
        /* Run the pending script, or skip the command if none is pending. */
        u32 script_id = chat->SavedScriptIdx;
        jump.lookup_offset = offsetof(Chatbox, SavedScriptIdx);
        if (script_id == CHAT_NO_SCRIPT) {
            jump.next_entry = script + SAVED_COMMAND_BYTES;
        } else {
            u32 config_detail;
            jump.next_entry = chatbox_config(chat, script_id, &config_detail);
        }
        return jump;
    }

    if (type == SUBCOMMAND_JUMP) {
        return dispatch_script_id(script, chat, script[TARGET_BYTE], jump);
    }

    /* Other types: choose one of the following entries by a weighted random roll. */

    /* Roll a 10-bit random value, drawn a frame-dependent number of times. */
    u32 frame = *eToolkit.CurFramePtr;
    u32 roll_count = (frame & ROLL_DRAW_MASK) + MIN_ROLL_DRAWS;
    u32 roll = 0;
    for (u32 i = 0; i < roll_count; i++) {
        roll = advance_rng_GetRNG().result;
    }
    roll &= ROLL_MASK;

    /* The top bit of the type byte is used only if EVENT_1709 is set. */
    EventFlagByte flag = story_flag_test_from_immediate(EVENT_1709 >> 8, EVENT_1709 & 0xFF);
    u32 slot = (flag.value & flag.mask) != 0 ? type >> FLAG_SLOT_SHIFT : 0;

    u32 last_weight = (type & WEIGHT_COUNT_MASK) + FIRST_WEIGHT;
    u32 first_weight = slot + FIRST_WEIGHT;

    /* Total weight: sum of the bytes from the last one down to the first (read at least once). */
    u32 total = 0;
    u32 k = last_weight;
    do {
        total += script[k];
        k--;
    } while (k >= first_weight);

    u32 remainder = bios_divide(roll, total).remainder;

    /* Walk forward; take the first entry whose running weight exceeds the remainder.
     * If none does, fall back to the first weight position. */
    u32 running = 0;
    u32 entry = first_weight;
    do {
        running += script[entry];
        if (running > remainder) {
            break;
        }
        entry++;
    } while (entry <= last_weight);
    if (running <= remainder) {
        entry = FIRST_WEIGHT;
    }

    u32 skip = (type & WEIGHT_COUNT_MASK) + 1; /* subcommand byte and weights */
    u8 *list = &script[skip];
    u32 script_id = list[entry];

    jump.lookup_offset = skip;
    jump.running_weight = running;
    jump.flag_slot = slot;
    jump.chosen_entry = entry;
    return dispatch_script_id(list + skip - 1, chat, script_id, jump);
}

/* chatbox_F0_jump: inputs r4 r5 r10, outputs r0 r2 r3 r4 r6 r7 */
Next chatbox_F0_jump(void) {
    ChatboxJump out = chatbox_F0_jump_body(G(u8, R4), G(Chatbox, R5), R2, R3, R6, R7);
    R0 = 1;
    R2 = out.lookup_offset;
    R3 = out.running_weight;
    R4 = (u32)(uintptr_t)out.next_entry;
    R6 = out.flag_slot;
    R7 = out.chosen_entry;
    RETURN_TO_CALLER();
}

/* ── chatbox_F1_textspeed ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);

enum {
    TEXT_SPEED_COMMAND_SIZE = 3 /* bytes of the 0xF1 script command */
};

/* The chatbox's per-character text speed counter, layout as this function uses it */
typedef struct {
    u8 pad_000[0x1F3];
    u8 TextSpeedCounter;
} ChatboxTextSpeedRecord;

/* Applies the text speed from a script command (its speed byte) to the chatbox.
 * The counter gets speed+1, and speed 0 forces it to 1 and selects the instant-print flag.
 * Otherwise the 0x0800 flag is set. Stores the chatbox flag word that results in flags_word
 * and returns the script pointer advanced past the command. */
static u32 chatbox_apply_text_speed(Rec_chatbox_apply_text_speed_script *script, Chatbox *chatbox, u32 *flags_word) {
    ChatboxTextSpeedRecord *speed_record = (ChatboxTextSpeedRecord *)chatbox;
    u8 text_speed = script->unk_02;
    chatbox->TextScriptPrintSpeed = text_speed;

    speed_record->TextSpeedCounter = text_speed + 1;
    if (text_speed == 0) {
        /* Speed 0 is the instant setting: the counter is forced to 1 */
        speed_record->TextSpeedCounter = 1;
        *flags_word = chatbox_set_flags(FLAGS_3E_UNK_0040, chatbox);
    } else {
        *flags_word = chatbox_set_flags(FLAGS_3E_UNK_0800, chatbox);
    }
    return (uintptr_t)script + TEXT_SPEED_COMMAND_SIZE;
}

/* chatbox_F1_textspeed(r4 = script, r5 = chatbox) -> r0 = 1, r2 = 0x1F3, r4 = script + 3 */
Next chatbox_F1_textspeed(void) {
    u32 flags_word;
    R4 = chatbox_apply_text_speed(G(Rec_chatbox_apply_text_speed_script, R4), G(Chatbox, R5), &flags_word);
    /* The original loads the counter offset into r2 on every path and leaves it there */
    R2 = 0x1F3;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_F2_clearmsgbox ── */
/* Chatbox text-script opcode F2 ("clear message box"): abandon the message
 * currently being printed, reset the chatbox's print state, and resume the
 * text script at the opcode that follows this one. */

void chatbox_or_eFlags2009F38(u32 bits);
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
void chatbox_clear_flags(u32 bits, Chatbox *chatbox);
void chatbox_clear_buffers(Chatbox *chatbox);

enum {
    CLEAR_MSGBOX_EVENT_FLAGS = 0x200, /* bits raised in eFlags2009F38 when a message is cleared */
    DEFAULT_PRINT_DELAY = 4           /* print delay a fresh message starts with */
};

/* What the F2 handler hands back to its caller. */
typedef struct {
    u32 result;       /* always 1 (opcode handled) */
    u32 field_offset; /* last chatbox field offset read from the offset table */
    u32 script_ptr;   /* text-script pointer advanced past the opcode */
} ClearMsgboxResult;

/* script_ptr: current text-script pointer (at the opcode);
 * chatbox:    the chatbox object. */
static ClearMsgboxResult clear_msgbox(u32 script_ptr, Chatbox *chatbox) {
    ClearMsgboxResult out;

    /* Raise the message-cleared event flags. */
    chatbox_or_eFlags2009F38(CLEAR_MSGBOX_EVENT_FLAGS);

    /* If a print speed is configured, mirror that in the 3E flag word:
     * set bit 0, clear bit 6. */
    if (chatbox->TextScriptPrintSpeed != 0) {
        chatbox_set_flags(FLAGS_3E_UNK_0001, chatbox);
        chatbox_clear_flags(FLAGS_3E_UNK_0040, chatbox);
    }

    /* Stop the "text finished" / "waiting for input" 3E flags. */
    chatbox_clear_flags(FLAGS_3E_UNK_0400 | FLAGS_3E_UNK_0800, chatbox);

    /* Step the interpreter past this opcode and reset the print state. */
    script_ptr += 1;
    chatbox->CurrTextScriptPtr = script_ptr;

    chatbox->CommandState = 0;
    *(u32 *)&chatbox->TextScriptTimer = 0; /* word store: wider than the timer member */
    chatbox->ChoicesPageTag = 0;
    chatbox->CurrLine = 0;
    chatbox->BoxIconAnimIdx = 0;
    chatbox->DroppedName = 0;
    *(u32 *)&chatbox->ChoiceSlotCount = 0; /* word store: wider than the count member */
    chatbox->PrintDelay = DEFAULT_PRINT_DELAY;
    chatbox->JumpTableOffset_11 = 1;
    chatbox->ScriptYieldFlag = 1;

    /* Carry the current character index over to Unk_94, then have the
     * shared buffer routine reset and clear the print buffers. */
    chatbox->Unk_94 = chatbox->TextScriptCharIdx;
    chatbox_clear_buffers(chatbox);

    /* Zero the two halfword scratch fields named by the offset table. */
    const Rec_off_8041C48 *field_table = &off_8041C48;
    u8 *chatbox_bytes = (u8 *)chatbox;
    *(u16 *)&chatbox_bytes[field_table->unk_00] = 0;
    u32 last_offset = field_table->unk_04;
    *(u16 *)&chatbox_bytes[last_offset] = 0;

    out.result = 1;
    out.field_offset = last_offset;
    out.script_ptr = script_ptr;
    return out;
}

/* r3 and r5 are left untouched. */
Next chatbox_F2_clearmsgbox(void) {
    ClearMsgboxResult out = clear_msgbox(R4, G(Chatbox, R5));
    R0 = out.result;
    R2 = out.field_offset;
    R4 = out.script_ptr;
    RETURN_TO_CALLER();
}

/* ── chatbox_F3_control ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void chatbox_or_eFlags2009F38(u32 bits);
/* generated wrapper: chatbox_set_eFlags2009F38 calls its typed function chatbox_or_eFlags2009F38 directly (C values, no guest registers) */
static inline void call_chatbox_set_eFlags2009F38_chatbox_F3_control(u32 bits) {
    chatbox_or_eFlags2009F38(bits);
}

u32 clear_eflags_bits(u32 mask);
/* generated wrapper: chatbox_clear_eFlags2009F38 calls its typed function clear_eflags_bits directly (C values, no guest registers) */
static inline void call_chatbox_clear_eFlags2009F38_chatbox_F3_control(u32 mask) {
    clear_eflags_bits(mask);
}

/* chatbox_F3_control: 08041C54-08041C84 THUMB, bn6f chatbox.s:4624 */

enum {
    CHATBOX_OP_SET_DEFAULT_FLAG = 0,
    CHATBOX_OP_CLEAR_DEFAULT_FLAG = 1,
    CHATBOX_DEFAULT_FLAG = 0x40,
    CHATBOX_F3_DEFAULT_SIZE = 2,
    CHATBOX_F3_EXPLICIT_SIZE = 3
};

/* Apply the chatbox control command and return its length in script bytes. */
static u32 chatbox_F3_step(const u8 *script) {
    u8 opcode = script[1];

    if (opcode == CHATBOX_OP_SET_DEFAULT_FLAG) {
        call_chatbox_set_eFlags2009F38_chatbox_F3_control(CHATBOX_DEFAULT_FLAG);
        return CHATBOX_F3_DEFAULT_SIZE;
    }

    if (opcode == CHATBOX_OP_CLEAR_DEFAULT_FLAG) {
        call_chatbox_clear_eFlags2009F38_chatbox_F3_control(CHATBOX_DEFAULT_FLAG);
        return CHATBOX_F3_DEFAULT_SIZE;
    }

    /* Extended commands supply their own flag bits. */
    u8 bits = script[CHATBOX_F3_DEFAULT_SIZE];
    call_chatbox_set_eFlags2009F38_chatbox_F3_control(bits);
    return CHATBOX_F3_EXPLICIT_SIZE;
}

/* chatbox_F3_control: r4 = script position -> r4 advanced, r0 = 1 */
Next chatbox_F3_control(void) {
    R4 += chatbox_F3_step(G(u8, R4));
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_F4_unk ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r2, r4, r5, r6, r7, r10;
} call_chatbox_8041DF4_result;
/* register form: generated wrapper: chatbox_8041DF4 has no typed C interface yet */
static inline call_chatbox_8041DF4_result call_chatbox_8041DF4(u32 r0, u32 r2, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(chatbox_8041DF4);
    return (call_chatbox_8041DF4_result){R0, R2, R4, R5, R6, R7, R10};
}

typedef struct {
    u32 r2, r3;
    Rec_PlaySoundEffect_result_chatbox_F4_unk_r4 *r4;
    Chatbox *r5;
    u32 r6, r7, r10;
} call_PlaySoundEffect_result_chatbox_F4_unk;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_chatbox_F4_unk call_PlaySoundEffect_chatbox_F4_unk(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_chatbox_F4_unk){
        R2, R3, G(Rec_PlaySoundEffect_result_chatbox_F4_unk_r4, R4), G(Chatbox, R5), R6, R7, R10};
}

/* register form: generated wrapper: GiveItem has no typed C interface yet */
static inline void call_GiveItem_chatbox_F4_unk(u32 r0, u32 r1, u32 r5, u32 r7, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(GiveItem);
}

typedef struct {
    u32 r2, r3, r6, r7;
} call_TakeItem_result_chatbox_F4_unk;
/* register form: generated wrapper: TakeItem has no typed C interface yet */
static inline call_TakeItem_result_chatbox_F4_unk call_TakeItem_chatbox_F4_unk(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TakeItem);
    return (call_TakeItem_result_chatbox_F4_unk){R2, R3, R6, R7};
}

/* register form: generated wrapper: keyItems_RemoveFromInventoryAndGive_803CDF8 has no typed C interface yet */
static inline void call_keyItems_RemoveFromInventoryAndGive_803CDF8_chatbox_F4_unk(u32 r0, u32 r1, u32 r5, u32 r7) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(keyItems_RemoveFromInventoryAndGive_803CDF8);
}

/* Item ID byte meaning "use the number the script computed in ParamC". */
#define ITEM_FROM_PARAM_C 0xFF
/* ParamC value that maps to a displayed text parameter of 1 is this one. */
#define PARAM_C_TEXT_BASE 0x72

enum {
    ITEM_COMMAND_TAKE = 1,
    ITEM_COMMAND_GIVE_KEY_ITEM = 2,
    /* any other value gives a regular item */
};

typedef struct {
    u32 result; /* 1 when the item command ran, else what chatbox_8041DF4 returned */
    u32 script; /* script position */
    u32 chatbox;
} ItemCommandState;

/* register form: chatbox_8041DF4 runs on top of this command's saved return
 * address and may pop it to return to the interpreter itself, so the frame has
 * to be on the guest stack and SP tells whether it did.
 * Returns true if the callee already ended the command. */
static bool resolve_item_command(u32 *command, u32 *r2, u32 *script, u32 *chatbox) {
    u32 entry_sp = SP;
    SP = entry_sp - 4;
    ST32(entry_sp - 4, LR);

    call_chatbox_8041DF4_result resolved = call_chatbox_8041DF4(*command, *r2, *script, *chatbox);

    bool command_ended = (SP == entry_sp);
    SP = entry_sp;

    *command = resolved.r0;
    *r2 = resolved.r2;
    *script = resolved.r4;
    *chatbox = resolved.r5;
    return command_ended;
}

/* Chatbox script command F4: give or take an item.
 * Command layout: [F4] [sub-command] [item] [quantity/code]. */
static ItemCommandState chatbox_item_command(u32 script, u32 chatbox, u32 r2, u32 r9, u32 r11, u32 r12) {
    u32 command = LD8(script + 1);

    /* Sub-commands 0x10-0x1F are first resolved by chatbox_8041DF4. */
    if ((command & 0xF0) == 0x10) {
        if (resolve_item_command(&command, &r2, &script, &chatbox)) {
            ItemCommandState ended = {command, script, chatbox};
            return ended;
        }
    }

    if (command == ITEM_COMMAND_TAKE) {
        call_TakeItem_chatbox_F4_unk(LD8(script + 2), LD8(script + 3));
    } else if (command == ITEM_COMMAND_GIVE_KEY_ITEM) {
        call_PlaySoundEffect_result_chatbox_F4_unk sound = call_PlaySoundEffect_chatbox_F4_unk(SOUND_UNK_73, r2);
        call_keyItems_RemoveFromInventoryAndGive_803CDF8_chatbox_F4_unk(sound.r4->unk_02, sound.r4->unk_03,
                                                                        (uintptr_t)sound.r5, sound.r7);
    } else {
        call_PlaySoundEffect_result_chatbox_F4_unk sound = call_PlaySoundEffect_chatbox_F4_unk(SOUND_UNK_73, r2);
        u32 item = sound.r4->unk_02;

        if (item == ITEM_FROM_PARAM_C) {
            item = sound.r5->TextParam3;
            sound.r5->TextParam1 = item - PARAM_C_TEXT_BASE + 1;
        }
        call_GiveItem_chatbox_F4_unk(item, sound.r4->unk_03, (uintptr_t)sound.r5, sound.r7, r9, r11, r12);
    }

    /* The script pointer and chatbox are kept across the item calls. */
    ItemCommandState next = {1, script + 4, chatbox};
    return next;
}

Next chatbox_F4_unk(void) {
    ItemCommandState next = chatbox_item_command(R4, R5, R2, R9, R11, R12);
    R0 = next.result;
    R4 = next.script;
    R5 = next.chatbox;
    RETURN_TO_CALLER();
}

/* ── chatbox_F5_mugshot ── */
/* register form: calls chatbox_maskFlags_3e outside this file, which has no typed C interface yet */
static bool chatbox_flag_3e_is_set(u32 mask) {
    R0 = mask;
    GUEST_CALL(chatbox_maskFlags_3e);
    return !ZERO_FLAG(); /* Z=0 when (flags & mask) != 0, i.e. the flag is set */
}

/* register form: calls chatbox_setflags_3e outside this file, which has no typed C interface yet */
static void chatbox_flag_3e_set(u32 mask) {
    R0 = mask;
    GUEST_CALL(chatbox_setflags_3e);
}

/* register form: calls chatbox_clearFlags_3e outside this file, which has no typed C interface yet */
static void chatbox_flag_3e_clear(u32 mask) {
    R0 = mask;
    GUEST_CALL(chatbox_clearFlags_3e);
}

/* register form: calls chatbox_loadMugshotPortrait_8040B3A outside this file, which has no typed C interface yet.
   After the call, R1/R2/R3/R7 hold the callee's output values; the adapter does not
   rewrite them. */
static void mugshot_refresh(u32 mugshot_id, u32 flag) {
    R0 = mugshot_id;
    R1 = flag;
    GUEST_CALL(chatbox_loadMugshotPortrait_8040B3A);
}

/* Process one chatbox F5 (mugshot) command.
 * cmd points at the 3-byte command record, chatbox is the chatbox struct base.
 * Returns the advanced command pointer.
 * On the subcmd==3 and subcmd==4 paths the original explicitly leaves a register
 * (r1 or r2) that is not produced by any callee; those are written here in
 * register form because the thin adapter cannot branch to decide which output
 * to write on the non-GUEST_CALL paths (on the default path the GUEST_CALL in
 * mugshot_refresh already populates r1/r2/r3/r7 and must not be overwritten). */
static u32 chatbox_process_mugshot(Rec_chatbox_process_mugshot_cmd *cmd, u32 chatbox) {
    u8 subcmd = LD8((u32)(uintptr_t)cmd + 1);

    if (subcmd == 1) {
        /* Deactivate mugshot */
        chatbox_flag_3e_clear(FLAGS_3E_MUGSHOT_ACTIVE);
        return (u32)(uintptr_t)cmd + 2;
    }
    if (subcmd == 2) {
        /* Set palette index directly */
        ST8(chatbox + oChatbox_MugshotPaletteIdx, LD8((u32)(uintptr_t)cmd + 2));
        return (u32)(uintptr_t)cmd + 3;
    }
    if (subcmd == 3) {
        /* Set face/eye override bytes at 0x1F0 and 0x1F1 */
        u8 val = LD8((u32)(uintptr_t)cmd + 2);
        ST8(chatbox + 0x1F0, val);
        ST8(chatbox + 0x1F1, val);
        /* register form: r1 = 0x1f1 is a computed output of this path
           (ldr r1, off_8041DB8 in the original); the adapter must not
           unconditionally write r1 because on the default path r1 comes
           from the callee GUEST_CALL and must not be clobbered. */
        R1 = 0x1F1;
        return (u32)(uintptr_t)cmd + 3;
    }
    if (subcmd == 4) {
        /* Set mugshot ID as a 32-bit value at offset 0x90 */
        ST32(chatbox + 0x90, (u32)LD8((u32)(uintptr_t)cmd + 2));
        /* register form: r2 = 0x90 is a computed output of this path
           (mov r2, #0x90 in the original); same rationale as r1 above. */
        R2 = 0x90;
        return (u32)(uintptr_t)cmd + 3;
    }

    /* Default: activate and fully configure the mugshot */
    if (!chatbox_flag_3e_is_set(FLAGS_3E_MUGSHOT_ACTIVE)) {
        chatbox_flag_3e_set(FLAGS_3E_MUGSHOT_ACTIVE);
        chatbox_flag_3e_set(FLAGS_3E_UNK_0004);
        if (!chatbox_flag_3e_is_set(0x1000)) {
            ST32(chatbox + oChatbox_MugshotColorFilter_40, 0x18C6);
        }
    }

    u8 mugshot_id = LD8((u32)(uintptr_t)cmd + 2);

    /* Look up palette index in (id, palette) table terminated by 0xFF */
    u8 palette_idx = 0;
    {
        u32 tbl = A_byte_8044244;
        u8 entry;
        while ((entry = LD8(tbl)) != 0xFF) {
            if (entry == mugshot_id) {
                palette_idx = LD8(tbl + 1);
                break;
            }
            tbl += 2;
        }
    }
    ST8(chatbox + oChatbox_MugshotPaletteIdx, palette_idx);

    /* Display-state byte: keep 3 from field 0x1F0, otherwise 0 */
    u8 unk_1f0 = LD8(chatbox + 0x1F0);
    u8 extra_byte = (unk_1f0 == 3) ? unk_1f0 : 0;
    u8 flag_byte = 1;

    /* Look up display data in second (id, value) table terminated by 0xFF */
    {
        u32 tbl = A_byte_8044260;
        u8 entry;
        while ((entry = LD8(tbl)) != 0xFF) {
            if (entry == mugshot_id) {
                extra_byte = LD8(tbl + 1);
                flag_byte = 0;
                break;
            }
            tbl += 2;
        }
    }

    ST8(chatbox + oChatbox_ScriptTokenParam, flag_byte);
    ST8(chatbox + oChatbox_ChoiceNumOptions, extra_byte);
    ST8(chatbox + 0x98, extra_byte);
    ST8(chatbox + oChatbox_PageLoadReset, 0xFF);

    /* Trigger mugshot graphic refresh; callee sets R1/R2/R3/R7 as side effects */
    mugshot_refresh(mugshot_id, flag_byte);

    return (u32)(uintptr_t)cmd + 3;
}

/* chatbox_F5_mugshot(r4 = cmd, r5 = chatbox) -> r0=1, nz/c/v from final ADDS+MOV */
Next chatbox_F5_mugshot(void) {
    u32 old_r4 = R4;
    R4 = chatbox_process_mugshot(G(Rec_chatbox_process_mugshot_cmd, R4), R5);
    R0 = 1;
    SET_FLAGS_ADD(old_r4, R4 - old_r4);
    RETURN_TO_CALLER();
}

/* ── chatbox_F6_textcolor ── */
CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);

enum { TEXT_PALETTE_BYTES = 0x20 };

typedef struct {
    u32 next_command;
    CopyByEightWordsResult copy;
} ChatboxTextColorResult;

/* Script command: copy one text palette into the chatbox tile row scratch buffer.
 * A zero source flag (command byte +1) picks a row of the chatbox text palettes by the index
 * (command byte +2); otherwise the source address comes from the chatbox's text parameters,
 * at the same index. Returns the address of the next script command and the copy's result. */
static ChatboxTextColorResult chatbox_textcolor_copy(const Rec_chatbox_textcolor_copy_entry *entry,
                                                     const Chatbox *chatbox, u32 saved_word) {
    ChatboxTextColorResult result;
    u32 palette_index = entry->unk_02;
    u32 source;

    if (entry->unk_01 == 0) {
        source = A_chatboxTextPalettes_86B7AA0 + (palette_index << 5);
    } else {
        source = (&chatbox->TextParam1)[palette_index];
    }

    result.copy =
        copy_by_eight_words_CopyByEightWords(source, A_chatboxTileRowScratchBuf, TEXT_PALETTE_BYTES, saved_word);
    result.next_command = (uintptr_t)(entry + 1);
    return result;
}

/* chatbox_F6_textcolor(r4 = script command, r5 = chatbox) -> r0 = 1, r4 = next command;
 * r2 as the copy leaves it, r3 unchanged */
Next chatbox_F6_textcolor(void) {
    ChatboxTextColorResult r = chatbox_textcolor_copy(G(Rec_chatbox_textcolor_copy_entry, R4), G(Chatbox, R5), R3);
    R0 = 1;
    R2 = r.copy.size;
    R4 = r.next_command;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041DF4 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 give_chips_for_flagged_ids(u32 give_status);
GiveChipsResult give_chips_keeping_status(u32 chipIdx, u32 codeLetter, u32 count, u32 priorStatus);
struct TakeChipsResult take_chips(u32 chip_idx, u32 chip_code, u32 amount);
u32 set_chip_quantity(u32 chipIndex, u32 chipCode, u32 quantity);

/* Chatbox script command: sub-commands 0x10..0x12 change the player's chips.
 * Command layout: [0] opcode, [1] sub-command, [2..3] chip id (little endian),
 * [4] chip code, [5] quantity. */
enum {
    CHIP_CMD_GIVE = 0x10,
    CHIP_CMD_TAKE = 0x11,
    CHIP_CMD_SET_QUANTITY = 0x12,
};

/* Bytes the script advances by. */
enum {
    CHIP_CMD_LENGTH = 6,
    OTHER_CMD_LENGTH = 2,
};

/* Script values meaning "use the chatbox's parameter instead". */
#define CHIP_ID_FROM_PARAM   0xFFFF
#define CHIP_CODE_FROM_PARAM 0xFF

typedef struct {
    u32 chip_count;  /* count value the chip routine hands back */
    u32 next_script; /* address of the following script command */
} ChipCommandResult;

/* Read the unaligned 16-bit chip id stored in the command. */
static u32 read_script_chip_id(Rec_read_script_chip_id_script *script) {
    u32 low = script->unk_02;
    u32 high = script->unk_03;
    return low | (high << 8);
}

/* Run one chip command and return the script position just past it. */
static ChipCommandResult run_chip_command(u32 command, u32 sound_param, u32 pack_status,
                                          Rec_read_script_chip_id_script *script, Chatbox *chatbox) {
    ChipCommandResult result;

    switch (command) {
    case CHIP_CMD_GIVE: {
        play_sound_effect(SOUND_UNK_73, sound_param);

        u32 chip_id = read_script_chip_id(script);
        if (chip_id == CHIP_ID_FROM_PARAM) {
            chip_id = chatbox->TextParam3;
        }

        u32 code = script->unk_04;
        if (code == CHIP_CODE_FROM_PARAM) {
            code = chatbox->TextParam4;
        }

        u32 quantity = script->unk_05;
        result.chip_count = give_chips_keeping_status(chip_id, code, quantity, pack_status).countField;
        result.next_script = (uintptr_t)script + CHIP_CMD_LENGTH;
        break;
    }
    case CHIP_CMD_TAKE: {
        u32 chip_id = read_script_chip_id(script);
        u32 code = script->unk_04;
        u32 quantity = script->unk_05;
        result.chip_count = take_chips(chip_id, code, quantity).amount;
        result.next_script = (uintptr_t)script + CHIP_CMD_LENGTH;
        break;
    }
    case CHIP_CMD_SET_QUANTITY: {
        play_sound_effect(SOUND_UNK_73, sound_param);

        u32 chip_id = read_script_chip_id(script);
        u32 code = script->unk_04;
        u32 quantity = script->unk_05;
        result.chip_count = set_chip_quantity(chip_id, code, quantity);
        result.next_script = (uintptr_t)script + CHIP_CMD_LENGTH;
        break;
    }
    default: {
        /* Any other sub-command is only two bytes long. */
        play_sound_effect(SOUND_UNK_73, sound_param);
        result.chip_count = give_chips_for_flagged_ids(pack_status);
        result.next_script = (uintptr_t)script + OTHER_CMD_LENGTH;
        break;
    }
    }
    return result;
}

/* chatbox_8041DF4(r0 = sub-command, r2, r4 = script pointer, r5 = chatbox)
 * -> r0 = 1, r4 = next script command */
/* register form: the return address is not in LR on entry. The script dispatcher
 * pushed it on the stack, and this handler must pop it (SP + 4) and return there. */
Next chatbox_8041DF4(void) {
    u32 chatbox = R5, saved_r6 = R6, saved_r7 = R7;
    ChipCommandResult result = run_chip_command(R0, R2, R3, G(Rec_read_script_chip_id_script, R4), G(Chatbox, R5));
    R2 = result.chip_count;
    R4 = result.next_script;
    R5 = chatbox;
    R6 = saved_r6;
    R7 = saved_r7;
    R0 = 1;
    LR = LD32(SP);
    SP += 4;
    RETURN_TO_CALLER();
}

/* ── chatbox_F8_playeranimation ── */
/* layout as this function uses it: the script command that selects a player-animation handler */
typedef struct {
    u8 unk_00;
    u8 Subcommand;
} PlayerAnimationScript;

enum {
    PLAYER_ANIM_LOCK = 0,
    PLAYER_ANIM_FIXED = 1,
    PLAYER_ANIM_UNLOCK = 2,
    PLAYER_ANIM_WAIT_STEP = 3,
    PLAYER_ANIM_SYNC_TEXT_STATE = 4,
    PLAYER_ANIM_FIXED_ALT = 5,
    PLAYER_ANIM_SYNC_TEXT_STATE_ALT = 6,
};

typedef struct {
    u32 status;        /* what the handler reports to the script interpreter */
    u32 anim_value;    /* saved player state or animation index, when the handler produces one */
    u32 anim_request;  /* value the handler leaves from its animation work */
    u32 next_script;   /* script position after the handler */
    u32 player_object; /* overworld player the handler acted on */
} PlayerAnimationStep;

ChatboxLockStepResult chatbox_lock_player_step(Chatbox *chatbox, u32 cursor, u32 *address);
PlayerFixedAnimRun run_player_fixed_anim(Rec_cmd_player_fixed_anim_script *script, Chatbox *chatbox, u32 anim_request);
chatbox_advance_result_chatbox_8041F10 advance_chatbox_after_unlock(u32 cursor);
wait_player_step_result wait_player_frame_step(u32 script_ptr, Chatbox *chatbox, PlayerFrameInfo *frame_info);
SyncPlayerTextStateResult sync_player_text_state(Chatbox *chatbox, u32 script, u32 anim_request, u32 playerObject);

/* Dispatch the player-animation command selected by the chatbox script. */
static PlayerAnimationStep chatbox_play_animation(PlayerAnimationScript *script, Chatbox *chatbox, u32 anim_value,
                                                  u32 anim_request, u32 player_object) {
    u32 cursor = (uintptr_t)script;
    PlayerAnimationStep step = {0, anim_value, anim_request, cursor, player_object};

    switch (script->Subcommand) {
    case PLAYER_ANIM_LOCK: {
        ChatboxLockStepResult lock = chatbox_lock_player_step(chatbox, cursor, &step.anim_request);
        step.status = lock.finished;
        step.next_script = lock.cursor;
        break;
    }
    case PLAYER_ANIM_FIXED:
    case PLAYER_ANIM_FIXED_ALT: {
        PlayerFixedAnimRun run =
            run_player_fixed_anim((Rec_cmd_player_fixed_anim_script *)script, chatbox, anim_request);
        step.status = run.command.status;
        step.anim_value = run.command.saved_state;
        step.anim_request = run.anim_request;
        step.next_script = run.command.next_script;
        step.player_object = (uintptr_t)run.player;
        break;
    }
    case PLAYER_ANIM_UNLOCK: {
        chatbox_advance_result_chatbox_8041F10 unlock = advance_chatbox_after_unlock(cursor);
        step.status = 1;
        step.anim_request = unlock.anim_request;
        step.next_script = unlock.next_script;
        break;
    }
    case PLAYER_ANIM_WAIT_STEP: {
        PlayerFrameInfo frame_info;
        wait_player_step_result wait = wait_player_frame_step(cursor, chatbox, &frame_info);
        step.status = wait.wait_done;
        step.anim_value = frame_info.anim_index;
        step.anim_request = (uintptr_t)frame_info.sprite;
        step.next_script = wait.next_script_ptr;
        break;
    }
    case PLAYER_ANIM_SYNC_TEXT_STATE:
    case PLAYER_ANIM_SYNC_TEXT_STATE_ALT: {
        SyncPlayerTextStateResult sync = sync_player_text_state(chatbox, cursor, anim_request, player_object);
        step.status = 0;
        step.anim_request = sync.anim_request;
        step.next_script = sync.nextScript;
        step.player_object = sync.playerObject;
        break;
    }
    default: /* past the handler table: out of domain */
        break;
    }
    return step;
}

Next chatbox_F8_playeranimation(void) {
    PlayerAnimationStep step = chatbox_play_animation(G(PlayerAnimationScript, R4), G(Chatbox, R5), R2, R3, R7);
    R0 = step.status;
    R2 = step.anim_value;
    R3 = step.anim_request;
    R4 = step.next_script;
    R7 = step.player_object;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041EB0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_8041EB0(u32 bits, Chatbox *chatbox) {
    chatbox_set_flags(bits, chatbox);
}

u32 lock_player_for_non_npc_dialogue(void);

u32 return_zero_returnZero_809E228(void);
/* generated wrapper: returnZero_809E228 calls its typed function return_zero_returnZero_809E228 directly (C values, no guest registers) */
static inline u32 call_returnZero_809E228(void) {
    return return_zero_returnZero_809E228();
}

u32 get_ow_player_facing_direction(void);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection(void) {
    return get_ow_player_facing_direction();
}

EventFlagByte select_fixed_animation_and_raise_event(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c(u32 animation_select, u32 *address) {
    *address = select_fixed_animation_and_raise_event((u8)animation_select).address;
}

enum {
    STEP_LOCK_PLAYER = 0,                   /* command state: the player is not locked yet */
    STEP_WAIT_AND_FINISH = 1,               /* command state: the player has been locked */
    SCRIPT_COMMAND_SIZE_chatbox_8041EB0 = 2 /* bytes this script command occupies */
};

/* One step of the chatbox text script command that locks the overworld player.
 * The first call locks the player. A later call sets the player's fixed
 * animation from the facing direction and moves the script past the command.
 * address is set from the last set_owPlayer_fixed_animation_select call; it stays as it is when there is none. */
ChatboxLockStepResult chatbox_lock_player_step(Chatbox *chatbox, u32 cursor, u32 *address) {
    call_chatbox_setflags_3e_chatbox_8041EB0(FLAGS_3E_UNK_0001, chatbox);

    if (chatbox->CommandState == STEP_LOCK_PLAYER) {
        *address = lock_player_for_non_npc_dialogue();
        chatbox->CommandState = STEP_WAIT_AND_FINISH;
        return (ChatboxLockStepResult){0, cursor, true, false, false};
    }

    if (call_returnZero_809E228() != 0) {
        /* Still waiting. The comparison with zero leaves carry set, overflow clear. */
        return (ChatboxLockStepResult){0, cursor, false, true, false};
    }

    call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c(call_GetOWPlayerFacingDirection(), address);
    chatbox->CommandState = STEP_LOCK_PLAYER;

    /* Carry and overflow come from advancing the script position. */
    u32 advanced = cursor + SCRIPT_COMMAND_SIZE_chatbox_8041EB0;
    bool carry = advanced < cursor;
    bool overflow = (s32)advanced < (s32)cursor;
    return (ChatboxLockStepResult){1, advanced, false, carry, overflow};
}

/* chatbox_8041EB0: r4 = cursor, r5 = chatbox -> r0 */
Next chatbox_8041EB0(void) {
    ChatboxLockStepResult res = chatbox_lock_player_step(G(Chatbox, R5), R4, &R3);
    R0 = res.finished;
    R4 = res.cursor;
    cpu.c = res.carry | (res.keeps_lock_flags & CARRY_FLAG());
    cpu.v = res.overflow | (res.keeps_lock_flags & OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── chatbox_cmd_playerFixedAnim_8041EE8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_cmd_playerFixedAnim_8041EE8(u32 bits, Chatbox *chatbox) {
    chatbox_set_flags(bits, chatbox);
}

u32 request_fixed_animation(u32 animationId, u32 passthroughValue);

enum {
    PLAYER_FIXED_ANIM_CMD_SIZE = 3 /* script bytes taken by this command */
};

/* Text script command: put the overworld player into a fixed animation.
 * The animation number is the command's third byte. The player's current
 * animation selection is saved in the chatbox first. */
PlayerFixedAnimRun run_player_fixed_anim(Rec_cmd_player_fixed_anim_script *script, Chatbox *chatbox, u32 passthrough) {
    PlayerFixedAnimRun run;

    call_chatbox_setflags_3e_chatbox_cmd_playerFixedAnim_8041EE8(FLAGS_3E_UNK_0001, chatbox);

    GameState *game_state = eToolkit.GameStatePtr;
    run.player = game_state->OverworldPlayerObjectPtr;

    run.command.saved_state = run.player->AnimationSelect;
    chatbox->Und_3C = run.command.saved_state;

    run.anim_request = request_fixed_animation(script->unk_02, passthrough);

    run.command.status = 0;
    run.command.next_script = (uintptr_t)script + PLAYER_FIXED_ANIM_CMD_SIZE;
    return run;
}

/* chatbox_cmd_playerFixedAnim_8041EE8(r3 = passthrough, r4 = script, r5 = chatbox, r10 = toolkit)
 * -> r0, r2, r3, r4, r7 */
Next chatbox_cmd_playerFixedAnim_8041EE8(void) {
    PlayerFixedAnimRun run = run_player_fixed_anim(G(Rec_cmd_player_fixed_anim_script, R4), G(Chatbox, R5), R3);
    R0 = run.command.status;
    R2 = run.command.saved_state;
    R3 = run.anim_request;
    R4 = run.command.next_script;
    R7 = (u32)(uintptr_t)run.player;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041F10 ── */
EventFlagByte end_nonnpc_dialogue(void);

enum {
    SCRIPT_STEP_SIZE = 2 /* bytes the script cursor moves past this step */
};

/* Give the player control back after a non-NPC dialogue, then move the script cursor past this step. */
chatbox_advance_result_chatbox_8041F10 advance_chatbox_after_unlock(u32 cursor) {
    EventFlagByte cleared_flag = end_nonnpc_dialogue();
    return (chatbox_advance_result_chatbox_8041F10){
        cleared_flag.mask,
        cleared_flag.address,
        cursor + SCRIPT_STEP_SIZE,
    };
}

/* chatbox_8041F10: r4 = cursor, returns r0 = 1 */
Next chatbox_8041F10(void) {
    chatbox_advance_result_chatbox_8041F10 res = advance_chatbox_after_unlock(R4);
    R3 = res.anim_request;
    R4 = res.next_script;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_scriptWaitPlayerFrameStep_8041F1C ── */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

/* chatbox_scriptWaitPlayerFrameStep_8041F1C (0x08041F1C):
 * Waits for a player-frame step. Sets the chatbox flags mask, then checks bit 7
 * of the overworld player's current frame attribute byte. If the bit is set, the
 * script pointer advances past the 2-byte wait command and the step returns 1;
 * otherwise the script stays put and returns 0. The chatbox pointer is
 * returned unchanged. */

#define FRAME_STEP_DONE_BIT 0x80 /* frame attribute bit 7: player step reached */
#define WAIT_CMD_BYTES      2    /* size of the wait command in the script */

/* Parts of the player's frame parameters that the script step also hands back. */

wait_player_step_result wait_player_frame_step(u32 script_ptr, Chatbox *chatbox, PlayerFrameInfo *frame_info) {
    wait_player_step_result res;
    GameState *state;
    OWPlayerObject *player_object;
    struct sprite_frame_params_sprite_getFrameParameters frame;

    /* Set the chatbox flags mask (FLAGS_3E_UNK_0001). */
    chatbox_set_flags(FLAGS_3E_UNK_0001, chatbox);

    /* Find the overworld player object and read its current frame parameters. */
    state = eToolkit.GameStatePtr;
    player_object = state->OverworldPlayerObjectPtr;
    frame = read_sprite_frame_params((ObjectHeader *)player_object);
    frame_info->anim_index = frame.anim_index;
    frame_info->sprite = frame.sprite;

    res.preserved_arg = (uintptr_t)chatbox;
    if (frame.attr_flags & FRAME_STEP_DONE_BIT) {
        /* Player frame step reached: move past the wait command. */
        res.next_script_ptr = script_ptr + WAIT_CMD_BYTES;
        res.wait_done = 1;
    } else {
        res.next_script_ptr = script_ptr;
        res.wait_done = 0;
    }
    return res;
}

/* Adapter: script pointer in, wait result out. Returns 1 if the wait is done
 * (script pointer advanced), else 0. Also hands back the player's animation
 * index and sprite from the frame lookup. */
Next chatbox_scriptWaitPlayerFrameStep_8041F1C(void) {
    PlayerFrameInfo frame_info;
    wait_player_step_result res = wait_player_frame_step(R4, G(Chatbox, R5), &frame_info);
    R0 = res.wait_done;
    R2 = frame_info.anim_index;
    R3 = (u32)(uintptr_t)frame_info.sprite;
    R4 = res.next_script_ptr;
    R5 = res.preserved_arg;
    RETURN_TO_CALLER();
}

/* ── chatbox_scriptStepSyncPlayerTextState_8041F44 ── */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
u32 request_fixed_animation(u32 animationId, u32 passthroughValue);

enum {
    PLAYER_STATE_LIMIT = 7, /* larger values are not copied to the player */
    SCRIPT_COMMAND_SIZE = 2
};

/* Chatbox script step: copy the chatbox's player state to the overworld player (if in range),
 * request the matching fixed animation and advance past this command. */
SyncPlayerTextStateResult sync_player_text_state(Chatbox *chatbox, u32 script, u32 passthroughValue, u32 playerObject) {
    chatbox_set_flags(FLAGS_3E_UNK_0001, chatbox);

    u32 state = chatbox->Und_3C;
    if (state <= PLAYER_STATE_LIMIT) {
        OWPlayerObject *player = eToolkit.GameStatePtr->OverworldPlayerObjectPtr;
        player->FacingDirection = state;
        playerObject = (uintptr_t)player;
    }

    SyncPlayerTextStateResult result;
    result.anim_request = request_fixed_animation(state, passthroughValue);
    result.nextScript = script + SCRIPT_COMMAND_SIZE;
    result.playerObject = playerObject;
    return result;
}

/* chatbox_scriptStepSyncPlayerTextState_8041F44(r5 = chatbox, r10 = toolkit, r4 = script)
 * -> r0 = 0, r4 = next script position */
Next chatbox_scriptStepSyncPlayerTextState_8041F44(void) {
    SyncPlayerTextStateResult result = sync_player_text_state(G(Chatbox, R5), R4, R3, R7);
    R0 = 0;
    R3 = result.anim_request;
    R4 = result.nextScript;
    R7 = result.playerObject;
    RETURN_TO_CALLER();
}

/* ── chatbox_FA_print ── */
OpenScriptOutcome open_text_script(Rec_chatbox_open_text_script_cmd *cmd, Chatbox *chatbox, u32 table_offset);
u8 load_navi_text_line(Rec_chatbox_load_text_scriptPtr *scriptPtr, Chatbox *chatbox, ChatboxResult *result);
void chatbox_return_to_caller(void);
u32 chatbox_push_text_level(const TextLevelCommand *command, Chatbox *chat, u32 *formatterFirst, u32 *formatterSecond,
                            u32 *formatterThird);
u32 chatbox_print_number_command(Rec_chatbox_print_number_command *command, Chatbox *chatbox, u32 *formatterLeftFirst,
                                 u32 *formatterLeftSecond, u32 *formatterLeftThird);
ChatboxPushResult_chatbox_80430A0 push_text_script(Rec_chatbox_push_text_script_scriptPtr *scriptPtr, Chatbox *chatbox,
                                                   u8 *lastByteCopied);
BufferedStringCall chatbox_call_buffered_string(const u8 *cursor, Chatbox *chatbox);
u32 chatbox_advance(Rec_chatbox_advance_script_ptr *script_ptr, Chatbox *chatbox);
void chatbox_return_stub(void);

/* FA print sub-commands, as indices into the jump table; the numbers left out have no handler. */
enum {
    FA_PRINT_OPEN_SCRIPT = 0,
    FA_PRINT_NAVI_LINE = 1,
    FA_PRINT_RETURN = 2,
    FA_PRINT_PUSH_LEVEL = 3,
    FA_PRINT_PUSH_LEVEL_ALT = 4,
    FA_PRINT_NUMBER = 6,
    FA_PRINT_PUSH_SCRIPT = 10,
    FA_PRINT_BUFFERED_STRING = 11,
    FA_PRINT_ADVANCE = 12,
    FA_PRINT_STUB = 13,
    FA_PRINT_COMMAND_BYTES = 4 /* left by most of the handlers */
};

/* What a handler leaves for the script loop; each changes only some of these. */
typedef struct {
    u32 command_bytes;
    u32 text_byte;    /* last byte copied, or the number formatter's first leftover */
    u32 cursor;       /* script position to go on from */
    u32 table_offset; /* or the number formatter's second leftover */
    u32 slot_address;
    u32 formatter_third;
} FaPrintValues;

/* FA print sub-command dispatcher. The command byte of the parameter block selects the
 * handler. Returns the handler's status; the two handlers that do nothing keep the
 * handler address, which the original looks up into the same place. */
static u32 dispatch_fa_print(u32 block, Chatbox *chatbox, FaPrintValues *out) {
    /* a pointer to the command's bytes; each handler reads them as its own record */
    const Rec_dispatch_fa_print_param_block *param_block = (const Rec_dispatch_fa_print_param_block *)(uintptr_t)block;
    u8 command = param_block->unk_01;

    switch (command) {
    case FA_PRINT_OPEN_SCRIPT: {
        OpenScriptOutcome outcome =
            open_text_script((Rec_chatbox_open_text_script_cmd *)param_block, chatbox, out->table_offset);
        *out = (FaPrintValues){outcome.open.command_bytes, outcome.last_copied_byte,  outcome.open.slot_ptr,
                               outcome.open.table_offset,  outcome.open.slot_address, out->formatter_third};
        return outcome.open.status;
    }
    case FA_PRINT_NAVI_LINE: {
        ChatboxResult line;
        out->text_byte = load_navi_text_line((Rec_chatbox_load_text_scriptPtr *)param_block, chatbox, &line);
        out->cursor = line.dest;
        out->slot_address = line.slot_addr;
        break;
    }
    case FA_PRINT_RETURN:
        chatbox_return_to_caller();
        return jt_FA_print_8041F7C[command];
    case FA_PRINT_PUSH_LEVEL:
    case FA_PRINT_PUSH_LEVEL_ALT:
        out->cursor = chatbox_push_text_level((const TextLevelCommand *)param_block, chatbox, &out->text_byte,
                                              &out->table_offset, &out->formatter_third);
        out->slot_address = 0;
        break;
    case FA_PRINT_NUMBER:
        out->cursor = chatbox_print_number_command((Rec_chatbox_print_number_command *)param_block, chatbox,
                                                   &out->text_byte, &out->table_offset, &out->formatter_third);
        out->slot_address = 0;
        break;
    case FA_PRINT_PUSH_SCRIPT: {
        u8 last_byte;
        out->cursor = push_text_script((Rec_chatbox_push_text_script_scriptPtr *)param_block, chatbox, &last_byte).dest;
        out->text_byte = last_byte;
        out->slot_address = (uintptr_t)chatbox + offsetof(Chatbox, TextScriptTimer);
        break;
    }
    case FA_PRINT_BUFFERED_STRING: {
        BufferedStringCall call = chatbox_call_buffered_string((const u8 *)param_block, chatbox);
        out->text_byte = call.lastCopiedByte;
        out->cursor = (uintptr_t)call.slot;
        break;
    }
    case FA_PRINT_ADVANCE:
        out->cursor = chatbox_advance((Rec_chatbox_advance_script_ptr *)param_block, chatbox);
        break;
    case FA_PRINT_STUB:
        chatbox_return_stub();
        return jt_FA_print_8041F7C[command];
    default: /* no handler: no script has such a command */
        return 0;
    }
    out->command_bytes = FA_PRINT_COMMAND_BYTES;
    return 1;
}

/* chatbox_FA_print(r4 = script position, r5 = chatbox) -> r0 = status, r2-r4, r6-r8 as the handler leaves them */
Next chatbox_FA_print(void) {
    FaPrintValues values = {R2, R3, R4, R6, R7, R8};
    R0 = dispatch_fa_print(R4, G(Chatbox, R5), &values);
    R2 = values.command_bytes, R3 = values.text_byte;
    R4 = values.cursor, R6 = values.table_offset;
    R7 = values.slot_address, R8 = values.formatter_third;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041FB4 ── */
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);

/* chatbox_8041FB4: open a text script at cmd (a 4-byte script command).
 * Copies its text into the next free chatbox slot, advances the slot counter,
 * records the cursors, and returns the slot address. */

enum {
    NIBBLE_MASK_chatbox_8041FB4 = 0xF,
    TEXT_SOURCE_FOLDER_NAMES = 4, /* text source table entry */
    TEXT_SOURCE_QUARTERED_A = 5,  /* sources whose text index is divided by four */
    TEXT_SOURCE_QUARTERED_B = 6,
    FOLDER_NAMES_FROM_PARAM_1 = 0x14, /* folder names, index taken from the first saved value */
    PARAM_SOURCE_STEP_MASK = 0xF00,   /* part of a saved value that moves to a later text source */
    TEXT_SLOT_BYTES = 0x40
};

/* layout as this function uses it: the chatbox's cursor to resume at, per nesting level */
typedef struct {
    u8 pad_000[0x140];
    u32 ReturnCursors[];
} ChatboxReturnStack;

/* what opening a script yields, plus the last byte the text copy moved */

OpenScriptOutcome open_text_script(Rec_chatbox_open_text_script_cmd *cmd, Chatbox *chatbox, u32 table_offset) {
    OpenScriptOutcome out;
    u32 text_index, source_code, param_level, source, slot_address, next_cmd;
    u16 *text_base;
    u16 slot_no;
    s32 depth;

    /* Enter one nesting level. */
    chatbox->TextScriptDepth++;

    text_index = cmd->unk_02;
    source_code = cmd->unk_03;
    if (source_code == TEXT_SOURCE_FOLDER_NAMES) {
        text_index &= NIBBLE_MASK_chatbox_8041FB4;
    }

    /* A non-zero high nibble selects a saved value from an outer level
     * and derives the text index from it. */
    param_level = source_code >> 4;
    if (param_level != 0) {
        text_index = (&chatbox->TextParam1)[param_level - 1];
        if (source_code == FOLDER_NAMES_FROM_PARAM_1) {
            text_index &= NIBBLE_MASK_chatbox_8041FB4;
        }
        source_code += (text_index & PARAM_SOURCE_STEP_MASK) >> 8;

        source = source_code & NIBBLE_MASK_chatbox_8041FB4;
        if (source != TEXT_SOURCE_QUARTERED_A && source != TEXT_SOURCE_QUARTERED_B) {
            text_index &= 0xFF;
        }
        table_offset = source * sizeof(byte_8042090[0]);
        text_index -= byte_8042090[source];
        if (source == TEXT_SOURCE_QUARTERED_A || source == TEXT_SOURCE_QUARTERED_B) {
            text_index >>= 2;
        }
    }

    /* Text source: table entry picked by the low nibble, plus a 16-bit offset. */
    text_base = off_8042064[source_code & NIBBLE_MASK_chatbox_8041FB4];

    /* Copy into the next free slot, then advance the counter. */
    slot_no = chatbox->TextScriptTimer;
    slot_address = A_chatboxTextSlots + slot_no * TEXT_SLOT_BYTES;
    out.last_copied_byte = copy_bytes_backward((const u8 *)text_base + text_base[text_index],
                                               &chatboxTextSlots[slot_no * TEXT_SLOT_BYTES], TEXT_SLOT_BYTES);
    chatbox->TextScriptTimer++;

    /* Record the cursors. */
    chatbox->TextScriptCursorPtr = slot_address;
    next_cmd = (uintptr_t)(cmd + 1);
    chatbox->ReturnScriptPtr = next_cmd;
    depth = chatbox->TextScriptDepth - 1;
    ((ChatboxReturnStack *)chatbox)->ReturnCursors[depth] = next_cmd;

    /* In member order: status, step size left behind, slot, source table offset,
     * address of the slot counter. */
    out.open = (ChatboxOpenResult){1, sizeof(u32), slot_address, table_offset, (uintptr_t)&chatbox->TextScriptTimer};
    return out;
}

/* Thin adapter. r6 is read as well, not only the declared inputs: the path without a
 * saved value returns it unchanged, so it must be passed in. */
Next chatbox_8041FB4(void) {
    OpenScriptOutcome res = open_text_script(G(Rec_chatbox_open_text_script_cmd, R4), G(Chatbox, R5), R6);
    R0 = res.open.status;
    R2 = res.open.command_bytes;
    R3 = res.last_copied_byte;
    R4 = res.open.slot_ptr;
    R6 = res.open.table_offset;
    R7 = res.open.slot_address;
    RETURN_TO_CALLER();
}

/* ── chatbox_loadNaviTextLine_80420BC ── */
CurPETNaviInfo read_cur_pet_navi(void);
u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);

enum {
    CHATBOX_TEXT_BLOCK_SIZE = 0x40,      /* bytes of text per buffer slot */
    CHATBOX_RETURN_STACK_OFFSET = 0x140, /* return script pointers inside the chatbox */
    LOAD_TEXT_COMMAND_SIZE = 3           /* bytes of the script command */
};

/* The chatbox's return script pointers, one per script depth; layout as this function uses it. */
typedef struct {
    u8 pad_00[CHATBOX_RETURN_STACK_OFFSET];
    u32 ReturnScriptPtrs[];
} ChatboxReturnStack_chatbox_loadNaviTextLine_80420BC;

/* Queue one line of chat text: copy the speaking navi's text into the next
 * slot of the buffer pool, advance the slot counter and remember where the
 * script resumes. Returns the byte handed back by the copy. */
u8 load_navi_text_line(Rec_chatbox_load_text_scriptPtr *scriptPtr, Chatbox *chatbox, ChatboxResult *result) {
    chatbox->TextScriptDepth++;

    /* Identify which PET navi is speaking */
    CurPETNaviInfo speaker = read_cur_pet_navi();

    /* The command's third byte is a byte offset selecting the name table, which
     * starts with one u16 text offset per navi */
    u32 table = scriptPtr->unk_02 / sizeof(off_8042118[0]);
    u16 *nameTable = off_8042118[table];
    const u8 *text = (const u8 *)nameTable + nameTable[speaker.navi];

    /* Copy one block of text into the next free slot */
    u8 *slot = &chatboxTextSlots[chatbox->TextScriptTimer * CHATBOX_TEXT_BLOCK_SIZE];
    u8 copied = copy_bytes_backward(text, slot, CHATBOX_TEXT_BLOCK_SIZE);

    chatbox->TextScriptTimer++;

    /* Point the chatbox at the newly loaded text */
    u32 dest = (uintptr_t)slot;
    chatbox->TextScriptCursorPtr = dest;

    /* Resume after this script command */
    u32 returnScript = (uintptr_t)scriptPtr + LOAD_TEXT_COMMAND_SIZE;
    chatbox->ReturnScriptPtr = returnScript;

    /* Also store it in the entry for the current script depth */
    ChatboxReturnStack_chatbox_loadNaviTextLine_80420BC *stack =
        (ChatboxReturnStack_chatbox_loadNaviTextLine_80420BC *)chatbox;
    s32 level = chatbox->TextScriptDepth - 1;
    stack->ReturnScriptPtrs[level] = returnScript;

    result->dest = dest;
    result->ptr_offset = CHATBOX_RETURN_STACK_OFFSET + level * sizeof(stack->ReturnScriptPtrs[0]);
    result->slot_addr = (uintptr_t)&chatbox->TextScriptTimer;
    return copied;
}

/* chatbox_loadNaviTextLine_80420BC(r4 = scriptPtr, r5 = chatbox) -> r0=1, r3=copied byte, r4=dest, r7=slotAddr */
Next chatbox_loadNaviTextLine_80420BC(void) {
    ChatboxResult res;
    R3 = load_navi_text_line(G(Rec_chatbox_load_text_scriptPtr, R4), G(Chatbox, R5), &res);
    R0 = 1;
    R2 = 4;
    R4 = res.dest;
    R7 = res.slot_addr;
    RETURN_TO_CALLER();
}

/* ── chatbox_8042124 ── */
/* chatbox_8042124: the original only saves LR and pops it straight back into PC,
 * so it is a plain return with no other effect. */
void chatbox_return_to_caller(void) {
    /* Nothing to do: the adapter returns to the caller. */
}

/* chatbox_8042124 (0x08042124): return immediately to the caller. */
Next chatbox_8042124(void) {
    chatbox_return_to_caller();
    RETURN_TO_CALLER();
}

/* ── chatbox_pushTextLevel_8042128 ── */
/*
 * Chatbox nesting step (chatbox_pushTextLevel_8042128).
 *
 * A 4-byte text command opens one more nested text level: the chatbox's text
 * cursor is pointed at a text slot, which is filled by formatting a number
 * (either the one saved for that slot, or the player's zenny when the command
 * names no slot), and the outer command list's resume point is stacked for
 * when this level closes.
 */

u32 protected_zenny_or_zero(void);
void format_chatbox_number(u32 value, u32 flags, u8 *buf, u32 *out_r3, u32 *out_r6, u32 *out_r8);

enum {
    TEXT_SLOT_SHIFT_chatbox_pushTextLevel_8042128 = 6 /* each chatbox text slot is 64 bytes */
};

/* layout as this function uses it */

/* the chatbox's stack of resume points, one per open text level (layout as this function uses it) */
typedef struct {
    u8 pad_000[0x140];
    u32 ResumeAddress[];
} ChatboxResumeStack;

/* Returns the address of the text slot the new level reads from.  The three
 * formatter values are what the number formatter hands back. */
u32 chatbox_push_text_level(const TextLevelCommand *command, Chatbox *chat, u32 *formatterFirst, u32 *formatterSecond,
                            u32 *formatterThird) {
    /* one more nested text level is now open */
    chat->TextScriptDepth++;

    /* which number goes into the text? */
    u32 number;
    if (command->TextSlot != 0) {
        number = (&chat->TextParam1)[command->TextSlot - 1];
    } else {
        number = protected_zenny_or_zero(); /* the zenny query needs no input */
    }

    u32 first, second, third;
    format_chatbox_number(number, command->FormatFlags,
                          &chatboxTextSlots[command->TextSlot << TEXT_SLOT_SHIFT_chatbox_pushTextLevel_8042128], &first,
                          &second, &third);
    *formatterFirst = first;
    *formatterSecond = second;
    *formatterThird = third;

    /* the formatter has run since the slot was last read, so read it again */
    u32 textBank = A_chatboxTextSlots + (command->TextSlot << TEXT_SLOT_SHIFT_chatbox_pushTextLevel_8042128);
    chat->TextScriptCursorPtr = textBank;

    /* when this level closes, resume the command list after this command */
    u32 resumeAddress = (uintptr_t)(command + 1);
    chat->ReturnScriptPtr = resumeAddress;

    /* stack the resume point for the level just opened */
    ChatboxResumeStack *stack = (ChatboxResumeStack *)chat;
    s32 level = chat->TextScriptDepth - 1;
    stack->ResumeAddress[level] = resumeAddress;

    return textBank;
}

Next chatbox_pushTextLevel_8042128(void) {
    R4 = chatbox_push_text_level(G(TextLevelCommand, R4), G(Chatbox, R5), &R3, &R6, &R8);
    R0 = 1;
    R2 = 4; /* the original's multiply scratch survives to the end */
    R7 = 0; /* left by the number formatter */
    RETURN_TO_CALLER();
}

/* ── chatbox_8042184 ── */
void format_chatbox_number(u32 value, u32 flags, u8 *buf, u32 *out_r3, u32 *out_r6, u32 *out_r8);

enum {
    NUMBER_TEXT_SLOT_START = 0x40 /* where the formatted number goes in the text slot buffer */
};

/* layout as this function uses it: the chatbox's saved "next command" pointers, one per script depth */
typedef struct {
    u8 pad_000[0x140];
    u32 ReturnCursors[];
} ChatboxScriptStack;

/* Text script command: print a game variable as a number.
 * Formats the variable into a text slot, then runs that slot as a nested script which
 * resumes after this command.
 * The command's third byte is passed to the formatter; the fourth selects the variable.
 * The three values the formatter leaves behind go out through the pointers. */
u32 chatbox_print_number_command(Rec_chatbox_print_number_command *command, Chatbox *chatbox, u32 *formatterLeftFirst,
                                 u32 *formatterLeftSecond, u32 *formatterLeftThird) {
    u32 result;

    chatbox->TextScriptDepth++;

    u16 *variable = off_8043C8C[command->unk_03];
    u32 value = *variable;
    u8 *numberSlot = &chatboxTextSlots[NUMBER_TEXT_SLOT_START];
    format_chatbox_number(value, command->unk_02, numberSlot, formatterLeftFirst, formatterLeftSecond,
                          formatterLeftThird);

    u32 nextCommand = (uintptr_t)(command + 1);
    chatbox->TextScriptCursorPtr = (uintptr_t)numberSlot;
    chatbox->ReturnScriptPtr = nextCommand;

    /* also remember where to resume at the parent's depth level */
    ChatboxScriptStack *stack = (ChatboxScriptStack *)chatbox;
    s32 parentDepth = chatbox->TextScriptDepth - 1;
    stack->ReturnCursors[parentDepth] = nextCommand;

    result = (uintptr_t)numberSlot;
    return result;
}

/* chatbox_8042184(r4 = script command, r5 = chatbox) -> r0 = 1, r4 = new script cursor;
 * r3 and r6-r8 are left as the number formatter returns them. */
Next chatbox_8042184(void) {
    u32 result = chatbox_print_number_command(G(Rec_chatbox_print_number_command, R4), G(Chatbox, R5), &R3, &R6, &R8);
    R0 = 1;
    R2 = 4;
    R4 = result;
    R7 = 0;
    RETURN_TO_CALLER();
}

/* ── chatbox_80421D8 ── */
#define TEXT_SLOT_SHIFT      6 /* 64 bytes per slot */
#define TEXT_SLOT_END_MARKER 0xE5

enum {
    SOURCE_OPERAND_OFFSET = 2,  /* command byte that selects the string pointer */
    BUFFERED_STRING_LENGTH = 3, /* bytes copied into the text slot */
    CALL_COMMAND_LENGTH = 3     /* the script resumes this far past the command */
};

/* Chatbox memory as this function uses it: string pointers
 * and the position to resume at for each script depth. */
typedef struct {
    u8 pad_00[0x4C];
    const u8 *StringPointers[6];
    u8 pad_64[0xDC];
    const u8 *ReturnCursors[];
} ChatboxBufferedCallRecord;

u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);

/* Script command: run a 3-byte string as a nested text script.
 * The command's operand selects a string pointer held by the chatbox. The string is
 * copied into a fresh text slot and terminated, and the position after the command
 * is saved for the return. */
BufferedStringCall chatbox_call_buffered_string(const u8 *cursor, Chatbox *chatbox) {
    ChatboxBufferedCallRecord *record = (ChatboxBufferedCallRecord *)chatbox;
    BufferedStringCall call;

    chatbox->TextScriptDepth++;

    /* the operand is a byte offset into the string pointers */
    const u8 *source = *(const u8 *const *)((const u8 *)record->StringPointers + cursor[SOURCE_OPERAND_OFFSET]);
    /* TextScriptTimer holds the next free text slot here */
    call.slot = &chatboxTextSlots[chatbox->TextScriptTimer << TEXT_SLOT_SHIFT];
    call.lastCopiedByte = copy_bytes_backward(source, call.slot, BUFFERED_STRING_LENGTH);
    call.slot[BUFFERED_STRING_LENGTH] = TEXT_SLOT_END_MARKER;

    chatbox->TextScriptTimer++;

    const u8 *next_cursor = cursor + CALL_COMMAND_LENGTH;
    chatbox->TextScriptCursorPtr = (uintptr_t)call.slot;
    chatbox->ReturnScriptPtr = (uintptr_t)next_cursor;

    record->ReturnCursors[chatbox->TextScriptDepth - 1] = next_cursor;

    return call;
}

/* chatbox_80421D8(r4 = script cursor, r5 = chatbox) -> r0 = 1, r4 = new cursor */
Next chatbox_80421D8(void) {
    BufferedStringCall call = chatbox_call_buffered_string(G(u8, R4), G(Chatbox, R5));
    R0 = 1;
    R2 = 4;
    R3 = call.lastCopiedByte;
    R4 = (u32)(uintptr_t)call.slot;
    RETURN_TO_CALLER();
}

/* ── chatbox_804222C ── */
/* Advance one chatbox text-script entry:
 * - bump the recursion-depth byte,
 * - look up the string (source pointer + size) from the script table,
 * - copy it into the next 64-byte slot of the text ring buffer,
 * - bump the slot index, store the cursor and the advanced script pointer,
 * - record the script pointer in the depth-indexed stack.
 * Returns the address of the slot that was filled. */
enum {
    SCRIPT_ENTRY_COMMAND_SIZE = 3 /* bytes the script pointer moves past this command */
};

/* The chatbox's stack of script positions, one per depth; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x140];
    u32 ReturnScriptPtrs[];
} ChatboxScriptStack_chatbox_804222C;

CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);

u32 chatbox_advance(Rec_chatbox_advance_script_ptr *script_ptr, Chatbox *chatbox) {
    chatbox->TextScriptDepth++;

    /* The script command's third byte selects the string. */
    const Rec_byte_8043B54 *entry = &byte_8043B54[script_ptr->unk_02];
    u32 src = entry->unk_00;
    u32 size = entry->unk_04;

    u16 *slot_index = &chatbox->TextScriptTimer;
    u32 dest = A_chatboxTextSlots + (*slot_index << 6);

    copy_words_CopyWords(src, dest, size);

    /* Advance the ring-buffer write slot (read again after the copy). */
    (*slot_index)++;

    chatbox->TextScriptCursorPtr = dest;

    u32 next_script = (uintptr_t)script_ptr + SCRIPT_ENTRY_COMMAND_SIZE;
    chatbox->ReturnScriptPtr = next_script;

    ChatboxScriptStack_chatbox_804222C *stack = (ChatboxScriptStack_chatbox_804222C *)chatbox;
    stack->ReturnScriptPtrs[chatbox->TextScriptDepth - 1] = next_script;

    return dest;
}

/* chatbox_804222C(r4 = script ptr, r5 = chatbox ptr) -> r0=1, r2=4, r4=dst */
Next chatbox_804222C(void) {
    u32 saved_r3 = R3;
    R4 = chatbox_advance(G(Rec_chatbox_advance_script_ptr, R4), G(Chatbox, R5));
    R0 = 1;
    R2 = 4;
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── chatbox_804228C ── */
/* chatbox_804228C: 0804228C-08042290 THUMB, bn6f chatbox.s:5625
 * push {r7,lr} / pop {r7,pc}: a leaf stub that saves and restores r7 and returns
 * to the caller. r7 comes back with its entry value, so nothing is computed. */
void chatbox_return_stub(void) {
    /* Nothing to do: r7 and the return address pass through unchanged. */
}

Next chatbox_804228C(void) {
    chatbox_return_stub();
    RETURN_TO_CALLER();
}

/* ── chatbox_FD_sound ── */
/* chatbox_FD_sound: 08042290-080422D4 THUMB, bn6f chatbox.s:5505
 *
 * Script command handler: the byte after the command byte selects one of 12
 * sound and chatbox-flag sub-commands (the handlers of the table at
 * off_80422A4). Each one does its work and moves the script cursor past itself.
 */

u32 play_script_sound_cue(const u8 *command, u32 sound_param);
PlayMusicCommandResult chatbox_cmd_play_music(const u8 *script, u32 inherited_value);
ScriptOpResult chatbox_scriptOpClearFlag40(u32 script_cursor, Chatbox *chatbox);
chatbox_advance_result chatbox_advance_after_setflags(u32 cursor, Chatbox *chatbox);
ChatboxMusicOffResult chatbox_advance_cursor_chatbox_804231C(u32 state_arg0, u32 state_arg2, u32 cursor);
u32 chatbox_play_bgm_cue(Rec_chatbox_play_bgm_cue_chatbox *chatbox);
u32 chatbox_clear_and_advance(u32 script_cursor, Chatbox *chatbox);
chatbox_scriptCmdSetFlags3e80_result chatbox_scriptCmdSetFlags3e80_step(u32 scriptCursor, Chatbox *chatbox);
MapIds play_chatbox_music(void);
PlayBgmResult chatbox_skip_record(Rec_chatbox_skip_record_record *record);

/* Sub-command numbers, in the order of the handler table. */
enum {
    SOUND_CUE_PLAY_EFFECT = 0,
    SOUND_CUE_PLAY_MUSIC = 1,
    SOUND_CUE_CLEAR_FLAG_40 = 2,
    SOUND_CUE_SET_FLAG_40 = 3,
    SOUND_CUE_MUSIC_OFF = 4,
    SOUND_CUE_PLAY_BGM = 5,
    SOUND_CUE_PLAY_EFFECT_ALT_1 = 6,
    SOUND_CUE_PLAY_EFFECT_ALT_2 = 7,
    SOUND_CUE_CLEAR_FLAG_80 = 8,
    SOUND_CUE_SET_FLAG_80 = 9,
    SOUND_CUE_PLAY_MAP_MUSIC = 10,
    SOUND_CUE_PLAY_QUEUED_EFFECT = 11,

    MAP_MUSIC_COMMAND_SIZE = 2
};

typedef struct {
    u32 status; /* 1 once the sub-command has run */
    u32 cursor; /* script cursor after the sub-command */
} SoundCueResult;

/* Run the sound sub-command at the script cursor. The two extra values are
 * written only by the sub-commands that hand them back to the caller. */
static SoundCueResult play_sound_cue(u8 *script, u32 cursor, u32 sound_param, Chatbox *chatbox,
                                     u32 *map_number_or_request_word, u32 *request_function) {
    u32 command = script[1];
    u32 handler_address = off_80422A4[command];
    SoundCueResult result = {handler_address, cursor};

    switch (command) {
    case SOUND_CUE_PLAY_EFFECT:
    case SOUND_CUE_PLAY_EFFECT_ALT_1:
    case SOUND_CUE_PLAY_EFFECT_ALT_2:
        result.cursor = cursor + play_script_sound_cue(script, sound_param);
        result.status = 1;
        break;
    case SOUND_CUE_PLAY_MUSIC: {
        PlayMusicCommandResult music = chatbox_cmd_play_music(script, sound_param);
        result.status = music.completed;
        result.cursor = music.next_script_addr;
        break;
    }
    case SOUND_CUE_CLEAR_FLAG_40: {
        ScriptOpResult cleared = chatbox_scriptOpClearFlag40(cursor, chatbox);
        result.status = cleared.status;
        result.cursor = cleared.next_cursor;
        break;
    }
    case SOUND_CUE_SET_FLAG_40: {
        chatbox_advance_result flagged = chatbox_advance_after_setflags(cursor, chatbox);
        result.status = flagged.advanced;
        result.cursor = flagged.cursor;
        break;
    }
    case SOUND_CUE_MUSIC_OFF: {
        /* the music state routine also receives the handler's table word */
        ChatboxMusicOffResult music_off = chatbox_advance_cursor_chatbox_804231C(handler_address, sound_param, cursor);
        *request_function = A_sound_tickAllMusicPlayers_814EA58 + 1;
        result.status = 1;
        result.cursor = music_off.cursor;
        break;
    }
    case SOUND_CUE_PLAY_BGM:
        result.cursor = chatbox_play_bgm_cue((Rec_chatbox_play_bgm_cue_chatbox *)script);
        result.status = 1;
        break;
    case SOUND_CUE_CLEAR_FLAG_80:
        result.cursor = chatbox_clear_and_advance(cursor, chatbox);
        result.status = 1;
        break;
    case SOUND_CUE_SET_FLAG_80: {
        chatbox_scriptCmdSetFlags3e80_result flagged = chatbox_scriptCmdSetFlags3e80_step(cursor, chatbox);
        result.status = 1;
        result.cursor = flagged.cursor;
        break;
    }
    case SOUND_CUE_PLAY_MAP_MUSIC: {
        MapIds map = play_chatbox_music();
        *map_number_or_request_word = map.mapNumber;
        result.status = 1;
        result.cursor = cursor + MAP_MUSIC_COMMAND_SIZE;
        break;
    }
    case SOUND_CUE_PLAY_QUEUED_EFFECT: {
        PlayBgmResult sound = chatbox_skip_record((Rec_chatbox_skip_record_record *)script);
        *map_number_or_request_word = sound.request_word2;
        *request_function = sound.request_function;
        result.status = 1;
        result.cursor = cursor + sizeof(Rec_chatbox_skip_record_record);
        break;
    }
    default: /* past the end of the handler table: out of domain */
        break;
    }
    return result;
}

/* chatbox_FD_sound: inputs r2 (sound parameter), r4 (script cursor), r5 (chatbox) */
Next chatbox_FD_sound(void) {
    u32 caller_lr = LR; /* the handlers may overwrite LR; keep the return address */
    SoundCueResult result = play_sound_cue(G(u8, R4), R4, R2, G(Chatbox, R5), &R2, &R3);
    R0 = result.status;
    R4 = result.cursor;
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── chatbox_PlayScriptSoundCue_80422D4 ── */
/* Byte layout of the chatbox script's sound cue command. */
enum { SOUND_CUE_ID_LOW_BYTE = 2, SOUND_CUE_ID_HIGH_BYTE = 3, SOUND_CUE_COMMAND_SIZE = 4 };

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* chatbox_PlayScriptSoundCue_80422D4 (080422D4): play the sound effect named by the
 * script command (a little-endian 16-bit id), then return the number of bytes the
 * script cursor moves to get past the command. The sound parameter is handed to
 * the sound effect call unchanged. */
u32 play_script_sound_cue(const u8 *command, u32 sound_param) {
    u32 id_low = command[SOUND_CUE_ID_LOW_BYTE];
    u32 id_high = command[SOUND_CUE_ID_HIGH_BYTE];
    u32 sound_id = id_low | (id_high << 8);

    play_sound_effect(sound_id, sound_param);
    return SOUND_CUE_COMMAND_SIZE;
}

/* chatbox_PlayScriptSoundCue_80422D4: r4 = script cursor, r2 = entry value -> r0 = 1, r4 = next cursor */
Next chatbox_PlayScriptSoundCue_80422D4(void) {
    R4 += play_script_sound_cue(G(u8, R4), R2);
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_cmdPlayMusic_80422E8 ── */
play_music_result play_music_PlayMusic(u32 song, u32 callee_arg, u32 preserved_1, u32 preserved_2, u32 preserved_3);

/* Byte layout of the "play music" script command. */
enum {
    PLAY_MUSIC_SONG_LOW = 2,  /* song index, low byte */
    PLAY_MUSIC_SONG_HIGH = 3, /* song index, high byte */
    PLAY_MUSIC_LENGTH = 4     /* size of the whole command */
};

/* Play the song named by the script command and advance the script past it.
 * inherited_value is handed on to PlayMusic unchanged. */
PlayMusicCommandResult chatbox_cmd_play_music(const u8 *script, u32 inherited_value) {
    u32 song_low = script[PLAY_MUSIC_SONG_LOW];
    u32 song_high = script[PLAY_MUSIC_SONG_HIGH] << 8;

    /* PlayMusic only hands the last three values back, and they are not used here. */
    play_music_PlayMusic(song_low | song_high, inherited_value, song_high, inherited_value, 0);

    PlayMusicCommandResult result;
    result.completed = 1;
    result.next_script_addr = (uintptr_t)(script + PLAY_MUSIC_LENGTH);
    return result;
}

/* chatbox_cmdPlayMusic_80422E8: 080422E8-080422FC THUMB, bn6f chatbox.s:5554 */
Next chatbox_cmdPlayMusic_80422E8(void) {
    PlayMusicCommandResult out = chatbox_cmd_play_music(G(u8, R4), R2);
    R0 = out.completed;
    R4 = out.next_script_addr;
    RETURN_TO_CALLER();
}

/* ── chatbox_scriptOpClearFlag40_80422FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void chatbox_clear_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_clearFlags_3e calls its typed function chatbox_clear_flags directly (C values, no guest registers) */
static inline void call_chatbox_clearFlags_3e_chatbox_scriptOpClearFlag40_80422FC(u32 bits, Chatbox *chatbox) {
    chatbox_clear_flags(bits, chatbox);
}

/* Size in bytes of this script op. */
enum { CLEAR_FLAG40_OP_BYTES = 2 };

/* Script op: clear the FLAGS_3E_UNK_0040 bit in the chatbox flags, then step the
 * script cursor past this op. Returns status 1 and the advanced cursor. */

ScriptOpResult chatbox_scriptOpClearFlag40(u32 script_cursor, Chatbox *chatbox) {
    call_chatbox_clearFlags_3e_chatbox_scriptOpClearFlag40_80422FC(FLAGS_3E_UNK_0040, chatbox);
    return (ScriptOpResult){.status = 1, .next_cursor = script_cursor + CLEAR_FLAG40_OP_BYTES};
}

/* chatbox_scriptOpClearFlag40_80422FC: inputs r4 r5 lr; outputs r0 r4; flags clobbered */
Next chatbox_scriptOpClearFlag40_80422FC(void) {
    ScriptOpResult res = chatbox_scriptOpClearFlag40(R4, G(Chatbox, R5));
    R0 = res.status;
    R4 = res.next_cursor;
    RETURN_TO_CALLER();
}

/* ── chatbox_stateSetFlag40Advance_804230C ── */
/* Note on this part: chatbox_setflags_3e has no typed C interface yet, so the only
 * way to call it is the register-form wrapper below. The contract lists nz/c/v as
 * clobbers, so the adapter does not set flags, and R0 must stay 1 (the "advanced"
 * result), so chatbox_setflags_3e's return value is not written to R0. */

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_stateSetFlag40Advance_804230C(u32 bits, Chatbox *chatbox) {
    chatbox_set_flags(bits, chatbox);
}

/* chatbox_stateSetFlag40Advance_804230C: 0804230C-0804231C THUMB, bn6f chatbox.s:5586
 *
 * Sets the FLAGS_3E_UNK_0040 bit through chatbox_setflags_3e, then advances the
 * caller's cursor by 2 and returns 1.
 *
 * Registers: in cursor, chatbox | out advanced, cursor | r1 is preserved. */

/* bytes the caller's state pointer advances per step */
#define CHATBOX_STATE_STEP 2

chatbox_advance_result chatbox_advance_after_setflags(u32 cursor, Chatbox *chatbox) {
    call_chatbox_setflags_3e_chatbox_stateSetFlag40Advance_804230C(FLAGS_3E_UNK_0040, chatbox);

    chatbox_advance_result result;
    result.advanced = 1;
    result.cursor = cursor + CHATBOX_STATE_STEP;
    return result;
}

Next chatbox_stateSetFlag40Advance_804230C(void) {
    chatbox_advance_result result = chatbox_advance_after_setflags(R4, G(Chatbox, R5));
    R0 = result.advanced;
    R4 = result.cursor;
    RETURN_TO_CALLER();
}

/* ── chatbox_804231C ── */
enum {
    CHATBOX_COMMAND_SIZE = 2 /* bytes the script cursor moves past this command */
};

u32 music_game_state_tick(u32 r0_in, u32 r2_in);

/* Chatbox command: marks the background music as off through the sound driver,
 * then advances the script cursor past the command. */
ChatboxMusicOffResult chatbox_advance_cursor_chatbox_804231C(u32 state_arg0, u32 state_arg2, u32 cursor) {
    ChatboxMusicOffResult result;

    result.tick_result = music_game_state_tick(state_arg0, state_arg2);
    result.cursor = cursor + CHATBOX_COMMAND_SIZE;
    return result;
}

/* chatbox_804231C(r0, r2, r4) -> r0 = 1; r4 = cursor + 2. */
Next chatbox_804231C(void) {
    ChatboxMusicOffResult result = chatbox_advance_cursor_chatbox_804231C(R0, R2, R4);
    R3 = A_sound_tickAllMusicPlayers_814EA58 + 1; /* what the call leaves there */
    R4 = result.cursor;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_8042328 ── */
u32 dispatch_cue(u32 cueIndex, u32 cueArg, u32 callerContext);

enum {
    BG_MUSIC_INDICATOR_AFTER_CUE = 0x63, /* BG music indicator value set by this script command */
    CHATBOX_SOUND_COMMAND_SIZE = 4       /* bytes of script taken by this command */
};

typedef struct {
    u32 nextCommand; /* script address past this command */
    u32 cueDispatch; /* what the cue dispatcher returned */
} PlayBgmCueResult;

/* Play the sound cue named by the chatbox script command (cue id and argument),
 * then set the BG music indicator. */
static PlayBgmCueResult play_bgm_cue(Rec_chatbox_play_bgm_cue_chatbox *chatbox) {
    PlayBgmCueResult result;

    result.cueDispatch = dispatch_cue(chatbox->unk_02, chatbox->unk_03, A_eToolkit);

    GameState *gameState = eToolkit.GameStatePtr;
    gameState->BGMusicIndicator = BG_MUSIC_INDICATOR_AFTER_CUE;

    result.nextCommand = (uintptr_t)chatbox + CHATBOX_SOUND_COMMAND_SIZE;
    return result;
}

/* Run the sound cue command and return the script address past it. */
u32 chatbox_play_bgm_cue(Rec_chatbox_play_bgm_cue_chatbox *chatbox) {
    return play_bgm_cue(chatbox).nextCommand;
}

/* chatbox_8042328: r4 = chatbox script pointer.
 * Returns r0 = 1 and r4 advanced past the command; r2 is the cue dispatch result. */
Next chatbox_8042328(void) {
    PlayBgmCueResult result = play_bgm_cue(G(Rec_chatbox_play_bgm_cue_chatbox, R4));
    R2 = result.cueDispatch;
    R3 = A_battle_smashFx_SetParams_814E87C + 1; /* the cue handler the sound call ends in */
    R4 = result.nextCommand;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_8042340 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void chatbox_clear_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_clearFlags_3e calls its typed function chatbox_clear_flags directly (C values, no guest registers) */
static inline void call_chatbox_clearFlags_3e_chatbox_8042340(u32 bits, Chatbox *chatbox) {
    chatbox_clear_flags(bits, chatbox);
}

enum {
    SCRIPT_COMMAND_SIZE_chatbox_8042340 = 2 /* bytes of script taken by this command */
};

/* chatbox_8042340 body: clear the chatbox FLAGS_3E_UNK_0080 flag, then
 * return the script cursor advanced past this command. */
u32 chatbox_clear_and_advance(u32 script_cursor, Chatbox *chatbox) {
    call_chatbox_clearFlags_3e_chatbox_8042340(FLAGS_3E_UNK_0080, chatbox);
    return script_cursor + SCRIPT_COMMAND_SIZE_chatbox_8042340;
}

/* r1 is left as the callee's wrapper left it. Returns with lr unchanged. */
Next chatbox_8042340(void) {
    u32 old_r4 = R4;
    R4 = chatbox_clear_and_advance(R4, G(Chatbox, R5));
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_scriptCmdSetFlags3e80_8042350 ── */
/* Script command size: one halfword (2 bytes). */
enum { SETFLAGS_3E_CMD_BYTES = 2 };

u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);

/* Result of the command step: the advanced script cursor, and the value
 * returned by setting the chatbox flag. */

/* Sets the FLAGS_3E_UNK_0080 bit in the chatbox flag word, then steps the
 * script cursor past this 2-byte command. */
chatbox_scriptCmdSetFlags3e80_result chatbox_scriptCmdSetFlags3e80_step(u32 scriptCursor, Chatbox *chatbox) {
    chatbox_scriptCmdSetFlags3e80_result result;
    result.flagWord = chatbox_set_flags(FLAGS_3E_UNK_0080, chatbox);
    result.cursor = scriptCursor + SETFLAGS_3E_CMD_BYTES;
    return result;
}

/* chatbox_scriptCmdSetFlags3e80_8042350: r4 = script cursor, r5 = chatbox
 * -> r0 = 1 (success), r4 = cursor advanced by 2 */
Next chatbox_scriptCmdSetFlags3e80_8042350(void) {
    chatbox_scriptCmdSetFlags3e80_result result = chatbox_scriptCmdSetFlags3e80_step(R4, G(Chatbox, R5));
    R4 = result.cursor;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_8042360 ── */
MapIds play_map_music_for_event(void);
void play_map_music(u32 pass_through_r2);

enum {
    SCRIPT_PARAM_BYTES = 2 /* size of this script command's own parameters */
};

/* Pick the music track for the current map and start playing it.
 * Returns the map group and number that the track selection looked up. */
MapIds play_chatbox_music(void) {
    MapIds map = play_map_music_for_event();
    play_map_music(map.mapNumber);
    return map;
}

/* Script command: start the current map's music, skip the command's parameters and report 1. */
Next chatbox_8042360(void) {
    MapIds map = play_chatbox_music();
    R2 = map.mapNumber;
    R4 += SCRIPT_PARAM_BYTES;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_8042370 ── */
PlayBgmResult play_bgm(u32 song_id, u32 channel_arg, u32 channel_index);

enum {
    SCRIPT_SOUND_CHANNEL = 0x1F /* sound channel used for sounds queued by the chatbox script */
};

/* Play the sound queued in the chatbox script entry: its third byte is the song id
 * and its fourth byte is that sound's parameter. Returns what play_bgm leaves. */
PlayBgmResult chatbox_skip_record(Rec_chatbox_skip_record_record *record) {
    u32 sound_id = record->unk_02;
    u32 sound_param = record->unk_03;
    return play_bgm(sound_id, sound_param, SCRIPT_SOUND_CHANNEL);
}

/* chatbox_8042370(r4 = script cursor) -> r0 = 1, r2/r3 = from play_bgm, r4 = next script entry */
Next chatbox_8042370(void) {
    PlayBgmResult sound = chatbox_skip_record(G(Rec_chatbox_skip_record_record, R4));
    R2 = sound.request_word2;
    R3 = sound.request_function;
    R4 += sizeof(Rec_chatbox_skip_record_record);
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_FB_special ── */
/* Chatbox "FB special" script command (08042388).
 *
 * The byte at offset 1 of the current script command selects the action (the original's
 * jump table jt_804239C). The matching handler runs, and what it leaves behind goes back
 * to whoever ran the script step. */

ChatboxGiveZennyResult chatbox_give_zenny(u32 sound_param, GiveZennyScript *script,
                                          Rec_chatbox_give_zenny_chatbox *chatbox, u32 kept_value);
ChatboxGiveChipCommand chatbox_play_and_give(Rec_chatbox_play_and_give_script *script, Chatbox *chatbox,
                                             u32 sound_param);
ChatboxBattleFade start_battle_from_chatbox(Chatbox *chatbox, u32 fade_params, u32 slot_offset);
StartBattleCommandResult chatbox_start_battle_command(u32 sound_param, u32 fade_slot_offset,
                                                      Rec_chatbox_start_battle_command_script *script,
                                                      Chatbox *chatbox);
void chatbox_open_shop_once(Rec_chatbox_open_shop_once_script_ctx *script_ctx, Chatbox *chatbox, u32 *fade_params,
                            u32 *slot_offset);
u32 run_chip_trader_command(ChipTraderCommand **cursor, Chatbox *chatbox, ScreenFadeResult *fade);
struct HpCommandResult chatbox_add_navi_hp(const u8 *script, u32 sound_param, u32 *stored_value, u32 *entry_addr);
u32 chatbox_launch_bbs_command(Rec_chatbox_launch_bbs_command_command *command, Chatbox *chatbox, u32 *fade_params,
                               u32 *slot_offset);
ChatboxWarpResult chatbox_script_step(Chatbox *chatbox, u32 chatbox_address, u32 first_leftover,
                                      MapTransitionRegs transition);
u32 run_give_folder_command(const u8 *command, u32 *last_value, u32 *last_entry_value);
ScreenFadeResult chatbox_launch_once(const Rec_chatbox_launch_once_request *request, Chatbox *chatbox);
void chatbox_launchMailOption(Chatbox *chatbox, Rec_chatbox_launchMailOption_optionPtr *optionPtr, u32 *fade_params,
                              u32 *slot_offset);

/* Action byte of the command; the other table entries are null. */
enum {
    ACTION_GIVE_ZENNY = 0,
    ACTION_GIVE_CHIP = 1,
    ACTION_RANDOM_BATTLE = 2,
    ACTION_START_BATTLE = 3,
    ACTION_OPEN_SHOP = 5,
    ACTION_CHIP_TRADER = 6,
    ACTION_ADD_NAVI_HP = 8,
    ACTION_LAUNCH_BBS = 10,
    ACTION_WARP = 11,
    ACTION_GIVE_FOLDER = 13,
    ACTION_REQUEST_BBS = 14,
    ACTION_LAUNCH_MAIL = 15
};

enum {
    HP_COMMAND_BYTES = 4,      /* size of the add-HP command in the script */
    GIVE_CHIP_HEADER_BYTES = 3 /* bytes of the give-chip command besides its entries */
};

/* What the script step hands back to its runner; each handler updates the parts it sets. */
typedef struct {
    u32 status;      /* handler's result */
    u32 fade_params; /* address of the screen fade parameters */
    u32 slot_offset; /* offset of the fade slot */
    u32 next_script; /* script position after the handler */
    u32 navi;        /* set by the add-HP action */
    u32 hp_amount;   /* set by the add-HP action */
} ChatboxSpecialState;

/* Read the action byte out of the current script command and run its handler. */
static void run_chatbox_FB_special(Rec_run_chatbox_FB_special_script_ptr *script, Chatbox *chatbox,
                                   ChatboxSpecialState *state) {
    u8 action = script->unk_01;

    state->next_script = (uintptr_t)script;

    switch (action) {
    case ACTION_GIVE_ZENNY: {
        ChatboxGiveZennyResult zenny =
            chatbox_give_zenny(state->fade_params, (GiveZennyScript *)script, (Rec_chatbox_give_zenny_chatbox *)chatbox,
                               state->slot_offset);
        state->status = 1;
        state->fade_params = zenny.deposit.game_state_address;
        state->slot_offset = zenny.deposit.deposit_status;
        state->next_script = zenny.next_script;
        break;
    }
    case ACTION_GIVE_CHIP: {
        ChatboxGiveChipCommand gift =
            chatbox_play_and_give((Rec_chatbox_play_and_give_script *)script, chatbox, state->fade_params);
        state->status = 1;
        state->fade_params = gift.chips.countField;
        state->slot_offset = gift.chips.status;
        state->next_script += gift.entryBytes + GIVE_CHIP_HEADER_BYTES;
        break;
    }
    case ACTION_RANDOM_BATTLE: {
        ChatboxBattleFade battle = start_battle_from_chatbox(chatbox, state->fade_params, state->slot_offset);
        state->status = 0;
        state->fade_params = battle.fade_params;
        state->slot_offset = battle.slot_offset;
        break;
    }
    case ACTION_START_BATTLE: {
        StartBattleCommandResult battle = chatbox_start_battle_command(
            state->fade_params, state->slot_offset, (Rec_chatbox_start_battle_command_script *)script, chatbox);
        state->status = battle.status;
        state->fade_params = battle.fade_params;
        state->slot_offset = battle.fade_slot_offset;
        break;
    }
    case ACTION_OPEN_SHOP:
        chatbox_open_shop_once((Rec_chatbox_open_shop_once_script_ctx *)script, chatbox, &state->fade_params,
                               &state->slot_offset);
        state->status = 0;
        break;
    case ACTION_CHIP_TRADER: {
        ChipTraderCommand *cursor = (ChipTraderCommand *)script;
        ScreenFadeResult fade = {.fade_params = state->fade_params, .slot_offset = state->slot_offset};
        state->status = run_chip_trader_command(&cursor, chatbox, &fade);
        state->next_script = (uintptr_t)cursor;
        state->fade_params = fade.fade_params;
        state->slot_offset = fade.slot_offset;
        break;
    }
    case ACTION_ADD_NAVI_HP: {
        struct HpCommandResult heal =
            chatbox_add_navi_hp((const u8 *)script, state->fade_params, &state->fade_params, &state->slot_offset);
        state->status = 0;
        state->next_script += HP_COMMAND_BYTES;
        state->navi = heal.navi;
        state->hp_amount = heal.hp_amount;
        break;
    }
    case ACTION_LAUNCH_BBS:
        state->status = chatbox_launch_bbs_command((Rec_chatbox_launch_bbs_command_command *)script, chatbox,
                                                   &state->fade_params, &state->slot_offset);
        break;
    case ACTION_WARP: {
        u32 chatbox_address = (uintptr_t)chatbox;
        u32 table_offset = action << 2;
        ChatboxWarpResult warp =
            chatbox_script_step(chatbox, chatbox_address, table_offset,
                                (MapTransitionRegs){state->fade_params, state->slot_offset, chatbox_address});
        state->status = 0;
        state->fade_params = warp.transition.fade_params;
        state->slot_offset = warp.transition.slot_offset;
        break;
    }
    case ACTION_GIVE_FOLDER:
        state->next_script += run_give_folder_command((const u8 *)script, &state->fade_params, &state->slot_offset);
        state->status = 0;
        break;
    case ACTION_REQUEST_BBS: {
        ScreenFadeResult fade = chatbox_launch_once((const Rec_chatbox_launch_once_request *)script, chatbox);
        state->status = 0;
        state->fade_params = (state->fade_params & ~fade.done_mask) | fade.fade_params;
        state->slot_offset = (state->slot_offset & ~fade.done_mask) | fade.slot_offset;
        break;
    }
    case ACTION_LAUNCH_MAIL:
        chatbox_launchMailOption(chatbox, (Rec_chatbox_launchMailOption_optionPtr *)script, &state->fade_params,
                                 &state->slot_offset);
        state->status = 0;
        break;
    default:
        /* Null table entries; real scripts never request them. */
        break;
    }
}

/* chatbox_FB_special(r4 = current script command, r5 = chatbox) */
Next chatbox_FB_special(void) {
    u32 chatbox = R5;
    ChatboxSpecialState state = {.fade_params = R2, .slot_offset = R3, .navi = R6, .hp_amount = R7};
    run_chatbox_FB_special(G(Rec_run_chatbox_FB_special_script_ptr, R4), G(Chatbox, chatbox), &state);
    R0 = state.status, R2 = state.fade_params, R3 = state.slot_offset;
    R4 = state.next_script, R5 = chatbox;
    R6 = state.navi, R7 = state.hp_amount;
    RETURN_TO_CALLER();
}

/* ── chatbox_80423DC ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
GiveZennyResult give_zenny(u32 amount, u32 kept1, u32 kept2, u32 kept3);

/* Script of the give-Zenny text command, layout as this function uses it: the index of the
 * amount to award, followed by a table of unaligned little-endian u32 amounts. */

/* Chatbox text command that awards Zenny.
 * The selected amount is stored in the text parameter and added to the player's Zenny.
 * Returns the script position just past that amount, and the result of the deposit. */
ChatboxGiveZennyResult chatbox_give_zenny(u32 sound_param, GiveZennyScript *script,
                                          Rec_chatbox_give_zenny_chatbox *chatbox, u32 kept_value) {
    play_sound_effect(SOUND_UNK_73, sound_param);

    Rec_chatbox_give_zenny_amount_addr *amount_bytes = &script->amounts[script->amount_index];
    u32 low_bytes = amount_bytes->unk_00 | (amount_bytes->unk_01 << 8) | (amount_bytes->unk_02 << 16);
    u32 top_byte_bits = amount_bytes->unk_03 << 24;
    u32 amount = low_bytes | top_byte_bits;

    chatbox->TextParam1 = amount;

    ChatboxGiveZennyResult result;
    /* on some paths the deposit hands these values back unchanged */
    result.deposit = give_zenny(amount, top_byte_bits, amount, kept_value);
    result.next_script = (uintptr_t)&script->amounts[script->amount_index + 1];
    return result;
}

/* chatbox_80423DC(r2 = passed to PlaySoundEffect, r3 = passed to GiveZenny, r4 = script, r5 = chatbox) -> r0 = 1, r1-r3 = left by GiveZenny, r4 = next script position */
Next chatbox_80423DC(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    ChatboxGiveZennyResult result =
        chatbox_give_zenny(R2, G(GiveZennyScript, R4), G(Rec_chatbox_give_zenny_chatbox, R5), R3);
    R0 = 1, R1 = result.deposit.new_balance, R2 = result.deposit.game_state_address, R3 = result.deposit.deposit_status;
    R4 = result.next_script;
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_8042418 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
GiveChipsResult give_chips_GiveChips(u32 chipIdx, u32 codeLetter, u32 count);

enum {
    SCRIPT_CMD_FIXED_SIZE = 3 /* command bytes besides the two per counted entry */
};

/* Script command: plays a sound effect, stores the chip id and code that follow
 * the command as the text parameters, and gives the player one of that chip. */
ChatboxGiveChipCommand chatbox_play_and_give(Rec_chatbox_play_and_give_script *script, Chatbox *chatbox,
                                             u32 sound_param) {
    play_sound_effect(SOUND_UNK_73, sound_param);

    /* The chip id and code sit after the command's (count * 2 + 3) bytes. */
    u32 entry_count = script->unk_02;
    Rec_chatbox_play_and_give_params *params =
        (Rec_chatbox_play_and_give_params *)((u8 *)script + (entry_count << 1) + SCRIPT_CMD_FIXED_SIZE);

    chatbox->TextParam3 = 1;
    u32 chip_code = params->unk_01;
    chatbox->TextParam2 = chip_code;
    u32 chip_id = params->unk_00;
    chatbox->TextParam1 = chip_id;

    GiveChipsResult chips = give_chips_GiveChips(chip_id, chip_code, 1);

    /* The count is read again to skip past this command. */
    return (ChatboxGiveChipCommand){
        .chips = chips,
        .entryBytes = (script->unk_02 + 1) << 1,
    };
}

/* chatbox_8042418: 08042418-0804244C */
Next chatbox_8042418(void) {
    ChatboxGiveChipCommand res = chatbox_play_and_give(G(Rec_chatbox_play_and_give_script, R4), G(Chatbox, R5), R2);
    u32 past_entries = R4 + res.entryBytes;
    R0 = 1;
    R1 = res.chips.entryField, R2 = res.chips.countField, R3 = res.chips.status;
    R4 = past_entries + SCRIPT_CMD_FIXED_SIZE;
    RETURN_TO_CALLER();
}

/* ── chatbox_804244C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_804244C(u32 bits, Chatbox *chatbox) {
    chatbox_set_flags(bits, chatbox);
}

PickResult_pickBattleSettingsEntry_80AA5F4 pick_battle_settings_entry(u32 filter, u32 r4, u32 r5, u32 r6, u32 r7);
void start_battle_StartBattle(Rec_get_battle_effects_from_settings_settings *battle_data, u32 update_player_state,
                              u32 sound_param);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum {
    ENCOUNTER_FILTER = 0x1F,         /* bitmask for the random battle-settings pick */
    CHATBOX_BATTLE_FADE_TYPE = 0x2C, /* screen fade that leads into the battle */
    CHATBOX_BATTLE_FADE_STEP = 0x10,
};

/* Once per text script: start a random battle and fade the screen.
 * If it already fired, the fade values are returned as they were passed in. */
ChatboxBattleFade start_battle_from_chatbox(Chatbox *chatbox, u32 fade_params, u32 slot_offset) {
    call_chatbox_setflags_3e_chatbox_804244C(FLAGS_3E_UNK_0001, chatbox);

    if (chatbox->CommandState != 0) {
        return (ChatboxBattleFade){fade_params, slot_offset};
    }

    /* The picker only hands its last four arguments back, and they are not needed here. */
    PickResult_pickBattleSettingsEntry_80AA5F4 pick = pick_battle_settings_entry(ENCOUNTER_FILTER, 0, 0, 0, 0);

    /* The sound parameter is the encounter filter value, as in the original. */
    start_battle_StartBattle((Rec_get_battle_effects_from_settings_settings *)pick.entry, 1, ENCOUNTER_FILTER);

    ScreenFadeResult fade = set_screen_fade(CHATBOX_BATTLE_FADE_TYPE, CHATBOX_BATTLE_FADE_STEP, 0);
    chatbox->CommandState = 1;

    return (ChatboxBattleFade){fade.fade_params, fade.slot_offset};
}

/* chatbox_804244C: r5 = chatbox -> r0 = 0, r2/r3 = fade parameters and slot offset. */
Next chatbox_804244C(void) {
    u32 saved_r7 = R7; /* a callee's register code can change it; the original keeps it */
    ChatboxBattleFade fade = start_battle_from_chatbox(G(Chatbox, R5), R2, R3);
    R0 = 0;
    R2 = fade.fade_params;
    R3 = fade.slot_offset;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_804247C ── */
/* prototypes of the game functions it calls */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
Rec_get_battle_effects_from_settings_settings *battle_settings_list0_entry(u32 index);
void start_battle_StartBattle(Rec_get_battle_effects_from_settings_settings *battle_data, u32 update_player_state,
                              u32 sound_param);
u16 handle_drive_out_events(u32 event);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

enum { BATTLE_START_FADE_TYPE = 0x2C, BATTLE_START_FADE_STEP = 0x10, FIRST_FADE_SLOT_OFFSET = 0 };

/* What the command leaves for its caller. The two fade values are those of the screen fade when a
 * battle was started, else the ones passed in. */

/* Text script command: start the battle named by the 16-bit settings index at script bytes 2-3.
 * State 0 launches the battle and moves to state 1; any other state does nothing.
 * The status is always 0. */
StartBattleCommandResult chatbox_start_battle_command(u32 sound_param, u32 fade_slot_offset,
                                                      Rec_chatbox_start_battle_command_script *script,
                                                      Chatbox *chatbox) {
    StartBattleCommandResult result = {0, sound_param, fade_slot_offset};

    chatbox_set_flags(FLAGS_3E_UNK_0001, chatbox);

    if (chatbox->CommandState == 0) {
        u32 settings_index = script->unk_02 | (script->unk_03 << 8);
        Rec_get_battle_effects_from_settings_settings *settings_address = battle_settings_list0_entry(settings_index);
        ScreenFadeResult fade;
        start_battle_StartBattle(settings_address, 1, sound_param);
        handle_drive_out_events(settings_index);
        fade = set_screen_fade(BATTLE_START_FADE_TYPE, BATTLE_START_FADE_STEP, FIRST_FADE_SLOT_OFFSET);
        result.fade_params = fade.fade_params;
        result.fade_slot_offset = fade.slot_offset;

        chatbox->CommandState = 1;
    }
    return result;
}

/* chatbox_804247C(r2, r3, r4 = script pointer, r5 = chatbox) -> r0, r2, r3 */
Next chatbox_804247C(void) {
    /* The battle-start callees may overwrite r4, r5 and r7, which the original saves around them. */
    u32 script = R4, chatbox = R5, savedR7 = R7;
    StartBattleCommandResult result =
        chatbox_start_battle_command(R2, R3, G(Rec_chatbox_start_battle_command_script, script), G(Chatbox, chatbox));
    R0 = result.status;
    R2 = result.fade_params;
    R3 = result.fade_slot_offset;
    R4 = script, R5 = chatbox, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── chatbox_textScriptAction_openShop_80424BC ── */
/* generated declarations of the game functions it calls (tools/abi/gen.py); called directly, no register wrappers */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
ScreenFadeResult fade_out_to_shop(u32 request_arg);

/* chatbox_textScriptAction_openShop_80424BC: open the shop once per text script.
 * script_ctx: byte +2 is the shop id. chatbox: the chatbox whose flags are set.
 * Both pointers come back unchanged in r4 and r5, so the adapter does not write them.
 * r0 always comes back as 0. chatbox_set_flags' result (r1) is clobbered, so it is discarded.
 * fade_params is set from the last launch_shop call; it stays as it is when there is none.
 * slot_offset is set from the last fade_out_to_shop call; it stays as it is when there is none. */
void chatbox_open_shop_once(Rec_chatbox_open_shop_once_script_ctx *script_ctx, Chatbox *chatbox, u32 *fade_params,
                            u32 *slot_offset) {
    chatbox_set_flags(FLAGS_3E_UNK_0001, chatbox);

    /* Only open the shop the first time this text script action runs. */
    if (chatbox->CommandState == 0) {
        u32 shop_id = script_ctx->unk_02;
        ScreenFadeResult fade_result = fade_out_to_shop(shop_id);
        *slot_offset = fade_result.slot_offset;
        *fade_params = fade_result.fade_params;
        chatbox->CommandState = 1;
    }
}

Next chatbox_textScriptAction_openShop_80424BC(void) {
    chatbox_open_shop_once(G(Rec_chatbox_open_shop_once_script_ctx, R4), G(Chatbox, R5), &R2, &R3);
    R0 = 0;
    RETURN_TO_CALLER();
}

/* ── chatbox_80424E0 ── */
/* layout as this function uses it: the chip trader text script command */

u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
ChipTraderLaunchResult launch_chip_trader(u32 requiredChips);
BugfragsCheck get_protected_bugfrags(u32 arg1);
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_80424E0(u32 bits, Chatbox *chatbox) {
    chatbox_set_flags(bits, chatbox);
}

#define TRADER_TYPE_BUGFRAG 1    /* command byte 2: the BugFrag trader */
#define BUGFRAG_TRADE_COST  10   /* BugFrags needed to use the BugFrag trader */
#define NO_FALLBACK_SCRIPT  0xFF /* command byte 3: just go on with the next command */

/* Text script command that opens a chip trader.
 * cursor:  in/out, the script position at this command.
 * chatbox: the chatbox state.
 * fade:    in/out, the screen fade values left by the chip trader launcher.
 * Returns 0 while the script has to wait, 1 when it should go on (either at the
 * fallback script or at the following command). */
u32 run_chip_trader_command(ChipTraderCommand **cursor, Chatbox *chatbox, ScreenFadeResult *fade) {
    u32 fallback_script;

    /* the trader has already been launched */
    if (chatbox->CommandState != 0) {
        call_chatbox_setflags_3e_chatbox_80424E0(FLAGS_3E_UNK_0001, chatbox);
        return 0;
    }

    u32 trader_type = (*cursor)->TraderType;
    if (trader_type != TRADER_TYPE_BUGFRAG) {
        ChipTraderLaunchResult launch = launch_chip_trader(trader_type);
        *fade = launch.fade;

        if (launch.status == 0) {
            chatbox->CommandState = 1;
            call_chatbox_setflags_3e_chatbox_80424E0(FLAGS_3E_UNK_0001, chatbox);
            return 0;
        }
        /* the trader could not be launched */
        fallback_script = (*cursor)->FallbackScript;
    } else {
        /* the getter's second argument only comes back as the state pointer, unused here */
        BugfragsCheck check = get_protected_bugfrags(0);

        if ((s32)check.bugfrags >= BUGFRAG_TRADE_COST) {
            fallback_script = NO_FALLBACK_SCRIPT;
        } else {
            fallback_script = (*cursor)->FallbackScript;
        }
    }

    if (fallback_script != NO_FALLBACK_SCRIPT) {
        /* jump to the fallback script */
        u32 unused_out;
        *cursor = (ChipTraderCommand *)chatbox_config(chatbox, fallback_script, &unused_out);
    } else {
        (*cursor)++;
    }
    return 1;
}

/* chatbox_80424E0(r4 = script cursor, r5 = chatbox) -> r0 = go on, r4 = cursor */
Next chatbox_80424E0(void) {
    ChipTraderCommand *cursor = G(ChipTraderCommand, R4);
    ScreenFadeResult fade = {.fade_params = R2, .slot_offset = R3};
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = run_chip_trader_command(&cursor, G(Chatbox, R5), &fade);
    R4 = (u32)(uintptr_t)cursor;
    R2 = fade.fade_params, R3 = fade.slot_offset;
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_804252C ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
CurPETNaviInfo read_cur_pet_navi(void);

NaviHp get_max_and_cur_hp(u32 which_navi);
/* generated wrapper: GetMaxAndCurHPForCurPETNavi_80010D4 calls its typed function get_max_and_cur_hp directly (C values, no guest registers) */
static inline u32 call_GetMaxAndCurHPForCurPETNavi_80010D4(u32 which_navi) {
    return get_max_and_cur_hp(which_navi).cur_hp;
}

CappedStatStore clamp_and_store_navi_stat(u32 navi, u32 value);
/* generated wrapper: pet_clampNaviStatToCap_80010EC calls its typed function cap_navi_stat_and_store directly (C values, no guest registers) */
static inline void call_pet_clampNaviStatToCap_80010EC(u32 navi, u32 value, u32 *stored_value, u32 *entry_addr) {
    CappedStatStore stat_store = clamp_and_store_navi_stat(navi, value);
    *entry_addr = stat_store.entry_addr;
    *stored_value = stat_store.stored_value;
}

/* Layout of the "add HP" chatbox command in the text script. */
enum {
    HP_COMMAND_AMOUNT_LOW = 2,  /* low byte of the HP amount */
    HP_COMMAND_AMOUNT_HIGH = 3, /* high byte of the HP amount */
    HP_COMMAND_SIZE = 4         /* length of the whole command in bytes */
};

/* What the command leaves behind for the script interpreter. */

/* Chatbox command: play a sound and add the command's 16-bit HP amount to the
 * current PET navi's HP, passing the sum through the stat cap routine.
 * The amount is stored little-endian in the script.
 * stored_value is set from the last cap_navi_stat_and_store call.
 * entry_addr is set from the last clamp_and_store_navi_stat call. */
struct HpCommandResult chatbox_add_navi_hp(const u8 *script, u32 sound_param, u32 *stored_value, u32 *entry_addr) {
    play_sound_effect(SOUND_UNK_8A, sound_param);

    u32 amount_low = script[HP_COMMAND_AMOUNT_LOW];
    u32 amount_high = script[HP_COMMAND_AMOUNT_HIGH];
    u32 amount = amount_low | (amount_high << 8);

    u32 navi = read_cur_pet_navi().navi;
    u32 current_hp = call_GetMaxAndCurHPForCurPETNavi_80010D4(navi);
    call_pet_clampNaviStatToCap_80010EC(navi, current_hp + amount, stored_value, entry_addr);

    return (struct HpCommandResult){navi, amount};
}

/* chatbox_804252C(r2 = sound argument, r4 = script pointer) -> r0 = 0, r4, r6, r7 */
Next chatbox_804252C(void) {
    struct HpCommandResult result = chatbox_add_navi_hp(G(u8, R4), R2, &R2, &R3);
    R0 = 0;
    R4 += HP_COMMAND_SIZE;
    R6 = result.navi;
    R7 = result.hp_amount;
    RETURN_TO_CALLER();
}

/* ── sub_8042554 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
RngStep advance_rng_GetRNG(void);

u32 give_item_GiveItem(u32 item_id, u32 quantity);
/* generated wrapper: GiveItem calls its typed function give_item_GiveItem directly (C values, no guest registers) */
static inline void call_GiveItem_sub_8042554(u32 item_id, u32 quantity, u32 entry_r5, u32 entry_r7, u32 entry_r9,
                                             u32 entry_r11, u32 entry_r12) {
    give_item_GiveItem(item_id, quantity);
}

/* Play the item-roll sound, pick a random item from the command's list, store
 * it as the chatbox's first text parameter and give one of it. The original
 * then advances its command pointer past the list, but no caller reads that,
 * so the step is omitted. The outer values are only handed on to GiveItem.
 * The command data is read through the NaviStats layout: the byte in Speed's
 * place masks the random value, and the item IDs start at Charge's place. */
static void give_random_table_item(u32 sound_param, Chatbox *chatbox, const NaviStats *command, u32 outer_value_a,
                                   u32 outer_value_b, u32 outer_value_c, u32 outer_value_d) {
    play_sound_effect(SOUND_UNK_73, sound_param);

    RngStep rng = advance_rng_GetRNG();

    u32 slot = rng.result & command->Speed;
    u32 item = (&command->Charge)[slot];

    chatbox->TextParam1 = item;
    call_GiveItem_sub_8042554(item, 1, (uintptr_t)chatbox, outer_value_a, outer_value_b, outer_value_c, outer_value_d);
}

/* sub_8042554: no register outputs. */
Next sub_8042554(void) {
    u32 saved_r6 = R6;
    give_random_table_item(R2, G(Chatbox, R5), G(NaviStats, R4), R7, R9, R11, R12);
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── chatbox_8042580 ── */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
ScreenFadeResult launch_bbs(u32 bbs);

/* Text script command: open a bulletin board (BBS).
 * Raises the chatbox flag every time, but launches the BBS only on the first pass
 * (script state 0). The BBS number is the command's third byte. fade_params and slot_offset
 * receive what starting the screen fade leaves, when it does.
 * Always returns 0. */
u32 chatbox_launch_bbs_command(Rec_chatbox_launch_bbs_command_command *command, Chatbox *chatbox, u32 *fade_params,
                               u32 *slot_offset) {
    chatbox_set_flags(FLAGS_3E_UNK_0001, chatbox);

    if (chatbox->CommandState == 0) {
        ScreenFadeResult fade = launch_bbs(command->unk_02);
        *fade_params = fade.fade_params;
        *slot_offset = fade.slot_offset;
        chatbox->CommandState = 1;
    }

    return 0;
}

/* chatbox_8042580(r4 = script command, r5 = chatbox) -> r0, r2, r3 */
Next chatbox_8042580(void) {
    R0 = chatbox_launch_bbs_command(G(Rec_chatbox_launch_bbs_command_command, R4), G(Chatbox, R5), &R2, &R3);
    RETURN_TO_CALLER();
}

/* ── chatbox_80425A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_80425A0(u32 bits, Chatbox *chatbox) {
    chatbox_set_flags(bits, chatbox);
}

MapTransitionRegs begin_map_transition(u32 callerR5);

enum {
    MAP_WARP_STARTED = 1,          /* CommandState once the warp has been requested */
    MAP_WARP_LEFTOVER_VALUE = 0x2C /* value the map transition leaves behind for the caller */
};

/* What the script step hands back besides its zero result. */

/* Starts the map transition once for this chatbox script command.
 * The leftovers keep their incoming values unless the warp is started now. */
ChatboxWarpResult chatbox_script_step(Chatbox *chatbox, u32 chatbox_address, u32 first_leftover,
                                      MapTransitionRegs transition) {
    ChatboxWarpResult result = {first_leftover, transition, true};

    call_chatbox_setflags_3e_chatbox_80425A0(FLAGS_3E_UNK_0001, chatbox);

    if (chatbox->CommandState == 0) {
        result.transition = begin_map_transition(chatbox_address);
        chatbox->CommandState = MAP_WARP_STARTED;
        result.first_leftover = MAP_WARP_LEFTOVER_VALUE;
        result.already_started = false;
    }
    return result;
}

/* chatbox_80425A0(r4, r5, r10) -> r0 = 0. N/Z come from that zero; C/V are those of the state
 * compare if the warp was already started, else those the map transition left. */
Next chatbox_80425A0(void) {
    ChatboxWarpResult result = chatbox_script_step(G(Chatbox, R5), R5, R1, (MapTransitionRegs){R2, R3, R5});
    SET_FLAGS_NZ(R0 = 0);
    R2 = result.transition.fade_params;
    R3 = result.transition.slot_offset;
    cpu.c = result.already_started || CARRY_FLAG();
    cpu.v = !result.already_started && OVERFLOW_FLAG();
    RETURN_TO_CALLER();
}

/* ── chatbox_80425C0 ── */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
ScreenFadeResult launch_req_bbs(u32 initArg);

/* chatbox_80425C0: 080425C0-080425E0 THUMB, bn6f chatbox.s:5994.
 * Sets the chatbox flag mask. If the text script is not yet marked as
 * started, requests the BBS launch for the request byte at +2 and marks
 * the script as started. Returns what the launch's screen fade left, or
 * FADE_NOT_CALLED if the script had already started. */
ScreenFadeResult chatbox_launch_once(const Rec_chatbox_launch_once_request *request, Chatbox *chatbox) {
    ScreenFadeResult fade = FADE_NOT_CALLED;

    chatbox_set_flags(FLAGS_3E_UNK_0001, chatbox);

    if (chatbox->CommandState == 0) {
        fade = launch_req_bbs(request->unk_02);
        chatbox->CommandState = 1;
    }
    return fade;
}

/* chatbox_80425C0(r4 = request, r5 = chatbox) -> r0 = 0 */
Next chatbox_80425C0(void) {
    ScreenFadeResult fade = chatbox_launch_once(G(Rec_chatbox_launch_once_request, R4), G(Chatbox, R5));
    R0 = 0;
    R2 = (R2 & ~fade.done_mask) | fade.fade_params;
    R3 = (R3 & ~fade.done_mask) | fade.slot_offset;
    RETURN_TO_CALLER();
}

/* ── chatbox_80425E0 ── */
void give_folder_with_last_value(u32 folder_id, u32 *last_value, u32 *last_entry);

/* layout of the "give folder" chatbox script command */
enum {
    GIVE_FOLDER_ARG_FOLDER_ID = 2, /* index of the folder id byte */
    GIVE_FOLDER_COMMAND_SIZE = 3   /* bytes the whole command takes */
};

/* Gives the player the folder named by the script command. Returns the number
 * of bytes the script cursor has to advance to step past the command.
 * last_value is set from the last give_folder call; it stays as it is when there is none.
 * last_entry_value is set from the last give_folder_with_last_value call; it stays as it is when there is none. */
u32 run_give_folder_command(const u8 *command, u32 *last_value, u32 *last_entry_value) {
    u32 last_entry = 0;
    give_folder_with_last_value(command[GIVE_FOLDER_ARG_FOLDER_ID], last_value, last_entry_value);
    return GIVE_FOLDER_COMMAND_SIZE;
}

/* chatbox_80425E0: r4 = cursor in, r4 = advanced cursor out, r0 = 0 */
Next chatbox_80425E0(void) {
    u32 cursor = R4, saved_r6 = R6, saved_r7 = R7;
    R4 = cursor + run_give_folder_command(G(u8, cursor), &R2, &R3);
    R6 = saved_r6;
    R7 = saved_r7;
    R0 = 0;
    RETURN_TO_CALLER();
}

/* ── chatbox_launchMailOption_80425F0 ── */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
ScreenFadeResult hand_off_to_mail(u32 redraw_request);

enum { MAIL_OPTION_DONE = 1 };

/* Mail menu option: on first use, set the chatbox mask and send the mail.
 * The option is marked done only on the send path, so later calls do nothing.
 * fade_params is set from the last launch_mail call; it stays as it is when there is none.
 * slot_offset is set from the last hand_off_to_mail call; it stays as it is when there is none. */
void chatbox_launchMailOption(Chatbox *chatbox, Rec_chatbox_launchMailOption_optionPtr *optionPtr, u32 *fade_params,
                              u32 *slot_offset) {
    chatbox_set_flags(FLAGS_3E_UNK_0001, chatbox);

    if (chatbox->CommandState != 0) {
        return;
    }

    ScreenFadeResult fade_result = hand_off_to_mail(optionPtr->unk_02);
    *slot_offset = fade_result.slot_offset;
    *fade_params = fade_result.fade_params;
    chatbox->CommandState = MAIL_OPTION_DONE;
}

/* chatbox_launchMailOption_80425F0: r4 = option pointer, r5 = chatbox. Always returns r0 = 0. */
Next chatbox_launchMailOption_80425F0(void) {
    chatbox_launchMailOption(G(Chatbox, R5), G(Rec_chatbox_launchMailOption_optionPtr, R4), &R2, &R3);
    R0 = 0;
    RETURN_TO_CALLER();
}
