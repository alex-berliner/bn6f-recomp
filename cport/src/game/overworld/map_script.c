/*
 * overworld/map_script.c
 * The commands of the map scripts.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── MapScriptCmd_end ── */
/* MapScriptCmd_end (08035920): the end-of-script command. Its result is 0. */
static u32 map_script_cmd_end(void) {
    return 0;
}

/* MapScriptCmd_end(void) -> r0 = 0, flags set from r0 */
Next MapScriptCmd_end(void) {
    R0 = map_script_cmd_end();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_jump ── */
MapScriptWord map_script_word_at(u32 offset, u32 script);

/* MapScriptCutsceneCmd_jump: reads the jump target word from the map script
 * and makes it the new script position. Returns that position. */
static u32 map_script_cutscene_jump(u32 script_pos) {
    /* the target word starts at offset 1 from the current script position */
    MapScriptWord target = map_script_word_at(1, script_pos);
    return target.word;
}

/* MapScriptCutsceneCmd_jump(r7 = script position) -> r4 = r7 = new position; flags from 1 (success) */
Next MapScriptCutsceneCmd_jump(void) {
    u32 new_pos = map_script_cutscene_jump(R7);
    R4 = new_pos;
    R7 = new_pos;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_jump_if_progress_in_range ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct {
    u32 value;
    u8 *cursor;
} call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_progress_in_range;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_progress_in_range
call_ReadMapScriptByte_MapScriptCutsceneCmd_jump_if_progress_in_range(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_progress_in_range){result, base};
}

MapScriptWord map_script_word_at(u32 offset, u32 script);
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline u32 call_ReadMapScriptWord_MapScriptCutsceneCmd_jump_if_progress_in_range(u32 offset, u32 script) {
    return map_script_word_at(offset, script).word;
}

enum {
    PROGRESS_RANGE_MIN_OFFSET = 1,
    PROGRESS_RANGE_MAX_OFFSET = 2,
    PROGRESS_RANGE_TARGET_OFFSET = 3,
    PROGRESS_RANGE_COMMAND_SIZE = 7
};

/* Jump to the target when game progress is within the inclusive range.
 * Otherwise skip the entire command. */
static u32 progress_range_cursor(u8 *cursor) {
    s32 progress = eToolkit.GameStatePtr->GameProgress;

    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_progress_in_range min_read =
        call_ReadMapScriptByte_MapScriptCutsceneCmd_jump_if_progress_in_range(PROGRESS_RANGE_MIN_OFFSET, cursor);
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_progress_in_range max_read =
        call_ReadMapScriptByte_MapScriptCutsceneCmd_jump_if_progress_in_range(PROGRESS_RANGE_MAX_OFFSET,
                                                                              min_read.cursor);

    s32 min_progress = min_read.value;
    s32 max_progress = max_read.value;

    if (progress < min_progress || progress > max_progress) {
        return (uintptr_t)max_read.cursor + PROGRESS_RANGE_COMMAND_SIZE;
    }

    u32 target = call_ReadMapScriptWord_MapScriptCutsceneCmd_jump_if_progress_in_range(PROGRESS_RANGE_TARGET_OFFSET,
                                                                                       (uintptr_t)max_read.cursor);
    return target;
}

/* The command finishes with both N and Z clear. */
Next MapScriptCutsceneCmd_jump_if_progress_in_range(void) {
    R7 = progress_range_cursor(G(u8, R7));
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_jump_if_flag_set ── */
u8 read_map_script_byte(u8 *base, u32 offset);
MapScriptHalfword read_map_script_halfword(const u8 *operand);
MapScriptWord map_script_word_at(u32 offset, u32 script);
EventFlagByte story_flag_test(u32 flag);

/* Layout of the jump-if-flag script command, as byte offsets from the script cursor. */
enum {
    FLAG_SELECTOR_OFFSET = 1, /* byte: where the event flag number comes from */
    FLAG_OPERAND_OFFSET_MapScriptCutsceneCmd_jump_if_flag_set =
        2,                                                        /* halfword: flag number given in the script itself */
    JUMP_TARGET_OFFSET_MapScriptCutsceneCmd_jump_if_flag_set = 4, /* word: script address to jump to */
    JUMP_COMMAND_SIZE = 8,
    FLAG_IN_SCRIPT = 0xFF /* selector value: use the halfword operand */
};

/* Result of the cutscene jump-if-flag script command. */
struct CutsceneJump {
    u32 value;        /* jump target (flag set) or event flag number (flag clear) */
    u32 next_script;  /* jump target (flag set) or the following command (flag clear) */
    u32 flag_mask;    /* the tested flag's bit, as left by the flag test */
    u32 flag_address; /* address of the tested flag's byte, as left by the flag test */
};

/*
 * Jump to the script address stored in the command if an event flag is set,
 * else continue with the next command. The flag number is either the halfword
 * operand in the script or a halfword of the map script state, picked by the
 * selector byte.
 */
static struct CutsceneJump cutscene_jump_if_flag(MapScriptState *state, u8 *script) {
    struct CutsceneJump result;
    u32 flag;
    u8 selector = read_map_script_byte(script, FLAG_SELECTOR_OFFSET);

    if (selector == FLAG_IN_SCRIPT) {
        flag = read_map_script_halfword(script + FLAG_OPERAND_OFFSET_MapScriptCutsceneCmd_jump_if_flag_set).halfword;
    } else {
        /* The selector is a byte offset into the map script state. */
        flag = *(u16 *)&state->Unk_00[selector];
    }

    EventFlagByte flag_byte = story_flag_test(flag);
    result.flag_mask = flag_byte.mask;
    result.flag_address = flag_byte.address;

    if ((flag_byte.value & flag_byte.mask) != 0) {
        u32 jump_target =
            map_script_word_at(JUMP_TARGET_OFFSET_MapScriptCutsceneCmd_jump_if_flag_set, (uintptr_t)script).word;
        result.value = jump_target;
        result.next_script = jump_target;
    } else {
        result.value = flag;
        result.next_script = (uintptr_t)(script + JUMP_COMMAND_SIZE);
    }

    return result;
}

/* MapScriptCutsceneCmd_jump_if_flag_set(r5 = map script state, r7 = script cursor)
 * -> r1 = flag mask, r3 = flag byte address, r4 = jump target or flag, r7 = new cursor, nz */
Next MapScriptCutsceneCmd_jump_if_flag_set(void) {
    struct CutsceneJump jump = cutscene_jump_if_flag(G(MapScriptState, R5), G(u8, R7));
    R0 = 1;
    R1 = jump.flag_mask;
    R3 = jump.flag_address;
    R4 = jump.value;
    R7 = jump.next_script;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_jump_if_flag_range_set ── */
/*
 * MapScriptCutsceneCmd "jump if event-flag range is set" (0x08035992).
 *
 * Inline arguments in the script stream:
 *   +1: byte     - number of consecutive event flags to test
 *   +2: halfword - first event flag of the range
 *   +4: word     - script position to jump to when the whole range is set
 *
 * When every flag in the range is set, the inline word becomes the new script
 * position. Otherwise the interpreter skips the whole command. Like every
 * script command, this one reports "continue".
 */

u8 read_map_script_byte(u8 *base, u32 offset);
MapScriptHalfword read_map_script_halfword(const u8 *operand);
MapScriptWord map_script_word_at(u32 offset, u32 script);
EventFlagRange test_event_flag_range(u32 flag, u32 count);

enum {
    FLAG_COUNT_OFFSET = 1,
    FIRST_FLAG_OFFSET = 2,
    JUMP_TARGET_OFFSET_MapScriptCutsceneCmd_jump_if_flag_range_set = 4,
    FLAG_RANGE_JUMP_CMD_BYTES = 8 /* size of the whole command in the script stream */
};

/* True when all of the flags are set. The second argument is not used by the test. */
bool event_flag_range_set(u32 desc_word, u32 desc_byte_b) {
    return test_event_flag_range(desc_word, desc_byte_b).allSet != 0;
}

typedef struct {
    u32 next_script;     /* new script position after the command */
    u32 last_read;       /* value of the last script read, left for the interpreter */
    u32 flags_remaining; /* loop counter left by the flag range test */
} FlagRangeJumpResult;

static FlagRangeJumpResult cmd_jump_if_flag_range_set(u8 *script) {
    FlagRangeJumpResult out;

    u32 flag_count = read_map_script_byte(script, FLAG_COUNT_OFFSET);
    u32 first_flag = read_map_script_halfword(script + FIRST_FLAG_OFFSET).halfword;
    EventFlagRange range = test_event_flag_range(first_flag, flag_count);

    out.flags_remaining = range.remaining;
    if (range.allSet != 0) {
        /* All flags in the range are set: jump to the inline position. */
        u32 target =
            map_script_word_at(JUMP_TARGET_OFFSET_MapScriptCutsceneCmd_jump_if_flag_range_set, (uintptr_t)script).word;
        out.next_script = target;
        out.last_read = target;
    } else {
        /* Range not fully set: skip past the command's inline data. */
        out.next_script = (uintptr_t)(script + FLAG_RANGE_JUMP_CMD_BYTES);
        out.last_read = first_flag;
    }
    return out;
}

Next MapScriptCutsceneCmd_jump_if_flag_range_set(void) {
    FlagRangeJumpResult out = cmd_jump_if_flag_range_set(G(u8, R7));
    R7 = out.next_script;
    R4 = out.last_read;
    R2 = out.flags_remaining;
    R0 = 1;
    SET_FLAGS_NZ(R0); /* continue status */
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_jump_if_flag_clear ── */
u8 read_map_script_byte(u8 *base, u32 offset);
MapScriptHalfword read_map_script_halfword(const u8 *operand);
EventFlagByte story_flag_test(u32 flag);
MapScriptWord map_script_word_at(u32 offset, u32 script);

/* Layout of the jump-if-flag-clear command, and the operand value that selects an inline flag ID. */
enum {
    FLAG_OPERAND_OFFSET_MapScriptCutsceneCmd_jump_if_flag_clear =
        1,                     /* byte: offset of the flag ID in the script state, or FLAG_ID_IMMEDIATE */
    FLAG_IMMEDIATE_OFFSET = 2, /* halfword: inline flag ID */
    JUMP_TARGET_OFFSET_MapScriptCutsceneCmd_jump_if_flag_clear = 4, /* word: script address to jump to */
    COMMAND_SIZE_MapScriptCutsceneCmd_jump_if_flag_clear = 8,
    FLAG_ID_IMMEDIATE = 0xFF
};

/* Result of the jump-if-flag-clear command. */
typedef struct {
    u32 flag_or_target;    /* flag ID when the flag is set, jump target when it is clear */
    u32 next_cursor;       /* script read position for the next command */
    u32 flag_mask;         /* the tested flag's bit in its byte */
    u32 flag_byte_address; /* address of the byte holding the tested flag */
} CutsceneJumpResult;

/* Reads a flag operand. If the flag is set, skips the jump operand and falls through.
 * If it is clear, jumps to the target word. */
static CutsceneJumpResult cutscene_jump_if_flag_clear(MapScriptState *script_base, u8 *cursor) {
    CutsceneJumpResult out;
    u32 flag_id;
    u8 flag_operand;
    EventFlagByte flag_state;
    u32 target;

    /* Flag operand: a byte giving where the flag ID is stored in the script state,
     * or 0xFF followed by an inline 16-bit flag ID. */
    flag_operand = read_map_script_byte(cursor, FLAG_OPERAND_OFFSET_MapScriptCutsceneCmd_jump_if_flag_clear);
    if (flag_operand == FLAG_ID_IMMEDIATE) {
        flag_id = read_map_script_halfword(cursor + FLAG_IMMEDIATE_OFFSET).halfword;
    } else {
        const u8 *state_bytes = (const u8 *)script_base;
        flag_id = *(const u16 *)&state_bytes[flag_operand];
    }

    flag_state = story_flag_test(flag_id);
    out.flag_mask = flag_state.mask;
    out.flag_byte_address = flag_state.address;
    if ((flag_state.value & flag_state.mask) != 0) {
        /* Flag is set: skip the jump operand and continue with the next command. */
        out.flag_or_target = flag_id;
        out.next_cursor = (uintptr_t)cursor + COMMAND_SIZE_MapScriptCutsceneCmd_jump_if_flag_clear;
    } else {
        /* Flag is clear: jump to the target address in the script. */
        target = map_script_word_at(JUMP_TARGET_OFFSET_MapScriptCutsceneCmd_jump_if_flag_clear, (uintptr_t)cursor).word;
        out.flag_or_target = target;
        out.next_cursor = target;
    }
    return out;
}

/* MapScriptCutsceneCmd_jump_if_flag_clear(r5 = script base, r7 = script cursor) -> r1, r3, r4, r7; flags from r0 = 1 */
Next MapScriptCutsceneCmd_jump_if_flag_clear(void) {
    CutsceneJumpResult out = cutscene_jump_if_flag_clear(G(MapScriptState, R5), G(u8, R7));
    R1 = out.flag_mask;
    R3 = out.flag_byte_address;
    R4 = out.flag_or_target;
    R7 = out.next_cursor;
    SET_FLAGS_NZ(1); /* the original ends with mov r0, #1 on both paths */
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_jump_if_flag_range_clear ── */
/* Operand offsets from the command's script cursor, and the command's size. */
enum {
    RANGE_LENGTH_OPERAND_OFFSET = 1, /* byte operand: flag range length */
    RANGE_START_OPERAND_OFFSET = 2,  /* halfword operand: first flag of the range */
    JUMP_TARGET_OPERAND_OFFSET = 4,  /* word operand: jump target */
    COMMAND_SIZE_BYTES = 8,          /* whole command, skipped when not jumping */
};

u8 read_map_script_byte(u8 *base, u32 offset);
MapScriptHalfword read_map_script_halfword(const u8 *operand);
EventFlagRange test_event_flag_range(u32 flag, u32 count);
MapScriptWord map_script_word_at(u32 offset, u32 script);

/* cursor: the script cursor after the command.
 * last_value: the last operand the command read (the jump target if it jumps,
 * else the first flag of the range).
 * range_test: what the flag range test left behind. */
typedef struct {
    u32 cursor;
    u32 last_value;
    EventFlagRange range_test;
} CutsceneJumpResult_MapScriptCutsceneCmd_jump_if_flag_range_clear;

/* Reads a flag-range operand pair from the map script and tests that range.
 * If the test reports allSet, skips the whole command. Otherwise jumps to the
 * target word. */
static CutsceneJumpResult_MapScriptCutsceneCmd_jump_if_flag_range_clear cutscene_jump_if_flag_range_clear(
    u8 *script_cursor) {
    u32 range_length = read_map_script_byte(script_cursor, RANGE_LENGTH_OPERAND_OFFSET);
    u32 range_start = read_map_script_halfword(script_cursor + RANGE_START_OPERAND_OFFSET).halfword;

    EventFlagRange range_test = test_event_flag_range(range_start, range_length);

    if (range_test.allSet != 0) {
        /* Skip the whole command. */
        u32 next_command = (uintptr_t)(script_cursor + COMMAND_SIZE_BYTES);
        return (CutsceneJumpResult_MapScriptCutsceneCmd_jump_if_flag_range_clear){next_command, range_start,
                                                                                  range_test};
    }

    /* Jump to the target word. */
    u32 target = map_script_word_at(JUMP_TARGET_OPERAND_OFFSET, (uintptr_t)script_cursor).word;
    return (CutsceneJumpResult_MapScriptCutsceneCmd_jump_if_flag_range_clear){target, target, range_test};
}

/* MapScriptCutsceneCmd_jump_if_flag_range_clear: 080359EE-08035A1A THUMB */
Next MapScriptCutsceneCmd_jump_if_flag_range_clear(void) {
    CutsceneJumpResult_MapScriptCutsceneCmd_jump_if_flag_range_clear jump =
        cutscene_jump_if_flag_range_clear(G(u8, R7));
    R1 = jump.range_test.lastMask;
    R2 = jump.range_test.remaining;
    R3 = jump.range_test.lastByte;
    R4 = jump.last_value;
    R7 = jump.cursor;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_jump_if_mem_equals ── */
MapScriptWord map_script_word_at(u32 offset, u32 script);
u8 read_map_script_byte(u8 *base, u32 offset);
MapScriptHalfword read_map_script_halfword(const u8 *operand);

/* Value type byte of the command: how wide the compared memory value is. */
enum {
    MEM_COMPARE_HALFWORD = 1,
    MEM_COMPARE_WORD = 2
    /* any other value compares a byte */
};

/* Command layout: operand offsets and the total size for each value type. */
enum {
    TYPE_OFFSET = 1,
    ADDRESS_OFFSET = 2,
    DESTINATION_OFFSET_MapScriptCutsceneCmd_jump_if_mem_equals = 6,
    VALUE_OFFSET = 10,
    BYTE_COMMAND_SIZE = 11,
    HALFWORD_COMMAND_SIZE = 12,
    WORD_COMMAND_SIZE = 14
};

typedef struct {
    u32 destination; /* script pointer to jump to on a match */
    u32 last_value;  /* expected value on a match, otherwise the command size */
    u32 next_script; /* next script command */
} JumpIfMemEqualsResult;

/* Cutscene command: jump if the value in memory equals the expected value.
 * Layout: +1 value type (byte), +2 memory address (word), +6 jump destination (word),
 * +10 expected value (byte, halfword or word). */
static JumpIfMemEqualsResult jump_if_mem_equals(u8 *script) {
    JumpIfMemEqualsResult result;

    MapScriptWord address = map_script_word_at(ADDRESS_OFFSET, (uintptr_t)script);
    u32 destination =
        map_script_word_at(DESTINATION_OFFSET_MapScriptCutsceneCmd_jump_if_mem_equals, (uintptr_t)script).word;
    u8 type = read_map_script_byte(script, TYPE_OFFSET);

    u32 expected;
    u32 actual;
    u32 command_size;

    if (type == MEM_COMPARE_HALFWORD) {
        expected = read_map_script_halfword(script + VALUE_OFFSET).halfword;
        actual = *address.halfword_address;
        command_size = HALFWORD_COMMAND_SIZE;
    } else if (type == MEM_COMPARE_WORD) {
        expected = map_script_word_at(VALUE_OFFSET, (uintptr_t)script).word;
        actual = *address.word_address;
        command_size = WORD_COMMAND_SIZE;
    } else {
        expected = read_map_script_byte(script, VALUE_OFFSET);
        actual = *address.byte_address;
        command_size = BYTE_COMMAND_SIZE;
    }

    result.destination = destination;
    if (actual == expected) {
        result.last_value = expected;
        result.next_script = destination;
    } else {
        result.last_value = command_size;
        result.next_script = (uintptr_t)script + command_size;
    }
    return result;
}

/* MapScriptCutsceneCmd_jump_if_mem_equals(r7 = script pointer) -> r1, r4, r7, nz */
Next MapScriptCutsceneCmd_jump_if_mem_equals(void) {
    JumpIfMemEqualsResult result = jump_if_mem_equals(G(u8, R7));
    R0 = 1; /* continue running the script */
    R1 = result.destination;
    R4 = result.last_value;
    R7 = result.next_script;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_jump_if_key_item_in_range ── */
u8 read_map_script_byte(u8 *base, u32 offset);
CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex);
MapScriptWord map_script_word_at(u32 offset, u32 script);

typedef struct {
    u32 next_script; /* next script position */
    u32 min_count;   /* lower bound read from the script */
    u32 last_read;   /* last value read from the script: the upper bound or the jump target */
    u32 flag_lhs;    /* operands of the last add, which decides C and V */
    u32 flag_rhs;
} KeyItemRangeJump;

enum {
    CMD_ARG_ITEM = 1,
    CMD_ARG_MIN = 2,
    CMD_ARG_MAX = 3,
    CMD_ARG_TARGET = 4,
    CMD_LENGTH_MapScriptCutsceneCmd_jump_if_key_item_in_range = 8
};

/* Map script command: jump to the target address if the player's count of a
 * key item lies within [min, max], else continue with the next command. */
static KeyItemRangeJump jump_if_key_item_in_range(u8 *script, u32 script_address) {
    KeyItemRangeJump result;

    u8 item = read_map_script_byte(script, CMD_ARG_ITEM);
    s32 count = check_key_item_CheckKeyItem(item).item_count;

    u8 min_count = read_map_script_byte(script, CMD_ARG_MIN);
    u8 max_count = read_map_script_byte(script, CMD_ARG_MAX);
    result.min_count = min_count;

    if (count < min_count || count > max_count) {
        result.next_script = script_address + CMD_LENGTH_MapScriptCutsceneCmd_jump_if_key_item_in_range;
        result.last_read = max_count;
        result.flag_lhs = script_address;
        result.flag_rhs = CMD_LENGTH_MapScriptCutsceneCmd_jump_if_key_item_in_range;
    } else {
        MapScriptWord target = map_script_word_at(CMD_ARG_TARGET, script_address);
        result.next_script = target.word;
        result.last_read = target.word;
        result.flag_lhs = target.word;
        result.flag_rhs = 0;
    }
    return result;
}

Next MapScriptCutsceneCmd_jump_if_key_item_in_range(void) {
    KeyItemRangeJump result = jump_if_key_item_in_range(G(u8, R7), R7);
    R1 = result.min_count;
    R4 = result.last_read;
    R7 = result.next_script;
    SET_FLAGS_ADD(result.flag_lhs, result.flag_rhs);
    SET_FLAGS_NZ(R0 = 1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_jump_if_chip_count_in_range ── */
u8 read_map_script_byte(u8 *base, u32 offset);
MapScriptHalfword read_map_script_halfword(const u8 *operand);
ChipSum compute_chip_count(u32 chip_id);
ChipCodeCount count_chip_code(u32 chip_id, u32 code, u32 previous_chip_id, u32 previous_code_index);
MapScriptWord map_script_word_at(u32 offset, u32 script);

enum {
    /* Byte offsets of the command's operands from the script cursor. */
    CHIP_ID_OFFSET = 1,
    CHIP_CODE_OFFSET = 3,
    MIN_COUNT_OFFSET = 4,
    MAX_COUNT_OFFSET = 5,
    JUMP_TARGET_OFFSET_MapScriptCutsceneCmd_jump_if_chip_count_in_range = 6,
    /* Length of the whole command, skipped when the jump is not taken. */
    COMMAND_SIZE_MapScriptCutsceneCmd_jump_if_chip_count_in_range = 10,
    /* Chip code operand that selects the total count over all codes. */
    CHIP_CODE_TOTAL = 0xFF
};

/* What the command leaves behind:
 *  - cursor:           the new script cursor
 *  - min_count:        the lower bound of the range
 *  - last_operand:     the last value read from the script (upper bound or jump target)
 *  - last_offset_byte: the upper bound's offset, or the first byte of the jump target
 *  - flag_lhs/flag_rhs: the operands of the last flag-setting add, which gives C and V */
typedef struct {
    u32 cursor;
    u32 min_count;
    u32 last_operand;
    u32 flag_lhs;
    u32 flag_rhs;
} ChipCountJumpResult;

/* Jump if the chip count is within [min, max]. The count is the total chip count
 * (chip code 0xFF) or the count of one chip code. If it is in range, the script
 * jumps to the 32-bit target that follows. Otherwise it skips past the command.
 * chip_id_value is set from the last get_chip_count_of_code call; it stays as it is when there is none.
 * code_index is set from the last count_chip_code call; it stays as it is when there is none. */
static ChipCountJumpResult jump_if_chip_count_in_range(u8 *script, u32 script_address, u32 quantity_offset,
                                                       u32 *chip_id_value, u32 *code_index) {
    ChipCountJumpResult result;
    MapScriptWord target;
    u32 chip_code, chip_id;
    s32 chip_count;
    u8 min_count, max_count;

    chip_code = read_map_script_byte(script, CHIP_CODE_OFFSET);
    chip_id = read_map_script_halfword(script + CHIP_ID_OFFSET).halfword;

    if (chip_code == CHIP_CODE_TOTAL) {
        chip_count = compute_chip_count(chip_id).count;
    } else {
        ChipCodeCount code_count = count_chip_code(chip_id, chip_code, quantity_offset, *code_index);
        *code_index = code_count.code_index;
        *chip_id_value = code_count.chip_id;
        chip_count = code_count.count;
    }

    /* Inclusive bounds, read from the script. */
    min_count = read_map_script_byte(script, MIN_COUNT_OFFSET);
    max_count = read_map_script_byte(script, MAX_COUNT_OFFSET);
    result.min_count = min_count;

    if (chip_count < min_count || chip_count > max_count) {
        /* Out of range: skip the command. */
        result.cursor = script_address + COMMAND_SIZE_MapScriptCutsceneCmd_jump_if_chip_count_in_range;
        result.last_operand = max_count;
        result.flag_lhs = script_address;
        result.flag_rhs = COMMAND_SIZE_MapScriptCutsceneCmd_jump_if_chip_count_in_range;
        return result;
    }

    /* In range: the 32-bit jump target becomes the cursor (flags as an add of 0). */
    target = map_script_word_at(JUMP_TARGET_OFFSET_MapScriptCutsceneCmd_jump_if_chip_count_in_range, script_address);
    result.cursor = target.word;
    result.last_operand = target.word;
    result.flag_lhs = target.word;
    result.flag_rhs = 0;
    return result;
}

Next MapScriptCutsceneCmd_jump_if_chip_count_in_range(void) {
    ChipCountJumpResult jump = jump_if_chip_count_in_range(G(u8, R7), R7, R2, &R2, &R3);
    R7 = jump.cursor;
    R1 = jump.min_count;
    R4 = jump.last_operand;
    SET_FLAGS_ADD(jump.flag_lhs, jump.flag_rhs);
    /* The command returns 1; this last flag update sets N and Z, leaving C and V. */
    SET_FLAGS_NZ((R0 = 1));
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_coordinate_trigger_equals_cmd_8035afa ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r7;
} call_ReadMapScriptSignedByte_result;
/* register form: generated wrapper: ReadMapScriptSignedByte has no typed C interface yet */
static inline call_ReadMapScriptSignedByte_result call_ReadMapScriptSignedByte(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptSignedByte);
    return (call_ReadMapScriptSignedByte_result){R4, R7};
}

typedef struct {
    u32 r0, r1, r2, r3, r5, r7, r8, r9, r10, r11, r12;
} call_checkCoordinateTrigger_8031a7a_result;
/* register form: generated wrapper: checkCoordinateTrigger_8031a7a has no typed C interface yet */
static inline call_checkCoordinateTrigger_8031a7a_result call_checkCoordinateTrigger_8031a7a(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkCoordinateTrigger_8031a7a);
    return (call_checkCoordinateTrigger_8031a7a_result){R0, R1, R2, R3, R5, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r4, r7;
} call_ReadMapScriptByte_result_MapScriptCutsceneCmd_coordinate_trigger_equals_cmd_8035afa;
/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_coordinate_trigger_equals_cmd_8035afa
call_ReadMapScriptByte_MapScriptCutsceneCmd_coordinate_trigger_equals_cmd_8035afa(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_coordinate_trigger_equals_cmd_8035afa){R4, R7};
}

typedef struct {
    u32 r4;
} call_ReadMapScriptWord_result_MapScriptCutsceneCmd_coordinate_trigger_equals_cmd_8035afa;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_MapScriptCutsceneCmd_coordinate_trigger_equals_cmd_8035afa
call_ReadMapScriptWord_MapScriptCutsceneCmd_coordinate_trigger_equals_cmd_8035afa(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_MapScriptCutsceneCmd_coordinate_trigger_equals_cmd_8035afa){R4};
}

/* Script command: compare the player's coordinate trigger result with a script byte.
 * Reads a signed byte, which becomes the high half of the player's Z coordinate, and
 * runs the coordinate trigger. If the trigger value equals the next script byte, the
 * word that follows becomes the new script position. Otherwise the script skips 7 bytes.
 * return_addr is the LR the command was entered with; the original pushes it on the
 * guest stack for the whole command and pops it at the end.
 * Returns the new script read pointer (r7). */
static u32 coordinate_trigger_equals_cmd(u32 script_ptr, u32 return_addr) {
    /* register form: the original pushes LR onto the guest stack before its first call
     * and the callees run with that frame in place, so the saved LR must sit at a real
     * guest stack address. */
    SP -= 4;
    ST32(SP, return_addr);

    /* Read the signed offset byte; it becomes the high half of the Z coordinate. */
    call_ReadMapScriptSignedByte_result offset_read = call_ReadMapScriptSignedByte(2, script_ptr);
    u32 script = offset_read.r7;

    /* Player position, with the signed offset folded into Z. */
    GameState *game_state = G(GameState, LD32((u32)(uintptr_t)&eToolkit + oToolkit_GameStatePtr));
    OWPlayerObject *player = G(OWPlayerObject, LD32((u32)(uintptr_t)game_state + oGameState_OverworldPlayerObjectPtr));
    u32 x = LD32((u32)(uintptr_t)player + oOWPlayerObject_X);
    u32 y = LD32((u32)(uintptr_t)player + oOWPlayerObject_Y);
    u32 z = LD32((u32)(uintptr_t)player + oOWPlayerObject_Z) + (offset_read.r4 << 16);

    /* register form: the trigger check reads the (x, y, z) triple through a guest pointer
     * to a temporary stack buffer, so the buffer must live at a real guest address. */
    SP -= 12;
    ST32(SP, x);
    ST32(SP + 4, y);
    ST32(SP + 8, z);
    call_checkCoordinateTrigger_8031a7a_result trigger = call_checkCoordinateTrigger_8031a7a(SP);
    SP += 12;

    /* Use the first trigger result; fall back to the second if it is zero. */
    u32 trigger_value = trigger.r0;
    if (trigger_value == 0) {
        trigger_value = trigger.r1;
    }

    /* Compare against the next script byte. */
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_coordinate_trigger_equals_cmd_8035afa expected =
        call_ReadMapScriptByte_MapScriptCutsceneCmd_coordinate_trigger_equals_cmd_8035afa(1, script);
    script = expected.r7;

    u32 next_script;
    if (trigger_value == expected.r4) {
        /* Match: the following word is the new script position. */
        call_ReadMapScriptWord_result_MapScriptCutsceneCmd_coordinate_trigger_equals_cmd_8035afa target =
            call_ReadMapScriptWord_MapScriptCutsceneCmd_coordinate_trigger_equals_cmd_8035afa(3, script);
        next_script = target.r4;
    } else {
        /* No match: skip the 7-byte payload. */
        next_script = script + 7;
    }

    /* Pop the saved LR; the adapter returns to the caller. */
    SP += 4;
    return next_script;
}

/* MapScriptCutsceneCmd_coordinate_trigger_equals_cmd_8035afa (0x08035AFA)
 * inputs: r7 (script pointer), r10 (toolkit), lr (return address)
 * outputs: r7 (next script pointer), nz (from r0 = 1) */
Next MapScriptCutsceneCmd_coordinate_trigger_equals_cmd_8035afa(void) {
    R7 = coordinate_trigger_equals_cmd(R7, LR);
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_coordinate_trigger_not_equal_cmd_8035b44 ── */
/* Map-script command 0x8035b44 -- "coordinate trigger, not equal".
 * Reads a signed operand byte, folds it (shifted into the top halfword) into the
 * player's third coordinate word and asks checkCoordinateTrigger for the trigger
 * value at the player's position.  While that value equals the next script byte
 * the interpreter merely skips this 7-byte command (script pc += 7); once it
 * differs the pc jumps to the word operand that follows.  Always answers 1
 * ("keep interpreting"). */

/* Raw player-object field offsets as in the disassembly. */
#define PLAYER_COORD_X 0x1C
#define PLAYER_COORD_Y 0x20
#define PLAYER_COORD_Z 0x24

/* Both halves of checkCoordinateTrigger_8031a7a's answer, as the callee leaves
 * them in r0/r1; the command falls back to r1 when r0 comes back zero. */
typedef struct {
    u32 primary;  /* r0 */
    u32 fallback; /* r1 */
} CoordinateTriggerAnswer;

/* What the command leaves behind for the script interpreter. */
typedef struct {
    u32 script_pc; /* r7: where interpretation continues */
    u32 status;    /* r0: always 1 ("keep running") */
} MapScriptCommandResult;

/* register form: calls ReadMapScriptSignedByte outside this file, which has no typed
 * C interface yet (operand size in r6 = 2, result in r4, as the original relies on) */
static u32 read_map_script_signed_byte(void) {
    R6 = 2;
    GUEST_CALL(ReadMapScriptSignedByte);
    return R4;
}

/* register form: calls ReadMapScriptByte outside this file, which has no typed C
 * interface yet (operand size in r6 = 1, result in r4) */
static u32 read_map_script_byte_MapScriptCutsceneCmd_coordinate_trigger_not_equal_cmd_8035b44(void) {
    R6 = 1;
    GUEST_CALL(ReadMapScriptByte);
    return R4;
}

/* register form: calls ReadMapScriptWord outside this file, which has no typed C
 * interface yet (operand size in r6 = 3, result in r4) */
static u32 read_map_script_word_MapScriptCutsceneCmd_coordinate_trigger_not_equal_cmd_8035b44(void) {
    R6 = 3;
    GUEST_CALL(ReadMapScriptWord);
    return R4;
}

/* register form: calls checkCoordinateTrigger_8031a7a outside this file, which has
 * no typed C interface yet (takes the coordinate triple by guest address) */
static CoordinateTriggerAnswer check_coordinate_trigger(u32 coords_addr) {
    CoordinateTriggerAnswer answer;
    R0 = coords_addr;
    GUEST_CALL(checkCoordinateTrigger_8031a7a);
    answer.primary = R0;
    answer.fallback = R1;
    return answer;
}

/* Equal trigger value -> fall through past this command; not equal -> jump to the
 * word operand. */
static MapScriptCommandResult run_coordinate_trigger_not_equal(u32 script_pc /* r7 */,
                                                               u32 return_addr /* lr on entry */) {
    MapScriptCommandResult out;

    /* register form: the whole command runs on the guest stack -- push {lr} saves
     * the return address at SP_entry-4 and a 3-word coordinate buffer is placed
     * below it; its guest address is handed to checkCoordinateTrigger and every
     * callee must see the original's sp, so the writes land byte-for-byte alike */
    SP -= 4; /* push {lr} */
    ST32(SP, return_addr);

    u32 operand = read_map_script_signed_byte();

    GameState *game_state = G(GameState, LD32((u32)(uintptr_t)&eToolkit + oToolkit_GameStatePtr));
    Rec_run_coordinate_trigger_not_equal_player *player =
        G(Rec_run_coordinate_trigger_not_equal_player,
          LD32((u32)(uintptr_t)game_state + oGameState_OverworldPlayerObjectPtr));
    u32 x = LD32((u32)(uintptr_t)player + PLAYER_COORD_X);
    u32 y = LD32((u32)(uintptr_t)player + PLAYER_COORD_Y);
    u32 z = LD32((u32)(uintptr_t)player + PLAYER_COORD_Z) + (operand << 16);

    SP -= 12; /* coordinate triple below the saved lr */
    ST32(SP, x);
    ST32(SP + 4, y);
    ST32(SP + 8, z);
    CoordinateTriggerAnswer answer = check_coordinate_trigger(SP);
    SP += 12;

    /* The command uses the callee's r1 answer only when its r0 is zero. */
    u32 trigger_value = answer.primary != 0 ? answer.primary : answer.fallback;

    u32 compare_byte = read_map_script_byte_MapScriptCutsceneCmd_coordinate_trigger_not_equal_cmd_8035b44();
    if (trigger_value == compare_byte) {
        out.script_pc = script_pc + 7; /* equal: skip this 7-byte command */
    } else {
        out.script_pc =
            read_map_script_word_MapScriptCutsceneCmd_coordinate_trigger_not_equal_cmd_8035b44(); /* not equal: jump to the word operand */
    }

    SP += 4; /* pop {pc} */
    out.status = 1;
    return out;
}

/* 0x8035b44 (r7 = script pc, r10 = toolkit, lr = return address) -> r7, r0 = 1, nz */
Next MapScriptCutsceneCmd_coordinate_trigger_not_equal_cmd_8035b44(void) {
    MapScriptCommandResult result = run_coordinate_trigger_not_equal(R7, LR);
    R7 = result.script_pc;
    R0 = result.status;
    SET_FLAGS_NZ(result.status);
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_jump_if_coord_interaction_value_equals ── */
u8 read_map_script_byte(u8 *base, u32 offset);
MapScriptWord map_script_word_at(u32 offset, u32 script);

/* Command layout: opcode, expected value byte, destination word. */
enum {
    EXPECTED_VALUE_OFFSET = 1,
    DESTINATION_OFFSET = 2,
    COMMAND_SIZE_MapScriptCmd_jump_if_coord_interaction_value_equals = 6
};

/* Result of the script command: the new script pointer, the last value read
 * from the script, the read offset or first byte left by the reader, and the
 * operands of the last addition, which decide the C and V flags left for the
 * caller. */
typedef struct {
    u32 script;
    u32 valueRead;
    u32 addLhs;
    u32 addRhs;
} CoordJumpResult;

/* Script command: jump if the current coordinate interaction value equals the
 * byte operand. Layout after the opcode: value byte, then a destination word
 * (the not-equal path skips the whole command). */
static CoordJumpResult jump_if_coord_interaction_value_equals(u8 *script) {
    CoordJumpResult result;
    GameState *gameState = eToolkit.GameStatePtr;
    u32 currentValue = gameState->CoordInteractionValue;
    u32 expectedValue = read_map_script_byte(script, EXPECTED_VALUE_OFFSET);
    u32 scriptAddress = (uintptr_t)script;

    if (currentValue == expectedValue) {
        MapScriptWord destination = map_script_word_at(DESTINATION_OFFSET, scriptAddress);
        result.script = destination.word;
        result.valueRead = destination.word;
        result.addLhs = destination.word;
        result.addRhs = 0;
    } else {
        result.script = scriptAddress + COMMAND_SIZE_MapScriptCmd_jump_if_coord_interaction_value_equals;
        result.valueRead = expectedValue;
        result.addLhs = scriptAddress;
        result.addRhs = COMMAND_SIZE_MapScriptCmd_jump_if_coord_interaction_value_equals;
    }
    return result;
}

Next MapScriptCmd_jump_if_coord_interaction_value_equals(void) {
    CoordJumpResult result = jump_if_coord_interaction_value_equals(G(u8, R7));
    R0 = 1;
    R4 = result.valueRead;
    R7 = result.script;
    SET_FLAGS_ADD(result.addLhs, result.addRhs);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_jump_if_coord_interaction_value_not_equal ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct {
    u32 result;
    u32 base;
} call_ReadMapScriptByte_result_MapScriptCmd_jump_if_coord_interaction_value_not_equal;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCmd_jump_if_coord_interaction_value_not_equal
call_ReadMapScriptByte_MapScriptCmd_jump_if_coord_interaction_value_not_equal(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_MapScriptCmd_jump_if_coord_interaction_value_not_equal){result,
                                                                                                  (u32)(uintptr_t)base};
}

MapScriptWord map_script_word_at(u32 offset, u32 script);
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline u32 call_ReadMapScriptWord_MapScriptCmd_jump_if_coord_interaction_value_not_equal(u32 offset,
                                                                                                u32 script) {
    return map_script_word_at(offset, script).word;
}

/* Layout of the command in the map script: opcode, compare byte, 32-bit jump target. */
enum {
    COMPARE_BYTE_OFFSET = 1,
    JUMP_TARGET_OFFSET_MapScriptCmd_jump_if_coord_interaction_value_not_equal = 2,
    COMMAND_SIZE_MapScriptCmd_jump_if_coord_interaction_value_not_equal = 6
};

/* MapScriptCmd_jump_if_coord_interaction_value_not_equal: 08035BB2-08035BD6 THUMB, bn6f map_script_cutscene.s:561
 *
 * Compares the command's byte operand with the current coord interaction value.
 * If they are equal, the script continues after this command. Otherwise it
 * jumps to the address in the command's word operand.
 * Returns the new script position. */
static u32 jump_if_coord_interaction_value_not_equal(u8 *scriptPos) {
    u32 interactionValue = eToolkit.GameStatePtr->CoordInteractionValue;

    call_ReadMapScriptByte_result_MapScriptCmd_jump_if_coord_interaction_value_not_equal byteRead =
        call_ReadMapScriptByte_MapScriptCmd_jump_if_coord_interaction_value_not_equal(COMPARE_BYTE_OFFSET, scriptPos);
    u32 compareValue = byteRead.result;
    u32 commandStart = byteRead.base;

    if (interactionValue == compareValue) {
        /* Matching value: skip the whole command. */
        return commandStart + COMMAND_SIZE_MapScriptCmd_jump_if_coord_interaction_value_not_equal;
    }

    /* Not matching: read the jump target and go there. */
    return call_ReadMapScriptWord_MapScriptCmd_jump_if_coord_interaction_value_not_equal(
        JUMP_TARGET_OFFSET_MapScriptCmd_jump_if_coord_interaction_value_not_equal, commandStart);
}

/* MapScriptCmd_jump_if_coord_interaction_value_not_equal(r7 = script pos) -> r7, nz */
Next MapScriptCmd_jump_if_coord_interaction_value_not_equal(void) {
    R7 = jump_if_coord_interaction_value_not_equal(G(u8, R7));
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_jump_if_player_z_equals ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_map_script_signed_halfword(u8 *base, u32 offset);
typedef struct {
    u32 operand;
    u32 next_pc;
} call_ReadMapScriptSignedHalfword_result_MapScriptCmd_jump_if_player_z_equals;
/* generated wrapper: ReadMapScriptSignedHalfword calls its typed function read_map_script_signed_halfword directly (C values, no guest registers) */
static inline call_ReadMapScriptSignedHalfword_result_MapScriptCmd_jump_if_player_z_equals
call_ReadMapScriptSignedHalfword_MapScriptCmd_jump_if_player_z_equals(u32 offset, u8 *base) {
    u32 result = read_map_script_signed_halfword(base, offset);
    return (call_ReadMapScriptSignedHalfword_result_MapScriptCmd_jump_if_player_z_equals){result, (u32)(uintptr_t)base};
}

MapScriptWord map_script_word_at(u32 offset, u32 script);
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline u32 call_ReadMapScriptWord_MapScriptCmd_jump_if_player_z_equals(u32 offset, u32 script) {
    return map_script_word_at(offset, script).word;
}

/* Byte layout of the jump-if-Z-equals script command. */
enum {
    /* opcode (1) + signed halfword operand (2) + 4-byte target word (4) */
    JUMP_IF_Z_CMD_LENGTH = 7,
    /* bytes consumed before the target word: opcode (1) + halfword operand (2) */
    JUMP_IF_Z_BYTES_BEFORE_TARGET = 3,
};

/* MapScriptCmd_jump_if_player_z_equals:
 *   Map-script opcode: jump to a target if the overworld player's Z
 *   coordinate equals a signed halfword operand in the script.
 *   inputs:  script position (map-script PC)
 *   outputs: next script position
 */
static u32 map_script_jump_if_player_z(u8 *script_pc) {
    GameState *game = eToolkit.GameStatePtr;
    OWPlayerObject *player = game->OverworldPlayerObjectPtr;
    s32 player_z = (s32)player->Z >> 16;

    /* Read the signed halfword operand (mode 1: halfword).
     * Returns the operand and the advanced script position. */
    call_ReadMapScriptSignedHalfword_result_MapScriptCmd_jump_if_player_z_equals operand_read =
        call_ReadMapScriptSignedHalfword_MapScriptCmd_jump_if_player_z_equals(1, script_pc);
    s32 operand = operand_read.operand;
    u32 next_pc = operand_read.next_pc;

    if (player_z != operand) {
        /* Not equal: skip the whole command. */
        next_pc = (uintptr_t)script_pc + JUMP_IF_Z_CMD_LENGTH;
    } else {
        /* Equal: read the 4-byte jump target, which follows the bytes
         * already consumed. */
        u32 target_read =
            call_ReadMapScriptWord_MapScriptCmd_jump_if_player_z_equals(JUMP_IF_Z_BYTES_BEFORE_TARGET, next_pc);
        next_pc = target_read;
    }
    return next_pc;
}

Next MapScriptCmd_jump_if_player_z_equals(void) {
    u32 next_pc = map_script_jump_if_player_z(G(u8, R7));
    R7 = next_pc;
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_jump_if_player_z_not_equal ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_map_script_signed_halfword(u8 *base, u32 offset);
typedef struct {
    u32 value;
    u8 *scriptPtr;
} call_ReadMapScriptSignedHalfword_result;
/* generated wrapper: ReadMapScriptSignedHalfword calls its typed function read_map_script_signed_halfword directly (C values, no guest registers) */
static inline call_ReadMapScriptSignedHalfword_result call_ReadMapScriptSignedHalfword(u32 offset, u8 *base) {
    u32 result = read_map_script_signed_halfword(base, offset);
    return (call_ReadMapScriptSignedHalfword_result){result, base};
}

MapScriptWord map_script_word_at(u32 offset, u32 script);
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline u32 call_ReadMapScriptWord_MapScriptCmd_jump_if_player_z_not_equal(u32 offset, u32 script) {
    return map_script_word_at(offset, script).word;
}

/* Layout of the script instruction: opcode byte, signed halfword Z cell,
 * word jump target. */
enum { Z_OPERAND_OFFSET = 1, TARGET_OPERAND_OFFSET = 3, INSTRUCTION_SIZE = 7 };

/* MapScriptCmd_jump_if_player_z_not_equal: compares the player's Z (high half)
 * with a halfword from the script. If equal, continue with the next
 * instruction; otherwise jump to the target given in the script.
 * Returns the new script pointer. */
static u32 map_script_jump_if_player_z_not_equal(u8 *scriptPtr) {
    GameState *gameState = eToolkit.GameStatePtr;
    OWPlayerObject *player = gameState->OverworldPlayerObjectPtr;
    s32 playerZ = player->Z;
    u32 playerZCell = playerZ >> 16;

    call_ReadMapScriptSignedHalfword_result zOperand = call_ReadMapScriptSignedHalfword(Z_OPERAND_OFFSET, scriptPtr);
    scriptPtr = zOperand.scriptPtr;

    if (playerZCell == zOperand.value) {
        /* Equal: skip past the whole instruction. */
        return (uintptr_t)scriptPtr + INSTRUCTION_SIZE;
    }

    /* Not equal: read the jump target and continue there. */
    u32 target =
        call_ReadMapScriptWord_MapScriptCmd_jump_if_player_z_not_equal(TARGET_OPERAND_OFFSET, (uintptr_t)scriptPtr);
    return target;
}

/* MapScriptCmd_jump_if_player_z_not_equal(r7 = script pointer, r10 = toolkit) -> r7
 * Flags: NZ from the final result of 1 (Z clear, N clear). */
Next MapScriptCmd_jump_if_player_z_not_equal(void) {
    R7 = map_script_jump_if_player_z_not_equal(G(u8, R7));
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_jump_if_game_state_44_equals ── */
MapScriptHalfword read_map_script_halfword(const u8 *operand);
MapScriptWord map_script_word_at(u32 offset, u32 script);

/* Layout of this command in the map script, as byte offsets from its start. */
enum {
    MAP_ID_OPERAND_OFFSET = 1,
    JUMP_TARGET_OPERAND_OFFSET_MapScriptCmd_jump_if_game_state_44_equals = 3,
    COMMAND_LENGTH_MapScriptCmd_jump_if_game_state_44_equals = 7
};

typedef struct {
    u32 nextScript; /* map script cursor after this command */
    u32 operand;    /* last operand read: the jump target if taken, else the map id */
    u32 flagBase;   /* operands of the last add, which gives C and V */
    u32 flagAddend;
} MapScriptJumpResult_MapScriptCmd_jump_if_game_state_44_equals;

/* Script command: if the saved real-world map id equals the halfword argument,
 * jump to the script address in the word argument; otherwise skip past it. */
static MapScriptJumpResult_MapScriptCmd_jump_if_game_state_44_equals jump_if_saved_map_id_equals(const u8 *script) {
    GameState *gameState = eToolkit.GameStatePtr;
    u32 savedMapId = gameState->SavedRealWorldMapId;
    MapScriptJumpResult_MapScriptCmd_jump_if_game_state_44_equals result;

    MapScriptHalfword expected = read_map_script_halfword(script + MAP_ID_OPERAND_OFFSET);
    if (savedMapId == expected.halfword) {
        MapScriptWord target =
            map_script_word_at(JUMP_TARGET_OPERAND_OFFSET_MapScriptCmd_jump_if_game_state_44_equals, (uintptr_t)script);
        result.nextScript = target.word;
        result.operand = target.word;
        result.flagBase = target.word;
        result.flagAddend = 0;
    } else {
        result.nextScript = (uintptr_t)script + COMMAND_LENGTH_MapScriptCmd_jump_if_game_state_44_equals;
        result.operand = expected.halfword;
        result.flagBase = (uintptr_t)script;
        result.flagAddend = COMMAND_LENGTH_MapScriptCmd_jump_if_game_state_44_equals;
    }
    return result;
}

Next MapScriptCmd_jump_if_game_state_44_equals(void) {
    MapScriptJumpResult_MapScriptCmd_jump_if_game_state_44_equals result = jump_if_saved_map_id_equals(G(u8, R7));
    R4 = result.operand;
    R7 = result.nextScript;
    R0 = 1; /* continue running the script */
    SET_FLAGS_ADD(result.flagBase, result.flagAddend);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_jump_if_game_state_44_not_equal ── */
MapScriptHalfword read_map_script_halfword(const u8 *operand);
MapScriptWord map_script_word_at(u32 offset, u32 script);

/* Script command result: keep running the map script. */
enum { MAP_SCRIPT_CONTINUE_MapScriptCmd_jump_if_game_state_44_not_equal = 1 };

/* Command layout: opcode byte, halfword map id, word jump destination. */
enum { CMD_MAP_ID_OFFSET = 1, CMD_DESTINATION_OFFSET = 3, CMD_LENGTH = 7 };

typedef struct {
    u32 next_script;
    /* Last operand read from the command, and that operand's first byte. */
    u32 operand;
    /* Operands of the last addition, which decides the C and V flags on return. */
    u32 flag_lhs;
    u32 flag_rhs;
} MapScriptJump;

/* Jump to the command's destination if the saved real-world map id differs
 * from the command's map id; otherwise fall through to the next command. */
static MapScriptJump jump_if_saved_map_differs(const u8 *script, u32 script_address) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 saved_map = game_state->SavedRealWorldMapId;
    MapScriptJump jump;

    MapScriptHalfword map_id = read_map_script_halfword(&script[CMD_MAP_ID_OFFSET]);

    if (saved_map == map_id.halfword) {
        jump.next_script = script_address + CMD_LENGTH;
        jump.operand = map_id.halfword;
        jump.flag_lhs = script_address;
        jump.flag_rhs = CMD_LENGTH;
    } else {
        MapScriptWord destination = map_script_word_at(CMD_DESTINATION_OFFSET, script_address);
        jump.next_script = destination.word;
        jump.operand = destination.word;
        jump.flag_lhs = destination.word;
        jump.flag_rhs = 0; /* copying the destination clears C and V */
    }
    return jump;
}

Next MapScriptCmd_jump_if_game_state_44_not_equal(void) {
    MapScriptJump jump = jump_if_saved_map_differs(G(u8, R7), R7);
    R4 = jump.operand;
    R7 = jump.next_script;
    R0 = MAP_SCRIPT_CONTINUE_MapScriptCmd_jump_if_game_state_44_not_equal;
    SET_FLAGS_ADD(jump.flag_lhs, jump.flag_rhs);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_jump_if_map_group_compare_last_map_group ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 result;
    u8 *base;
} call_ReadMapScriptByte_result_MapScriptCmd_jump_if_map_group_compare_last_map_group;
u8 read_map_script_byte(u8 *base, u32 offset);
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCmd_jump_if_map_group_compare_last_map_group
call_ReadMapScriptByte_MapScriptCmd_jump_if_map_group_compare_last_map_group(u32 r6, u8 *r7) {
    u8 result = read_map_script_byte(r7, r6);
    return (call_ReadMapScriptByte_result_MapScriptCmd_jump_if_map_group_compare_last_map_group){result, r7};
}

MapScriptWord map_script_word_at(u32 offset, u32 script);
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline u32 call_ReadMapScriptWord_MapScriptCmd_jump_if_map_group_compare_last_map_group(u32 offset, u32 script) {
    return map_script_word_at(offset, script).word;
}

enum {
    COMPARE_MODE_OFFSET = 1, /* mode byte, after the command byte */
    JUMP_TARGET_OFFSET = 2,  /* jump target word, after the mode byte */
    COMMAND_SIZE = 6,        /* command byte, mode byte and target word */
    COMPARE_JUMP_IF_SAME = 1
};

/* Map script command: read a compare mode byte and the two map groups.
 * Mode 1 jumps when the current map group equals the last map group.
 * Any other mode jumps when they differ. On a jump, the cursor moves to the
 * word that follows; otherwise it skips past the whole command.
 * Returns the new script cursor. */
static u32 jump_if_map_group_compare_last_map_group(u8 *cursor) {
    call_ReadMapScriptByte_result_MapScriptCmd_jump_if_map_group_compare_last_map_group modeRead =
        call_ReadMapScriptByte_MapScriptCmd_jump_if_map_group_compare_last_map_group(COMPARE_MODE_OFFSET, cursor);
    u32 compareMode = modeRead.result;
    cursor = modeRead.base;

    GameState *gameState = eToolkit.GameStatePtr;
    /* halfword reads: each covers the map group and the byte after it */
    u16 currentMap = *(u16 *)&gameState->MapGroup;
    u16 lastMap = *(u16 *)&gameState->LastMapGroup;

    bool mapsEqual = (currentMap == lastMap);
    bool shouldJump;
    if (compareMode == COMPARE_JUMP_IF_SAME) {
        shouldJump = mapsEqual;
    } else {
        shouldJump = !mapsEqual;
    }

    if (!shouldJump) {
        return (uintptr_t)cursor + COMMAND_SIZE;
    }

    u32 target = call_ReadMapScriptWord_MapScriptCmd_jump_if_map_group_compare_last_map_group(JUMP_TARGET_OFFSET,
                                                                                              (uintptr_t)cursor);
    return target;
}

/* MapScriptCmd_jump_if_map_group_compare_last_map_group(r7 = script cursor) -> r7, nz */
Next MapScriptCmd_jump_if_map_group_compare_last_map_group(void) {
    R7 = jump_if_map_group_compare_last_map_group(G(u8, R7));
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_switch_case_from_navi_stats_4c ── */
NaviStatsLookup navi_stats_lookup_GetNaviStatsByte(u32 record_flag, u32 field_offset);
MapScriptWord map_script_word_at(u32 offset, u32 script);

/* Byte offsets, within this script command, of the three jump-target words. */
enum { SWITCH_TARGET_DEFAULT = 1, SWITCH_TARGET_STATE_1 = 5, SWITCH_TARGET_STATE_2 = 9 };

enum {
    FIRST_NAVI = 0, /* which navi-stats record is read */
    NAVI_SCRIPT_STATE_FIRST = 1,
    NAVI_SCRIPT_STATE_SECOND = 2
};

typedef struct {
    u32 target;       /* script position to jump to */
    NaviStats *stats; /* record the state was read from */
} NaviStateSwitch;

/* Map script switch on Navi 0's script state: reads the script position to
 * jump to from the command's target for state 1, state 2 or any other. */
static NaviStateSwitch switch_script_on_navi_state(u32 scriptPos) {
    NaviStatsLookup lookup = navi_stats_lookup_GetNaviStatsByte(FIRST_NAVI, offsetof(NaviStats, NaviScriptState));
    u32 targetOffset;
    MapScriptWord jump;

    if (lookup.value == NAVI_SCRIPT_STATE_FIRST) {
        targetOffset = SWITCH_TARGET_STATE_1;
    } else if (lookup.value == NAVI_SCRIPT_STATE_SECOND) {
        targetOffset = SWITCH_TARGET_STATE_2;
    } else {
        targetOffset = SWITCH_TARGET_DEFAULT;
    }

    jump = map_script_word_at(targetOffset, scriptPos);
    return (NaviStateSwitch){jump.word, lookup.record};
}

/* MapScriptCmd_switch_case_from_navi_stats_4c(r7 = script position) -> r7 */
Next MapScriptCmd_switch_case_from_navi_stats_4c(void) {
    NaviStateSwitch result = switch_script_on_navi_state(R7);
    R7 = R4 = result.target;
    R3 = (uintptr_t)result.stats;
    R1 = oNaviStats_NaviScriptState;
    R0 = 1;
    /* N, Z, C and V all end up clear on every path */
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_cmd_8035cd6 ── */
struct TimeTierResult time_tier_from_sum_table(void);

u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct {
    u32 result;
    u32 base;
} call_ReadMapScriptByte_result_MapScriptCmd_cmd_8035cd6;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCmd_cmd_8035cd6 call_ReadMapScriptByte_MapScriptCmd_cmd_8035cd6(
    u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_MapScriptCmd_cmd_8035cd6){result, (u32)(uintptr_t)base};
}

MapScriptWord map_script_word_at(u32 offset, u32 script);
typedef struct {
    u32 word;
    u32 first_byte;
} call_ReadMapScriptWord_result_MapScriptCmd_cmd_8035cd6;
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline call_ReadMapScriptWord_result_MapScriptCmd_cmd_8035cd6 call_ReadMapScriptWord_MapScriptCmd_cmd_8035cd6(
    u32 offset, u32 script) {
    MapScriptWord result = map_script_word_at(offset, script);
    return (call_ReadMapScriptWord_result_MapScriptCmd_cmd_8035cd6){result.word, result.first_byte};
}

/* Layout of this script command, as offsets from the script cursor. */
enum {
    TIER_BYTE_OFFSET = 1,                            /* time tier to compare against */
    TARGET_WORD_OFFSET_MapScriptCmd_cmd_8035cd6 = 2, /* jump destination */
    TIER_JUMP_COMMAND_SIZE = 6
};

/* Result of one map-script cutscene command: the new script cursor, the value
 * read, the read offset it leaves behind, and the operands of the last
 * flag-setting add (for C/V). */
typedef struct {
    u32 cursor;
    u32 value;
    u32 flag_lhs;
    u32 flag_rhs;
} MapScriptStep;

/* Compare the current time tier with a byte from the script. On a match, read a
 * word and jump the cursor to it. Otherwise skip the whole command. What the
 * time tier lookup leaves behind goes out through the three pointers. */
static MapScriptStep map_script_cutscene_check(u8 *cursor, u32 *tier_limit, u32 *tier_last_sample, u32 *tier_sum) {
    MapScriptStep step;
    struct TimeTierResult time = time_tier_from_sum_table();
    call_ReadMapScriptByte_result_MapScriptCmd_cmd_8035cd6 byte_read =
        call_ReadMapScriptByte_MapScriptCmd_cmd_8035cd6(TIER_BYTE_OFFSET, cursor);
    u32 script_byte = byte_read.result;
    u32 after_byte = byte_read.base;

    *tier_limit = time.limit;
    *tier_last_sample = time.lastSample;
    *tier_sum = time.sum;

    if (time.tier != script_byte) {
        /* Not this tier: skip the command. The add sets the C and V flags. */
        step.cursor = after_byte + TIER_JUMP_COMMAND_SIZE;
        step.value = script_byte;
        step.flag_lhs = after_byte;
        step.flag_rhs = TIER_JUMP_COMMAND_SIZE;
        return step;
    }

    /* Tier matches: read the jump target word and go there.
     * Moving the word into the cursor is an add of 0, which clears C and V. */
    call_ReadMapScriptWord_result_MapScriptCmd_cmd_8035cd6 word_read =
        call_ReadMapScriptWord_MapScriptCmd_cmd_8035cd6(TARGET_WORD_OFFSET_MapScriptCmd_cmd_8035cd6, after_byte);
    step.cursor = word_read.word;
    step.value = word_read.word;
    step.flag_lhs = 0;
    step.flag_rhs = 0;
    return step;
}

Next MapScriptCmd_cmd_8035cd6(void) {
    MapScriptStep step = map_script_cutscene_check(G(u8, R7), &R1, &R2, &R3);
    R4 = step.value;
    R7 = step.cursor;
    SET_FLAGS_ADD(step.flag_lhs, step.flag_rhs);
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_cmd_8035cf8 ── */
struct TimeTierResult time_tier_from_sum_table(void);
u8 read_map_script_byte(u8 *base, u32 offset);
MapScriptWord map_script_word_at(u32 offset, u32 script);

enum {
    TIER_BYTE_OFFSET_MapScriptCmd_cmd_8035cf8 = 1,   /* command byte: the time tier to test */
    JUMP_TARGET_OFFSET_MapScriptCmd_cmd_8035cf8 = 2, /* command word: script to jump to on a different tier */
    TIER_COMMAND_SIZE = 6                            /* opcode, tier byte and jump target */
};

/* Result of one tier-check command. */
typedef struct {
    u32 cursor;                 /* new script cursor */
    struct TimeTierResult time; /* current time tier and the values it was worked out from */
    u32 operand;                /* tier byte on a match, else the jump target */
    u32 read_detail;            /* tier byte offset on a match, else the jump target's first byte */
    u32 flag_lhs;               /* operands of the add that leaves the carry and overflow flags */
    u32 flag_rhs;
} TimeTierStep;

/* MapScriptCmd_cmd_8035cf8: compares the current time tier with the script's tier byte.
 * On a match, skips this command. Otherwise reads a 32-bit script word and uses it
 * as the new cursor.
 *
 * Carry and overflow come from the add that moves the cursor past the command on a match.
 * On a jump both end up clear, the same as adding 0 and 0. */
static TimeTierStep advance_script_cursor_by_time_tier(u8 *script, u32 cursor) {
    TimeTierStep step;

    step.time = time_tier_from_sum_table();

    u8 wanted_tier = read_map_script_byte(script, TIER_BYTE_OFFSET_MapScriptCmd_cmd_8035cf8);

    if (step.time.tier == wanted_tier) {
        /* Tier matches: skip this command. */
        step.cursor = cursor + TIER_COMMAND_SIZE;
        step.operand = wanted_tier;
        step.read_detail = TIER_BYTE_OFFSET_MapScriptCmd_cmd_8035cf8;
        step.flag_lhs = cursor;
        step.flag_rhs = TIER_COMMAND_SIZE;
        return step;
    }

    /* Tier differs: the new cursor is the 32-bit word read from the script. */
    MapScriptWord jump_target = map_script_word_at(JUMP_TARGET_OFFSET_MapScriptCmd_cmd_8035cf8, cursor);
    step.cursor = jump_target.word;
    step.operand = jump_target.word;
    step.read_detail = jump_target.first_byte;
    step.flag_lhs = 0;
    step.flag_rhs = 0;
    return step;
}

/* MapScriptCmd_cmd_8035cf8: new cursor in r7. r0 ends as 1 on both paths, so N and Z
 * are cleared. C and V come from the last add (see the note above). */
Next MapScriptCmd_cmd_8035cf8(void) {
    TimeTierStep step = advance_script_cursor_by_time_tier(G(u8, R7), R7);
    R0 = 1;
    R1 = step.time.limit, R2 = step.time.lastSample, R3 = step.time.sum; /* left by the tier lookup */
    R4 = step.operand, R6 = step.read_detail;                            /* left by the script reads */
    R7 = step.cursor;
    SET_FLAGS_ADD(step.flag_lhs, step.flag_rhs);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_jump_if_fade_active ── */
u32 screen_fade_active_flag(void);
MapScriptWord map_script_word_at(u32 offset, u32 script);

/* The next script position is computed as base + step; both are kept so the
 * adapter can reproduce the carry and overflow flags of that addition. */
typedef struct {
    u32 base;
    u32 step;
    u32 destination; /* the command's jump target */
} ScriptJump;

enum {
    JUMP_IF_FADE_ACTIVE_SIZE = 5, /* command byte + 4-byte destination */
    SCREEN_FADE_ACTIVE = 1,
    MAP_SCRIPT_CONTINUE = 1
};

/* Map script command: jump to the destination word if a screen fade is active,
 * otherwise move on to the next command. */
static ScriptJump jump_if_fade_active(u32 script) {
    ScriptJump jump;
    /* the destination is the word at offset 1, after the command byte */
    MapScriptWord operand = map_script_word_at(1, script);

    jump.destination = operand.word;

    if (screen_fade_active_flag() == SCREEN_FADE_ACTIVE) {
        jump.base = operand.word;
        jump.step = 0;
    } else {
        jump.base = script;
        jump.step = JUMP_IF_FADE_ACTIVE_SIZE;
    }
    return jump;
}

/* MapScriptCmd_jump_if_fade_active(r7 = script position) -> r7 = next position, r0 = 1 */
Next MapScriptCmd_jump_if_fade_active(void) {
    ScriptJump jump = jump_if_fade_active(R7);
    R3 = 0, R4 = jump.destination; /* r3: zero left by the fade check */
    R7 = jump.base + jump.step;
    R0 = R1 = MAP_SCRIPT_CONTINUE;       /* r1: the fade check's compare value, also 1 */
    SET_FLAGS_ADD(jump.base, jump.step); /* C and V come from the position update */
    SET_FLAGS_NZ(R0);                    /* N and Z come from setting r0 */
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_jump_if_eStruct200a6a0_initialized ── */
u32 read_eStruct200a6a0_init_flag(void);
MapScriptWord map_script_word_at(u32 offset, u32 script);

/* MapScriptCmd_jump_if_eStruct200a6a0_initialized: 08035D34-08035D4E THUMB, bn6f map_script_cutscene.s:878
 *
 * Reads the command's target word, then checks whether eStruct200a6a0 is initialized.
 * If it is, the script continues at the target.
 * If it is not, the script skips over this command.
 *
 * The carry and overflow flags at the end come from the add that produces the new
 * script pointer (target + 0, or script + command size), so its operands are returned. */
enum {
    TARGET_WORD_OFFSET_MapScriptCmd_jump_if_eStruct200a6a0_initialized =
        1,                                                           /* the target address follows the command byte */
    COMMAND_SIZE_MapScriptCmd_jump_if_eStruct200a6a0_initialized = 5 /* command byte and target address */
};

typedef struct {
    u32 next_script;       /* where the script continues */
    u32 target;            /* target address read from the command */
    u32 target_first_byte; /* first byte of the target, as the word reader returns it */
    u32 add_lhs;           /* operands of the add that produces next_script */
    u32 add_rhs;
} MapScriptJumpResult_MapScriptCmd_jump_if_eStruct200a6a0_initialized;

static MapScriptJumpResult_MapScriptCmd_jump_if_eStruct200a6a0_initialized map_script_jump_if_struct_initialized(
    u32 script) {
    MapScriptWord read = map_script_word_at(TARGET_WORD_OFFSET_MapScriptCmd_jump_if_eStruct200a6a0_initialized, script);
    u32 init_flag = read_eStruct200a6a0_init_flag();
    MapScriptJumpResult_MapScriptCmd_jump_if_eStruct200a6a0_initialized out;

    out.target = read.word;
    out.target_first_byte = read.first_byte;
    if (init_flag != 0) {
        /* Initialized: continue at the target address. */
        out.add_lhs = read.word;
        out.add_rhs = 0;
    } else {
        /* Not initialized: skip this command. */
        out.add_lhs = script;
        out.add_rhs = COMMAND_SIZE_MapScriptCmd_jump_if_eStruct200a6a0_initialized;
    }
    out.next_script = out.add_lhs + out.add_rhs;
    return out;
}

/* MapScriptCmd_jump_if_eStruct200a6a0_initialized(r7 = script ptr) -> r7, r0 = 1,
 * r1 = eStruct200a6a0, r4 = target, r6 = target's first byte */
Next MapScriptCmd_jump_if_eStruct200a6a0_initialized(void) {
    MapScriptJumpResult_MapScriptCmd_jump_if_eStruct200a6a0_initialized jump =
        map_script_jump_if_struct_initialized(R7);
    R0 = 1;
    R1 = A_eStruct200a6a0;
    R4 = jump.target, R6 = jump.target_first_byte;
    R7 = jump.next_script;
    SET_FLAGS_ADD(jump.add_lhs, jump.add_rhs); /* C and V from the add */
    SET_FLAGS_NZ(R0);                          /* N and Z from mov r0, #1 */
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_jump_if_in_pet_menu ── */
/* Byte size of this map script command, skipped when the PET menu is closed. */
enum { PET_MENU_JUMP_CMD_BYTES = 5 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
MapScriptWord map_script_word_at(u32 offset, u32 script);
typedef struct {
    u32 target;
    u32 next_cursor;
} call_ReadMapScriptWord_result_MapScriptCmd_jump_if_in_pet_menu;
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline call_ReadMapScriptWord_result_MapScriptCmd_jump_if_in_pet_menu
call_ReadMapScriptWord_MapScriptCmd_jump_if_in_pet_menu(u32 offset, u32 script) {
    MapScriptWord result = map_script_word_at(offset, script);
    return (call_ReadMapScriptWord_result_MapScriptCmd_jump_if_in_pet_menu){result.word, script};
}

PetMenuFlagTest test_pet_menu_flag(u32 mask);
typedef struct {
    u32 menu_status;
    bool zero;
} call_TestPETMenuDataFlag_result_MapScriptCmd_jump_if_in_pet_menu;
/* generated wrapper: TestPETMenuDataFlag calls its typed function test_pet_menu_flag directly (C values, no guest registers) */
static inline call_TestPETMenuDataFlag_result_MapScriptCmd_jump_if_in_pet_menu
call_TestPETMenuDataFlag_MapScriptCmd_jump_if_in_pet_menu(u32 mask) {
    PetMenuFlagTest result = test_pet_menu_flag(mask);
    return (call_TestPETMenuDataFlag_result_MapScriptCmd_jump_if_in_pet_menu){result.base, result.result == 0};
}

/* Result of the PET-menu script jump: the new script pointer (r7) and the
 * TestPETMenuDataFlag output that the original leaves in r2. */
typedef struct {
    u32 script_ptr;
    u32 pet_status;
} MapScriptJumpResult;

/* Read the jump target. If the PET menu is open, continue at that target.
 * Otherwise skip this command's bytes and continue after it. */
static MapScriptJumpResult map_script_jump_if_pet_menu_open(u32 script_ptr) {
    call_ReadMapScriptWord_result_MapScriptCmd_jump_if_in_pet_menu word =
        call_ReadMapScriptWord_MapScriptCmd_jump_if_in_pet_menu(1, script_ptr);
    call_TestPETMenuDataFlag_result_MapScriptCmd_jump_if_in_pet_menu pet =
        call_TestPETMenuDataFlag_MapScriptCmd_jump_if_in_pet_menu(1);

    MapScriptJumpResult result;
    result.pet_status = pet.menu_status;
    if (!pet.zero) {                     /* PET menu open: Z clear */
        result.script_ptr = word.target; /* jump to the target */
    } else {
        result.script_ptr = word.next_cursor + PET_MENU_JUMP_CMD_BYTES; /* skip past this command */
    }
    return result;
}

/* MapScriptCmd_jump_if_in_pet_menu: r7 = script pointer -> r7, r2; flags NZ from the final MOV #1 */
Next MapScriptCmd_jump_if_in_pet_menu(void) {
    MapScriptJumpResult res = map_script_jump_if_pet_menu_open(R7);
    R7 = res.script_ptr;
    R2 = res.pet_status;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_set_screen_fade ── */
u8 read_map_script_byte(u8 *base, u32 offset);
ScreenFadeResult set_screen_fade(u32 fadeIndex, u32 timer, u32 slotOffset);

/* Map script command: start a screen fade.
 * The first argument byte is either an index into the script variables (the
 * fade id and speed are then the bytes at index and index+1), or 0xFF, in
 * which case both are read as literals. Advances the script cursor. */
enum {
    SCREEN_FADE_IMMEDIATE = 0xFF,  /* variable index meaning "literal bytes follow" */
    SCREEN_FADE_ARG_VAR_INDEX = 1, /* script offset of the variable index */
    SCREEN_FADE_ARG_FADE_ID = 2,   /* script offset of the literal fade id */
    SCREEN_FADE_ARG_SPEED = 3,     /* script offset of the literal fade speed */
    SCREEN_FADE_CMD_SIZE = 4,      /* bytes the cursor advances past */
    FIRST_FADE_SLOT_OFFSET = 0     /* the command always uses the first fade slot */
};

typedef struct {
    u32 lastByte;          /* final variable index, or the literal speed */
    u8 *cursor;            /* script cursor after the command */
    ScreenFadeResult fade; /* what starting the fade left behind */
} ScreenFadeCmdResult;

static ScreenFadeCmdResult run_screen_fade_cmd(const u8 *scriptVars, u8 *cursor) {
    ScreenFadeCmdResult out;
    u32 fadeId, fadeSpeed;
    u32 lastByte = read_map_script_byte(cursor, SCREEN_FADE_ARG_VAR_INDEX);

    if (lastByte != SCREEN_FADE_IMMEDIATE) {
        /* Fade id and speed come from two consecutive script variables. */
        fadeId = scriptVars[lastByte];
        lastByte++;
        fadeSpeed = scriptVars[lastByte];
    } else {
        /* Fade id and speed follow as literal bytes. */
        fadeId = read_map_script_byte(cursor, SCREEN_FADE_ARG_FADE_ID);
        fadeSpeed = read_map_script_byte(cursor, SCREEN_FADE_ARG_SPEED);
        lastByte = fadeSpeed; /* the last literal read is left as the result */
    }

    out.fade = set_screen_fade(fadeId, fadeSpeed, FIRST_FADE_SLOT_OFFSET);
    out.lastByte = lastByte;
    out.cursor = cursor + SCREEN_FADE_CMD_SIZE;
    return out;
}

/* MapScriptCutsceneCmd_set_screen_fade: 08035D6A-08035D98 THUMB */
Next MapScriptCutsceneCmd_set_screen_fade(void) {
    ScreenFadeCmdResult cmd = run_screen_fade_cmd(G(u8, R5), G(u8, R7));
    R1 = cmd.fade.timer;
    R2 = cmd.fade.fade_params;
    R3 = cmd.fade.slot_offset;
    R4 = cmd.lastByte;
    R7 = (uintptr_t)cmd.cursor;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_set_enter_map_screen_fade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct {
    u32 result;
    u8 *base;
} call_ReadMapScriptByte_result_MapScriptCutsceneCmd_set_enter_map_screen_fade;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_set_enter_map_screen_fade
call_ReadMapScriptByte_MapScriptCutsceneCmd_set_enter_map_screen_fade(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_set_enter_map_screen_fade){result, base};
}

/* MapScriptCutsceneCmd_set_enter_map_screen_fade: 08035D98-08035DB4 THUMB, bn6f map_script_cutscene.s:928
 * Reads two script bytes and stores them as the enter-map fade parameters in the game state.
 * Advances the script cursor past the three bytes of the command. */

/* Layout of the script command: the command byte, then the two fade parameters */
enum { FADE_PARAM1_OFFSET = 1, FADE_PARAM2_OFFSET = 2, FADE_COMMAND_SIZE = 3 };

typedef struct {
    u32 game_state; /* game state address, unchanged by the callees */
    u32 last_byte;  /* second script byte read */
    u32 cursor;     /* script cursor after the command */
} EnterMapFadeResult;

static EnterMapFadeResult set_enter_map_fade(u8 *cursor) {
    EnterMapFadeResult result;
    GameState *game_state = eToolkit.GameStatePtr;

    /* First fade parameter */
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_set_enter_map_screen_fade first =
        call_ReadMapScriptByte_MapScriptCutsceneCmd_set_enter_map_screen_fade(FADE_PARAM1_OFFSET, cursor);
    game_state->EnterMapFadeType = first.result;

    /* Second fade parameter, read from the cursor the first read left behind */
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_set_enter_map_screen_fade second =
        call_ReadMapScriptByte_MapScriptCutsceneCmd_set_enter_map_screen_fade(FADE_PARAM2_OFFSET, first.base);
    game_state->EnterMapFadeParam2 = second.result;

    /* Step over the whole command */
    result.game_state = (uintptr_t)game_state;
    result.last_byte = second.result;
    result.cursor = (uintptr_t)second.base + FADE_COMMAND_SIZE;
    return result;
}

/* MapScriptCutsceneCmd_set_enter_map_screen_fade(r7 = script cursor, r10 = toolkit) -> r1, r4, r7 */
Next MapScriptCutsceneCmd_set_enter_map_screen_fade(void) {
    EnterMapFadeResult result = set_enter_map_fade(G(u8, R7));
    R1 = result.game_state;
    R4 = result.last_byte;
    R7 = result.cursor;
    SET_FLAGS_NZ(1); /* mov r0, #1 sets N and Z from the constant 1 */
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_set_event_flag ── */
u8 read_map_script_byte(u8 *base, u32 offset);
MapScriptHalfword read_map_script_halfword(const u8 *operand);
EventFlagByte story_flag_set(u32 flag);

/* MapScriptCutsceneCmd_set_event_flag: 08035DB4-08035DD6 THUMB, bn6f map_script_cutscene.s:952
 *
 * Map-script command that sets one event flag. The flag id is either a halfword
 * of the script state, at the byte offset given by a byte operand, or (when
 * that byte is 0xFF) an immediate halfword in the script stream.
 */
enum {
    BYTE_OPERAND_OFFSET = 1,                                          /* variable offset or escape marker */
    IMMEDIATE_OPERAND_OFFSET_MapScriptCutsceneCmd_set_event_flag = 2, /* literal flag id */
    SET_FLAG_COMMAND_SIZE = 4
};

#define MAP_SCRIPT_IMMEDIATE_FLAG_MARKER 0xFF

typedef struct {
    u32 flag_id;         /* event flag that was set */
    u8 *next_script_pos; /* script position after this command */
    EventFlagByte flag;  /* where the flag was set */
} CutsceneFlagCmdResult;

static CutsceneFlagCmdResult set_event_flag_cmd(const u8 *script_state, u8 *script_pos) {
    CutsceneFlagCmdResult result;
    u32 flag_id;

    u8 operand = read_map_script_byte(script_pos, BYTE_OPERAND_OFFSET);

    if (operand == MAP_SCRIPT_IMMEDIATE_FLAG_MARKER) {
        flag_id = read_map_script_halfword(&script_pos[IMMEDIATE_OPERAND_OFFSET_MapScriptCutsceneCmd_set_event_flag])
                      .halfword;
    } else {
        /* the operand is a byte offset to a halfword variable */
        flag_id = *(const u16 *)&script_state[operand];
    }

    result.flag = story_flag_set(flag_id);
    result.flag_id = flag_id;
    result.next_script_pos = &script_pos[SET_FLAG_COMMAND_SIZE];
    return result;
}

/* MapScriptCutsceneCmd_set_event_flag(r5 = script state, r7 = script position)
 *   -> r1 = flag bit mask, r3 = flag byte address, r4 = flag id, r7 = next script position; nz from r0 = 1 */
Next MapScriptCutsceneCmd_set_event_flag(void) {
    CutsceneFlagCmdResult res = set_event_flag_cmd(G(u8, R5), G(u8, R7));
    R1 = res.flag.mask;
    R3 = res.flag.address;
    R4 = res.flag_id;
    R7 = (uintptr_t)res.next_script_pos;
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_clear_event_flag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct {
    u32 result;
    u8 *base;
} call_ReadMapScriptByte_result_MapScriptCutsceneCmd_clear_event_flag;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_clear_event_flag
call_ReadMapScriptByte_MapScriptCutsceneCmd_clear_event_flag(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_clear_event_flag){result, base};
}

MapScriptHalfword read_map_script_halfword(const u8 *operand);
typedef struct {
    u32 halfword;
    u8 *value;
} call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_clear_event_flag;
/* generated wrapper: ReadMapScriptHalfword calls its typed function read_map_script_halfword directly (C values, no guest registers) */
static inline call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_clear_event_flag
call_ReadMapScriptHalfword_MapScriptCutsceneCmd_clear_event_flag(u32 r6, u8 *r7) {
    MapScriptHalfword result = read_map_script_halfword(G(u8, (u32)(uintptr_t)r7 + r6));
    return (call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_clear_event_flag){result.halfword, r7};
}

EventFlagByte story_flag_clear(u32 flag);
typedef struct {
    u32 mask;
    u32 address;
} call_ClearEventFlag_result;
/* generated wrapper: ClearEventFlag calls its typed function story_flag_clear directly (C values, no guest registers) */
static inline call_ClearEventFlag_result call_ClearEventFlag(u32 flag) {
    EventFlagByte result = story_flag_clear(flag);
    return (call_ClearEventFlag_result){result.mask, result.address};
}

/* MapScriptCutsceneCmd_clear_event_flag (08035DD6)
 * Script command: clear an event flag. The operand is a one-byte offset into the
 * cutscene state, where the flag number is stored, or, if that byte is 0xFF, an
 * immediate halfword that follows it. Advances the script pointer past the command. */

enum {
    FLAG_SOURCE_OPERAND_OFFSET = 1,    /* byte: offset of the flag in the cutscene state */
    IMMEDIATE_FLAG_OPERAND_OFFSET = 2, /* halfword: the flag number itself */
    CLEAR_EVENT_FLAG_COMMAND_SIZE = 4,
    FLAG_SOURCE_IMMEDIATE = 0xFF
};

typedef struct {
    u32 flag_mask;       /* bit of the cleared flag, from ClearEventFlag */
    u32 flag_address;    /* flag byte, from ClearEventFlag */
    u32 flag;            /* number of the flag that was cleared */
    u8 *next_script_ptr; /* script pointer after the command */
} ClearEventFlagCommandResult;

static ClearEventFlagCommandResult cutscene_clear_event_flag(const CutsceneState *state, u8 *script_ptr) {
    ClearEventFlagCommandResult out;
    u32 flag;
    u32 source;

    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_clear_event_flag byte_read =
        call_ReadMapScriptByte_MapScriptCutsceneCmd_clear_event_flag(FLAG_SOURCE_OPERAND_OFFSET, script_ptr);
    source = byte_read.result;
    script_ptr = byte_read.base;

    if (source == FLAG_SOURCE_IMMEDIATE) {
        call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_clear_event_flag half_read =
            call_ReadMapScriptHalfword_MapScriptCutsceneCmd_clear_event_flag(IMMEDIATE_FLAG_OPERAND_OFFSET, script_ptr);
        flag = half_read.halfword;
        script_ptr = half_read.value;
    } else {
        /* The flag number is a halfword the cutscene keeps at a script-chosen byte offset. */
        const u8 *state_bytes = (const u8 *)state;
        flag = *(const u16 *)&state_bytes[source];
    }

    call_ClearEventFlag_result cleared = call_ClearEventFlag(flag);
    out.flag_mask = cleared.mask;
    out.flag_address = cleared.address;
    out.flag = flag;
    out.next_script_ptr = script_ptr + CLEAR_EVENT_FLAG_COMMAND_SIZE;
    return out;
}

Next MapScriptCutsceneCmd_clear_event_flag(void) {
    ClearEventFlagCommandResult res = cutscene_clear_event_flag(G(CutsceneState, R5), G(u8, R7));
    R1 = res.flag_mask;
    R3 = res.flag_address;
    R4 = res.flag;
    R7 = (u32)(uintptr_t)res.next_script_ptr;
    SET_FLAGS_NZ(1); /* original ends with MOV r0, #1 */
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_set_event_flag_range ── */
u8 read_map_script_byte(u8 *base, u32 offset);
MapScriptHalfword read_map_script_halfword(const u8 *operand);
SetFlagRangeResult set_event_flag_range_SetEventFlagRange(u32 first_flag, u32 count);

enum { FLAG_RANGE_COUNT_OFFSET = 1, FLAG_RANGE_START_OFFSET = 2, FLAG_RANGE_COMMAND_SIZE = 4 };

typedef struct {
    SetFlagRangeResult range; /* what setting the flags left behind */
    u32 first_flag;           /* first event flag of the run */
    u32 command_size;         /* bytes of script this command consumes */
} SetFlagRangeCommandResult;

/* Set consecutive event flags and consume the cutscene command. */
static SetFlagRangeCommandResult cutscene_set_event_flag_range_cmd(u8 *script) {
    u8 count = read_map_script_byte(script, FLAG_RANGE_COUNT_OFFSET);
    u32 first_flag = read_map_script_halfword(script + FLAG_RANGE_START_OFFSET).halfword;
    SetFlagRangeResult range = set_event_flag_range_SetEventFlagRange(first_flag, count);

    return (SetFlagRangeCommandResult){range, first_flag, FLAG_RANGE_COMMAND_SIZE};
}

Next MapScriptCutsceneCmd_set_event_flag_range(void) {
    SetFlagRangeCommandResult result = cutscene_set_event_flag_range_cmd(G(u8, R7));
    R1 = result.range.last_mask;
    R2 = result.range.remaining;
    R3 = (u32)(uintptr_t)result.range.last_byte;
    R4 = result.first_flag;
    R7 += result.command_size;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_clear_event_flag_range ── */
u8 read_map_script_byte(u8 *base, u32 offset);
MapScriptHalfword read_map_script_halfword(const u8 *operand);
ClearedFlags clear_event_flag_range_ClearEventFlagRange(u32 flag, u32 count);

enum { CLEAR_FLAG_RANGE_COUNT_OFFSET = 1, CLEAR_FLAG_RANGE_FIRST_FLAG_OFFSET = 2, CLEAR_FLAG_RANGE_COMMAND_SIZE = 4 };

typedef struct {
    u32 firstFlag;    /* first event flag of the run, from the script */
    ClearedFlags end; /* where the clearing loop ended */
} ClearFlagRangeCommandResult;

/* Read the flag count and first flag from the script command, then clear that run of
 * consecutive event flags. */
static ClearFlagRangeCommandResult clear_event_flag_range(u8 *script) {
    ClearFlagRangeCommandResult result;
    u32 count = read_map_script_byte(script, CLEAR_FLAG_RANGE_COUNT_OFFSET);
    MapScriptHalfword start = read_map_script_halfword(script + CLEAR_FLAG_RANGE_FIRST_FLAG_OFFSET);

    result.firstFlag = start.halfword;
    result.end = clear_event_flag_range_ClearEventFlagRange(start.halfword, count);
    return result;
}

Next MapScriptCutsceneCmd_clear_event_flag_range(void) {
    ClearFlagRangeCommandResult result = clear_event_flag_range(G(u8, R7));
    R1 = result.end.mask;
    R2 = result.end.remaining;
    R3 = result.end.address;
    R4 = result.firstFlag;
    R7 += CLEAR_FLAG_RANGE_COMMAND_SIZE;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_set_event_flag_list ── */
/* MapScriptCutsceneCmd_set_event_flag_list: 08035E34-08035E54 THUMB, bn6f map_script_cutscene.s:1086
 * Reads a script word to get a list of event flag IDs, sets each flag until the
 * list terminator (a negative halfword), then skips the 5-byte command in the script. */

MapScriptWord map_script_word_at(u32 offset, u32 script);
EventFlagByte story_flag_set(u32 flag);

enum {
    FLAG_LIST_OPERAND_OFFSET = 1, /* the list address follows the command byte */
    FLAG_LIST_COMMAND_SIZE = 5    /* command byte and list address */
};

typedef struct {
    u32 list_end;      /* list position at the terminator */
    u32 flag_address;  /* byte of the last flag set; the incoming value if the list is empty */
    u32 cursor_before; /* script cursor at this command */
    u32 cursor_after;  /* script cursor past this command */
} MapScriptFlagListResult;

static MapScriptFlagListResult set_event_flag_list(u32 script_cursor, u32 flag_address) {
    MapScriptWord list_address = map_script_word_at(FLAG_LIST_OPERAND_OFFSET, script_cursor);
    const s16 *flag_list = list_address.flag_list; /* address stored in the script */

    /* Set each flag in the list; a negative halfword ends the list. */
    for (;;) {
        s32 flag_id = *flag_list;
        if (flag_id < 0) {
            break;
        }
        flag_address = story_flag_set(flag_id).address;
        flag_list++;
    }

    MapScriptFlagListResult result;
    result.list_end = (uintptr_t)flag_list;
    result.flag_address = flag_address;
    result.cursor_before = script_cursor;
    result.cursor_after = script_cursor + FLAG_LIST_COMMAND_SIZE;
    return result;
}

Next MapScriptCutsceneCmd_set_event_flag_list(void) {
    MapScriptFlagListResult out = set_event_flag_list(R7, R3);
    R3 = out.flag_address, R4 = out.list_end;
    R7 = out.cursor_after;
    R1 = 0;                                                   /* offset of each halfword read */
    SET_FLAGS_ADD(out.cursor_before, FLAG_LIST_COMMAND_SIZE); /* C and V of the cursor advance */
    SET_FLAGS_NZ(R0 = 1);                                     /* returns 1: N and Z clear */
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_clear_event_flag_list ── */
MapScriptWord map_script_word_at(u32 offset, u32 script);
EventFlagByte story_flag_clear(u32 flag);

enum {
    LIST_ADDRESS_OFFSET = 1,                                      /* the list's address follows the command byte */
    COMMAND_LENGTH_MapScriptCutsceneCmd_clear_event_flag_list = 5 /* command byte and list address */
};

/* What the flag-clearing command leaves behind. */
typedef struct {
    u32 list_end;     /* address of the negative terminator halfword */
    u32 first_byte;   /* left by the script word read */
    u32 flag_address; /* byte of the last flag cleared, else the value passed in */
} FlagListResult;

/* Read the address of a list of event flags from the script, clear each flag
 * in the list, and stop at the first negative halfword. */
static FlagListResult clear_event_flag_list(u32 script, u32 flag_address) {
    MapScriptWord list = map_script_word_at(LIST_ADDRESS_OFFSET, script);
    const s16 *flags = list.flag_list; /* the script word is still u32 */
    u32 count = 0;
    s32 flag;

    while ((flag = flags[count]) >= 0) {
        flag_address = story_flag_clear(flag).address;
        count++;
    }

    FlagListResult result;
    result.list_end = list.word + count * sizeof(s16);
    result.first_byte = list.first_byte;
    result.flag_address = flag_address;
    return result;
}

/* MapScriptCutsceneCmd_clear_event_flag_list (0x08035E54):
 * advances the script cursor past the command and returns 1; flags from the
 * cursor addition, then N/Z from the return value. */
Next MapScriptCutsceneCmd_clear_event_flag_list(void) {
    FlagListResult res = clear_event_flag_list(R7, R3);
    R3 = res.flag_address;
    R4 = res.list_end, R6 = res.first_byte;
    SET_FLAGS_ADD(R7, COMMAND_LENGTH_MapScriptCutsceneCmd_clear_event_flag_list);
    R7 += COMMAND_LENGTH_MapScriptCutsceneCmd_clear_event_flag_list;
    R0 = 1, R1 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_call_native_function ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r4, r6, r7;
    bool z, n;
} call_ReadMapScriptWord_result_MapScriptCmd_call_native_function;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_MapScriptCmd_call_native_function
call_ReadMapScriptWord_MapScriptCmd_call_native_function(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_MapScriptCmd_call_native_function){R4, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG()};
}

/* register form: the native function can change the map script cursor in r7. */
static u32 call_map_script_native(u32 address, u32 argument) {
    R0 = argument;
    GUEST_CALL_ADDR(address);
    return R7;
}

static u32 run_map_script_native(u32 script) {
    call_ReadMapScriptWord_result_MapScriptCmd_call_native_function argument =
        call_ReadMapScriptWord_MapScriptCmd_call_native_function(5, script);
    call_ReadMapScriptWord_result_MapScriptCmd_call_native_function function =
        call_ReadMapScriptWord_MapScriptCmd_call_native_function(1, argument.r7);

    /* Advance past the opcode and both words after the native call. */
    return call_map_script_native(function.r4, argument.r4) + 9;
}

Next MapScriptCmd_call_native_function(void) {
    R7 = run_map_script_native(R7);
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_start_cutscene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
MapScriptWord map_script_word_at(u32 offset, u32 script);
typedef struct {
    u32 word;
    u32 cursor;
} call_ReadMapScriptWord_result_MapScriptCmd_start_cutscene;
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline call_ReadMapScriptWord_result_MapScriptCmd_start_cutscene
call_ReadMapScriptWord_MapScriptCmd_start_cutscene(u32 offset, u32 script) {
    MapScriptWord result = map_script_word_at(offset, script);
    return (call_ReadMapScriptWord_result_MapScriptCmd_start_cutscene){result.word, script};
}

/* Fields are in register order after StartCutscene returns; names follow the callee summary. */
u32 start_cutscene_StartCutscene(u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene(u32 script, u32 param) {
    start_cutscene_StartCutscene(script, param);
}

/* Read modes passed to ReadMapScriptWord for the two words of the command. */
enum {
    MAP_SCRIPT_READ_MODE_CUTSCENE_PARAM = 5,
    MAP_SCRIPT_READ_MODE_CUTSCENE_SCRIPT = 1,
};

/* The command's body (the two script words) is 9 bytes long. */
enum { START_CUTSCENE_CMD_BYTES = 9 };

/* Reads a cutscene script pointer and its parameter from the map script
 * stream, starts the cutscene, and skips the command's body.
 * Takes the script cursor and returns the advanced cursor. */
static u32 map_script_start_cutscene(u32 script_cursor) {
    /* First word is the cutscene parameter. */
    call_ReadMapScriptWord_result_MapScriptCmd_start_cutscene param_read =
        call_ReadMapScriptWord_MapScriptCmd_start_cutscene(MAP_SCRIPT_READ_MODE_CUTSCENE_PARAM, script_cursor);
    /* Second word is the cutscene script pointer. */
    call_ReadMapScriptWord_result_MapScriptCmd_start_cutscene script_read =
        call_ReadMapScriptWord_MapScriptCmd_start_cutscene(MAP_SCRIPT_READ_MODE_CUTSCENE_SCRIPT, param_read.cursor);

    call_StartCutscene(script_read.word, param_read.word);

    return script_read.cursor + START_CUTSCENE_CMD_BYTES;
}

/* MapScriptCmd_start_cutscene: 08035E8E-08035EAA THUMB, bn6f map_script_cutscene.s:1118
 * inputs: r7 r10 lr; outputs: nz r2 r5 r7 */
Next MapScriptCmd_start_cutscene(void) {
    R7 = map_script_start_cutscene(R7);
    SET_FLAGS_NZ(1); /* the original ends with MOVS r0, #1 */
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_write_byte ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
MapScriptWord map_script_word_at(u32 offset, u32 script);
typedef struct {
    u32 word;
    u32 script;
} call_ReadMapScriptWord_result_MapScriptCutsceneCmd_write_byte;
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline call_ReadMapScriptWord_result_MapScriptCutsceneCmd_write_byte
call_ReadMapScriptWord_MapScriptCutsceneCmd_write_byte(u32 offset, u32 script) {
    MapScriptWord result = map_script_word_at(offset, script);
    return (call_ReadMapScriptWord_result_MapScriptCutsceneCmd_write_byte){result.word, script};
}

u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct {
    u32 result;
    u32 base;
} call_ReadMapScriptByte_result_MapScriptCutsceneCmd_write_byte;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_write_byte
call_ReadMapScriptByte_MapScriptCutsceneCmd_write_byte(u32 offset, u32 base) {
    u32 result = read_map_script_byte((u8 *)(uintptr_t)base, offset);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_write_byte){result, base};
}

/* Cutscene script command layout: [0] opcode, [1..4] destination address, [5] byte value. */
enum { WRITE_BYTE_DEST_OFFSET = 1, WRITE_BYTE_VALUE_OFFSET = 5, WRITE_BYTE_CMD_SIZE = 6 };

typedef struct {
    u32 status; /* the command handler's return value */
    u32 value;  /* the byte that was written */
    u32 cursor; /* script position after this command */
} WriteByteResult;

/* Cutscene command: write an immediate byte from the script to an absolute address given in the script.
 * The destination exists only as a number in the script data, with no typed object behind it,
 * so the store is made by address. */
static WriteByteResult map_script_write_byte(u32 cursor) {
    u8 *dest = map_script_word_at(WRITE_BYTE_DEST_OFFSET, cursor).byte_address;
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_write_byte immediate =
        call_ReadMapScriptByte_MapScriptCutsceneCmd_write_byte(WRITE_BYTE_VALUE_OFFSET, cursor);
    WriteByteResult result;

    *dest = immediate.result;

    result.status = 1;
    result.value = immediate.result;
    result.cursor = immediate.base + WRITE_BYTE_CMD_SIZE;
    return result;
}

/* MapScriptCutsceneCmd_write_byte(r7 = script cursor) -> r4, r7, nz */
Next MapScriptCutsceneCmd_write_byte(void) {
    WriteByteResult r = map_script_write_byte(R7);
    R4 = r.value;
    R7 = r.cursor;
    R0 = r.status;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_write_hword ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
MapScriptWord map_script_word_at(u32 offset, u32 script);
typedef struct {
    u16 *word;
    u32 script;
} call_ReadMapScriptWord_result_MapScriptCutsceneCmd_write_hword;
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline call_ReadMapScriptWord_result_MapScriptCutsceneCmd_write_hword
call_ReadMapScriptWord_MapScriptCutsceneCmd_write_hword(u32 offset, u32 script) {
    MapScriptWord result = map_script_word_at(offset, script);
    return (call_ReadMapScriptWord_result_MapScriptCutsceneCmd_write_hword){G(u16, result.word), script};
}

MapScriptHalfword read_map_script_halfword(const u8 *operand);
typedef struct {
    u32 halfword;
    u32 low_byte;
    u32 script;
} call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_write_hword;
/* generated wrapper: ReadMapScriptHalfword calls its typed function read_map_script_halfword directly (C values, no guest registers) */
static inline call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_write_hword
call_ReadMapScriptHalfword_MapScriptCutsceneCmd_write_hword(u32 r6, u32 r7) {
    MapScriptHalfword result = read_map_script_halfword(G(u8, r7 + r6));
    return (call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_write_hword){result.halfword, result.low_byte, r7};
}

/* MapScriptCutsceneCmd_write_hword: 08035EC2-08035EDA THUMB, bn6f map_script_cutscene.s:1204
 * Cutscene command: read a word (the destination address) and a halfword (the value)
 * from the script, store the halfword at the address, and advance the script cursor by 7.
 *
 * Flags: the final move of 1 sets N and Z, but C and V still come from the
 * earlier add to the script cursor, so the adapter sets those from the add first. */

enum {
    DEST_ADDRESS_OPERAND_OFFSET = 1, /* word operand: where to write */
    VALUE_OPERAND_OFFSET = 5,        /* halfword operand: what to write */
    WRITE_HWORD_COMMAND_SIZE = 7     /* bytes consumed by this command */
};

typedef struct {
    u32 value;          /* halfword read from the script */
    u32 command_script; /* script cursor before advancing */
    u32 next_script;    /* script cursor after advancing */
} MapScriptWriteHwordResult;

static MapScriptWriteHwordResult write_hword_cutscene_cmd(u32 script_cursor) {
    /* Read the destination address word from the script. */
    call_ReadMapScriptWord_result_MapScriptCutsceneCmd_write_hword word =
        call_ReadMapScriptWord_MapScriptCutsceneCmd_write_hword(DEST_ADDRESS_OPERAND_OFFSET, script_cursor);
    u16 *dest_addr = word.word;

    /* Read the halfword value that follows it. */
    call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_write_hword half =
        call_ReadMapScriptHalfword_MapScriptCutsceneCmd_write_hword(VALUE_OPERAND_OFFSET, word.script);

    /* Store the halfword at the destination. The GBA halfword store ignores
     * bit 0 of the address, so an odd destination is rounded down. */
    u16 *aligned_dest = (u16 *)((u8 *)dest_addr - ((uintptr_t)dest_addr & 1));
    *aligned_dest = half.halfword;

    /* Advance past the bytes consumed by this command. */
    MapScriptWriteHwordResult result;
    result.value = half.halfword;
    result.command_script = half.script;
    result.next_script = half.script + WRITE_HWORD_COMMAND_SIZE;
    return result;
}

Next MapScriptCutsceneCmd_write_hword(void) {
    MapScriptWriteHwordResult w = write_hword_cutscene_cmd(R7);
    R4 = w.value;
    R7 = w.next_script;
    R0 = 1;
    SET_FLAGS_ADD(w.command_script, WRITE_HWORD_COMMAND_SIZE); /* C and V from ADDS r7, #7 */
    SET_FLAGS_NZ(R0);                                          /* N and Z from MOVS r0, #1 */
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_write_word ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
MapScriptWord map_script_word_at(u32 offset, u32 script);
typedef struct {
    u32 *word;
    u32 script;
} call_ReadMapScriptWord_result_MapScriptCutsceneCmd_write_word;
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline call_ReadMapScriptWord_result_MapScriptCutsceneCmd_write_word
call_ReadMapScriptWord_MapScriptCutsceneCmd_write_word(u32 offset, u32 script) {
    MapScriptWord result = map_script_word_at(offset, script);
    return (call_ReadMapScriptWord_result_MapScriptCutsceneCmd_write_word){G(u32, result.word), script};
}

/* Layout of the write-word command in the map script: one command byte,
 * then the destination address and the value, one word each. */
enum { WRITE_WORD_DEST_OFFSET = 1, WRITE_WORD_VALUE_OFFSET = 5, WRITE_WORD_CMD_SIZE = 9 };

/* MapScriptCutsceneCmd_write_word: 08035EDA-08035EF2 (THUMB)
 * Reads two script words: the first is the destination address, the second
 * is the value. Stores the value at that address and advances the script
 * cursor past the command. Returns the new cursor. */
static u32 write_cutscene_word(u32 script_cursor) {
    call_ReadMapScriptWord_result_MapScriptCutsceneCmd_write_word dest =
        call_ReadMapScriptWord_MapScriptCutsceneCmd_write_word(WRITE_WORD_DEST_OFFSET, script_cursor);
    call_ReadMapScriptWord_result_MapScriptCutsceneCmd_write_word value =
        call_ReadMapScriptWord_MapScriptCutsceneCmd_write_word(WRITE_WORD_VALUE_OFFSET, dest.script);
    *dest.word = (uintptr_t)value.word;
    return value.script + WRITE_WORD_CMD_SIZE;
}

/* Thin entry point: takes the script cursor and hands back the advanced one.
 * The flags are set from 1, as the original leaves them. */
Next MapScriptCutsceneCmd_write_word(void) {
    R7 = write_cutscene_word(R7);
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_write_gamestate_byte ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct {
    u32 value;
    u8 *script_ptr;
} call_ReadMapScriptByte_result_MapScriptCutsceneCmd_write_gamestate_byte;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_write_gamestate_byte
call_ReadMapScriptByte_MapScriptCutsceneCmd_write_gamestate_byte(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_write_gamestate_byte){result, base};
}

/* MapScriptCutsceneCmd_write_gamestate_byte: 08035EF2-08035F0E THUMB, bn6f map_script_cutscene.s:1208
 * Reads two script bytes. The first gives an offset into the game state, and the
 * second is stored as one byte at that offset. Advances the script pointer by 3.
 * Returns the final script pointer and the second byte (the stored value). Flags from 1. */

enum {
    SCRIPT_ARG_STATE_OFFSET = 1,      /* position of the offset byte in the command */
    SCRIPT_ARG_VALUE = 2,             /* position of the value byte in the command */
    WRITE_GAMESTATE_BYTE_CMD_SIZE = 3 /* command byte + offset byte + value byte */
};

typedef struct {
    u32 value;      /* second script byte (stored value) */
    u32 script_ptr; /* script pointer after the command */
} GamestateWriteResult;

static GamestateWriteResult write_gamestate_byte(u8 *script_ptr) {
    /* Read the game state pointer before any script reads run, as the original does. */
    u8 *game_state = (u8 *)eToolkit.GameStatePtr;

    /* First script byte: offset into the game state. */
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_write_gamestate_byte offset_read =
        call_ReadMapScriptByte_MapScriptCutsceneCmd_write_gamestate_byte(SCRIPT_ARG_STATE_OFFSET, script_ptr);

    /* Second script byte: value to write. */
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_write_gamestate_byte value_read =
        call_ReadMapScriptByte_MapScriptCutsceneCmd_write_gamestate_byte(SCRIPT_ARG_VALUE, offset_read.script_ptr);
    game_state[offset_read.value] = value_read.value;

    GamestateWriteResult result;
    result.value = value_read.value;
    result.script_ptr = (uintptr_t)value_read.script_ptr + WRITE_GAMESTATE_BYTE_CMD_SIZE;
    return result;
}

/* sub_8035EF2 entry: r7 = script pointer -> r4, r7, flags */
Next MapScriptCutsceneCmd_write_gamestate_byte(void) {
    GamestateWriteResult result = write_gamestate_byte(G(u8, R7));
    R4 = result.value;
    R7 = result.script_ptr;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_write_eStruct2001c04_byte ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct {
    u32 result;
    u8 *base;
} call_ReadMapScriptByte_result_MapScriptCutsceneCmd_write_eStruct2001c04_byte;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_write_eStruct2001c04_byte
call_ReadMapScriptByte_MapScriptCutsceneCmd_write_eStruct2001c04_byte(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_write_eStruct2001c04_byte){result, base};
}

/* Layout of the script command: the command byte, then its two arguments. */
enum {
    WORK_OFFSET_ARG = 1, /* byte offset into the S2001c04 work area */
    WORK_VALUE_ARG = 2,  /* byte to store there */
    COMMAND_SIZE_MapScriptCutsceneCmd_write_eStruct2001c04_byte = 3
};

/* Reads a byte offset and a value from the script and stores the value at that
 * offset in the S2001c04 work area. Returns the script position advanced past
 * the command. */
static u32 write_eStruct2001c04_byte(u8 *script_pos) {
    u8 *work_bytes = (u8 *)eToolkit.S2001c04_Ptr;

    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_write_eStruct2001c04_byte offset_read =
        call_ReadMapScriptByte_MapScriptCutsceneCmd_write_eStruct2001c04_byte(WORK_OFFSET_ARG, script_pos);

    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_write_eStruct2001c04_byte value_read =
        call_ReadMapScriptByte_MapScriptCutsceneCmd_write_eStruct2001c04_byte(WORK_VALUE_ARG, offset_read.base);
    work_bytes[offset_read.result] = value_read.result;

    return (uintptr_t)value_read.base + COMMAND_SIZE_MapScriptCutsceneCmd_write_eStruct2001c04_byte;
}

/* MapScriptCutsceneCmd_write_eStruct2001c04_byte: r7 = script position, r10 = toolkit.
 * Outputs r7 = advanced position; flags come from the final MOVS r0, #1 (N=0, Z=0). */
Next MapScriptCutsceneCmd_write_eStruct2001c04_byte(void) {
    R7 = write_eStruct2001c04_byte(G(u8, R7));
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_load_gfx_anim ── */
MapScriptWord map_script_word_at(u32 offset, u32 script);
void load_gfx_anim(const Rec_load_gfx_anim_script *script);

enum { ANIM_SCRIPT_OPERAND_OFFSET = 1, LOAD_GFX_ANIM_CMD_SIZE = 5 };

typedef struct {
    u32 animScript;
    u32 nextScript;
    u32 result;
} GfxAnimCmdResult;

static GfxAnimCmdResult load_gfx_anim_cmd(u32 script) {
    /* Read the animation script pointer following the opcode. */
    MapScriptWord operand = map_script_word_at(ANIM_SCRIPT_OPERAND_OFFSET, script);

    /* The script stream holds the animation script's address as a number:
     * the word reader can only supply it as a u32. */
    load_gfx_anim(operand.gfx_anim_script);

    /* Advance past the opcode and its four-byte operand. */
    return (GfxAnimCmdResult){operand.word, script + LOAD_GFX_ANIM_CMD_SIZE, 1};
}

Next MapScriptCutsceneCmd_load_gfx_anim(void) {
    GfxAnimCmdResult cmd = load_gfx_anim_cmd(R7);
    R1 = R8;
    R2 = R9;
    R3 = R12;
    R4 = cmd.animScript;
    R7 = cmd.nextScript;
    SET_FLAGS_NZ(cmd.result);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_load_gfx_anims ── */
MapScriptWord map_script_word_at(u32 offset, u32 script);
u32 load_gfx_anim_list(u32 *gfxAnimList);

enum {
    ANIM_LIST_OPERAND_OFFSET = 1, /* the list address follows the opcode byte */
    LOAD_GFX_ANIMS_CMD_SIZE = 5
};

typedef struct {
    u32 animListAddress;
    u32 nextCursor;
} LoadGfxAnimsStep;

/* Load the GFX anim bank named after the opcode and advance to the next command. */
static LoadGfxAnimsStep cutscene_load_gfx_anims_step(u32 scriptCursor) {
    u32 *animListAddress = map_script_word_at(ANIM_LIST_OPERAND_OFFSET, scriptCursor).addresses;
    /* the script stream holds the list's address only as a plain number */
    load_gfx_anim_list(animListAddress);
    return (LoadGfxAnimsStep){(uintptr_t)animListAddress, scriptCursor + LOAD_GFX_ANIMS_CMD_SIZE};
}

/* Thin adapter: script cursor in, advanced cursor and anim list address out, plus a result of 1 with its NZ flags. */
Next MapScriptCutsceneCmd_load_gfx_anims(void) {
    LoadGfxAnimsStep step = cutscene_load_gfx_anims_step(R7);
    R4 = step.animListAddress;
    R7 = step.nextCursor;
    /* loading an animation leaves the caller's r8, r9 and r12 here */
    R1 = R8, R2 = R9, R3 = R12;
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_load_map_gfx_anims_bg_anim ── */
void load_gfx_anims_for_map_group_LoadGFXAnimsForMapGroup(s32 group, u32 map_number);
BGAnimLoadResult load_internet_bg_anim(u32 load_word, u32 load_address, u32 loader_extra);

/* Result of the cutscene command: the script cursor after the command, and the value
 * the background animation loader returned. */
typedef struct {
    u32 next_script_ptr;
    BGAnimLoadResult bg_anim;
} cutscene_cmd_result;

/* Cutscene command: load the current map's GFX animations and background animation.
 * The command has no arguments, so the script cursor only advances past the command byte. */
static cutscene_cmd_result load_map_gfx_anims_bg_anim(u32 script_ptr, u32 load_word, u32 load_address) {
    GameState *game_state = eToolkit.GameStatePtr;

    load_gfx_anims_for_map_group_LoadGFXAnimsForMapGroup(game_state->MapGroup, game_state->MapNumber);
    BGAnimLoadResult bg_anim = load_internet_bg_anim(load_word, load_address, 0);

    return (cutscene_cmd_result){script_ptr + 1, bg_anim};
}

/* MapScriptCutsceneCmd_load_map_gfx_anims_bg_anim(r7 = script pointer) -> r7 */
Next MapScriptCutsceneCmd_load_map_gfx_anims_bg_anim(void) {
    /* loading the animations puts r8 and r9 back through r1 and r2 */
    cutscene_cmd_result cmd = load_map_gfx_anims_bg_anim(R7, R8, R9);
    R7 = cmd.next_script_ptr;
    R1 = cmd.bg_anim.load_word, R2 = cmd.bg_anim.load_address, R3 = cmd.bg_anim.anim_result;
    SET_FLAGS_NZ(1); /* the command returns 1: continue the script */
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_terminate_one_or_all_gfx_anims ── */
u8 read_map_script_byte(u8 *base, u32 offset);
call_Terminate_ePalette20097a0_Transform_result_TerminateGFXAnim terminate_gfx_anim(u32 anim_index);

enum { ALL_GFX_ANIMS = 0xFF, TERMINATE_ANIM_COMMAND_SIZE = 2 };

/* End the GFX animation that the map script command names, or all of them. anim_left
 * receives the animation index after the last one, or the one named. Returns what the
 * last one's slot was. */
static call_Terminate_ePalette20097a0_Transform_result_TerminateGFXAnim terminate_gfx_anims_cmd(u8 *script,
                                                                                                u32 *anim_left) {
    call_Terminate_ePalette20097a0_Transform_result_TerminateGFXAnim last;
    u32 wanted = read_map_script_byte(script, 1);

    *anim_left = wanted;
    if (wanted != ALL_GFX_ANIMS) {
        return terminate_gfx_anim(wanted);
    }
    for (u32 anim = 0; anim < NUM_GFX_ANIMS; anim++) {
        last = terminate_gfx_anim(anim);
    }
    *anim_left = NUM_GFX_ANIMS;
    return last;
}

/* MapScriptCutsceneCmd_terminate_one_or_all_gfx_anims(r7 = script) -> r0 = 1, r1, r2, r4, r7 = next command */
Next MapScriptCutsceneCmd_terminate_one_or_all_gfx_anims(void) {
    call_Terminate_ePalette20097a0_Transform_result_TerminateGFXAnim last = terminate_gfx_anims_cmd(G(u8, R7), &R4);
    R1 = last.r1, R2 = last.r2;
    R7 += TERMINATE_ANIM_COMMAND_SIZE;
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_do_pet_effect ── */
u8 read_map_script_byte(u8 *base, u32 offset);
PetEffectFlags do_pet_effect(u32 effect_index, u32 sound_arg);

/* Layout of the command in the map script. */
enum {
    PET_EFFECT_SOURCE_OFFSET = 1,  /* index into the cutscene state, or the literal marker */
    PET_EFFECT_LITERAL_OFFSET = 2, /* effect id, used only after the marker */
    PET_EFFECT_COMMAND_SIZE = 3,
    PET_EFFECT_SOURCE_LITERAL = 0xFF /* marker: the effect id is in the script */
};

/* MapScriptCutsceneCmd_do_pet_effect helper. The command's first script byte
 * is either the offset of a byte in the cutscene state that holds the effect id,
 * or the marker saying the id follows in the script. Runs the PET effect and
 * returns the last script byte read. */
static u8 map_script_pet_effect(u32 sound_arg, const CutsceneState *cutscene, u8 *cursor) {
    u8 script_byte = read_map_script_byte(cursor, PET_EFFECT_SOURCE_OFFSET);
    u32 effect_index;

    if (script_byte != PET_EFFECT_SOURCE_LITERAL) {
        effect_index = ((const u8 *)cutscene)[script_byte];
    } else {
        script_byte = read_map_script_byte(cursor, PET_EFFECT_LITERAL_OFFSET);
        effect_index = script_byte;
    }

    do_pet_effect(effect_index, sound_arg);
    return script_byte;
}

/* MapScriptCutsceneCmd_do_pet_effect(r2 = sound arg, r5 = cutscene state, r7 = cursor)
 * -> r4 = last script byte read, r1 = 0 (as the PET effect leaves it),
 *    r7 = cursor past the command, r0 = 1 (flags NZ from r0 = 1) */
Next MapScriptCutsceneCmd_do_pet_effect(void) {
    R4 = map_script_pet_effect(R2, G(CutsceneState, R5), G(u8, R7));
    R1 = 0;
    R7 += PET_EFFECT_COMMAND_SIZE;
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_run_or_end_secondary_continuous_map_script ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct {
    u32 opcode;
    u32 scriptPos;
} call_ReadMapScriptByte_result_MapScriptCmd_run_or_end_secondary_continuous_map_script;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCmd_run_or_end_secondary_continuous_map_script
call_ReadMapScriptByte_MapScriptCmd_run_or_end_secondary_continuous_map_script(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_MapScriptCmd_run_or_end_secondary_continuous_map_script){
        result, (u32)(uintptr_t)base};
}

MapScriptWord map_script_word_at(u32 offset, u32 script);
typedef struct {
    u32 scriptPtr;
    u32 scriptPos;
} call_ReadMapScriptWord_result_MapScriptCmd_run_or_end_secondary_continuous_map_script;
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline call_ReadMapScriptWord_result_MapScriptCmd_run_or_end_secondary_continuous_map_script
call_ReadMapScriptWord_MapScriptCmd_run_or_end_secondary_continuous_map_script(u32 offset, u32 script) {
    MapScriptWord result = map_script_word_at(offset, script);
    return (call_ReadMapScriptWord_result_MapScriptCmd_run_or_end_secondary_continuous_map_script){result.word, script};
}

/* Byte offset of the command opcode, and the operand offset of a pointer command's word. */
enum {
    SECONDARY_SCRIPT_OPCODE_OFFSET = 1,
    SECONDARY_SCRIPT_POINTER_OPERAND_OFFSET = 2,
    SECONDARY_SCRIPT_END_CMD_SIZE = 2,
    SECONDARY_SCRIPT_SET_POINTER_CMD_SIZE = 6,
};

/* Run the secondary continuous map script's current command. Opcode 1 ends the script: the
 * stored script pointer is cleared and the read position skips 2 bytes. Any other opcode is a
 * 32-bit script pointer that is stored, and the read position skips 6 bytes.
 * Returns the new script read position. */
static u32 run_or_end_secondary_continuous_map_script(MapScriptState *mapScriptState, u8 *scriptPos) {
    call_ReadMapScriptByte_result_MapScriptCmd_run_or_end_secondary_continuous_map_script cmd =
        call_ReadMapScriptByte_MapScriptCmd_run_or_end_secondary_continuous_map_script(SECONDARY_SCRIPT_OPCODE_OFFSET,
                                                                                       scriptPos);

    /* command 1: end the secondary continuous script */
    if (cmd.opcode == 1) {
        mapScriptState->SecondaryContinuousMapScriptPtr = 0;
        return cmd.scriptPos + SECONDARY_SCRIPT_END_CMD_SIZE;
    }

    /* any other command: store the 32-bit script pointer that follows */
    call_ReadMapScriptWord_result_MapScriptCmd_run_or_end_secondary_continuous_map_script scriptPtr =
        call_ReadMapScriptWord_MapScriptCmd_run_or_end_secondary_continuous_map_script(
            SECONDARY_SCRIPT_POINTER_OPERAND_OFFSET, cmd.scriptPos);
    mapScriptState->SecondaryContinuousMapScriptPtr = scriptPtr.scriptPtr;
    return scriptPtr.scriptPos + SECONDARY_SCRIPT_SET_POINTER_CMD_SIZE;
}

/* MapScriptCmd_run_or_end_secondary_continuous_map_script: the map script state is the object
 * at R5 and the script read position is in R7. Returns the new read position in R7; R0 = 1 and
 * the flags follow it. */
Next MapScriptCmd_run_or_end_secondary_continuous_map_script(void) {
    R7 = run_or_end_secondary_continuous_map_script(G(MapScriptState, R5), G(u8, R7));
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_spawn_or_free_objects ── */
u8 read_map_script_byte(u8 *base, u32 offset);
MapScriptWord map_script_word_at(u32 offset, u32 script);
SpawnListResult spawn_listed_objects(Rec_spawner_entry *entry, u32 object, u32 last_y_or_neighbor,
                                     u32 last_z_or_pool_end);
u32 free_object_types(u32 type_mask);

enum {
    MODE_BYTE_OFFSET = 1,             /* where the command's mode byte is */
    SPAWN_OR_FREE_OPERAND_OFFSET = 2, /* where the type mask or the list address starts */
    MODE_FREE_OBJECTS = 1,            /* mode byte: free by type; any other value spawns */
    FREE_CMD_SIZE = 3,                /* command, mode and type mask bytes */
    SPAWN_OR_FREE_CMD_SIZE = 6,       /* command and mode bytes, list address word */
    SPAWN_LIST_TERMINATOR = 0xFF      /* type byte that ends a spawn list */
};

/* What the command leaves behind for the script engine and its caller. */
typedef struct {
    u32 next_script_pos;
    u32 operand; /* type mask or spawn list address */
    u32 list_end_or_free_handler;
    u32 last_y_or_object_memory;
    u32 last_z_or_active_bitfield;
} SpawnOrFreeResult;

/* Script command: free objects of the given types (mode byte 1), or spawn
 * objects from a data list (any other mode byte). */
static SpawnOrFreeResult spawn_or_free_objects_cmd(u8 *script, u32 cutscene_state, u32 last_y_or_neighbor,
                                                   u32 last_z_or_pool_end) {
    SpawnOrFreeResult result;
    u8 mode = read_map_script_byte(script, MODE_BYTE_OFFSET);

    if (mode == MODE_FREE_OBJECTS) {
        /* Free path: read a type mask, then free all objects of those types. */
        u8 type_mask = read_map_script_byte(script, SPAWN_OR_FREE_OPERAND_OFFSET);
        u32 slot = free_object_types(type_mask);

        result.next_script_pos = (uintptr_t)script + FREE_CMD_SIZE;
        result.operand = type_mask;
        result.list_end_or_free_handler = A_FreeObjectJumptable + slot;
        result.last_y_or_object_memory = A_ObjectMemoryPointers + slot;
        result.last_z_or_active_bitfield = A_ActiveObjectBitfieldPointers + slot;
    } else {
        /* Spawn path: read the address of the spawn list, then spawn from it. */
        MapScriptWord list = map_script_word_at(SPAWN_OR_FREE_OPERAND_OFFSET, (uintptr_t)script);
        SpawnListResult spawned =
            spawn_listed_objects(list.spawner_list, cutscene_state, last_y_or_neighbor, last_z_or_pool_end);

        result.next_script_pos = (uintptr_t)script + SPAWN_OR_FREE_CMD_SIZE;
        result.operand = list.word;
        result.list_end_or_free_handler = SPAWN_LIST_TERMINATOR;
        result.last_y_or_object_memory = spawned.last_y_or_neighbor;
        result.last_z_or_active_bitfield = spawned.last_z_or_pool_end;
    }
    return result;
}

/* MapScriptCmd_spawn_or_free_objects: r7 = script position, r5 preserved.
 * Returns r0 = 1. */
Next MapScriptCmd_spawn_or_free_objects(void) {
    u32 cutscene_state = R5;
    SpawnOrFreeResult result = spawn_or_free_objects_cmd(G(u8, R7), R5, R2, R3);
    R1 = result.list_end_or_free_handler, R2 = result.last_y_or_object_memory, R3 = result.last_z_or_active_bitfield;
    R4 = result.operand, R5 = cutscene_state, R7 = result.next_script_pos;
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── StoreMapScriptsThenRunOnInitMapScript ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline void call_ZeroFillByWord(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
}

/* register form: Indirect command handlers take their address in r0 and
 * the opcode shift flags on entry, and return completion in the Z flag. */
static bool run_map_script_command(u32 handler, u32 command_offset) {
    R0 = handler;
    SET_FLAGS_ADD(command_offset, 0);
    GUEST_CALL_ADDR(handler);
    return ZERO_FLAG();
}

/* register form: Command handlers share interpreter state in r4-r7 and r12
 * across indirect calls, including the script cursor in r7. */
static void store_map_scripts_then_run_init(u8 *on_init, u32 on_update) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    u32 saved_r12 = R12;
    u32 saved_lr = LR;

    call_ZeroFillByWord(A_eMapScriptState, 0x14);
    ST32(A_eMapScriptState + oMapScriptState_OnInitMapScriptPtr, (u32)(uintptr_t)on_init);
    ST32(A_eMapScriptState + oMapScriptState_ContinuousMapScriptPtr, on_update);

    R4 = (u32)(uintptr_t)on_init;
    R5 = A_eMapScriptState;
    R7 = (u32)(uintptr_t)on_init;
    R12 = A_MapScriptCommandJumptable;

    /* Each command advances the script cursor and sets Z when done. */
    for (;;) {
        R6 = R12;
        u32 command_offset = LD8(R7) * 4u;
        u32 handler = LD32(R6 + command_offset);
        if (run_map_script_command(handler, command_offset)) {
            break;
        }
    }

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R12 = saved_r12;
    LR = saved_lr;
}

Next StoreMapScriptsThenRunOnInitMapScript(void) {
    store_map_scripts_then_run_init(G(u8, R0), R1);
    RETURN_TO_CALLER();
}

/* ── RunContinuousMapScript ── */
/* Reads the opcode at the script cursor and returns the address of its command handler
 * from the command jump table, which holds one handler address per opcode. */
static u32 map_script_handler_address(u8 *script_cursor) {
    u32 opcode = *script_cursor;
    return MapScriptCommandJumptable[opcode];
}

/* Runs the continuous map script: repeatedly calls the command handler selected by the
 * opcode at the script cursor until a handler returns with Z set, then returns to the caller.
 *
 * Register form: no register-free C form exists for this loop. Each command handler advances
 * the script cursor in r7 and may write r2 and r8-r11. GUEST_CALL_ADDR returns only R0 and
 * flags, so those changes stay in the guest registers and cannot be carried back as C values.
 * The loop therefore runs on the guest registers directly, and the registers the original
 * pushes and pops (r4-r7, r12) and the return address are saved here and restored at the end.
 * Only the handler address lookup is typed C (map_script_handler_address). */
void run_continuous_script_loop(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r12 = R12;
    u32 caller_lr = LR;

    R5 = A_eMapScriptState;
    R7 = LD32(R5 + oMapScriptState_ContinuousMapScriptPtr); /* script cursor */
    R12 = A_MapScriptCommandJumptable;

    do {
        R6 = R12;
        R0 = map_script_handler_address(G(u8, R7));
        GUEST_CALL_ADDR(R0);
    } while (!ZERO_FLAG()); /* the handler's Z flag decides whether to keep running */

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R12 = saved_r12;
    LR = caller_lr;
}

/* RunContinuousMapScript: 08036040-08036064 THUMB, bn6f map_script_cutscene.s:1480
 * Thin adapter; all work is in run_continuous_script_loop(). */
Next RunContinuousMapScript(void) {
    run_continuous_script_loop();
    RETURN_TO_CALLER();
}

/* ── RunSecondaryContinuousMapScript ── */
/* Typed: the secondary continuous map script cursor, read from eMapScriptState. */
static u32 secondary_map_script_cursor(void) {
    return eMapScriptState.SecondaryContinuousMapScriptPtr;
}

/* Typed: the handler address for the command at commandAddr. The command's first
 * byte indexes MapScriptCommandJumptable (4-byte entries). */
static u32 map_script_handler_address_RunSecondaryContinuousMapScript(u8 *commandAddr) {
    u32 commandId = *commandAddr;
    return MapScriptCommandJumptable[commandId];
}

/* register form: the dispatch loop calls jumptable handlers at runtime-computed
 * addresses (no single disassembly name per target), the handler advances the
 * script cursor through the register file, and loop termination is determined
 * by the handler's Z flag. None of these can be expressed through a typed C return
 * value. The cursor and handler address are read through the typed helpers above.
 * The loop itself keeps its register form. The caller's preserved registers are
 * saved and restored in place of push/pop. */
void run_secondary_continuous_map_script_body(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7, saved_r12 = R12;

    R5 = A_eMapScriptState;
    R0 = secondary_map_script_cursor();

    if (R0 != 0) {
        R4 = saved_r12;                    /* handler sees the caller's r12 in r4 */
        R12 = A_MapScriptCommandJumptable; /* table base */
        R7 = R0;                           /* script cursor */

        for (;;) {
            R6 = R12; /* reload table base */
            R0 = map_script_handler_address_RunSecondaryContinuousMapScript(G(u8, R7));
            GUEST_CALL_ADDR(R0); /* call handler */
            if (ZERO_FLAG()) {
                break; /* Z set: stop; Z clear: continue */
            }
        }
    }
    /* Null-script path: R0 is 0 here, so Z is set just as the original tst r0,r0 sets it. */

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R12 = saved_r12;
}

/* RunSecondaryContinuousMapScript(): execute every command in the secondary
 * continuous map script (eMapScriptState.SecondaryContinuousMapScriptPtr)
 * through the MapScriptCommandJumptable until a handler returns zero (Z set)
 * or the script pointer is null.  r4-r7 and r12 are preserved; r1-r3, r8-r11
 * and condition flags c/v are set by the last handler executed. */
Next RunSecondaryContinuousMapScript(void) {
    run_secondary_continuous_map_script_body();
    RETURN_TO_CALLER();
}

/* ── ReadMapScriptByte ── */
/* ReadMapScriptByte: 08036094-0803609C THUMB, bn6f map_script_cutscene.s:1547
 * Reads one byte of map script data at base + offset.
 * r4 gets the zero-extended byte. r7 is restored by the original's pop,
 * so it is unchanged. The flags are clobbered and need no update. */

/* Returns the script byte at (base + offset). */
u8 read_map_script_byte(u8 *base, u32 offset) {
    return base[offset];
}

/* ReadMapScriptByte(r6 = offset, r7 = base) -> r4 */
Next ReadMapScriptByte(void) {
    R4 = read_map_script_byte(G(u8, R7), R6);
    RETURN_TO_CALLER();
}

/* ── ReadMapScriptSignedByte ── */
/* ReadMapScriptSignedByte (0x0803609C): reads one signed byte operand of the
 * current map script command and returns it sign-extended to 32 bits. Makes no
 * other changes to state. */
s32 read_map_script_signed_byte_ReadMapScriptSignedByte(const s8 *script_pos, u32 operand_offset) {
    return script_pos[operand_offset];
}

/* ReadMapScriptSignedByte(r6 = offset, r7 = script position) -> r4. r7 is returned unchanged. */
Next ReadMapScriptSignedByte(void) {
    R4 = (u32)read_map_script_signed_byte_ReadMapScriptSignedByte(G(s8, R7), R6);
    RETURN_TO_CALLER();
}

/* ── ReadMapScriptHalfword ── */
/* ReadMapScriptHalfword: 080360A8-080360B6 THUMB, bn6f map_script_cutscene.s:1580. Reads a little-
 * endian halfword operand of a map script. */

/* The operand may be unaligned in the script, so it is read one byte at a time. */
MapScriptHalfword read_map_script_halfword(const u8 *operand) {
    u32 low = operand[0];
    u32 high = operand[1];

    MapScriptHalfword result;
    result.low_byte = low;
    result.halfword = (high << 8) | low;
    return result;
}

Next ReadMapScriptHalfword(void) {
    MapScriptHalfword value = read_map_script_halfword(G(u8, R7 + R6));
    R4 = value.halfword;
    RETURN_TO_CALLER();
}

/* ── ReadMapScriptSignedHalfword ── */
/* Read a signed little-endian halfword from the map script byte stream. */
u32 read_map_script_signed_halfword(u8 *base, u32 offset) {
    const u8 *script = (const u8 *)(uintptr_t)base;
    u32 low_byte = script[offset];
    u32 high_byte = script[offset + 1];
    return (s16)((high_byte << 8) | low_byte);
}

Next ReadMapScriptSignedHalfword(void) {
    R4 = read_map_script_signed_halfword(G(u8, R7), R6);
    RETURN_TO_CALLER();
}

/* ── ReadMapScriptWord ── */
/* ReadMapScriptWord: read a 32-bit little-endian word from the map script stream.
 *   r6 = offset into script, r7 = script base pointer
 *   returns the word in r4 and its first byte in r6 */
/* The little-endian word at SCRIPT + OFFSET, which need not be aligned, and its first byte. */
MapScriptWord map_script_word_at(u32 offset, u32 script) {
    /* scripts are passed by address */
    const u8 *at = (const u8 *)(uintptr_t)script + offset;
    u32 word = 0;

    for (u32 i = sizeof(word); i-- > 0;) {
        word = word << 8 | at[i];
    }
    return (MapScriptWord){word, at[0]};
}

Next ReadMapScriptWord(void) {
    MapScriptWord read = map_script_word_at(R6, R7);
    R4 = read.word;
    R6 = read.first_byte;
    SET_FLAGS_NZ(read.word);
    RETURN_TO_CALLER();
}
