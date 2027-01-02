/*
 * text/chatbox_commands.c
 * Text script commands for the flow: end, wait, open box, new line, event flags, options and labels.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── chatbox_E5_nop ── */
/* chatbox_E5_nop: 08040E90-08040E98 THUMB, bn6f chatbox.s:2529
 * Script opcode E5 is a no-op that only advances the script cursor past its
 * operand byte. Returns the opcode's operand length and the advanced cursor.
 * Flags are clobbered, so none are set. */
enum {
    CHATBOX_NOP_OPERAND_LENGTH = 2 /* bytes the no-op opcode consumes after itself */
};

typedef struct {
    u32 operand_length;
    u32 script_cursor;
} ChatboxNopResult;

static ChatboxNopResult chatbox_E5_nop_body(u32 script_cursor) {
    ChatboxNopResult result;
    result.script_cursor = script_cursor + 1; /* skip the operand byte */
    result.operand_length = CHATBOX_NOP_OPERAND_LENGTH;
    return result;
}

Next chatbox_E5_nop(void) {
    ChatboxNopResult result = chatbox_E5_nop_body(R4);
    R0 = result.operand_length;
    R4 = result.script_cursor;
    RETURN_TO_CALLER();
}

/* ── chatbox_E6_end ── */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
u32 mask_chatbox_flags_3e(u32 bits, const Chatbox *chatbox);
u32 chatbox_hide_step(Chatbox *chatbox);
u32 clear_eflags_bits(u32 mask);

enum {
    CHATBOX_SCRIPT_ENDED = 1, /* bits of flags_3E */
    CHATBOX_KEEP_OPEN = 2,
    CHATBOX_CLOSE_LATER = 8,
    CHATBOX_HIDDEN = 0x100,
    CHATBOX_OPEN_EFLAG = 0x80,
    SCRIPT_STACK_SIZE = 8
};

/* Where the chatbox keeps the scripts that called the current one; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x140];
    u32 Callers[SCRIPT_STACK_SIZE]; /* script addresses */
} ChatboxScriptStack_chatbox_E6_end;

/* A script ends. If another script called it, that one goes on. Else the chatbox starts to
 * close, and once it is closed it is made invisible. */
static ScriptEnd chatbox_end_script(Chatbox *chatbox) {
    if (chatbox->TextScriptDepth != 0) {
        u32 depth = --chatbox->TextScriptDepth;
        const u32 *caller = &((const ChatboxScriptStack_chatbox_E6_end *)chatbox)->Callers[depth];
        return (ScriptEnd){true, *caller, (uintptr_t)caller - (uintptr_t)chatbox, depth * sizeof(*caller)};
    }

    chatbox_set_flags(CHATBOX_SCRIPT_ENDED, chatbox);

    bool closed;
    if (mask_chatbox_flags_3e(CHATBOX_HIDDEN, chatbox) == 0) {
        closed = chatbox_hide_step(chatbox) != 0;
    } else {
        closed = mask_chatbox_flags_3e(CHATBOX_KEEP_OPEN, chatbox) == 0;
        if (!closed) {
            chatbox_set_flags(CHATBOX_CLOSE_LATER, chatbox);
        }
    }

    if (closed) {
        clear_eflags_bits(CHATBOX_OPEN_EFLAG);
        chatbox->Visible = 0;
        chatbox->CommandState = 0;
    }
    return (ScriptEnd){0};
}

/* chatbox_E6_end(r5 = chatbox) -> r0 = 1 with r1, r2, r4 if a calling script goes on, else 0; flags */
Next chatbox_E6_end(void) {
    ScriptEnd end = chatbox_end_script(G(Chatbox, R5));
    R1 = set_or_kept(end.resumed, end.stack_offset, R1);
    R2 = set_or_kept(end.resumed, end.stack_index_bytes, R2);
    R4 = set_or_kept(end.resumed, end.script, R4);
    R0 = end.resumed;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── chatbox_E7_buttonhalt ── */
/* Flag bits managed by chatbox_setflags_3e / chatbox_clearFlags_3e */
#define FLAGS_3E_UNK_0400_chatbox_E7_buttonhalt 0x0400
#define FLAGS_3E_UNK_0020                       0x0020
#define FLAGS_3E_UNK_0001_chatbox_E7_buttonhalt 0x0001

/* Joypad bits, as stored in the chatbox's JoypadUp / JoypadHeld fields */
#define JOYPAD_A   0x0001
#define JOYPAD_B   0x0002
#define JOYPAD_ANY 0x03FF

u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
void chatbox_clear_flags(u32 bits, Chatbox *chatbox);

enum {
    BUTTONHALT_START = 0,      /* first frame of the pause */
    BUTTONHALT_COUNTDOWN = 1,  /* buttons not yet armed */
    BUTTONHALT_WAIT_INPUT = 2, /* waiting for a button */

    BUTTON_ARM_DELAY_FRAMES = 5,
    HOLD_B_SKIP_COUNT = 10,     /* counter value at which holding B confirms */
    BUTTONHALT_COMMAND_SIZE = 2 /* opcode and operand byte */
};

typedef struct {
    u32 script_advance; /* script bytes consumed: non-zero once the wait is over */
    u32 script_byte;    /* operand byte once the wait is active, else the value passed in */
} ButtonHaltResult;

/* Script opcode E7: pause the script until the player confirms with a button.
 *
 * self is the chatbox and script points at the opcode; the byte after it
 * selects which buttons confirm: 0 means A or B, anything else means any
 * button.  The first few frames only run the BoxYX counter down (so the
 * button that advanced the previous line is not still held), then a newly
 * pressed button -- or holding B until the counter climbs high enough -- ends
 * the pause and consumes the two opcode bytes. */
static ButtonHaltResult chatbox_buttonhalt(Chatbox *self, const u8 *script, u32 prev_script_byte) {
    ButtonHaltResult out = {0, prev_script_byte};
    bool confirmed = false;
    u16 counter;
    u16 confirm_buttons;

    /* Mark the box as waiting: 0x400 stays for the whole command, 0x21 only
     * while the wait is still running. */
    chatbox_set_flags(FLAGS_3E_UNK_0400_chatbox_E7_buttonhalt, self);
    chatbox_set_flags(FLAGS_3E_UNK_0020 | FLAGS_3E_UNK_0001_chatbox_E7_buttonhalt, self);
    self->SubState = 0;

    switch (self->CommandState) {
    case BUTTONHALT_WAIT_INPUT:
        break;

    case BUTTONHALT_COUNTDOWN: /* arm the buttons once the count runs out */
        counter = self->WaitTimer;
        if (counter == 0) {
            self->CommandState = BUTTONHALT_WAIT_INPUT;
            break;
        }
        self->WaitTimer = counter - 1;
        return out;

    default: /* first frame of the pause */
        self->WaitTimer = BUTTON_ARM_DELAY_FRAMES;
        self->CommandState = BUTTONHALT_COUNTDOWN;
        return out;
    }

    out.script_byte = script[1];
    confirm_buttons = out.script_byte != 0 ? JOYPAD_ANY : JOYPAD_A | JOYPAD_B;

    if (self->JoypadPressed & confirm_buttons) {
        confirmed = true;
    } else if (self->JoypadHeld & JOYPAD_B) {
        /* holding B ends the pause once the counter climbs high enough */
        counter = self->WaitTimer;
        if (counter >= HOLD_B_SKIP_COUNT) {
            confirmed = true;
        } else {
            self->WaitTimer = counter + 1;
        }
    }

    if (confirmed) {
        chatbox_clear_flags(FLAGS_3E_UNK_0020 | FLAGS_3E_UNK_0001_chatbox_E7_buttonhalt, self);
        self->CommandState = BUTTONHALT_START;
        self->WaitTimer = 0;
        self->ScriptYieldFlag = 1;
        out.script_advance = BUTTONHALT_COMMAND_SIZE;
    }
    return out;
}

/* 0x08040EF4: (&self@r5, char *script@r4) -> r0 (always 0), r2, r4 */
Next chatbox_E7_buttonhalt(void) {
    ButtonHaltResult out = chatbox_buttonhalt(G(Chatbox, R5), G(const u8, R4), R2);
    R0 = 0; /* the original leaves r0 = 0 on every exit path */
    R2 = out.script_byte;
    R4 += out.script_advance;
    RETURN_TO_CALLER();
}

/* ── chatbox_E8_msgbox ── */
/* register form: the jump table dispatch (GUEST_CALL_ADDR) and post-call stride
 * advance read/modify R0 and R4 directly; these registers are set up for the callee
 * and modified by it, which cannot be expressed in plain typed C. */
static u32 msgbox_run(Rec_msgbox_run_r4_in *r4_in, u32 r5_in) {
    u32 cmd = LD8((u32)(uintptr_t)r4_in + 1);
    u32 r3_pre;

    if (cmd >= 0x10) {
        ST8(r5_in + 0x1D2, 6);
        r3_pre = 6;
    } else if (cmd >= 0xC) {
        ST8(r5_in + 0x1D2, 5);
        r3_pre = 5;
    } else if (cmd >= 8) {
        ST8(r5_in + 0x1D2, 4);
        r3_pre = 4;
    } else if (cmd <= 3) {
        ST8(r5_in + 0x1D2, 0);
        r3_pre = 0;
    } else {
        u32 state = LD8((u32)(uintptr_t)r4_in + 2);
        ST8(r5_in + 0x1D2, state);
        u32 idx = LD8((u32)(uintptr_t)r4_in + 3);
        if (idx != 0xFF) {
            Rec_byte_8045DCC *entry = G(Rec_byte_8045DCC, A_byte_8045DCC + (idx << 2));
            ST8(r5_in + oChatbox_IconX, LD16((u32)(uintptr_t)entry));
            ST8(r5_in + oChatbox_CursorX, LD16((u32)(uintptr_t)entry + 2));
            r3_pre = idx << 2;
        } else {
            r3_pre = 0xFF;
        }
    }

    R4 = (u32)(uintptr_t)r4_in;
    R5 = r5_in;
    R1 = cmd;
    R2 = 0x1D2;
    R3 = r3_pre;
    R1 <<= 2;
    GUEST_CALL_ADDR(LD32(A_chatbox_EB_msgboxJumpTable + R1));

    if (R0) {
        u32 stride = LD8(0x0804102C + LD8(R4 + 1));
        R4 = R4 + stride;
        R0 = 0x0804102C;
    }
    return R0;
}

Next chatbox_E8_msgbox(void) {
    R0 = msgbox_run(G(Rec_msgbox_run_r4_in, R4), R5);
    RETURN_TO_CALLER();
}

/* ── chatbox_stepOpenAnimation_804103E ── */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
void chatbox_clear_flags(u32 bits, Chatbox *chatbox);
u32 mask_chatbox_flags_3e(u32 bits, const Chatbox *chatbox);

enum {
    CHATBOX_FLAG_OPEN_TICK = 0x1,         /* set on every tick, cleared once the box has finished opening */
    CHATBOX_FLAG_HOLDS_FINISH = 0x4,      /* while set, an open box is not reported as finished */
    CHATBOX_FLAG_DROPPED_OPENING = 0x100, /* cleared on every tick before the box is fully open */
    CHATBOX_OPEN_STATE_FULL = 3           /* open state of a fully open box */
};

typedef struct {
    u32 finished;
    u32 target_state;
} ChatboxOpenStep;

/* A fully open box finishes its opening unless the finish is being held back.
 * Returns 1 when it finished, else 0. */
static u32 chatbox_try_finish_open(Chatbox *chatbox) {
    if (mask_chatbox_flags_3e(CHATBOX_FLAG_HOLDS_FINISH, chatbox) != 0) {
        return 0;
    }
    chatbox_clear_flags(CHATBOX_FLAG_OPEN_TICK, chatbox);
    return 1;
}

/* Advance the chatbox open animation by one tick: count BoxY down to zero, then step the
 * open state, until the box is fully open. `finished` is 1 on the tick the opening completes.
 * `target_state` becomes the fully open state on a tick that steps the open state, and
 * otherwise stays as passed in. */
static ChatboxOpenStep chatbox_step_open_animation(Chatbox *chatbox, u32 target_state) {
    ChatboxOpenStep step;
    step.finished = 0;
    step.target_state = target_state;

    chatbox_set_flags(CHATBOX_FLAG_OPEN_TICK, chatbox);

    if (chatbox->OpenState_10 == CHATBOX_OPEN_STATE_FULL) {
        step.finished = chatbox_try_finish_open(chatbox);
        return step;
    }

    chatbox_clear_flags(CHATBOX_FLAG_DROPPED_OPENING, chatbox);

    u8 box_y = chatbox->BoxY;
    if (box_y != 0) {
        chatbox->BoxY = box_y - 1;
        return step;
    }

    u8 open_state = chatbox->OpenState_10;
    if (open_state == 0) {
        open_state = chatbox->OpenState_10; /* the original reads it again here */
    }
    open_state++;
    chatbox->OpenState_10 = open_state;

    step.target_state = CHATBOX_OPEN_STATE_FULL;
    if (open_state == CHATBOX_OPEN_STATE_FULL) {
        step.finished = chatbox_try_finish_open(chatbox);
        return step;
    }

    chatbox->BoxY = 0;
    return step;
}

Next chatbox_stepOpenAnimation_804103E(void) {
    ChatboxOpenStep step = chatbox_step_open_animation(G(Chatbox, R5), R2);
    R0 = step.finished;
    R2 = step.target_state;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041090 ── */
u32 mask_chatbox_flags_3e(u32 bits, const Chatbox *chatbox);

u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_8041090(u32 bits, Chatbox *chatbox) {
    chatbox_set_flags(bits, chatbox);
}

void chatbox_clear_buffers(Chatbox *chatbox_addr);
/* generated wrapper: chatbox_resetAndClearBuffers_8045F60 calls its typed function chatbox_clear_buffers directly (C values, no guest registers) */
static inline void call_chatbox_resetAndClearBuffers_8045F60(Chatbox *chatbox_addr) {
    chatbox_clear_buffers(chatbox_addr);
}

void chatbox_clear_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_clearFlags_3e calls its typed function chatbox_clear_flags directly (C values, no guest registers) */
static inline void call_chatbox_clearFlags_3e(u32 bits, Chatbox *chatbox) {
    chatbox_clear_flags(bits, chatbox);
}

/* chatbox_8041090: per-frame step that hides the chatbox.
 * Returns 1 on the step that finds the box fully closed, else 0. */
u32 chatbox_hide_step(Chatbox *chatbox) {
    u8 boxY;
    u8 openState;

    /* Nothing to do once the hide flag is set */
    if (mask_chatbox_flags_3e(FLAGS_3E_HIDE_CHATBOX, chatbox) != 0) {
        return 0;
    }

    call_chatbox_setflags_3e_chatbox_8041090(FLAGS_3E_UNK_0001, chatbox);
    call_chatbox_resetAndClearBuffers_8045F60(chatbox);
    call_chatbox_setflags_3e_chatbox_8041090(FLAGS_3E_UNK_0008, chatbox);

    /* Wait while the mugshot is still active before closing */
    if (mask_chatbox_flags_3e(FLAGS_3E_MUGSHOT_ACTIVE, chatbox) != 0) {
        return 0;
    }

    /* Close the box: first shrink BoxY, then step OpenState down */
    boxY = chatbox->BoxY;
    if (boxY != 0) {
        chatbox->BoxY = boxY - 1;
        return 0;
    }

    openState = chatbox->OpenState_10;
    if (openState != 0) {
        chatbox->OpenState_10 = openState - 1;
        chatbox->BoxY = 0;
        return 0;
    }

    /* Fully closed: clear the transition flags and set the hide flag */
    chatbox->BoxY = 0;
    call_chatbox_clearFlags_3e(FLAGS_3E_UNK_0008 | FLAGS_3E_UNK_0001, chatbox);
    call_chatbox_setflags_3e_chatbox_8041090(FLAGS_3E_HIDE_CHATBOX, chatbox);
    return 1;
}

Next chatbox_8041090(void) {
    R0 = chatbox_hide_step(G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_closeAndReset_80410F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void chatbox_clear_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_clearFlags_3e calls its typed function chatbox_clear_flags directly (C values, no guest registers) */
static inline void call_chatbox_clearFlags_3e_chatbox_closeAndReset_80410F8(u32 bits, Chatbox *chatbox) {
    chatbox_clear_flags(bits, chatbox);
}

/* Flags cleared on close: the "window open" and "text finished" bits. */
#define CHATBOX_CLOSE_CLEAR_MASK 0x101
/* Open state after close: fully closed. */
#define CHATBOX_STATE_CLOSED 3

/* chatbox_closeAndReset_80410F8: 080410F8-0804110C THUMB, bn6f chatbox.s:2922.
 * Clears the chatbox flags (mask 0x101), marks the chatbox as closed (state 3),
 * and returns 1 in r0. Flags are not outputs; callers do not read them.
 * The flag-clear wrapper takes the chatbox's guest address, so it is passed too. */
static u32 chatbox_close_and_reset(struct Chatbox *box, Chatbox *chatboxAddr) {
    call_chatbox_clearFlags_3e_chatbox_closeAndReset_80410F8(CHATBOX_CLOSE_CLEAR_MASK, chatboxAddr);
    box->OpenState_10 = CHATBOX_STATE_CLOSED;
    return 1;
}

/* inputs: r5 (chatbox), lr. outputs: r0. preserved: r1. */
Next chatbox_closeAndReset_80410F8(void) {
    R0 = chatbox_close_and_reset(G(struct Chatbox, R5), G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_804110C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* chatbox_setflags_3e returns its new flag word in R1. Nothing reads it here and the
 * contract clobbers R1, so the typed caller does not return it. */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_804110C(u32 bits, Chatbox *chatbox) {
    chatbox_set_flags(bits, chatbox);
}

void chatbox_clear_buffers(Chatbox *chatbox_addr);
/* generated wrapper: chatbox_resetAndClearBuffers_8045F60 calls its typed function chatbox_clear_buffers directly (C values, no guest registers) */
static inline void call_chatbox_resetAndClearBuffers_8045F60_chatbox_804110C(Chatbox *chatbox_addr) {
    chatbox_clear_buffers(chatbox_addr);
}

void chatbox_clear_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_clearFlags_3e calls its typed function chatbox_clear_flags directly (C values, no guest registers) */
static inline void call_chatbox_clearFlags_3e_chatbox_804110C(u32 bits, Chatbox *chatbox) {
    chatbox_clear_flags(bits, chatbox);
}

/* Reset the chatbox: clear its buffers, zero its Y position and open state,
 * and leave it flagged as hidden. Always returns 1.
 * The chatbox is passed both as a typed pointer and as the guest address the
 * generated wrappers need. */
static u32 reset_and_hide_chatbox(Chatbox *chatbox, Chatbox *chatbox_addr) {
    call_chatbox_setflags_3e_chatbox_804110C(FLAGS_3E_UNK_0001, chatbox_addr);
    call_chatbox_resetAndClearBuffers_8045F60_chatbox_804110C(chatbox_addr);

    chatbox->BoxY = 0;
    chatbox->OpenState_10 = 0;

    call_chatbox_setflags_3e_chatbox_804110C(FLAGS_3E_HIDE_CHATBOX, chatbox_addr);
    call_chatbox_clearFlags_3e_chatbox_804110C(FLAGS_3E_UNK_0008, chatbox_addr);
    return 1;
}

/* chatbox_804110C(chatbox address in R5) -> result in R0.
 * R2 and R3 are left as the buffer reset leaves them. */
Next chatbox_804110C(void) {
    R0 = reset_and_hide_chatbox(G(Chatbox, R5), G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_E9_newline ── */
/* Number of lines after which the chatbox's flag path is taken instead of loading a line graphic. */
enum { CHATBOX_THIRD_LINE = 3 };

/* Offset of the "box ready" flag field, returned as the line index on the flag path. */
enum { CHATBOX_READY_FLAG_FIELD = oChatbox_Und_8C };

/* Advance the chatbox to the next line. The state byte counts lines in this box;
 * on the third line it sets the ready flag, otherwise it loads the next
 * line-graphic pointer from the table at byte_803FCE4.
 * line_index: the table index, or the ready flag field offset on the flag path.
 * table_offset: the table byte offset, or the extra argument unchanged on the flag path.
 * line_count: the incoming line counter plus one. */
typedef struct {
    u32 line_index;
    u32 table_offset;
    u32 line_count;
} ChatboxNewlineResult;

static ChatboxNewlineResult chatbox_advance_line(u32 extra_arg, u32 line_count_in, Chatbox *chatbox) {
    ChatboxNewlineResult res;
    u32 line_state = chatbox->PrintLine + 1;

    chatbox->PrintLine = line_state;
    chatbox->TileBufferOffset = 0;
    res.line_count = line_count_in + 1;

    if (line_state == CHATBOX_THIRD_LINE) {
        /* Third line: set the ready flag instead of loading a graphic pointer. */
        chatbox->Und_8C = 1;
        res.line_index = CHATBOX_READY_FLAG_FIELD;
        res.table_offset = extra_arg;
    } else {
        u32 index = line_state - 1;
        u32 offset = index << 2;
        chatbox->TextDrawBitPos = byte_803FCE4[offset / sizeof(*byte_803FCE4)];
        res.line_index = index;
        res.table_offset = offset;
    }
    return res;
}

/* chatbox_E9_newline: the adapter reads the arguments, advances the chatbox and writes the results back. */
Next chatbox_E9_newline(void) {
    ChatboxNewlineResult res = chatbox_advance_line(R3, R4, G(Chatbox, R5));
    R0 = 0;
    R2 = res.line_index;
    R3 = res.table_offset;
    R4 = res.line_count;
    RETURN_TO_CALLER();
}

/* ── chatbox_EA_flag ── */
SetEventFlagStep setEventFlagAndAdvanceCursor(u32 eventFlagId, u32 eventCursor);
ChatboxEntryAdvance clear_entry_wait_flag_and_advance(u32 wait_flag, u32 entry_address);
ChatboxFlagStep toggle_entry_flag_and_advance(u32 entry_flag_bitfield, u32 entry_ptr);
ChatboxFlagRangeResult set_chatbox_flag_range(Rec_set_chatbox_flag_range_entry *entry);
ClearedFlags clear_flag_range_from_entry(Rec_clear_flag_range_from_entry_entry *entry);
u32 chatbox_cmd_set_event_flag(const u8 *cmd, const Chatbox *chatbox, u32 *flag_address);
u32 chatbox_add_mail(u32 mail_id, u32 cursor, AddMailResult *list);
u32 chatbox_advance_word(u32 ptr);
ChatboxBbsResult chatbox_advance_cursor(u32 message_flag, u32 cursor);
ChatboxRequestResult add_request_and_advance(u32 request, u32 keptValue, u8 *keptPointer, u32 cursor);

/* What a flag command does: indices of off_8041184, in its order. */
enum {
    FLAG_COMMAND_SET,
    FLAG_COMMAND_CLEAR,
    FLAG_COMMAND_TOGGLE,
    FLAG_COMMAND_SET_RANGE,
    FLAG_COMMAND_CLEAR_RANGE,
    FLAG_COMMAND_SET_FROM_CHATBOX = 6, /* entry 5 is empty */
    FLAG_COMMAND_ADD_MAIL,
    FLAG_COMMAND_SKIP,
    FLAG_COMMAND_ADD_BBS_MESSAGE,
    FLAG_COMMAND_ADD_REQUEST
};

enum { CLEAR_FLAG_RANGE_SIZE = 5 /* bytes of that command */ };

/* One flag command of a chatbox script. */
typedef struct {
    u8 Code;
    u8 Kind;
    u8 ArgumentLow;
    u8 ArgumentHigh;
} ChatboxFlagCommand;

/* What the handlers leave besides the next command; each sets only some of them. */
typedef struct {
    u32 first, second, third;
} FlagCommandLeft;

/* Run one flag command of the script and return the address of the next command. */
static u32 run_flag_command(const ChatboxFlagCommand *command, const Chatbox *chatbox, FlagCommandLeft *left) {
    u32 cursor = (uintptr_t)command;
    u32 argument = (command->ArgumentHigh << 8) | command->ArgumentLow;

    switch (command->Kind) {
    case FLAG_COMMAND_SET: {
        SetEventFlagStep step = setEventFlagAndAdvanceCursor(argument, cursor);
        left->third = step.flagAddress;
        return step.eventCursor;
    }
    case FLAG_COMMAND_CLEAR: {
        ChatboxEntryAdvance step = clear_entry_wait_flag_and_advance(argument, cursor);
        left->third = step.flag_address;
        return step.next_entry;
    }
    case FLAG_COMMAND_TOGGLE: {
        ChatboxFlagStep step = toggle_entry_flag_and_advance(argument, cursor);
        left->third = step.flag_address;
        return step.next_entry;
    }
    case FLAG_COMMAND_SET_RANGE: {
        ChatboxFlagRangeResult range = set_chatbox_flag_range((Rec_set_chatbox_flag_range_entry *)command);
        left->second = range.flag_range.remaining;
        left->third = (uintptr_t)range.flag_range.last_byte;
        return range.next_command;
    }
    case FLAG_COMMAND_CLEAR_RANGE: {
        ClearedFlags cleared = clear_flag_range_from_entry((Rec_clear_flag_range_from_entry_entry *)command);
        left->second = cleared.remaining;
        left->third = cleared.address;
        return cursor + CLEAR_FLAG_RANGE_SIZE;
    }
    case FLAG_COMMAND_SET_FROM_CHATBOX:
        return cursor + chatbox_cmd_set_event_flag((const u8 *)command, chatbox, &left->third);
    case FLAG_COMMAND_ADD_MAIL: {
        AddMailResult list;
        u32 next = chatbox_add_mail(argument, cursor, &list);
        left->first = list.shift_index;
        left->second = A_byte_2006530;
        left->third = list.last_value;
        return next;
    }
    case FLAG_COMMAND_SKIP:
        return chatbox_advance_word(cursor);
    case FLAG_COMMAND_ADD_BBS_MESSAGE: {
        ChatboxBbsResult added = chatbox_advance_cursor(argument, cursor);
        left->second = added.message_log;
        return added.cursor;
    }
    case FLAG_COMMAND_ADD_REQUEST: {
        ChatboxRequestResult added = add_request_and_advance(argument, 0, NULL, cursor);
        left->second = added.append.blockAddr;
        return added.nextCursor;
    }
    default: /* no such command */
        return cursor;
    }
}

/* chatbox_EA_flag(r4 = script, r5 = chatbox) -> r0 = 1, r1 to r3 as the handler leaves them, r4 = next command */
Next chatbox_EA_flag(void) {
    const ChatboxFlagCommand *command = G(ChatboxFlagCommand, R4);
    FlagCommandLeft left = {command->ArgumentLow, off_8041184[command->Kind], R3};
    R4 = run_flag_command(command, G(Chatbox, R5), &left);
    R1 = left.first, R2 = left.second, R3 = left.third;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_setEventFlagAndAdvanceEventCursor_80411B0 ── */
/* Set one event (story progress) flag. */
EventFlagByte story_flag_set(u32 flag);

/* Size in bytes of one entry in the event script. */
enum { EVENT_SCRIPT_ENTRY_SIZE = 4 };

/* Set the event flag with the given id, then step the event cursor forward one event-script entry. */
SetEventFlagStep setEventFlagAndAdvanceCursor(u32 eventFlagId, u32 eventCursor) {
    EventFlagByte flagByte = story_flag_set(eventFlagId);
    SetEventFlagStep step;

    step.flagAddress = flagByte.address;
    step.eventCursor = eventCursor + EVENT_SCRIPT_ENTRY_SIZE;
    return step;
}

/* chatbox_setEventFlagAndAdvanceEventCursor_80411B0: event flag id, event cursor -> advanced event cursor.
 * R3 is taken to be the flag byte's address, as SetEventFlag leaves it. */
Next chatbox_setEventFlagAndAdvanceEventCursor_80411B0(void) {
    SetEventFlagStep step = setEventFlagAndAdvanceCursor(R0, R4);
    R3 = step.flagAddress;
    R4 = step.eventCursor;
    RETURN_TO_CALLER();
}

/* ── chatbox_ClearEntryWaitFlagAndAdvanceEntry_80411BC ── */
/* Size in bytes of one chatbox entry record. */
enum { CHATBOX_ENTRY_BYTES = 4 };

EventFlagByte story_flag_clear(u32 flag);

/* Clear the text-advance event flag for the current chatbox entry, then step the
 * entry pointer past its record. */
ChatboxEntryAdvance clear_entry_wait_flag_and_advance(u32 wait_flag, u32 entry_address) {
    EventFlagByte cleared = story_flag_clear(wait_flag);
    return (ChatboxEntryAdvance){entry_address + CHATBOX_ENTRY_BYTES, cleared.address};
}

/* chatbox_ClearEntryWaitFlagAndAdvanceEntry_80411BC: flag and entry pointer in, advanced entry pointer out */
Next chatbox_ClearEntryWaitFlagAndAdvanceEntry_80411BC(void) {
    ChatboxEntryAdvance advance = clear_entry_wait_flag_and_advance(R0, R4);
    R3 = advance.flag_address;
    R4 = advance.next_entry;
    RETURN_TO_CALLER();
}

/* ── chatbox_80411C8 ── */
EventFlagByte story_flag_toggle(u32 flag);

enum {
    CHATBOX_ENTRY_SIZE_chatbox_80411C8 = 4 /* bytes in one flag-toggle entry */
};

/* Toggle the event flag named by the entry, then step the chatbox
 * entry pointer past the entry. */
ChatboxFlagStep toggle_entry_flag_and_advance(u32 entry_flag_bitfield, u32 entry_ptr) {
    EventFlagByte toggled = story_flag_toggle(entry_flag_bitfield);
    return (ChatboxFlagStep){entry_ptr + CHATBOX_ENTRY_SIZE_chatbox_80411C8, toggled.mask, toggled.address};
}

/* chatbox_80411C8(r0 = entry flag bitfield, r4 = entry pointer) -> r4 */
Next chatbox_80411C8(void) {
    ChatboxFlagStep step = toggle_entry_flag_and_advance(R0, R4);
    R3 = step.flag_address;
    R4 = step.next_entry;
    RETURN_TO_CALLER();
}

/* ── chatbox_80411D4 ── */
AddMailResult add_mail_entry(u32 raw_id);

enum { ADD_MAIL_COMMAND_SIZE = 4 };

/* Script command: put a received mail in the inbox. Returns the cursor behind the command. */
u32 chatbox_add_mail(u32 mail_id, u32 cursor, AddMailResult *list) {
    *list = add_mail_entry(mail_id);
    return cursor + ADD_MAIL_COMMAND_SIZE;
}

/* chatbox_80411D4(r0 = mail id, r4 = cursor) -> r4 = advanced cursor; r1 to r3 as adding the mail leaves them */
Next chatbox_80411D4(void) {
    AddMailResult list;
    R4 = chatbox_add_mail(R0, R4, &list);
    R1 = list.shift_index;
    R2 = A_byte_2006530;
    R3 = list.last_value;
    RETURN_TO_CALLER();
}

/* ── chatbox_80411E0 ── */
enum {
    WORD_BYTES = 4 /* size of one 32-bit word */
};

/* Advance a data pointer by one word. Returns the new pointer. */
u32 chatbox_advance_word(u32 ptr) {
    return ptr + WORD_BYTES;
}

Next chatbox_80411E0(void) {
    R4 = chatbox_advance_word(R4);
    RETURN_TO_CALLER();
}

/* ── chatbox_80411E8 ── */
SetFlagRangeResult set_event_flag_range_SetEventFlagRange(u32 first_flag, u32 count);

enum {
    FLAG_RANGE_COMMAND_SIZE = 5, /* bytes of this command in the script stream */
};

/* chatbox_80411E8: read the 16-bit first flag index (little-endian) and the flag
 * count byte from the script command, set that run of event flags, and advance
 * past the command. */
ChatboxFlagRangeResult set_chatbox_flag_range(Rec_set_chatbox_flag_range_entry *entry) {
    u32 first_flag = entry->unk_02 | (entry->unk_03 << 8);
    u32 flag_count = entry->unk_04;
    ChatboxFlagRangeResult result;

    result.flag_range = set_event_flag_range_SetEventFlagRange(first_flag, flag_count);
    result.next_command = (uintptr_t)entry + FLAG_RANGE_COMMAND_SIZE;
    return result;
}

/* chatbox_80411E8: r4 = script command pointer. Returns it advanced past the command, with flags from
 * that ADD. */
Next chatbox_80411E8(void) {
    u32 entry = R4;
    ChatboxFlagRangeResult r = set_chatbox_flag_range(G(Rec_set_chatbox_flag_range_entry, entry));

    R2 = r.flag_range.remaining;
    R3 = (u32)(uintptr_t)r.flag_range.last_byte;
    R4 = r.next_command;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041200 ── */
ClearedFlags clear_event_flag_range_ClearEventFlagRange(u32 flag, u32 count);

enum {
    CLEAR_FLAGS_COMMAND_SIZE = 5 /* bytes the script pointer advances past this command */
};

/* Reads a 16-bit event flag index (little-endian, at entry+2) and a count byte (entry+4)
 * from the chatbox script, and clears that run of event flags. Returns what the clear
 * left behind for its last flag. */
ClearedFlags clear_flag_range_from_entry(Rec_clear_flag_range_from_entry_entry *entry) {
    u32 firstFlag = entry->unk_02 | (entry->unk_03 << 8);
    u32 flagCount = entry->unk_04;
    return clear_event_flag_range_ClearEventFlagRange(firstFlag, flagCount);
}

Next chatbox_8041200(void) {
    u32 cursor = R4;
    ClearedFlags last = clear_flag_range_from_entry(G(Rec_clear_flag_range_from_entry_entry, R4));
    R2 = last.remaining;
    R3 = last.address;
    R4 = cursor + CLEAR_FLAGS_COMMAND_SIZE;
    RETURN_TO_CALLER();
}

/* ── chatbox_cmdSetEventFlag_8041218 ── */
EventFlagByte story_flag_set(u32 flag);

/* Layout of the "set event flag" script command. */
enum {
    SET_EVENT_FLAG_CMD_PARAM_POS = 2, /* byte naming which text parameter holds the flag */
    SET_EVENT_FLAG_CMD_SIZE = 3
};

/* Set the event flag whose number is stored in the chatbox text parameter chosen
 * by the command. Returns the command's length so the script can move past it,
 * and gives back the address of the changed flag byte through flag_address. */
u32 chatbox_cmd_set_event_flag(const u8 *cmd, const Chatbox *chatbox, u32 *flag_address) {
    u32 param_index = cmd[SET_EVENT_FLAG_CMD_PARAM_POS];
    EventFlagByte flag_byte = story_flag_set((&chatbox->TextParam1)[param_index]);
    *flag_address = flag_byte.address;
    return SET_EVENT_FLAG_CMD_SIZE;
}

/* chatbox_cmdSetEventFlag_8041218: r4 = command pointer, r5 = chatbox -> r4 advanced past the command,
 * r3 = address of the flag's byte, as SetEventFlag leaves it. */
Next chatbox_cmdSetEventFlag_8041218(void) {
    u32 flag_address;
    R4 += chatbox_cmd_set_event_flag(G(u8, R4), G(Chatbox, R5), &flag_address);
    R3 = flag_address;
    RETURN_TO_CALLER();
}

/* ── chatbox_804122C ── */
BbsAddResult add_bbs_message(u32 flag);

enum {
    BBS_CURSOR_STEP = 4 /* bytes the cursor advances per message */
};

/* Record the chatbox's message on its BBS board, then advance the cursor by one entry. */
ChatboxBbsResult chatbox_advance_cursor(u32 message_flag, u32 cursor) {
    BbsAddResult added = add_bbs_message(message_flag);
    return (ChatboxBbsResult){cursor + BBS_CURSOR_STEP, added.messageLog};
}

/* chatbox_804122C(r0 = message flag, r4 = cursor) -> r4 = advanced cursor. */
Next chatbox_804122C(void) {
    u32 cursor_in = R4;
    ChatboxBbsResult result = chatbox_advance_cursor(R0, cursor_in);
    R2 = result.message_log;
    R4 = result.cursor;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041238 ── */
RequestAppend append_request(u32 requestPtr, u32 entryR3, u8 *entryR7);

enum {
    CHATBOX_CURSOR_STEP = 4, /* bytes the caller's cursor moves past one request */
};

/* Register one BBS request and advance the caller's cursor past it. */
ChatboxRequestResult add_request_and_advance(u32 request, u32 keptValue, u8 *keptPointer, u32 cursor) {
    ChatboxRequestResult result;

    result.append = append_request(request, keptValue, keptPointer);
    result.nextCursor = cursor + CHATBOX_CURSOR_STEP;
    return result;
}

Next chatbox_8041238(void) {
    u32 cursor = R4;
    ChatboxRequestResult r = add_request_and_advance(R0, R3, G(u8, R7), cursor);
    R2 = r.append.blockAddr;
    R4 = r.nextCursor;
    RETURN_TO_CALLER();
}

/* ── chatbox_EB_option ── */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);

enum {
    CHOICE_BOX_YX = 0xA /* BoxYX value set when a choice is added */
};

/* One entry of the chatbox's choice list, layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 pad_01[3];
    u8 unk_04;
    u8 unk_05;
    u8 pad_06[2];
    u32 TileBufferOffset;
    u8 GfxLoadState;
    u8 pad_0D[3];
} ChatboxChoiceSlot;

/* The chatbox's choice list: the entry count (accessed here as a word) and the entries,
 * layout as this function uses it. */
typedef struct {
    u8 pad_00[0x80];
    u32 ChoiceSlotCount;
    u8 pad_84[0x1C];
    ChatboxChoiceSlot ChoiceSlots[];
} ChatboxChoiceList;

typedef struct {
    u32 gfxStateOffset;   /* offset from the chatbox of the new entry's gfx-load-state byte */
    u32 tileBufferOffset; /* word copied into the new entry */
} ChatboxEbOptionResult;

/* Add one entry to the chatbox's option list. The three parameter bytes of the
 * option definition and the chatbox's tile buffer offset are copied into the next
 * free slot, the entry count is bumped, the choice cursor is reset, and the box's
 * gfx-load-state byte is copied into the slot. */
static ChatboxEbOptionResult chatbox_eb_option_run(const Rec_chatbox_eb_option_run_optionDef *optionDef,
                                                   Chatbox *chatbox) {
    ChatboxEbOptionResult res;

    chatbox_set_flags(FLAGS_3E_UNK_0010, chatbox);
    chatbox->WaitTimer = CHOICE_BOX_YX;

    ChatboxChoiceList *list = (ChatboxChoiceList *)chatbox;
    u32 count = list->ChoiceSlotCount;
    ChatboxChoiceSlot *slot = &list->ChoiceSlots[count];

    slot->unk_00 = optionDef->unk_01;
    slot->unk_04 = optionDef->unk_02;
    slot->unk_05 = optionDef->unk_03;

    u32 tileBufferOffset = chatbox->TileBufferOffset;
    slot->TileBufferOffset = tileBufferOffset;

    count++;
    list->ChoiceSlotCount = count;
    chatbox->ChoicesPageTag = count;
    chatbox->ChoiceCursorPos = 0;
    slot->GfxLoadState = chatbox->PrintLine;

    res.gfxStateOffset = &slot->GfxLoadState - (u8 *)chatbox;
    res.tileBufferOffset = tileBufferOffset;
    return res;
}

Next chatbox_EB_option(void) {
    ChatboxEbOptionResult res = chatbox_eb_option_run(G(Rec_chatbox_eb_option_run_optionDef, R4), G(Chatbox, R5));
    R0 = 1;
    R2 = res.gfxStateOffset;
    R3 = res.tileBufferOffset;
    R4 += sizeof(Rec_chatbox_eb_option_run_optionDef);
    RETURN_TO_CALLER();
}

/* ── chatbox_EC_label ── */
/* Script entry layout: [opcode][kind][count]. */
enum {
    ENTRY_KIND_INDEX = 1,
    ENTRY_COUNT_INDEX = 2,
    ENTRY_KIND_SINGLE_TILES = 1,
    TILE_STEP_PER_COUNT = 8,
    ENTRY_SIZE = 3
};

/* Advances the chatbox tile cursor for one script entry and returns the new
 * tile buffer offset. Entry kind 1 moves by `count` tiles; any other kind moves by
 * `count * 8`. The per-step delta for Unk_7C is four times the tile step. */
static u32 advance_tile_cursor(const u8 *entry, Chatbox *chatbox) {
    u32 kind = entry[ENTRY_KIND_INDEX];
    u32 count = entry[ENTRY_COUNT_INDEX];
    u32 tile_step;

    if (kind == ENTRY_KIND_SINGLE_TILES) {
        tile_step = count;
    } else {
        tile_step = count * TILE_STEP_PER_COUNT;
    }

    chatbox->TileBufferOffset += tile_step;
    chatbox->TextDrawBitPos += tile_step << 2;

    return chatbox->TileBufferOffset;
}

/* chatbox_EC_label: r4 = script pointer, r5 = chatbox struct.
 * Returns r0 = 1, r2 = new tile buffer offset, r4 = script pointer advanced past the entry. */
Next chatbox_EC_label(void) {
    R2 = advance_tile_cursor(G(u8, R4), G(Chatbox, R5));
    R4 += ENTRY_SIZE;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_ED_select ── */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
void chatbox_clear_flags(u32 bits, Chatbox *chatbox);
u32 mask_chatbox_flags_3e(u32 bits, const Chatbox *chatbox);
u32 clear_eflags_bits(u32 mask);
void chatbox_or_eFlags2009F38(u32 bits);
void chatbox_clear_buffers(Chatbox *chatbox);
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
EdSelectOamArgs chatbox_ed_select_load_frame(Chatbox *chatbox);

/* One record per menu choice; layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u16 Neighbors; /* one target choice nibble per D-pad direction */
    u8 pad_06[2];
    u32 TileBufferOffset;
    u8 PrintLine; /* box setting used while drawing this choice */
    u8 pad_0D[3];
} EdSelectChoice;

/* The parts of the chatbox used by the choice menu; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x64];
    u32 TextScriptTimerWord; /* the script timer and the halfword after it, cleared together */
    u8 pad_68[0x18];
    u32 ChoiceCount;
    u8 pad_84[0x1C];
    EdSelectChoice Choices[];
} EdSelectChatbox;

enum {
    /* values of the command state */
    SELECT_STATE_INIT = 0,
    SELECT_STATE_CHOOSING = 1,
    SELECT_STATE_CLOSING = 2,

    /* bytes of the script command */
    SCRIPT_LENGTH = 1,
    SCRIPT_FLAGS = 2,
    SCRIPT_OPTION_SCRIPTS = 3, /* one script index per choice */

    /* bits of the command's flag byte */
    SCRIPT_DEFAULT_CHOICE_MASK = 0x0F,
    SCRIPT_FLAG_CANCEL_EXITS = 0x20,
    SCRIPT_FLAG_CANCEL_DISABLED = 0x40,
    SCRIPT_FLAG_NEW_TEXTBOX = 0x80,

    NO_OPTION_SCRIPT = 0xFF,

    /* chatbox flags */
    CHOICE_CLOSE_CLEARED_FLAGS = 0x50,
    CHATBOX_FLAG_MENU_MUTED = 0x80,

    /* chatbox event flags */
    EVENT_CHOICE_INDEX_MASK = 0x07,
    EVENT_LAST_CHOICE = 0x10,
    EVENT_CHOICE_DONE = 0x20,
    EVENT_CHOICE_CANCELLED = 0x100,

    /* buttons */
    ED_KEY_A = 0x01,
    ED_KEY_B = 0x02,
    ED_KEY_DPAD = 0xF0,

    /* neighbor table of a choice */
    NEIGHBOR_FIRST_SHIFT = 12,
    NEIGHBOR_BITS = 4,
    NEIGHBOR_MASK = 0x0F,

    /* where the choice records sit in the chatbox */
    CHOICE_RECORDS_OFFSET = 0xA0,
    CHOICE_TILES_FIELD_OFFSET = 8,

    MOVE_SOUND_PARAM = 0x6C,
    TEXT_RESUME_DELAY = 4,
    CLOSE_DELAY_FRAMES = 3
};

typedef struct {
    u32 finished;           /* 1 when the player backed out and the script should move on */
    u32 sound_param;        /* leftover scratch value, also handed to the sound effects */
    u32 pushed_value;       /* saved and restored by the original */
    const u8 *script;       /* script command pointer, possibly advanced */
    u32 tested_mask;        /* leftover D-pad mask */
    u32 tiles_field_offset; /* offset of the starting choice's tile field */
} EdSelectResult;

static EdSelectChatbox *choice_menu(Chatbox *chatbox) {
    return (EdSelectChatbox *)chatbox;
}

/* Draw using the choice's box settings. Returns the layer of the queued sprite. */
static u32 draw_choice(Chatbox *chatbox, const EdSelectChoice *choice) {
    u32 choice_line = choice->PrintLine;
    u32 saved_line = chatbox->PrintLine;
    u32 layer;

    chatbox->PrintLine = choice_line;
    layer = chatbox_ed_select_load_frame(chatbox).layer;
    chatbox->PrintLine = saved_line;
    return layer;
}

/* Move the cursor according to the newly pressed D-pad direction. */
static void move_choice_cursor(Chatbox *chatbox, u32 neighbors, u32 *sound_param, u32 *tested_mask) {
    u32 keys = chatbox->JoypadDown;
    const u16 *key_table = byte_8041484;
    s32 shift;

    for (shift = NEIGHBOR_FIRST_SHIFT; shift >= 0; shift -= NEIGHBOR_BITS) {
        u32 key = *key_table;
        if (key & keys) {
            u32 new_pos, old_pos;

            /* consume the D-pad bits */
            chatbox->JoypadDown = keys & ~ED_KEY_DPAD;
            new_pos = (neighbors >> shift) & NEIGHBOR_MASK;
            old_pos = chatbox->ChoiceCursorPos;
            chatbox->ChoiceCursorPos = new_pos;
            *sound_param = (uintptr_t)key_table;
            *tested_mask = ED_KEY_DPAD;
            if (new_pos != old_pos) {
                chatbox->WaitTimer = 0;
                *sound_param = MOVE_SOUND_PARAM;
                play_sound_effect(chatbox->CursorSoundId, MOVE_SOUND_PARAM);
            }
            return;
        }
        *tested_mask = key;
        key_table += 1;
    }
    *sound_param = (uintptr_t)key_table;
}

/* Close the menu and run the script picked by the chosen option. */
static void confirm_choice(Chatbox *chatbox, EdSelectResult *result) {
    u32 script_id;

    chatbox_clear_flags(CHOICE_CLOSE_CLEARED_FLAGS, chatbox);
    clear_eflags_bits(EVENT_CHOICE_INDEX_MASK);
    chatbox_or_eFlags2009F38(chatbox->ChoiceCursorPos);

    if (chatbox->ChoiceCursorPos == chatbox->ChoiceSlotCount - 1) {
        chatbox_or_eFlags2009F38(EVENT_LAST_CHOICE);
    }

    script_id = result->script[chatbox->ChoiceCursorPos + SCRIPT_OPTION_SCRIPTS];
    if (script_id == NO_OPTION_SCRIPT) {
        /* no script for this option: skip past the command */
        u32 length = result->script[SCRIPT_LENGTH];
        u32 flags = result->script[SCRIPT_FLAGS];

        result->script += length;
        result->sound_param = SCRIPT_FLAG_NEW_TEXTBOX;
        if (flags & SCRIPT_FLAG_NEW_TEXTBOX) {
            chatbox_clear_buffers(chatbox);
            choice_menu(chatbox)->TextScriptTimerWord = 0;
            chatbox->ScriptYieldFlag = 1;
            chatbox->TextScriptCursorPtr = (uintptr_t)result->script;
            chatbox->CurrTextScriptPtr = (uintptr_t)result->script;
        }
    } else {
        u32 unused_output;

        result->script = (const u8 *)chatbox_config(chatbox, script_id, &unused_output);
    }

    chatbox->CommandState = SELECT_STATE_INIT;
    chatbox->PrintDelay = TEXT_RESUME_DELAY;
    chatbox_or_eFlags2009F38(EVENT_CHOICE_DONE);
}

/* B button: skip the menu, or jump to the last option, depending on the command's flags. */
static void cancel_choice(Chatbox *chatbox, EdSelectResult *result) {
    u32 flags = result->script[SCRIPT_FLAGS];

    if (flags & SCRIPT_FLAG_CANCEL_EXITS) {
        /* cancelling leaves the menu immediately */
        chatbox_or_eFlags2009F38(EVENT_CHOICE_CANCELLED | EVENT_CHOICE_DONE | EVENT_LAST_CHOICE);
        result->sound_param = SCRIPT_FLAG_CANCEL_EXITS;
        result->script += result->script[SCRIPT_LENGTH];
        result->finished = 1;
        return;
    }

    if (!(flags & SCRIPT_FLAG_CANCEL_DISABLED)) {
        /* select the last option and start closing */
        u32 count;

        chatbox_or_eFlags2009F38(EVENT_CHOICE_CANCELLED | EVENT_LAST_CHOICE);
        clear_eflags_bits(EVENT_CHOICE_INDEX_MASK);
        count = choice_menu(chatbox)->ChoiceCount;
        chatbox->ChoicesPageTag = count;
        chatbox->ChoiceCursorPos = count - 1;
        chatbox_or_eFlags2009F38(count - 1);
        if (mask_chatbox_flags_3e(CHATBOX_FLAG_MENU_MUTED, chatbox) == 0) {
            play_sound_effect(chatbox->CancelSoundId, SCRIPT_FLAG_CANCEL_DISABLED);
        }
        chatbox->CommandState = SELECT_STATE_CLOSING;
        chatbox->WaitTimer = CLOSE_DELAY_FRAMES;
        chatbox_clear_flags(FLAGS_3E_UNK_0010, chatbox);
    }

    result->sound_param = draw_choice(chatbox, &choice_menu(chatbox)->Choices[chatbox->ChoiceCursorPos]);
}

/* Redraw the highlighted choice. Returns the layer of the queued sprite. */
static u32 refresh_choice(Chatbox *chatbox) {
    const EdSelectChoice *choice = &choice_menu(chatbox)->Choices[chatbox->ChoiceCursorPos];

    chatbox->TileBufferOffset = choice->TileBufferOffset;
    return draw_choice(chatbox, choice);
}

/* Text script "ED select" command: run one frame of the choice menu. */
static EdSelectResult run_ed_select(const u8 *script, Chatbox *chatbox, u32 tested_mask, u32 pushed_value) {
    EdSelectResult result;
    u32 cursor, neighbors, state;

    result.finished = 0;
    result.pushed_value = pushed_value;
    result.script = script;
    result.tested_mask = tested_mask;

    chatbox_set_flags(FLAGS_3E_UNK_0001, chatbox);

    cursor = chatbox->ChoiceCursorPos;
    result.sound_param = sizeof(EdSelectChoice) * cursor;
    result.tiles_field_offset = CHOICE_RECORDS_OFFSET + sizeof(EdSelectChoice) * cursor + CHOICE_TILES_FIELD_OFFSET;
    neighbors = choice_menu(chatbox)->Choices[cursor].Neighbors;

    if (chatbox->CommandState != SELECT_STATE_CLOSING) {
        move_choice_cursor(chatbox, neighbors, &result.sound_param, &result.tested_mask);
    }

    state = chatbox->CommandState;

    /* count down the delay before acting on the menu */
    if (state != SELECT_STATE_INIT && chatbox->WaitTimer != 0) {
        chatbox->WaitTimer--;
        result.sound_param = refresh_choice(chatbox);
        return result;
    }

    if (state == SELECT_STATE_CHOOSING) {
        u32 buttons = chatbox->JoypadPressed;

        if (buttons & ED_KEY_A) {
            if (mask_chatbox_flags_3e(CHATBOX_FLAG_MENU_MUTED, chatbox) == 0) {
                play_sound_effect(chatbox->Unk_6E, result.sound_param); /* confirm sound */
            }
            confirm_choice(chatbox, &result);
        } else if (buttons & ED_KEY_B) {
            cancel_choice(chatbox, &result);
        } else {
            result.sound_param = refresh_choice(chatbox);
        }
    } else if (state == SELECT_STATE_CLOSING) {
        confirm_choice(chatbox, &result);
    } else {
        /* first frame: apply the command's default choice, if it has one */
        u32 default_pos = result.script[SCRIPT_FLAGS] & SCRIPT_DEFAULT_CHOICE_MASK;

        if (default_pos != 0) {
            chatbox->ChoiceCursorPos = default_pos;
        }
        chatbox->CommandState = SELECT_STATE_CHOOSING;
        chatbox_set_flags(FLAGS_3E_UNK_0010, chatbox);
    }
    return result;
}

/* chatbox_ED_select(r4 = script pointer, r5 = chatbox) -> r0, r2, r4, r6, r7; r3 is preserved */
Next chatbox_ED_select(void) {
    EdSelectResult result = run_ed_select(G(const u8, R4), G(Chatbox, R5), R6, R3);
    R0 = result.finished;
    R2 = result.sound_param;
    R3 = result.pushed_value;
    R4 = (u32)(uintptr_t)result.script;
    R6 = result.tested_mask;
    R7 = result.tiles_field_offset;
    RETURN_TO_CALLER();
}

/* ── chatbox_EE_pause ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_set_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_setflags_3e calls its typed function chatbox_set_flags directly (C values, no guest registers) */
static inline void call_chatbox_setflags_3e_chatbox_EE_pause(u32 bits, Chatbox *chatbox) {
    chatbox_set_flags(bits, chatbox);
}

void chatbox_clear_flags(u32 bits, Chatbox *chatbox);
/* generated wrapper: chatbox_clearFlags_3e calls its typed function chatbox_clear_flags directly (C values, no guest registers) */
static inline void call_chatbox_clearFlags_3e_chatbox_EE_pause(u32 bits, Chatbox *chatbox) {
    chatbox_clear_flags(bits, chatbox);
}

void chatbox_or_eFlags2009F38(u32 bits);
EventFlagByte story_flag_test(u32 flag);

/* chatbox_EE_pause (080414A8, THUMB, bn6f chatbox.s:3507).
 * Script opcode that holds the chatbox until a condition is met. The command byte selects the
 * condition. The status is 0 while still pausing, 1 once finished and the script has advanced. */

enum {
    PAUSE_CMD_LOCK_EFLAGS = 0xFF,  /* lock the box and set an eFlags 2009F38 bit */
    PAUSE_CMD_WAIT_FLAG_SET = 2,   /* wait until the event flag in the operand is set */
    PAUSE_CMD_WAIT_SCRIPT_VAR = 3, /* wait until a cutscene var equals a value */
    PAUSE_CMD_WAIT_FLAG_CLEAR = 4, /* wait until the event flag in the operand is clear */
    PAUSE_LOCK_EFLAGS_BIT = 0x8,   /* eFlags 2009F38 bit set by the lock command */
    PAUSE_STILL_WAITING = 0,
    PAUSE_FINISHED = 1,
    PAUSE_COUNTDOWN_STARTED = 1 /* command state once the wait timer is loaded */
};

/* Cutscene state, layout as this function uses it: the script variables. */
typedef struct {
    u8 pad_00[oCutsceneState_CutsceneScriptVars];
    u8 ScriptVars[];
} CutsceneScriptVarsRecord;

typedef struct {
    u32 status;                            /* PAUSE_STILL_WAITING or PAUSE_FINISHED */
    u32 varAddress;                        /* address of the cutscene var, if one was checked */
    u32 flagArray;                         /* start of the event flag array, if a flag was tested */
    Rec_chatbox_pause_step_script *script; /* script read pointer */
} ChatboxPauseResult;

/* Little-endian u16 operand of the pause command. */
static u16 pause_operand_u16(Rec_chatbox_pause_step_script *script) {
    return script->unk_02 | (script->unk_03 << 8);
}

/* Keep the box locked and keep waiting, with the script unchanged. */
static ChatboxPauseResult pause_hold(Chatbox *chatbox, ChatboxPauseResult result) {
    call_chatbox_setflags_3e_chatbox_EE_pause(FLAGS_3E_UNK_0001, chatbox);
    result.status = PAUSE_STILL_WAITING;
    return result;
}

/* Release the box, clear the state, and advance past this command. */
static ChatboxPauseResult pause_finish(Chatbox *chatbox, ChatboxPauseResult result) {
    call_chatbox_clearFlags_3e_chatbox_EE_pause(FLAGS_3E_UNK_0001, chatbox);
    chatbox->CommandState = 0;
    result.status = PAUSE_FINISHED;
    result.script++;
    return result;
}

/* Lock the box and set the eFlags 2009F38 bit, then wait. */
static ChatboxPauseResult pause_lock_eflags(Chatbox *chatbox, ChatboxPauseResult result) {
    call_chatbox_setflags_3e_chatbox_EE_pause(FLAGS_3E_UNK_0001, chatbox);
    chatbox_or_eFlags2009F38(PAUSE_LOCK_EFLAGS_BIT);
    result.status = PAUSE_STILL_WAITING;
    return result;
}

/* Finish once the event flag is set, otherwise keep waiting. */
static ChatboxPauseResult pause_wait_flag_set(Chatbox *chatbox, ChatboxPauseResult result) {
    EventFlagByte flag = story_flag_test(pause_operand_u16(result.script));
    result.flagArray = flag.array;
    if (flag.value & flag.mask) {
        return pause_finish(chatbox, result);
    }
    return pause_hold(chatbox, result);
}

/* Finish once the event flag is clear, otherwise keep waiting. */
static ChatboxPauseResult pause_wait_flag_clear(Chatbox *chatbox, ChatboxPauseResult result) {
    EventFlagByte flag = story_flag_test(pause_operand_u16(result.script));
    result.flagArray = flag.array;
    if ((flag.value & flag.mask) == 0) {
        return pause_finish(chatbox, result);
    }
    return pause_hold(chatbox, result);
}

/* Finish once the selected cutscene var equals the expected value, otherwise keep waiting. */
static ChatboxPauseResult pause_wait_script_var(Chatbox *chatbox, ChatboxPauseResult result) {
    CutsceneScriptVarsRecord *vars = (CutsceneScriptVarsRecord *)eToolkit.CutsceneStatePtr;
    u8 *scriptVar = &vars->ScriptVars[result.script->unk_02];
    u8 expected = result.script->unk_03;

    result.varAddress = (uintptr_t)scriptVar;
    if (*scriptVar == expected) {
        return pause_finish(chatbox, result);
    }
    return pause_hold(chatbox, result);
}

/* Countdown: on the first pass, load the timer from the operand and mark the state as
 * started. Each pass decrements the timer and waits. When it reaches zero, finish. */
static ChatboxPauseResult pause_countdown(Chatbox *chatbox, ChatboxPauseResult result) {
    u16 timer;

    call_chatbox_setflags_3e_chatbox_EE_pause(FLAGS_3E_UNK_0001, chatbox);
    if (chatbox->CommandState == 0) {
        chatbox->WaitTimer = pause_operand_u16(result.script);
        chatbox->CommandState = PAUSE_COUNTDOWN_STARTED;
    }

    timer = chatbox->WaitTimer;
    if (timer == 0) {
        return pause_finish(chatbox, result);
    }
    chatbox->WaitTimer = timer - 1;
    result.status = PAUSE_STILL_WAITING;
    return result;
}

/* Dispatch on the command byte. */
static ChatboxPauseResult chatbox_pause_step(Rec_chatbox_pause_step_script *script, Chatbox *chatbox, u32 varAddress,
                                             u32 flagArray) {
    ChatboxPauseResult result = {PAUSE_STILL_WAITING, varAddress, flagArray, script};
    u32 command = script->unk_01;

    if (command == PAUSE_CMD_LOCK_EFLAGS) {
        return pause_lock_eflags(chatbox, result);
    }
    if (command == PAUSE_CMD_WAIT_FLAG_SET) {
        return pause_wait_flag_set(chatbox, result);
    }
    if (command == PAUSE_CMD_WAIT_SCRIPT_VAR) {
        return pause_wait_script_var(chatbox, result);
    }
    if (command == PAUSE_CMD_WAIT_FLAG_CLEAR) {
        return pause_wait_flag_clear(chatbox, result);
    }

    /* Other commands: run the countdown when JumpTableOffset_11 is set or the
     * command is 0. Otherwise finish immediately. */
    if (chatbox->JumpTableOffset_11 != 0 || command == 0) {
        return pause_countdown(chatbox, result);
    }
    return pause_finish(chatbox, result);
}

Next chatbox_EE_pause(void) {
    ChatboxPauseResult res = chatbox_pause_step(G(Rec_chatbox_pause_step_script, R4), G(Chatbox, R5), R2, R3);
    R0 = res.status;
    R2 = res.varAddress;
    R3 = res.flagArray;
    R4 = (u32)(uintptr_t)res.script;
    RETURN_TO_CALLER();
}

/* ── chatbox_EF_checkflag ── */
/*
 * chatbox script-command dispatcher (0x0804156C).
 *
 * The chatbox work area (r4) holds a command opcode at offset 1. This function
 * looks the opcode up in the handler table jt_ctrl_8041580 and jumps to the
 * matching handler, leaving r0 = table entry and r1 = opcode*4 for the callee.
 * It is a tail call in disguise: `mov lr, pc` points back at the `pop {pc}`,
 * so the handler returns straight to this function's caller, and every register
 * and flag as the handler leaves them becomes this function's result.
 */

/* register form: calls the chatbox script handlers outside this file (the targets
 * of jt_ctrl_8041580), which have no typed C interface yet. The callee runs with
 * this function's register state; its r0..r12 and flags at return are what the
 * caller of chatbox_EF_checkflag must see, which no typed interface can express. */
static void chatbox_dispatch_command(Rec_chatbox_dispatch_command_ctx *ctx) {
    u32 cmd = LD8((u32)(uintptr_t)ctx + 1);        /* opcode byte selects the handler */
    u32 entry = LD32(A_jt_ctrl_8041580 + cmd * 4); /* handler address | 1, as the original leaves it in r0 */

    R0 = entry;
    R1 = cmd * 4; /* r1 as the original leaves it for the callee */

    switch (cmd) {
    case 0:
        GUEST_CALL(chatbox_804171C);
        break;
    case 1:
        GUEST_CALL(chatbox_cmdRunScriptByGameProgress_8041748);
        break;
    case 2:
        GUEST_CALL(chatbox_80416C4);
        break;
    case 3:
        GUEST_CALL(chatbox_8041774);
        break;
    case 4:
        GUEST_CALL(chatbox_80416F0);
        break;
    case 5:
        GUEST_CALL(chatbox_stepScriptEntry_80417A4);
        break;
    case 6:
        GUEST_CALL(chatbox_80417C0);
        break;
    case 7:
        GUEST_CALL(chatbox_80417E4);
        break;
    case 8:
    case 9:
    case 42:
        GUEST_CALL(chatbox_evaluateChipScript_8041818);
        break;
    case 10:
    case 11:
    case 12:
    case 13:
        GUEST_CALL(chatbox_8042A9C);
        break;
    case 14:
    case 15:
    case 16:
    case 17:
        GUEST_CALL(chatbox_8042B38);
        break;
    case 18:
    case 19:
    case 20:
    case 21:
        GUEST_CALL(chatbox_8042C18);
        break;
        /* slots 22-25, 31, 35-39, 44, 45, 48 and 58 are empty (0) in the table;
         * they are never dispatched on real game states, so nothing is called. */
    case 26:
        GUEST_CALL(chatbox_80418CC);
        break;
    case 27:
    case 28:
    case 29:
    case 30:
        GUEST_CALL(chatbox_8043A5C);
        break;
    case 32:
        GUEST_CALL(chatbox_8041904);
        break;
    case 33:
        GUEST_CALL(chatbox_8041944);
        break;
    case 34:
        GUEST_CALL(chatbox_processScriptEntry_80419D0);
        break;
    case 40:
        GUEST_CALL(chatbox_8041694);
        break;
    case 41:
        GUEST_CALL(chatbox_8041670);
        break;
    case 43:
        GUEST_CALL(chatbox_8041964);
        break;
    case 46:
        GUEST_CALL(chatbox_804198C);
        break;
    case 47:
        GUEST_CALL(chatbox_startCurNaviScript_80419B4);
        break;
    case 49:
        GUEST_CALL(chatbox_80419F8);
        break;
    case 50:
        GUEST_CALL(chatbox_8041A28);
        break;
    case 51:
        GUEST_CALL(chatbox_8041A4C);
        break;
    case 52:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
        GUEST_CALL(chatbox_8041A7C);
        break;
    case 59:
        GUEST_CALL(chatbox_8041ABC);
        break;
    default:
        /* out-of-range opcodes would read past the table in the original and
         * jump to garbage; unreachable in practice. */
        break;
    }
}

/* chatbox_EF_checkflag: dispatch the chatbox script command in [r4+1].
 * Everything the caller sees afterwards (all registers, flags) is whatever the
 * dispatched handler left behind, so the adapter only forwards r4 and returns. */
Next chatbox_EF_checkflag(void) {
    chatbox_dispatch_command(G(Rec_chatbox_dispatch_command_ctx, R4));
    RETURN_TO_CALLER();
}
