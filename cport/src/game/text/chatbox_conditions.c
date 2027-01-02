/*
 * text/chatbox_conditions.c
 * Text script commands that choose the next text by flags, items, chips, stats or progress.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── chatbox_8041670 ── */
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

enum {
    NO_SCRIPT_chatbox_8041670 = 0xFF /* script ID of a table entry that has no text script */
};

typedef struct {
    u32 script_value; /* the script ID if skipped, else what starting the script leaves */
    Rec_run_chatbox_entry_chatbox_8041670_entry *next; /* script position to continue from */
    bool started;                                      /* a text script was started */
    bool skip_carry;                                   /* carry of stepping past a skipped entry, false if started */
    bool skip_overflow;                                /* signed overflow of that step, false if started */
} ChatboxLookupResult;

/* Looks up the text script for a script entry. The entry's third byte indexes a
 * table of pointers, each pointing at a script ID byte. An ID of NO_SCRIPT_chatbox_8041670 skips
 * the 3-byte entry; any other ID is started in the chatbox. */
static ChatboxLookupResult run_chatbox_entry_chatbox_8041670(Rec_run_chatbox_entry_chatbox_8041670_entry *entry,
                                                             Chatbox *chatbox) {
    ChatboxLookupResult result;

    u8 *script_id_slot = off_8043C84[entry->unk_02];
    u32 script_id = *script_id_slot;

    if (script_id == NO_SCRIPT_chatbox_8041670) {
        u32 entry_address = (uintptr_t)entry;
        u32 next_address = (uintptr_t)(entry + 1);

        result.script_value = script_id;
        result.next = entry + 1;
        result.started = false;
        result.skip_carry = next_address < entry_address;
        result.skip_overflow = ((~(entry_address ^ sizeof(*entry)) & (entry_address ^ next_address)) >> 31) != 0;
        return result;
    }

    result.next = chatbox_config(chatbox, script_id, &result.script_value);
    result.started = true;
    result.skip_carry = false;
    result.skip_overflow = false;
    return result;
}

/* chatbox_8041670(r4 = entry, r5 = chatbox, lr) -> r0 = 1 */
Next chatbox_8041670(void) {
    ChatboxLookupResult result =
        run_chatbox_entry_chatbox_8041670(G(Rec_run_chatbox_entry_chatbox_8041670_entry, R4), G(Chatbox, R5));
    R4 = (u32)(uintptr_t)result.next;
    cpu.c = result.skip_carry | (result.started & CARRY_FLAG());
    cpu.v = result.skip_overflow | (result.started & OVERFLOW_FLAG());
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041694 ── */
EventFlagRange test_event_flag_range(u32 flag, u32 count);
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

/* layout of the 7-byte "show textbox" command */
enum {
    SHOW_TEXTBOX_FLAG_LOW = 2,
    SHOW_TEXTBOX_FLAG_HIGH = 3,
    SHOW_TEXTBOX_FLAG_COUNT = 4,
    SHOW_TEXTBOX_ALL_SET_SLOT = 5,
    SHOW_TEXTBOX_NOT_ALL_SET_SLOT = 6,
    SHOW_TEXTBOX_COMMAND_SIZE = 7,
    SHOW_TEXTBOX_NO_SCRIPT = 0xFF
};

typedef struct {
    u32 status;
    u32 slot_offset;
    u32 last_flag_byte; /* address of the byte holding the last event flag tested */
    const u8 *script_cursor;
} chatbox_select_result;

/* Choose a text script according to a range of consecutive event flags. */
static chatbox_select_result chatbox_select_script(const u8 *command, Chatbox *chatbox) {
    u32 first_flag = (command[SHOW_TEXTBOX_FLAG_HIGH] << 8) | command[SHOW_TEXTBOX_FLAG_LOW];
    u32 flag_count = command[SHOW_TEXTBOX_FLAG_COUNT];
    EventFlagRange flags = test_event_flag_range(first_flag, flag_count);
    u32 slot_offset;
    const u8 *script_cursor;

    if (flags.allSet) {
        slot_offset = SHOW_TEXTBOX_ALL_SET_SLOT;
    } else {
        slot_offset = SHOW_TEXTBOX_NOT_ALL_SET_SLOT;
    }

    u32 script_id = command[slot_offset];

    if (script_id != SHOW_TEXTBOX_NO_SCRIPT) {
        u32 unused_config_output;
        script_cursor = (const u8 *)chatbox_config(chatbox, script_id, &unused_config_output);
    } else {
        /* An empty slot skips the entire show-textbox command. */
        script_cursor = command + SHOW_TEXTBOX_COMMAND_SIZE;
    }

    return (chatbox_select_result){
        .status = 1, .slot_offset = slot_offset, .last_flag_byte = flags.lastByte, .script_cursor = script_cursor};
}

/* chatbox_8041694: r4 = script cursor, r5 = chatbox context */
Next chatbox_8041694(void) {
    chatbox_select_result result = chatbox_select_script(G(u8, R4), G(Chatbox, R5));
    R0 = result.status;
    R2 = result.slot_offset;
    R3 = result.last_flag_byte;
    R4 = (u32)(uintptr_t)result.script_cursor;
    RETURN_TO_CALLER();
}

/* ── chatbox_80416C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);
/* generated wrapper: chatbox_config_80408D0 calls its typed function chatbox_config directly (C values, no guest registers) */
static inline u32 call_chatbox_config_80408D0(u32 script_idx, Chatbox *chatbox) {
    u32 r1_out;
    Rec_run_chatbox_entry_chatbox_8041670_entry *result = chatbox_config(chatbox, script_idx, &r1_out);
    return (u32)(uintptr_t)result;
}

enum {
    CHATBOX_MAP_MIN = 2,
    CHATBOX_MAP_MAX = 3,
    CHATBOX_SCRIPT_IN_RANGE = 4,
    CHATBOX_SCRIPT_OUT_OF_RANGE = 5,
    CHATBOX_MAP_ENTRY_SIZE = 6,
    CHATBOX_EMPTY_SCRIPT = 0xFF
};

typedef struct {
    u32 status;
    u32 range_max;
    u32 map_number;
    u32 next_entry;
} chatbox_result;

/* Select the script for the current map, skipping empty script slots. */
static chatbox_result chatbox_80416C4_body(u8 *entry, Chatbox *chatbox) {
    u32 range_min = entry[CHATBOX_MAP_MIN];
    u32 range_max = entry[CHATBOX_MAP_MAX];
    u32 map_number = eToolkit.GameStatePtr->MapNumber;

    bool in_range = map_number >= range_min && map_number <= range_max;
    u32 script_offset = in_range ? CHATBOX_SCRIPT_IN_RANGE : CHATBOX_SCRIPT_OUT_OF_RANGE;
    u32 script_id = entry[script_offset];

    chatbox_result out;
    out.status = 1;
    out.range_max = range_max;
    out.map_number = map_number;
    out.next_entry = (uintptr_t)entry + CHATBOX_MAP_ENTRY_SIZE;

    if (script_id != CHATBOX_EMPTY_SCRIPT) {
        out.next_entry = call_chatbox_config_80408D0(script_id, chatbox);
    }

    return out;
}

/* chatbox_80416C4: r4 = entry, r5 = chatbox -> r0, r2, r3, r4 */
Next chatbox_80416C4(void) {
    chatbox_result res = chatbox_80416C4_body(G(u8, R4), G(Chatbox, R5));
    R0 = res.status;
    R2 = res.range_max;
    R3 = res.map_number;
    R4 = res.next_entry;
    RETURN_TO_CALLER();
}

/* ── chatbox_80416F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);
/* generated wrapper: chatbox_config_80408D0 calls its typed function chatbox_config directly (C values, no guest registers) */
static inline u32 call_chatbox_config_80408D0_chatbox_80416F0(u32 script_idx, Chatbox *chatbox) {
    u32 r1_out;
    Rec_run_chatbox_entry_chatbox_8041670_entry *result = chatbox_config(chatbox, script_idx, &r1_out);
    return (u32)(uintptr_t)result;
}

enum {
    ENTRY_MAP_GROUP_FIRST = 2,
    ENTRY_MAP_GROUP_LAST = 3,
    ENTRY_SCRIPT_IN_RANGE = 4,
    ENTRY_SCRIPT_OUT_OF_RANGE = 5,
    CHATBOX_ENTRY_SIZE_chatbox_80416F0 = 6,
    CHATBOX_NO_SCRIPT_chatbox_80416F0 = 0xFF
};

typedef struct {
    u32 lastGroup;
    u32 mapGroup;
    u32 next;
} ChatboxMapScriptResult;

/* Select a script according to the current map group's inclusive range. */
static ChatboxMapScriptResult run_map_group_script(const u8 *entry, Chatbox *chatbox) {
    u32 firstGroup = entry[ENTRY_MAP_GROUP_FIRST];
    u32 lastGroup = entry[ENTRY_MAP_GROUP_LAST];
    u32 mapGroup = eToolkit.GameStatePtr->MapGroup;

    bool inRange = mapGroup >= firstGroup && mapGroup <= lastGroup;
    u32 scriptId = entry[inRange ? ENTRY_SCRIPT_IN_RANGE : ENTRY_SCRIPT_OUT_OF_RANGE];

    ChatboxMapScriptResult result;
    result.lastGroup = lastGroup;
    result.mapGroup = mapGroup;

    if (scriptId != CHATBOX_NO_SCRIPT_chatbox_80416F0) {
        result.next = call_chatbox_config_80408D0_chatbox_80416F0(scriptId, chatbox);
    } else {
        /* An empty script slot skips the entire entry. */
        result.next = (uintptr_t)&entry[CHATBOX_ENTRY_SIZE_chatbox_80416F0];
    }
    return result;
}

/* chatbox_80416F0(r4 = chatbox script entry, r5 = chatbox) -> r0 = 1, r2, r3, r4 */
Next chatbox_80416F0(void) {
    ChatboxMapScriptResult result = run_map_group_script(G(u8, R4), G(Chatbox, R5));
    R0 = 1;
    R2 = result.lastGroup;
    R3 = result.mapGroup;
    R4 = result.next;
    RETURN_TO_CALLER();
}

/* ── chatbox_804171C ── */
/* chatbox_804171C: a chatbox script command holding an event flag (little-endian
 * u16) and two text script IDs. If the flag is set, the first ID is used,
 * otherwise the second. An ID of 0xFF means nothing to run: the command is
 * skipped. Otherwise the chatbox is configured to play that script. */

EventFlagByte story_flag_test(u32 flag);
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

/* byte positions of the operands within the command */
enum {
    CHATBOX_ENTRY_FLAG_LO = 2,
    CHATBOX_ENTRY_FLAG_HI = 3,
    CHATBOX_SCRIPT_IF_SET = 4,
    CHATBOX_SCRIPT_IF_CLEAR = 5,
    CHATBOX_ENTRY_SIZE = 6,
    CHATBOX_NO_SCRIPT = 0xFF
};

typedef struct {
    u32 keep_running;      /* always 1 */
    u32 script_operand;    /* position of the script ID that was chosen */
    u32 flag_byte_address; /* where the tested event flag is stored */
    u32 next_cursor;       /* where the chatbox script continues */
} chatbox_entry_result;

static chatbox_entry_result chatbox_entry_step(const u8 *command, u32 command_addr, Chatbox *chatbox) {
    chatbox_entry_result result;
    u32 event_flag;
    u32 script_operand;
    u32 script_id;
    u32 unused_config_value;
    EventFlagByte flag_test;

    event_flag = command[CHATBOX_ENTRY_FLAG_LO] | (command[CHATBOX_ENTRY_FLAG_HI] << 8);

    flag_test = story_flag_test(event_flag);

    if (flag_test.value & flag_test.mask) {
        script_operand = CHATBOX_SCRIPT_IF_SET;
    } else {
        script_operand = CHATBOX_SCRIPT_IF_CLEAR;
    }

    script_id = command[script_operand];

    result.keep_running = 1;
    result.script_operand = script_operand;
    result.flag_byte_address = flag_test.address;

    if (script_id == CHATBOX_NO_SCRIPT) {
        /* Nothing to run: skip this command. */
        result.next_cursor = command_addr + CHATBOX_ENTRY_SIZE;
    } else {
        /* Start the script; the callee decides where the cursor goes. */
        result.next_cursor = (uintptr_t)chatbox_config(chatbox, script_id, &unused_config_value);
    }
    return result;
}

/* chatbox_804171C: r4 = command, r5 = chatbox -> r0 r2 r3 r4 */
Next chatbox_804171C(void) {
    chatbox_entry_result res = chatbox_entry_step(G(u8, R4), R4, G(Chatbox, R5));
    R0 = res.keep_running;
    R2 = res.script_operand;
    R3 = res.flag_byte_address;
    R4 = res.next_cursor;
    RETURN_TO_CALLER();
}

/* ── chatbox_cmdRunScriptByGameProgress_8041748 ── */
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *flag_left);

/* "Run a script if the game's progress is in a range, else another one." */
typedef struct {
    u8 opcode[2];
    u8 first_progress;
    u8 last_progress;
    u8 script_in_range;
    u8 script_outside;
    u8 next[];
} ProgressScriptCommand;

typedef struct {
    u32 last_progress;
    u32 game_progress;
    const u8 *script; /* where the chatbox goes on reading */
} ProgressScriptResult;

enum { NO_PROGRESS_SCRIPT = 0xFF, CHATBOX_COMMAND_DONE = 1 };

/* Start the command's script for the current progress; with none, go on after the command. */
static ProgressScriptResult chatbox_run_script_by_progress(const ProgressScriptCommand *command, Chatbox *chatbox) {
    u32 progress = eToolkit.GameStatePtr->GameProgress;
    bool in_range = progress >= command->first_progress && progress <= command->last_progress;
    u32 script = in_range ? command->script_in_range : command->script_outside;
    ProgressScriptResult result = {command->last_progress, progress, command->next};
    if (script != NO_PROGRESS_SCRIPT) {
        u32 unused_flag;
        result.script = (const u8 *)chatbox_config(chatbox, script, &unused_flag);
    }
    return result;
}

/* chatbox_cmdRunScriptByGameProgress_8041748(r4 = command, r5 = chatbox) -> r0 r2 r3 r4 */
Next chatbox_cmdRunScriptByGameProgress_8041748(void) {
    ProgressScriptResult result = chatbox_run_script_by_progress(G(const ProgressScriptCommand, R4), G(Chatbox, R5));
    R0 = CHATBOX_COMMAND_DONE;
    R2 = result.last_progress;
    R3 = result.game_progress;
    R4 = (u32)(uintptr_t)result.script;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041774 ── */
/* chatbox_8041774: 08041774-080417A4 THUMB, bn6f chatbox.s:3865
 *
 * Chatbox script command that branches on a game value. The value is found
 * through off_8043C64, indexed by the command's third byte. If it equals the
 * expected byte, the command jumps to its "match" script, otherwise to its
 * "mismatch" script. A script index of 0xFF means no jump: the script position
 * steps past the command. The command always returns 1.
 */

enum {
    BRANCH_NO_JUMP = 0xFF /* script index: continue with the next command */
};

/* Branch command in a chatbox script; layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 ValueIndex;
    u8 ExpectedValue;
    u8 ScriptOnMatch;
    u8 ScriptOnMismatch;
} ChatboxBranchCommand_chatbox_8041774;

typedef struct {
    u32 status;
    u32 expected_value;
    const void *next_command;
} ChatboxStep_chatbox_8041774;

Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

static ChatboxStep_chatbox_8041774 chatbox_step_chatbox_8041774(ChatboxBranchCommand_chatbox_8041774 *command,
                                                                Chatbox *chatbox) {
    ChatboxStep_chatbox_8041774 step;

    /* Look up the game value this command tests. */
    u8 *game_value = off_8043C64[command->ValueIndex];
    u32 value = *game_value;

    /* Choose the script to jump to. */
    u32 expected_value = command->ExpectedValue;
    u32 script_idx;
    if (value == expected_value) {
        script_idx = command->ScriptOnMatch;
    } else {
        script_idx = command->ScriptOnMismatch;
    }

    step.status = 1;
    step.expected_value = expected_value;

    if (script_idx != BRANCH_NO_JUMP) {
        /* Start the chosen script; it supplies the new script position. */
        u32 unused_config_output;
        step.next_command = chatbox_config(chatbox, script_idx, &unused_config_output);
    } else {
        step.next_command = command + 1;
    }
    return step;
}

/* chatbox_8041774(r4 = command, r5 = chatbox) -> r0 = 1, r2 = expected value, r4 = next command */
Next chatbox_8041774(void) {
    ChatboxStep_chatbox_8041774 step =
        chatbox_step_chatbox_8041774(G(ChatboxBranchCommand_chatbox_8041774, R4), G(Chatbox, R5));
    R0 = step.status;
    R2 = step.expected_value;
    R4 = (u32)(uintptr_t)step.next_command;
    RETURN_TO_CALLER();
}

/* ── chatbox_stepScriptEntry_80417A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);
/* generated wrapper: chatbox_config_80408D0 calls its typed function chatbox_config directly (C values, no guest registers) */
static inline u32 call_chatbox_config_80408D0_chatbox_stepScriptEntry_80417A4(u32 script_idx, Chatbox *chatbox) {
    u32 r1_out;
    Rec_run_chatbox_entry_chatbox_8041670_entry *result = chatbox_config(chatbox, script_idx, &r1_out);
    return (u32)(uintptr_t)result;
}

/* Layout of the 4-byte "check game version" text script command: the byte at
 * index 3 is the script to jump to in this (Cybeast Falzar) version. */
enum {
    CHATBOX_FALZAR_SCRIPT_ARG_chatbox_stepScriptEntry_80417A4 = 3,
    CHATBOX_ENTRY_SIZE_chatbox_stepScriptEntry_80417A4 = 4,
    CHATBOX_NO_SCRIPT_chatbox_stepScriptEntry_80417A4 = 0xFF
};

/* Run the version-check command of a text script. If it names no script for this
 * version, skip past the command; otherwise start playback of that script.
 * `command` points at the bytes found at address `entry`.
 * Returns the new script cursor. */
static u32 chatbox_step_script_entry(u32 entry, const u8 *command, Chatbox *chatbox) {
    u8 script_id = command[CHATBOX_FALZAR_SCRIPT_ARG_chatbox_stepScriptEntry_80417A4];

    if (script_id == CHATBOX_NO_SCRIPT_chatbox_stepScriptEntry_80417A4) {
        return entry + CHATBOX_ENTRY_SIZE_chatbox_stepScriptEntry_80417A4;
    }

    /* Starting the script moves the cursor to where the callee left it. */
    return call_chatbox_config_80408D0_chatbox_stepScriptEntry_80417A4(script_id, chatbox);
}

/* chatbox_stepScriptEntry_80417A4(r4 = entry, r5) -> r0 = 1, r4 = next entry */
Next chatbox_stepScriptEntry_80417A4(void) {
    R4 = chatbox_step_script_entry(R4, G(u8, R4), G(Chatbox, R5));
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_80417C0 ── */
u32 read_event_byte_200AD04(void);
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

/* Layout of this script command: two candidate text script IDs follow its first two bytes. */
enum {
    SCRIPT_ARG_STATE_ZERO = 2,    /* script played when the state byte is zero */
    SCRIPT_ARG_STATE_NONZERO = 3, /* script played when the state byte is non-zero */
    COMMAND_SIZE_chatbox_80417C0 = 4,
    NO_SCRIPT_chatbox_80417C0 = 0xFF /* empty entry: skip the command */
};

/* What the command leaves behind for the script interpreter. */
typedef struct {
    u32 script_value; /* chatbox_config's secondary result, or the empty script ID */
    const u8 *cursor; /* where the script continues */
    bool carry;
    bool overflow;
} ChatboxResult_chatbox_80417C0;

/* Start the text script chosen by the state byte at 0x200AD04, or step over the command
 * if the chosen entry is empty. */
static ChatboxResult_chatbox_80417C0 chatbox_step_chatbox_80417C0(const u8 *command, Chatbox *chatbox) {
    ChatboxResult_chatbox_80417C0 res;
    u32 arg_index = read_event_byte_200AD04() == 0 ? SCRIPT_ARG_STATE_ZERO : SCRIPT_ARG_STATE_NONZERO;
    u32 script_id = command[arg_index];

    if (script_id != NO_SCRIPT_chatbox_80417C0) {
        res.cursor = (const u8 *)chatbox_config(chatbox, script_id, &res.script_value);
        /* A valid ID is below the empty marker, so checking it leaves carry and overflow clear. */
        res.carry = false;
        res.overflow = false;
        return res;
    }

    /* Empty entry: advance past the command; carry and overflow come from that addition. */
    u32 address = (uintptr_t)command;
    u32 next_address = address + COMMAND_SIZE_chatbox_80417C0;

    res.script_value = script_id;
    res.cursor = command + COMMAND_SIZE_chatbox_80417C0;
    res.carry = next_address < address;
    res.overflow = ((~(address ^ COMMAND_SIZE_chatbox_80417C0) & (address ^ next_address)) >> 31) != 0;
    return res;
}

Next chatbox_80417C0(void) {
    ChatboxResult_chatbox_80417C0 res = chatbox_step_chatbox_80417C0(G(const u8, R4), G(Chatbox, R5));
    R0 = 1;
    R4 = (u32)(uintptr_t)res.cursor;
    cpu.c = res.carry;
    cpu.v = res.overflow;
    RETURN_TO_CALLER();
}

/* ── chatbox_80417E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline u32 call_CheckKeyItem(u32 keyIndex) {
    return check_key_item_CheckKeyItem(keyIndex).item_count;
}

Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);
/* generated wrapper: chatbox_config_80408D0 calls its typed function chatbox_config directly (C values, no guest registers) */
static inline u32 call_chatbox_config_80408D0_chatbox_80417E4(u32 script_idx, Chatbox *chatbox) {
    u32 r1_out;
    Rec_run_chatbox_entry_chatbox_8041670_entry *result = chatbox_config(chatbox, script_idx, &r1_out);
    return (u32)(uintptr_t)result;
}

/* chatbox_80417E4: 080417E4-08041818 THUMB, bn6f chatbox.s:3944
 *
 * Chatbox script command "check key item". The command names a key item and an
 * expected value, followed by three script ids for the outcomes equal, greater
 * and less. An id of 0xFF means "no script": the script cursor then just moves
 * past the command. Otherwise the chosen script is started. */

/* Byte positions within the command, and its total length. */
enum {
    CHECK_KEY_ITEM_INDEX_POS = 2,
    CHECK_KEY_ITEM_EXPECTED_POS = 3,
    CHECK_KEY_ITEM_SCRIPTS_POS = 4,
    CHECK_KEY_ITEM_COMMAND_SIZE = 7
};

/* Order of the three script ids. */
enum { OUTCOME_EQUAL, OUTCOME_GREATER, OUTCOME_LESS };

#define NO_SCRIPT 0xFF

typedef struct {
    u32 keepRunning; /* always 1 */
    u32 scriptPos;   /* position of the chosen script id in the command */
    u32 nextCommand; /* script cursor afterwards */
} chatbox_result_chatbox_80417E4;

static chatbox_result_chatbox_80417E4 chatbox_80417E4_body(const u8 *command, u32 commandAddr, Chatbox *chatbox) {
    chatbox_result_chatbox_80417E4 result;
    u32 ownedFlag = call_CheckKeyItem(command[CHECK_KEY_ITEM_INDEX_POS]);
    u32 expected = command[CHECK_KEY_ITEM_EXPECTED_POS];
    u32 outcome;
    u32 scriptPos;
    u8 scriptId;

    /* The greater-than test is signed. */
    if (ownedFlag == expected) {
        outcome = OUTCOME_EQUAL;
    } else if ((s32)ownedFlag > (s32)expected) {
        outcome = OUTCOME_GREATER;
    } else {
        outcome = OUTCOME_LESS;
    }

    scriptPos = outcome + CHECK_KEY_ITEM_SCRIPTS_POS;
    scriptId = command[scriptPos];

    result.keepRunning = 1;
    result.scriptPos = scriptPos;
    if (scriptId == NO_SCRIPT) {
        /* Nothing to start: skip to the next command. */
        result.nextCommand = commandAddr + CHECK_KEY_ITEM_COMMAND_SIZE;
    } else {
        /* Start the script, which also sets the new cursor. */
        result.nextCommand = call_chatbox_config_80408D0_chatbox_80417E4(scriptId, chatbox);
    }
    return result;
}

/* Thin adapter: reads r4/r5, makes one call, writes the results back. */
Next chatbox_80417E4(void) {
    chatbox_result_chatbox_80417E4 res = chatbox_80417E4_body(G(u8, R4), R4, G(Chatbox, R5));
    R0 = res.keepRunning;
    R2 = res.scriptPos;
    R4 = res.nextCommand;
    RETURN_TO_CALLER();
}

/* ── chatbox_evaluateChipScript_8041818 ── */
ChipCodeCount count_chip_code(u32 chip_id, u32 code, u32 previous_chip_id, u32 previous_code_index);
ChipCountResult_chatbox_countChipAcrossFolders countChipAcrossFolders(u32 chipId, u32 chipCode);
ChipSum compute_chip_count(u32 chip_id);
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

enum { /* kinds of the chip condition; the others count the chips with the code */
       CHIPS_OF_CODE_NOT_IN_FOLDERS = 9,
       CHIPS_OF_ANY_CODE = 0x2A,
       CHIP_SCRIPT_NONE = 0xFF, /* go on with the next command */
       CHIPS_EQUAL = 0,
       CHIPS_MORE = 1,
       CHIPS_FEWER = 2,
       CHIP_SCRIPTS_BYTES = 4, /* the wanted count and the three scripts */
       BITS_PER_BYTE = 8
};

typedef struct {
    u8 Command;
    u8 Kind;
    u8 ChipLow;
    u8 ChipHigh;
    u8 Code;
    u8 WantedAndScripts[CHIP_SCRIPTS_BYTES];
} ChipCondition;

/* Which of the three scripts for equal, more and fewer chips. */
static u32 chip_script_to_run(s32 count, const u8 *wanted_and_scripts) {
    s32 wanted = wanted_and_scripts[0];
    const u8 *scripts = &wanted_and_scripts[1];

    if (count == wanted) {
        return scripts[CHIPS_EQUAL];
    }
    return scripts[count > wanted ? CHIPS_MORE : CHIPS_FEWER];
}

/* Count a chip that the player has, and jump to the script for the result. Returns the next command. */
const u8 *eval_chip_script(Chatbox *chatbox, const u8 *command, u32 *script) {
    const ChipCondition *condition = (const ChipCondition *)command;
    u32 kind = condition->Kind;
    u32 chip = condition->ChipLow | condition->ChipHigh << BITS_PER_BYTE;
    bool any_code = kind == CHIPS_OF_ANY_CODE;
    /* the condition for any code has no code */
    const u8 *wanted = any_code ? &condition->Code : condition->WantedAndScripts;
    s32 count;

    if (any_code) {
        count = compute_chip_count(chip).count;
    } else {
        count = count_chip_code(chip, condition->Code, 0, 0).count;
        if (kind == CHIPS_OF_CODE_NOT_IN_FOLDERS) {
            count -= countChipAcrossFolders(chip, condition->Code).count;
        }
    }

    *script = chip_script_to_run(count, wanted);
    if (*script == CHIP_SCRIPT_NONE) {
        return &wanted[CHIP_SCRIPTS_BYTES];
    }
    return (const u8 *)chatbox_config(chatbox, *script, script);
}

/* chatbox_evaluateChipScript_8041818(r4 = command, r5 = chatbox) -> r0 = 1, r1 = script, r4 = next command */
Next chatbox_evaluateChipScript_8041818(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R4 = (u32)(uintptr_t)eval_chip_script(G(Chatbox, R5), G(u8, R4), &R1);
    SET_FLAGS_NZ(R0 = 1);
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chatbox_80418CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline u32 call_CheckKeyItem_chatbox_80418CC(u32 keyIndex) {
    return check_key_item_CheckKeyItem(keyIndex).item_count;
}

Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

enum {
    SCRIPT_IDS_OFFSET = 4, /* position of the two script IDs within the command */
    SCRIPT_IF_OWNED = 0,
    SCRIPT_IF_NONE_OWNED = 1,
    SCRIPT_CHOICES = 2,
    NO_SCRIPT_chatbox_80418CC = 0xFF /* script ID meaning "continue with the next command" */
};

/* Key item branch command of the chatbox script, layout as this function uses it. */
typedef struct {
    u8 unk_00[2];
    u8 FirstKeyItem;
    u8 KeyItemCount;
    u8 ScriptIds[SCRIPT_CHOICES];
} KeyItemBranchCommand;

typedef struct {
    u32 script_value;     /* the skipped script ID, or what starting the script reports */
    u32 next_position;    /* script position afterwards */
    bool carry, overflow; /* flags of stepping past the command; false if a script was started */
    bool keeps_flags;     /* a script was started: its carry and overflow flags stand */
} KeyItemBranchResult;

/* Chatbox command: branch on key item ownership.
 * Checks a run of key items and starts one script if at least one of them is owned,
 * another if none is. Also reports which script ID was read (its offset in the command)
 * and the index of the first owned item (the item count if none is). */
static KeyItemBranchResult chatbox_branch_on_key_item(const KeyItemBranchCommand *command, Chatbox *chatbox,
                                                      u32 *id_offset, u32 *owned_index) {
    KeyItemBranchResult result;
    u32 item_count = command->KeyItemCount;
    u32 index = 0;
    u32 choice = SCRIPT_IF_OWNED;

    while (index != item_count) {
        u32 item = command->FirstKeyItem + index;
        if (call_CheckKeyItem_chatbox_80418CC(item) != 0) {
            break;
        }
        index++;
    }
    if (index == item_count) {
        choice = SCRIPT_IF_NONE_OWNED;
    }

    u32 script_id = command->ScriptIds[choice];
    *id_offset = SCRIPT_IDS_OFFSET + choice;
    *owned_index = index;

    if (script_id != NO_SCRIPT_chatbox_80418CC) {
        result.next_position = (uintptr_t)chatbox_config(chatbox, script_id, &result.script_value);
        result.carry = false;
        result.overflow = false;
        result.keeps_flags = true;
    } else {
        /* no script for this outcome: skip past the command */
        u32 position = (uintptr_t)command;
        u32 size = sizeof(KeyItemBranchCommand);
        u32 next = position + size;

        result.script_value = script_id;
        result.next_position = next;
        result.carry = next < position;
        result.overflow = ((~(position ^ size) & (position ^ next)) >> 31) != 0;
        result.keeps_flags = false;
    }
    return result;
}

Next chatbox_80418CC(void) {
    KeyItemBranchResult result = chatbox_branch_on_key_item(G(KeyItemBranchCommand, R4), G(Chatbox, R5), &R2, &R3);
    R4 = result.next_position;
    cpu.c = result.carry | (CARRY_FLAG() & result.keeps_flags);
    cpu.v = result.overflow | (OVERFLOW_FLAG() & result.keeps_flags);
    SET_FLAGS_NZ(R0 = 1);
    RETURN_TO_CALLER();
}

/* ── chatbox_8041904 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex);
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline u32 call_CheckKeyItem_chatbox_8041904(u32 keyIndex) {
    return check_key_item_CheckKeyItem(keyIndex).item_count;
}

Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

/* Chatbox script command that picks a text script by how many of a run of key
 * items are owned; layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 FirstKeyItem;
    u8 KeyItemCount;
    u8 ScriptIfTwoOwned;
    u8 ScriptOtherwise;
} KeyItemCountCommand;

enum {
    OWNED_COUNT_FOR_FIRST_SCRIPT = 2,
    SLOT_SCRIPT_IF_TWO_OWNED = 4, /* byte position of ScriptIfTwoOwned in the command */
    SLOT_SCRIPT_OTHERWISE = 5,    /* byte position of ScriptOtherwise in the command */
    KEY_ITEM_COMMAND_SIZE = 6,
    NO_SCRIPT_chatbox_8041904 = 0xFF
};

/* What the command leaves behind for its caller. */
typedef struct {
    u32 script_value;    /* the chosen script id, or what starting the script handed back */
    u32 script_slot;     /* byte position of the chosen script id in the command */
    u32 checked_count;   /* number of key items checked */
    u32 script_position; /* past this command, or what starting the script returned */
    bool carry;
    bool overflow;
} KeyItemScriptResult_chatbox_8041904;

/* Counts how many of the command's key items the player has, then starts the
 * matching text script (or skips the command when there is none).
 * The carry and overflow passed in are kept when a script is started. */
static KeyItemScriptResult_chatbox_8041904 start_script_for_key_item_count(KeyItemCountCommand *command,
                                                                           Chatbox *chatbox, bool carry,
                                                                           bool overflow) {
    KeyItemScriptResult_chatbox_8041904 result;
    u32 item_count = command->KeyItemCount;
    u32 checked = 0;
    u32 owned = 0;
    u32 script_slot;
    u32 script_id;

    while (checked != item_count) {
        u32 is_owned = call_CheckKeyItem_chatbox_8041904(command->FirstKeyItem + checked);
        checked++;
        if (is_owned != 0) {
            owned++;
        }
    }

    if (owned == OWNED_COUNT_FOR_FIRST_SCRIPT) {
        script_slot = SLOT_SCRIPT_IF_TWO_OWNED;
        script_id = command->ScriptIfTwoOwned;
    } else {
        script_slot = SLOT_SCRIPT_OTHERWISE;
        script_id = command->ScriptOtherwise;
    }

    result.script_slot = script_slot;
    result.checked_count = checked;

    if (script_id == NO_SCRIPT_chatbox_8041904) {
        /* No script: skip the command. Carry and overflow come from this addition. */
        u32 command_address = (uintptr_t)command;
        u32 next_address = command_address + KEY_ITEM_COMMAND_SIZE;

        result.script_value = script_id;
        result.script_position = next_address;
        result.carry = next_address < command_address;
        result.overflow = ((~(command_address ^ KEY_ITEM_COMMAND_SIZE) & (command_address ^ next_address)) >> 31) != 0;
    } else {
        u32 handed_back;

        result.script_position = (uintptr_t)chatbox_config(chatbox, script_id, &handed_back);
        result.script_value = handed_back;
        result.carry = carry;
        result.overflow = overflow;
    }
    return result;
}

/* chatbox_8041904: 08041904-08041944 THUMB, bn6f chatbox.s:4186
 * Returns 1 in r0. r5, r6 and r7 are left as the original leaves them. */
Next chatbox_8041904(void) {
    KeyItemScriptResult_chatbox_8041904 res =
        start_script_for_key_item_count(G(KeyItemCountCommand, R4), G(Chatbox, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = 1, R1 = res.script_value, R2 = res.script_slot, R3 = res.checked_count, R4 = res.script_position;
    cpu.c = res.carry;
    cpu.v = res.overflow;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041944 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleResultRead read_battle_result(void);
/* generated wrapper: eStruct200A008_getBattleResult calls its typed function read_battle_result directly (C values, no guest registers) */
static inline u32 call_eStruct200A008_getBattleResult(void) {
    return read_battle_result().result;
}

Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

/* chatbox_8041944: 08041944-08041964 THUMB, bn6f chatbox.s:4226
 * Looks up the chatbox script queued after the current battle result. If there is one,
 * the chatbox is set up to play it. Otherwise the script record is skipped. */

enum {
    CHATBOX_NO_SCRIPT_chatbox_8041944 = 0xFF, /* empty script slot */
    CHATBOX_RECORD_SKIP = 6                   /* bytes stepped over when the slot is empty */
};

typedef struct {
    u32 scriptValue;  /* the empty-slot marker, or the value chatbox_config hands back */
    u32 scriptOffset; /* position of the script id within the record */
    u32 cursor;       /* the skipped-to record address, or the entry chatbox_config returns */
    bool carry;
    bool overflow;
} ChatboxStep_chatbox_8041944;

static ChatboxStep_chatbox_8041944 chatbox_step_chatbox_8041944(u8 *chatboxRecord, Chatbox *chatbox) {
    ChatboxStep_chatbox_8041944 step;
    u32 battleResult = call_eStruct200A008_getBattleResult();
    u32 scriptOffset = battleResult + 1;
    u8 scriptId = chatboxRecord[scriptOffset];

    step.scriptOffset = scriptOffset;
    if (scriptId == CHATBOX_NO_SCRIPT_chatbox_8041944) {
        /* Nothing queued: skip this record. Carry and overflow come from the address addition. */
        u32 record = (uintptr_t)chatboxRecord;
        u32 next = record + CHATBOX_RECORD_SKIP;

        step.scriptValue = scriptId;
        step.cursor = next;
        step.carry = next < record;
        step.overflow = ((~(record ^ CHATBOX_RECORD_SKIP) & (record ^ next)) >> 31) != 0;
    } else {
        /* Play the script. Carry and overflow end up clear on this path. */
        step.cursor = (uintptr_t)chatbox_config(chatbox, scriptId, &step.scriptValue);
        step.carry = false;
        step.overflow = false;
    }
    return step;
}

Next chatbox_8041944(void) {
    ChatboxStep_chatbox_8041944 step = chatbox_step_chatbox_8041944(G(u8, R4), G(Chatbox, R5));
    R2 = step.scriptOffset;
    R4 = step.cursor;
    SET_FLAGS_NZ(R0 = 1);
    cpu.c = step.carry;
    cpu.v = step.overflow;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041964 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
EventFlagRange test_event_flag_range(u32 flag, u32 count);
typedef struct {
    u32 lastByte;
    bool z;
} call_TestEventFlagRange_result_chatbox_8041964;
/* generated wrapper: TestEventFlagRange calls its typed function test_event_flag_range directly (C values, no guest registers) */
static inline call_TestEventFlagRange_result_chatbox_8041964 call_TestEventFlagRange_chatbox_8041964(u32 flag,
                                                                                                     u32 count) {
    EventFlagRange result = test_event_flag_range(flag, count);
    return (call_TestEventFlagRange_result_chatbox_8041964){result.lastByte, result.allSet == 0};
}

Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);
typedef struct {
    u32 value;
    u32 value2;
} call_chatbox_config_80408D0_result_chatbox_8041964;
/* generated wrapper: chatbox_config_80408D0 calls its typed function chatbox_config directly (C values, no guest registers) */
static inline call_chatbox_config_80408D0_result_chatbox_8041964 call_chatbox_config_80408D0_chatbox_8041964(
    u32 script_idx, Chatbox *chatbox) {
    u32 r1_out;
    Rec_run_chatbox_entry_chatbox_8041670_entry *result = chatbox_config(chatbox, script_idx, &r1_out);
    return (call_chatbox_config_80408D0_result_chatbox_8041964){r1_out, (u32)(uintptr_t)result};
}

enum {
    FLAG_RANGE_SIZE = 6,
    SCRIPT_IF_ALL_SET = 2,     /* command byte: script id when the whole flag range is set */
    SCRIPT_IF_NOT_ALL_SET = 3, /* command byte: script id otherwise */
    COMMAND_SIZE = 4,
    NO_JUMP = 0xFF /* script id: go on with the next command */
};

typedef struct {
    u32 script_id;      /* the chosen script id, or what starting that script leaves */
    u32 script_field;   /* which command byte held the script id */
    u32 last_flag_byte; /* from the flag range test */
    u32 position;       /* where the script goes on */
} FlagJump;

/* Script command: test 6 event flags from `flag` on, and jump to one of the command's two scripts by the outcome.
 * A script id of 0xFF goes on behind the command. */
static FlagJump jump_by_event_flags(u32 flag, const u8 *command, Chatbox *chatbox) {
    call_TestEventFlagRange_result_chatbox_8041964 flags =
        call_TestEventFlagRange_chatbox_8041964(flag, FLAG_RANGE_SIZE);
    u32 field = flags.z ? SCRIPT_IF_NOT_ALL_SET : SCRIPT_IF_ALL_SET;
    u32 script_id = command[field];

    if (script_id == NO_JUMP) {
        return (FlagJump){script_id, field, flags.lastByte, (uintptr_t)(command + COMMAND_SIZE)};
    }

    call_chatbox_config_80408D0_result_chatbox_8041964 jump =
        call_chatbox_config_80408D0_chatbox_8041964(script_id, chatbox);
    return (FlagJump){jump.value, field, flags.lastByte, jump.value2};
}

/* chatbox_8041964(r0 = first event flag, r4 = script position, r5 = chatbox) -> r0 = 1, r4 = new script position */
Next chatbox_8041964(void) {
    FlagJump next = jump_by_event_flags(R0, G(const u8, R4), G(Chatbox, R5));
    R1 = next.script_id, R2 = next.script_field, R3 = next.last_flag_byte, R4 = next.position;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_804198C ── */
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

enum {
    OPERAND_SELECTOR_chatbox_804198C = 2,        /* command byte that picks the table entry */
    SCRIPT_ID_BASE_chatbox_804198C = 3,          /* the script IDs start after the selector */
    NO_SCRIPT_chatbox_804198C = 0xFF,            /* script ID meaning "nothing to show" */
    NO_SCRIPT_COMMAND_SIZE_chatbox_804198C = 0xF /* bytes skipped when there is no script */
};

typedef struct {
    u32 next_script; /* script cursor afterwards */
    bool skipped;    /* no script: carry and overflow below come from moving the cursor */
    bool carry;
    bool overflow;
} ChatboxResult_chatbox_804198C;

/* Script command: pick a text script ID from the command's list and start it,
 * or skip over the command if that entry is empty. */
static ChatboxResult_chatbox_804198C chatbox_804198C_core(u8 *script, Chatbox *chatbox) {
    ChatboxResult_chatbox_804198C out;

    /* The selector picks a pointer whose first byte says which list entry to use. */
    u8 *entry_index = off_8043C64[script[OPERAND_SELECTOR_chatbox_804198C]];
    u32 script_id = script[*entry_index + SCRIPT_ID_BASE_chatbox_804198C];

    if (script_id == NO_SCRIPT_chatbox_804198C) {
        u32 cursor = (uintptr_t)script;
        u32 next = cursor + NO_SCRIPT_COMMAND_SIZE_chatbox_804198C;

        out.next_script = next;
        out.skipped = true;
        out.carry = next < cursor;
        out.overflow = ((~(cursor ^ NO_SCRIPT_COMMAND_SIZE_chatbox_804198C) & (cursor ^ next)) >> 31) != 0;
        return out;
    }

    u32 config_value;
    out.next_script = (uintptr_t)chatbox_config(chatbox, script_id, &config_value);
    out.skipped = false;
    out.carry = false;
    out.overflow = false;
    return out;
}

Next chatbox_804198C(void) {
    ChatboxResult_chatbox_804198C res = chatbox_804198C_core(G(u8, R4), G(Chatbox, R5));
    R4 = res.next_script;
    R0 = 1;
    cpu.c = (res.skipped && res.carry) || (!res.skipped && CARRY_FLAG());
    cpu.v = (res.skipped && res.overflow) || (!res.skipped && OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── chatbox_startCurNaviScript_80419B4 ── */
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);
CurPETNaviInfo read_cur_pet_navi(void);

enum {
    PET_NAVI_SCRIPT_SLOTS = 12, /* one script ID for each navi the PET can hold */
    NO_NAVI_SCRIPT = 0xFF       /* script slot holds no script: nothing to start */
};

/* Script command that picks a chatbox script by PET navi; layout as this function uses it. */
typedef struct {
    u8 pad_00[2];
    u8 ScriptIds[PET_NAVI_SCRIPT_SLOTS];
} NaviScriptCommand;

/* Result of chatbox_start_cur_navi_script: the command's status, the script
 * position the caller continues with, and the game state address left by the
 * navi lookup. */
typedef struct {
    u32 status;
    const u8 *script_pos;
    u32 game_state;
} NaviScriptStartResult;

/* Start the current PET navi's chatbox script, if one is assigned.
 * The command holds one script ID per navi. If the current navi's slot is
 * empty, the whole command is skipped instead. */
static NaviScriptStartResult chatbox_start_cur_navi_script(const NaviScriptCommand *command, Chatbox *chatbox) {
    NaviScriptStartResult result;
    CurPETNaviInfo pet = read_cur_pet_navi();
    u8 script_id = command->ScriptIds[pet.navi];

    if (script_id == NO_NAVI_SCRIPT) {
        result.script_pos = (const u8 *)(command + 1);
    } else {
        u32 unused_config_value;

        /* The position left by the chatbox setup is the one the caller continues with. */
        result.script_pos = (const u8 *)chatbox_config(chatbox, script_id, &unused_config_value);
    }
    result.status = 1;
    result.game_state = pet.game_state;
    return result;
}

/* chatbox_startCurNaviScript_80419B4: r4 = script position, r5 = chatbox; outputs r0 = 1, r3 = game state, r4 updated. */
Next chatbox_startCurNaviScript_80419B4(void) {
    NaviScriptStartResult result = chatbox_start_cur_navi_script(G(NaviScriptCommand, R4), G(Chatbox, R5));
    R0 = result.status;
    R3 = result.game_state;
    R4 = (u32)(uintptr_t)result.script_pos;
    RETURN_TO_CALLER();
}

/* ── chatbox_processScriptEntry_80419D0 ── */
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);
ShopCheckResult check_shop_entry(u32 shop_index);

/* One 5-byte script entry, layout as this function uses it. */
typedef struct {
    u8 pad_00[2];
    u8 ShopIndex;       /* shop checked for a locked unique item */
    u8 LockedScriptIdx; /* script used when such an item is locked */
    u8 ScriptIdx;       /* script used otherwise */
} ChatboxScriptEntry;

enum { CHATBOX_SCRIPT_NONE = 0xFF };

typedef struct {
    const void *next_entry; /* where to continue from */
    ShopCheckResult shop;   /* what the shop check left behind */
} ScriptEntryResult_chatbox_processScriptEntry_80419D0;

/* Handles one script entry: picks its script ID and, unless it is empty, configures the
 * chatbox to play it. Continues from what chatbox_config returns if a script was started,
 * otherwise from the following entry. */
static ScriptEntryResult_chatbox_processScriptEntry_80419D0 chatbox_process_script_entry(
    const ChatboxScriptEntry *entry, Chatbox *chatbox) {
    ScriptEntryResult_chatbox_processScriptEntry_80419D0 result;
    result.shop = check_shop_entry(entry->ShopIndex);

    /* A locked unique item selects the alternate script ID. */
    u8 script_idx = result.shop.available != 0 ? entry->LockedScriptIdx : entry->ScriptIdx;

    if (script_idx == CHATBOX_SCRIPT_NONE) {
        result.next_entry = entry + 1;
    } else {
        u32 unused_config_value;
        result.next_entry = chatbox_config(chatbox, script_idx, &unused_config_value);
    }
    return result;
}

/* chatbox_processScriptEntry_80419D0: r4 = entry pointer, r5 = chatbox. Returns r0 = 1. */
Next chatbox_processScriptEntry_80419D0(void) {
    ScriptEntryResult_chatbox_processScriptEntry_80419D0 result =
        chatbox_process_script_entry(G(ChatboxScriptEntry, R4), G(Chatbox, R5));
    R0 = 1;
    R2 = result.shop.entry_address;
    R3 = result.shop.active_flag;
    R4 = (u32)(uintptr_t)result.next_entry;
    RETURN_TO_CALLER();
}

/* ── chatbox_80419F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_chatbox_80419F8(void) {
    return read_cur_pet_navi().navi;
}

NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
/* generated wrapper: GetCurPETNaviStatsHword calls its typed function get_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsHword(u32 which_navi, u32 which_stat) {
    return get_cur_pet_navi_stats_hword(which_navi, which_stat).value;
}

Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

/* Chatbox script entry that branches on a PET navi stat (layout as this function uses it). */
typedef struct {
    u8 pad_00[2];
    u8 ThresholdLow; /* 16-bit stat threshold, little-endian */
    u8 ThresholdHigh;
    u8 ScriptAtOrAbove; /* script when the stat is at or above the threshold */
    u8 ScriptBelow;     /* script when the stat is below it */
} ChatboxStatBranchEntry;

enum {
    SCRIPT_AT_OR_ABOVE_OFFSET = 4, /* position of ScriptAtOrAbove in the entry */
    SCRIPT_BELOW_OFFSET = 5,       /* position of ScriptBelow in the entry */
    CHATBOX_NO_SCRIPT_chatbox_80419F8 = 0xFF,
    PET_STAT_HWORD_ID = 0x3E /* navi stat compared with the threshold */
};

typedef struct {
    u32 script_value; /* the skipped script id, or the value the chatbox setup hands back */
    u32 threshold_high_bits;
    u32 script_offset;    /* position in the entry of the chosen script id */
    u32 entry_address;    /* the next entry when skipped, else what the chatbox setup returns */
    bool carry, overflow; /* of the step to the next entry when skipped, else unchanged */
} ChatboxStatBranchResult;

/* Pick a script by the current PET navi's stat and start it, or step past the entry if there is none. */
static ChatboxStatBranchResult run_stat_branch_entry(ChatboxStatBranchEntry *entry, Chatbox *chatbox, bool carry,
                                                     bool overflow) {
    ChatboxStatBranchResult result;

    u32 navi = call_GetCurPETNavi_chatbox_80419F8();
    s32 stat = call_GetCurPETNaviStatsHword(navi, PET_STAT_HWORD_ID);

    u32 threshold_low = entry->ThresholdLow;
    result.threshold_high_bits = entry->ThresholdHigh << 8;
    s32 threshold = threshold_low | result.threshold_high_bits;

    u32 script_id;
    if (stat < threshold) {
        result.script_offset = SCRIPT_BELOW_OFFSET;
        script_id = entry->ScriptBelow;
    } else {
        result.script_offset = SCRIPT_AT_OR_ABOVE_OFFSET;
        script_id = entry->ScriptAtOrAbove;
    }

    if (script_id == CHATBOX_NO_SCRIPT_chatbox_80419F8) {
        u32 address = (uintptr_t)entry;
        u32 size = sizeof(*entry);
        result.script_value = script_id;
        result.entry_address = address + size;
        result.carry = result.entry_address < address;
        result.overflow = ((~(address ^ size) & (address ^ result.entry_address)) >> 31) != 0;
    } else {
        result.entry_address = (uintptr_t)chatbox_config(chatbox, script_id, &result.script_value);
        result.carry = carry;
        result.overflow = overflow;
    }
    return result;
}

/* chatbox_80419F8: 080419F8-08041A28 THUMB, bn6f chatbox.s:4349
 * inputs: r4 r5 r10 lr  outputs: nz c v r0 r1 r2 r3 r4 lr */
Next chatbox_80419F8(void) {
    ChatboxStatBranchResult result =
        run_stat_branch_entry(G(ChatboxStatBranchEntry, R4), G(Chatbox, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    R1 = result.script_value, R2 = result.threshold_high_bits, R3 = result.script_offset, R4 = result.entry_address;
    R0 = 1;
    SET_FLAGS_NZ(R0);
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041A28 ── */
ChipTally tally_event_chips(u32 category);
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

/* layout as this function uses it: a 4-byte script command holding two alternative text script IDs */
typedef struct {
    u8 pad_00[2];
    u8 ManyChipsScriptIdx;
    u8 FewChipsScriptIdx;
} ChipCountScriptCommand;

enum {
    COUNTED_CHIP_CATEGORY = 6, /* chip category whose event-flagged chips are counted */
    MANY_CHIPS_THRESHOLD = 12, /* this many chips or more selects the "many" script */
    NO_SCRIPT_IDX = 0xFF       /* script ID meaning "nothing to play" */
};

/* Play one of the command's two text scripts, chosen by how many chips of the category are flagged.
 * Returns where the chatbox continues: what the chatbox setup gives for a played script,
 * or the next command when there is nothing to play. */
static u8 *play_chip_count_script(ChipCountScriptCommand *command, Chatbox *chatbox, ChipTally *tally) {
    u32 script_idx;
    u32 config_extra;

    *tally = tally_event_chips(COUNTED_CHIP_CATEGORY);
    if (tally->count < MANY_CHIPS_THRESHOLD) {
        script_idx = command->FewChipsScriptIdx;
    } else {
        script_idx = command->ManyChipsScriptIdx;
    }

    if (script_idx == NO_SCRIPT_IDX) {
        return (u8 *)(command + 1);
    }

    return (u8 *)chatbox_config(chatbox, script_idx, &config_extra);
}

/* chatbox_8041A28: r4 = script command, r5 = chatbox. r4 = where to continue, r0 = 1 always. */
Next chatbox_8041A28(void) {
    ChipTally tally;
    R4 = (u32)(uintptr_t)play_chip_count_script(G(ChipCountScriptCommand, R4), G(Chatbox, R5), &tally);
    R2 = tally.chip_flag;
    R3 = tally.flag_address;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041A4C ── */
u32 count_event_chips(s32 chip_type);
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

/* Script command layout (7 bytes):
 *   +2 chip group, +3 minimum count, +4 maximum count,
 *   +5 script ID if the count is in [min, max], +6 script ID otherwise. */
enum {
    CMD_GROUP = 2,
    CMD_MIN = 3,
    CMD_MAX = 4,
    CMD_SCRIPT_IN_RANGE = 5,
    CMD_SCRIPT_OUT_OF_RANGE = 6,
    CMD_LENGTH = 7,
    NO_SCRIPT_chatbox_8041A4C = 0xFF
};

typedef struct {
    u32 script_value;        /* the script ID, or what starting that script handed back */
    u32 max;                 /* maximum count of the command */
    u32 slot;                /* command offset the script ID was read from */
    const void *next_script; /* where the script goes on */
    bool started;            /* a script was started */
    bool carry, overflow;    /* from stepping past the command; false if a script was started */
} ChipCountBranch_chatbox_8041A4C;

/* Branch the chatbox script on how many chips of a group are counted.
 * A script ID of 0xFF means "just carry on with the next command". */
static ChipCountBranch_chatbox_8041A4C chatbox_branch_on_chip_count(const u8 *script, Chatbox *chatbox) {
    ChipCountBranch_chatbox_8041A4C out;
    s32 count = count_event_chips(byte_8041AB4[script[CMD_GROUP]]);
    u32 min = script[CMD_MIN];
    u32 max = script[CMD_MAX];
    u32 slot = CMD_SCRIPT_OUT_OF_RANGE;

    if (count >= (s32)min && count <= (s32)max) {
        slot = CMD_SCRIPT_IN_RANGE;
    }

    out.max = max;
    out.slot = slot;

    u32 script_id = script[slot];
    if (script_id != NO_SCRIPT_chatbox_8041A4C) {
        out.next_script = chatbox_config(chatbox, script_id, &out.script_value);
        out.started = true;
        out.carry = false;
        out.overflow = false;
    } else {
        u32 command_address = (uintptr_t)script;
        u32 next_address = command_address + CMD_LENGTH;

        out.script_value = script_id;
        out.next_script = script + CMD_LENGTH;
        out.started = false;
        out.carry = next_address < command_address;
        out.overflow = (s32)command_address >= 0 && (s32)next_address < 0;
    }
    return out;
}

Next chatbox_8041A4C(void) {
    ChipCountBranch_chatbox_8041A4C result = chatbox_branch_on_chip_count(G(const u8, R4), G(Chatbox, R5));
    R2 = result.max;
    R3 = result.slot;
    R4 = (u32)(uintptr_t)result.next_script;
    cpu.c = result.carry | (result.started & CARRY_FLAG()),
    cpu.v = result.overflow | (result.started & OVERFLOW_FLAG());
    SET_FLAGS_NZ(R0 = 1);
    RETURN_TO_CALLER();
}

/* ── chatbox_8041A7C ── */
u32 count_event_chips(s32 chip_type);
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

enum {
    CMD_CHIP_SCRIPT_IN_RANGE_OFFSET = 4, /* position of the chosen script ID in the command */
    CMD_CHIP_SCRIPT_OUT_OF_RANGE_OFFSET = 5,

    CMD_CHIP_FIRST_SUBCOMMAND = 0x34,
    CMD_CHIP_NO_SCRIPT = 0xFF
};

/* Script command "branch on chip count", layout as this function uses it */
typedef struct {
    u8 unk_00;
    u8 Subcommand; /* selects which chip group to count (starts at 0x34) */
    u8 MinCount;
    u8 MaxCount;
    u8 ScriptInRange;
    u8 ScriptOutOfRange;
} ChipCountCommand;

typedef struct {
    u32 status;              /* always 1 */
    u32 max_count;           /* left behind by the range check */
    u32 script_offset;       /* left behind by the range check */
    const void *next_cursor; /* script position afterwards */
} ChipCountBranch;

/* Chatbox command: branch to a script depending on whether the number of
 * event-flag chips in a group lies within [min, max]. */
static ChipCountBranch branch_on_chip_count(const ChipCountCommand *command, Chatbox *chatbox) {
    u32 group_index = command->Subcommand - CMD_CHIP_FIRST_SUBCOMMAND;
    s32 count = count_event_chips(byte_8041AB4[group_index]);

    s32 min_count = command->MinCount;
    s32 max_count = command->MaxCount;
    bool in_range = count >= min_count && count <= max_count;

    ChipCountBranch result;
    result.status = 1;
    result.max_count = max_count;
    result.script_offset = in_range ? CMD_CHIP_SCRIPT_IN_RANGE_OFFSET : CMD_CHIP_SCRIPT_OUT_OF_RANGE_OFFSET;

    u32 script_id = in_range ? command->ScriptInRange : command->ScriptOutOfRange;
    if (script_id != CMD_CHIP_NO_SCRIPT) {
        /* switch to the chosen script; it sets the new cursor */
        u32 unused_config_value;
        result.next_cursor = chatbox_config(chatbox, script_id, &unused_config_value);
    } else {
        /* no script for this outcome: continue after the command */
        result.next_cursor = command + 1;
    }
    return result;
}

/* chatbox_8041A7C(r4 = script cursor, r5 = chatbox state) -> r0, r2, r3, r4 */
Next chatbox_8041A7C(void) {
    ChipCountBranch result = branch_on_chip_count(G(const ChipCountCommand, R4), G(Chatbox, R5));
    R0 = result.status;
    R2 = result.max_count;
    R3 = result.script_offset;
    R4 = (u32)(uintptr_t)result.next_cursor;
    RETURN_TO_CALLER();
}

/* ── chatbox_8041ABC ── */
struct ReqBBSRankResult reqBBS_read_rank(void);
Rec_run_chatbox_entry_chatbox_8041670_entry *chatbox_config(Chatbox *chatbox, u32 script_idx, u32 *out_r1);

enum {
    CHATBOX_RANK_TABLE_OFFSET = 2,  /* the per-rank text script IDs start here in the command */
    CHATBOX_RANK_COMMAND_SIZE = 7,  /* bytes to skip when the rank has no script */
    CHATBOX_RANK_SCRIPT_NONE = 0xFF /* table entry for "no script at this rank" */
};

typedef struct {
    u32 script_value;   /* the "no script" marker, or the value chatbox_config hands back */
    const void *cursor; /* data pointer after this step */
    bool skipped;       /* no script for this rank: the command was only stepped over */
    bool carry;         /* from stepping over the command; false if a script was started */
    bool overflow;      /* likewise */
} ChatboxRankStep;

/* Start the text script stored for the player's request-BBS rank, or skip the command if there is none. */
static ChatboxRankStep run_rank_script(const u8 *command, Chatbox *chatbox) {
    u32 rank = reqBBS_read_rank().rank;
    u8 script_id = command[CHATBOX_RANK_TABLE_OFFSET + rank];
    ChatboxRankStep step;

    if (script_id == CHATBOX_RANK_SCRIPT_NONE) {
        /* carry and overflow are those of advancing the data pointer past the command */
        u32 address = (uintptr_t)command;
        u32 next_address = address + CHATBOX_RANK_COMMAND_SIZE;
        step.script_value = script_id;
        step.cursor = command + CHATBOX_RANK_COMMAND_SIZE;
        step.skipped = true;
        step.carry = next_address < address;
        step.overflow = ((~address & next_address) >> 31) != 0;
        return step;
    }

    step.cursor = chatbox_config(chatbox, script_id, &step.script_value);
    step.skipped = false;
    step.carry = false;
    step.overflow = false;
    return step;
}

Next chatbox_8041ABC(void) {
    ChatboxRankStep step = run_rank_script(G(const u8, R4), G(Chatbox, R5));
    R0 = 1;
    R4 = (u32)(uintptr_t)step.cursor;
    cpu.c = step.carry || (!step.skipped && CARRY_FLAG());
    cpu.v = step.overflow || (!step.skipped && OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}
