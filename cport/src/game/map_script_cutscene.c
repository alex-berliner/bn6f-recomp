/*
 * map_script_cutscene.c: readable functions of bn6f map_script_cutscene.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 word; u32 cursor; } call_ReadMapScriptWord_result_MapScriptCutsceneCmd_jump;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_MapScriptCutsceneCmd_jump call_ReadMapScriptWord_MapScriptCutsceneCmd_jump(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_MapScriptCutsceneCmd_jump){ R4, R6 };
}

/* MapScriptCutsceneCmd_jump: reads the jump target word from the map script
 * and makes it the new script position. Returns that position. */
static u32 map_script_cutscene_jump(u32 script_pos) {
    call_ReadMapScriptWord_result_MapScriptCutsceneCmd_jump word = call_ReadMapScriptWord_MapScriptCutsceneCmd_jump(1, script_pos);
    return word.word;
}

/* MapScriptCutsceneCmd_jump(r7 = script position) -> r7 = new position; flags from 1 */
Next MapScriptCutsceneCmd_jump(void) {
    R7 = map_script_cutscene_jump(R7);
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_jump_if_progress_in_range ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 value; u8 *cursor; } call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_progress_in_range;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_progress_in_range call_ReadMapScriptByte_MapScriptCutsceneCmd_jump_if_progress_in_range(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_progress_in_range){ result, base };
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
        call_ReadMapScriptByte_MapScriptCutsceneCmd_jump_if_progress_in_range(
            PROGRESS_RANGE_MIN_OFFSET, cursor);
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_progress_in_range max_read =
        call_ReadMapScriptByte_MapScriptCutsceneCmd_jump_if_progress_in_range(
            PROGRESS_RANGE_MAX_OFFSET, min_read.cursor);

    s32 min_progress = min_read.value;
    s32 max_progress = max_read.value;

    if (progress < min_progress || progress > max_progress)
        return (uintptr_t)max_read.cursor + PROGRESS_RANGE_COMMAND_SIZE;

    u32 target =
        call_ReadMapScriptWord_MapScriptCutsceneCmd_jump_if_progress_in_range(
            PROGRESS_RANGE_TARGET_OFFSET, (uintptr_t)max_read.cursor);
    return target;
}

/* The command finishes with both N and Z clear. */
Next MapScriptCutsceneCmd_jump_if_progress_in_range(void) {
    R7 = progress_range_cursor(G(u8, R7));
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_jump_if_flag_set ── */
/* register form: calls ReadMapScriptByte outside this file, which has no typed C interface yet */
static u32 read_map_script_byte_MapScriptCutsceneCmd_jump_if_flag_set(void) {
    R6 = 1;
    GUEST_CALL(ReadMapScriptByte);
    return R4;
}

/* register form: calls ReadMapScriptHalfword outside this file, which has no typed C interface yet */
static u32 read_map_script_halfword_MapScriptCutsceneCmd_jump_if_flag_set(void) {
    R6 = 2;
    GUEST_CALL(ReadMapScriptHalfword);
    return R4;
}

/* register form: calls ReadMapScriptWord outside this file, which has no typed C interface yet */
static u32 read_map_script_word_MapScriptCutsceneCmd_jump_if_flag_set(void) {
    R6 = 4;
    GUEST_CALL(ReadMapScriptWord);
    return R4;
}

/* register form: calls TestEventFlag outside this file, which has no typed C interface yet */
static bool event_flag_set(u32 flag) {
    R0 = flag;
    GUEST_CALL(TestEventFlag);
    return !ZERO_FLAG();
}

/* Result of the cutscene jump-if-flag script command. */
struct CutsceneJump {
    u32 flag;         /* final R4: jump-target word (set) or event flag (skip) */
    u32 position_out; /* final R7: jump target (set) or skip-ahead by 8 (not set) */
};

/*
 * Decide whether the cutscene script jumps to a stored offset or skips the
 * jump-target field.  Reads one byte (or halfword sentinel) from the script,
 * resolves it against the 16-bit flag table, then either reads a 32-bit jump
 * offset or advances the position past the target slot.
 *
 * flag_table (r5): base address of the halfword event-flag table.
 * position   (r7): current script cursor (RAM address).
 */
static struct CutsceneJump cutscene_jump_if_flag(MapScriptState *flag_table, u32 position) {
    struct CutsceneJump result;

    /* Read the flag-selector byte from the script stream. */
    u32 selector = read_map_script_byte_MapScriptCutsceneCmd_jump_if_flag_set();

    if (selector == 0xFF) {
        /* Sentinel: the event flag is encoded in the next halfword. */
        selector = read_map_script_halfword_MapScriptCutsceneCmd_jump_if_flag_set();
    } else {
        /* Normal case: selector is a halfword offset into the flag table. */
        selector = LD16((u32)(uintptr_t)flag_table + selector);
    }

    if (event_flag_set(selector)) {
        /* Flag is set – read the 32-bit jump offset and redirect the script. */
        u32 jump_target = read_map_script_word_MapScriptCutsceneCmd_jump_if_flag_set();
        result.flag = jump_target;
        result.position_out = jump_target;
    } else {
        /* Flag is clear – skip the 8-byte (word) jump-target field. */
        result.flag = selector;
        result.position_out = position + 8;
    }

    return result;
}

/* MapScriptCutsceneCmd_jump_if_flag_set(r5 = flag_table, r7 = position)
 * -> r0 = 1, r4 = jump-target/flag, r7 = new position, nzcv */
Next MapScriptCutsceneCmd_jump_if_flag_set(void) {
    struct CutsceneJump j = cutscene_jump_if_flag(G(MapScriptState, R5), R7);
    R0 = 1;
    R4 = j.flag;
    R7 = j.position_out;
    SET_FLAGS_ADD(1, 0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_jump_if_flag_range_set ── */
/*
 * MapScriptCutsceneCmd "jump if event-flag range is set" (0x08035992).
 *
 * Inline arguments in the script stream:
 *   +0: byte     - first range description value
 *   +1: halfword - second range description value
 *   +4: word     - script offset to jump to when the range is set
 *
 * The two description values are handed to TestEventFlagRange exactly as the
 * original lays them out (halfword value first, byte value in the second and
 * third argument); that callee answers in the flags. When every flag in the
 * range is set, the inline word becomes the new script position. Otherwise
 * the interpreter skips the whole command. Like every script command, this one
 * reports "continue" and leaves the last value read for the interpreter.
 */

/* Size of the command in the script stream: byte + halfword + word + padding. */
enum { FLAG_RANGE_JUMP_CMD_BYTES = 8 };

/* register form: calls ReadMapScriptByte outside this file, which has no typed C interface yet */
static u32 read_map_script_byte_MapScriptCutsceneCmd_jump_if_flag_range_set(void) {
    R6 = 1;                        /* read one byte */
    GUEST_CALL(ReadMapScriptByte);
    return R4;                     /* the ReadMapScript* family returns the value in r4 */
}

/* register form: calls ReadMapScriptHalfword outside this file, which has no typed C interface yet */
static u32 read_map_script_halfword_MapScriptCutsceneCmd_jump_if_flag_range_set(u32 r1_value) {
    /* The original keeps the byte just read live in r1 across this call
     * (mov r1, r4 before the BL), so the helper has to restore it. */
    R1 = r1_value;
    R6 = 2;                        /* read two bytes */
    GUEST_CALL(ReadMapScriptHalfword);
    return R4;
}

/* register form: calls ReadMapScriptWord outside this file, which has no typed C interface yet */
static u32 read_map_script_word(void) {
    R6 = 4;                        /* read four bytes */
    GUEST_CALL(ReadMapScriptWord);
    return R4;
}

/* register form: calls TestEventFlagRange outside this file, which has no typed C interface yet */
bool event_flag_range_set(u32 desc_word, u32 desc_byte_a, u32 desc_byte_b) {
    R0 = desc_word;
    R1 = desc_byte_a;
    R2 = desc_byte_b;
    GUEST_CALL(TestEventFlagRange);
    return !ZERO_FLAG();           /* Z set when the flag range is not fully set */
}

typedef struct {
    u32 jump_target; /* new script position after the command */
    u32 last_read;   /* value of the last script read, left for the interpreter */
    u32 add_lhs;     /* operands of the final add, which set the carry and overflow flags */
    u32 add_rhs;
} FlagRangeJumpResult;

static FlagRangeJumpResult cmd_jump_if_flag_range_set(u32 script_pos) {
    FlagRangeJumpResult out;

    u32 range_a = read_map_script_byte_MapScriptCutsceneCmd_jump_if_flag_range_set();
    u32 range_b = read_map_script_halfword_MapScriptCutsceneCmd_jump_if_flag_range_set(range_a);

    if (event_flag_range_set(range_b, range_a, range_a)) {
        /* All flags in the range are set: jump to the inline word offset. */
        u32 target = read_map_script_word();
        out.jump_target = target;
        out.last_read = target;
        out.add_lhs = target;      /* the target plus zero */
        out.add_rhs = 0;
    } else {
        /* Range not fully set: skip past the command's inline data. */
        out.jump_target = script_pos + FLAG_RANGE_JUMP_CMD_BYTES;
        out.last_read = range_b;
        out.add_lhs = script_pos;  /* script position plus the command size */
        out.add_rhs = FLAG_RANGE_JUMP_CMD_BYTES;
    }
    return out;
}

Next MapScriptCutsceneCmd_jump_if_flag_range_set(void) {
    FlagRangeJumpResult out = cmd_jump_if_flag_range_set(R7);
    R7 = out.jump_target;
    R4 = out.last_read;
    R0 = 1;
    SET_FLAGS_ADD(out.add_lhs, out.add_rhs); /* carry and overflow as the final add leaves them */
    SET_FLAGS_NZ(R0);                        /* continue status */
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_jump_if_flag_clear ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 result; u8 *base; } call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_flag_clear;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_flag_clear call_ReadMapScriptByte_MapScriptCutsceneCmd_jump_if_flag_clear(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_flag_clear){ result, base };
}

MapScriptHalfword read_map_script_halfword(const u8 *operand);
typedef struct { u32 halfword; u8 *value; } call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_jump_if_flag_clear;
/* generated wrapper: ReadMapScriptHalfword calls its typed function read_map_script_halfword directly (C values, no guest registers) */
static inline call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_jump_if_flag_clear call_ReadMapScriptHalfword_MapScriptCutsceneCmd_jump_if_flag_clear(u32 r6, u8 *r7) {
    MapScriptHalfword result = read_map_script_halfword(G(u8, (u32)(uintptr_t)r7 + r6));
    return (call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_jump_if_flag_clear){ result.halfword, r7 };
}

typedef struct { u32 r0, r1, r3; bool z, n; } call_TestEventFlag_result;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result call_TestEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

MapScriptWord map_script_word_at(u32 offset, u32 script);
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline u32 call_ReadMapScriptWord_MapScriptCutsceneCmd_jump_if_flag_clear(u32 offset, u32 script) {
    return map_script_word_at(offset, script).word;
}

/* Operand byte value meaning the flag ID is a 16-bit immediate that follows. */
#define FLAG_ID_IMMEDIATE 0xFF

/* Result of the jump-if-flag-clear command. */
typedef struct {
    u32 r4;      /* flag ID when the flag is set, jump target when it is clear */
    u32 cursor;  /* script read position for the next command */
} CutsceneJumpResult;

/* Reads a flag operand. If the flag is set, skips the jump operand and falls through.
 * If it is clear, jumps to the target word. */
static CutsceneJumpResult cutscene_jump_if_flag_clear(MapScriptState *script_base, u8 *cursor) {
    CutsceneJumpResult out;
    u32 flag_id;
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_flag_clear flag_byte;
    call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_jump_if_flag_clear flag_imm;
    call_TestEventFlag_result flag_state;
    u32 target;

    /* Flag operand: a byte indexing the script's flag table,
     * or 0xFF followed by an inline 16-bit flag ID. */
    flag_byte = call_ReadMapScriptByte_MapScriptCutsceneCmd_jump_if_flag_clear(1, cursor);
    cursor = flag_byte.base;
    if (flag_byte.result == FLAG_ID_IMMEDIATE) {
        flag_imm = call_ReadMapScriptHalfword_MapScriptCutsceneCmd_jump_if_flag_clear(2, cursor);
        flag_id = flag_imm.halfword;
        cursor = flag_imm.value;
    } else {
        flag_id = LD16((u32)(uintptr_t)script_base + flag_byte.result);
    }

    flag_state = call_TestEventFlag(flag_id);
    if (!flag_state.z) {
        /* Flag is set: skip the jump operand and continue with the next command. */
        out.r4 = flag_id;
        out.cursor = (u32)(uintptr_t)cursor + 8;
    } else {
        /* Flag is clear: jump to the target address in the script. */
        target = call_ReadMapScriptWord_MapScriptCutsceneCmd_jump_if_flag_clear(4, (u32)(uintptr_t)cursor);
        out.r4 = target;
        out.cursor = target;
    }
    return out;
}

/* MapScriptCutsceneCmd_jump_if_flag_clear(r5 = script base, r7 = script cursor) -> r4, r7; flags from r0 = 1 */
Next MapScriptCutsceneCmd_jump_if_flag_clear(void) {
    CutsceneJumpResult out = cutscene_jump_if_flag_clear(G(MapScriptState, R5), G(u8, R7));
    R4 = out.r4;
    R7 = out.cursor;
    SET_FLAGS_NZ(1);  /* the original ends with mov r0, #1 on both paths */
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_jump_if_flag_range_clear ── */
/* Operand offsets from the command's script cursor, and the command's size. */
enum {
    RANGE_LENGTH_OPERAND_OFFSET = 1,   /* byte operand: flag range length */
    RANGE_START_OPERAND_OFFSET = 2,    /* halfword operand: first flag of the range */
    JUMP_TARGET_OPERAND_OFFSET = 4,    /* word operand: jump target */
    COMMAND_SIZE_BYTES = 8,            /* whole command, skipped when not jumping */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 operand; u8 *cursor; } call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_flag_range_clear;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_flag_range_clear call_ReadMapScriptByte_MapScriptCutsceneCmd_jump_if_flag_range_clear(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_flag_range_clear){ result, base };
}

MapScriptHalfword read_map_script_halfword(const u8 *operand);
/* generated wrapper: ReadMapScriptHalfword calls its typed function read_map_script_halfword directly (C values, no guest registers) */
static inline u32 call_ReadMapScriptHalfword_MapScriptCutsceneCmd_jump_if_flag_range_clear(u32 r6, u8 *r7) {
    return read_map_script_halfword(G(u8, (u32)(uintptr_t)r7 + r6)).halfword;
}

/* aux1, aux2, aux3, aux5, aux6 are not read by this part; cursor is the script cursor. */
typedef struct { u32 aux1, aux2, aux3, result_value, aux5, aux6, cursor; bool z, n; } call_TestEventFlagRange_result;
/* register form: generated wrapper: TestEventFlagRange has no typed C interface yet */
static inline call_TestEventFlagRange_result call_TestEventFlagRange(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(TestEventFlagRange);
    return (call_TestEventFlagRange_result){ R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: the script reads do not write guest registers, but TestEventFlagRange
 * can hand r1 and r4 back as it received them, and both are outputs of this command. */
static inline void set_range_test_entry_registers(u32 range_length, u32 range_start) {
    R1 = range_length;
    R4 = range_start;
}

MapScriptWord map_script_word_at(u32 offset, u32 script);
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline u32 call_ReadMapScriptWord_MapScriptCutsceneCmd_jump_if_flag_range_clear(u32 offset, u32 script) {
    return map_script_word_at(offset, script).word;
}

/* cursor: the script cursor after the command.
 * last_value: the value the final script read or test left, which the original
 * leaves in the output register. */
typedef struct { u32 cursor; u32 last_value; } CutsceneJumpResult_MapScriptCutsceneCmd_jump_if_flag_range_clear;

/* Reads a flag-range operand pair and a jump target from the map script.
 * If any flag in the range is set, skips the whole command. Otherwise
 * jumps to the target word. */
static CutsceneJumpResult_MapScriptCutsceneCmd_jump_if_flag_range_clear cutscene_jump_if_flag_range_clear(u8 *script_cursor) {
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_flag_range_clear range_length_read =
        call_ReadMapScriptByte_MapScriptCutsceneCmd_jump_if_flag_range_clear(RANGE_LENGTH_OPERAND_OFFSET, script_cursor);
    u32 range_length = range_length_read.operand;

    u32 range_start_read =
        call_ReadMapScriptHalfword_MapScriptCutsceneCmd_jump_if_flag_range_clear(RANGE_START_OPERAND_OFFSET, range_length_read.cursor);
    u32 range_start = range_start_read;

    set_range_test_entry_registers(range_length, range_start);
    call_TestEventFlagRange_result range_test =
        call_TestEventFlagRange(range_start, range_length);

    if (!range_test.z) {
        /* At least one flag in the range is set: skip the whole command. */
        return (CutsceneJumpResult_MapScriptCutsceneCmd_jump_if_flag_range_clear){ range_test.cursor + COMMAND_SIZE_BYTES, range_test.result_value };
    }

    /* No flag in the range is set: jump to the target word. */
    u32 target =
        call_ReadMapScriptWord_MapScriptCutsceneCmd_jump_if_flag_range_clear(JUMP_TARGET_OPERAND_OFFSET, range_test.cursor);
    return (CutsceneJumpResult_MapScriptCutsceneCmd_jump_if_flag_range_clear){ target, target };
}

/* MapScriptCutsceneCmd_jump_if_flag_range_clear: 080359EE-08035A1A THUMB */
Next MapScriptCutsceneCmd_jump_if_flag_range_clear(void) {
    CutsceneJumpResult_MapScriptCutsceneCmd_jump_if_flag_range_clear jump = cutscene_jump_if_flag_range_clear(G(u8, R7));
    R7 = jump.cursor;
    R4 = jump.last_value;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_jump_if_mem_equals ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r6, r7; } call_ReadMapScriptWord_result_MapScriptCutsceneCmd_jump_if_mem_equals;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_MapScriptCutsceneCmd_jump_if_mem_equals call_ReadMapScriptWord_MapScriptCutsceneCmd_jump_if_mem_equals(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_MapScriptCutsceneCmd_jump_if_mem_equals){ R4, R6, R7 };
}

typedef struct { u32 r4, r7; } call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_mem_equals;
/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_mem_equals call_ReadMapScriptByte_MapScriptCutsceneCmd_jump_if_mem_equals(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_mem_equals){ R4, R7 };
}

typedef struct { u32 r4, r6, r7; } call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_jump_if_mem_equals;
/* register form: generated wrapper: ReadMapScriptHalfword has no typed C interface yet */
static inline call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_jump_if_mem_equals call_ReadMapScriptHalfword_MapScriptCutsceneCmd_jump_if_mem_equals(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptHalfword);
    return (call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_jump_if_mem_equals){ R4, R6, R7 };
}

/* Value type byte of the command: how wide the compared memory value is. */
enum {
    MEM_COMPARE_HALFWORD = 1,
    MEM_COMPARE_WORD = 2
    /* any other value compares a byte */
};

typedef struct {
    u32 destination; /* script pointer to jump to on a match */
    u32 last_value;  /* expected value on a match, otherwise the command size */
    u32 script;      /* next script command */
} JumpIfMemEqualsResult;

/* Cutscene command: jump if the value in memory equals the expected value.
 * Layout: +2 memory address (word), +6 jump destination (word), +1 value type (byte),
 * +10 expected value (byte, halfword or word). */
static JumpIfMemEqualsResult jump_if_mem_equals(u32 script) {
    JumpIfMemEqualsResult result;

    call_ReadMapScriptWord_result_MapScriptCutsceneCmd_jump_if_mem_equals address = call_ReadMapScriptWord_MapScriptCutsceneCmd_jump_if_mem_equals(2, script);
    call_ReadMapScriptWord_result_MapScriptCutsceneCmd_jump_if_mem_equals destination = call_ReadMapScriptWord_MapScriptCutsceneCmd_jump_if_mem_equals(6, address.r7);
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_mem_equals type = call_ReadMapScriptByte_MapScriptCutsceneCmd_jump_if_mem_equals(1, destination.r7);

    u32 expected;
    u32 actual;
    u32 command_size;

    if (type.r4 == MEM_COMPARE_HALFWORD) {
        call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_jump_if_mem_equals operand = call_ReadMapScriptHalfword_MapScriptCutsceneCmd_jump_if_mem_equals(10, type.r7);
        expected = operand.r4;
        script = operand.r7;
        actual = LD16(address.r4);
        command_size = 12;
    } else if (type.r4 == MEM_COMPARE_WORD) {
        call_ReadMapScriptWord_result_MapScriptCutsceneCmd_jump_if_mem_equals operand = call_ReadMapScriptWord_MapScriptCutsceneCmd_jump_if_mem_equals(10, type.r7);
        expected = operand.r4;
        script = operand.r7;
        actual = LD32(address.r4);
        command_size = 14;
    } else {
        call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_mem_equals operand = call_ReadMapScriptByte_MapScriptCutsceneCmd_jump_if_mem_equals(10, type.r7);
        expected = operand.r4;
        script = operand.r7;
        actual = LD8(address.r4);
        command_size = 11;
    }

    result.destination = destination.r4;
    if (actual == expected) {
        result.last_value = expected;
        result.script = destination.r4;
    } else {
        result.last_value = command_size;
        result.script = script + command_size;
    }
    return result;
}

/* MapScriptCutsceneCmd_jump_if_mem_equals(r7 = script pointer) -> r1, r4, r7, nz */
Next MapScriptCutsceneCmd_jump_if_mem_equals(void) {
    JumpIfMemEqualsResult result = jump_if_mem_equals(R7);
    R0 = 1; /* continue running the script */
    R1 = result.destination;
    R4 = result.last_value;
    R7 = result.script;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_jump_if_key_item_in_range ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r7; } call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_key_item_in_range;
/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_key_item_in_range call_ReadMapScriptByte_MapScriptCutsceneCmd_jump_if_key_item_in_range(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_key_item_in_range){ R4, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r5, r7; } call_CheckKeyItem_result;
/* register form: generated wrapper: CheckKeyItem has no typed C interface yet */
static inline call_CheckKeyItem_result call_CheckKeyItem(u32 r0) {
    R0 = r0;
    GUEST_CALL(CheckKeyItem);
    return (call_CheckKeyItem_result){ R0, R1, R2, R3, R5, R7 };
}

typedef struct { u32 r4, r6; } call_ReadMapScriptWord_result_MapScriptCutsceneCmd_jump_if_key_item_in_range;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_MapScriptCutsceneCmd_jump_if_key_item_in_range call_ReadMapScriptWord_MapScriptCutsceneCmd_jump_if_key_item_in_range(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_MapScriptCutsceneCmd_jump_if_key_item_in_range){ R4, R6 };
}

typedef struct {
    u32 script;      /* next script position */
    u32 min_count;   /* lower bound read from the script (left in r1) */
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
static KeyItemRangeJump jump_if_key_item_in_range(u32 script) {
    KeyItemRangeJump result;

    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_key_item_in_range item = call_ReadMapScriptByte_MapScriptCutsceneCmd_jump_if_key_item_in_range(CMD_ARG_ITEM, script);
    call_CheckKeyItem_result held = call_CheckKeyItem(item.r4);
    s32 count = (s32)held.r0;

    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_key_item_in_range min = call_ReadMapScriptByte_MapScriptCutsceneCmd_jump_if_key_item_in_range(CMD_ARG_MIN, held.r7);
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_key_item_in_range max = call_ReadMapScriptByte_MapScriptCutsceneCmd_jump_if_key_item_in_range(CMD_ARG_MAX, min.r7);
    result.min_count = min.r4;

    if (count < (s32)min.r4 || count > (s32)max.r4) {
        result.script = max.r7 + CMD_LENGTH_MapScriptCutsceneCmd_jump_if_key_item_in_range;
        result.flag_lhs = max.r7;
        result.flag_rhs = CMD_LENGTH_MapScriptCutsceneCmd_jump_if_key_item_in_range;
    } else {
        call_ReadMapScriptWord_result_MapScriptCutsceneCmd_jump_if_key_item_in_range target = call_ReadMapScriptWord_MapScriptCutsceneCmd_jump_if_key_item_in_range(CMD_ARG_TARGET, max.r7);
        result.script = target.r4;
        result.flag_lhs = target.r4;
        result.flag_rhs = 0;
    }
    return result;
}

/* MapScriptCutsceneCmd_jump_if_key_item_in_range(r7 = script) -> r0 = 1, r1, r7, flags
 * r4 and r6 are left as the script readers set them. */
Next MapScriptCutsceneCmd_jump_if_key_item_in_range(void) {
    KeyItemRangeJump result = jump_if_key_item_in_range(R7);
    R0 = 1;
    R1 = result.min_count;
    R7 = result.script;
    SET_FLAGS_ADD(result.flag_lhs, result.flag_rhs);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_jump_if_chip_count_in_range ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r7; } call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_chip_count_in_range;
/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_chip_count_in_range call_ReadMapScriptByte_MapScriptCutsceneCmd_jump_if_chip_count_in_range(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_chip_count_in_range){ R4, R7 };
}

typedef struct { u32 r4, r6, r7; } call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_jump_if_chip_count_in_range;
/* register form: generated wrapper: ReadMapScriptHalfword has no typed C interface yet */
static inline call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_jump_if_chip_count_in_range call_ReadMapScriptHalfword_MapScriptCutsceneCmd_jump_if_chip_count_in_range(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptHalfword);
    return (call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_jump_if_chip_count_in_range){ R4, R6, R7 };
}

typedef struct { u32 r0, r2, r3, r5, r7; } call_GetTotalChipCount_result;
/* register form: generated wrapper: GetTotalChipCount has no typed C interface yet */
static inline call_GetTotalChipCount_result call_GetTotalChipCount(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetTotalChipCount);
    return (call_GetTotalChipCount_result){ R0, R2, R3, R5, R7 };
}

typedef struct { u32 r0, r2, r3, r5, r7; } call_GetChipCountOfCode_result;
/* register form: generated wrapper: GetChipCountOfCode has no typed C interface yet */
static inline call_GetChipCountOfCode_result call_GetChipCountOfCode(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetChipCountOfCode);
    return (call_GetChipCountOfCode_result){ R0, R2, R3, R5, R7 };
}

typedef struct { u32 r4, r6; } call_ReadMapScriptWord_result_MapScriptCutsceneCmd_jump_if_chip_count_in_range;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_MapScriptCutsceneCmd_jump_if_chip_count_in_range call_ReadMapScriptWord_MapScriptCutsceneCmd_jump_if_chip_count_in_range(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_MapScriptCutsceneCmd_jump_if_chip_count_in_range){ R4, R6 };
}

/* Script value that selects the total chip count instead of one chip code. */
#define CHIP_ID_TOTAL 0xFF

/* What the command leaves behind:
 *  - cursor:    the new script cursor (r7)
 *  - min_count: the lower bound, which the original keeps in r1 from its "mov r1, r4"
 *  - flag_lhs/flag_rhs: the operands of the last flag-setting add. C and V come from
 *    it; N and Z are then set by "mov r0, #1", which leaves them 0. */
typedef struct {
    u32 cursor;
    u32 min_count;
    u32 flag_lhs;
    u32 flag_rhs;
} ChipCountJumpResult;

/* Jump if the chip count is within [min, max]. The count is the total chip count
 * (chip ID 0xFF) or the count of one chip code. If it is in range, the script
 * jumps to the 32-bit target that follows. Otherwise it skips past that target. */
static ChipCountJumpResult jump_if_chip_count_in_range(u32 cursor) {
    ChipCountJumpResult result;
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_chip_count_in_range byte_read;
    call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_jump_if_chip_count_in_range half_read;
    call_GetTotalChipCount_result total;
    call_GetChipCountOfCode_result code_count;
    call_ReadMapScriptWord_result_MapScriptCutsceneCmd_jump_if_chip_count_in_range word_read;
    u32 chip_code, chip_count, min_count, max_count;

    /* Chip selector byte, then the 16-bit argument for the count lookup. */
    byte_read = call_ReadMapScriptByte_MapScriptCutsceneCmd_jump_if_chip_count_in_range(3, cursor);
    chip_code = byte_read.r4;
    cursor = byte_read.r7;

    half_read = call_ReadMapScriptHalfword_MapScriptCutsceneCmd_jump_if_chip_count_in_range(1, cursor);
    cursor = half_read.r7;

    /* The count helpers also return r7, which the original leaves clobbered. */
    if (chip_code == CHIP_ID_TOTAL) {
        total = call_GetTotalChipCount(half_read.r4);
        chip_count = total.r0;
        cursor = total.r7;
    } else {
        code_count = call_GetChipCountOfCode(half_read.r4, chip_code);
        chip_count = code_count.r0;
        cursor = code_count.r7;
    }

    /* Inclusive bounds, read from the script. */
    byte_read = call_ReadMapScriptByte_MapScriptCutsceneCmd_jump_if_chip_count_in_range(4, cursor);
    min_count = byte_read.r4;
    cursor = byte_read.r7;

    byte_read = call_ReadMapScriptByte_MapScriptCutsceneCmd_jump_if_chip_count_in_range(5, cursor);
    max_count = byte_read.r4;
    cursor = byte_read.r7;

    if ((s32)chip_count < (s32)min_count || (s32)chip_count > (s32)max_count) {
        /* Out of range: skip the 10-byte jump block (ADDS r7, #10). */
        result.cursor = cursor + 10;
        result.min_count = min_count;
        result.flag_lhs = cursor;
        result.flag_rhs = 10;
        return result;
    }

    /* In range: take the 32-bit jump target. "mov r7, r4" sets flags like ADDS r4, #0. */
    word_read = call_ReadMapScriptWord_MapScriptCutsceneCmd_jump_if_chip_count_in_range(6, cursor);
    result.cursor = word_read.r4;
    result.min_count = min_count;
    result.flag_lhs = word_read.r4;
    result.flag_rhs = 0;
    return result;
}

Next MapScriptCutsceneCmd_jump_if_chip_count_in_range(void) {
    ChipCountJumpResult jump = jump_if_chip_count_in_range(R7);
    R7 = jump.cursor;
    R1 = jump.min_count;
    R0 = 1;
    SET_FLAGS_ADD(jump.flag_lhs, jump.flag_rhs);
    /* MOV r0, #1 is the last flag-setting op: it sets N and Z, leaving C and V. */
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_coordinate_trigger_equals_cmd_8035afa ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r7; } call_ReadMapScriptSignedByte_result;
/* register form: generated wrapper: ReadMapScriptSignedByte has no typed C interface yet */
static inline call_ReadMapScriptSignedByte_result call_ReadMapScriptSignedByte(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptSignedByte);
    return (call_ReadMapScriptSignedByte_result){ R4, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r5, r7, r8, r9, r10, r11, r12; } call_checkCoordinateTrigger_8031a7a_result;
/* register form: generated wrapper: checkCoordinateTrigger_8031a7a has no typed C interface yet */
static inline call_checkCoordinateTrigger_8031a7a_result call_checkCoordinateTrigger_8031a7a(u32 r0) {
    R0 = r0;
    GUEST_CALL(checkCoordinateTrigger_8031a7a);
    return (call_checkCoordinateTrigger_8031a7a_result){ R0, R1, R2, R3, R5, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r7; } call_ReadMapScriptByte_result_MapScriptCutsceneCmd_coordinate_trigger_equals_cmd_8035afa;
/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_coordinate_trigger_equals_cmd_8035afa call_ReadMapScriptByte_MapScriptCutsceneCmd_coordinate_trigger_equals_cmd_8035afa(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_coordinate_trigger_equals_cmd_8035afa){ R4, R7 };
}

typedef struct { u32 r4, r6; } call_ReadMapScriptWord_result_MapScriptCutsceneCmd_coordinate_trigger_equals_cmd_8035afa;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_MapScriptCutsceneCmd_coordinate_trigger_equals_cmd_8035afa call_ReadMapScriptWord_MapScriptCutsceneCmd_coordinate_trigger_equals_cmd_8035afa(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_MapScriptCutsceneCmd_coordinate_trigger_equals_cmd_8035afa){ R4, R6 };
}

/* Script command: compare the player's coordinate trigger result with a script byte.
 * Reads a signed byte, which becomes the high half of the player's Z coordinate, and
 * runs the coordinate trigger. If the trigger value equals the next script byte, the
 * word that follows becomes the new script position. Otherwise the script skips 7 bytes.
 * return_addr is the LR the command was entered with; the original pushes it on the
 * guest stack for the whole command and pops it at the end.
 * Returns the new script read pointer (r7). */
static u32 coordinate_trigger_equals_cmd(u32 script_ptr, Toolkit *game_toolkit, u32 return_addr) {
    /* register form: the original pushes LR onto the guest stack before its first call
     * and the callees run with that frame in place, so the saved LR must sit at a real
     * guest stack address. */
    SP -= 4;
    ST32(SP, return_addr);

    /* Read the signed offset byte; it becomes the high half of the Z coordinate. */
    call_ReadMapScriptSignedByte_result offset_read =
        call_ReadMapScriptSignedByte(2, script_ptr);
    u32 script = offset_read.r7;

    /* Player position, with the signed offset folded into Z. */
    GameState *game_state = G(GameState, LD32((u32)(uintptr_t)game_toolkit + oToolkit_GameStatePtr));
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
    call_checkCoordinateTrigger_8031a7a_result trigger =
        call_checkCoordinateTrigger_8031a7a(SP);
    SP += 12;

    /* Use the first trigger result; fall back to the second if it is zero. */
    u32 trigger_value = trigger.r0;
    if (trigger_value == 0)
        trigger_value = trigger.r1;

    /* Compare against the next script byte. */
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_coordinate_trigger_equals_cmd_8035afa expected = call_ReadMapScriptByte_MapScriptCutsceneCmd_coordinate_trigger_equals_cmd_8035afa(1, script);
    script = expected.r7;

    u32 next_script;
    if (trigger_value == expected.r4) {
        /* Match: the following word is the new script position. */
        call_ReadMapScriptWord_result_MapScriptCutsceneCmd_coordinate_trigger_equals_cmd_8035afa target = call_ReadMapScriptWord_MapScriptCutsceneCmd_coordinate_trigger_equals_cmd_8035afa(3, script);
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
    R7 = coordinate_trigger_equals_cmd(R7, G(Toolkit, R10), LR);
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
    u32 primary;   /* r0 */
    u32 fallback;  /* r1 */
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
                                                               Toolkit *toolkit /* r10 */,
                                                               u32 return_addr /* lr on entry */) {
    MapScriptCommandResult out;

    /* register form: the whole command runs on the guest stack -- push {lr} saves
     * the return address at SP_entry-4 and a 3-word coordinate buffer is placed
     * below it; its guest address is handed to checkCoordinateTrigger and every
     * callee must see the original's sp, so the writes land byte-for-byte alike */
    SP -= 4;                            /* push {lr} */
    ST32(SP, return_addr);

    u32 operand = read_map_script_signed_byte();

    GameState *game_state = G(GameState, LD32((u32)(uintptr_t)toolkit + oToolkit_GameStatePtr));
    Rec_run_coordinate_trigger_not_equal_player *player = G(Rec_run_coordinate_trigger_not_equal_player, LD32((u32)(uintptr_t)game_state + oGameState_OverworldPlayerObjectPtr));
    u32 x = LD32((u32)(uintptr_t)player + PLAYER_COORD_X);
    u32 y = LD32((u32)(uintptr_t)player + PLAYER_COORD_Y);
    u32 z = LD32((u32)(uintptr_t)player + PLAYER_COORD_Z) + (operand << 16);

    SP -= 12;                           /* coordinate triple below the saved lr */
    ST32(SP, x);
    ST32(SP + 4, y);
    ST32(SP + 8, z);
    CoordinateTriggerAnswer answer = check_coordinate_trigger(SP);
    SP += 12;

    /* The command uses the callee's r1 answer only when its r0 is zero. */
    u32 trigger_value = answer.primary != 0 ? answer.primary : answer.fallback;

    u32 compare_byte = read_map_script_byte_MapScriptCutsceneCmd_coordinate_trigger_not_equal_cmd_8035b44();
    if (trigger_value == compare_byte)
        out.script_pc = script_pc + 7;            /* equal: skip this 7-byte command */
    else
        out.script_pc = read_map_script_word_MapScriptCutsceneCmd_coordinate_trigger_not_equal_cmd_8035b44();   /* not equal: jump to the word operand */

    SP += 4;                            /* pop {pc} */
    out.status = 1;
    return out;
}

/* 0x8035b44 (r7 = script pc, r10 = toolkit, lr = return address) -> r7, r0 = 1, nz */
Next MapScriptCutsceneCmd_coordinate_trigger_not_equal_cmd_8035b44(void) {
    MapScriptCommandResult result = run_coordinate_trigger_not_equal(R7, G(Toolkit, R10), LR);
    R7 = result.script_pc;
    R0 = result.status;
    SET_FLAGS_NZ(result.status);
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_jump_if_coord_interaction_value_equals ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r7; } call_ReadMapScriptByte_result_MapScriptCmd_jump_if_coord_interaction_value_equals;
/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_MapScriptCmd_jump_if_coord_interaction_value_equals call_ReadMapScriptByte_MapScriptCmd_jump_if_coord_interaction_value_equals(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_MapScriptCmd_jump_if_coord_interaction_value_equals){ R4, R7 };
}

typedef struct { u32 r4, r6; } call_ReadMapScriptWord_result_MapScriptCmd_jump_if_coord_interaction_value_equals;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_MapScriptCmd_jump_if_coord_interaction_value_equals call_ReadMapScriptWord_MapScriptCmd_jump_if_coord_interaction_value_equals(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_MapScriptCmd_jump_if_coord_interaction_value_equals){ R4, R6 };
}

/* Result of the script command: the new script pointer, and the operands of the
 * last addition, which decide the C and V flags left for the caller. */
typedef struct {
    u32 script;
    u32 addLhs;
    u32 addRhs;
} CoordJumpResult;

/* Script command: jump if the current coordinate interaction value equals the
 * byte operand. Layout after the opcode: value byte, then a destination word
 * (the not-equal path skips 6 more bytes past the value). */
static CoordJumpResult jump_if_coord_interaction_value_equals(u32 script) {
    CoordJumpResult result;
    GameState *gameState = eToolkit.GameStatePtr;
    u32 currentValue = gameState->CoordInteractionValue;
    call_ReadMapScriptByte_result_MapScriptCmd_jump_if_coord_interaction_value_equals expected = call_ReadMapScriptByte_MapScriptCmd_jump_if_coord_interaction_value_equals(1, script);

    if (currentValue == expected.r4) {
        call_ReadMapScriptWord_result_MapScriptCmd_jump_if_coord_interaction_value_equals target = call_ReadMapScriptWord_MapScriptCmd_jump_if_coord_interaction_value_equals(2, expected.r7);
        result.script = target.r4;
        result.addLhs = target.r4;
        result.addRhs = 0;
    } else {
        result.script = expected.r7 + 6;
        result.addLhs = expected.r7;
        result.addRhs = 6;
    }
    return result;
}

/* MapScriptCmd_jump_if_coord_interaction_value_equals(r7 = script pointer)
 * -> r0 = 1 (continue the script), r7 = new script pointer, flags */
Next MapScriptCmd_jump_if_coord_interaction_value_equals(void) {
    CoordJumpResult result = jump_if_coord_interaction_value_equals(R7);
    R0 = 1;
    R7 = result.script;
    SET_FLAGS_ADD(result.addLhs, result.addRhs);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_jump_if_coord_interaction_value_not_equal ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 result; u32 base; } call_ReadMapScriptByte_result_MapScriptCmd_jump_if_coord_interaction_value_not_equal;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCmd_jump_if_coord_interaction_value_not_equal call_ReadMapScriptByte_MapScriptCmd_jump_if_coord_interaction_value_not_equal(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_MapScriptCmd_jump_if_coord_interaction_value_not_equal){ result, (u32)(uintptr_t)base };
}

MapScriptWord map_script_word_at(u32 offset, u32 script);
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline u32 call_ReadMapScriptWord_MapScriptCmd_jump_if_coord_interaction_value_not_equal(u32 offset, u32 script) {
    return map_script_word_at(offset, script).word;
}

/* MapScriptCmd_jump_if_coord_interaction_value_not_equal: 08035BB2-08035BD6 THUMB, bn6f map_script_cutscene.s:561
 *
 * Reads a byte and a word from the map script at r7. If the byte equals the
 * current coord interaction value, skip past the word (advance by 6 bytes).
 * Otherwise the word is the jump target, and the script position moves to it.
 * Returns the new script position. Always leaves r0 = 1 and flags set from it. */
static u32 jump_if_coord_interaction_value_not_equal(u8 *scriptPos, Toolkit *toolkit) {
    GameState *gameState = toolkit->GameStatePtr;
    u32 interactionValue = gameState->CoordInteractionValue;

    /* Read the comparison byte; the script pointer moves past it. */
    call_ReadMapScriptByte_result_MapScriptCmd_jump_if_coord_interaction_value_not_equal byteRead = call_ReadMapScriptByte_MapScriptCmd_jump_if_coord_interaction_value_not_equal(1, scriptPos);
    u32 compareValue = byteRead.result;
    u32 afterByte = byteRead.base;

    if (interactionValue == compareValue) {
        /* Matching value: skip the 6-byte jump operand. */
        return afterByte + 6;
    }

    /* Not matching: read the jump target and go there. */
    u32 wordRead = call_ReadMapScriptWord_MapScriptCmd_jump_if_coord_interaction_value_not_equal(2, afterByte);
    return wordRead;
}

/* MapScriptCmd_jump_if_coord_interaction_value_not_equal(r7 = script pos, r10 = toolkit) -> r7, nz */
Next MapScriptCmd_jump_if_coord_interaction_value_not_equal(void) {
    R7 = jump_if_coord_interaction_value_not_equal(G(u8, R7), G(Toolkit, R10));
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_jump_if_player_z_equals ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_map_script_signed_halfword(u8 *base, u32 offset);
typedef struct { u32 operand; u32 next_pc; } call_ReadMapScriptSignedHalfword_result_MapScriptCmd_jump_if_player_z_equals;
/* generated wrapper: ReadMapScriptSignedHalfword calls its typed function read_map_script_signed_halfword directly (C values, no guest registers) */
static inline call_ReadMapScriptSignedHalfword_result_MapScriptCmd_jump_if_player_z_equals call_ReadMapScriptSignedHalfword_MapScriptCmd_jump_if_player_z_equals(u32 offset, u8 *base) {
    u32 result = read_map_script_signed_halfword(base, offset);
    return (call_ReadMapScriptSignedHalfword_result_MapScriptCmd_jump_if_player_z_equals){ result, (u32)(uintptr_t)base };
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
typedef struct { u32 value; u8 *scriptPtr; } call_ReadMapScriptSignedHalfword_result;
/* generated wrapper: ReadMapScriptSignedHalfword calls its typed function read_map_script_signed_halfword directly (C values, no guest registers) */
static inline call_ReadMapScriptSignedHalfword_result call_ReadMapScriptSignedHalfword(u32 offset, u8 *base) {
    u32 result = read_map_script_signed_halfword(base, offset);
    return (call_ReadMapScriptSignedHalfword_result){ result, base };
}

MapScriptWord map_script_word_at(u32 offset, u32 script);
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline u32 call_ReadMapScriptWord_MapScriptCmd_jump_if_player_z_not_equal(u32 offset, u32 script) {
    return map_script_word_at(offset, script).word;
}

/* Layout of the script instruction: opcode byte, signed halfword Z cell,
 * word jump target. */
enum {
    Z_OPERAND_OFFSET = 1,
    TARGET_OPERAND_OFFSET = 3,
    INSTRUCTION_SIZE = 7
};

/* MapScriptCmd_jump_if_player_z_not_equal: compares the player's Z (high half)
 * with a halfword from the script. If equal, continue with the next
 * instruction; otherwise jump to the target given in the script.
 * Returns the new script pointer. */
static u32 map_script_jump_if_player_z_not_equal(u8 *scriptPtr) {
    GameState *gameState = eToolkit.GameStatePtr;
    OWPlayerObject *player = gameState->OverworldPlayerObjectPtr;
    s32 playerZ = player->Z;
    u32 playerZCell = playerZ >> 16;

    call_ReadMapScriptSignedHalfword_result zOperand =
        call_ReadMapScriptSignedHalfword(Z_OPERAND_OFFSET, scriptPtr);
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r6, r7; } call_ReadMapScriptHalfword_result_MapScriptCmd_jump_if_game_state_44_equals;
/* register form: generated wrapper: ReadMapScriptHalfword has no typed C interface yet */
static inline call_ReadMapScriptHalfword_result_MapScriptCmd_jump_if_game_state_44_equals call_ReadMapScriptHalfword_MapScriptCmd_jump_if_game_state_44_equals(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptHalfword);
    return (call_ReadMapScriptHalfword_result_MapScriptCmd_jump_if_game_state_44_equals){ R4, R6, R7 };
}

typedef struct { u32 r4, r6; } call_ReadMapScriptWord_result_MapScriptCmd_jump_if_game_state_44_equals;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_MapScriptCmd_jump_if_game_state_44_equals call_ReadMapScriptWord_MapScriptCmd_jump_if_game_state_44_equals(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_MapScriptCmd_jump_if_game_state_44_equals){ R4, R6 };
}

typedef struct {
    u32 r7;           /* map script cursor after this command */
    u32 flag_base;    /* operands of the last add, which leaves C and V */
    u32 flag_addend;
} MapScriptJumpResult_MapScriptCmd_jump_if_game_state_44_equals;

/* Script command: if the saved real-world map id equals the halfword argument,
 * jump to the script address in the word argument; otherwise skip past it.
 * r6 is the argument's offset from the script cursor. */
static MapScriptJumpResult_MapScriptCmd_jump_if_game_state_44_equals jump_if_saved_map_id_equals(u32 cursor) {
    GameState *gameState = eToolkit.GameStatePtr;
    u32 savedMapId = gameState->SavedRealWorldMapId;
    MapScriptJumpResult_MapScriptCmd_jump_if_game_state_44_equals result;

    call_ReadMapScriptHalfword_result_MapScriptCmd_jump_if_game_state_44_equals expected = call_ReadMapScriptHalfword_MapScriptCmd_jump_if_game_state_44_equals(1, cursor);
    if (savedMapId == expected.r4) {
        call_ReadMapScriptWord_result_MapScriptCmd_jump_if_game_state_44_equals target = call_ReadMapScriptWord_MapScriptCmd_jump_if_game_state_44_equals(3, expected.r7);
        result.r7 = target.r4;
        result.flag_base = target.r4;
        result.flag_addend = 0;
    } else {
        result.r7 = expected.r7 + 7;
        result.flag_base = expected.r7;
        result.flag_addend = 7;
    }
    return result;
}

Next MapScriptCmd_jump_if_game_state_44_equals(void) {
    MapScriptJumpResult_MapScriptCmd_jump_if_game_state_44_equals result = jump_if_saved_map_id_equals(R7);
    R7 = result.r7;
    R0 = 1; /* continue running the script */
    SET_FLAGS_ADD(result.flag_base, result.flag_addend);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_jump_if_game_state_44_not_equal ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r6, r7; } call_ReadMapScriptHalfword_result_MapScriptCmd_jump_if_game_state_44_not_equal;
/* register form: generated wrapper: ReadMapScriptHalfword has no typed C interface yet */
static inline call_ReadMapScriptHalfword_result_MapScriptCmd_jump_if_game_state_44_not_equal call_ReadMapScriptHalfword_MapScriptCmd_jump_if_game_state_44_not_equal(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptHalfword);
    return (call_ReadMapScriptHalfword_result_MapScriptCmd_jump_if_game_state_44_not_equal){ R4, R6, R7 };
}

typedef struct { u32 r4, r6; } call_ReadMapScriptWord_result_MapScriptCmd_jump_if_game_state_44_not_equal;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_MapScriptCmd_jump_if_game_state_44_not_equal call_ReadMapScriptWord_MapScriptCmd_jump_if_game_state_44_not_equal(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_MapScriptCmd_jump_if_game_state_44_not_equal){ R4, R6 };
}

/* Script command result: keep running the map script. */
enum { MAP_SCRIPT_CONTINUE_MapScriptCmd_jump_if_game_state_44_not_equal = 1 };

/* Command layout: opcode byte, halfword map id, word jump destination. */
enum {
    CMD_MAP_ID_OFFSET = 1,
    CMD_DESTINATION_OFFSET = 3,
    CMD_LENGTH = 7
};

typedef struct {
    u32 next_script;
    /* Operands of the last addition, which decides the C and V flags on return. */
    u32 flag_lhs;
    u32 flag_rhs;
} MapScriptJump;

/* Jump to the command's destination if the saved real-world map id differs
 * from the command's map id; otherwise fall through to the next command. */
static MapScriptJump jump_if_saved_map_differs(u32 offset_reg, u32 script) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 saved_map = game_state->SavedRealWorldMapId;
    MapScriptJump jump;

    offset_reg = CMD_MAP_ID_OFFSET;
    call_ReadMapScriptHalfword_result_MapScriptCmd_jump_if_game_state_44_not_equal map_id = call_ReadMapScriptHalfword_MapScriptCmd_jump_if_game_state_44_not_equal(offset_reg, script);

    if (saved_map == map_id.r4) {
        jump.next_script = map_id.r7 + CMD_LENGTH;
        jump.flag_lhs = map_id.r7;
        jump.flag_rhs = CMD_LENGTH;
    } else {
        call_ReadMapScriptWord_result_MapScriptCmd_jump_if_game_state_44_not_equal destination =
            call_ReadMapScriptWord_MapScriptCmd_jump_if_game_state_44_not_equal(CMD_DESTINATION_OFFSET, map_id.r7);
        jump.next_script = destination.r4;
        jump.flag_lhs = destination.r4;
        jump.flag_rhs = 0; /* a register move: clears C and V */
    }
    return jump;
}

/* MapScriptCmd_jump_if_game_state_44_not_equal(r7 = script pointer) -> r0, r7, flags */
Next MapScriptCmd_jump_if_game_state_44_not_equal(void) {
    MapScriptJump jump = jump_if_saved_map_differs(R6, R7);
    R7 = jump.next_script;
    R0 = MAP_SCRIPT_CONTINUE_MapScriptCmd_jump_if_game_state_44_not_equal;
    SET_FLAGS_ADD(jump.flag_lhs, jump.flag_rhs);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_jump_if_map_group_compare_last_map_group ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result; u8 *base; } call_ReadMapScriptByte_result_MapScriptCmd_jump_if_map_group_compare_last_map_group;
u8 read_map_script_byte(u8 *base, u32 offset);
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCmd_jump_if_map_group_compare_last_map_group call_ReadMapScriptByte_MapScriptCmd_jump_if_map_group_compare_last_map_group(u32 r6, u8 *r7) {
    u8 result = read_map_script_byte(r7, r6);
    return (call_ReadMapScriptByte_result_MapScriptCmd_jump_if_map_group_compare_last_map_group){ result, r7 };
}

MapScriptWord map_script_word_at(u32 offset, u32 script);
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline u32 call_ReadMapScriptWord_MapScriptCmd_jump_if_map_group_compare_last_map_group(u32 offset, u32 script) {
    return map_script_word_at(offset, script).word;
}

enum {
    COMPARE_MODE_OFFSET = 1,   /* mode byte, after the command byte */
    JUMP_TARGET_OFFSET = 2,    /* jump target word, after the mode byte */
    COMMAND_SIZE = 6,          /* command byte, mode byte and target word */
    COMPARE_JUMP_IF_SAME = 1
};

/* Map script command: read a compare mode byte and the two map groups.
 * Mode 1 jumps when the current map group equals the last map group.
 * Any other mode jumps when they differ. On a jump, the cursor moves to the
 * word that follows; otherwise it skips past the whole command.
 * Returns the new script cursor. */
static u32 jump_if_map_group_compare_last_map_group(u8 *cursor) {
    call_ReadMapScriptByte_result_MapScriptCmd_jump_if_map_group_compare_last_map_group modeRead = call_ReadMapScriptByte_MapScriptCmd_jump_if_map_group_compare_last_map_group(COMPARE_MODE_OFFSET, cursor);
    u32 compareMode = modeRead.result;
    cursor = modeRead.base;

    GameState *gameState = eToolkit.GameStatePtr;
    /* halfword reads: each covers the map group and the byte after it */
    u16 currentMap = *(u16 *)&gameState->MapGroup;
    u16 lastMap = *(u16 *)&gameState->LastMapGroup;

    bool mapsEqual = (currentMap == lastMap);
    bool shouldJump;
    if (compareMode == COMPARE_JUMP_IF_SAME)
        shouldJump = mapsEqual;
    else
        shouldJump = !mapsEqual;

    if (!shouldJump)
        return (uintptr_t)cursor + COMMAND_SIZE;

    u32 target = call_ReadMapScriptWord_MapScriptCmd_jump_if_map_group_compare_last_map_group(JUMP_TARGET_OFFSET, (uintptr_t)cursor);
    return target;
}

/* MapScriptCmd_jump_if_map_group_compare_last_map_group(r7 = script cursor) -> r7, nz */
Next MapScriptCmd_jump_if_map_group_compare_last_map_group(void) {
    R7 = jump_if_map_group_compare_last_map_group(G(u8, R7));
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_switch_case_from_navi_stats_4c ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_GetNaviStatsByte_result;
/* register form: generated wrapper: GetNaviStatsByte has no typed C interface yet */
static inline call_GetNaviStatsByte_result call_GetNaviStatsByte(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetNaviStatsByte);
    return (call_GetNaviStatsByte_result){ R0, R3 };
}

typedef struct { u32 r4, r6; } call_ReadMapScriptWord_result_MapScriptCmd_switch_case_from_navi_stats_4c;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_MapScriptCmd_switch_case_from_navi_stats_4c call_ReadMapScriptWord_MapScriptCmd_switch_case_from_navi_stats_4c(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_MapScriptCmd_switch_case_from_navi_stats_4c){ R4, R6 };
}

/* Byte offsets, within this script command, of the three jump-target words. */
enum {
    SWITCH_TARGET_DEFAULT = 1,
    SWITCH_TARGET_STATE_1 = 5,
    SWITCH_TARGET_STATE_2 = 9
};

/* Map script switch on Navi 0's script state: returns the script position to
 * jump to, read from the command's target for state 1, state 2 or any other. */
static u32 switch_script_on_navi_state(u32 scriptPos) {
    u32 state = call_GetNaviStatsByte(0, oNaviStats_NaviScriptState).r0;
    u32 targetOffset;

    if (state == 1)
        targetOffset = SWITCH_TARGET_STATE_1;
    else if (state == 2)
        targetOffset = SWITCH_TARGET_STATE_2;
    else
        targetOffset = SWITCH_TARGET_DEFAULT;

    return call_ReadMapScriptWord_MapScriptCmd_switch_case_from_navi_stats_4c(targetOffset, scriptPos).r4;
}

/* MapScriptCmd_switch_case_from_navi_stats_4c(r7 = script position) -> r7 */
Next MapScriptCmd_switch_case_from_navi_stats_4c(void) {
    R7 = switch_script_on_navi_state(R7);
    R0 = 1;
    /* N, Z, C and V all end up clear on every path */
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_cmd_8035cd6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; } call_getTimeTierFromSum_result;
/* register form: generated wrapper: getTimeTierFromSum has no typed C interface yet */
static inline call_getTimeTierFromSum_result call_getTimeTierFromSum(void) {
    GUEST_CALL(getTimeTierFromSum);
    return (call_getTimeTierFromSum_result){ R0, R1, R2, R3 };
}

u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 result; u32 base; } call_ReadMapScriptByte_result_MapScriptCmd_cmd_8035cd6;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCmd_cmd_8035cd6 call_ReadMapScriptByte_MapScriptCmd_cmd_8035cd6(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_MapScriptCmd_cmd_8035cd6){ result, (u32)(uintptr_t)base };
}

MapScriptWord map_script_word_at(u32 offset, u32 script);
typedef struct { u32 word; u32 first_byte; } call_ReadMapScriptWord_result_MapScriptCmd_cmd_8035cd6;
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline call_ReadMapScriptWord_result_MapScriptCmd_cmd_8035cd6 call_ReadMapScriptWord_MapScriptCmd_cmd_8035cd6(u32 offset, u32 script) {
    MapScriptWord result = map_script_word_at(offset, script);
    return (call_ReadMapScriptWord_result_MapScriptCmd_cmd_8035cd6){ result.word, result.first_byte };
}

/* Result of one map-script cutscene command: the new script cursor (r7), the
 * value read (r4), the read offset left in r6, and the operands of the last
 * flag-setting add (for C/V). */
typedef struct {
    u32 cursor;
    u32 value;
    u32 offset;
    u32 flag_lhs;
    u32 flag_rhs;
} MapScriptStep;

/* Compare the current time tier with a byte from the script. On a match, read a
 * word and jump the cursor to it. Otherwise skip the six-byte entry. */
static MapScriptStep map_script_cutscene_check(u8 *cursor) {
    MapScriptStep step;
    u32 time_tier = call_getTimeTierFromSum().r0;
    call_ReadMapScriptByte_result_MapScriptCmd_cmd_8035cd6 byte_read = call_ReadMapScriptByte_MapScriptCmd_cmd_8035cd6(1, cursor);
    u32 script_byte = byte_read.result;
    u32 after_byte = byte_read.base;

    if (time_tier != script_byte) {
        /* Not this tier: skip the entry. The ADD sets the C and V flags. */
        step.cursor = after_byte + 6;
        step.value = script_byte;
        step.offset = 1;
        step.flag_lhs = after_byte;
        step.flag_rhs = 6;
        return step;
    }

    /* Tier matches: read the jump target word and go there.
     * Moving the word into the cursor is an add of 0, which clears C and V. */
    call_ReadMapScriptWord_result_MapScriptCmd_cmd_8035cd6 word_read = call_ReadMapScriptWord_MapScriptCmd_cmd_8035cd6(2, after_byte);
    step.cursor = word_read.word;
    step.value = word_read.word;
    step.offset = word_read.first_byte;
    step.flag_lhs = 0;
    step.flag_rhs = 0;
    return step;
}

/* sub_8035CD6(r7 = script cursor) -> r0 = 1, r4 = value, r6 = read offset, r7 = new cursor */
Next MapScriptCmd_cmd_8035cd6(void) {
    MapScriptStep step = map_script_cutscene_check(G(u8, R7));
    R4 = step.value;
    R6 = step.offset;
    R7 = step.cursor;
    R0 = 1;
    SET_FLAGS_ADD(step.flag_lhs, step.flag_rhs);
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_cmd_8035cf8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; } call_getTimeTierFromSum_result_MapScriptCmd_cmd_8035cf8;
/* register form: generated wrapper: getTimeTierFromSum has no typed C interface yet */
static inline call_getTimeTierFromSum_result_MapScriptCmd_cmd_8035cf8 call_getTimeTierFromSum_MapScriptCmd_cmd_8035cf8(void) {
    GUEST_CALL(getTimeTierFromSum);
    return (call_getTimeTierFromSum_result_MapScriptCmd_cmd_8035cf8){ R0, R1, R2, R3 };
}

typedef struct { u32 r4, r7; } call_ReadMapScriptByte_result_MapScriptCmd_cmd_8035cf8;
/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_MapScriptCmd_cmd_8035cf8 call_ReadMapScriptByte_MapScriptCmd_cmd_8035cf8(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_MapScriptCmd_cmd_8035cf8){ R4, R7 };
}

typedef struct { u32 r4, r6; } call_ReadMapScriptWord_result_MapScriptCmd_cmd_8035cf8;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_MapScriptCmd_cmd_8035cf8 call_ReadMapScriptWord_MapScriptCmd_cmd_8035cf8(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_MapScriptCmd_cmd_8035cf8){ R4, R6 };
}

/* Result of one tier-check step: the new script cursor (r7), plus the two operands
 * of the last flag-setting add, so the adapter can reproduce C and V. */
typedef struct {
    u32 cursor;
    u32 flag_lhs;
    u32 flag_rhs;
} script_step;

/* MapScriptCmd_cmd_8035cf8: compares the current time tier with the script's tier byte.
 * On a match, skips this 6-byte entry. Otherwise reads a 32-bit script word and uses it
 * as the new cursor.
 *
 * Flags: the original's last flag-setting instruction is MOVS r0, #1 (N and Z only), so
 * C and V come from the last ADDS. On the match path that is ADDS r7, #6, so the adapter
 * sets them from (cursor, 6). On the non-match path it is MOV r7, r4 (encoded as
 * ADDS r7, r4, #0), which always gives C = 0, V = 0, the same as ADDS(0, 0). */
static script_step advance_script_cursor_by_time_tier(u32 cursor) {
    script_step step;

    u32 time_tier = call_getTimeTierFromSum_MapScriptCmd_cmd_8035cf8().r0;

    /* ReadMapScriptByte returns the tier byte in r4 and the advanced cursor in r7. */
    call_ReadMapScriptByte_result_MapScriptCmd_cmd_8035cf8 tier_byte = call_ReadMapScriptByte_MapScriptCmd_cmd_8035cf8(1, cursor);
    cursor = tier_byte.r7;

    if (time_tier == tier_byte.r4) {
        /* Tier matches: skip this 6-byte entry. */
        step.cursor = cursor + 6;
        step.flag_lhs = cursor;
        step.flag_rhs = 6;
        return step;
    }

    /* Tier differs: the new cursor is the 32-bit word read from the script. */
    call_ReadMapScriptWord_result_MapScriptCmd_cmd_8035cf8 jump_target = call_ReadMapScriptWord_MapScriptCmd_cmd_8035cf8(2, cursor);
    step.cursor = jump_target.r4;
    step.flag_lhs = 0;
    step.flag_rhs = 0;
    return step;
}

/* MapScriptCmd_cmd_8035cf8: new cursor in r7. r0 ends as 1 on both paths, so N and Z
 * are cleared. C and V come from the last ADDS (see the note above). */
Next MapScriptCmd_cmd_8035cf8(void) {
    script_step step = advance_script_cursor_by_time_tier(R7);
    R7 = step.cursor;
    R0 = 1;
    SET_FLAGS_ADD(step.flag_lhs, step.flag_rhs);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_jump_if_fade_active ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r6, r7; } call_ReadMapScriptWord_result_MapScriptCmd_jump_if_fade_active;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_MapScriptCmd_jump_if_fade_active call_ReadMapScriptWord_MapScriptCmd_jump_if_fade_active(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_MapScriptCmd_jump_if_fade_active){ R4, R6, R7 };
}

typedef struct { u32 r1, r3; bool z, n; } call_IsScreenFadeActive_result_MapScriptCmd_jump_if_fade_active;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_MapScriptCmd_jump_if_fade_active call_IsScreenFadeActive_MapScriptCmd_jump_if_fade_active(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_MapScriptCmd_jump_if_fade_active){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* The script position is computed as base + step; both are kept so the
 * adapter can reproduce the carry and overflow flags of that addition. */
typedef struct {
    u32 base;
    u32 step;
} ScriptJump;

enum {
    JUMP_IF_FADE_ACTIVE_SIZE = 5,   /* command byte + 4-byte destination */
    MAP_SCRIPT_CONTINUE = 1
};

/* Map script command: jump to the destination word if a screen fade is active
 * (IsScreenFadeActive sets Z), otherwise move on to the next command. */
static ScriptJump jump_if_fade_active(u32 script) {
    ScriptJump jump;
    /* the destination is the word at offset 1, after the command byte */
    call_ReadMapScriptWord_result_MapScriptCmd_jump_if_fade_active operand = call_ReadMapScriptWord_MapScriptCmd_jump_if_fade_active(1, script);

    if (call_IsScreenFadeActive_MapScriptCmd_jump_if_fade_active().z) {
        jump.base = operand.r4;
        jump.step = 0;
    } else {
        jump.base = operand.r7;
        jump.step = JUMP_IF_FADE_ACTIVE_SIZE;
    }
    return jump;
}

/* MapScriptCmd_jump_if_fade_active(r7 = script position) -> r7 = next position, r0 = 1 */
Next MapScriptCmd_jump_if_fade_active(void) {
    ScriptJump jump = jump_if_fade_active(R7);
    R7 = jump.base + jump.step;
    R0 = MAP_SCRIPT_CONTINUE;
    SET_FLAGS_ADD(jump.base, jump.step);   /* C and V come from the position update */
    SET_FLAGS_NZ(R0);                      /* N and Z come from setting r0 */
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_jump_if_eStruct200a6a0_initialized ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r6, r7; } call_ReadMapScriptWord_result_MapScriptCmd_jump_if_eStruct200a6a0_initialized;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_MapScriptCmd_jump_if_eStruct200a6a0_initialized call_ReadMapScriptWord_MapScriptCmd_jump_if_eStruct200a6a0_initialized(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_MapScriptCmd_jump_if_eStruct200a6a0_initialized){ R4, R6, R7 };
}

typedef struct { u32 r1; bool z, n; } call_Is_eStruct200a6a0_Initialized_result_MapScriptCmd_jump_if_eStruct200a6a0_initialized;
/* register form: generated wrapper: Is_eStruct200a6a0_Initialized has no typed C interface yet */
static inline call_Is_eStruct200a6a0_Initialized_result_MapScriptCmd_jump_if_eStruct200a6a0_initialized call_Is_eStruct200a6a0_Initialized_MapScriptCmd_jump_if_eStruct200a6a0_initialized(void) {
    GUEST_CALL(Is_eStruct200a6a0_Initialized);
    return (call_Is_eStruct200a6a0_Initialized_result_MapScriptCmd_jump_if_eStruct200a6a0_initialized){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* MapScriptCmd_jump_if_eStruct200a6a0_initialized: 08035D34-08035D4E THUMB, bn6f map_script_cutscene.s:878
 *
 * Reads a script word, then checks whether the eStruct200a6a0 is initialized.
 * If it is, the script continues at the word's target (r4).
 * If it is not, the script skips 5 bytes past the word (r7 + 5).
 *
 * The original's final flags come from the ADDS on the chosen path
 * (add r7, #5 or mov r7, r4). The adapter reproduces them with SET_FLAGS_ADD
 * on the operands returned here, then sets N and Z from r0 = 1. */
typedef struct {
    u32 script_ptr;   /* new r7 */
    u32 flag_lhs;     /* first operand of the flag-setting add */
    u32 flag_rhs;     /* second operand of the flag-setting add */
} MapScriptJumpResult_MapScriptCmd_jump_if_eStruct200a6a0_initialized;

static MapScriptJumpResult_MapScriptCmd_jump_if_eStruct200a6a0_initialized map_script_jump_if_struct_initialized(u32 script_ptr) {
    call_ReadMapScriptWord_result_MapScriptCmd_jump_if_eStruct200a6a0_initialized read = call_ReadMapScriptWord_MapScriptCmd_jump_if_eStruct200a6a0_initialized(1, script_ptr);
    call_Is_eStruct200a6a0_Initialized_result_MapScriptCmd_jump_if_eStruct200a6a0_initialized init = call_Is_eStruct200a6a0_Initialized_MapScriptCmd_jump_if_eStruct200a6a0_initialized();
    MapScriptJumpResult_MapScriptCmd_jump_if_eStruct200a6a0_initialized out;

    if (!init.z) {
        /* Struct initialized: continue at the target address (r4 + 0). */
        out.script_ptr = read.r4;
        out.flag_lhs = read.r4;
        out.flag_rhs = 0;
    } else {
        /* Not initialized: skip this command (r7 + 5). */
        out.script_ptr = read.r7 + 5;
        out.flag_lhs = read.r7;
        out.flag_rhs = 5;
    }
    return out;
}

/* MapScriptCmd_jump_if_eStruct200a6a0_initialized(r7 = script ptr) -> r7, r0 = 1 */
Next MapScriptCmd_jump_if_eStruct200a6a0_initialized(void) {
    MapScriptJumpResult_MapScriptCmd_jump_if_eStruct200a6a0_initialized jump = map_script_jump_if_struct_initialized(R7);
    R7 = jump.script_ptr;
    R0 = 1;
    SET_FLAGS_ADD(jump.flag_lhs, jump.flag_rhs);  /* C and V from the add */
    SET_FLAGS_NZ(R0);                             /* N and Z from mov r0, #1 */
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_jump_if_in_pet_menu ── */
/* Byte size of this map script command, skipped when the PET menu is closed. */
enum { PET_MENU_JUMP_CMD_BYTES = 5 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
MapScriptWord map_script_word_at(u32 offset, u32 script);
typedef struct { u32 target; u32 next_cursor; } call_ReadMapScriptWord_result_MapScriptCmd_jump_if_in_pet_menu;
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline call_ReadMapScriptWord_result_MapScriptCmd_jump_if_in_pet_menu call_ReadMapScriptWord_MapScriptCmd_jump_if_in_pet_menu(u32 offset, u32 script) {
    MapScriptWord result = map_script_word_at(offset, script);
    return (call_ReadMapScriptWord_result_MapScriptCmd_jump_if_in_pet_menu){ result.word, script };
}

PetMenuFlagTest test_pet_menu_flag(u32 mask);
typedef struct { u32 menu_status; bool zero; } call_TestPETMenuDataFlag_result_MapScriptCmd_jump_if_in_pet_menu;
/* generated wrapper: TestPETMenuDataFlag calls its typed function test_pet_menu_flag directly (C values, no guest registers) */
static inline call_TestPETMenuDataFlag_result_MapScriptCmd_jump_if_in_pet_menu call_TestPETMenuDataFlag_MapScriptCmd_jump_if_in_pet_menu(u32 mask) {
    PetMenuFlagTest result = test_pet_menu_flag(mask);
    return (call_TestPETMenuDataFlag_result_MapScriptCmd_jump_if_in_pet_menu){ result.base, result.result == 0 };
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
    call_ReadMapScriptWord_result_MapScriptCmd_jump_if_in_pet_menu word = call_ReadMapScriptWord_MapScriptCmd_jump_if_in_pet_menu(1, script_ptr);
    call_TestPETMenuDataFlag_result_MapScriptCmd_jump_if_in_pet_menu pet = call_TestPETMenuDataFlag_MapScriptCmd_jump_if_in_pet_menu(1);

    MapScriptJumpResult result;
    result.pet_status = pet.menu_status;
    if (!pet.zero)                                    /* PET menu open: Z clear */
        result.script_ptr = word.target;              /* jump to the target */
    else
        result.script_ptr = word.next_cursor + PET_MENU_JUMP_CMD_BYTES;  /* skip past this command */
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 value; u8 *cursor; } call_ReadMapScriptByte_result_MapScriptCutsceneCmd_set_screen_fade;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_set_screen_fade call_ReadMapScriptByte_MapScriptCutsceneCmd_set_screen_fade(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_set_screen_fade){ result, base };
}

typedef struct { u32 speedAfter, scratchA, scratchB, varsAfter; } call_SetScreenFade_result;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result call_SetScreenFade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result){ R1, R2, R3, R5 };
}

/* Map script command: start a screen fade.
 * The first argument byte is either an index into the script variables (the
 * fade id and speed are then the bytes at index and index+1), or 0xFF, in
 * which case both are read as literals. Advances the script cursor. */
#define SCREEN_FADE_IMMEDIATE 0xFF

enum {
    SCREEN_FADE_ARG_VAR_INDEX = 1,  /* script offset of the variable index */
    SCREEN_FADE_ARG_FADE_ID = 2,    /* script offset of the literal fade id */
    SCREEN_FADE_ARG_SPEED = 3,      /* script offset of the literal fade speed */
    SCREEN_FADE_CMD_SIZE = 4        /* bytes the cursor advances past */
};

typedef struct {
    u32 lastByte;  /* final variable index, or the literal speed */
    u32 cursor;    /* script cursor after the command */
} ScreenFadeCmdResult;

static ScreenFadeCmdResult run_screen_fade_cmd(const u8 *scriptVars, u32 cursor) {
    ScreenFadeCmdResult out;
    u32 fadeId, fadeSpeed, lastByte;

    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_set_screen_fade selector =
        call_ReadMapScriptByte_MapScriptCutsceneCmd_set_screen_fade(SCREEN_FADE_ARG_VAR_INDEX, G(u8, cursor));
    lastByte = selector.value;
    cursor = (u32)(uintptr_t)selector.cursor;

    if (lastByte != SCREEN_FADE_IMMEDIATE) {
        /* Fade id and speed come from two consecutive script variables. */
        fadeId = scriptVars[lastByte];
        lastByte++;
        fadeSpeed = scriptVars[lastByte];
    } else {
        /* Fade id and speed follow as literal bytes. */
        call_ReadMapScriptByte_result_MapScriptCutsceneCmd_set_screen_fade idRead =
            call_ReadMapScriptByte_MapScriptCutsceneCmd_set_screen_fade(SCREEN_FADE_ARG_FADE_ID, G(u8, cursor));
        fadeId = idRead.value;
        cursor = (u32)(uintptr_t)idRead.cursor;

        call_ReadMapScriptByte_result_MapScriptCutsceneCmd_set_screen_fade speedRead =
            call_ReadMapScriptByte_MapScriptCutsceneCmd_set_screen_fade(SCREEN_FADE_ARG_SPEED, G(u8, cursor));
        fadeSpeed = speedRead.value;
        cursor = (u32)(uintptr_t)speedRead.cursor;
        lastByte = fadeSpeed;  /* the last literal read is left as the result */
    }

    call_SetScreenFade(fadeId, fadeSpeed);
    cursor += SCREEN_FADE_CMD_SIZE;

    out.lastByte = lastByte;
    out.cursor = cursor;
    return out;
}

/* MapScriptCutsceneCmd_set_screen_fade: 08035D6A-08035D98 THUMB */
Next MapScriptCutsceneCmd_set_screen_fade(void) {
    ScreenFadeCmdResult cmd = run_screen_fade_cmd(G(u8, R5), R7);
    R4 = cmd.lastByte;
    R7 = cmd.cursor;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_set_enter_map_screen_fade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 result; u8 *base; } call_ReadMapScriptByte_result_MapScriptCutsceneCmd_set_enter_map_screen_fade;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_set_enter_map_screen_fade call_ReadMapScriptByte_MapScriptCutsceneCmd_set_enter_map_screen_fade(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_set_enter_map_screen_fade){ result, base };
}

/* MapScriptCutsceneCmd_set_enter_map_screen_fade: 08035D98-08035DB4 THUMB, bn6f map_script_cutscene.s:928
 * Reads two script bytes and stores them as the enter-map fade parameters in the game state.
 * Advances the script cursor past the three bytes of the command. */

typedef struct {
    u32 game_state;  /* r1: game state pointer, unchanged by the callees */
    u32 last_byte;   /* r4: second script byte read */
    u32 cursor;      /* r7: script cursor after the command */
} EnterMapFadeResult;

static EnterMapFadeResult set_enter_map_fade(u8 *cursor, Toolkit *toolkit) {
    EnterMapFadeResult result;
    GameState *game_state = toolkit->GameStatePtr;

    /* First parameter: script byte 1 */
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_set_enter_map_screen_fade first = call_ReadMapScriptByte_MapScriptCutsceneCmd_set_enter_map_screen_fade(1, cursor);
    game_state->EnterMapFadeParam1 = first.result;

    /* Second parameter: script byte 2, read from the cursor the first read left behind */
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_set_enter_map_screen_fade second = call_ReadMapScriptByte_MapScriptCutsceneCmd_set_enter_map_screen_fade(2, first.base);
    game_state->EnterMapFadeParam2 = second.result;

    /* The command consumes three bytes in total (the command byte plus two parameters) */
    result.game_state = (uintptr_t)game_state;
    result.last_byte = second.result;
    result.cursor = (u32)(uintptr_t)second.base + 3;
    return result;
}

/* MapScriptCutsceneCmd_set_enter_map_screen_fade(r7 = script cursor, r10 = toolkit) -> r1, r4, r7 */
Next MapScriptCutsceneCmd_set_enter_map_screen_fade(void) {
    EnterMapFadeResult result = set_enter_map_fade(G(u8, R7), G(Toolkit, R10));
    R1 = result.game_state;
    R4 = result.last_byte;
    R7 = result.cursor;
    SET_FLAGS_NZ(1);   /* mov r0, #1 sets N and Z from the constant 1 */
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_set_event_flag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 result; u8 *base; } call_ReadMapScriptByte_result_MapScriptCutsceneCmd_set_event_flag;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_set_event_flag call_ReadMapScriptByte_MapScriptCutsceneCmd_set_event_flag(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_set_event_flag){ result, base };
}

MapScriptHalfword read_map_script_halfword(const u8 *operand);
typedef struct { u32 halfword; u8 *value; } call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_set_event_flag;
/* generated wrapper: ReadMapScriptHalfword calls its typed function read_map_script_halfword directly (C values, no guest registers) */
static inline call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_set_event_flag call_ReadMapScriptHalfword_MapScriptCutsceneCmd_set_event_flag(u32 r6, u8 *r7) {
    MapScriptHalfword result = read_map_script_halfword(G(u8, (u32)(uintptr_t)r7 + r6));
    return (call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_set_event_flag){ result.halfword, r7 };
}

typedef struct { u32 r1, r3; } call_SetEventFlag_result;
/* register form: generated wrapper: SetEventFlag has no typed C interface yet */
static inline call_SetEventFlag_result call_SetEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetEventFlag);
    return (call_SetEventFlag_result){ R1, R3 };
}

/* MapScriptCutsceneCmd_set_event_flag: 08035DB4-08035DD6 THUMB, bn6f map_script_cutscene.s:952
 *
 * Map-script command that sets one event flag. The flag id is either a byte
 * index into a halfword table at script_base, or (when the byte is 0xFF) an
 * immediate halfword in the script stream. Advances the script position by 4.
 */
#define MAP_SCRIPT_IMMEDIATE_FLAG_MARKER 0xFF

typedef struct {
    u32 flag_id;           /* event flag that was set */
    u32 next_script_pos;   /* script position after this command */
} CutsceneFlagCmdResult;

static CutsceneFlagCmdResult set_event_flag_cmd(u32 script_base, u8 *script_pos) {
    CutsceneFlagCmdResult result;
    u32 flag_id;
    u8 *pos;

    /* Byte operand (width selector 1) */
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_set_event_flag byte_op = call_ReadMapScriptByte_MapScriptCutsceneCmd_set_event_flag(1, script_pos);
    pos = byte_op.base;

    if (byte_op.result == MAP_SCRIPT_IMMEDIATE_FLAG_MARKER) {
        /* Immediate halfword operand (width selector 2) */
        call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_set_event_flag imm_op = call_ReadMapScriptHalfword_MapScriptCutsceneCmd_set_event_flag(2, pos);
        flag_id = imm_op.halfword;
        pos = imm_op.value;
    } else {
        /* Indexed lookup into the halfword table */
        flag_id = LD16(script_base + byte_op.result);
    }

    call_SetEventFlag(flag_id);

    result.flag_id = flag_id;
    result.next_script_pos = (u32)(uintptr_t)pos + 4;
    return result;
}

/* MapScriptCutsceneCmd_set_event_flag(r5 = script base, r7 = script position)
 *   -> r4 = flag id, r7 = next script position; nz from r0 = 1 */
Next MapScriptCutsceneCmd_set_event_flag(void) {
    CutsceneFlagCmdResult res = set_event_flag_cmd(R5, G(u8, R7));
    R4 = res.flag_id;
    R7 = res.next_script_pos;
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_clear_event_flag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 result; u8 *base; } call_ReadMapScriptByte_result_MapScriptCutsceneCmd_clear_event_flag;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_clear_event_flag call_ReadMapScriptByte_MapScriptCutsceneCmd_clear_event_flag(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_clear_event_flag){ result, base };
}

MapScriptHalfword read_map_script_halfword(const u8 *operand);
typedef struct { u32 halfword; u8 *value; } call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_clear_event_flag;
/* generated wrapper: ReadMapScriptHalfword calls its typed function read_map_script_halfword directly (C values, no guest registers) */
static inline call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_clear_event_flag call_ReadMapScriptHalfword_MapScriptCutsceneCmd_clear_event_flag(u32 r6, u8 *r7) {
    MapScriptHalfword result = read_map_script_halfword(G(u8, (u32)(uintptr_t)r7 + r6));
    return (call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_clear_event_flag){ result.halfword, r7 };
}

EventFlagByte story_flag_clear(u32 flag);
typedef struct { u32 mask; u32 address; } call_ClearEventFlag_result;
/* generated wrapper: ClearEventFlag calls its typed function story_flag_clear directly (C values, no guest registers) */
static inline call_ClearEventFlag_result call_ClearEventFlag(u32 flag) {
    EventFlagByte result = story_flag_clear(flag);
    return (call_ClearEventFlag_result){ result.mask, result.address };
}

/* MapScriptCutsceneCmd_clear_event_flag (08035DD6)
 * Script command: clear an event flag. The operand is a one-byte index into a
 * table at script_base, or, if that byte is 0xFF, an immediate halfword that
 * follows it. Advances the script pointer past the operand. */

#define SCRIPT_FLAG_IMMEDIATE 0xFF

typedef struct {
    u32 r1, r3;   /* results of ClearEventFlag */
    u32 r4;       /* flag bitfield that was cleared */
    u32 r7;       /* script pointer after the command */
} clear_flag_result;

static clear_flag_result cutscene_clear_event_flag(CutsceneState *script_base, u8 *script_ptr) {
    clear_flag_result out;
    u32 flag_bits;
    u32 operand;

    /* Read the one-byte operand (size 1). */
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_clear_event_flag byte_read = call_ReadMapScriptByte_MapScriptCutsceneCmd_clear_event_flag(1, script_ptr);
    operand = byte_read.result;
    script_ptr = byte_read.base;

    if (operand == SCRIPT_FLAG_IMMEDIATE) {
        /* Immediate form: the flag bitfield is a halfword in the script. */
        call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_clear_event_flag half_read = call_ReadMapScriptHalfword_MapScriptCutsceneCmd_clear_event_flag(2, script_ptr);
        flag_bits = half_read.halfword;
        script_ptr = half_read.value;
    } else {
        /* Table form: look up the bitfield at script_base + operand. */
        flag_bits = LD16((u32)(uintptr_t)script_base + operand);
    }

    call_ClearEventFlag_result cleared = call_ClearEventFlag(flag_bits);
    out.r1 = cleared.mask;
    out.r3 = cleared.address;
    out.r4 = flag_bits;
    out.r7 = (u32)(uintptr_t)script_ptr + 4;
    return out;
}

Next MapScriptCutsceneCmd_clear_event_flag(void) {
    clear_flag_result res = cutscene_clear_event_flag(G(CutsceneState, R5), G(u8, R7));
    R1 = res.r1;
    R3 = res.r3;
    R4 = res.r4;
    R7 = res.r7;
    SET_FLAGS_NZ(1);   /* original ends with MOV r0, #1 */
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_set_event_flag_range ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 value, script;
} call_ReadMapScriptByte_result_MapScriptCutsceneCmd_set_event_flag_range;

/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_set_event_flag_range call_ReadMapScriptByte_MapScriptCutsceneCmd_set_event_flag_range(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_set_event_flag_range){ R4, R7 };
}

typedef struct {
    u32 value, low_byte, script;
} call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_set_event_flag_range;

/* register form: generated wrapper: ReadMapScriptHalfword has no typed C interface yet */
static inline call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_set_event_flag_range call_ReadMapScriptHalfword_MapScriptCutsceneCmd_set_event_flag_range(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptHalfword);
    return (call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_set_event_flag_range){ R4, R6, R7 };
}

typedef struct {
    u32 flag_address, remaining_count, flag_mask, range_result, saved_value;
} call_SetEventFlagRange_result;

/* register form: generated wrapper: SetEventFlagRange has no typed C interface yet */
static inline call_SetEventFlagRange_result call_SetEventFlagRange(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(SetEventFlagRange);
    return (call_SetEventFlagRange_result){ R1, R2, R3, R4, R5 };
}

enum {
    FLAG_RANGE_COUNT_OFFSET = 1,
    FLAG_RANGE_START_OFFSET = 2,
    FLAG_RANGE_COMMAND_SIZE = 4
};

/* Set consecutive event flags and advance to the next cutscene command. */
static u32 cutscene_set_event_flag_range_cmd(u32 script, u32 *range_result) {
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_set_event_flag_range count =
        call_ReadMapScriptByte_MapScriptCutsceneCmd_set_event_flag_range(
            FLAG_RANGE_COUNT_OFFSET, script);
    call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_set_event_flag_range first_flag =
        call_ReadMapScriptHalfword_MapScriptCutsceneCmd_set_event_flag_range(
            FLAG_RANGE_START_OFFSET, count.script);

    *range_result = call_SetEventFlagRange(first_flag.value, count.value).range_result;
    return first_flag.script + FLAG_RANGE_COMMAND_SIZE;
}

Next MapScriptCutsceneCmd_set_event_flag_range(void) {
    u32 range_result;
    R7 = cutscene_set_event_flag_range_cmd(R7, &range_result);
    R4 = range_result;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_clear_event_flag_range ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 count, cursor;
} call_ReadMapScriptByte_result_MapScriptCutsceneCmd_clear_event_flag_range;

/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_clear_event_flag_range call_ReadMapScriptByte_MapScriptCutsceneCmd_clear_event_flag_range(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_clear_event_flag_range){ R4, R7 };
}

typedef struct {
    u32 firstFlag, lowByte, cursor;
} call_ReadMapScriptHalfword_result;

/* register form: generated wrapper: ReadMapScriptHalfword has no typed C interface yet */
static inline call_ReadMapScriptHalfword_result call_ReadMapScriptHalfword(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptHalfword);
    return (call_ReadMapScriptHalfword_result){ R4, R6, R7 };
}

typedef struct {
    u32 flagAddress, remainingCount, flagMask, flagValue, savedValue;
} call_ClearEventFlagRange_result;

/* register form: generated wrapper: ClearEventFlagRange has no typed C interface yet */
static inline call_ClearEventFlagRange_result call_ClearEventFlagRange(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(ClearEventFlagRange);
    return (call_ClearEventFlagRange_result){ R1, R2, R3, R4, R5 };
}

enum {
    CLEAR_FLAG_RANGE_COUNT_OFFSET = 1,
    CLEAR_FLAG_RANGE_FIRST_FLAG_OFFSET = 2,
    CLEAR_FLAG_RANGE_COMMAND_SIZE = 4
};

/* Clear consecutive event flags and advance to the next script command. */
static u32 clear_event_flag_range(u32 cursor, u32 *flagValue) {
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_clear_event_flag_range count =
        call_ReadMapScriptByte_MapScriptCutsceneCmd_clear_event_flag_range(
            CLEAR_FLAG_RANGE_COUNT_OFFSET, cursor);
    call_ReadMapScriptHalfword_result start =
        call_ReadMapScriptHalfword(CLEAR_FLAG_RANGE_FIRST_FLAG_OFFSET, count.cursor);

    call_ClearEventFlagRange_result cleared =
        call_ClearEventFlagRange(start.firstFlag, count.count);

    *flagValue = cleared.flagValue;
    return start.cursor + CLEAR_FLAG_RANGE_COMMAND_SIZE;
}

Next MapScriptCutsceneCmd_clear_event_flag_range(void) {
    u32 flagValue;
    R7 = clear_event_flag_range(R7, &flagValue);
    R4 = flagValue;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_set_event_flag_list ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r6, r7; } call_ReadMapScriptWord_result_MapScriptCutsceneCmd_set_event_flag_list;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_MapScriptCutsceneCmd_set_event_flag_list call_ReadMapScriptWord_MapScriptCutsceneCmd_set_event_flag_list(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_MapScriptCutsceneCmd_set_event_flag_list){ R4, R6, R7 };
}

typedef struct { u32 r3; } call_SetEventFlag_result_MapScriptCutsceneCmd_set_event_flag_list;
/* register form: generated wrapper: SetEventFlag has no typed C interface yet */
static inline call_SetEventFlag_result_MapScriptCutsceneCmd_set_event_flag_list call_SetEventFlag_MapScriptCutsceneCmd_set_event_flag_list(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetEventFlag);
    return (call_SetEventFlag_result_MapScriptCutsceneCmd_set_event_flag_list){ R3 };
}

/* MapScriptCutsceneCmd_set_event_flag_list: 08035E34-08035E54 THUMB, bn6f map_script_cutscene.s:1086
 * Reads a script word to get a list of event flag IDs, sets each flag until the
 * list terminator (a negative halfword), then skips the 5-byte command in the script. */

typedef struct {
    u32 list_end;      /* list position at the terminator (r4 after the loop) */
    u32 cursor_before; /* script cursor as ReadMapScriptWord returned it */
    u32 cursor_after;  /* script cursor past this 5-byte command */
} MapScriptFlagListResult;

static MapScriptFlagListResult set_event_flag_list(u32 script_cursor) {
    call_ReadMapScriptWord_result_MapScriptCutsceneCmd_set_event_flag_list read = call_ReadMapScriptWord_MapScriptCutsceneCmd_set_event_flag_list(1, script_cursor);
    u32 list_pos = read.r4;

    /* Set each flag in the list; a negative halfword ends the list. */
    for (;;) {
        s32 flag_id = LDS16(list_pos);
        if (flag_id < 0)
            break;
        call_SetEventFlag_MapScriptCutsceneCmd_set_event_flag_list((u32)flag_id);
        list_pos += 2;
    }

    MapScriptFlagListResult result;
    result.list_end = list_pos;
    result.cursor_before = read.r7;
    result.cursor_after = read.r7 + 5;
    return result;
}

/* MapScriptCutsceneCmd_set_event_flag_list(r7 = script cursor) -> r0 = 1, r1 = 0, r4, r7; flags */
Next MapScriptCutsceneCmd_set_event_flag_list(void) {
    MapScriptFlagListResult out = set_event_flag_list(R7);
    R4 = out.list_end;
    R7 = out.cursor_after;
    R0 = 1;
    R1 = 0;                                 /* r1 is zeroed before every halfword read */
    SET_FLAGS_ADD(out.cursor_before, 5);    /* C and V come from the final ADDS r7, #5 */
    SET_FLAGS_NZ(1);                        /* MOVS r0, #1 gives N = 0, Z = 0 */
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_clear_event_flag_list ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r6, r7; } call_ReadMapScriptWord_result_MapScriptCutsceneCmd_clear_event_flag_list;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_MapScriptCutsceneCmd_clear_event_flag_list call_ReadMapScriptWord_MapScriptCutsceneCmd_clear_event_flag_list(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_MapScriptCutsceneCmd_clear_event_flag_list){ R4, R6, R7 };
}

typedef struct { u32 r3; } call_ClearEventFlag_result_MapScriptCutsceneCmd_clear_event_flag_list;
/* register form: generated wrapper: ClearEventFlag has no typed C interface yet */
static inline call_ClearEventFlag_result_MapScriptCutsceneCmd_clear_event_flag_list call_ClearEventFlag_MapScriptCutsceneCmd_clear_event_flag_list(u32 r0) {
    R0 = r0;
    GUEST_CALL(ClearEventFlag);
    return (call_ClearEventFlag_result_MapScriptCutsceneCmd_clear_event_flag_list){ R3 };
}

/* Result of the flag-clearing loop: the list terminator's address, the
 * script cursor before the command length is added, and the offset register. */
typedef struct {
    u32 script_end;  /* r4: address of the negative terminator halfword */
    u32 cursor;      /* r7 as returned by ReadMapScriptWord */
    u32 offset;      /* r1: halfword offset, always 0 when the loop exits */
} FlagListResult;

/* Read a script word that holds a list of event flags, clear each flag
 * in the list, and stop at the first negative halfword. */
static FlagListResult clear_event_flag_list(u32 cursor) {
    call_ReadMapScriptWord_result_MapScriptCutsceneCmd_clear_event_flag_list read = call_ReadMapScriptWord_MapScriptCutsceneCmd_clear_event_flag_list(1, cursor);
    u32 entry = read.r4;
    s32 flag;

    for (;;) {
        flag = LDS16(entry);
        if (flag < 0)
            break;
        call_ClearEventFlag_MapScriptCutsceneCmd_clear_event_flag_list((u32)flag);
        entry += 2;
    }

    FlagListResult result;
    result.script_end = entry;
    result.cursor = read.r7;
    result.offset = 0;
    return result;
}

/* MapScriptCutsceneCmd_clear_event_flag_list (0x08035E54):
 * r7 = cursor in; r0 = 1 out; r7 advanced by 5; flags from the ADD, then N/Z from r0. */
Next MapScriptCutsceneCmd_clear_event_flag_list(void) {
    FlagListResult res = clear_event_flag_list(R7);
    R4 = res.script_end;
    R1 = res.offset;
    SET_FLAGS_ADD(res.cursor, 5);
    R7 = res.cursor + 5;
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_call_native_function ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r6, r7; bool z, n; } call_ReadMapScriptWord_result_MapScriptCmd_call_native_function;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_MapScriptCmd_call_native_function call_ReadMapScriptWord_MapScriptCmd_call_native_function(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_MapScriptCmd_call_native_function){ R4, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: the native function can change the map script cursor in r7. */
static u32 call_map_script_native(u32 address, u32 argument) {
    R0 = argument;
    GUEST_CALL_ADDR(address);
    return R7;
}

static u32 run_map_script_native(u32 script) {
    call_ReadMapScriptWord_result_MapScriptCmd_call_native_function argument = call_ReadMapScriptWord_MapScriptCmd_call_native_function(5, script);
    call_ReadMapScriptWord_result_MapScriptCmd_call_native_function function = call_ReadMapScriptWord_MapScriptCmd_call_native_function(1, argument.r7);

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
typedef struct { u32 word; u32 cursor; } call_ReadMapScriptWord_result_MapScriptCmd_start_cutscene;
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline call_ReadMapScriptWord_result_MapScriptCmd_start_cutscene call_ReadMapScriptWord_MapScriptCmd_start_cutscene(u32 offset, u32 script) {
    MapScriptWord result = map_script_word_at(offset, script);
    return (call_ReadMapScriptWord_result_MapScriptCmd_start_cutscene){ result.word, script };
}

/* Fields are in register order after StartCutscene returns; names follow the callee summary. */
u32 start_cutscene_StartCutscene(Toolkit *toolkit, u32 script, u32 param);
/* generated wrapper: StartCutscene calls its typed function start_cutscene_StartCutscene directly (C values, no guest registers) */
static inline void call_StartCutscene(u32 script, u32 param) {
    start_cutscene_StartCutscene(&eToolkit, script, param);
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
    SET_FLAGS_NZ(1);    /* the original ends with MOVS r0, #1 */
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_write_byte ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
MapScriptWord map_script_word_at(u32 offset, u32 script);
typedef struct { u32 word; u32 script; } call_ReadMapScriptWord_result_MapScriptCutsceneCmd_write_byte;
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline call_ReadMapScriptWord_result_MapScriptCutsceneCmd_write_byte call_ReadMapScriptWord_MapScriptCutsceneCmd_write_byte(u32 offset, u32 script) {
    MapScriptWord result = map_script_word_at(offset, script);
    return (call_ReadMapScriptWord_result_MapScriptCutsceneCmd_write_byte){ result.word, script };
}

u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 result; u32 base; } call_ReadMapScriptByte_result_MapScriptCutsceneCmd_write_byte;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_write_byte call_ReadMapScriptByte_MapScriptCutsceneCmd_write_byte(u32 offset, u32 base) {
    u32 result = read_map_script_byte((u8 *)(uintptr_t)base, offset);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_write_byte){ result, base };
}

/* Cutscene script command layout: [0] opcode, [1..4] destination address, [5] byte value. */
enum {
    WRITE_BYTE_DEST_OFFSET = 1,
    WRITE_BYTE_VALUE_OFFSET = 5,
    WRITE_BYTE_CMD_SIZE = 6
};

typedef struct {
    u32 status; /* 1, the command handler's return value */
    u32 value;  /* the byte that was written */
    u32 cursor; /* script position after this command */
} WriteByteResult;

/* Cutscene command: write an immediate byte from the script to an address given in the script. */
static WriteByteResult map_script_write_byte(u32 cursor) {
    call_ReadMapScriptWord_result_MapScriptCutsceneCmd_write_byte dest = call_ReadMapScriptWord_MapScriptCutsceneCmd_write_byte(WRITE_BYTE_DEST_OFFSET, cursor);
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_write_byte byte = call_ReadMapScriptByte_MapScriptCutsceneCmd_write_byte(WRITE_BYTE_VALUE_OFFSET, dest.script);
    WriteByteResult result;

    ST8(dest.word, byte.result);

    result.status = 1;
    result.value = byte.result;
    result.cursor = byte.base + WRITE_BYTE_CMD_SIZE;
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
typedef struct { u16 *word; u32 script; } call_ReadMapScriptWord_result_MapScriptCutsceneCmd_write_hword;
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline call_ReadMapScriptWord_result_MapScriptCutsceneCmd_write_hword call_ReadMapScriptWord_MapScriptCutsceneCmd_write_hword(u32 offset, u32 script) {
    MapScriptWord result = map_script_word_at(offset, script);
    return (call_ReadMapScriptWord_result_MapScriptCutsceneCmd_write_hword){ G(u16, result.word), script };
}

MapScriptHalfword read_map_script_halfword(const u8 *operand);
typedef struct { u32 halfword; u32 low_byte; u32 value; } call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_write_hword;
/* generated wrapper: ReadMapScriptHalfword calls its typed function read_map_script_halfword directly (C values, no guest registers) */
static inline call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_write_hword call_ReadMapScriptHalfword_MapScriptCutsceneCmd_write_hword(u32 r6, u32 r7) {
    MapScriptHalfword result = read_map_script_halfword(G(u8, r7 + r6));
    return (call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_write_hword){ result.halfword, result.low_byte, r7 };
}

/* MapScriptCutsceneCmd_write_hword: 08035EC2-08035EDA THUMB, bn6f map_script_cutscene.s:1204
 * Cutscene command: read a word (the destination address) and a halfword (the value)
 * from the script, store the halfword at the address, and advance the script cursor by 7.
 *
 * Flags: the final MOVS r0,#1 sets N and Z, but C and V still come from the
 * earlier ADDS r7,#7, so the adapter sets those from the add first. */

typedef struct {
    u32 value;        /* halfword read from the script (r4) */
    u32 r6;           /* r6 left by the halfword read */
    u32 r7_before;    /* script cursor before the +7 (the ADDS input) */
    u32 r7;           /* script cursor after the +7 */
} MapScriptWriteHwordResult;

static MapScriptWriteHwordResult write_hword_cutscene_cmd(u32 script_cursor) {
    /* Read the destination address word from the script. */
    call_ReadMapScriptWord_result_MapScriptCutsceneCmd_write_hword word = call_ReadMapScriptWord_MapScriptCutsceneCmd_write_hword(1, script_cursor);
    u16 *dest_addr = word.word;

    /* Read the halfword value that follows it. */
    call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_write_hword half = call_ReadMapScriptHalfword_MapScriptCutsceneCmd_write_hword(5, word.script);

    /* Store the halfword at the destination address. */
    ST16((u32)(uintptr_t)dest_addr, half.halfword);

    /* Advance past the 7 bytes consumed by this command. */
    MapScriptWriteHwordResult result;
    result.value = half.halfword;
    result.r6 = half.low_byte;
    result.r7_before = half.value;
    result.r7 = half.value + 7;
    return result;
}

/* MapScriptCutsceneCmd_write_hword(r7 = script cursor, lr) -> nz c v r0 r4 r6 r7 lr */
Next MapScriptCutsceneCmd_write_hword(void) {
    MapScriptWriteHwordResult w = write_hword_cutscene_cmd(R7);
    R4 = w.value;
    R6 = w.r6;
    R7 = w.r7;
    R0 = 1;
    SET_FLAGS_ADD(w.r7_before, 7);   /* C and V from ADDS r7, #7 */
    SET_FLAGS_NZ(R0);                /* N and Z from MOVS r0, #1 */
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_write_word ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
MapScriptWord map_script_word_at(u32 offset, u32 script);
typedef struct { u32 *word; u32 script; } call_ReadMapScriptWord_result_MapScriptCutsceneCmd_write_word;
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline call_ReadMapScriptWord_result_MapScriptCutsceneCmd_write_word call_ReadMapScriptWord_MapScriptCutsceneCmd_write_word(u32 offset, u32 script) {
    MapScriptWord result = map_script_word_at(offset, script);
    return (call_ReadMapScriptWord_result_MapScriptCutsceneCmd_write_word){ G(u32, result.word), script };
}

/* MapScriptCutsceneCmd_write_word: 08035EDA-08035EF2 (THUMB)
 * Reads two script words: the first is the destination address, the second
 * is the value. Stores the value at that address and advances the script
 * cursor by 9 bytes. Returns the new cursor. */
static u32 write_cutscene_word(u32 script_cursor) {
    call_ReadMapScriptWord_result_MapScriptCutsceneCmd_write_word dest = call_ReadMapScriptWord_MapScriptCutsceneCmd_write_word(1, script_cursor);
    call_ReadMapScriptWord_result_MapScriptCutsceneCmd_write_word value = call_ReadMapScriptWord_MapScriptCutsceneCmd_write_word(5, dest.script);
    ST32((u32)(uintptr_t)dest.word, (u32)(uintptr_t)value.word);
    return value.script + 9;
}

/* Thin entry point: r7 = script cursor in, r7 = advanced cursor out.
 * r0 is set to 1 by the original, so the flags are set from 1. */
Next MapScriptCutsceneCmd_write_word(void) {
    R7 = write_cutscene_word(R7);
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_write_gamestate_byte ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 value; u8 *script_ptr; } call_ReadMapScriptByte_result_MapScriptCutsceneCmd_write_gamestate_byte;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_write_gamestate_byte call_ReadMapScriptByte_MapScriptCutsceneCmd_write_gamestate_byte(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_write_gamestate_byte){ result, base };
}

/* MapScriptCutsceneCmd_write_gamestate_byte: 08035EF2-08035F0E THUMB, bn6f map_script_cutscene.s:1208
 * Reads two script bytes. The first gives an offset into the game state, and the
 * second is stored as one byte at that offset. Advances the script pointer by 3.
 * Returns the final script pointer and the second byte (the stored value). Flags from 1. */

enum {
    SCRIPT_ARG_STATE_OFFSET = 1,            /* position of the offset byte in the command */
    SCRIPT_ARG_VALUE = 2,                   /* position of the value byte in the command */
    WRITE_GAMESTATE_BYTE_CMD_SIZE = 3       /* command byte + offset byte + value byte */
};

typedef struct {
    u32 value;        /* second script byte (stored value) */
    u32 script_ptr;   /* script pointer after the command */
} GamestateWriteResult;

static GamestateWriteResult write_gamestate_byte(u8 *script_ptr) {
    /* Read the game state pointer before any script reads run, as the original does. */
    u8 *game_state = (u8 *)eToolkit.GameStatePtr;

    /* First script byte: offset into the game state. */
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_write_gamestate_byte offset_read = call_ReadMapScriptByte_MapScriptCutsceneCmd_write_gamestate_byte(SCRIPT_ARG_STATE_OFFSET, script_ptr);

    /* Second script byte: value to write. */
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_write_gamestate_byte value_read = call_ReadMapScriptByte_MapScriptCutsceneCmd_write_gamestate_byte(SCRIPT_ARG_VALUE, offset_read.script_ptr);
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
typedef struct { u32 result; u8 *base; } call_ReadMapScriptByte_result_MapScriptCutsceneCmd_write_eStruct2001c04_byte;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_write_eStruct2001c04_byte call_ReadMapScriptByte_MapScriptCutsceneCmd_write_eStruct2001c04_byte(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_write_eStruct2001c04_byte){ result, base };
}

/* Reads a script byte (offset 1) to get a byte offset, then reads a second
 * script byte (offset 2) and stores it through the toolkit's S2001c04 pointer
 * at that offset. Returns the script position advanced past the three bytes. */
static u32 write_eStruct2001c04_byte(u8 *script_pos, Toolkit *toolkit) {
    S2001c04 *base = toolkit->S2001c04_Ptr;

    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_write_eStruct2001c04_byte offset_read = call_ReadMapScriptByte_MapScriptCutsceneCmd_write_eStruct2001c04_byte(1, script_pos);
    u8 *target = G(u8, (uintptr_t)base + offset_read.result);

    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_write_eStruct2001c04_byte value_read = call_ReadMapScriptByte_MapScriptCutsceneCmd_write_eStruct2001c04_byte(2, offset_read.base);
    ST8((u32)(uintptr_t)target, value_read.result);

    return (u32)(uintptr_t)value_read.base + 3;
}

/* MapScriptCutsceneCmd_write_eStruct2001c04_byte: r7 = script position, r10 = toolkit.
 * Outputs r7 = advanced position; flags come from the final MOVS r0, #1 (N=0, Z=0). */
Next MapScriptCutsceneCmd_write_eStruct2001c04_byte(void) {
    R7 = write_eStruct2001c04_byte(G(u8, R7), G(Toolkit, R10));
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_load_gfx_anim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 word, offset, script;
} call_ReadMapScriptWord_result_MapScriptCutsceneCmd_load_gfx_anim;

/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_MapScriptCutsceneCmd_load_gfx_anim call_ReadMapScriptWord_MapScriptCutsceneCmd_load_gfx_anim(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_MapScriptCutsceneCmd_load_gfx_anim){ R4, R6, R7 };
}

typedef struct {
    u32 unused1, unused2, unused3, unused4, unused5, unused6;
    u32 script;
    u32 unused8, unused9, toolkit, unused11, unused12;
} call_LoadGFXAnim_result;

/* register form: generated wrapper: LoadGFXAnim has no typed C interface yet */
static inline call_LoadGFXAnim_result call_LoadGFXAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnim);
    return (call_LoadGFXAnim_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

enum {
    LOAD_GFX_ANIM_CMD_SIZE = 5
};

typedef struct {
    u32 script;
    u32 result;
} GfxAnimCmdResult;

static GfxAnimCmdResult load_gfx_anim_cmd(u32 script) {
    /* Read the animation script pointer following the opcode. */
    call_ReadMapScriptWord_result_MapScriptCutsceneCmd_load_gfx_anim operand =
        call_ReadMapScriptWord_MapScriptCutsceneCmd_load_gfx_anim(1, script);
    call_LoadGFXAnim_result anim = call_LoadGFXAnim(operand.word);

    /* Advance past the opcode and its four-byte operand. */
    return (GfxAnimCmdResult){ anim.script + LOAD_GFX_ANIM_CMD_SIZE, 1 };
}

Next MapScriptCutsceneCmd_load_gfx_anim(void) {
    GfxAnimCmdResult cmd = load_gfx_anim_cmd(R7);
    R7 = cmd.script;
    R0 = cmd.result;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_load_gfx_anims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 word;
    u32 nextOffset;
    u32 scriptCursor;
} call_ReadMapScriptWord_result_MapScriptCutsceneCmd_load_gfx_anims;

/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_MapScriptCutsceneCmd_load_gfx_anims call_ReadMapScriptWord_MapScriptCutsceneCmd_load_gfx_anims(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_MapScriptCutsceneCmd_load_gfx_anims){ R4, R6, R7 };
}

typedef struct {
    u32 unusedA, unusedB, unusedC, unusedD, unusedE, unusedF;
    u32 scriptCursor;
    u32 unusedG, unusedH;
    u32 toolkit;
    u32 unusedI, unusedJ;
} call_LoadGFXAnims_result;

/* register form: generated wrapper: LoadGFXAnims has no typed C interface yet */
static inline call_LoadGFXAnims_result call_LoadGFXAnims(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnims);
    return (call_LoadGFXAnims_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

enum { LOAD_GFX_ANIMS_CMD_SIZE = 5 };

/* Load the animation bank following the opcode and advance to the next command. */
static u32 cutscene_load_gfx_anims_step(u32 scriptCursor) {
    u32 animBank = call_ReadMapScriptWord_MapScriptCutsceneCmd_load_gfx_anims(1, scriptCursor).word;
    call_LoadGFXAnims_result loaded = call_LoadGFXAnims(animBank);
    return loaded.scriptCursor + LOAD_GFX_ANIMS_CMD_SIZE;
}

/* Thin adapter: r7 = script cursor in, r7 = advanced cursor out, r0 = 1 (flags NZ from r0). */
Next MapScriptCutsceneCmd_load_gfx_anims(void) {
    R7 = cutscene_load_gfx_anims_step(R7);
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_load_map_gfx_anims_bg_anim ── */
/* Note: LoadGFXAnimsForMapGroup and LoadBGAnimForMapGroup have no typed C interface yet, so
 * their calls still go through the register-form wrappers below. The wrappers cannot be
 * removed without losing the guest registers the callees leave behind (the contract lists
 * them as outputs). Only the value the adapter needs is returned through a typed result. */

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 unk_1, unk_2, unk_4, unk_5, unk_7, unk_8, unk_9, unk_10, unk_11, unk_12; } call_LoadGFXAnimsForMapGroup_result;
/* register form: generated wrapper: LoadGFXAnimsForMapGroup has no typed C interface yet */
static inline call_LoadGFXAnimsForMapGroup_result call_LoadGFXAnimsForMapGroup(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(LoadGFXAnimsForMapGroup);
    return (call_LoadGFXAnimsForMapGroup_result){ R1, R2, R4, R5, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 unk_1, unk_2, bg_anim_result, unk_4, unk_5, script_ptr, unk_8, unk_9, unk_10, unk_11, unk_12; } call_LoadBGAnimForMapGroup_result;
/* register form: generated wrapper: LoadBGAnimForMapGroup has no typed C interface yet */
static inline call_LoadBGAnimForMapGroup_result call_LoadBGAnimForMapGroup(void) {
    GUEST_CALL(LoadBGAnimForMapGroup);
    return (call_LoadBGAnimForMapGroup_result){ R1, R2, R3, R4, R5, R7, R8, R9, R10, R11, R12 };
}

/* Result of the cutscene command: the script cursor after the command, and the value
 * LoadBGAnimForMapGroup returned alongside it. */
typedef struct { u32 next_script_ptr; u32 bg_anim_result; } cutscene_cmd_result;

/* Cutscene command: load the current map's GFX animations and background animation.
 * The command has no arguments, so the script cursor only advances past the command byte. */
static cutscene_cmd_result load_map_gfx_anims_bg_anim(void) {
    GameState *game_state_addr = eToolkit.GameStatePtr;
    u8 map_group = game_state_addr->MapGroup;
    u8 map_number = game_state_addr->MapNumber;

    call_LoadGFXAnimsForMapGroup(map_group, map_number);
    call_LoadBGAnimForMapGroup_result bg = call_LoadBGAnimForMapGroup();

    return (cutscene_cmd_result){ bg.script_ptr + 1, bg.bg_anim_result };
}

/* MapScriptCutsceneCmd_load_map_gfx_anims_bg_anim(r7 = script pointer, r10 = toolkit) -> r7 */
Next MapScriptCutsceneCmd_load_map_gfx_anims_bg_anim(void) {
    cutscene_cmd_result cmd = load_map_gfx_anims_bg_anim();
    R7 = cmd.next_script_ptr;
    R3 = cmd.bg_anim_result;
    SET_FLAGS_NZ(1);    /* the command returns 1 in r0: continue the script */
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_terminate_one_or_all_gfx_anims ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 result; u32 base; } call_ReadMapScriptByte_result_MapScriptCutsceneCmd_terminate_one_or_all_gfx_anims;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_terminate_one_or_all_gfx_anims call_ReadMapScriptByte_MapScriptCutsceneCmd_terminate_one_or_all_gfx_anims(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_terminate_one_or_all_gfx_anims){ result, (u32)(uintptr_t)base };
}

typedef struct { u32 r1, r2, r4, r5, r6, r7; } call_TerminateGFXAnim_result;
/* register form: generated wrapper: TerminateGFXAnim has no typed C interface yet */
static inline call_TerminateGFXAnim_result call_TerminateGFXAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(TerminateGFXAnim);
    return (call_TerminateGFXAnim_result){ R1, R2, R4, R5, R6, R7 };
}

/* MapScriptCutsceneCmd_terminate_one_or_all_gfx_anims: 08035F6A-08035F98 THUMB
 * Reads a target byte from the map script. 0xFF terminates every GFX animation
 * slot; any other value terminates only that slot. Advances the script
 * position past the 2-byte command. */
typedef struct {
    u32 r4;   /* last animation index (or the one terminated) */
    u32 r7;   /* script position after the command */
} GfxAnimCmdResult_MapScriptCutsceneCmd_terminate_one_or_all_gfx_anims;

static GfxAnimCmdResult_MapScriptCutsceneCmd_terminate_one_or_all_gfx_anims terminate_gfx_anims_cmd(u8 *script_pos) {
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_terminate_one_or_all_gfx_anims read = call_ReadMapScriptByte_MapScriptCutsceneCmd_terminate_one_or_all_gfx_anims(1, script_pos);
    GfxAnimCmdResult_MapScriptCutsceneCmd_terminate_one_or_all_gfx_anims out;
    out.r4 = read.result;
    out.r7 = read.base;

    if (read.result == 0xFF) {
        /* Terminate every GFX animation slot, in order. */
        u32 slot = 0;
        do {
            /* register form: TerminateGFXAnim carries the caller's guest r4 through, so it must hold the slot index */
            R4 = slot;
            call_TerminateGFXAnim_result t = call_TerminateGFXAnim(slot);
            slot = t.r4 + 1;
            out.r7 = t.r7;
        } while ((s32)slot < NUM_GFX_ANIMS);
        out.r4 = slot;
    } else {
        /* Terminate just the one slot named by the script. */
        /* register form: TerminateGFXAnim carries the caller's guest r4 through, so it must hold the script byte */
        R4 = read.result;
        call_TerminateGFXAnim_result t = call_TerminateGFXAnim(read.result);
        out.r4 = t.r4;
        out.r7 = t.r7;
    }

    out.r7 += 2;   /* skip the command's 2 bytes */
    return out;
}

Next MapScriptCutsceneCmd_terminate_one_or_all_gfx_anims(void) {
    GfxAnimCmdResult_MapScriptCutsceneCmd_terminate_one_or_all_gfx_anims result = terminate_gfx_anims_cmd(G(u8, R7));
    R4 = result.r4;
    R7 = result.r7;
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_do_pet_effect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r7; } call_ReadMapScriptByte_result_MapScriptCutsceneCmd_do_pet_effect;
/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_do_pet_effect call_ReadMapScriptByte_MapScriptCutsceneCmd_do_pet_effect(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_do_pet_effect){ R4, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; } call_doPETEffect_8033fc0_result;
/* register form: generated wrapper: doPETEffect_8033fc0 has no typed C interface yet */
static inline call_doPETEffect_8033fc0_result call_doPETEffect_8033fc0(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(doPETEffect_8033fc0);
    return (call_doPETEffect_8033fc0_result){ R1, R2, R3, R4, R5, R6, R7, R10 };
}

/* MapScriptCutsceneCmd_do_pet_effect helper. The command's first script byte
 * is either an index into the script data or 0xFF, which means a literal
 * byte follows. Runs the PET effect with that parameter and returns the
 * script cursor after the command: the effect's cursor plus 3. */
static u32 map_script_pet_effect(u32 second_arg, CutsceneState *script_base, u32 cursor) {
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_do_pet_effect first = call_ReadMapScriptByte_MapScriptCutsceneCmd_do_pet_effect(1, cursor);
    u32 param;

    if (first.r4 != 0xFF) {
        param = LD8((u32)(uintptr_t)script_base + first.r4);
    } else {
        call_ReadMapScriptByte_result_MapScriptCutsceneCmd_do_pet_effect literal = call_ReadMapScriptByte_MapScriptCutsceneCmd_do_pet_effect(2, first.r7);
        param = literal.r4;
    }

    call_doPETEffect_8033fc0_result effect = call_doPETEffect_8033fc0(param, second_arg);
    return effect.r7 + 3;
}

/* MapScriptCutsceneCmd_do_pet_effect(r2 = second arg, r5 = script base, r7 = cursor)
 * -> r7 = new cursor, r0 = 1 (flags NZ from r0 = 1) */
Next MapScriptCutsceneCmd_do_pet_effect(void) {
    R7 = map_script_pet_effect(R2, G(CutsceneState, R5), R7);
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCmd_run_or_end_secondary_continuous_map_script ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 opcode; u32 scriptPos; } call_ReadMapScriptByte_result_MapScriptCmd_run_or_end_secondary_continuous_map_script;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCmd_run_or_end_secondary_continuous_map_script call_ReadMapScriptByte_MapScriptCmd_run_or_end_secondary_continuous_map_script(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_MapScriptCmd_run_or_end_secondary_continuous_map_script){ result, (u32)(uintptr_t)base };
}

MapScriptWord map_script_word_at(u32 offset, u32 script);
typedef struct { u32 scriptPtr; u32 scriptPos; } call_ReadMapScriptWord_result_MapScriptCmd_run_or_end_secondary_continuous_map_script;
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline call_ReadMapScriptWord_result_MapScriptCmd_run_or_end_secondary_continuous_map_script call_ReadMapScriptWord_MapScriptCmd_run_or_end_secondary_continuous_map_script(u32 offset, u32 script) {
    MapScriptWord result = map_script_word_at(offset, script);
    return (call_ReadMapScriptWord_result_MapScriptCmd_run_or_end_secondary_continuous_map_script){ result.word, script };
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
        call_ReadMapScriptByte_MapScriptCmd_run_or_end_secondary_continuous_map_script(SECONDARY_SCRIPT_OPCODE_OFFSET, scriptPos);

    /* command 1: end the secondary continuous script */
    if (cmd.opcode == 1) {
        mapScriptState->SecondaryContinuousMapScriptPtr = 0;
        return cmd.scriptPos + SECONDARY_SCRIPT_END_CMD_SIZE;
    }

    /* any other command: store the 32-bit script pointer that follows */
    call_ReadMapScriptWord_result_MapScriptCmd_run_or_end_secondary_continuous_map_script scriptPtr =
        call_ReadMapScriptWord_MapScriptCmd_run_or_end_secondary_continuous_map_script(SECONDARY_SCRIPT_POINTER_OPERAND_OFFSET, cmd.scriptPos);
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
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r7; } call_ReadMapScriptByte_result_MapScriptCmd_spawn_or_free_objects;
/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_MapScriptCmd_spawn_or_free_objects call_ReadMapScriptByte_MapScriptCmd_spawn_or_free_objects(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_MapScriptCmd_spawn_or_free_objects){ R4, R7 };
}

typedef struct { u32 r4, r6, r7; } call_ReadMapScriptWord_result_MapScriptCmd_spawn_or_free_objects;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_MapScriptCmd_spawn_or_free_objects call_ReadMapScriptWord_MapScriptCmd_spawn_or_free_objects(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_MapScriptCmd_spawn_or_free_objects){ R4, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_SpawnObjectsFromList_result_MapScriptCmd_spawn_or_free_objects;
/* register form: generated wrapper: SpawnObjectsFromList has no typed C interface yet */
static inline call_SpawnObjectsFromList_result_MapScriptCmd_spawn_or_free_objects call_SpawnObjectsFromList_MapScriptCmd_spawn_or_free_objects(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SpawnObjectsFromList);
    return (call_SpawnObjectsFromList_result_MapScriptCmd_spawn_or_free_objects){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_FreeAllObjectsOfSpecifiedTypes_result_MapScriptCmd_spawn_or_free_objects;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result_MapScriptCmd_spawn_or_free_objects call_FreeAllObjectsOfSpecifiedTypes_MapScriptCmd_spawn_or_free_objects(u32 r0) {
    R0 = r0;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result_MapScriptCmd_spawn_or_free_objects){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Script position before the trailing skip is added, and the number of bytes
 * the command occupies. */
typedef struct {
    u32 pos;
    u32 skip;
} MapCmdStep;

/* Script command: free objects of the given types (mode byte 1), or spawn
 * objects from a data list (any other mode byte). Returns the script position
 * and the command's size in bytes. */
static MapCmdStep spawn_or_free_objects_cmd(u32 script_pos, u32 spawn_list_flags_r5) {
    MapCmdStep step;
    call_ReadMapScriptByte_result_MapScriptCmd_spawn_or_free_objects mode = call_ReadMapScriptByte_MapScriptCmd_spawn_or_free_objects(1, script_pos);

    if (mode.r4 == 1) {
        /* Free path: read an object type, then free all objects of that type. */
        call_ReadMapScriptByte_result_MapScriptCmd_spawn_or_free_objects type = call_ReadMapScriptByte_MapScriptCmd_spawn_or_free_objects(2, mode.r7);
        call_FreeAllObjectsOfSpecifiedTypes_MapScriptCmd_spawn_or_free_objects(type.r4);
        step.pos = type.r7;
        step.skip = 3;
    } else {
        /* Spawn path: read a pointer to the spawn data, then spawn from it. */
        call_ReadMapScriptWord_result_MapScriptCmd_spawn_or_free_objects list = call_ReadMapScriptWord_MapScriptCmd_spawn_or_free_objects(2, mode.r7);
        call_SpawnObjectsFromList_MapScriptCmd_spawn_or_free_objects(list.r4, spawn_list_flags_r5);
        step.pos = list.r7;
        step.skip = 6;
    }
    return step;
}

/* MapScriptCmd_spawn_or_free_objects: r7 = script position, r5 preserved.
 * Returns r0 = 1. C and V come from the final add of the skip, since the
 * MOVS of r0 only sets N and Z. */
Next MapScriptCmd_spawn_or_free_objects(void) {
    MapCmdStep step = spawn_or_free_objects_cmd(R7, R5);
    R7 = step.pos + step.skip;
    SET_FLAGS_ADD(step.pos, step.skip);
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── StoreMapScriptsThenRunOnInitMapScript ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_ZeroFillByWord_result;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result call_ZeroFillByWord(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result){ R1, R2, R3 };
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
        if (run_map_script_command(handler, command_offset))
            break;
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
    R7 = LD32(R5 + oMapScriptState_ContinuousMapScriptPtr);  /* script cursor */
    R12 = A_MapScriptCommandJumptable;

    do {
        R6 = R12;
        R0 = map_script_handler_address(G(u8, R7));
        GUEST_CALL_ADDR(R0);
    } while (!ZERO_FLAG());  /* the handler's Z flag decides whether to keep running */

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
        R4 = saved_r12;                         /* handler sees the caller's r12 in r4 */
        R12 = A_MapScriptCommandJumptable;      /* table base */
        R7 = R0;                                /* script cursor */

        for (;;) {
            R6 = R12;                           /* reload table base */
            R0 = map_script_handler_address_RunSecondaryContinuousMapScript(G(u8, R7));
            GUEST_CALL_ADDR(R0);                /* call handler */
            if (ZERO_FLAG()) break;             /* Z set: stop; Z clear: continue */
        }
    }
    /* Null-script path: R0 is 0 here, so Z is set just as the original tst r0,r0 sets it. */

    R4 = saved_r4; R5 = saved_r5; R6 = saved_r6;
    R7 = saved_r7; R12 = saved_r12;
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
static s32 read_map_script_signed_byte_ReadMapScriptSignedByte(const s8 *script_pos, u32 operand_offset) {
    return script_pos[operand_offset];
}

/* ReadMapScriptSignedByte(r6 = offset, r7 = script position) -> r4. r7 is returned unchanged. */
Next ReadMapScriptSignedByte(void) {
    R4 = (u32)read_map_script_signed_byte_ReadMapScriptSignedByte(G(s8, R7), R6);
    RETURN_TO_CALLER();
}

/* ── ReadMapScriptHalfword ── */
/* ReadMapScriptHalfword: 080360A8-080360B6 THUMB, bn6f map_script_cutscene.s:1580.
 * Reads a little-endian halfword operand of a map script. Returns the halfword in r4 and its
 * low byte in r6; r7 is left as the caller passed it. */


/* The operand may be unaligned in the script, so it is read one byte at a time. */
MapScriptHalfword read_map_script_halfword(const u8 *operand) {
    u32 low = operand[0];
    u32 high = operand[1];

    MapScriptHalfword result;
    result.low_byte = low;
    result.halfword = (high << 8) | low;
    return result;
}

/* ReadMapScriptHalfword(r6 = offset, r7 = script pointer) -> r4 = halfword, r6 = low byte */
Next ReadMapScriptHalfword(void) {
    MapScriptHalfword value = read_map_script_halfword(G(u8, R7 + R6));
    R4 = value.halfword;
    R6 = value.low_byte;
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
/* ReadMapScriptWord: read a 32-bit big-endian word from the map script stream.
 *   r6 = offset into script, r7 = script base pointer
 *   returns the word in r4, leaves r6/r7 set up for the next word (r7 += r6) */

/* The little-endian word at SCRIPT + OFFSET, which need not be aligned, and its first byte. */
MapScriptWord map_script_word_at(u32 offset, u32 script) {
    Rec_map_script_word_at_at *at = G(Rec_map_script_word_at_at, script + offset);
    u32 first_byte = at->unk_00;
    Rec_load_gfx_anim_script *word = G(Rec_load_gfx_anim_script, first_byte | (u32)at->unk_01 << 8 | (u32)at->unk_02 << 16 | (u32)at->unk_03 << 24);
    return (MapScriptWord){ (u32)(uintptr_t)word, first_byte };
}

Next ReadMapScriptWord(void) {
    MapScriptWord read = map_script_word_at(R6, R7);
    R4 = read.word;
    R6 = read.first_byte;
    SET_FLAGS_NZ(read.word);
    RETURN_TO_CALLER();
}

/* ── playCertainMapMusicBasedOnEventByte_8036e44 ── */
/* Map music lookup. The table at A_off_80360E4 is indexed by MapSubArea (4 bytes each) and
 * points to 8-byte entries: byte 0 is the map group (0xFF terminates the list), and the word
 * at +4 points to a per-map-number music table. Bytes 1-3 of an entry are unused here.
 * If no entry matches the group, the music defaults to 0x63. */
#define MAP_MUSIC_TABLE_END 0xFF
#define MAP_MUSIC_DEFAULT   0x63

/* The map group and number are returned because the caller reads them back in r1 and r2. */

MapIds play_map_music_for_event(Toolkit *toolkit) {
    GameState *gameState = toolkit->GameStatePtr;
    S2001c04 *musicState = toolkit->S2001c04_Ptr;
    u32 mapGroup = gameState->MapGroup;
    u32 mapNumber = gameState->MapNumber;
    u32 subArea = gameState->MapSubArea;
    u32 entry = off_80360E4[subArea];

    MapIds ids = { mapGroup, mapNumber };

    while (LD8(entry) != MAP_MUSIC_TABLE_END) {
        if (LD8(entry) == mapGroup) {
            u8 *numberTable = G(u8, LD32(entry + 4));
            musicState->MapMusic = numberTable[mapNumber];
            return ids;
        }
        entry += 8;
    }

    musicState->MapMusic = MAP_MUSIC_DEFAULT;
    return ids;
}

/* playCertainMapMusicBasedOnEventByte_8036e44: r10 = toolkit -> r1 = map group, r2 = map number */
Next playCertainMapMusicBasedOnEventByte_8036e44(void) {
    MapIds ids = play_map_music_for_event(G(Toolkit, R10));
    R1 = ids.mapGroup;
    R2 = ids.mapNumber;
    RETURN_TO_CALLER();
}

/* ── PlayMapMusic ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r10; bool c, v; } call_PlayMusic_result_PlayMapMusic;
/* register form: generated wrapper: PlayMusic has no typed C interface yet */
static inline call_PlayMusic_result_PlayMapMusic call_PlayMusic_PlayMapMusic(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlayMusic);
    return (call_PlayMusic_result_PlayMapMusic){ R1, R2, R3, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Play the map's background music. The song id is stored in the S2001c04
 * block, which the toolkit pointer (r10) leads to. r2 is passed through to
 * PlayMusic unchanged. */
void play_map_music(u32 pass_through_r2, Toolkit *toolkit) {
    S2001c04 *script_block = toolkit->S2001c04_Ptr;
    u8 map_song = script_block->MapMusic;
    call_PlayMusic_PlayMapMusic(map_song, pass_through_r2);
}

/* PlayMapMusic: () -> (); r10 = toolkit pointer, r2 passed through to PlayMusic */
Next PlayMapMusic(void) {
    play_map_music(R2, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── ow_setMapMusic ── */
/* Store the map music id (low byte of the argument) into the overworld
 * toolkit's S2001c04 block. The toolkit is the global A_eToolkit. */
static void set_map_music(u8 music_id) {
    S2001c04 *state = eToolkit.S2001c04_Ptr;
    state->MapMusic = music_id;
}

/* ow_setMapMusic(r0 = music id) -> no outputs */
Next ow_setMapMusic(void) {
    set_map_music((u8)R0);
    RETURN_TO_CALLER();
}

/* ── StartCutscene ── */
/* register form: calls ZeroFillByWord outside this file, which has no typed C interface yet */
static void zero_fill_by_word(u32 dest, u32 num_bytes) {
    R0 = dest;
    R1 = num_bytes;
    GUEST_CALL(ZeroFillByWord);
}

/* Start a cutscene from the top of `script`, passing it `param`.
 * `toolkit` is the Toolkit (kept in r10) that owns the cutscene state.
 * Returns the default Unk_34 table -- the value the original leaves in r0. */
u32 start_cutscene_StartCutscene(Toolkit *toolkit, u32 script, u32 param) {
    CutsceneState *state = toolkit->CutsceneStatePtr;

    /* Wipe the whole cutscene state, then lay in the new script. */
    zero_fill_by_word((uintptr_t)state, sizeof(CutsceneState));

    state->CutsceneScriptPos = script;
    state->originalCutsceneScriptPos_40 = script;
    ST32((uintptr_t)state + oCutsceneState_CutsceneParam32, param);

    /* The three secondary script slots start out parked on the dummy script. */
    state->CutsceneScriptPos2 = A_DummyCutsceneScript;
    state->CutsceneScriptPos3 = A_DummyCutsceneScript;
    state->CutsceneScriptPos4 = A_DummyCutsceneScript;

    /* Dialogue comes from the cutscene text archive; Unk_34 gets its default table. */
    state->TextArchivePtr = A_eTextScript202DA04;
    state->DefaultScriptTable = A_off_8036EC4;

    return A_off_8036EC4;
}

/* StartCutscene(r0 = script, r1 = param, r10 = Toolkit) -> r0 = default Unk_34 table.
 * r1 is preserved (the original pushes it across the fill call and pops it back);
 * r2/r3 and the flags keep whatever ZeroFillByWord left behind, exactly as in the
 * original, so they are not rewritten here. */
Next StartCutscene(void) {
    u32 script = R0;
    u32 param = R1;
    R0 = start_cutscene_StartCutscene(G(Toolkit, R10), script, param);
    R1 = param;
    RETURN_TO_CALLER();
}

/* ── cutscene_end_8036ED4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 flag_value, flag_scratch; bool c, v; } call_ClearEventFlagFromImmediate_result;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result call_ClearEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* cutscene_end_8036ED4: 08036ED4-08036EFE THUMB, bn6f map_script_cutscene.s:2622 */

/* Event flag EVENT_1731 is passed to ClearEventFlagFromImmediate as its two id bytes. */
enum {
    EVENT_1731_HIGH_BYTE = 0x17,
    EVENT_1731_LOW_BYTE = 0x31,
};

/* Resets the cutscene script pointers and the encounter counters, then clears EVENT_1731. */
void end_cutscene(void) {
    CutsceneState *cutscene = eToolkit.CutsceneStatePtr;
    cutscene->CutsceneScriptPos = CUTSCENE_SCRIPT_UNK_MAGIC_SCRIPT_VALUE_0x1;
    cutscene->CutsceneScriptPos2 = A_DummyCutsceneScript;
    cutscene->CutsceneScriptPos3 = A_DummyCutsceneScript;
    cutscene->CutsceneScriptPos4 = A_DummyCutsceneScript;
    cutscene->CutsceneScriptAfterCutsceneSkip = 0;

    S2001c04 *encounter = eToolkit.S2001c04_Ptr;
    encounter->EncounterStepAccumulator = 0;
    encounter->EncounterRollValue = 0;

    /* movflag EVENT_1731: flag id bytes high and low */
    call_ClearEventFlagFromImmediate(EVENT_1731_HIGH_BYTE, EVENT_1731_LOW_BYTE);
}

Next cutscene_end_8036ED4(void) {
    end_cutscene();
    RETURN_TO_CALLER();
}

/* ── cutscene_forceEndCurrent_8036EFE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result; u32 scratch; bool carry; bool overflow; } call_ClearEventFlagFromImmediate_result_cutscene_forceEndCurrent_8036EFE;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result_cutscene_forceEndCurrent_8036EFE call_ClearEventFlagFromImmediate_cutscene_forceEndCurrent_8036EFE(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result_cutscene_forceEndCurrent_8036EFE){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* The cutscene-active event flag (EVENT_1731, 0x1731), given as its two bytes */
enum {
    CUTSCENE_ACTIVE_FLAG_HIGH_BYTE = 0x17,
    CUTSCENE_ACTIVE_FLAG_LOW_BYTE = 0x31,
};

/* Force the current cutscene to end: point its script position and skip-continuation
 * at the dummy script, clear the continuation, then clear the cutscene-active event flag. */
static void cutscene_forceEnd_current(void) {
    CutsceneState *cutscene = eToolkit.CutsceneStatePtr;
    u32 dummy_script = A_DummyCutsceneScript;

    cutscene->CutsceneScriptPos = CUTSCENE_SCRIPT_UNK_MAGIC_SCRIPT_VALUE_0x1;
    cutscene->CutsceneScriptPos2 = dummy_script;
    cutscene->CutsceneScriptPos3 = dummy_script;
    cutscene->CutsceneScriptPos4 = dummy_script;
    cutscene->CutsceneScriptAfterCutsceneSkip = 0;

    call_ClearEventFlagFromImmediate_cutscene_forceEndCurrent_8036EFE(
        CUTSCENE_ACTIVE_FLAG_HIGH_BYTE, CUTSCENE_ACTIVE_FLAG_LOW_BYTE);
}

Next cutscene_forceEndCurrent_8036EFE(void) {
    cutscene_forceEnd_current();
    RETURN_TO_CALLER();
}

/* ── clearCutsceneScriptPosIfMagicValue0x1_8036F24 ── */
/* Clear the cutscene script position (and its saved copy) when it holds the
 * magic value CUTSCENE_SCRIPT_UNK_MAGIC_SCRIPT_VALUE_0x1. Returns the cutscene
 * state, which the original leaves in r1 on every path. */
CutsceneState *clear_cutscene_script_pos_if_magic(void) {
    CutsceneState *cutsceneState = eToolkit.CutsceneStatePtr;

    if (cutsceneState->CutsceneScriptPos == CUTSCENE_SCRIPT_UNK_MAGIC_SCRIPT_VALUE_0x1) {
        cutsceneState->CutsceneScriptPos = 0;
        cutsceneState->originalCutsceneScriptPos_40 = 0;
    }
    return cutsceneState;
}

/* clearCutsceneScriptPosIfMagicValue0x1_8036F24() -> r1 = cutscene state ptr */
Next clearCutsceneScriptPosIfMagicValue0x1_8036F24(void) {
    R1 = (u32)clear_cutscene_script_pos_if_magic();
    RETURN_TO_CALLER();
}

/* ── IsCutsceneScriptNonNull ── */
/* Returns the cutscene script position of the toolkit's cutscene state
 * (0 when no cutscene script is running). */
u32 cutscene_script_position(void) {
    CutsceneState *cutscene_state = eToolkit.CutsceneStatePtr;
    return cutscene_state->CutsceneScriptPos;
}

/* IsCutsceneScriptNonNull() -> the script position, with NZ set from it.
 * Callers branch on Z: Z clear means a cutscene script position is set. */
Next IsCutsceneScriptNonNull(void) {
    R0 = cutscene_script_position();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── cutscene_checkOriginalCutsceneScriptPos_8036F40 ── */
/* Returns TRUE when the cutscene's saved original script position is the
 * L-message cutscene script, else FALSE.
 * The argument is unused: it only keeps the signature that other files call. */
u32 cutscene_isAtOriginalScriptPos(u32 unused) {
    (void)unused;
    CutsceneState *cutsceneState = eToolkit.CutsceneStatePtr;
    u32 originalScriptPos = cutsceneState->originalCutsceneScriptPos_40;

    if (originalScriptPos == A_CutsceneScriptLMessage_80991F4)
        return TRUE;
    return FALSE;
}

/* cutscene_checkOriginalCutsceneScriptPos_8036F40: -> r2 = TRUE/FALSE, flags from r2 */
Next cutscene_checkOriginalCutsceneScriptPos_8036F40(void) {
    R2 = cutscene_isAtOriginalScriptPos(A_eToolkit);
    SET_FLAGS_NZ(R2);
    RETURN_TO_CALLER();
}

/* ── cutscene_checkOriginalCutsceneScriptPos_8036F58 ── */
/* Returns TRUE if the toolkit's cutscene is still at the AskJackOut script
 * position (the original script position matches CutsceneScriptAskJackOut),
 * else FALSE. */
u32 cutscene_checkOriginalCutsceneScriptPos(Toolkit *toolkit) {
    CutsceneState *cutsceneState = toolkit->CutsceneStatePtr;
    u32 originalScriptPos = cutsceneState->originalCutsceneScriptPos_40;

    if (originalScriptPos == A_CutsceneScriptAskJackOut_80988E4)
        return TRUE;
    return FALSE;
}

/* cutscene_checkOriginalCutsceneScriptPos_8036F58(r10 = toolkit) -> r2, sets N/Z from r2 */
Next cutscene_checkOriginalCutsceneScriptPos_8036F58(void) {
    R2 = cutscene_checkOriginalCutsceneScriptPos(G(Toolkit, R10));
    SET_FLAGS_NZ(R2);
    RETURN_TO_CALLER();
}

/* ── cutscene_checkOriginalCutsceneScriptPos_8036F70 ── */
/* Compares the given script position with the cutscene state's saved
 * "original cutscene script position". When the two match, the cutscene is
 * playing the original script, and the result is the magic script value
 * CUTSCENE_SCRIPT_UNK_MAGIC_SCRIPT_VALUE_0x1; otherwise the result is 0.
 *
 * Returns the result. Writes the loaded original script position to *posOut
 * and the result again to *flagOut. */
static u32 check_original_cutscene_script_pos(u32 scriptPos, u32 *posOut, u32 *flagOut) {
    CutsceneState *cutsceneState = eToolkit.CutsceneStatePtr;
    u32 originalPos = cutsceneState->originalCutsceneScriptPos_40;

    u32 result;
    if (originalPos == scriptPos)
        result = CUTSCENE_SCRIPT_UNK_MAGIC_SCRIPT_VALUE_0x1;
    else
        result = 0;

    *posOut = originalPos;
    *flagOut = result;
    return result;
}

/* cutscene_checkOriginalCutsceneScriptPos_8036F70:
 *   inputs:  script position to compare
 *   outputs: result, loaded original script position, result again,
 *            and the N/Z flags set from the result
 */
Next cutscene_checkOriginalCutsceneScriptPos_8036F70(void) {
    u32 posOut, flagOut;
    R0 = check_original_cutscene_script_pos(R0, &posOut, &flagOut);
    R1 = posOut;
    R2 = flagOut;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── TryCutsceneSkip ── */
u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_check_screen_fade(u32 *r1_out) {
    u32 result = screen_fade_active_flag();
    *r1_out = 1;
    return ((u32)result == (u32)1);
}

typedef struct {
    u32 button_mask;
    u32 skip_pressed;
} CutsceneSkipResult;

/* A cutscene can be skipped by pressing SELECT during a screen fade. */
static CutsceneSkipResult cutscene_skip_test(void) {
    u32 fade_status;
    if (call_check_screen_fade(&fade_status))
        return (CutsceneSkipResult){ fade_status, 0 };

    u16 pressed = eToolkit.JoypadPtr->Pressed;
    return (CutsceneSkipResult){ JOYPAD_SELECT, pressed & JOYPAD_SELECT };
}

Next TryCutsceneSkip(void) {
    CutsceneSkipResult result = cutscene_skip_test();
    R1 = result.button_mask;
    SET_FLAGS_NZ(result.skip_pressed);
    RETURN_TO_CALLER();
}

/* ── SetCutsceneCameraScript ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Camera *set_camera_shake_and_source(u8 shakeEffectIndex, u32 positionSrcPtr);
/* generated wrapper: camera_writeUnk03_14_80301b2 calls its typed function set_camera_shake_and_source directly (C values, no guest registers) */
static inline u32 call_camera_writeUnk03_14_80301b2_SetCutsceneCameraScript(u32 shakeEffectIndex, u32 positionSrcPtr) {
    Camera *result = set_camera_shake_and_source((u8)shakeEffectIndex, positionSrcPtr);
    return (u32)result;
}

/* SetCutsceneCameraScript: 08036F98-08036FAA THUMB, bn6f map_script_cutscene.s:2788
 * Stores the cutscene camera script pointer, clears the command-initialized timer,
 * then calls camera_writeUnk03_14_80301b2 with (0, cutscene camera info).
 * Returns the camera pointer the callee reports; the info block address is left as the second argument. */
u32 set_cutscene_camera_script(u32 script_ptr) {
    eCutsceneCameraInfo.CutsceneCameraScriptPtr = script_ptr;
    eCutsceneCameraInfo.Timer_CommandInitialized = 0;

    return call_camera_writeUnk03_14_80301b2_SetCutsceneCameraScript(0, A_eCutsceneCameraInfo);
}

/* SetCutsceneCameraScript(script ptr, toolkit kept) -> info block address, callee's camera pointer */
Next SetCutsceneCameraScript(void) {
    R2 = set_cutscene_camera_script(R0);
    R1 = A_eCutsceneCameraInfo;
    RETURN_TO_CALLER();
}

/* ── cutsceneCamera_focusCameraOnPlayerMaybe_8036faa ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_camera_writeUnk03_14_80301b2_result_cutsceneCamera_focusCameraOnPlayerMaybe_8036faa;
/* register form: generated wrapper: camera_writeUnk03_14_80301b2 has no typed C interface yet */
static inline call_camera_writeUnk03_14_80301b2_result_cutsceneCamera_focusCameraOnPlayerMaybe_8036faa call_camera_writeUnk03_14_80301b2_cutsceneCamera_focusCameraOnPlayerMaybe_8036faa(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_writeUnk03_14_80301b2);
    return (call_camera_writeUnk03_14_80301b2_result_cutsceneCamera_focusCameraOnPlayerMaybe_8036faa){ R2 };
}

/* Points the camera at the overworld player's coordinates.
 * Takes the toolkit pointer (r10) and returns the coords pointer,
 * which the original leaves in r1 across the call to camera_writeUnk03_14_80301b2. */
u32 focus_camera_on_player_coords(Toolkit *toolkit) {
    GameState *game_state = toolkit->GameStatePtr;
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;
    u32 coords = (uintptr_t)player + oOWPlayerObject_Coords;

    call_camera_writeUnk03_14_80301b2_cutsceneCamera_focusCameraOnPlayerMaybe_8036faa(1, coords);   /* 1 is the original's first argument */
    return coords;
}

/* cutsceneCamera_focusCameraOnPlayerMaybe_8036faa(r10 = toolkit) -> r1 (coords); r2 comes from the callee */
Next cutsceneCamera_focusCameraOnPlayerMaybe_8036faa(void) {
    R1 = focus_camera_on_player_coords(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── RunCutsceneCameraCommand ── */
/* Calls a cutscene camera command handler through its jump-table address. The handler
 * takes the script pointer in r1, the command byte in r2 and the camera info in r5, and
 * leaves the advanced script pointer in r1, which is stored back into the camera info.
 * Returns the handler's r0. The handler may change r4-r7; the original restores them from
 * its stack, so they are saved before the call and written back after it.
 * register form: the handler is reached through a jump-table code address, and its r1
 * result and the r4-r7 it may clobber must be handled as guest registers, which typed C
 * cannot express. */
static u32 call_camera_command_handler(u32 handler, u32 script_ptr, u32 command, CutsceneCameraInfo *info) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;

    R0 = handler;
    R1 = script_ptr;
    R2 = command;
    R5 = (u32)(uintptr_t)info;
    GUEST_CALL_ADDR(handler);

    ST32((u32)(uintptr_t)info + oCutsceneCameraInfo_CutsceneCameraScriptPtr, R1);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    return R0;
}

/* Reads the next command byte of the cutscene camera script, runs its handler and
 * returns the handler's result. */
static u32 run_cutscene_camera_command(void) {
    u8 *script_ptr = G(u8, eCutsceneCameraInfo.CutsceneCameraScriptPtr);
    u32 command = *script_ptr;
    /* Command bytes are already byte offsets (0x00, 0x04, ...) into the 4-byte jump table. */
    u32 handler = CutsceneCameraCommandJumptable[command / sizeof(*CutsceneCameraCommandJumptable)];
    return call_camera_command_handler(handler, (u32)(uintptr_t)script_ptr, command, &eCutsceneCameraInfo);
}

/* RunCutsceneCameraCommand: runs one command of the cutscene camera script.
 * Returns the handler's r0 with N and Z set from it. */
Next RunCutsceneCameraCommand(void) {
    R0 = run_cutscene_camera_command();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_set_camera_pos ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_cutscene_camera_script_s16(u32 script_base, u32 offset);
typedef struct { u32 value; u32 script_ptr; } call_ReadCutsceneCameraScriptSignedHalfword_result;
/* generated wrapper: ReadCutsceneCameraScriptSignedHalfword calls its typed function read_cutscene_camera_script_s16 directly (C values, no guest registers) */
static inline call_ReadCutsceneCameraScriptSignedHalfword_result call_ReadCutsceneCameraScriptSignedHalfword(u32 offset, u32 script_base) {
    u32 result = read_cutscene_camera_script_s16(script_base, offset);
    return (call_ReadCutsceneCameraScriptSignedHalfword_result){ result, script_base };
}

/* Layout of the "set camera position" script command: byte offsets of its
 * three signed half-word operands, and the size of the whole command. */
enum {
    SET_CAMERA_POS_X_OFFSET = 1,
    SET_CAMERA_POS_Y_OFFSET = 3,
    SET_CAMERA_POS_Z_OFFSET = 5,
    SET_CAMERA_POS_COMMAND_SIZE = 7
};

/* Reads three signed half-word camera coordinates from the cutscene script
 * (each shifted into 20.12 fixed point) and stores them in the camera struct.
 * Returns the script pointer advanced past the command. */
static u32 set_camera_pos_from_script(u32 script_ptr) {
    /* Each read takes the operand's offset and the script position, and gives
     * back the coordinate along with the script position. */
    call_ReadCutsceneCameraScriptSignedHalfword_result x_read =
        call_ReadCutsceneCameraScriptSignedHalfword(SET_CAMERA_POS_X_OFFSET, script_ptr);
    u32 x_pos = x_read.value << 12;

    call_ReadCutsceneCameraScriptSignedHalfword_result y_read =
        call_ReadCutsceneCameraScriptSignedHalfword(SET_CAMERA_POS_Y_OFFSET, x_read.script_ptr);
    u32 y_pos = y_read.value << 12;

    call_ReadCutsceneCameraScriptSignedHalfword_result z_read =
        call_ReadCutsceneCameraScriptSignedHalfword(SET_CAMERA_POS_Z_OFFSET, y_read.script_ptr);
    u32 z_pos = z_read.value << 12;

    /* Look up the camera only after the reads, as the original does. */
    Camera *camera = eToolkit.CameraPtr;
    camera->X = x_pos;
    camera->Y = y_pos;
    camera->Z = z_pos;

    return z_read.script_ptr + SET_CAMERA_POS_COMMAND_SIZE;
}

/* CutsceneCameraCmd_set_camera_pos (0x08037030): r1 = script pointer, r10 = toolkit.
 * Returns r0 = 1 and r1 = advanced script pointer. */
Next CutsceneCameraCmd_set_camera_pos(void) {
    R1 = set_camera_pos_from_script(R1);
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_simple_scroll ── */
u32 read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword(const u8 *bytes);
/* generated wrapper: ReadCutsceneCameraScriptHalfword calls its typed function read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword directly (C values, no guest registers) */
static inline u16 call_read_script_halfword(u32 offset, u32 script_ptr) {
    u32 result = read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword(G(u8, script_ptr + offset));
    return (u16)result;
}

u32 read_cutscene_camera_script_s16(u32 script_base, u32 offset);
/* generated wrapper: ReadCutsceneCameraScriptSignedHalfword calls its typed function read_cutscene_camera_script_s16 directly (C values, no guest registers) */
static inline s16 call_read_script_signed_halfword(u32 offset, u32 script_ptr) {
    u32 result = read_cutscene_camera_script_s16(script_ptr, offset);
    return (s16)result;
}

/* Result of one cutscene "simple scroll" command: the values it leaves in the
 * guest output registers, plus operands for a single ADDS that reproduces
 * the path's CPSR (the original's last flag-setting instruction). */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r3;
    u32 r6;
    u32 add_a;
    u32 add_b;
} SimpleScrollResult;

/* Read a signed 8.8 fixed-point delta from script[script_offset], add it to
 * the u32 camera field at `field_offset`, and return the field's pre-scroll
 * value (the last call's return is the Z one the original leaves in r3). */
static u32 scroll_axis(Camera *camera, u32 field_offset, u32 script_offset, u32 script_ptr) {
    s16 delta = call_read_script_signed_halfword(script_offset, script_ptr);
    u32 prev = LD32((u32)(uintptr_t)camera + field_offset);
    ST32((u32)(uintptr_t)camera + field_offset, (delta << 8) + prev);
    return prev;
}

/* Cutscene camera "simple scroll" command.
 *   - First tick (CommandInitialized==0): mark live, load the tick count from
 *     script halfword at offset 1.
 *   - Every tick: read signed 8.8 fixed-point deltas from offsets 3/5/7 and add
 *     them into the camera's X/Y/Z (u32 add in-place).
 *   - Decrement the timer. When it reaches zero or below, clear the initialised
 *     flag and advance the script cursor by 9 bytes (1 cmd + 8 data); otherwise
 *     leave the cursor alone.
 *   - Always returns r0=1. */
static SimpleScrollResult cutscene_camera_simple_scroll(u32 r1_in, CutsceneCameraInfo *info_ptr, Toolkit *toolkit_ptr) {
    if (LD8((u32)(uintptr_t)info_ptr + oCutsceneCameraInfo_CommandInitialized) == 0) {
        ST8((u32)(uintptr_t)info_ptr + oCutsceneCameraInfo_CommandInitialized, TRUE);
        info_ptr->Timer = call_read_script_halfword(1, r1_in);
    }

    Camera *camera = toolkit_ptr->CameraPtr;
    scroll_axis(camera, oCamera_X, 3, r1_in);
    scroll_axis(camera, oCamera_Y, 5, r1_in);
    u32 z_pre = scroll_axis(camera, oCamera_Z, 7, r1_in);

    /* u16 timer stored zero-extended; the original does a 32-bit sub so the
     * subsequent signed CMP #0 sees the full 32-bit result. */
    u32 timer = (u32)info_ptr->Timer - 1;
    info_ptr->Timer = timer;
    bool done = ((s32)timer <= 0);

    if (done) {
        ST8((u32)(uintptr_t)info_ptr + oCutsceneCameraInfo_CommandInitialized, FALSE);
    }

    SimpleScrollResult r;
    r.r0 = 1;
    r.r1 = done ? (r1_in + 9) : r1_in;
    r.r3 = z_pre;
    r.r6 = (u32)(uintptr_t)camera;
    if (done) {
        /* Last flag-setter on this path: ADDS r1, r1, #9 (r1 is the input r1,
         * untouched by the preceding mov r0,#0 / strb r0,...). */
        r.add_a = r1_in;
        r.add_b = 9;
    } else {
        /* Last flag-setter is the CMP r0, #0 just before the not-taken BGT
         * (the trailing MOV r0, #1 is a plain MOV and does not change flags).
         * With timer_after > 0 that CMP leaves N=0, Z=0, C=1, V=0.
         * ADDS(2, 0xFFFFFFFF) = 0x00000001 with carry-out 1, signed overflow
         * +2 + (-1) = +1 -> no overflow: C=1, V=0, N=0, Z=0 -- the same CPSR. */
        r.add_a = 2;
        r.add_b = 0xFFFFFFFFu;
    }
    return r;
}

Next CutsceneCameraCmd_simple_scroll(void) {
    /* inputs: r1 r2 r3 r5 r10 lr
     * outputs: nz c v r0 r1 r2 r3 r6 lr
     * clobbers: -
     * preserved: r2 */
    SimpleScrollResult r = cutscene_camera_simple_scroll(R1, G(CutsceneCameraInfo, R5), G(Toolkit, R10));
    R0 = r.r0;
    R1 = r.r1;
    R3 = r.r3;
    R6 = r.r6;
    SET_FLAGS_ADD(r.add_a, r.add_b);
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_end ── */
/* CutsceneCameraCmd_end: 080370B4-080370B8 THUMB, bn6f map_script_cutscene.s:2973
 * Command handler with no work to do: always returns 0 in r0.
 * The original's MOVS also sets N/Z, but nz is a clobber, so callers do not rely on them. */
static u32 cutscene_camera_cmd_end(void) {
    return 0;
}

/* CutsceneCameraCmd_end(lr) -> r0 */
Next CutsceneCameraCmd_end(void) {
    R0 = cutscene_camera_cmd_end();
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_wait ── */
/* Size of one cutscene camera wait instruction in the script: opcode + halfword duration. */
#define CUTSCENE_CAMERA_WAIT_CMD_BYTES 3

/* Result of one run of the cutscene camera "wait" command.
 * flag_a/flag_b are the operands the adapter compares to set N/Z/C/V
 * the same way the original's last compare did. */
typedef struct {
    u32 consumed_updates;
    u32 script_cursor;
    u32 timer_remaining;
    u32 flag_a;
    u32 flag_b;
} CutsceneCameraWaitResult;

/* register form: calls ReadCutsceneCameraScriptHalfword outside this file, which has no typed C interface yet */
static u32 read_cutscene_camera_script_halfword(u32 channel) {
    R0 = channel;
    GUEST_CALL(ReadCutsceneCameraScriptHalfword);
    return R0;
}

/* Cutscene camera "wait" command. On the first run of the command the wait
 * duration is read from the camera script into the timer; every run then
 * ticks the timer down. Once it underflows the command slot is reset and the
 * script cursor advances past the wait instruction. */
static CutsceneCameraWaitResult cutscene_camera_wait(u32 script_pos, CutsceneCameraInfo *camera)
{
    CutsceneCameraWaitResult out;

    /* The original accesses CommandInitialized as a byte; the header types it as a halfword. */
    if (camera->CommandInitialized == 0) {
        camera->CommandInitialized = TRUE;
        camera->Timer = read_cutscene_camera_script_halfword(1);
    }

    /* Tick the countdown; 0 in the timer means "fire this frame". */
    {
        u32 remaining = (u32)camera->Timer - 1;
        camera->Timer = remaining;

        if ((s32)remaining >= 0) {
            /* Still waiting: the cursor stays put. The flags are those of
             * comparing 1 with 0 (N=0, Z=0, C=1, V=0). */
            out.consumed_updates = 1;
            out.script_cursor = script_pos;
            out.timer_remaining = remaining;
            out.flag_a = 1;
            out.flag_b = 0;
        } else {
            /* Countdown expired: clear the command slot and consume the
             * wait instruction. The flags match a compare of 0 with the
             * negated new cursor (same N/Z from the new cursor, C=0, V=0). */
            camera->CommandInitialized = 0;
            out.consumed_updates = 1;
            out.script_cursor = script_pos + CUTSCENE_CAMERA_WAIT_CMD_BYTES;
            out.timer_remaining = 0;
            out.flag_a = 0;
            out.flag_b = -out.script_cursor;
        }
    }
    return out;
}

/* CutsceneCameraCmd_wait: script cursor in, camera info in, preserved register kept.
 * Always returns 1 (the command consumed one update). */
Next CutsceneCameraCmd_wait(void) {
    CutsceneCameraWaitResult out = cutscene_camera_wait(R1, G(CutsceneCameraInfo, R5));
    R0 = out.consumed_updates;
    R1 = out.script_cursor;
    R2 = out.timer_remaining;
    SET_FLAGS_CMP(out.flag_a, out.flag_b);
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_init_shake_effect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_cutscene_camera_script_byte(u8 *script_base, u32 offset);
typedef struct { u32 result; u8 *script_base; } call_ReadCutsceneCameraScriptByte_result_CutsceneCameraCmd_init_shake_effect;
/* generated wrapper: ReadCutsceneCameraScriptByte calls its typed function read_cutscene_camera_script_byte directly (C values, no guest registers) */
static inline call_ReadCutsceneCameraScriptByte_result_CutsceneCameraCmd_init_shake_effect call_ReadCutsceneCameraScriptByte_CutsceneCameraCmd_init_shake_effect(u32 offset, u8 *script_base) {
    u32 result = read_cutscene_camera_script_byte(script_base, offset);
    return (call_ReadCutsceneCameraScriptByte_result_CutsceneCameraCmd_init_shake_effect){ result, script_base };
}

u32 camera_initShakeEffect(u16 magnitude, u16 duration);
/* generated wrapper: camera_initShakeEffect_80302a8 calls its typed function camera_initShakeEffect directly (C values, no guest registers) */
static inline void call_camera_initShakeEffect_80302a8(u32 magnitude, u32 duration) {
    camera_initShakeEffect((u16)magnitude, (u16)duration);
}

/* CutsceneCameraCmd_init_shake_effect: cutscene script command that starts a camera shake.
 * Reads two parameter bytes from the cutscene script, passes them to the shake setup,
 * and returns the script pointer advanced past this 3-byte command. */
static u32 cutscene_cmd_init_shake_effect(u8 *script_ptr) {
    /* The first read (offset 2) is the shake setup's second argument. */
    call_ReadCutsceneCameraScriptByte_result_CutsceneCameraCmd_init_shake_effect first =
        call_ReadCutsceneCameraScriptByte_CutsceneCameraCmd_init_shake_effect(2, script_ptr);

    /* The second read (offset 1) continues from the pointer the first read returned,
     * and its value is the shake setup's first argument. */
    call_ReadCutsceneCameraScriptByte_result_CutsceneCameraCmd_init_shake_effect second =
        call_ReadCutsceneCameraScriptByte_CutsceneCameraCmd_init_shake_effect(1, first.script_base);

    call_camera_initShakeEffect_80302a8(second.result, first.result);

    return (u32)(uintptr_t)script_ptr + 3;
}

/* CutsceneCameraCmd_init_shake_effect: r1 = script pointer -> r0 = 1, r1 = pointer + 3. */
Next CutsceneCameraCmd_init_shake_effect(void) {
    R1 = cutscene_cmd_init_shake_effect(G(u8, R1));
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_auto_scroll_to_player ── */
s32 cutscene_auto_scroll_delta(s32 coord_delta);
/* generated wrapper: CutsceneCamera_GetAutoScrollDeltaForCoord calls its typed function cutscene_auto_scroll_delta directly (C values, no guest registers) */
static inline u32 call_auto_scroll_delta_for_coord(u32 distance) {
    s32 result = cutscene_auto_scroll_delta((s32)distance);
    return ((u32)result);
}

/* Everything the cutscene dispatcher observes after this command runs. */
typedef struct {
    u32 counter;          /* r1: caller's counter, +1 once the camera has arrived */
    u32 differing_coord;  /* r2: player coordinate that still differs, 0 when done */
    u32 camera_z;         /* r3: camera Z after the scroll step */
    u32 camera;           /* r6: camera object */
    u32 player;           /* r7: overworld player object */
    u32 flag_cmp_a;       /* exit flags come from CMP(flag_cmp_a, flag_cmp_b) */
    u32 flag_cmp_b;
} AutoScrollResult;

/* Advance the camera one auto-scroll step toward the overworld player on all
 * three axes, then check whether the camera now sits exactly on the player.
 * While it does not, the command stays active; once it has arrived, clear the
 * command's wait fields and bump the caller's counter. */
static AutoScrollResult run_auto_scroll_to_player(u32 counter, Rec_run_auto_scroll_to_player_cmd_state *cmd_state, Toolkit *toolkit)
{
    static const u32 camera_offset[3] = { oCamera_X, oCamera_Y, oCamera_Z };
    static const u32 player_offset[3] = { oOWPlayerObject_X, oOWPlayerObject_Y, oOWPlayerObject_Z };

    AutoScrollResult out;
    Camera *camera = toolkit->CameraPtr;
    OWPlayerObject *player = toolkit->GameStatePtr->OverworldPlayerObjectPtr;
    u32 cam_coord[3], player_coord[3];
    int axis;

    for (axis = 0; axis < 3; axis++) {
        u32 coord = LD32((uintptr_t)camera + camera_offset[axis]);
        u32 target = LD32((uintptr_t)player + player_offset[axis]);
        coord += call_auto_scroll_delta_for_coord(target - coord);
        ST32((uintptr_t)camera + camera_offset[axis], coord);
        cam_coord[axis] = coord;
        player_coord[axis] = target;
    }

    out.camera = (uintptr_t)camera;
    out.player = (uintptr_t)player;
    out.camera_z = cam_coord[2];

    for (axis = 0; axis < 3; axis++) {
        if (cam_coord[axis] != player_coord[axis])
            break;
    }

    if (axis == 3) {
        /* Camera has arrived: end the wait and advance the script counter.
         * CMP(0, ~counter) reproduces the exact nz/c/v of the original's
         * ADDS counter,#1 (0 - ~n == n + 1, with matching carry/overflow). */
        cmd_state->unk_06 = 0;
        cmd_state->unk_04 = 0;
        out.counter = counter + 1;
        out.differing_coord = 0;
        out.flag_cmp_a = 0;
        out.flag_cmp_b = ~counter;
    } else {
        /* Still scrolling: the original exits right after comparing the first
         * differing axis, so its flags are that axis' camera-vs-player CMP. */
        out.counter = counter;
        out.differing_coord = player_coord[axis];
        out.flag_cmp_a = cam_coord[axis];
        out.flag_cmp_b = player_coord[axis];
    }
    return out;
}

/* CutsceneCameraCmd_auto_scroll_to_player(r1 = counter, r5 = command state, r10 = toolkit)
 * Always answers r0 = 1; r1/r2/r3/r6/r7 carry the dispatcher's live state
 * onward, and the flags are whatever the final compare left behind. */
Next CutsceneCameraCmd_auto_scroll_to_player(void) {
    AutoScrollResult out = run_auto_scroll_to_player(R1, G(Rec_run_auto_scroll_to_player_cmd_state, R5), G(Toolkit, R10));
    R0 = 1, R1 = out.counter, R2 = out.differing_coord, R3 = out.camera_z, R6 = out.camera, R7 = out.player;
    SET_FLAGS_CMP(out.flag_cmp_a, out.flag_cmp_b);
    RETURN_TO_CALLER();
}

/* ── CutsceneCamera_GetAutoScrollDeltaForCoord ── */
/* CutsceneCamera_GetAutoScrollDeltaForCoord: 08037162-08037196 THUMB, bn6f map_script_cutscene.s:3112
 * Scales a signed camera coordinate delta into an auto-scroll step.
 * The step is |delta| >> 4, capped at 0x100000. If that capped step is below
 * 0x800, the raw magnitude is used instead. The sign of the input is restored
 * on the result. */
s32 cutscene_auto_scroll_delta(s32 coord_delta) {
    const u32 max_step = 0x10u << 16;      /* 0x100000 */
    const u32 small_step = max_step >> 9;  /* 0x800 */
    bool moving_negative = coord_delta < 0;
    u32 distance = moving_negative ? 0u - coord_delta : coord_delta;
    u32 step = distance >> 4;

    if (step > max_step)
        step = max_step;
    if (step < small_step)
        step = distance;

    return moving_negative ? (0u - step) : step;
}

/* Returns the auto-scroll delta in r3 (r3 in, r3 out). */
Next CutsceneCamera_GetAutoScrollDeltaForCoord(void) {
    R3 = (u32)cutscene_auto_scroll_delta((s32)R3);
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_smooth_auto_scroll_to_pos ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; } call_ReadCutsceneCameraScriptSignedHalfword_result_CutsceneCameraCmd_smooth_auto_scroll_to_pos;
/* register form: generated wrapper: ReadCutsceneCameraScriptSignedHalfword has no typed C interface yet */
static inline call_ReadCutsceneCameraScriptSignedHalfword_result_CutsceneCameraCmd_smooth_auto_scroll_to_pos call_ReadCutsceneCameraScriptSignedHalfword_CutsceneCameraCmd_smooth_auto_scroll_to_pos(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ReadCutsceneCameraScriptSignedHalfword);
    return (call_ReadCutsceneCameraScriptSignedHalfword_result_CutsceneCameraCmd_smooth_auto_scroll_to_pos){ R0, R1, R2, R3 };
}

typedef struct { u32 r0, r2, r3; } call_ReadCutsceneCameraScriptHalfword_result;
/* register form: generated wrapper: ReadCutsceneCameraScriptHalfword has no typed C interface yet */
static inline call_ReadCutsceneCameraScriptHalfword_result call_ReadCutsceneCameraScriptHalfword(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ReadCutsceneCameraScriptHalfword);
    return (call_ReadCutsceneCameraScriptHalfword_result){ R0, R2, R3 };
}

typedef struct { u32 r0, r1, r2; } call_GetCameraXYZ_result;
/* register form: generated wrapper: GetCameraXYZ has no typed C interface yet */
static inline call_GetCameraXYZ_result call_GetCameraXYZ(void) {
    GUEST_CALL(GetCameraXYZ);
    return (call_GetCameraXYZ_result){ R0, R1, R2 };
}

/* register form: generated wrapper: SetCameraXYZ has no typed C interface yet */
static inline void call_SetCameraXYZ(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCameraXYZ);
}

/* Camera script command: glide the camera to a target position over a number of frames,
 * easing along a quarter sine wave. r5 points to the cutscene camera info. */

typedef struct {
    u32 r0, r1, r2, r3;     /* the caller's registers as the command leaves them */
    u32 r4;                 /* sine factor, or the (non-positive) time left when finished */
    u32 addLhs, addRhs;     /* operands of the last addition (C and V flags) */
    u32 nzValue;            /* value the N and Z flags describe */
} ScrollResult;

/* BIOS Div: returns the quotient and stores the remainder */
static u32 bios_divide(u32 numerator, u32 denominator, u32 *remainder) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    *remainder = R1;
    return R0;
}

/* Snap the camera to the target and end the command. */
static ScrollResult finish_scroll(Rec_finish_scroll_camera *camera, u32 r1, u32 r3) {
    ScrollResult result;

    call_SetCameraXYZ(camera->NewX,
                      camera->NewY,
                      camera->NewZ);
    camera->CommandInitialized = FALSE;
    camera->Timer = 0;

    result.r0 = 1;
    result.r1 = r1 + 9;     /* skip past this command in the script */
    result.r2 = FALSE;
    result.r3 = r3;
    result.r4 = 0;
    result.addLhs = r1;
    result.addRhs = 9;
    result.nzValue = r1 + 9;
    return result;
}

/* One frame of the glide. */
static ScrollResult update_scroll(Rec_finish_scroll_camera *camera, u32 r0, u32 r1, u32 r2, u32 r3) {
    ScrollResult result;
    u32 timer = camera->Timer;
    u32 delta = camera->SmoothAutoScrollDelta;
    u32 timeLeft = timer - delta;
    u32 sine, oldX, offsetX, offsetY, offsetZ;

    if ((s32)timer <= (s32)delta) {
        result = finish_scroll(camera, r1, r3);
        result.r4 = timeLeft;
        return result;
    }
    camera->Timer = timeLeft;

    /* the timer counts down, so read the sine table from 0x40 minus its high part */
    sine = (s16)math_sinTable[(0x40 - (timeLeft >> 8))];

    oldX = camera->OldX;
    offsetX = ((s32)(camera->NewX - oldX) >> 8) * sine;
    offsetY = ((s32)(camera->NewY
                          - camera->OldY) >> 8) * sine;
    offsetZ = ((s32)(camera->NewZ
                          - camera->OldZ) >> 8) * sine;

    call_SetCameraXYZ(offsetX + oldX,
                      offsetY + camera->OldY,
                      offsetZ + camera->OldZ);

    result.r0 = 1;
    result.r1 = r1;
    result.r2 = r2;
    result.r3 = r3;
    result.r4 = sine;
    result.addLhs = offsetX;
    result.addRhs = oldX;
    result.nzValue = 1;
    return result;
}

/* Read the duration and remember where the camera starts from. */
static void initialize_scroll(Rec_finish_scroll_camera *camera, u32 scriptArg) {
    u32 duration = call_ReadCutsceneCameraScriptHalfword(7, scriptArg).r0;
    u32 remainder;
    call_GetCameraXYZ_result position;

    camera->Timer = duration;
    camera->SmoothAutoScrollDelta = bios_divide(0x4000, duration, &remainder);
    /* round the timer down to a multiple of the duration */
    camera->Timer = 0x4000 - remainder;

    position = call_GetCameraXYZ();
    camera->OldX = position.r0;
    camera->OldY = position.r1;
    camera->OldZ = position.r2;
}

static ScrollResult smooth_auto_scroll(Rec_finish_scroll_camera *camera, u32 r0, u32 r1, u32 r3) {
    u32 initialized = camera->CommandInitialized;
    call_ReadCutsceneCameraScriptSignedHalfword_result_CutsceneCameraCmd_smooth_auto_scroll_to_pos read;

    if (initialized != FALSE)
        return update_scroll(camera, r0, r1, initialized, r3);

    camera->CommandInitialized = TRUE;

    /* target position, as 16.16 fixed point */
    read = call_ReadCutsceneCameraScriptSignedHalfword_CutsceneCameraCmd_smooth_auto_scroll_to_pos(1, r1);
    camera->NewX = read.r0 << 16;
    read = call_ReadCutsceneCameraScriptSignedHalfword_CutsceneCameraCmd_smooth_auto_scroll_to_pos(3, read.r1);
    camera->NewY = read.r0 << 16;
    read = call_ReadCutsceneCameraScriptSignedHalfword_CutsceneCameraCmd_smooth_auto_scroll_to_pos(5, read.r1);
    camera->NewZ = read.r0 << 16;

    initialize_scroll(camera, read.r1);
    return update_scroll(camera, r0, r1, initialized, r3);
}

/* register form: the function that jumps here left r0-r3 pushed on the guest stack;
 * the final values are written into those slots so that the frame pop loads them */
static ScrollResult initialize_from_pushed_frame(Rec_finish_scroll_camera *camera, u32 scriptArg) {
    Rec_initialize_from_pushed_frame_frame *frame = G(Rec_initialize_from_pushed_frame_frame, SP);
    u32 r0 = LD32((u32)(uintptr_t)frame);
    u32 r1 = LD32((u32)(uintptr_t)frame + 4);
    u32 r2 = LD32((u32)(uintptr_t)frame + 8);
    u32 r3 = LD32((u32)(uintptr_t)frame + 12);
    ScrollResult result;

    initialize_scroll(camera, scriptArg);
    result = update_scroll(camera, r0, r1, r2, r3);

    ST32((u32)(uintptr_t)frame, result.r0);
    ST32((u32)(uintptr_t)frame + 4, result.r1);
    ST32((u32)(uintptr_t)frame + 8, result.r2);
    ST32((u32)(uintptr_t)frame + 12, result.r3);
    return result;
}

/* register form: same pushed r0-r3 frame as above */
static ScrollResult finish_from_pushed_frame(Rec_finish_scroll_camera *camera) {
    Rec_finish_from_pushed_frame_frame *frame = G(Rec_finish_from_pushed_frame_frame, SP);
    ScrollResult result = finish_scroll(camera, LD32((u32)(uintptr_t)frame + 4), LD32((u32)(uintptr_t)frame + 12));

    ST32((u32)(uintptr_t)frame, result.r0);
    ST32((u32)(uintptr_t)frame + 4, result.r1);
    ST32((u32)(uintptr_t)frame + 8, result.r2);
    ST32((u32)(uintptr_t)frame + 12, result.r3);
    return result;
}

Next CutsceneCameraCmd_smooth_auto_scroll_to_pos(void) {
    ScrollResult result = smooth_auto_scroll(G(Rec_finish_scroll_camera, R5), R0, R1, R3);
    R0 = result.r0, R1 = result.r1, R2 = result.r2, R3 = result.r3;
    R4 = result.r4, R7 = A_math_sinTable;
    SET_FLAGS_ADD(result.addLhs, result.addRhs);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

Next CutsceneCamera_InitializeSmoothAutoScroll(void) {
    ScrollResult result = initialize_from_pushed_frame(G(Rec_finish_scroll_camera, R5), R1);
    R4 = result.r4, R7 = A_math_sinTable;
    SET_FLAGS_ADD(result.addLhs, result.addRhs);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_POP_FRAME(1u << 0 | 1u << 1 | 1u << 2 | 1u << 3);
}

Next CutsceneCamera_UpdateSmoothAutoScroll(void) {
    ScrollResult result = update_scroll(G(Rec_finish_scroll_camera, R5), R0, R1, R2, R3);
    R0 = result.r0, R1 = result.r1, R2 = result.r2, R3 = result.r3;
    R4 = result.r4, R7 = A_math_sinTable;
    SET_FLAGS_ADD(result.addLhs, result.addRhs);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_POP_FRAME(0);
}

Next CutsceneCamera_DoneSmoothAutoScroll(void) {
    ScrollResult result = finish_from_pushed_frame(G(Rec_finish_scroll_camera, R5));
    SET_FLAGS_ADD(result.addLhs, result.addRhs);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_POP_FRAME(1u << 0 | 1u << 1 | 1u << 2 | 1u << 3);
}

/* ── CutsceneCameraCmd_smooth_auto_scroll_to_pos_relative_to_ow_player ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_cutscene_camera_script_s16(u32 script_base, u32 offset);
typedef struct { u32 result; u32 script_base; } call_ReadCutsceneCameraScriptSignedHalfword_result_CutsceneCameraCmd_smooth_auto_scroll_to_pos_relative_to_ow_player;
/* generated wrapper: ReadCutsceneCameraScriptSignedHalfword calls its typed function read_cutscene_camera_script_s16 directly (C values, no guest registers) */
static inline call_ReadCutsceneCameraScriptSignedHalfword_result_CutsceneCameraCmd_smooth_auto_scroll_to_pos_relative_to_ow_player call_ReadCutsceneCameraScriptSignedHalfword_CutsceneCameraCmd_smooth_auto_scroll_to_pos_relative_to_ow_player(u32 offset, u32 script_base) {
    u32 result = read_cutscene_camera_script_s16(script_base, offset);
    return (call_ReadCutsceneCameraScriptSignedHalfword_result_CutsceneCameraCmd_smooth_auto_scroll_to_pos_relative_to_ow_player){ result, script_base };
}

typedef struct {
    u32 r0;
    u32 r1;
} CameraCmdResult;

/* register form: the return address is pushed on the guest stack, where the
 * scroll routine this command branches into pops it. */
static void push_command_return_address(void) {
    SP -= 4;
    ST32(SP, LR);
}

/* register form: the command's r0-r3 are saved on the guest stack, where
 * CutsceneCamera_InitializeSmoothAutoScroll pops them. */
static void push_command_registers(u32 r0, u32 script, u32 r2, u32 r3) {
    SP -= 16;
    ST32(SP, r0);
    ST32(SP + 4, script);
    ST32(SP + 8, r2);
    ST32(SP + 12, r3);
}

/* register form: tail branch into a routine that pops the frame pushed above
 * and leaves the command's results in r0 and r1. */
static CameraCmdResult initialize_smooth_auto_scroll(void) {
    GUEST_CALL(CutsceneCamera_InitializeSmoothAutoScroll);
    return (CameraCmdResult){ R0, R1 };
}

/* register form: tail branch into a routine that takes the command's r0-r3,
 * pops the pushed return address and leaves its results in r0 and r1. */
static CameraCmdResult update_smooth_auto_scroll(u32 r0, u32 script, u32 r2, u32 r3) {
    R0 = r0;
    R1 = script;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(CutsceneCamera_UpdateSmoothAutoScroll);
    return (CameraCmdResult){ R0, R1 };
}

/* Cutscene camera command: smoothly scroll to a position given as an offset
 * from the overworld player. The target is set up on the first frame only. */
static CameraCmdResult scroll_to_pos_relative_to_player(u32 r0, u32 script, u32 r3,
                                                        CutsceneCameraInfo *camera, Toolkit *toolkit) {
    push_command_return_address();

    u32 initialized = LD8((uintptr_t)camera + oCutsceneCameraInfo_CommandInitialized);
    if (initialized != FALSE)
        return update_smooth_auto_scroll(r0, script, initialized, r3);

    push_command_registers(r0, script, initialized, r3);
    ST8((uintptr_t)camera + oCutsceneCameraInfo_CommandInitialized, TRUE);

    GameState *game_state = toolkit->GameStatePtr;
    OWPlayerObject *player = game_state->OverworldPlayerObjectPtr;

    /* The script holds signed X, Y, Z offsets at bytes 1, 3 and 5;
     * positions are 16.16 fixed point. */
    call_ReadCutsceneCameraScriptSignedHalfword_result_CutsceneCameraCmd_smooth_auto_scroll_to_pos_relative_to_ow_player offset;

    offset = call_ReadCutsceneCameraScriptSignedHalfword_CutsceneCameraCmd_smooth_auto_scroll_to_pos_relative_to_ow_player(1, script);
    camera->NewX = (offset.result << 16) + player->X;

    offset = call_ReadCutsceneCameraScriptSignedHalfword_CutsceneCameraCmd_smooth_auto_scroll_to_pos_relative_to_ow_player(3, offset.script_base);
    camera->NewY = (offset.result << 16) + player->Y;

    offset = call_ReadCutsceneCameraScriptSignedHalfword_CutsceneCameraCmd_smooth_auto_scroll_to_pos_relative_to_ow_player(5, offset.script_base);
    camera->NewZ = (offset.result << 16) + player->Z;

    return initialize_smooth_auto_scroll();
}

/* (r0, r1 = script pointer, r3, r5 = camera info, r10 = toolkit) -> r0, r1 */
Next CutsceneCameraCmd_smooth_auto_scroll_to_pos_relative_to_ow_player(void) {
    CameraCmdResult result = scroll_to_pos_relative_to_player(R0, R1, R3, G(CutsceneCameraInfo, R5), G(Toolkit, R10));
    R0 = result.r0;
    R1 = result.r1;
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_smooth_auto_scroll_to_soul_weapons_cursor ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_scenario_effect_state_field_18(void);
/* generated wrapper: getField0x18OfScenarioEffectState2000780_81421e0 calls its typed function read_scenario_effect_state_field_18 directly (C values, no guest registers) */
static inline u32 call_getField0x18OfScenarioEffectState2000780_81421e0(void) {
    return read_scenario_effect_state_field_18();
}

typedef struct { u32 x, y, scratchA, scratchB, scratchC, scratchD; } call_GetSoulWeaponCursorCameraCoords_result;
/* register form: generated wrapper: GetSoulWeaponCursorCameraCoords has no typed C interface yet */
static inline call_GetSoulWeaponCursorCameraCoords_result call_GetSoulWeaponCursorCameraCoords(u32 r0) {
    R0 = r0;
    GUEST_CALL(GetSoulWeaponCursorCameraCoords);
    return (call_GetSoulWeaponCursorCameraCoords_result){ R0, R1, R4, R5, R6, R7 };
}

/* register form: builds the guest stack frame (push {lr}) that the shared
 * auto-scroll routines pop, and that the callees run below. */
static void push_return_address(u32 returnAddr) {
    SP -= 4;
    ST32(SP, returnAddr);
}

/* register form: push {r0-r3} onto the guest stack. */
static void push_script_regs(u32 r0, u32 r1, u32 r2, u32 r3) {
    SP -= 16;
    ST32(SP, r0);
    ST32(SP + 4, r1);
    ST32(SP + 8, r2);
    ST32(SP + 12, r3);
}

/* register form: drops the inner push {r0-r3} and branches to the shared setup
 * code with the script registers restored; it pops the remaining frame. */
static u32 start_auto_scroll(u32 r0, u32 r1, u32 r3, u32 player, u32 returnAddr) {
    SP += 16;
    R0 = r0;
    R1 = r1;
    R2 = 1;
    R3 = r3;
    R7 = player;
    GUEST_CALL(CutsceneCamera_InitializeSmoothAutoScroll);
    LR = returnAddr;
    return R0;
}

/* register form: branches to the shared finish code, which pops the saved
 * script registers and returns; r0-r2 hold the last values compared. */
static u32 finish_auto_scroll(u32 newZ, u32 oldZ, u32 initialized, u32 r3,
                              u32 returnAddr) {
    R0 = newZ;
    R1 = oldZ;
    R2 = initialized;
    R3 = r3;
    GUEST_CALL(CutsceneCamera_DoneSmoothAutoScroll);
    LR = returnAddr;
    return R0;
}

/* register form: pop {r0-r3}, then branch to the shared per-frame scroll step. */
static u32 step_auto_scroll(u32 r0, u32 r1, u32 r2, u32 r3, u32 returnAddr) {
    SP += 16;
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(CutsceneCamera_UpdateSmoothAutoScroll);
    LR = returnAddr;
    return R0;
}

/* Cutscene camera command: glide the camera to the soul weapon cursor.
 * The first frame records the destination; later frames scroll until the
 * camera has reached it. Returns what the shared scroll routine leaves as
 * the command's result. */
static u32 smooth_scroll_to_soul_weapon_cursor(u32 scriptArgA, u32 scriptArgB,
                                               u32 scriptArgC,
                                               CutsceneCameraInfo *camera,
                                               u32 returnAddr) {
    u32 initialized;

    push_return_address(returnAddr);
    /* only the low byte of the flag is used */
    initialized = *(u8 *)&camera->CommandInitialized;

    if (initialized == FALSE) {
        GameState *gameState;
        OWPlayerObject *player; u32 cursorTiles;
        call_GetSoulWeaponCursorCameraCoords_result target;

        push_script_regs(scriptArgA, scriptArgB, initialized, scriptArgC);
        *(u8 *)&camera->CommandInitialized = 1;

        gameState = eToolkit.GameStatePtr;
        player = gameState->OverworldPlayerObjectPtr;

        push_script_regs(scriptArgA, scriptArgB, 1, scriptArgC);
        cursorTiles = call_getField0x18OfScenarioEffectState2000780_81421e0();
        target = call_GetSoulWeaponCursorCameraCoords(cursorTiles);

        /* destination: the cursor's X/Y, keeping the player's backed-up Z */
        camera->NewX = target.x;
        camera->NewY = target.y;
        camera->NewZ = G(CutsceneCameraInfo, player)->CutsceneCameraBackupZ;

        return start_auto_scroll(scriptArgA, scriptArgB, scriptArgC, (u32)(uintptr_t)player, returnAddr);
    }

    push_script_regs(scriptArgA, scriptArgB, initialized, scriptArgC);

    if (camera->NewX == camera->OldX && camera->NewY == camera->OldY) {
        u32 newZ = camera->NewZ;
        u32 oldZ = camera->OldZ;

        if (newZ == oldZ)
            return finish_auto_scroll(newZ, oldZ, initialized, scriptArgC, returnAddr);
    }

    return step_auto_scroll(scriptArgA, scriptArgB, initialized, scriptArgC, returnAddr);
}

Next CutsceneCameraCmd_smooth_auto_scroll_to_soul_weapons_cursor(void) {
    R0 = smooth_scroll_to_soul_weapon_cursor(R0, R1, R3, G(CutsceneCameraInfo, R5), LR);
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_smooth_auto_scroll_cmd_80372ec ── */
/* register form: the three continuations are tail branches that unwind the frame built
 * here (the saved lr, and for Initialize/Done also the saved r0-r3), and they take their
 * arguments and the live registers straight from this function. */
static void smooth_auto_scroll_cmd(void) {
    u32 camera = R5;

    SP -= 4;
    ST32(SP, LR);

    u32 initialized = LD8(camera + oCutsceneCameraInfo_CommandInitialized);

    /* save r0-r3; r2 holds the "initialized" flag at this point */
    SP -= 16;
    ST32(SP, R0);
    ST32(SP + 4, R1);
    ST32(SP + 8, initialized);
    ST32(SP + 12, R3);

    if (initialized == FALSE) {
        /* first frame: latch the scroll target from the cutscene parameter, then set up the scroll */
        ST8(camera + oCutsceneCameraInfo_CommandInitialized, TRUE);

        /* the original's second, temporary save of r0-r3 (leaves these words below sp) */
        ST32(SP - 16, R0);
        ST32(SP - 12, R1);
        ST32(SP - 8, TRUE);
        ST32(SP - 4, R3);

        u32 cutscene = LD32(A_eToolkit + oToolkit_CutsceneStatePtr);
        Rec_smooth_auto_scroll_cmd_param *param = G(Rec_smooth_auto_scroll_cmd_param, LD32(cutscene + oCutsceneState_CutsceneParam32));
        u32 targetX = LD32((u32)(uintptr_t)param + 0xC);
        u32 targetY = LD32((u32)(uintptr_t)param + 0x10);
        u32 targetZ = LD32((u32)(uintptr_t)param + 0x14);
        ST32(camera + oCutsceneCameraInfo_NewX, targetX);
        ST32(camera + oCutsceneCameraInfo_NewY, targetY);
        ST32(camera + oCutsceneCameraInfo_NewZ, targetZ);

        R2 = TRUE;
        R7 = (u32)(uintptr_t)param;
        SET_FLAGS_CMP(TRUE, FALSE);
        GUEST_CALL(CutsceneCamera_InitializeSmoothAutoScroll);
        return;
    }

    /* later frames: has the camera reached the target on all three axes? */
    u32 target = LD32(camera + oCutsceneCameraInfo_NewX);
    u32 current = LD32(camera + oCutsceneCameraInfo_OldX);
    if (target == current) {
        target = LD32(camera + oCutsceneCameraInfo_NewY);
        current = LD32(camera + oCutsceneCameraInfo_OldY);
        if (target == current) {
            target = LD32(camera + oCutsceneCameraInfo_NewZ);
            current = LD32(camera + oCutsceneCameraInfo_OldZ);
        }
    }

    R2 = initialized;
    SET_FLAGS_CMP(target, current);

    if (target == current) {
        /* arrived: Done takes over with the saved r0-r3 still on the stack */
        R0 = target;
        R1 = current;
        GUEST_CALL(CutsceneCamera_DoneSmoothAutoScroll);
    } else {
        /* still moving: drop the saved r0-r3 (registers already hold them) */
        SP += 16;
        GUEST_CALL(CutsceneCamera_UpdateSmoothAutoScroll);
    }
}

Next CutsceneCameraCmd_smooth_auto_scroll_cmd_80372ec(void) {
    smooth_auto_scroll_cmd();
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_run_text_script ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_cutscene_camera_script_byte(u8 *script_base, u32 offset);
typedef struct { u32 result; u32 script_base; } call_ReadCutsceneCameraScriptByte_result;
/* generated wrapper: ReadCutsceneCameraScriptByte calls its typed function read_cutscene_camera_script_byte directly (C values, no guest registers) */
static inline call_ReadCutsceneCameraScriptByte_result call_ReadCutsceneCameraScriptByte_CutsceneCameraCmd_run_text_script(u32 offset, u32 script_base) {
    u32 result = read_cutscene_camera_script_byte((u8 *)(uintptr_t)script_base, offset);
    return (call_ReadCutsceneCameraScriptByte_result){ result, script_base };
}

u32 read_script_word_ReadCutsceneCameraScriptWord(u32 offset, u32 base);
/* generated wrapper: ReadCutsceneCameraScriptWord calls its typed function read_script_word_ReadCutsceneCameraScriptWord directly (C values, no guest registers) */
static inline u32 call_ReadCutsceneCameraScriptWord_CutsceneCameraCmd_run_text_script(u32 offset, u32 base) {
    return read_script_word_ReadCutsceneCameraScriptWord(offset, base);
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_chatbox_runScript_result_CutsceneCameraCmd_run_text_script;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_CutsceneCameraCmd_run_text_script call_chatbox_runScript_CutsceneCameraCmd_run_text_script(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_CutsceneCameraCmd_run_text_script){ R2, R3, R4, R5, R6, R7 };
}

/* Camera-script command: run a text script in the chatbox.
 * Reads a script index byte and an archive pointer word from the camera script,
 * runs that script, and returns the script position past this 6-byte command. */
static u32 cutscene_run_text_script_CutsceneCameraCmd_run_text_script(u32 script_pos) {
    call_ReadCutsceneCameraScriptByte_result script_idx_read =
        call_ReadCutsceneCameraScriptByte_CutsceneCameraCmd_run_text_script(1, script_pos);
    u32 script_idx = script_idx_read.result;
    u32 archive = call_ReadCutsceneCameraScriptWord_CutsceneCameraCmd_run_text_script(2, script_idx_read.script_base);

    call_chatbox_runScript_CutsceneCameraCmd_run_text_script(archive, script_idx);
    return script_pos + 6;
}

/* CutsceneCameraCmd_run_text_script: r1 = script position in, r1 = position past the command out,
 * r0 = 1. The return address is saved on entry and restored before returning. */
Next CutsceneCameraCmd_run_text_script(void) {
    u32 return_addr = LR;

    R1 = cutscene_run_text_script_CutsceneCameraCmd_run_text_script(R1);
    R0 = 1;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_wait_chatbox ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_chatbox_mask_eFlags2009F38_result;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result call_chatbox_mask_eFlags2009F38_CutsceneCameraCmd_wait_chatbox(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Cutscene camera script command: hold the script here while the chatbox is up.
 * Once the chatbox is gone, step past this one-byte command.
 * Returns the new script position.
 *
 * register form: the flags callers see depend on the path taken. While waiting,
 * only N/Z change (from the result 1) and C/V stay as the chatbox check left
 * them. When advancing, all four come from the pointer increment. The adapter
 * cannot choose between these without branching, so they are set here. */
static u32 cutscene_camera_wait_chatbox(u32 script) {
    if (!call_chatbox_mask_eFlags2009F38_CutsceneCameraCmd_wait_chatbox(0x80).z) {
        SET_FLAGS_NZ(1);
        return script;
    }

    SET_FLAGS_ADD(script, 1);
    return script + 1;
}

/* CutsceneCameraCmd_wait_chatbox(r1 = script position) -> r0 = 1, r1 = new position, flags */
Next CutsceneCameraCmd_wait_chatbox(void) {
    R1 = cutscene_camera_wait_chatbox(R1);
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_call_sub_8001B1C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_script_word_ReadCutsceneCameraScriptWord(u32 offset, u32 base);
/* generated wrapper: ReadCutsceneCameraScriptWord calls its typed function read_script_word_ReadCutsceneCameraScriptWord directly (C values, no guest registers) */
static inline u32 call_ReadCutsceneCameraScriptWord_CutsceneCameraCmd_call_sub_8001B1C(u32 offset, u32 base) {
    return read_script_word_ReadCutsceneCameraScriptWord(offset, base);
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_LoadGFXAnim_result_CutsceneCameraCmd_call_sub_8001B1C;
/* register form: generated wrapper: LoadGFXAnim has no typed C interface yet */
static inline call_LoadGFXAnim_result_CutsceneCameraCmd_call_sub_8001B1C call_LoadGFXAnim_CutsceneCameraCmd_call_sub_8001B1C(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnim);
    return (call_LoadGFXAnim_result_CutsceneCameraCmd_call_sub_8001B1C){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Reads the camera script word at the cursor, loads the GFX animation it names,
 * and steps the cursor past this 5-byte camera command. Returns the new cursor. */
static u32 run_cutscene_camera_cmd(u32 cursor) {
    u32 script_word = call_ReadCutsceneCameraScriptWord_CutsceneCameraCmd_call_sub_8001B1C(1, cursor);
    call_LoadGFXAnim_CutsceneCameraCmd_call_sub_8001B1C(script_word);
    return cursor + 5;
}

/* CutsceneCameraCmd_call_sub_8001B1C (0803736A): r1 = script cursor -> r0 = 1, r1 = cursor + 5 */
Next CutsceneCameraCmd_call_sub_8001B1C(void) {
    u32 return_lr = LR;   /* the callees overwrite LR; the original pops it back from the stack */
    R1 = run_cutscene_camera_cmd(R1);
    R0 = 1;
    LR = return_lr;
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_call_sub_8001B6C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_cutscene_camera_script_byte(u8 *script_base, u32 offset);
/* generated wrapper: ReadCutsceneCameraScriptByte calls its typed function read_cutscene_camera_script_byte directly (C values, no guest registers) */
static inline u32 call_ReadCutsceneCameraScriptByte(u32 offset, u8 *script_base) {
    return read_cutscene_camera_script_byte(script_base, offset);
}

call_Terminate_ePalette20097a0_Transform_result_TerminateGFXAnim terminate_gfx_anim(u32 anim_index);
/* generated wrapper: TerminateGFXAnim calls its typed function terminate_gfx_anim directly (C values, no guest registers) */
static inline void call_TerminateGFXAnim_CutsceneCameraCmd_call_sub_8001B6C(u32 anim_index) {
    terminate_gfx_anim(anim_index);
}

/* Skips one two-byte camera script command. Reads a byte with
 * ReadCutsceneCameraScriptByte(1), hands the returned value to
 * TerminateGFXAnim, and returns the script pointer advanced by 2. */
static u32 skip_camera_script_command(u8 *script_ptr) {
    u32 read_result = call_ReadCutsceneCameraScriptByte(1, script_ptr);
    call_TerminateGFXAnim_CutsceneCameraCmd_call_sub_8001B6C(read_result);
    return (u32)(uintptr_t)script_ptr + 2;
}

/* r1 = script pointer in, advanced pointer out; r0 = 1 on return (the original leaves it 1). */
Next CutsceneCameraCmd_call_sub_8001B6C(void) {
    R1 = skip_camera_script_command(G(u8, R1));
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_set_screen_fade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_cutscene_camera_script_byte(u8 *script_base, u32 offset);
typedef struct { u32 result; u8 *script_base; } call_ReadCutsceneCameraScriptByte_result_CutsceneCameraCmd_set_screen_fade;
/* generated wrapper: ReadCutsceneCameraScriptByte calls its typed function read_cutscene_camera_script_byte directly (C values, no guest registers) */
static inline call_ReadCutsceneCameraScriptByte_result_CutsceneCameraCmd_set_screen_fade call_ReadCutsceneCameraScriptByte_CutsceneCameraCmd_set_screen_fade(u32 offset, u8 *script_base) {
    u32 result = read_cutscene_camera_script_byte(script_base, offset);
    return (call_ReadCutsceneCameraScriptByte_result_CutsceneCameraCmd_set_screen_fade){ result, script_base };
}

typedef struct { u32 r2, r3, r5; } call_SetScreenFade_result_CutsceneCameraCmd_set_screen_fade;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_CutsceneCameraCmd_set_screen_fade call_SetScreenFade_CutsceneCameraCmd_set_screen_fade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_CutsceneCameraCmd_set_screen_fade){ R2, R3, R5 };
}

/* Reads the two script bytes of a set-screen-fade command and starts the fade.
 * The first byte is the fade parameter; the second is passed as the first
 * argument to SetScreenFade. Returns the script pointer advanced past the
 * command's three bytes (the original leaves r1 = entry r1 + 3). */
static u32 cutscene_set_screen_fade_command(u8 *script_r1) {
    call_ReadCutsceneCameraScriptByte_result_CutsceneCameraCmd_set_screen_fade first_byte =
        call_ReadCutsceneCameraScriptByte_CutsceneCameraCmd_set_screen_fade(2, script_r1);
    u32 fade_param = first_byte.result;

    call_ReadCutsceneCameraScriptByte_result_CutsceneCameraCmd_set_screen_fade second_byte =
        call_ReadCutsceneCameraScriptByte_CutsceneCameraCmd_set_screen_fade(1, first_byte.script_base);

    call_SetScreenFade_CutsceneCameraCmd_set_screen_fade(second_byte.result, fade_param);

    return (u32)(uintptr_t)script_r1 + 3;
}

/* CutsceneCameraCmd_set_screen_fade: r1 = script pointer -> r0 = 1, r1 = r1 + 3 */
Next CutsceneCameraCmd_set_screen_fade(void) {
    R1 = cutscene_set_screen_fade_command(G(u8, R1));
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_wait_screen_fade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool z, n, c, v; } call_IsScreenFadeActive_result;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result call_IsScreenFadeActive(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* CutsceneCameraCmd_wait_screen_fade: 080373B6-080373CC THUMB, bn6f map_script_cutscene.s:3609
 * While a screen fade is active (callee Z set) the command holds its position: r1 is unchanged.
 * Once the fade ends it advances r1 by 1. Either way r0 = 1.
 *
 * Flags, as the original leaves them:
 *   waiting: MOV r0,#1 sets N=0, Z=0; C and V are still the callee's.
 *   advancing: ADDS r1,#1 sets N and Z from r1+1, and C (carry) and V (signed overflow).
 *
 * The adapter sets C and V with CMP on operands chosen to give the wanted carry and overflow,
 * then sets N and Z with NZ on the value the original's last flag-setting instruction gives.
 * SET_FLAGS_NZ only changes N and Z (as Thumb MOV/TST do), so C and V survive that step. */

typedef struct {
    u32 new_pos;   /* r1 after the command */
    u32 cmp_lhs;   /* CMP operands that produce the wanted C and V */
    u32 cmp_rhs;
    u32 nz_value;  /* value whose N and Z the original leaves: 1 (waiting) or r1 + 1 */
} ScreenFadeWaitResult;

/* Pick CMP operands whose result has the given carry and overflow.
 * Only N, which is set afterwards by SET_FLAGS_NZ, depends on the choice. */
static void choose_cmp_operands(ScreenFadeWaitResult *out, bool carry, bool overflow) {
    if (carry) {
        out->cmp_lhs = overflow ? 0x80000000u : 1u;  /* C=1, V=1 or C=1, V=0 */
        out->cmp_rhs = overflow ? 1u : 0u;
    } else {
        out->cmp_lhs = overflow ? 0x7FFFFFFFu : 0u;  /* C=0, V=1 or C=0, V=0 */
        out->cmp_rhs = overflow ? 0x80000000u : 1u;
    }
}

static ScreenFadeWaitResult cutscene_wait_screen_fade(u32 script_pos) {
    call_IsScreenFadeActive_result fade = call_IsScreenFadeActive();
    ScreenFadeWaitResult out;

    if (fade.z) {
        /* Fade still active: hold position. C and V stay as the callee left them. */
        out.new_pos = script_pos;
        out.nz_value = 1;                       /* MOV r0,#1 gives N=0, Z=0 */
        choose_cmp_operands(&out, fade.c, fade.v);
    } else {
        /* Fade finished: r1 += 1. C is the carry out of r1 + 1, V the signed overflow. */
        u32 next = script_pos + 1;
        out.new_pos = next;
        out.nz_value = next;
        choose_cmp_operands(&out, script_pos == 0xFFFFFFFFu, script_pos == 0x7FFFFFFFu);
    }
    return out;
}

Next CutsceneCameraCmd_wait_screen_fade(void) {
    ScreenFadeWaitResult res = cutscene_wait_screen_fade(R1);
    R0 = 1;
    R1 = res.new_pos;
    SET_FLAGS_CMP(res.cmp_lhs, res.cmp_rhs);  /* sets C and V */
    SET_FLAGS_NZ(res.nz_value);               /* sets N and Z, keeps C and V */
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_set_event_flag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword(const u8 *bytes);
/* generated wrapper: ReadCutsceneCameraScriptHalfword calls its typed function read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword directly (C values, no guest registers) */
static inline u32 call_ReadCutsceneCameraScriptHalfword_CutsceneCameraCmd_set_event_flag(u32 r0, u8 *r1) {
    return read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword(G(u8, (u32)(uintptr_t)r1 + r0));
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag_CutsceneCameraCmd_set_event_flag(u32 flag) {
    story_flag_set(flag);
}

/* Cutscene camera command 0x??: read a halfword from the cutscene script and set
 * the event flag it names. Advances the script pointer past the 3-byte command.
 * Returns the advanced script pointer. */
static u32 cutscene_camera_cmd_set_event_flag(u8 *script_ptr) {
    u32 flag_id = call_ReadCutsceneCameraScriptHalfword_CutsceneCameraCmd_set_event_flag(1, script_ptr);
    call_SetEventFlag_CutsceneCameraCmd_set_event_flag(flag_id);
    return (u32)(uintptr_t)script_ptr + 3;
}

/* CutsceneCameraCmd_set_event_flag(r1 = script pointer) -> r0 = 1, r1 = advanced pointer.
 * The original restores lr from the stack on return, so lr is saved and put back
 * after the calls, which may overwrite it. */
Next CutsceneCameraCmd_set_event_flag(void) {
    u32 return_lr = LR;
    R1 = cutscene_camera_cmd_set_event_flag(G(u8, R1));
    R0 = 1;
    LR = return_lr;
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_clear_event_flag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword(const u8 *bytes);
/* generated wrapper: ReadCutsceneCameraScriptHalfword calls its typed function read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword directly (C values, no guest registers) */
static inline u32 call_ReadCutsceneCameraScriptHalfword_CutsceneCameraCmd_clear_event_flag(u32 r0, u8 *r1) {
    return read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword(G(u8, (u32)(uintptr_t)r1 + r0));
}

EventFlagByte story_flag_clear(u32 flag);
/* generated wrapper: ClearEventFlag calls its typed function story_flag_clear directly (C values, no guest registers) */
static inline void call_ClearEventFlag_CutsceneCameraCmd_clear_event_flag(u32 flag) {
    story_flag_clear(flag);
}

/* CutsceneCameraCmd_clear_event_flag: read a halfword from the cutscene camera script
 * (index 1), clear the event flag it names, and advance the script pointer by 3 bytes.
 * Returns the advanced script pointer (the original's r1 + 3). */
static u32 cutscene_camera_clear_event_flag(u8 *script_ptr) {
    u32 flag_bitfield = call_ReadCutsceneCameraScriptHalfword_CutsceneCameraCmd_clear_event_flag(1, script_ptr);
    call_ClearEventFlag_CutsceneCameraCmd_clear_event_flag(flag_bitfield);
    return (u32)(uintptr_t)script_ptr + 3;
}

/* CutsceneCameraCmd_clear_event_flag(r1 = script pointer) -> r0 = 1, r1 = advanced pointer */
Next CutsceneCameraCmd_clear_event_flag(void) {
    R1 = cutscene_camera_clear_event_flag(G(u8, R1));
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_sound_cmd_80373fc ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_cutscene_camera_script_byte(u8 *script_base, u32 offset);
typedef struct { u32 result; u8 *script_base; } call_ReadCutsceneCameraScriptByte_result_CutsceneCameraCmd_sound_cmd_80373fc;
/* generated wrapper: ReadCutsceneCameraScriptByte calls its typed function read_cutscene_camera_script_byte directly (C values, no guest registers) */
static inline call_ReadCutsceneCameraScriptByte_result_CutsceneCameraCmd_sound_cmd_80373fc call_ReadCutsceneCameraScriptByte_CutsceneCameraCmd_sound_cmd_80373fc(u32 offset, u8 *script_base) {
    u32 result = read_cutscene_camera_script_byte(script_base, offset);
    return (call_ReadCutsceneCameraScriptByte_result_CutsceneCameraCmd_sound_cmd_80373fc){ result, script_base };
}

u32 dispatch_cue(u32 cueIndex, u32 r1Arg, u32 r10Value);
/* generated wrapper: sound_dispatchCueHandler_800068A calls its typed function dispatch_cue directly (C values, no guest registers) */
static inline void call_sound_dispatchCueHandler_800068A_CutsceneCameraCmd_sound_cmd_80373fc(u32 cueIndex, u32 r1Arg) {
    dispatch_cue(cueIndex, r1Arg, A_eToolkit);
}

/* Cutscene camera sound command: reads two script bytes, plays the cue
 * they name, and steps the script pointer past the command's 3 bytes.
 * Returns the advanced script pointer. */
static u32 cutscene_camera_sound_cmd(u8 *script) {
    call_ReadCutsceneCameraScriptByte_result_CutsceneCameraCmd_sound_cmd_80373fc first = call_ReadCutsceneCameraScriptByte_CutsceneCameraCmd_sound_cmd_80373fc(2, script);
    u32 cue_param = first.result;

    /* The second read continues from wherever the first one left the pointer. */
    call_ReadCutsceneCameraScriptByte_result_CutsceneCameraCmd_sound_cmd_80373fc second = call_ReadCutsceneCameraScriptByte_CutsceneCameraCmd_sound_cmd_80373fc(1, first.script_base);
    u32 cue_id = second.result;

    call_sound_dispatchCueHandler_800068A_CutsceneCameraCmd_sound_cmd_80373fc(cue_id, cue_param);

    /* The original pops its saved script pointer, so the callee's returned
     * pointer is discarded and the command advances from the entry value. */
    return (u32)(uintptr_t)script + 3;
}

/* CutsceneCameraCmd_sound_cmd_80373fc (0x080373FC): r1 = script pointer -> r1 = pointer + 3, r0 = 1 */
Next CutsceneCameraCmd_sound_cmd_80373fc(void) {
    R1 = cutscene_camera_sound_cmd(G(u8, R1));
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_play_music ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword(const u8 *bytes);
/* generated wrapper: ReadCutsceneCameraScriptHalfword calls its typed function read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword directly (C values, no guest registers) */
static inline u32 call_ReadCutsceneCameraScriptHalfword_CutsceneCameraCmd_play_music(u32 r0, u8 *r1) {
    return read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword(G(u8, (u32)(uintptr_t)r1 + r0));
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlayMusic_result_CutsceneCameraCmd_play_music;
/* register form: generated wrapper: PlayMusic has no typed C interface yet */
static inline call_PlayMusic_result_CutsceneCameraCmd_play_music call_PlayMusic_CutsceneCameraCmd_play_music(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlayMusic);
    return (call_PlayMusic_result_CutsceneCameraCmd_play_music){ R2, R3, R4, R5, R6, R7, R10 };
}

/* CutsceneCameraCmd_play_music: read the song id from the script's next halfword
 * and start that music. r2_in is the entry value of r2, passed to PlayMusic as the
 * original does (ReadCutsceneCameraScriptHalfword preserves r2). Returns the script
 * pointer advanced past this 3-byte command. */
static u32 cutscene_camera_play_music(u8 *script_ptr, u32 r2_in) {
    u32 song_read =
        call_ReadCutsceneCameraScriptHalfword_CutsceneCameraCmd_play_music(1, script_ptr);
    call_PlayMusic_CutsceneCameraCmd_play_music(song_read, r2_in);
    return (u32)(uintptr_t)script_ptr + 3;
}

/* CutsceneCameraCmd_play_music: r1 = script pointer, r2 = entry r2.
 * Returns r0 = 1, r1 = advanced script pointer. */
Next CutsceneCameraCmd_play_music(void) {
    R1 = cutscene_camera_play_music(G(u8, R1), R2);
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── CutsceneCameraCmd_write_camera_field_03_14 ── */
/* Cutscene camera command: one opcode byte followed by a 4-byte script word. */
enum { CUTSCENE_CAMERA_FIELD_CMD_SIZE = 5 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_script_word_ReadCutsceneCameraScriptWord(u32 offset, u32 base);
/* generated wrapper: ReadCutsceneCameraScriptWord calls its typed function read_script_word_ReadCutsceneCameraScriptWord directly (C values, no guest registers) */
static inline u32 call_ReadCutsceneCameraScriptWord(u32 offset, u32 base) {
    return read_script_word_ReadCutsceneCameraScriptWord(offset, base);
}

Camera *set_camera_shake_and_source(u8 shakeEffectIndex, u32 positionSrcPtr);
/* generated wrapper: camera_writeUnk03_14_80301b2 calls its typed function set_camera_shake_and_source directly (C values, no guest registers) */
static inline void call_camera_writeUnk03_14_80301b2(u32 shakeEffectIndex, u32 positionSrcPtr) {
    set_camera_shake_and_source((u8)shakeEffectIndex, positionSrcPtr);
}

/* Writes the camera field from the script word that follows the command.
 * Reads one script word using script_arg as the argument, passes that word to
 * camera_writeUnk03_14_80301b2 (with 1 as its first argument), and returns
 * script_arg advanced past the whole command as the script's new position. */
static u32 write_camera_field_03_14(u32 script_arg) {
    u32 script_word = call_ReadCutsceneCameraScriptWord(1, script_arg);
    call_camera_writeUnk03_14_80301b2(1, script_word);
    return script_arg + CUTSCENE_CAMERA_FIELD_CMD_SIZE;
}

/* CutsceneCameraCmd_write_camera_field_03_14 (08037432):
 * inputs: r1 r10 lr; outputs: r0 r1. Returns r0 = 1 and r1 = r1 + 5. */
Next CutsceneCameraCmd_write_camera_field_03_14(void) {
    R1 = write_camera_field_03_14(R1);
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── ReadCutsceneCameraScriptByte ── */
/* ReadCutsceneCameraScriptByte: returns the byte at script_base + offset (zero-extended).
 * The original preserves r1-r3, so only r0 is written. */
u32 read_cutscene_camera_script_byte(u8 *script_base, u32 offset) {
    return script_base[offset];
}

/* ReadCutsceneCameraScriptByte(r0 = offset, r1 = script base) -> r0 */
Next ReadCutsceneCameraScriptByte(void) {
    R0 = read_cutscene_camera_script_byte(G(u8, R1), R0);
    RETURN_TO_CALLER();
}

/* ── ReadCutsceneCameraScriptSignedByte ── */
/* Read one signed byte from a cutscene camera script: script base + byte offset.
 * The byte is sign-extended to 32 bits, as the original's lsl/asr pair does. */
static s32 read_cutscene_camera_script_signed_byte(u8 *script_base, u32 offset) {
    u8 raw = script_base[offset];
    return (s8)raw;
}

/* ReadCutsceneCameraScriptSignedByte(r0 = offset, r1 = script base) -> r0 */
Next ReadCutsceneCameraScriptSignedByte(void) {
    R0 = (u32)read_cutscene_camera_script_signed_byte(G(u8, R1), R0);
    RETURN_TO_CALLER();
}

/* ── ReadCutsceneCameraScriptHalfword ── */
/* Read a little-endian halfword from a cutscene camera script.
 * `bytes` points at the current position in the script; it need not be
 * halfword-aligned, so the two bytes are read separately (low byte first). */
u32 read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword(const u8 *bytes) {
    u32 low_byte = bytes[0];
    u32 high_byte = bytes[1];
    return (high_byte << 8) | low_byte;
}

/* ReadCutsceneCameraScriptHalfword(r0 = offset, r1 = script base) -> r0
 * r1, r2 and r3 are preserved; the flags are clobbered and not returned. */
Next ReadCutsceneCameraScriptHalfword(void) {
    R0 = read_cutscene_camera_script_halfword_ReadCutsceneCameraScriptHalfword(G(u8, R1 + R0));
    RETURN_TO_CALLER();
}

/* ── ReadCutsceneCameraScriptSignedHalfword ── */
/* Read a signed little-endian immediate from the camera script. */
u32 read_cutscene_camera_script_s16(u32 script_base, u32 offset) {
    const volatile u8 *script = (const volatile u8 *)(uintptr_t)script_base;
    u8 high_byte = script[offset + 1];
    u8 low_byte = script[offset];
    return (s16)((high_byte << 8) | low_byte);
}

Next ReadCutsceneCameraScriptSignedHalfword(void) {
    R0 = read_cutscene_camera_script_s16(R1, R0);
    RETURN_TO_CALLER();
}

/* ── ReadCutsceneCameraScriptWord ── */
/* Read a 32-bit word from a cutscene camera script stream.
 * r0 = offset into the script, r1 = script base pointer.
 * The word is stored little-endian (byte at addr+0 is least significant).
 * Returns the word in r0; r1, r2 and r3 are left untouched (the original
 * saves/restores r3 around its temporary use). */
u32 read_script_word_ReadCutsceneCameraScriptWord(u32 offset, u32 base) {
    Rec_read_script_word_ReadCutsceneCameraScriptWord_addr *addr = G(Rec_read_script_word_ReadCutsceneCameraScriptWord_addr, base + offset);

    return addr->unk_00
         | ((u32)addr->unk_01 <<  8)
         | ((u32)addr->unk_02 << 16)
         | ((u32)addr->unk_03 << 24);
}

/* ReadCutsceneCameraScriptWord(r0 = offset, r1 = base) -> r0 = word */
Next ReadCutsceneCameraScriptWord(void) {
    R0 = read_script_word_ReadCutsceneCameraScriptWord(R0, R1);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_end_for_map_reload_maybe_8037c64 ── */
/* register form: calls TestEventFlagFromImmediate outside this file, which has no typed C interface yet */
static bool event_1741_is_set(void) {
    R0 = 0x17;  /* movflag EVENT_1741: low byte */
    R1 = 0x41;  /* movflag EVENT_1741: high byte */
    GUEST_CALL(TestEventFlagFromImmediate);
    return !ZERO_FLAG();  /* Z set when the flag is clear */
}

/* register form: calls reloadCurNaviStatBoosts_813c3ac outside this file, which has no typed C interface yet */
static void reload_navi_stat_boosts(void) {
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
}

/* register form: calls cutscene_forceEndCurrent_8036EFE outside this file, which has no typed C interface yet */
static void cutscene_force_end_current(void) {
    GUEST_CALL(cutscene_forceEndCurrent_8036EFE);
}

/* If event flag 0x1741 is not set, reload the current Navi's stat boosts,
 * then unconditionally force-end the active cutscene. Always returns 0. */
static u32 end_cutscene_maybe_reload(void) {
    if (!event_1741_is_set())
        reload_navi_stat_boosts();
    cutscene_force_end_current();
    return 0;
}

/* CutsceneCmd_end_for_map_reload_maybe_8037c64: 080376C4-080376DC THUMB, map_script_cutscene.s:3857 */
Next CutsceneCmd_end_for_map_reload_maybe_8037c64(void) {
    R0 = end_cutscene_maybe_reload();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_end_for_map_reload_maybe_80376dc ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n, c, v; } call_TestEventFlagFromImmediate_result;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result call_TestEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result){ R1, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_reloadCurNaviStatBoosts_813c3ac_result_CutsceneCmd_end_for_map_reload_maybe_80376dc;
/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline call_reloadCurNaviStatBoosts_813c3ac_result_CutsceneCmd_end_for_map_reload_maybe_80376dc call_reloadCurNaviStatBoosts_813c3ac_CutsceneCmd_end_for_map_reload_maybe_80376dc(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
    return (call_reloadCurNaviStatBoosts_813c3ac_result_CutsceneCmd_end_for_map_reload_maybe_80376dc){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void end_cutscene(void);
/* generated wrapper: cutscene_end_8036ED4 calls its typed function end_cutscene directly (C values, no guest registers) */
static inline void call_cutscene_end_8036ED4(void) {
    end_cutscene();
}

/* CutsceneCmd_end_for_map_reload_maybe_80376dc: if the map-reload event flag is clear,
 * reload the Navi stat boosts, then end the cutscene. */
static void cutscene_end_for_map_reload(u32 r4, u32 r5, u32 r6, u32 r7,
                                        u32 r9, u32 r11, u32 r12) {
    /* Event flag 0x1741 is passed as r0 = 0x17, r1 = 0x41. */
    call_TestEventFlagFromImmediate_result flag =
        call_TestEventFlagFromImmediate(0x17, 0x41);

    /* Z is clear when the flag is set, so reload only when Z is set. */
    if (flag.z) {
        call_reloadCurNaviStatBoosts_813c3ac_CutsceneCmd_end_for_map_reload_maybe_80376dc(r4, r5, r6, r7, r9, r11, r12);
    }
    call_cutscene_end_8036ED4();
}

/* Returns 0 in r0 and sets N/Z from it; C and V come from cutscene_end_8036ED4. */
Next CutsceneCmd_end_for_map_reload_maybe_80376dc(void) {
    cutscene_end_for_map_reload(R4, R5, R6, R7, R9, R11, R12);
    R0 = 0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_pause ── */
/* register form: calls TestCutsceneFlag outside this file, which has no typed C interface yet */
static bool cutscene_flag_set(u32 flag) {
    R0 = flag;
    GUEST_CALL(TestCutsceneFlag);
    return !ZERO_FLAG();          /* Z is set while the flag is clear */
}

/* register form: calls SetCutsceneFlag outside this file, which has no typed C interface yet */
static void set_cutscene_flag_CutsceneCmd_pause(u32 flag) {
    R0 = flag;
    GUEST_CALL(SetCutsceneFlag);
}

/* register form: calls ClearCutsceneFlag outside this file, which has no typed C interface yet */
static void clear_cutscene_flag_CutsceneCmd_pause(u32 flag) {
    R0 = flag;
    GUEST_CALL(ClearCutsceneFlag);
}

/* register form: calls ReadMapScriptByte outside this file, which has no typed C interface yet
 * (it receives its selector in r6 - the original passes 1 for the command's operand byte and 2
 * for the immediate byte behind an 0xFF escape - and returns the byte it read in r4) */
static u32 read_map_script_byte_CutsceneCmd_pause(u32 selector) {
    R6 = selector;
    GUEST_CALL(ReadMapScriptByte);
    return R4;
}

#define PAUSE_OPERAND_IMMEDIATE 0xFF   /* operand byte meaning "length follows inline" */

/* What one tick of the pause command leaves in registers for the script interpreter. */
struct PauseCmdResult {
    u32 timer_offset;   /* r1: offset of this script's pause timer inside the cutscene state */
    u32 duration;       /* r4: pause length, carried in r4 across ticks */
    u32 command_ptr;    /* r7: script read pointer, moved past the command once it finishes */
    bool finished;      /* r0/nz: 1 when the pause expired and the script may continue */
};

/* CutsceneCmd_pause: hold this cutscene script for a number of ticks.
 * On the first tick the script's pause flag is raised and the length operand is read -
 * either an index into the cutscene state or, after an 0xFF escape byte, an inline
 * immediate - and stored as the pause timer. Every tick (the first included) counts
 * that timer down; when it runs past zero the flag is cleared and the read pointer
 * skips the 3-byte command so interpretation continues with the next one. */
static struct PauseCmdResult cutscene_cmd_pause(CutsceneState *cutscene, u32 command_ptr, u32 duration)
{
    struct PauseCmdResult result;

    /* Which of the two script slots this state runs offsets both its flag and its timer. */
    u32 which = cutscene->WhichCutsceneScript;
    u32 pause_flag = which + CUTSCENE_FLAG_SCRIPT_1_PAUSED;
    u32 timer_offset = which + oCutsceneState_CutsceneScript1PauseTimer;

    if (!cutscene_flag_set(pause_flag)) {
        /* Pause not armed yet: raise the flag and fetch the length operand. */
        set_cutscene_flag_CutsceneCmd_pause(pause_flag);

        u32 operand = read_map_script_byte_CutsceneCmd_pause(1);
        if (operand != PAUSE_OPERAND_IMMEDIATE)
            duration = LD8((uintptr_t)cutscene + operand);   /* indexed length held in the state */
        else
            duration = read_map_script_byte_CutsceneCmd_pause(2);   /* escaped: the length byte follows */

        ST8((uintptr_t)cutscene + timer_offset, duration);
    }

    /* Every tick, including the one that armed it, decrements the timer. */
    u8 timer = LD8((uintptr_t)cutscene + timer_offset);
    ST8((uintptr_t)cutscene + timer_offset, timer - 1);

    bool expired = (timer == 0);   /* 0 - 1 underflows: the pause has run out */

    result.timer_offset = timer_offset;
    result.duration = duration;
    result.finished = expired;

    if (expired) {
        /* End the pause and resume with the command after this one. */
        clear_cutscene_flag_CutsceneCmd_pause(pause_flag);
        command_ptr += 3;          /* skip the 3-byte pause command */
    }
    result.command_ptr = command_ptr;

    return result;
}

/* CutsceneCmd_pause(r5 = cutscene state, r7 = script read pointer, r4 = carried pause
 * length) -> nz, r1, r4, r7 */
Next CutsceneCmd_pause(void) {
    struct PauseCmdResult r = cutscene_cmd_pause(G(CutsceneState, R5), R7, R4);
    R1 = r.timer_offset;
    R4 = r.duration;
    R7 = r.command_ptr;
    R0 = r.finished;
    SET_FLAGS_NZ(r.finished);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_long_pause ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_TestCutsceneFlag_result_CutsceneCmd_long_pause;
/* register form: generated wrapper: TestCutsceneFlag has no typed C interface yet */
static inline call_TestCutsceneFlag_result_CutsceneCmd_long_pause call_TestCutsceneFlag_CutsceneCmd_long_pause(u32 r0, CutsceneState *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(TestCutsceneFlag);
    return (call_TestCutsceneFlag_result_CutsceneCmd_long_pause){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

void set_cutscene_flag_bit(CutsceneState *state, u32 flag_index);
/* generated wrapper: SetCutsceneFlag calls its typed function set_cutscene_flag_bit directly (C values, no guest registers) */
static inline void call_SetCutsceneFlag_CutsceneCmd_long_pause(u32 flag_index, CutsceneState *state) {
    set_cutscene_flag_bit(state, flag_index);
}

u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 result; u8 *base; } call_ReadMapScriptByte_result_CutsceneCmd_long_pause;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_CutsceneCmd_long_pause call_ReadMapScriptByte_CutsceneCmd_long_pause(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_CutsceneCmd_long_pause){ result, base };
}

MapScriptHalfword read_map_script_halfword(const u8 *operand);
typedef struct { u32 halfword; u32 low_byte; u8 *value; } call_ReadMapScriptHalfword_result_CutsceneCmd_long_pause;
/* generated wrapper: ReadMapScriptHalfword calls its typed function read_map_script_halfword directly (C values, no guest registers) */
static inline call_ReadMapScriptHalfword_result_CutsceneCmd_long_pause call_ReadMapScriptHalfword_CutsceneCmd_long_pause(u32 r6, u8 *r7) {
    MapScriptHalfword result = read_map_script_halfword(G(u8, (u32)(uintptr_t)r7 + r6));
    return (call_ReadMapScriptHalfword_result_CutsceneCmd_long_pause){ result.halfword, result.low_byte, r7 };
}

typedef struct { u32 r1; } call_ClearCutsceneFlag_result_CutsceneCmd_long_pause;
/* register form: generated wrapper: ClearCutsceneFlag has no typed C interface yet */
static inline call_ClearCutsceneFlag_result_CutsceneCmd_long_pause call_ClearCutsceneFlag_CutsceneCmd_long_pause(u32 r0, CutsceneState *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(ClearCutsceneFlag);
    return (call_ClearCutsceneFlag_result_CutsceneCmd_long_pause){ R1 };
}

/* CutsceneCmd_long_pause (08037740, bn6f map_script_cutscene.s:4158).
 * On the first frame of a pause, sets the pause flag and reads the duration from the map
 * script (a byte index into the state block, or 0xFF followed by an inline halfword).
 * Every frame it counts the timer down. When the timer reaches zero it clears the pause
 * flag and skips the 4-byte operand. */

typedef struct {
    u32 r0, r1, r4, r6, r7;   /* guest registers the command leaves behind */
    u32 flagLhs, flagRhs;     /* CMP operands that reproduce the original C/V flags */
} CutscenePauseResult;

/* Flag index of this script's long-pause flag. */
static u32 pause_flag_index(CutsceneState *state) {
    return (u32)state->WhichCutsceneScript + CUTSCENE_FLAG_SCRIPT_1_PAUSED_LONG;
}

/* State-block offset of this script's pause timer. */
static u32 pause_timer_offset(CutsceneState *state) {
    return ((u32)state->WhichCutsceneScript << 1)
         + oCutsceneState_CutsceneScript1LongPauseTimer;
}

static CutscenePauseResult cutscene_long_pause(CutsceneState *state, u8 *script, u32 r4, u32 r6) {
    CutscenePauseResult out;
    call_TestCutsceneFlag_result_CutsceneCmd_long_pause test;
    call_ReadMapScriptByte_result_CutsceneCmd_long_pause byteRes;
    call_ReadMapScriptHalfword_result_CutsceneCmd_long_pause halfRes;
    u32 offset, timer;

    test = call_TestCutsceneFlag_CutsceneCmd_long_pause(pause_flag_index(state), state);
    if (test.z) {
        /* First frame of this pause: set the flag and read the duration. */
        call_SetCutsceneFlag_CutsceneCmd_long_pause(pause_flag_index(state), state);
        r6 = 1;
        byteRes = call_ReadMapScriptByte_CutsceneCmd_long_pause(r6, script);
        r4 = byteRes.result;
        script = byteRes.base;
        if (r4 == 0xFF) {
            /* Duration is an inline halfword after the index byte. */
            r6 = 2;
            halfRes = call_ReadMapScriptHalfword_CutsceneCmd_long_pause(r6, script);
            r4 = halfRes.halfword;
            r6 = halfRes.low_byte;
            script = halfRes.value;
        } else {
            /* Duration is stored in the state block at the index given by the byte. */
            r4 = LD16((u32)(uintptr_t)state + r4);
        }
        ST16((u32)(uintptr_t)state + pause_timer_offset(state), r4);
    }

    /* Count the pause down by one frame. */
    offset = pause_timer_offset(state);
    timer = LD16((u32)(uintptr_t)state + offset);
    ST16((u32)(uintptr_t)state + offset, (u16)(timer - 1));

    out.r1 = offset;
    out.r4 = r4;
    out.r6 = r6;

    if (timer != 0) {
        /* Still counting. Flags: those of SUBS timer, 1, then r0 = 0. */
        out.r0 = 0;
        out.r7 = (u32)(uintptr_t)script;
        out.flagLhs = timer;
        out.flagRhs = 1;
        return out;
    }

    /* Timer ran out: clear the flag and skip the operand.
     * Flags: those of ADDS script, 4 (CMP script, -4 gives the same C and V), then r0 = 1. */
    call_ClearCutsceneFlag_CutsceneCmd_long_pause(pause_flag_index(state), state);
    out.r0 = 1;
    out.r7 = (u32)(uintptr_t)script + 4;
    out.flagLhs = (u32)(uintptr_t)script;
    out.flagRhs = 0xFFFFFFFC;
    return out;
}

Next CutsceneCmd_long_pause(void) {
    CutscenePauseResult res = cutscene_long_pause(G(CutsceneState, R5), G(u8, R7), R4, R6);
    R0 = res.r0, R1 = res.r1, R4 = res.r4, R6 = res.r6, R7 = res.r7;
    SET_FLAGS_CMP(res.flagLhs, res.flagRhs);
    SET_FLAGS_NZ(res.r0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_wait_chatbox ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* The read byte reaches the typed step through this struct; the adapter then sets R4 from it. */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 map_script_byte; u32 map_script_pos; } call_ReadMapScriptByte_result_CutsceneCmd_wait_chatbox;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_CutsceneCmd_wait_chatbox call_ReadMapScriptByte_CutsceneCmd_wait_chatbox(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_CutsceneCmd_wait_chatbox){ result, (u32)(uintptr_t)base };
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

/* Script command: hold the cutscene while the chatbox is busy.
 * The wait bit and the resume mask of the script byte decide whether the script
 * moves past this command. */
enum {
    SCRIPT_WAIT_FLAG = 0x80,      /* wait bit: clear means nothing to wait for */
    SCRIPT_RESUME_MASK = 0x38,    /* with the wait bit set, any of these bits lets the script move on */
    WAIT_CHATBOX_CMD_LEN = 2      /* bytes the command takes from the script when it finishes */
};

/* Result of one step: whether the command finished, the script position afterward,
 * and the script byte that was read (the adapter leaves it in R4). */
typedef struct {
    u32 advanced;      /* 1 if the command finished, 0 if it keeps waiting */
    u32 script_pos;    /* script position after the command */
    u32 script_byte;   /* script byte read at this position */
} WaitChatboxResult;

static WaitChatboxResult wait_chatbox_step(u8 *script_pos) {
    WaitChatboxResult out;
    call_ReadMapScriptByte_result_CutsceneCmd_wait_chatbox read = call_ReadMapScriptByte_CutsceneCmd_wait_chatbox(1, script_pos);
    bool advance;

    out.script_byte = read.map_script_byte;

    if (call_chatbox_mask_eFlags2009F38(read.map_script_byte & SCRIPT_WAIT_FLAG)) {
        /* Wait bit clear: nothing to wait for, so move past the command. */
        advance = true;
    } else {
        /* Wait bit set: move past the command only if a resume bit is also set. */
        advance = !call_chatbox_mask_eFlags2009F38(read.map_script_byte & SCRIPT_RESUME_MASK);
    }

    if (advance) {
        out.advanced = 1;
        out.script_pos = read.map_script_pos + WAIT_CHATBOX_CMD_LEN;
    } else {
        out.advanced = 0;
        out.script_pos = read.map_script_pos;
    }
    return out;
}

/* CutsceneCmd_wait_chatbox: R7 = script position in, updated script position out;
 * R4 = the script byte read; returns nz from the advance result. */
Next CutsceneCmd_wait_chatbox(void) {
    WaitChatboxResult r = wait_chatbox_step(G(u8, R7));
    R4 = r.script_byte;
    R7 = r.script_pos;
    SET_FLAGS_NZ(r.advanced);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_wait_if_player_sprite_cur_frame_not_equal_maybe ── */
/* Map script command: wait until the player's overworld sprite reaches the animation
 * frame byte stored in the script. The frame byte is consumed. On a match the two-byte
 * operand is also skipped. Returns the match flag, the new script cursor and the frame
 * byte read from the script. The ReadMapScriptByte and sprite-frame wrappers stay as
 * they are: no typed interface exists yet that also returns the advanced cursor. */

#define FRAME_OPERAND_SIZE 2   /* bytes of frame operand skipped on a match */

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 value; u32 cursor; } call_ReadMapScriptByte_result_CutsceneCmd_wait_if_player_sprite_cur_frame_not_equal_maybe;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_CutsceneCmd_wait_if_player_sprite_cur_frame_not_equal_maybe call_ReadMapScriptByte_CutsceneCmd_wait_if_player_sprite_cur_frame_not_equal_maybe(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_CutsceneCmd_wait_if_player_sprite_cur_frame_not_equal_maybe){ result, (u32)(uintptr_t)base };
}

typedef struct { u32 frame, extra1, extra2, extra3, extra4; } call_getOWPlayerSpriteFrameParameters_809E434_result;
/* register form: generated wrapper: getOWPlayerSpriteFrameParameters_809E434 has no typed C interface yet */
static inline call_getOWPlayerSpriteFrameParameters_809E434_result call_getOWPlayerSpriteFrameParameters_809E434(void) {
    GUEST_CALL(getOWPlayerSpriteFrameParameters_809E434);
    return (call_getOWPlayerSpriteFrameParameters_809E434_result){ R0, R1, R2, R3, R5 };
}

typedef struct {
    u32 matched;
    u32 cursor;
    u32 scriptFrame;
} FrameWaitResult;

static FrameWaitResult wait_if_player_frame_matches(u8 *cursor) {
    call_ReadMapScriptByte_result_CutsceneCmd_wait_if_player_sprite_cur_frame_not_equal_maybe script =
        call_ReadMapScriptByte_CutsceneCmd_wait_if_player_sprite_cur_frame_not_equal_maybe(1, cursor);
    call_getOWPlayerSpriteFrameParameters_809E434_result sprite =
        call_getOWPlayerSpriteFrameParameters_809E434();

    FrameWaitResult result;
    result.cursor = script.cursor;
    result.scriptFrame = script.value;
    if (sprite.frame == script.value) {
        result.cursor += FRAME_OPERAND_SIZE;
        result.matched = 1;
    } else {
        result.matched = 0;
    }
    return result;
}

/* Returns r0 = matched (1 or 0), r7 = script cursor, r4 = frame byte read from the script.
 * Flags come from r0 (MOV #imm). */
Next CutsceneCmd_wait_if_player_sprite_cur_frame_not_equal_maybe(void) {
    FrameWaitResult wait = wait_if_player_frame_matches(G(u8, R7));
    R7 = wait.cursor;
    R4 = wait.scriptFrame;
    R0 = wait.matched;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_nop_80377d0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 return_zero_returnZero_809E228(void);
/* generated wrapper: returnZero_809E228 calls its typed function return_zero_returnZero_809E228 directly (C values, no guest registers) */
static inline u32 call_returnZero_809E228(void) {
    return return_zero_returnZero_809E228();
}

/* CutsceneCmd_nop_80377d0: advance the script cursor unless the zero-check halts it.
 * The continue flag is 1 and the cursor advances when the check passes. It is 0 and the
 * cursor is unchanged when the check halts the script. The flags follow the continue flag,
 * as the original's final MOV sets them. */
typedef struct {
    u32 continueScript;   /* 1 = keep running, 0 = halt */
    u32 scriptCursor;
} CutsceneNopResult;

static CutsceneNopResult cutscene_nop(u32 scriptCursor) {
    CutsceneNopResult result;
    u32 zeroCheck = call_returnZero_809E228();   /* always zero, so the script continues */

    if (zeroCheck != 0) {                        /* halt the script */
        result.continueScript = 0;
        result.scriptCursor = scriptCursor;
        return result;
    }
    result.continueScript = 1;
    result.scriptCursor = scriptCursor + 1;
    return result;
}

Next CutsceneCmd_nop_80377d0(void) {
    CutsceneNopResult result = cutscene_nop(R7);
    R0 = result.continueScript;
    R7 = result.scriptCursor;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_wait_screen_fade ── */
struct FadeWaitResult {
    u32 r0;
    u32 r7;
    u32 add_a;
    u32 add_b;
};

/* register form: calls IsScreenFadeActive outside this file, which has no typed C interface yet */
static struct FadeWaitResult query_screen_fade(u32 r7_in) {
    struct FadeWaitResult res;
    GUEST_CALL(IsScreenFadeActive);

    if (!ZERO_FLAG()) {
        /* Fade still running: advance the script pointer, signal "not done" */
        res.r0 = 1;
        res.r7 = r7_in + 1;
        res.add_a = r7_in;
        res.add_b = 1;
    } else {
        /* Fade finished: leave script pointer, signal "done" */
        res.r0 = 0;
        res.r7 = r7_in;
        /* C and V from IsScreenFadeActive are preserved; encode them
         * as ADDS operands so SET_FLAGS_ADD reproduces them exactly. */
        u32 c = cpu.c;
        u32 v = cpu.v;
        if (!c && !v)       { res.add_a = 0;          res.add_b = 0; }
        else if (!c && v)   { res.add_a = 0x40000000; res.add_b = 0x40000000; }
        else if (c && !v)   { res.add_a = 0xFFFFFFFF; res.add_b = 1; }
        else                { res.add_a = 0x80000000; res.add_b = 0x80000000; }
    }
    return res;
}

/* CutsceneCmd_wait_screen_fade: blocks the script while a screen fade is active.
 * While the fade runs, the script counter (r7) advances each frame and the
 * command reports "continue" (r0 = 1).  Once the fade completes, the counter
 * stays put and the command reports "done" (r0 = 0). */
Next CutsceneCmd_wait_screen_fade(void) {
    struct FadeWaitResult res = query_screen_fade(R7);
    R0 = res.r0;
    R7 = res.r7;
    SET_FLAGS_ADD(res.add_a, res.add_b);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_wait_camera_script ── */
/* Result of the camera-script wait check: the updated wait counter, and a flag
 * that is 1 once the camera script has finished and 0 while it is still running. */
typedef struct {
    u32 wait_counter;
    u32 script_finished;
} CameraScriptWaitResult;

/* While the camera script runs, the cutscene does not advance and the wait
 * counter is left alone. Once it has finished, the counter is incremented. */
static CameraScriptWaitResult wait_for_camera_script(CutsceneState *cutscene, u32 wait_counter) {
    CameraScriptWaitResult result;
    if (cutscene->CutsceneCameraScriptActive != 0) {
        result.wait_counter = wait_counter;
        result.script_finished = 0;
        return result;
    }
    result.wait_counter = wait_counter + 1;
    result.script_finished = 1;
    return result;
}

/* CutsceneCmd_wait_camera_script (0x080377F6): the cutscene state and the wait
 * counter come in; the updated counter is returned to the caller, and the flags
 * are set from the script-finished value. */
Next CutsceneCmd_wait_camera_script(void) {
    CameraScriptWaitResult result = wait_for_camera_script(G(CutsceneState, R5), R7);
    R7 = result.wait_counter;
    SET_FLAGS_NZ(result.script_finished);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_wait_var_equal ── */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 value; u8 *cursor; } call_ReadMapScriptByte_result_CutsceneCmd_wait_var_equal;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_CutsceneCmd_wait_var_equal call_ReadMapScriptByte_CutsceneCmd_wait_var_equal(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_CutsceneCmd_wait_var_equal){ result, base };
}

enum {
    WAIT_VAR_EQUAL_INDEX_OFFSET = 1,
    WAIT_VAR_EQUAL_TARGET_OFFSET = 2,
    WAIT_VAR_EQUAL_COMMAND_SIZE = 3
};

typedef struct {
    u32 target;
    u32 cursor;
    u32 matched;
} WaitVarEqualResult;

/* Keep polling the script variable until it matches the target. */
static WaitVarEqualResult cutscene_wait_var_equal(const u8 *variables, u8 *cursor) {
    call_ReadMapScriptByte_result_CutsceneCmd_wait_var_equal index_read =
        call_ReadMapScriptByte_CutsceneCmd_wait_var_equal(WAIT_VAR_EQUAL_INDEX_OFFSET, cursor);
    u32 current_value = variables[index_read.value];

    call_ReadMapScriptByte_result_CutsceneCmd_wait_var_equal target_read =
        call_ReadMapScriptByte_CutsceneCmd_wait_var_equal(WAIT_VAR_EQUAL_TARGET_OFFSET, index_read.cursor);

    WaitVarEqualResult result;
    result.target = target_read.value;
    result.cursor = (uintptr_t)target_read.cursor;

    /* Advance past the command only when the variable matches. */
    if (current_value == result.target) {
        result.cursor += WAIT_VAR_EQUAL_COMMAND_SIZE;
        result.matched = 1;
    } else {
        result.matched = 0;
    }

    return result;
}

Next CutsceneCmd_wait_var_equal(void) {
    WaitVarEqualResult result = cutscene_wait_var_equal(G(u8, R5), G(u8, R7));
    R4 = result.target;
    R7 = result.cursor;
    R0 = result.matched;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_wait_cutscene_process ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r7; } call_ReadMapScriptByte_result_CutsceneCmd_wait_cutscene_process;
/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_CutsceneCmd_wait_cutscene_process call_ReadMapScriptByte_CutsceneCmd_wait_cutscene_process(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_CutsceneCmd_wait_cutscene_process){ R4, R7 };
}

/* Cutscene opcode that ends a wait. */
#define SCRIPT_OP_END_CUTSCENE 0x11

typedef struct {
    u32 done;    /* 1 when the end opcode was reached, else 0 */
    u32 cursor;  /* script cursor (r7) after this step */
} CutsceneWaitResult;

static CutsceneWaitResult cutscene_wait_step(CutsceneState *script_base, u32 cursor) {
    /* ReadMapScriptByte(r6 = 1, r7 = cursor) leaves the opcode pointer offset in r4
     * and the cursor it settled on in r7. */
    call_ReadMapScriptByte_result_CutsceneCmd_wait_cutscene_process scan = call_ReadMapScriptByte_CutsceneCmd_wait_cutscene_process(1, cursor);
    u8 *opcode_ptr = G(u8, LD32((u32)(uintptr_t)script_base + scan.r4));
    u32 opcode = *opcode_ptr;

    CutsceneWaitResult out;
    if (opcode == SCRIPT_OP_END_CUTSCENE) {
        /* Step past the 2-byte opcode and report the wait as finished. */
        out.done = 1;
        out.cursor = scan.r7 + 2;
    } else {
        out.done = 0;
        out.cursor = scan.r7;
    }
    return out;
}

/* CutsceneCmd_wait_cutscene_process(r5 = script base, r7 = cursor)
 * Returns r0 = 1 (cursor advanced) when the end opcode is reached, else 0. */
Next CutsceneCmd_wait_cutscene_process(void) {
    CutsceneWaitResult w = cutscene_wait_step(G(CutsceneState, R5), R7);
    R7 = w.cursor;
    SET_FLAGS_NZ(w.done);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_wait_if_eStruct200a6a0_initialized ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_Is_eStruct200a6a0_Initialized_result;
/* register form: generated wrapper: Is_eStruct200a6a0_Initialized has no typed C interface yet */
static inline call_Is_eStruct200a6a0_Initialized_result call_Is_eStruct200a6a0_Initialized(void) {
    GUEST_CALL(Is_eStruct200a6a0_Initialized);
    return (call_Is_eStruct200a6a0_Initialized_result){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

enum {
    CUTSCENE_CMD_WAIT = 0,     /* stay on this command */
    CUTSCENE_CMD_CONTINUE_CutsceneCmd_wait_if_eStruct200a6a0_initialized = 1  /* go on to the next command */
};

/* register form: C and V must come from the script pointer increment (ADD) only when the
 * command advances, and keep the callee's values while it waits, so they are set on that
 * path alone. */
static void set_script_advance_flags_CutsceneCmd_wait_if_eStruct200a6a0_initialized(u32 script) {
    SET_FLAGS_ADD(script, 1);
}

/* Cutscene command: hold the script while eStruct200a6a0 is initialized (in use);
 * once it is not, step past the one-byte command. */
static u32 wait_while_struct200a6a0_initialized(u32 *script) {
    if (!call_Is_eStruct200a6a0_Initialized().z)
        return CUTSCENE_CMD_WAIT;

    set_script_advance_flags_CutsceneCmd_wait_if_eStruct200a6a0_initialized(*script);
    *script += 1;
    return CUTSCENE_CMD_CONTINUE_CutsceneCmd_wait_if_eStruct200a6a0_initialized;
}

/* CutsceneCmd_wait_if_eStruct200a6a0_initialized(r7 = script pointer) -> r0, r7, flags */
Next CutsceneCmd_wait_if_eStruct200a6a0_initialized(void) {
    u32 script = R7;
    R0 = wait_while_struct200a6a0_initialized(&script);
    R7 = script;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_wait_if_in_pet_menu ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; bool z, n; } call_TestPETMenuDataFlag_result;
/* register form: generated wrapper: TestPETMenuDataFlag has no typed C interface yet */
static inline call_TestPETMenuDataFlag_result call_TestPETMenuDataFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestPETMenuDataFlag);
    return (call_TestPETMenuDataFlag_result){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Result of CutsceneCmd_wait_if_in_pet_menu: r0 is the command's status
 * (1 = counter advanced, 0 = blocked by the PET menu), r7 is the new counter. */
typedef struct {
    u32 status;
    u32 counter;
} WaitIfPetMenuResult;

/* Advance the cutscene counter only while the PET menu is closed.
 * TestPETMenuDataFlag leaves Z clear while the PET menu is open. */
static WaitIfPetMenuResult cutscene_wait_if_in_pet_menu(u32 counter) {
    WaitIfPetMenuResult result;
    bool in_pet_menu = !call_TestPETMenuDataFlag(1).z;

    if (in_pet_menu) {
        result.status = 0;
        result.counter = counter;
    } else {
        result.status = 1;
        result.counter = counter + 1;
    }
    return result;
}

/* CutsceneCmd_wait_if_in_pet_menu(r7 = counter) -> r0 = status, r7 = counter */
Next CutsceneCmd_wait_if_in_pet_menu(void) {
    WaitIfPetMenuResult result = cutscene_wait_if_in_pet_menu(R7);
    R0 = result.status;
    R7 = result.counter;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_wait_if_flag_clear ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r6, r7; } call_ReadMapScriptHalfword_result_CutsceneCmd_wait_if_flag_clear;
/* register form: generated wrapper: ReadMapScriptHalfword has no typed C interface yet */
static inline call_ReadMapScriptHalfword_result_CutsceneCmd_wait_if_flag_clear call_ReadMapScriptHalfword_CutsceneCmd_wait_if_flag_clear(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptHalfword);
    return (call_ReadMapScriptHalfword_result_CutsceneCmd_wait_if_flag_clear){ R4, R6, R7 };
}

typedef struct { u32 r1, r3; bool z, n, c, v; } call_TestEventFlag_result_CutsceneCmd_wait_if_flag_clear;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result_CutsceneCmd_wait_if_flag_clear call_TestEventFlag_CutsceneCmd_wait_if_flag_clear(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result_CutsceneCmd_wait_if_flag_clear){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Operands (a, b) of an ADD whose carry flag is c and overflow flag is v.
 * Only C and V are wanted; the caller sets N and Z separately. */
static void add_operands_for_cv(bool c, bool v, u32 *a, u32 *b) {
    if (!c && !v) {
        *a = 0;
        *b = 0;
    } else if (c && !v) {
        *a = 0xFFFFFFFFu;          /* unsigned wrap, no signed overflow */
        *b = 1;
    } else if (!c && v) {
        *a = 0x7FFFFFFFu;          /* signed overflow, no unsigned wrap */
        *b = 1;
    } else {
        *a = 0x80000000u;          /* both carry and signed overflow */
        *b = 0x80000000u;
    }
}

typedef struct {
    u32 result;          /* 1 = flag set (command consumed), 0 = flag clear */
    u32 new_script_ptr;  /* script pointer after this command */
    u32 flags_add_a;     /* ADD operands that reproduce C and V */
    u32 flags_add_b;
} CutsceneWaitResult_CutsceneCmd_wait_if_flag_clear;

static CutsceneWaitResult_CutsceneCmd_wait_if_flag_clear cutscene_wait_if_flag_clear(u32 script_ptr) {
    CutsceneWaitResult_CutsceneCmd_wait_if_flag_clear out;
    call_ReadMapScriptHalfword_result_CutsceneCmd_wait_if_flag_clear read = call_ReadMapScriptHalfword_CutsceneCmd_wait_if_flag_clear(1, script_ptr);
    call_TestEventFlag_result_CutsceneCmd_wait_if_flag_clear flag = call_TestEventFlag_CutsceneCmd_wait_if_flag_clear(read.r4);

    if (flag.z) {
        /* Flag clear: result 0, pointer unchanged. The last flag-setting
         * op was TestEventFlag, so C and V come from it. */
        out.result = 0;
        out.new_script_ptr = read.r7;
        add_operands_for_cv(flag.c, flag.v, &out.flags_add_a, &out.flags_add_b);
    } else {
        /* Flag set: skip 3 bytes. The last flag-setting op is ADDS r7, #3,
         * so C and V are those of that add. */
        out.result = 1;
        out.new_script_ptr = read.r7 + 3;
        out.flags_add_a = read.r7;
        out.flags_add_b = 3;
    }
    return out;
}

/* CutsceneCmd_wait_if_flag_clear: r7 = script pointer -> r0 = result, r7 = new pointer */
Next CutsceneCmd_wait_if_flag_clear(void) {
    CutsceneWaitResult_CutsceneCmd_wait_if_flag_clear res = cutscene_wait_if_flag_clear(R7);
    R0 = res.result;
    R7 = res.new_script_ptr;
    SET_FLAGS_ADD(res.flags_add_a, res.flags_add_b);  /* sets C and V */
    SET_FLAGS_NZ(R0);                                 /* N and Z from the result */
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_wait_if_flag_set ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r6, r7; } call_ReadMapScriptHalfword_result_CutsceneCmd_wait_if_flag_set;
/* register form: generated wrapper: ReadMapScriptHalfword has no typed C interface yet */
static inline call_ReadMapScriptHalfword_result_CutsceneCmd_wait_if_flag_set call_ReadMapScriptHalfword_CutsceneCmd_wait_if_flag_set(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptHalfword);
    return (call_ReadMapScriptHalfword_result_CutsceneCmd_wait_if_flag_set){ R4, R6, R7 };
}

typedef struct { u32 r1, r3; bool z, n, c, v; } call_TestEventFlag_result_CutsceneCmd_wait_if_flag_set;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result_CutsceneCmd_wait_if_flag_set call_TestEventFlag_CutsceneCmd_wait_if_flag_set(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result_CutsceneCmd_wait_if_flag_set){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* CutsceneCmd_wait_if_flag_set (0x08037880): reads a flag id (u16) from the script,
 * tests it, and skips the 3-byte command when the flag is clear.
 * The flags the original leaves behind come from its last flag-setting instruction
 * on the path taken. They are expressed as the operands of an ADD with the same
 * carry and overflow, so the adapter can set them without branching. */

typedef struct {
    u32 a;
    u32 b;
} AddOperands;

typedef struct {
    u32 result;             /* r0: 1 if the flag is clear (command skipped), 0 if set */
    u32 script_pos;         /* r7: script read position afterwards */
    AddOperands flags_as_add; /* ADD operands whose C and V match the original's */
} CutsceneWaitResult_CutsceneCmd_wait_if_flag_set;

/* Operands of an ADD whose carry-out and signed overflow equal the given values. */
static AddOperands add_operands_for_cv_CutsceneCmd_wait_if_flag_set(bool carry, bool overflow) {
    AddOperands op;
    if (!carry && !overflow) {
        op.a = 0x00000000; op.b = 0x00000000;
    } else if (carry && !overflow) {
        op.a = 0xFFFFFFFF; op.b = 0x00000001;
    } else if (!carry && overflow) {
        op.a = 0x7FFFFFFF; op.b = 0x00000001;
    } else {
        op.a = 0x80000000; op.b = 0x80000000;
    }
    return op;
}

static CutsceneWaitResult_CutsceneCmd_wait_if_flag_set cutscene_wait_if_flag_set(u32 script_pos) {
    CutsceneWaitResult_CutsceneCmd_wait_if_flag_set out;

    /* Read the flag id that follows the command, then test it. */
    call_ReadMapScriptHalfword_result_CutsceneCmd_wait_if_flag_set read = call_ReadMapScriptHalfword_CutsceneCmd_wait_if_flag_set(1, script_pos);
    call_TestEventFlag_result_CutsceneCmd_wait_if_flag_set test = call_TestEventFlag_CutsceneCmd_wait_if_flag_set(read.r4);

    if (!test.z) {
        /* Flag set: return 0 at the current script position.
         * The last flag-setting instruction was the test, so C and V come from it. */
        out.result = 0;
        out.script_pos = read.r7;
        out.flags_as_add = add_operands_for_cv_CutsceneCmd_wait_if_flag_set(test.c, test.v);
    } else {
        /* Flag clear: skip the 3-byte command and return 1.
         * The last flag-setting instruction was the ADDS that advanced the script. */
        out.result = 1;
        out.script_pos = read.r7 + 3;
        out.flags_as_add.a = read.r7;
        out.flags_as_add.b = 3;
    }
    return out;
}

/* Thin adapter: r7 = script position in, r0 = result and r7 = new position out. */
Next CutsceneCmd_wait_if_flag_set(void) {
    CutsceneWaitResult_CutsceneCmd_wait_if_flag_set w = cutscene_wait_if_flag_set(R7);
    R0 = w.result;
    R7 = w.script_pos;
    SET_FLAGS_ADD(w.flags_as_add.a, w.flags_as_add.b);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_wait_if_scenario_effect_state_initialized ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_Is_eScenarioEffectState2000780_Initialized_result;
/* register form: generated wrapper: Is_eScenarioEffectState2000780_Initialized has no typed C interface yet */
static inline call_Is_eScenarioEffectState2000780_Initialized_result call_Is_eScenarioEffectState2000780_Initialized(void) {
    GUEST_CALL(Is_eScenarioEffectState2000780_Initialized);
    return (call_Is_eScenarioEffectState2000780_Initialized_result){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Cutscene command: advance to the next script byte once the scenario effect state is
 * not yet initialized. Returns 1 when the script pointer advanced, 0 while it is
 * initialized (the command stays current and is run again). */
static u32 wait_if_scenario_effect_state_initialized(u32 *script_ptr) {
    /* Z clear: the effect state is still initialized */
    if (!call_Is_eScenarioEffectState2000780_Initialized().z)
        return 0;

    /* register form: C and V come from this pointer increment on this path only and must
     * stay untouched on the waiting path, which the branch-free adapter cannot express. */
    SET_FLAGS_ADD(*script_ptr, 1);
    *script_ptr += 1;
    return 1;
}

/* CutsceneCmd_wait_if_scenario_effect_state_initialized(r7 = script pointer) -> r0, r7, nzcv */
Next CutsceneCmd_wait_if_scenario_effect_state_initialized(void) {
    u32 script_ptr = R7;
    R0 = wait_if_scenario_effect_state_initialized(&script_ptr);
    R7 = script_ptr;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_wait_if_eStruct2001010_initialized ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_Is_eStruct2001010_Initialized_result;
/* register form: generated wrapper: Is_eStruct2001010_Initialized has no typed C interface yet */
static inline call_Is_eStruct2001010_Initialized_result call_Is_eStruct2001010_Initialized(void) {
    GUEST_CALL(Is_eStruct2001010_Initialized);
    return (call_Is_eStruct2001010_Initialized_result){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: the script-pointer advance is an ADD whose C and V results the
 * caller can see, and they must change only on the path that advances. */
static void set_script_advance_flags(u32 script) {
    SET_FLAGS_ADD(script, 1);
}

/* Cutscene command: hold the script while eStruct2001010 is initialized.
 * Once it is not, step past this one-byte command.
 * Returns 1 if the script advanced, 0 if it is still waiting. */
static u32 wait_while_struct2001010_initialized(u32 *script) {
    if (!call_Is_eStruct2001010_Initialized().z)
        return 0;

    set_script_advance_flags(*script);
    *script += 1;
    return 1;
}

/* CutsceneCmd_wait_if_eStruct2001010_initialized(r7 = script pointer) -> r0, r7, nz, c, v */
Next CutsceneCmd_wait_if_eStruct2001010_initialized(void) {
    u32 script = R7;
    R0 = wait_while_struct2001010_initialized(&script);
    R7 = script;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_cutscene_end ── */
/* CutsceneCmd_cutscene_end: the cutscene-end command does nothing but return 0.
 * Returns r0 = 0; the adapter sets N/Z from that value. */
static u32 cutscene_end_result(void) {
    return 0;
}

/* CutsceneCmd_cutscene_end: 080378BE-080378C2 THUMB */
Next CutsceneCmd_cutscene_end(void) {
    R0 = cutscene_end_result();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_spawn_cutscene_process ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
MapScriptWord map_script_word_at(u32 offset, u32 script);
typedef struct { u32 word; u8 *cursor; } call_ReadMapScriptWord_result_CutsceneCmd_spawn_cutscene_process;
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline call_ReadMapScriptWord_result_CutsceneCmd_spawn_cutscene_process call_ReadMapScriptWord_CutsceneCmd_spawn_cutscene_process(u32 offset, u8 *script) {
    MapScriptWord result = map_script_word_at(offset, (u32)(uintptr_t)script);
    return (call_ReadMapScriptWord_result_CutsceneCmd_spawn_cutscene_process){ result.word, script };
}

u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 byte; u32 cursor; } call_ReadMapScriptByte_result_CutsceneCmd_spawn_cutscene_process;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_CutsceneCmd_spawn_cutscene_process call_ReadMapScriptByte_CutsceneCmd_spawn_cutscene_process(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_CutsceneCmd_spawn_cutscene_process){ result, (u32)(uintptr_t)base };
}

typedef struct { u32 leftover; } call_ClearCutsceneFlag_result_CutsceneCmd_spawn_cutscene_process;
/* register form: generated wrapper: ClearCutsceneFlag has no typed C interface yet */
static inline call_ClearCutsceneFlag_result_CutsceneCmd_spawn_cutscene_process call_ClearCutsceneFlag_CutsceneCmd_spawn_cutscene_process(u32 r0, CutsceneState *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(ClearCutsceneFlag);
    return (call_ClearCutsceneFlag_result_CutsceneCmd_spawn_cutscene_process){ R1 };
}

/* CutsceneCmd_spawn_cutscene_process: 080378C2-080378EE THUMB, bn6f map_script_cutscene.s:4393
 *
 * Reads the new script's start address and which script position field it goes in,
 * stores it there, clears the two pause flags for that script slot,
 * and advances the script cursor past the command. */

/* Layout of the command: opcode, position field offset (byte), script start (word). */
enum {
    SPAWN_CMD_FIELD_OFFSET_ARG = 1,
    SPAWN_CMD_SCRIPT_START_ARG = 2,
    SPAWN_CMD_SIZE = 6
};

typedef struct {
    u32 script_index;
    u32 cursor;
} SpawnCutsceneResult;

static SpawnCutsceneResult spawn_cutscene_process(CutsceneState *state, CutsceneState *state_addr, u8 *script_cursor) {
    call_ReadMapScriptWord_result_CutsceneCmd_spawn_cutscene_process start_read =
        call_ReadMapScriptWord_CutsceneCmd_spawn_cutscene_process(SPAWN_CMD_SCRIPT_START_ARG, script_cursor);
    u32 script_start = start_read.word;

    call_ReadMapScriptByte_result_CutsceneCmd_spawn_cutscene_process field_read =
        call_ReadMapScriptByte_CutsceneCmd_spawn_cutscene_process(SPAWN_CMD_FIELD_OFFSET_ARG, start_read.cursor);

    /* The command names one of the consecutive script position fields. */
    u32 script_index = (field_read.byte - offsetof(struct CutsceneState, CutsceneScriptPos)) >> 2;
    (&state->CutsceneScriptPos)[script_index] = script_start;

    /* Unpause this script slot (short and long pause timers). */
    call_ClearCutsceneFlag_CutsceneCmd_spawn_cutscene_process(script_index + CUTSCENE_FLAG_SCRIPT_1_PAUSED, state_addr);
    call_ClearCutsceneFlag_CutsceneCmd_spawn_cutscene_process(script_index + CUTSCENE_FLAG_SCRIPT_1_PAUSED_LONG, state_addr);

    SpawnCutsceneResult result;
    result.script_index = script_index;
    result.cursor = field_read.cursor + SPAWN_CMD_SIZE;
    return result;
}

/* CutsceneCmd_spawn_cutscene_process(r5 = cutscene state base, r7 = script cursor) -> r4, r7 */
Next CutsceneCmd_spawn_cutscene_process(void) {
    SpawnCutsceneResult result = spawn_cutscene_process(G(CutsceneState, R5), G(CutsceneState, R5), G(u8, R7));
    R4 = result.script_index;
    R7 = result.cursor;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_kill_cutscene_process ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 result; u32 base; } call_ReadMapScriptByte_result_CutsceneCmd_kill_cutscene_process;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_CutsceneCmd_kill_cutscene_process call_ReadMapScriptByte_CutsceneCmd_kill_cutscene_process(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_CutsceneCmd_kill_cutscene_process){ result, (u32)(uintptr_t)base };
}

/* Map-script cutscene command "kill cutscene process": reads one operand byte
 * from the cutscene script (the index of the cutscene process slot to kill),
 * then points that slot at DummyCutsceneScript — a script that ends at once,
 * so the process stops running. Afterwards the script position moves past the
 * operand byte. */
typedef struct {
    u32 slot_index;  /* process slot whose script was replaced      -> r4 */
    u32 script_pos;  /* script position after the operand byte      -> r7 */
    u32 result;      /* constant 1 the original leaves in r0; the NZ flags describe it */
} KillCutsceneResult;

static KillCutsceneResult kill_cutscene_process(CutsceneState *process_table, u8 *script_pos) {
    KillCutsceneResult res;

    /* Fetch the operand byte: ReadMapScriptByte reports the byte in r4 and
     * the position after it in r7 (it leaves r0/r5/r7 alone for this call;
     * the 1 is the fixed selector the original always passes in r6). */
    call_ReadMapScriptByte_result_CutsceneCmd_kill_cutscene_process operand =
        call_ReadMapScriptByte_CutsceneCmd_kill_cutscene_process(1, script_pos);

    /* Point the selected process slot at the dummy (immediately-ending) script. */
    ST32((u32)(uintptr_t)process_table + operand.result, A_DummyCutsceneScript);

    res.slot_index = operand.result;
    res.script_pos = operand.base + 2;
    res.result = 1;
    return res;
}

/* CutsceneCmd_kill_cutscene_process(r5 = process table, r7 = script position)
 * -> nz, r4 = slot index, r7 = advanced script position */
Next CutsceneCmd_kill_cutscene_process(void) {
    KillCutsceneResult res = kill_cutscene_process(G(CutsceneState, R5), G(u8, R7));
    R4 = res.slot_index;
    R7 = res.script_pos;
    SET_FLAGS_NZ(res.result);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_set_cutscene_skip_script ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
MapScriptWord map_script_word_at(u32 offset, u32 script);
typedef struct { u32 word; u32 cursor; } call_ReadMapScriptWord_result_CutsceneCmd_set_cutscene_skip_script;
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline call_ReadMapScriptWord_result_CutsceneCmd_set_cutscene_skip_script call_ReadMapScriptWord_CutsceneCmd_set_cutscene_skip_script(u32 offset, u32 script) {
    MapScriptWord result = map_script_word_at(offset, script);
    return (call_ReadMapScriptWord_result_CutsceneCmd_set_cutscene_skip_script){ result.word, script };
}

/* Size of the set-cutscene-skip-script command in the map script stream, in bytes. */
enum { SET_SKIP_SCRIPT_CMD_BYTES = 5 };

/* CutsceneCmd_set_cutscene_skip_script (08037904): sets the script to run after a cutscene skip.
 * Reads a script word with ReadMapScriptWord(1, script pointer), stores it in the cutscene
 * state, and advances the script pointer past the command. */
typedef struct {
    u32 script_word;   /* script word read */
    u32 script_ptr;    /* script pointer after the command */
} CutsceneSkipScriptResult;

static CutsceneSkipScriptResult set_cutscene_skip_script(CutsceneState *cutscene_state, u32 script_ptr) {
    call_ReadMapScriptWord_result_CutsceneCmd_set_cutscene_skip_script script_read = call_ReadMapScriptWord_CutsceneCmd_set_cutscene_skip_script(1, script_ptr);

    cutscene_state->CutsceneScriptAfterCutsceneSkip = script_read.word;

    CutsceneSkipScriptResult result;
    result.script_word = script_read.word;
    result.script_ptr = script_read.cursor + SET_SKIP_SCRIPT_CMD_BYTES;
    return result;
}

/* Thin adapter: r5 = cutscene state, r7 = script pointer. Returns r4 and r7; flags from r0 = 1. */
Next CutsceneCmd_set_cutscene_skip_script(void) {
    CutsceneSkipScriptResult result = set_cutscene_skip_script(G(CutsceneState, R5), R7);
    R4 = result.script_word;
    R7 = result.script_ptr;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_jump_if_var_equal ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 result; u8 *base; } call_ReadMapScriptByte_result_CutsceneCmd_jump_if_var_equal;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_CutsceneCmd_jump_if_var_equal call_ReadMapScriptByte_CutsceneCmd_jump_if_var_equal(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_CutsceneCmd_jump_if_var_equal){ result, base };
}

MapScriptWord map_script_word_at(u32 offset, u32 script);
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline u8 *call_ReadMapScriptWord_CutsceneCmd_jump_if_var_equal(u32 offset, u32 script) {
    return G(u8, map_script_word_at(offset, script).word);
}

/* Byte offsets of the operands after the command opcode. */
enum {
    OPERAND_VAR_INDEX_OFFSET = 1,     /* byte: script variable index */
    OPERAND_COMPARE_VALUE_OFFSET = 2, /* byte: value to compare against */
    OPERAND_JUMP_TARGET_OFFSET = 3,   /* word: jump destination */
    OPERAND_BLOCK_BYTES = 7,          /* whole command length when not jumping */
};

/* CutsceneCmd_jump_if_var_equal (0x08037914): compare a map variable with a byte.
 * Operands at the cursor: byte var index, byte compare value, word jump target.
 * The target word is read only when the values match. On a match the cursor
 * moves to the target; otherwise it skips the 7-byte operand block.
 * Returns the compare byte and the new cursor. */
typedef struct {
    u32 compare_value;
    u8 *cursor;
} CutsceneJumpResult_CutsceneCmd_jump_if_var_equal;

static CutsceneJumpResult_CutsceneCmd_jump_if_var_equal cutscene_jump_if_var_equal(u8 *var_table, u8 *script) {
    CutsceneJumpResult_CutsceneCmd_jump_if_var_equal result;

    /* Read the variable index, then the value to compare against.
     * The script stream has no struct type yet, so it is passed as a byte pointer. */
    call_ReadMapScriptByte_result_CutsceneCmd_jump_if_var_equal index_read =
        call_ReadMapScriptByte_CutsceneCmd_jump_if_var_equal(OPERAND_VAR_INDEX_OFFSET, script);
    u32 var_index = index_read.result;
    script = (u8 *)(uintptr_t)index_read.base;

    call_ReadMapScriptByte_result_CutsceneCmd_jump_if_var_equal value_read =
        call_ReadMapScriptByte_CutsceneCmd_jump_if_var_equal(OPERAND_COMPARE_VALUE_OFFSET, script);
    u32 expected = value_read.result;
    script = (u8 *)(uintptr_t)value_read.base;

    u32 current = var_table[var_index];

    if (current != expected) {
        /* Not equal: skip the whole operand block. */
        result.compare_value = expected;
        result.cursor = script + OPERAND_BLOCK_BYTES;
        return result;
    }

    /* Equal: the cursor jumps to the target word. */
    u8 *jump_target = call_ReadMapScriptWord_CutsceneCmd_jump_if_var_equal(
        OPERAND_JUMP_TARGET_OFFSET, (uintptr_t)script);
    result.compare_value = (uintptr_t)jump_target;
    result.cursor = (u8 *)(uintptr_t)jump_target;
    return result;
}

/* Thin adapter: r5 = variable table, r7 = script cursor. Sets nz from r0 = 1. */
Next CutsceneCmd_jump_if_var_equal(void) {
    CutsceneJumpResult_CutsceneCmd_jump_if_var_equal result = cutscene_jump_if_var_equal(G(u8, R5), G(u8, R7));
    R4 = result.compare_value;
    R7 = (u32)(uintptr_t)result.cursor;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_jump_if_battle_result_equals ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 value; u32 cursor; } call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_battle_result_equals;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_battle_result_equals call_ReadMapScriptByte_MapScriptCutsceneCmd_jump_if_battle_result_equals(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_battle_result_equals){ result, (u32)(uintptr_t)base };
}

typedef struct { u32 battle_result; u32 aux; } call_eStruct200A008_getBattleResult_result_MapScriptCutsceneCmd_jump_if_battle_result_equals;
/* register form: generated wrapper: eStruct200A008_getBattleResult has no typed C interface yet */
static inline call_eStruct200A008_getBattleResult_result_MapScriptCutsceneCmd_jump_if_battle_result_equals call_eStruct200A008_getBattleResult_MapScriptCutsceneCmd_jump_if_battle_result_equals(void) {
    GUEST_CALL(eStruct200A008_getBattleResult);
    return (call_eStruct200A008_getBattleResult_result_MapScriptCutsceneCmd_jump_if_battle_result_equals){ R0, R1 };
}

MapScriptWord map_script_word_at(u32 offset, u32 script);
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline u32 call_ReadMapScriptWord_MapScriptCutsceneCmd_jump_if_battle_result_equals(u32 offset, u32 script) {
    return map_script_word_at(offset, script).word;
}

/* MapScriptCutsceneCmd_jump_if_battle_result_equals: 0803793A-0803795C THUMB, bn6f map_script_cutscene.s:4504
 * Reads a map-script byte and compares a battle-result value against it. On a match,
 * reads a script word and resumes from it. Otherwise skips the jump operand.
 * Always sets the flags as for the value 1. */
enum {
    MAP_SCRIPT_READ_BYTE_SIZE = 1,
    MAP_SCRIPT_READ_WORD_SIZE = 2,
    JUMP_OPERAND_BYTES = 6,
};

typedef struct {
    u32 value;
    u32 script_pos;
} BattleResultJumpState;

static BattleResultJumpState jump_if_battle_result_equals(u8 *script_pos) {
    BattleResultJumpState out;
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_battle_result_equals byte_cmd = call_ReadMapScriptByte_MapScriptCutsceneCmd_jump_if_battle_result_equals(MAP_SCRIPT_READ_BYTE_SIZE, script_pos);
    u32 battle_result = call_eStruct200A008_getBattleResult_MapScriptCutsceneCmd_jump_if_battle_result_equals().battle_result;

    if (battle_result == byte_cmd.value) {
        /* Match: the script position comes from the word that follows. */
        u32 word = call_ReadMapScriptWord_MapScriptCutsceneCmd_jump_if_battle_result_equals(MAP_SCRIPT_READ_WORD_SIZE, byte_cmd.cursor);
        out.value = word;
        out.script_pos = word;
    } else {
        /* No match: skip past the jump operand. */
        out.value = byte_cmd.value;
        out.script_pos = byte_cmd.cursor + JUMP_OPERAND_BYTES;
    }
    return out;
}

Next MapScriptCutsceneCmd_jump_if_battle_result_equals(void) {
    BattleResultJumpState state = jump_if_battle_result_equals(G(u8, R7));
    R4 = state.value;
    R7 = state.script_pos;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_jump_if_battle_result_not_equal ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* Operand positions passed to ReadMapScriptByte / ReadMapScriptWord, relative to the cursor. */
enum {
    SCRIPT_OPERAND_EXPECTED_RESULT = 1,
    SCRIPT_OPERAND_JUMP_TARGET = 2,
};
/* Bytes skipped when the result matches: the fallback jump target word is passed over. */
#define RESULT_MATCH_SKIP_BYTES 6

u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 expected_result; u8 *cursor; } call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_battle_result_not_equal;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_battle_result_not_equal call_ReadMapScriptByte_MapScriptCutsceneCmd_jump_if_battle_result_not_equal(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_battle_result_not_equal){ result, base };
}

BattleResultRead read_battle_result(void);
/* generated wrapper: eStruct200A008_getBattleResult calls its typed function read_battle_result directly (C values, no guest registers) */
static inline u32 call_eStruct200A008_getBattleResult(void) {
    return read_battle_result().result;
}

MapScriptWord map_script_word_at(u32 offset, u32 script);
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline u32 call_ReadMapScriptWord_MapScriptCutsceneCmd_jump_if_battle_result_not_equal(u32 offset, u32 script) {
    return map_script_word_at(offset, script).word;
}

/* MapScriptCutsceneCmd_jump_if_battle_result_not_equal: 0803795C-0803797E THUMB, bn6f map_script_cutscene.s:4527.
 * Reads a byte from the script and compares it with the battle result. If they differ,
 * the cursor moves to the word that follows. If they match, the cursor skips 6 bytes.
 * Takes the script cursor, returns the new cursor. */
static u32 map_script_jump_if_battle_result_not_equal(u8 *cursor) {
    /* Read the expected result byte, and the cursor after it. */
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_battle_result_not_equal expected = call_ReadMapScriptByte_MapScriptCutsceneCmd_jump_if_battle_result_not_equal(SCRIPT_OPERAND_EXPECTED_RESULT, cursor);
    u32 expected_result = expected.expected_result;
    cursor = expected.cursor;

    u32 battle_result = call_eStruct200A008_getBattleResult();

    if (battle_result == expected_result)
        return (uintptr_t)cursor + RESULT_MATCH_SKIP_BYTES;   /* Skip the fallback jump target */

    /* Not equal: read the jump target word and continue there. */
    u32 target = call_ReadMapScriptWord_MapScriptCutsceneCmd_jump_if_battle_result_not_equal(SCRIPT_OPERAND_JUMP_TARGET, (uintptr_t)cursor);
    return target;
}

/* MapScriptCutsceneCmd_jump_if_battle_result_not_equal(r7 = script cursor) -> r7 */
Next MapScriptCutsceneCmd_jump_if_battle_result_not_equal(void) {
    R7 = map_script_jump_if_battle_result_not_equal(G(u8, R7));
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_jump_if_current_navi_equals ── */
/* Script layout: [cmd][u8 navi][u32 destination]. */
enum {
    DEST_WORD_OFFSET = 2,   /* destination word, offset from the command byte */
    JUMP_CMD_SIZE = 6,      /* whole command: cmd + navi byte + destination word */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 value; u32 cursor; } call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_current_navi_equals;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_current_navi_equals call_ReadMapScriptByte_MapScriptCutsceneCmd_jump_if_current_navi_equals(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_current_navi_equals){ result, (u32)(uintptr_t)base };
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi(void) {
    return read_cur_pet_navi().navi;
}

MapScriptWord map_script_word_at(u32 offset, u32 script);
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline u32 call_ReadMapScriptWord_MapScriptCutsceneCmd_jump_if_current_navi_equals(u32 offset, u32 script) {
    return map_script_word_at(offset, script).word;
}

/* Map script command: jump_if_current_navi_equals navi, destination
 * Script layout: [cmd][u8 navi][u32 destination]. Returns the next script position:
 * the destination if the current PET navi matches, else the following command. */
static u32 jump_if_current_navi_equals(u8 *script) {
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_current_navi_equals navi_read = call_ReadMapScriptByte_MapScriptCutsceneCmd_jump_if_current_navi_equals(1, script);

    if (call_GetCurPETNavi() == navi_read.value)
        return call_ReadMapScriptWord_MapScriptCutsceneCmd_jump_if_current_navi_equals(DEST_WORD_OFFSET, navi_read.cursor);

    return navi_read.cursor + JUMP_CMD_SIZE; /* skip over the whole command */
}

/* MapScriptCutsceneCmd_jump_if_current_navi_equals(r7 = script position) -> r7, nz */
Next MapScriptCutsceneCmd_jump_if_current_navi_equals(void) {
    R7 = jump_if_current_navi_equals(G(u8, R7));
    SET_FLAGS_NZ(1); /* the original ends on `mov r0, #1` */
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_jump_if_current_navi_not_equal ── */
/* Constants for the cutscene navi check. */
enum {
    /* Offset of the jump target word, from the cursor after the navi id byte. */
    TARGET_WORD_OFFSET = 2,
    /* Cursor advance past both operands: navi id byte plus 4-byte jump target. */
    OPERANDS_SKIP_BYTES = 6,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 byteValue; u32 cursorAfter; } call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_current_navi_not_equal;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_current_navi_not_equal call_ReadMapScriptByte_MapScriptCutsceneCmd_jump_if_current_navi_not_equal(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_current_navi_not_equal){ result, (u32)(uintptr_t)base };
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_MapScriptCutsceneCmd_jump_if_current_navi_not_equal(void) {
    return read_cur_pet_navi().navi;
}

MapScriptWord map_script_word_at(u32 offset, u32 script);
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline u32 call_ReadMapScriptWord(u32 offset, u32 script) {
    return map_script_word_at(offset, script).word;
}

/* Cutscene script command "jump_if_current_navi_not_equal".
 *
 * The script cursor points at two operands: a navi id byte followed by a
 * 4-byte jump target. If the id differs from the navi currently installed in
 * the PET, execution jumps to the target (the cursor becomes the target
 * address); otherwise the cursor skips past both operands and play continues.
 * Returns the new script cursor position; both paths leave Z/N from the
 * constant 1 the original loads at the end. */
static u32 jump_if_current_navi_not_equal(u8 *pos) {
    /* Read the navi id operand (1-byte script read); the callee also reports
     * the cursor position it leaves behind. */
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_jump_if_current_navi_not_equal id =
        call_ReadMapScriptByte_MapScriptCutsceneCmd_jump_if_current_navi_not_equal(1, pos);
    u32 wantedNavi = id.byteValue;
    u32 afterId    = id.cursorAfter;

    /* Which navi is installed in the PET right now? */
    u32 currentNavi = call_GetCurPETNavi_MapScriptCutsceneCmd_jump_if_current_navi_not_equal();

    if (currentNavi != wantedNavi) {
        /* Different navi: take the branch, i.e. continue at the word target. */
        u32 target = call_ReadMapScriptWord(TARGET_WORD_OFFSET, afterId);
        return target;
    }

    /* Same navi: fall through past the id byte and the jump target. */
    return afterId + OPERANDS_SKIP_BYTES;
}

/* MapScriptCutsceneCmd_jump_if_current_navi_not_equal
 * inputs: r7 = script cursor, r10 (for GetCurPETNavi), lr
 * outputs: r7 = new script cursor, nz (set from the constant 1) */
Next MapScriptCutsceneCmd_jump_if_current_navi_not_equal(void) {
    R7 = jump_if_current_navi_not_equal(G(u8, R7));
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_jump_if_title_screen_icon_count_equals ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r7; } call_ReadMapScriptByte_result_CutsceneCmd_jump_if_title_screen_icon_count_equals;
/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_CutsceneCmd_jump_if_title_screen_icon_count_equals call_ReadMapScriptByte_CutsceneCmd_jump_if_title_screen_icon_count_equals(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_CutsceneCmd_jump_if_title_screen_icon_count_equals){ R4, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_GetTitleScreenIconCount_result;
/* register form: generated wrapper: GetTitleScreenIconCount has no typed C interface yet */
static inline call_GetTitleScreenIconCount_result call_GetTitleScreenIconCount(void) {
    GUEST_CALL(GetTitleScreenIconCount);
    return (call_GetTitleScreenIconCount_result){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r4, r6; } call_ReadMapScriptWord_result_CutsceneCmd_jump_if_title_screen_icon_count_equals;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_CutsceneCmd_jump_if_title_screen_icon_count_equals call_ReadMapScriptWord_CutsceneCmd_jump_if_title_screen_icon_count_equals(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_CutsceneCmd_jump_if_title_screen_icon_count_equals){ R4, R6 };
}

/* CutsceneCmd_jump_if_title_screen_icon_count_equals (bn6f map_script_cutscene.s:4718)
 *
 * Reads a byte from the map script, then compares the title screen icon count with
 * the value GetTitleScreenIconCount returns in r4. If they match, reads a word from
 * the script and jumps to it. Otherwise, skips the 6-byte jump operand.
 * Returns the new script pointer (r7).
 *
 * Known gap: C and V are not reproduced. The original leaves them from the ADDS
 * (not-equal path) or from the callee's last flag-setting instruction (equal path).
 * The adapter only sets N and Z, so C and V are left as the last callee left them. */
static u32 jump_if_title_screen_icon_count_equals(u32 script_ptr) {
    /* The byte read here is discarded, as in the original (r4 is overwritten below). */
    call_ReadMapScriptByte_CutsceneCmd_jump_if_title_screen_icon_count_equals(1, script_ptr);

    call_GetTitleScreenIconCount_result icon = call_GetTitleScreenIconCount();
    if (icon.r0 != icon.r4) {
        /* Count differs: skip the 6-byte operand. */
        return icon.r7 + 6;
    }

    /* Count matches: read the jump target word and continue from there. */
    call_ReadMapScriptWord_result_CutsceneCmd_jump_if_title_screen_icon_count_equals target = call_ReadMapScriptWord_CutsceneCmd_jump_if_title_screen_icon_count_equals(2, icon.r7);
    return target.r4;
}

/* CutsceneCmd_jump_if_title_screen_icon_count_equals: r7 = script pointer -> r7 (new pointer), r0 = 1 */
Next CutsceneCmd_jump_if_title_screen_icon_count_equals(void) {
    R7 = jump_if_title_screen_icon_count_equals(R7);
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_jump_if_title_screen_icon_count_not_equal ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r7; } call_ReadMapScriptByte_result_CutsceneCmd_jump_if_title_screen_icon_count_not_equal;
/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_CutsceneCmd_jump_if_title_screen_icon_count_not_equal call_ReadMapScriptByte_CutsceneCmd_jump_if_title_screen_icon_count_not_equal(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_CutsceneCmd_jump_if_title_screen_icon_count_not_equal){ R4, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_GetTitleScreenIconCount_result_CutsceneCmd_jump_if_title_screen_icon_count_not_equal;
/* register form: generated wrapper: GetTitleScreenIconCount has no typed C interface yet */
static inline call_GetTitleScreenIconCount_result_CutsceneCmd_jump_if_title_screen_icon_count_not_equal call_GetTitleScreenIconCount_CutsceneCmd_jump_if_title_screen_icon_count_not_equal(void) {
    GUEST_CALL(GetTitleScreenIconCount);
    return (call_GetTitleScreenIconCount_result_CutsceneCmd_jump_if_title_screen_icon_count_not_equal){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r4, r6; } call_ReadMapScriptWord_result_CutsceneCmd_jump_if_title_screen_icon_count_not_equal;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_CutsceneCmd_jump_if_title_screen_icon_count_not_equal call_ReadMapScriptWord_CutsceneCmd_jump_if_title_screen_icon_count_not_equal(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_CutsceneCmd_jump_if_title_screen_icon_count_not_equal){ R4, R6 };
}

/* CutsceneCmd_jump_if_title_screen_icon_count_not_equal: 080379E4-08037A06 THUMB, bn6f map_script_cutscene.s:4743
 *
 * Cutscene command: reads a script byte, compares the title screen icon count with
 * the value GetTitleScreenIconCount returns, and advances the script pointer.
 *   Counts equal:     skip the 6-byte jump operand.
 *   Counts differ:    jump to the word address read from the script.
 * Returns the new script pointer (r7). r0 is always 1.
 *
 * Flag note: the original's C/V after the equal path come from its final ADDS,
 * and after the other path from the last flag-setting instruction in ReadMapScriptWord.
 * The adapter only sets N/Z (from the constant 1), so C/V are whatever the last
 * callee left. */
static u32 jump_if_title_screen_icon_count_not_equal(u32 script_ptr) {
    /* Mode 1 byte read; returns the advanced script pointer */
    script_ptr = call_ReadMapScriptByte_CutsceneCmd_jump_if_title_screen_icon_count_not_equal(1, script_ptr).r7;

    call_GetTitleScreenIconCount_result_CutsceneCmd_jump_if_title_screen_icon_count_not_equal icon = call_GetTitleScreenIconCount_CutsceneCmd_jump_if_title_screen_icon_count_not_equal();

    if (icon.r0 == icon.r4) {
        /* Counts match: step past the 6-byte jump operand */
        return icon.r7 + 6;
    }

    /* Counts differ: read the jump target word and continue from it */
    u32 jump_target = call_ReadMapScriptWord_CutsceneCmd_jump_if_title_screen_icon_count_not_equal(2, icon.r7).r4;
    return jump_target;
}

Next CutsceneCmd_jump_if_title_screen_icon_count_not_equal(void) {
    R7 = jump_if_title_screen_icon_count_not_equal(R7);
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_write_byte_to_extended_var_plus_param ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 result; u8 *base; } call_ReadMapScriptByte_result_CutsceneCmd_write_byte_to_extended_var_plus_param;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_CutsceneCmd_write_byte_to_extended_var_plus_param call_ReadMapScriptByte_CutsceneCmd_write_byte_to_extended_var_plus_param(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_CutsceneCmd_write_byte_to_extended_var_plus_param){ result, base };
}

/* Script command: write one byte into the memory block that an extended
 * variable slot points to. Three script operands follow the opcode:
 *   1. the slot index, which selects an entry in owMapObjectPtrs,
 *   2. the byte offset within that block,
 *   3. the byte value to store.
 * The script cursor advances past the four command bytes. */
typedef struct {
    u32 written_byte;       /* value stored (r4) */
    u32 cursor;             /* script cursor after the command (r7 + 4) */
    u32 cursor_before_add;  /* cursor before the + 4, for the add's flags */
} ExtendedVarWriteResult;

static ExtendedVarWriteResult write_byte_to_extended_var(u32 state, u8 *cursor) {
    ExtendedVarWriteResult out;
    call_ReadMapScriptByte_result_CutsceneCmd_write_byte_to_extended_var_plus_param slot = call_ReadMapScriptByte_CutsceneCmd_write_byte_to_extended_var_plus_param(1, cursor);
    u32 entryOffset = (slot.result << 2) + oCutsceneState_owMapObjectPtrs_44;

    call_ReadMapScriptByte_result_CutsceneCmd_write_byte_to_extended_var_plus_param field = call_ReadMapScriptByte_CutsceneCmd_write_byte_to_extended_var_plus_param(2, slot.base);
    u32 blockBase = LD32(state + entryOffset);
    u8 *target = G(u8, blockBase + field.result);

    call_ReadMapScriptByte_result_CutsceneCmd_write_byte_to_extended_var_plus_param value = call_ReadMapScriptByte_CutsceneCmd_write_byte_to_extended_var_plus_param(3, field.base);
    *target = value.result;

    out.written_byte = value.result;
    out.cursor_before_add = (u32)(uintptr_t)value.base;
    out.cursor = (u32)(uintptr_t)value.base + 4;
    return out;
}

/* CutsceneCmd_write_byte_to_extended_var_plus_param: 08037A06-08037A2A THUMB */
Next CutsceneCmd_write_byte_to_extended_var_plus_param(void) {
    ExtendedVarWriteResult res = write_byte_to_extended_var(R5, G(u8, R7));
    R0 = 1;
    R4 = res.written_byte;
    R6 = 3;                 /* last ReadMapScriptByte selector */
    R7 = res.cursor;
    SET_FLAGS_ADD(res.cursor_before_add, 4);  /* ADDS r7, #4 sets C and V */
    SET_FLAGS_NZ(R0);                         /* MOV r0, #1 overrides N and Z */
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_set_var ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 script_byte; u8 *script_pos; } call_ReadMapScriptByte_result_CutsceneCmd_set_var;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_CutsceneCmd_set_var call_ReadMapScriptByte_CutsceneCmd_set_var(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_CutsceneCmd_set_var){ result, base };
}

/* Layout of the "set variable" script command: opcode, variable offset, value. */
enum {
    SET_VAR_SLOT_ARG = 1,       /* script byte holding the variable's offset */
    SET_VAR_VALUE_ARG = 2,      /* script byte holding the value to store */
    SET_VAR_COMMAND_LENGTH = 3
};

typedef struct {
    u32 var_offset;  /* which cutscene variable was written */
    u32 script_pos;  /* script cursor after the command */
} set_var_result;

/* CutsceneCmd_set_var (08037A2A): stores a byte from the script into the
 * cutscene variable slot the script names, then steps past the command. */
static set_var_result cutscene_set_var(u8 *cutscene_vars, u8 *script_pos) {
    call_ReadMapScriptByte_result_CutsceneCmd_set_var value_read =
        call_ReadMapScriptByte_CutsceneCmd_set_var(SET_VAR_VALUE_ARG, script_pos);
    call_ReadMapScriptByte_result_CutsceneCmd_set_var slot_read =
        call_ReadMapScriptByte_CutsceneCmd_set_var(SET_VAR_SLOT_ARG, value_read.script_pos);

    cutscene_vars[slot_read.script_byte] = value_read.script_byte;

    set_var_result result;
    result.var_offset = slot_read.script_byte;
    result.script_pos = (uintptr_t)slot_read.script_pos + SET_VAR_COMMAND_LENGTH;
    return result;
}

/* CutsceneCmd_set_var(r5 = variable base, r7 = script position) -> r4, r7; nz from r0 = 1 */
Next CutsceneCmd_set_var(void) {
    set_var_result result = cutscene_set_var(G(u8, R5), G(u8, R7));
    R4 = result.var_offset;
    R7 = result.script_pos;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_run_text_script ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 operand; u8 *script_pos; } call_ReadMapScriptByte_result_CutsceneCmd_run_text_script;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_CutsceneCmd_run_text_script call_ReadMapScriptByte_CutsceneCmd_run_text_script(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_CutsceneCmd_run_text_script){ result, base };
}

typedef struct { u32 leftover_a, leftover_b, leftover_c, operand, cutscene, leftover_d, script_pos; } call_chatbox_runScript_result;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result call_chatbox_runScript(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result){ R1, R2, R3, R4, R5, R6, R7 };
}

/* CutsceneCmd_run_text_script (0x08037A42, bn6f map_script_cutscene.s:4697)
 *
 * Reads one operand from the cutscene script. If it is not the indirect marker,
 * it is an offset into the cutscene's data where the text script index is stored
 * (2-byte command). If it is the marker, the next operand is the script index
 * itself (3-byte command). Runs the text script from the cutscene's text archive
 * and returns the advanced script position. The last operand read from the
 * script is handed back through last_operand. */
#define TEXT_SCRIPT_OPERAND_INDIRECT 0xFF

enum {
    TEXT_SCRIPT_SOURCE_OPERAND = 1,   /* command byte holding the data offset or the marker */
    TEXT_SCRIPT_INDEX_OPERAND = 2,    /* command byte holding the immediate script index */
    TEXT_SCRIPT_SHORT_CMD_SIZE = 2,
    TEXT_SCRIPT_LONG_CMD_SIZE = 3
};

static u32 cutscene_run_text_script(CutsceneState *cutscene, u8 *script_pos, u32 *last_operand) {
    call_ReadMapScriptByte_result_CutsceneCmd_run_text_script source =
        call_ReadMapScriptByte_CutsceneCmd_run_text_script(TEXT_SCRIPT_SOURCE_OPERAND, script_pos);

    if (source.operand != TEXT_SCRIPT_OPERAND_INDIRECT) {
        /* the operand picks which byte of the cutscene state holds the script index */
        const u8 *cutscene_bytes = (const u8 *)cutscene;
        u32 archive = cutscene->TextArchivePtr;
        u8 script_idx = cutscene_bytes[source.operand];
        call_chatbox_runScript_result run = call_chatbox_runScript(archive, script_idx);
        *last_operand = source.operand;
        return run.script_pos + TEXT_SCRIPT_SHORT_CMD_SIZE;
    }

    call_ReadMapScriptByte_result_CutsceneCmd_run_text_script immediate =
        call_ReadMapScriptByte_CutsceneCmd_run_text_script(TEXT_SCRIPT_INDEX_OPERAND, source.script_pos);
    u32 archive = cutscene->TextArchivePtr;
    call_chatbox_runScript_result run = call_chatbox_runScript(archive, immediate.operand);
    *last_operand = immediate.operand;
    return run.script_pos + TEXT_SCRIPT_LONG_CMD_SIZE;
}

/* r5 = cutscene state, r7 = script position -> r7 advanced, r4 = last script operand read;
 * N/Z set to 1 (result of mov r0, #1) */
Next CutsceneCmd_run_text_script(void) {
    u32 last_operand;
    R7 = cutscene_run_text_script(G(CutsceneState, R5), G(u8, R7), &last_operand);
    R4 = last_operand;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_chatbox_cmd_8037a70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 hide_chatbox_visible(Toolkit *toolkit);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818(void) {
    hide_chatbox_visible(&eToolkit);
}

/* Calls the chatbox routine (its r1, r2 and r5 results are left in place by the wrapper)
 * and then advances the cutscene command counter (r7). */
static u32 cutscene_chatbox_advance(u32 counter) {
    call_chatbox_8040818();
    return counter + 1;
}

/* CutsceneCmd_chatbox_cmd_8037a70: returns 1 in r0, Z and N as for MOV r0, #1. */
Next CutsceneCmd_chatbox_cmd_8037a70(void) {
    R7 = cutscene_chatbox_advance(R7);
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_set_or_clear_chatbox_flags ── */
/*
 * Cutscene command "chatbox flag" (map script opcode):
 *   - reads a 2-byte value from the script: the chatbox flag id,
 *   - reads a 1-byte value from the script: the set/clear selector
 *     (1 clears the flag, anything else sets it),
 *   - advances the script cursor by the command's size and answers 1.
 * ReadMapScriptByte takes the value width and returns the value read.
 */

/* script bytes consumed by the command: 2-byte flag id + 1-byte selector */
enum { CHATBOX_FLAG_CMD_SIZE = 3 };

struct ChatboxFlagCmdResult {
    u32 mode;        /* second byte read: set/clear selector */
    u32 script_ptr;  /* script cursor after the command */
};

/* register form: calls ReadMapScriptByte outside this file, which has no typed C interface yet */
static void read_chatbox_flag_args(u32 *flag_id, u32 *mode) {
    R6 = 2;                    /* first read: 2-byte value (the flag id) */
    GUEST_CALL(ReadMapScriptByte);
    R0 = R4;                   /* keep the flag id in r0 across the second read */
    R6 = 1;                    /* second read: 1-byte value (the selector) */
    GUEST_CALL(ReadMapScriptByte);
    *flag_id = R0;             /* ReadMapScriptByte leaves r0 untouched */
    *mode = R4;
}

/* register form: calls chatbox_set_eFlags2009F38 outside this file, which has no typed C interface yet */
static void set_chatbox_flag(u32 flag_id) {
    R0 = flag_id;
    GUEST_CALL(chatbox_set_eFlags2009F38);
}

/* register form: calls chatbox_clear_eFlags2009F38 outside this file, which has no typed C interface yet */
static void clear_chatbox_flag(u32 flag_id) {
    R0 = flag_id;
    GUEST_CALL(chatbox_clear_eFlags2009F38);
}

/* Apply one chatbox-flag script command starting at script_ptr. */
static void run_chatbox_flag_command(u32 script_ptr, struct ChatboxFlagCmdResult *out) {
    u32 flag_id, mode;

    read_chatbox_flag_args(&flag_id, &mode);
    if (mode == 1)
        clear_chatbox_flag(flag_id);
    else
        set_chatbox_flag(flag_id);

    out->mode = mode;
    out->script_ptr = script_ptr + CHATBOX_FLAG_CMD_SIZE;
}

/* inputs: r1 r2 r7 lr -> outputs: nz c v r0 r1 r2 r4 r6 r7 lr */
Next CutsceneCmd_set_or_clear_chatbox_flags(void) {
    struct ChatboxFlagCmdResult res;
    run_chatbox_flag_command(R7, &res);
    SET_FLAGS_ADD(R7, CHATBOX_FLAG_CMD_SIZE);  /* add r7, #3 supplies c/v ... */
    R7 = res.script_ptr;
    R4 = res.mode;
    R0 = R6 = 1;               /* ... mov r0, #1 supplies n/z; r6 stays 1 from the 1-byte read */
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_switch_case_from_chatbox_flags_bit0_to_2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_get_state(void);
/* generated wrapper: chatbox_GetState_8045F4C calls its typed function chatbox_get_state directly (C values, no guest registers) */
static inline u32 call_chatbox_GetState_8045F4C(void) {
    return chatbox_get_state();
}

typedef struct { u32 word, cursor; } call_ReadMapScriptWord_result_CutsceneCmd_switch_case_from_chatbox_flags_bit0_to_2;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_CutsceneCmd_switch_case_from_chatbox_flags_bit0_to_2 call_ReadMapScriptWord_CutsceneCmd_switch_case_from_chatbox_flags_bit0_to_2(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_CutsceneCmd_switch_case_from_chatbox_flags_bit0_to_2){ R4, R6 };
}

/* CutsceneCmd_switch_case_from_chatbox_flags_bit0_to_2 (0x08037AA0):
 * Reads the chatbox state, builds a case index as (state << 2) + 1, and
 * looks up the map script word for it. Returns that word. */
static u32 chatbox_flag_case_word(u32 script_arg) {
    u32 chatbox_state = call_chatbox_GetState_8045F4C();
    u32 case_index = (chatbox_state << 2) + 1;
    return call_ReadMapScriptWord_CutsceneCmd_switch_case_from_chatbox_flags_bit0_to_2(case_index, script_arg).word;
}

/* Thin adapter: r7 = lookup result; r0 = 1 and flags set from that 1. */
Next CutsceneCmd_switch_case_from_chatbox_flags_bit0_to_2(void) {
    R7 = chatbox_flag_case_word(R7);
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_decomp_text_archive ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 word, reader_state, script_pos; } call_ReadMapScriptWord_result_CutsceneCmd_decomp_text_archive;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_CutsceneCmd_decomp_text_archive call_ReadMapScriptWord_CutsceneCmd_decomp_text_archive(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_CutsceneCmd_decomp_text_archive){ R4, R6, R7 };
}

typedef struct { u32 archive, unused1, unused2, unused3; } call_DecompressTextArchiveForCutscene_result;
/* register form: generated wrapper: DecompressTextArchiveForCutscene has no typed C interface yet */
static inline call_DecompressTextArchiveForCutscene_result call_DecompressTextArchiveForCutscene(u32 r0) {
    R0 = r0;
    GUEST_CALL(DecompressTextArchiveForCutscene);
    return (call_DecompressTextArchiveForCutscene_result){ R0, R1, R2, R3 };
}

/* Bytes the cutscene script cursor moves past one text archive command (its word operand and opcode). */
enum { TEXT_CMD_OPERAND_ADVANCE = 5 };

/* Load the text archive for a cutscene text command and advance the script past its operand.
 * state: the cutscene state. script_ptr: current script position.
 * Stores the archive pointer in the cutscene state and returns the advanced script position. */
static u32 load_cutscene_text_archive(CutsceneState *state, u32 script_ptr) {
    call_ReadMapScriptWord_result_CutsceneCmd_decomp_text_archive read = call_ReadMapScriptWord_CutsceneCmd_decomp_text_archive(1, script_ptr);

    /* A non-negative word is already an uncompressed archive pointer; a negative one must be decompressed. */
    u32 archive;
    if ((s32)read.word >= 0) {
        archive = read.word;
    } else {
        archive = call_DecompressTextArchiveForCutscene(read.word).archive;
    }

    state->TextArchivePtr = archive;
    return read.script_pos + TEXT_CMD_OPERAND_ADVANCE;
}

/* CutsceneCmd_decomp_text_archive: 08037AB6-08037AD0 THUMB, bn6f map_script_cutscene.s:4798
 *   inputs:  r5 r7 lr
 *   outputs: nz r1 r2 r3 r4 r7
 *   clobbers (unused by callers): c v r0 r6 lr
 *   preserved: - */
Next CutsceneCmd_decomp_text_archive(void) {
    R7 = load_cutscene_text_archive(G(CutsceneState, R5), R7);
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── DecompressTextArchiveForCutscene ── */
/* Named constants for this part. */
#define TEXT_ARCHIVE_COMPRESSED_BIT 0x80000000u  /* top bit: the archive is LZ77-compressed */
#define TEXT_ARCHIVE_HEADER_SIZE 4               /* 4-byte header skipped at the start of the decompressed text */

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 leftover_a, leftover_b, leftover_c; } call_SWI_LZ77UnCompReadNormalWrite8bit_result;
/* register form: generated wrapper: SWI_LZ77UnCompReadNormalWrite8bit has no typed C interface yet */
static inline call_SWI_LZ77UnCompReadNormalWrite8bit_result call_SWI_LZ77UnCompReadNormalWrite8bit(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SWI_LZ77UnCompReadNormalWrite8bit);
    return (call_SWI_LZ77UnCompReadNormalWrite8bit_result){ R1, R2, R3 };
}

/* DecompressTextArchiveForCutscene(archive) -> result, aux_a, aux_b, aux_c
 * If the archive pointer's top bit is clear, it is an uncompressed pointer and is
 * returned unchanged. Otherwise the top bit marks a compressed archive: it is cleared
 * to get the source address, the LZ77 data is decompressed into the cutscene buffer,
 * and the buffer pointer plus the header size is returned (skipping the header).
 * The aux values are returned unchanged on the uncompressed path. */
typedef struct {
    u32 result;
    u32 aux_a;
    u32 aux_b;
    u32 aux_c;
} ArchiveDecompressResult;

static ArchiveDecompressResult decompress_text_archive_for_cutscene(u32 archive, u32 aux_a, u32 aux_b, u32 aux_c) {
    ArchiveDecompressResult out = { archive, aux_a, aux_b, aux_c };

    if ((s32)archive >= 0)
        return out;

    u32 compressed_src = archive & ~TEXT_ARCHIVE_COMPRESSED_BIT;
    u32 text_buffer = A_eDecompressionBuf2034A00;
    call_SWI_LZ77UnCompReadNormalWrite8bit_result dec =
        call_SWI_LZ77UnCompReadNormalWrite8bit(compressed_src, text_buffer);

    out.result = text_buffer + TEXT_ARCHIVE_HEADER_SIZE;
    out.aux_a = dec.leftover_a;
    out.aux_b = dec.leftover_b;
    out.aux_c = dec.leftover_c;
    return out;
}

/* DecompressTextArchiveForCutscene: 08037AD0-08037AEC THUMB, bn6f map_script_cutscene.s:4818 */
Next DecompressTextArchiveForCutscene(void) {
    ArchiveDecompressResult res = decompress_text_archive_for_cutscene(R0, R1, R2, R3);
    R0 = res.result;
    R1 = res.aux_a;
    R2 = res.aux_b;
    R3 = res.aux_c;
    RETURN_TO_CALLER();
}

/* ── DecompressTextArchiveForCutscene2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void lz77_uncomp_read_normal_write8(u32 src, u32 dest);
/* generated wrapper: SWI_LZ77UnCompReadNormalWrite8bit calls its typed function lz77_uncomp_read_normal_write8 directly (C values, no guest registers) */
static inline void call_SWI_LZ77UnCompReadNormalWrite8bit_DecompressTextArchiveForCutscene2(u32 src, u32 dest) {
    lz77_uncomp_read_normal_write8(src, dest);
}

/* DecompressTextArchiveForCutscene2 (0x08037AEC): a pointer with bit 31 set is a
 * compressed text archive. Strip the flag, LZ77-decompress it into the shared
 * cutscene buffer, and return the text pointer 4 bytes into that buffer. Any other
 * value is an uncompressed pointer and is returned unchanged. */
u32 decompress_text_archive_for_cutscene_DecompressTextArchiveForCutscene2(u32 archive_ptr) {
    if ((s32)archive_ptr >= 0)
        return archive_ptr;

    u32 compressed_src = archive_ptr & 0x7FFFFFFF;  /* clear the compression flag bit */
    u32 buffer = A_DecompressionBuf2033400;

    call_SWI_LZ77UnCompReadNormalWrite8bit_DecompressTextArchiveForCutscene2(compressed_src, buffer);
    return buffer + 4;
}

/* r0 = archive pointer (bit 31 set if compressed) -> r0 = text pointer */
Next DecompressTextArchiveForCutscene2(void) {
    R0 = decompress_text_archive_for_cutscene_DecompressTextArchiveForCutscene2(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_ow_player_sprite_special ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r7; } call_ReadMapScriptByte_result_CutsceneCmd_ow_player_sprite_special;
/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_CutsceneCmd_ow_player_sprite_special call_ReadMapScriptByte_CutsceneCmd_ow_player_sprite_special(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_CutsceneCmd_ow_player_sprite_special){ R4, R7 };
}

/* CutsceneCmd_ow_player_sprite_special: 08037B08-08037B6C THUMB, bn6f map_script_cutscene.s:4858.
 * Reads a sub-command byte from the map script, calls the matching overworld-player routine
 * from the table, advances the script pointer past the two-byte command, and returns 1. */

/* Calls the guest routine at `handler` (a Thumb address taken from the table). The routine
 * runs with the same registers the original's mov lr, pc / bx r0 gives it. */
static u32 call_special_handler(u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Reads the sub-command at script_ptr, runs its handler, and returns the script pointer
 * advanced past the command. */
static u32 run_ow_player_sprite_special(u32 script_ptr) {
    call_ReadMapScriptByte_result_CutsceneCmd_ow_player_sprite_special read = call_ReadMapScriptByte_CutsceneCmd_ow_player_sprite_special(1, script_ptr);
    u32 handler = LD32(A_off_8037B24 + read.r4);   /* table index is a byte offset, as in ldr [r0,r4] */

    call_special_handler(handler);

    /* register form: the handler's own r7 (the script pointer) is read after the call, because
     * the helper returns only R0 and the handler may move r7 before the original's add r7, #2 */
    u32 script_after_handler = R7;
    return script_after_handler + 2;
}

Next CutsceneCmd_ow_player_sprite_special(void) {
    R7 = run_ow_player_sprite_special(R7);
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_ow_player_sprite_special_with_arg ── */
/*
 * CutsceneCmd_ow_player_sprite_special_with_arg (0x08037B6C)
 *
 * "Set overworld player sprite property" map-script command, 4 bytes long:
 *
 *   +1  handler offset: a BYTE offset into the handler table at
 *       off_8037B9C. The original loads it unscaled (`ldr r3, [r3,r4]`),
 *       so scripts store 0, 4, 8, ... here, not a plain index.
 *   +2  value code: 0xFF means a literal value follows in byte +3; any
 *       other byte is an index into the script variable table at r5
 *   +3  literal value (only read when +2 was 0xFF)
 *
 * The selected handler runs with the value in r0 and r4, its own table
 * entry in r3 and the script pointer in r7 (which it may change). After
 * the handler returns, the whole 4-byte command is skipped (r7 += 4) and
 * the command reports success (r0 = 1).
 */

/* register form: calls ReadMapScriptByte outside this file, which has no typed C interface yet */
static u32 read_map_script_byte_CutsceneCmd_ow_player_sprite_special_with_arg(u32 r3Value, u32 whichByte) {
    R3 = r3Value;    /* r3 travels with the call: the caller's value for the
                        first read, the handler table entry for the later ones */
    R6 = whichByte;  /* 1 = selector, 2 = value code, 3 = literal value */
    GUEST_CALL(ReadMapScriptByte);
    return R4;       /* ReadMapScriptByte answers in r4 (r0/r3/r5/r7 preserved) */
}

/*
 * The six property handlers are reached through the command's function
 * table, so each one is called in its register form. Their own results are
 * unused: the command overwrites r0 with 1 afterwards. Each helper returns
 * r7 as the handler left it, since the original advances that value.
 */

/* register form: calls WriteOWPlayerLayerIndexOverride outside this file, which has no typed C interface yet */
static u32 call_WriteOWPlayerLayerIndexOverride(u32 tableEntry, u32 value) {
    R0 = value;
    R3 = tableEntry;          /* the original enters the handler via `bx r3` */
    R4 = value;               /* the operand also sits in r4 */
    GUEST_CALL(WriteOWPlayerLayerIndexOverride);
    return R7;
}

/* register form: calls SetOWPlayerFacingDirection outside this file, which has no typed C interface yet */
static u32 call_SetOWPlayerFacingDirection(u32 tableEntry, u32 value) {
    R0 = value;
    R3 = tableEntry;
    R4 = value;
    GUEST_CALL(SetOWPlayerFacingDirection);
    return R7;
}

/* register form: calls owPlayer_setPalette_809e2a0 outside this file, which has no typed C interface yet */
static u32 call_owPlayer_setPalette_809e2a0(u32 tableEntry, u32 value) {
    R0 = value;
    R3 = tableEntry;
    R4 = value;
    GUEST_CALL(owPlayer_setPalette_809e2a0);
    return R7;
}

/* register form: calls owPlayer_setAlpha_8002c7a_809e4a0 outside this file, which has no typed C interface yet */
static u32 call_owPlayer_setAlpha_8002c7a_809e4a0(u32 tableEntry, u32 value) {
    R0 = value;
    R3 = tableEntry;
    R4 = value;
    GUEST_CALL(owPlayer_setAlpha_8002c7a_809e4a0);
    return R7;
}

/* register form: calls SetOWPlayerNaviPaletteIndex outside this file, which has no typed C interface yet */
static u32 call_SetOWPlayerNaviPaletteIndex(u32 tableEntry, u32 value) {
    R0 = value;
    R3 = tableEntry;
    R4 = value;
    GUEST_CALL(SetOWPlayerNaviPaletteIndex);
    return R7;
}

/* register form: calls owPlayer_setS2000AA0Param0x4_809e314 outside this file, which has no typed C interface yet */
static u32 call_owPlayer_setS2000AA0Param0x4_809e314(u32 tableEntry, u32 value) {
    R0 = value;
    R3 = tableEntry;
    R4 = value;
    GUEST_CALL(owPlayer_setS2000AA0Param0x4_809e314);
    return R7;
}

/*
 * Run the handler selected by the table lookup. The original dispatches on
 * the loaded function address itself (`mov lr, pc; bx r3`), so match the
 * loaded word against the six table entries rather than dispatching on the
 * selector byte. Returns r7 as the handler left it.
 */
static u32 run_sprite_special_handler(u32 handler, u32 value, u32 scriptPtr) {
    if (handler == off_8037B9C[0])
        return call_WriteOWPlayerLayerIndexOverride(handler, value);
    if (handler == off_8037B9C[1])
        return call_SetOWPlayerFacingDirection(handler, value);
    if (handler == off_8037B9C[2])
        return call_owPlayer_setPalette_809e2a0(handler, value);
    if (handler == off_8037B9C[3])
        return call_owPlayer_setAlpha_8002c7a_809e4a0(handler, value);
    if (handler == off_8037B9C[4])
        return call_SetOWPlayerNaviPaletteIndex(handler, value);
    if (handler == off_8037B9C[5])
        return call_owPlayer_setS2000AA0Param0x4_809e314(handler, value);

    /* Any other selector byte loads a misaligned table word and the
     * original would jump through it; that cannot happen in a
     * well-formed script, so just leave the script pointer alone. */
    return scriptPtr;
}

/* Read the command operands and run the selected property handler.
 * Returns the script pointer as the handler left it (still to be advanced by 4). */
static u32 ow_player_sprite_special_command(u32 incomingR3, u8 *varTable, u32 scriptPtr) {
    u32 selector = read_map_script_byte_CutsceneCmd_ow_player_sprite_special_with_arg(incomingR3, 1);
    u32 handler  = off_8037B9C[selector / sizeof(*off_8037B9C)];  /* byte offset, loaded unscaled */
    u32 code     = read_map_script_byte_CutsceneCmd_ow_player_sprite_special_with_arg(handler, 2);
    u32 value;

    if (code == 0xFF)
        value = read_map_script_byte_CutsceneCmd_ow_player_sprite_special_with_arg(handler, 3);  /* literal value form */
    else
        value = varTable[code];              /* script variable reference */

    return run_sprite_special_handler(handler, value, scriptPtr);
}

Next CutsceneCmd_ow_player_sprite_special_with_arg(void) {
    u32 scriptPtr = ow_player_sprite_special_command(R3, G(u8, R5), R7);
    R7 = scriptPtr + 4;            /* skip the 4-byte command */
    R0 = 1;                        /* the command always reports success */
    SET_FLAGS_ADD(scriptPtr, 4);   /* C/V from the original's `adds r7, #4` */
    SET_FLAGS_NZ(R0);              /* N/Z from the original's final `movs r0, #1` */
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_ow_player_coord_special ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4; u8 *r7; } call_ReadMapScriptByte_result_CutsceneCmd_ow_player_coord_special;
/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_CutsceneCmd_ow_player_coord_special call_ReadMapScriptByte_CutsceneCmd_ow_player_coord_special(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_CutsceneCmd_ow_player_coord_special){ R4, G(u8, R7) };
}

typedef struct { bool z, n, c; } call_TestCutsceneFlag_result;
/* register form: generated wrapper: TestCutsceneFlag has no typed C interface yet */
static inline call_TestCutsceneFlag_result call_TestCutsceneFlag(u32 r0, CutsceneState *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(TestCutsceneFlag);
    return (call_TestCutsceneFlag_result){ ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG() };
}

/* register form: generated wrapper: SetCutsceneFlag has no typed C interface yet */
static inline void call_SetCutsceneFlag(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SetCutsceneFlag);
}

typedef struct { u32 r4; u8 *r7; } call_ReadMapScriptSignedHalfword_result_CutsceneCmd_ow_player_coord_special;
/* register form: generated wrapper: ReadMapScriptSignedHalfword has no typed C interface yet */
static inline call_ReadMapScriptSignedHalfword_result_CutsceneCmd_ow_player_coord_special call_ReadMapScriptSignedHalfword_CutsceneCmd_ow_player_coord_special(u32 r6, u8 *r7) {
    R6 = r6;
    R7 = (u32)(uintptr_t)r7;
    GUEST_CALL(ReadMapScriptSignedHalfword);
    return (call_ReadMapScriptSignedHalfword_result_CutsceneCmd_ow_player_coord_special){ R4, G(u8, R7) };
}

typedef struct { u32 r1; } call_ClearCutsceneFlag_result;
/* register form: generated wrapper: ClearCutsceneFlag has no typed C interface yet */
static inline call_ClearCutsceneFlag_result call_ClearCutsceneFlag(u32 r0, CutsceneState *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(ClearCutsceneFlag);
    return (call_ClearCutsceneFlag_result){ R1 };
}

/* CutsceneCmd_ow_player_coord_special: 08037BB4-08037C44, bn6f map_script_cutscene.s:4955
 * Runs one overworld coordinate-special cutscene command. Reads the command's operands
 * from the map script, arms the cutscene flag and timer on first entry, calls the
 * handler picked by the script, and counts the timer down. Returns 1 when the command
 * finishes (script advanced past it), else 0 to keep waiting. */

typedef struct {
    u32 result;   /* 1: command finished, 0: still waiting */
    u32 script;   /* script read position to continue from */
} CoordSpecialStep;

static CoordSpecialStep coord_special_result(u32 result, u32 script) {
    CoordSpecialStep step;
    step.result = result;
    step.script = script;
    return step;
}

/* register form: the handler is a guest function reached through a code address
 * (mov lr, pc; bx r3). Its leftover r7 is the script position the command continues from. */
static u8 *call_coord_handler(u32 handler, u32 x, u32 y, u32 z) {
    R0 = x;
    R1 = y;
    R2 = z;
    R3 = handler;
    GUEST_CALL_ADDR(handler);
    return G(u8, R7);
}

static CoordSpecialStep coord_special_step(CutsceneState *cutscene, u8 *script) {
    call_ReadMapScriptByte_result_CutsceneCmd_ow_player_coord_special byte_read;
    call_ReadMapScriptSignedHalfword_result_CutsceneCmd_ow_player_coord_special half_read;
    u32 timer_value;
    u32 x, y, z, index, handler, timer;

    /* First operand: commands at or above 8 only run while the cutscene script is active */
    byte_read = call_ReadMapScriptByte_CutsceneCmd_ow_player_coord_special(1, (u32)(uintptr_t)script);
    script = byte_read.r7;
    if ((s32)byte_read.r4 >= 8 && cutscene->WhichCutsceneScript == 0)
        return coord_special_result(0, (u32)(uintptr_t)script);

    /* First entry: set the flag and load the countdown timer */
    if (call_TestCutsceneFlag(CUTSCENE_FLAG_8, cutscene).z) {
        call_SetCutsceneFlag(CUTSCENE_FLAG_8, (u32)(uintptr_t)cutscene);

        byte_read = call_ReadMapScriptByte_CutsceneCmd_ow_player_coord_special(2, (u32)(uintptr_t)script);
        script = byte_read.r7;
        if (byte_read.r4 == 0xFF) {
            /* 0xFF: the timer is an immediate byte in the script */
            byte_read = call_ReadMapScriptByte_CutsceneCmd_ow_player_coord_special(3, (u32)(uintptr_t)script);
            script = byte_read.r7;
            timer_value = byte_read.r4;
        } else {
            /* Otherwise the byte is an offset into the cutscene state */
            timer_value = LD8((u32)(uintptr_t)cutscene + byte_read.r4);
        }
        cutscene->OWPlayerCoordSpecialTimer = timer_value;
    }

    /* Three signed coordinates, each in the script, shifted to 12.4-style fixed point */
    half_read = call_ReadMapScriptSignedHalfword_CutsceneCmd_ow_player_coord_special(4, script);
    script = half_read.r7;
    x = half_read.r4;

    half_read = call_ReadMapScriptSignedHalfword_CutsceneCmd_ow_player_coord_special(6, script);
    script = half_read.r7;
    y = half_read.r4;

    half_read = call_ReadMapScriptSignedHalfword_CutsceneCmd_ow_player_coord_special(8, script);
    script = half_read.r7;
    z = half_read.r4;

    /* Handler table index: the script byte is used as a byte offset (not scaled) */
    byte_read = call_ReadMapScriptByte_CutsceneCmd_ow_player_coord_special(1, (u32)(uintptr_t)script);
    script = byte_read.r7;
    index = byte_read.r4;
    handler = off_8037C34[index / sizeof(*off_8037C34)];
    script = call_coord_handler(handler, x << 12, y << 12, z << 12);

    /* Count down; keep waiting while the timer is still positive */
    timer = (u32)cutscene->OWPlayerCoordSpecialTimer - 1u;
    cutscene->OWPlayerCoordSpecialTimer = timer;
    if ((s32)timer > 0)
        return coord_special_result(0, (u32)(uintptr_t)script);

    /* Timer expired: clear the flag and skip past this command */
    call_ClearCutsceneFlag(CUTSCENE_FLAG_8, cutscene);
    return coord_special_result(1, (u32)(uintptr_t)script + 0xA);
}

/* CutsceneCmd_ow_player_coord_special(r5 = cutscene state, r7 = script pointer) -> r0, r7, nz */
Next CutsceneCmd_ow_player_coord_special(void) {
    CoordSpecialStep step = coord_special_step(G(CutsceneState, R5), G(u8, R7));
    R7 = step.script;
    R0 = step.result;
    SET_FLAGS_NZ(step.result);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_move_player_in_facing_direction ── */
/* Facing-direction step table in ROM (byte_8037CB4): signed (dx, dy) pairs indexed
 * by the overworld player's facing direction -- 0x10 = full step, 0x08 = diagonal
 * half step, negative = left/up.  Read straight from guest ROM like the original. */

/* Opcode, duration reference, optional immediate duration byte, s16 speed. */
#define MOVE_PLAYER_COMMAND_LENGTH 5

/* What the command leaves in the cutscene interpreter's registers. */
typedef struct {
    u32 status;    /* r0: 1 = command finished, 0 = still waiting */
    u32 r4;        /* r4: step-table address once the move has started, else the value carried in */
    u32 scriptPos; /* r7: cutscene-script cursor, advanced past the command when it finishes */
} MovePlayerResult;

/* register form: calls GetOWPlayerFacingDirection outside this file, which has no typed C interface yet */
static u32 ow_player_facing_direction(void) {
    GUEST_CALL(GetOWPlayerFacingDirection);
    return R0;
}

/* register form: calls TestCutsceneFlag outside this file, which has no typed C interface yet */
static bool cutscene_flag_is_set(u32 flag) {
    R0 = flag;
    GUEST_CALL(TestCutsceneFlag);
    return !ZERO_FLAG(); /* answers in Z: set means the flag is clear */
}

/* register form: calls SetCutsceneFlag outside this file, which has no typed C interface yet */
static void set_cutscene_flag_CutsceneCmd_move_player_in_facing_direction(u32 flag) {
    R0 = flag;
    GUEST_CALL(SetCutsceneFlag);
}

/* register form: calls ClearCutsceneFlag outside this file, which has no typed C interface yet */
static void clear_cutscene_flag_CutsceneCmd_move_player_in_facing_direction(u32 flag) {
    R0 = flag;
    GUEST_CALL(ClearCutsceneFlag);
}

/* register form: calls ReadMapScriptByte outside this file, which has no typed C interface yet
 * (cutscene state in r5, 1-based parameter number in r6, script cursor in r7; the byte comes back in r4) */
static u32 read_script_parameter_byte(u32 cutscene, u32 paramNumber, u32 scriptPos) {
    R5 = cutscene;
    R6 = paramNumber;
    R7 = scriptPos;
    GUEST_CALL(ReadMapScriptByte);
    return R4;
}

/* register form: calls ReadMapScriptSignedHalfword outside this file, which has no typed C interface yet
 * (same register convention as ReadMapScriptByte; the halfword comes back in r4) */
static u32 read_script_parameter_halfword(u32 cutscene, u32 paramNumber, u8 *scriptPos) {
    R5 = cutscene;
    R6 = paramNumber;
    R7 = (u32)(uintptr_t)scriptPos;
    GUEST_CALL(ReadMapScriptSignedHalfword);
    return R4;
}

/* register form: calls owPlayer_offsetS200ace0Coords_809e1fa outside this file, which has no typed C interface yet
 * (the original always passes 0 as the third argument) */
static void ow_player_add_special_coord_offset(s32 dx, s32 dy) {
    R0 = (u32)dx;
    R1 = (u32)dy;
    R2 = 0;
    GUEST_CALL(owPlayer_offsetS200ace0Coords_809e1fa);
}

/* Cutscene script command: glide the overworld player in the direction it is
 * currently facing for a scripted number of frames (auto-walks, pushes, ...).
 *
 * First frame: latch the facing direction, raise cutscene flag 8 (glide in
 * progress) and read the duration -- parameter 1 is either an offset into the
 * cutscene state or 0xFF, meaning the duration is the immediate byte in
 * parameter 2.  Every frame, including the first: read the signed 16-bit speed
 * (parameter 3), scale it by the facing direction's (dx, dy) step and add it to
 * the player's special overworld coordinates, then count the duration down.
 * When it runs out, clear the flag, skip the whole 5-byte command in the script
 * and report the command finished.
 */
static MovePlayerResult move_player_in_facing_direction(CutsceneState *cutscene, u8 *scriptPos, u32 r4In) {
    MovePlayerResult result;
    result.status = 0;       /* "waiting" unless the move completes below */
    result.r4 = r4In;        /* only overwritten once the player starts moving */
    result.scriptPos = (u32)(uintptr_t)scriptPos;

    /* Without a cutscene script this command does nothing but wait. */
    if (cutscene->WhichCutsceneScript == 0)
        return result;

    u32 facing = ow_player_facing_direction();

    if (!cutscene_flag_is_set(CUTSCENE_FLAG_8)) {
        /* First frame of the glide: mark it active and load the duration. */
        set_cutscene_flag_CutsceneCmd_move_player_in_facing_direction(CUTSCENE_FLAG_8);
        u32 duration = read_script_parameter_byte((u32)(uintptr_t)cutscene, 1, (u32)(uintptr_t)scriptPos);
        if (duration == 0xff)
            duration = read_script_parameter_byte((u32)(uintptr_t)cutscene, 2, (u32)(uintptr_t)scriptPos); /* immediate value */
        else
            duration = LD8((u32)(uintptr_t)cutscene + duration); /* cutscene-state variable */
        cutscene->OWPlayerCoordSpecialTimer = duration;
    }

    /* Parameter 3 is the per-frame speed; push the player along the facing
     * direction's step vector (the original keeps the table address in r4). */
    u32 speed = read_script_parameter_halfword((u32)(uintptr_t)cutscene, 3, scriptPos) << 8;
    s32 stepX = (s8)byte_8037CB4[facing * 2];
    s32 stepY = (s8)byte_8037CB4[facing * 2 + 1];
    ow_player_add_special_coord_offset(speed * stepX, speed * stepY);
    result.r4 = A_byte_8037CB4;

    /* One frame less to go; the command keeps waiting while the count is positive. */
    s32 framesLeft = (s32)cutscene->OWPlayerCoordSpecialTimer - 1;
    cutscene->OWPlayerCoordSpecialTimer = framesLeft;
    if (framesLeft > 0)
        return result;

    /* Glide done: drop the flag and skip the whole command in the script. */
    clear_cutscene_flag_CutsceneCmd_move_player_in_facing_direction(CUTSCENE_FLAG_8);
    result.scriptPos = (u32)(uintptr_t)scriptPos + MOVE_PLAYER_COMMAND_LENGTH;
    result.status = 1;
    return result;
}

/* CutsceneCmd_move_player_in_facing_direction(r5 = cutscene state, r7 = script
 * cursor, r4 = value carried in) -> r0/nz, r4, r7.  r1/r2 stay whatever the last
 * guest call left behind. */
Next CutsceneCmd_move_player_in_facing_direction(void) {
    MovePlayerResult result = move_player_in_facing_direction(G(CutsceneState, R5), G(u8, R7), R4);
    R0 = result.status;
    R4 = result.r4;
    R7 = result.scriptPos;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_ow_player_cmd_8037cc4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 result; u8 *base; } call_ReadMapScriptByte_result_CutsceneCmd_ow_player_cmd_8037cc4;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_CutsceneCmd_ow_player_cmd_8037cc4 call_ReadMapScriptByte_CutsceneCmd_ow_player_cmd_8037cc4(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_CutsceneCmd_ow_player_cmd_8037cc4){ result, base };
}

u32 update_ow_player_script_timer(u32 timer);
typedef struct { u32 result; u32 value; } call_owPlayer_809e218_result;
/* generated wrapper: owPlayer_809e218 calls its typed function update_ow_player_script_timer directly (C values, no guest registers) */
static inline call_owPlayer_809e218_result call_owPlayer_809e218(u32 timer) {
    u32 result = update_ow_player_script_timer(timer);
    return (call_owPlayer_809e218_result){ result, A_eStruct200ace0 };
}

/* CutsceneCmd_ow_player_cmd_8037cc4 (08037CC4-08037CE4, bn6f map_script_cutscene.s:5239)
 * Reads two script bytes. The second byte is an index into the script at scriptBase;
 * 0xFF means "no index", and the first byte is used directly. The chosen value is passed
 * to owPlayer_809e218, then the script position advances by 3 and the command returns 1. */
typedef struct {
    u32 r0;             /* always 1: command completed */
    u32 r1, r3;         /* results of owPlayer_809e218 */
    u32 r4;             /* second script byte (the index) */
    u32 r6;             /* always 1 (the second read's selector) */
    u32 r7;             /* script position after the advance */
    u32 r7_before_add;  /* script position before the advance: source of the C/V flags */
} OwPlayerCmdResult;

static OwPlayerCmdResult owPlayerCmd(u8 *scriptBase, u8 *scriptPos) {
    OwPlayerCmdResult out;

    /* First script byte: the default value passed to owPlayer_809e218. */
    call_ReadMapScriptByte_result_CutsceneCmd_ow_player_cmd_8037cc4 first = call_ReadMapScriptByte_CutsceneCmd_ow_player_cmd_8037cc4(2, scriptPos);
    u32 param = first.result;

    /* Second script byte: an index into the script, or 0xFF to keep the first byte. */
    call_ReadMapScriptByte_result_CutsceneCmd_ow_player_cmd_8037cc4 second = call_ReadMapScriptByte_CutsceneCmd_ow_player_cmd_8037cc4(1, first.base);
    u32 index = second.result;
    if (index != 0xFF)
        param = scriptBase[index];

    call_owPlayer_809e218_result player = call_owPlayer_809e218(param);

    /* Advance the script position by 3 (the flags come from that ADDS in the adapter). */
    out.r0 = 1;
    out.r1 = player.result;
    out.r3 = player.value;
    out.r4 = index;
    out.r6 = 1;
    out.r7_before_add = (u32)(uintptr_t)second.base;
    out.r7 = (u32)(uintptr_t)second.base + 3;
    return out;
}

/* r5 = script base, r7 = script position -> r0, r1, r3, r4, r6, r7, flags */
Next CutsceneCmd_ow_player_cmd_8037cc4(void) {
    OwPlayerCmdResult res = owPlayerCmd(G(u8, R5), G(u8, R7));
    /* Register results, grouped two per line with the comma operator. */
    R0 = res.r0, R1 = res.r1, R3 = res.r3;
    R4 = res.r4, R6 = res.r6, R7 = res.r7;
    SET_FLAGS_ADD(res.r7_before_add, 3);  /* ADDS r7, #3: sets N, Z, C and V */
    SET_FLAGS_NZ(res.r0);                 /* MOV r0, #1: then N and Z from 1 */
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_write_S200ace0_unk_20 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r6, r7; } call_ReadMapScriptWord_result_CutsceneCmd_write_S200ace0_unk_20;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_CutsceneCmd_write_S200ace0_unk_20 call_ReadMapScriptWord_CutsceneCmd_write_S200ace0_unk_20(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_CutsceneCmd_write_S200ace0_unk_20){ R4, R6, R7 };
}

typedef struct { u32 r1; } call_owPlayer_writeS200aec0_Unk20_809e496_result;
/* register form: generated wrapper: owPlayer_writeS200aec0_Unk20_809e496 has no typed C interface yet */
static inline call_owPlayer_writeS200aec0_Unk20_809e496_result call_owPlayer_writeS200aec0_Unk20_809e496(u32 r0) {
    R0 = r0;
    GUEST_CALL(owPlayer_writeS200aec0_Unk20_809e496);
    return (call_owPlayer_writeS200aec0_Unk20_809e496_result){ R1 };
}

/* CutsceneCmd_write_S200ace0_unk_20 (08037CE4): read one map script word, write
 * it to the owPlayer S200aec0 slot via r4, then skip the 5-byte command. */

typedef struct {
    u32 cursor_before;   /* script cursor (r7) as ReadMapScriptWord left it */
    u32 cursor_after;    /* cursor after skipping the 5-byte command */
} CutsceneCursorStep;

static CutsceneCursorStep cutscene_write_unk20(u32 script_cursor) {
    /* ReadMapScriptWord with r6 = 1 reads the word the command writes. */
    call_ReadMapScriptWord_result_CutsceneCmd_write_S200ace0_unk_20 read = call_ReadMapScriptWord_CutsceneCmd_write_S200ace0_unk_20(1, script_cursor);

    /* Store the word via owPlayer; the returned r1 is left in guest state by the wrapper. */
    call_owPlayer_writeS200aec0_Unk20_809e496(read.r4);

    CutsceneCursorStep step;
    step.cursor_before = read.r7;
    step.cursor_after = read.r7 + 5;
    return step;
}

/* ReadMapScriptWord leaves r4, r6, r7 in guest state; the owPlayer call leaves r1.
 * Here r7 advances past the command and r0 is set to 1. The flags follow the
 * original's last flag-setting instructions: ADDS r7, #5 sets C and V, then
 * MOVS r0, #1 sets N and Z. */
Next CutsceneCmd_write_S200ace0_unk_20(void) {
    CutsceneCursorStep step = cutscene_write_unk20(R7);
    R7 = step.cursor_after;
    R0 = 1;
    SET_FLAGS_ADD(step.cursor_before, 5);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_transform_player_navi_sprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r7; } call_ReadMapScriptByte_result_CutsceneCmd_transform_player_navi_sprite;
/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_CutsceneCmd_transform_player_navi_sprite call_ReadMapScriptByte_CutsceneCmd_transform_player_navi_sprite(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_CutsceneCmd_transform_player_navi_sprite){ R4, R7 };
}

typedef struct { u32 r3; } call_owPlayer_setS2000aa0_param0x0to0x2_809e2c8_result;
/* register form: generated wrapper: owPlayer_setS2000aa0_param0x0to0x2_809e2c8 has no typed C interface yet */
static inline call_owPlayer_setS2000aa0_param0x0to0x2_809e2c8_result call_owPlayer_setS2000aa0_param0x0to0x2_809e2c8(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(owPlayer_setS2000aa0_param0x0to0x2_809e2c8);
    return (call_owPlayer_setS2000aa0_param0x0to0x2_809e2c8_result){ R3 };
}

typedef struct { u32 r1, r2, r3; } call_owPlayer_setS2000aa0_param0x0to0x2_with0x40_0x40_0x0_respectively_809e2c2_result;
/* register form: generated wrapper: owPlayer_setS2000aa0_param0x0to0x2_with0x40_0x40_0x0_respectively_809e2c2 has no typed C interface yet */
static inline call_owPlayer_setS2000aa0_param0x0to0x2_with0x40_0x40_0x0_respectively_809e2c2_result call_owPlayer_setS2000aa0_param0x0to0x2_with0x40_0x40_0x0_respectively_809e2c2(void) {
    GUEST_CALL(owPlayer_setS2000aa0_param0x0to0x2_with0x40_0x40_0x0_respectively_809e2c2);
    return (call_owPlayer_setS2000aa0_param0x0to0x2_with0x40_0x40_0x0_respectively_809e2c2_result){ R1, R2, R3 };
}

typedef struct { bool z, n, c; } call_TestCutsceneFlag_result_CutsceneCmd_transform_player_navi_sprite;
/* register form: generated wrapper: TestCutsceneFlag has no typed C interface yet */
static inline call_TestCutsceneFlag_result_CutsceneCmd_transform_player_navi_sprite call_TestCutsceneFlag_CutsceneCmd_transform_player_navi_sprite(u32 r0, CutsceneState *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(TestCutsceneFlag);
    return (call_TestCutsceneFlag_result_CutsceneCmd_transform_player_navi_sprite){ ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG() };
}

void set_cutscene_flag_bit(CutsceneState *state, u32 flag_index);
/* generated wrapper: SetCutsceneFlag calls its typed function set_cutscene_flag_bit directly (C values, no guest registers) */
static inline void call_SetCutsceneFlag_CutsceneCmd_transform_player_navi_sprite(u32 flag_index, CutsceneState *state) {
    set_cutscene_flag_bit(state, flag_index);
}

typedef struct { u32 r4, r7; } call_ReadMapScriptSignedByte_result_CutsceneCmd_transform_player_navi_sprite;
/* register form: generated wrapper: ReadMapScriptSignedByte has no typed C interface yet */
static inline call_ReadMapScriptSignedByte_result_CutsceneCmd_transform_player_navi_sprite call_ReadMapScriptSignedByte_CutsceneCmd_transform_player_navi_sprite(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptSignedByte);
    return (call_ReadMapScriptSignedByte_result_CutsceneCmd_transform_player_navi_sprite){ R4, R7 };
}

typedef struct { u32 r3, r4; } call_owPlayer_offsetS2000aa0_param0x0to0x2_809e2dc_result;
/* register form: generated wrapper: owPlayer_offsetS2000aa0_param0x0to0x2_809e2dc has no typed C interface yet */
static inline call_owPlayer_offsetS2000aa0_param0x0to0x2_809e2dc_result call_owPlayer_offsetS2000aa0_param0x0to0x2_809e2dc(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(owPlayer_offsetS2000aa0_param0x0to0x2_809e2dc);
    return (call_owPlayer_offsetS2000aa0_param0x0to0x2_809e2dc_result){ R3, R4 };
}

typedef struct { u32 r1; } call_ClearCutsceneFlag_result_CutsceneCmd_transform_player_navi_sprite;
/* register form: generated wrapper: ClearCutsceneFlag has no typed C interface yet */
static inline call_ClearCutsceneFlag_result_CutsceneCmd_transform_player_navi_sprite call_ClearCutsceneFlag_CutsceneCmd_transform_player_navi_sprite(u32 r0, CutsceneState *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(ClearCutsceneFlag);
    return (call_ClearCutsceneFlag_result_CutsceneCmd_transform_player_navi_sprite){ R1 };
}

/* Result of one step of the transform command. The adapter writes r0, r6 and r7 from it.
 * The C and V flags come from the original's last ADDS/SUBS, expressed as the add
 * flag_lhs + flag_rhs. N and Z come from the result in r0. */
typedef struct {
    u32 result;          /* r0: 1 = command done, 0 = transform timer still running */
    u32 r6_after;        /* r6 left by the last script read */
    u32 script_cursor;   /* r7: script position after this command */
    u32 flag_lhs;        /* operands of the final add, for C and V */
    u32 flag_rhs;
} NaviTransformStep;

static NaviTransformStep transform_player_navi_sprite(CutsceneState *state, u32 cursor) {
    NaviTransformStep step;
    call_ReadMapScriptByte_result_CutsceneCmd_transform_player_navi_sprite rd;
    call_ReadMapScriptSignedByte_result_CutsceneCmd_transform_player_navi_sprite srd;
    u32 subcmd;
    u32 p0, p1, p2;
    u8 *timer_addr; u32 timer, timer_after;

    /* First byte selects the subcommand. */
    rd = call_ReadMapScriptByte_CutsceneCmd_transform_player_navi_sprite(1, cursor);
    subcmd = rd.r4;
    cursor = rd.r7;

    if (subcmd == 0) {
        /* Set a custom transform: three script bytes give its parameters. */
        rd = call_ReadMapScriptByte_CutsceneCmd_transform_player_navi_sprite(2, cursor); p0 = rd.r4; cursor = rd.r7;
        rd = call_ReadMapScriptByte_CutsceneCmd_transform_player_navi_sprite(3, cursor); p1 = rd.r4; cursor = rd.r7;
        rd = call_ReadMapScriptByte_CutsceneCmd_transform_player_navi_sprite(4, cursor); p2 = rd.r4; cursor = rd.r7;
        call_owPlayer_setS2000aa0_param0x0to0x2_809e2c8(p0, p1, p2);
        step.result = 1;
        step.r6_after = 4;
        step.script_cursor = cursor + 5;
        step.flag_lhs = cursor;
        step.flag_rhs = 5;
    } else if (subcmd == 1) {
        /* Set the default transform. */
        call_owPlayer_setS2000aa0_param0x0to0x2_with0x40_0x40_0x0_respectively_809e2c2();
        step.result = 1;
        step.r6_after = 1;
        step.script_cursor = cursor + 2;
        step.flag_lhs = cursor;
        step.flag_rhs = 2;
    } else {
        /* Set a transform offset that lasts for a number of frames. */
        timer_addr = &state->TransformPlayerNaviSpriteTimer;

        /* First time through (flag clear): claim the flag and read the timer length. */
        if (call_TestCutsceneFlag_CutsceneCmd_transform_player_navi_sprite(CUTSCENE_FLAG_9, state).z) {
            call_SetCutsceneFlag_CutsceneCmd_transform_player_navi_sprite(CUTSCENE_FLAG_9, state);
            rd = call_ReadMapScriptByte_CutsceneCmd_transform_player_navi_sprite(2, cursor);
            cursor = rd.r7;
            *timer_addr = rd.r4;
        }

        /* Three signed parameters for the offset. */
        srd = call_ReadMapScriptSignedByte_CutsceneCmd_transform_player_navi_sprite(3, cursor); p0 = srd.r4; cursor = srd.r7;
        srd = call_ReadMapScriptSignedByte_CutsceneCmd_transform_player_navi_sprite(4, cursor); p1 = srd.r4; cursor = srd.r7;
        srd = call_ReadMapScriptSignedByte_CutsceneCmd_transform_player_navi_sprite(5, cursor); p2 = srd.r4; cursor = srd.r7;
        call_owPlayer_offsetS2000aa0_param0x0to0x2_809e2dc(p0, p1, p2);

        /* Count the timer down. The original's flags come from (timer - 1). */
        timer = (u32)*timer_addr;
        timer_after = timer - 1;
        *timer_addr = timer_after;
        step.r6_after = 5;

        if ((s32)timer_after > 0) {
            /* Timer still running: wait, and the script does not advance. */
            step.result = 0;
            step.script_cursor = cursor;
            step.flag_lhs = timer;
            step.flag_rhs = 0xFFFFFFFFu;   /* timer + (-1): same C and V as timer - 1 */
        } else {
            /* Timer expired: release the flag and move past the command. */
            call_ClearCutsceneFlag_CutsceneCmd_transform_player_navi_sprite(CUTSCENE_FLAG_9, state);
            step.result = 1;
            step.script_cursor = cursor + 6;
            step.flag_lhs = cursor;
            step.flag_rhs = 6;
        }
    }
    return step;
}

/* CutsceneCmd_transform_player_navi_sprite (0x08037CF8):
 * inputs r5 (cutscene state), r7 (script cursor), lr; outputs r0, r6, r7, flags. */
Next CutsceneCmd_transform_player_navi_sprite(void) {
    NaviTransformStep step = transform_player_navi_sprite(G(CutsceneState, R5), R7);
    R0 = step.result;
    R6 = step.r6_after;
    R7 = step.script_cursor;
    SET_FLAGS_ADD(step.flag_lhs, step.flag_rhs);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_set_ow_player_navi_color_shader ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 result; u8 *base; } call_ReadMapScriptByte_result_CutsceneCmd_set_ow_player_navi_color_shader;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_CutsceneCmd_set_ow_player_navi_color_shader call_ReadMapScriptByte_CutsceneCmd_set_ow_player_navi_color_shader(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_CutsceneCmd_set_ow_player_navi_color_shader){ result, base };
}

MapScriptHalfword read_map_script_halfword(const u8 *operand);
typedef struct { u32 halfword; u32 low_byte; u32 value; } call_ReadMapScriptHalfword_result_CutsceneCmd_set_ow_player_navi_color_shader;
/* generated wrapper: ReadMapScriptHalfword calls its typed function read_map_script_halfword directly (C values, no guest registers) */
static inline call_ReadMapScriptHalfword_result_CutsceneCmd_set_ow_player_navi_color_shader call_ReadMapScriptHalfword_CutsceneCmd_set_ow_player_navi_color_shader(u32 r6, u8 *r7) {
    MapScriptHalfword result = read_map_script_halfword(G(u8, (u32)(uintptr_t)r7 + r6));
    return (call_ReadMapScriptHalfword_result_CutsceneCmd_set_ow_player_navi_color_shader){ result.halfword, result.low_byte, (u32)(uintptr_t)r7 };
}

typedef struct { u32 r3; } call_SetOWPlayerNaviColorShader_result;
/* register form: generated wrapper: SetOWPlayerNaviColorShader has no typed C interface yet */
static inline call_SetOWPlayerNaviColorShader_result call_SetOWPlayerNaviColorShader(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetOWPlayerNaviColorShader);
    return (call_SetOWPlayerNaviColorShader_result){ R3 };
}

typedef struct { u32 r3; } call_SetDefaultOWPlayerNaviColorShader_result;
/* register form: generated wrapper: SetDefaultOWPlayerNaviColorShader has no typed C interface yet */
static inline call_SetDefaultOWPlayerNaviColorShader_result call_SetDefaultOWPlayerNaviColorShader(void) {
    GUEST_CALL(SetDefaultOWPlayerNaviColorShader);
    return (call_SetDefaultOWPlayerNaviColorShader_result){ R3 };
}

/* CutsceneCmd_set_ow_player_navi_color_shader (0x08037D80):
 * Script command that sets the overworld player's Navi color shader.
 * The next script byte selects the mode: 1 = default shader, anything else
 * (0 in practice) = custom shader, which reads a halfword from the script.
 * The command advances the script position past its operands and returns 1.
 *
 * Flags: the original's last flag-setting instruction is the ADDS that advances
 * the script position (add r7, #2 or #4). MOVS r0, #1 afterwards only sets N and Z,
 * so C and V come from that ADDS and N and Z come from the result 1.
 */

#define NAVI_SHADER_MODE_DEFAULT 1

typedef struct {
    u32 r0;          /* command result, always 1 */
    u32 r4;          /* mode byte (default path) or shader halfword (custom path) */
    u32 r6;
    u32 script_pos;  /* script position after the command's operands */
    u32 add_lhs;     /* script position entering the final ADDS */
    u32 add_rhs;     /* immediate of the final ADDS: 2 (default) or 4 (custom) */
} NaviColorShaderCmdResult;

static NaviColorShaderCmdResult cutscene_set_ow_player_navi_color_shader(u8 *script_pos) {
    NaviColorShaderCmdResult out;
    call_ReadMapScriptByte_result_CutsceneCmd_set_ow_player_navi_color_shader mode_read = call_ReadMapScriptByte_CutsceneCmd_set_ow_player_navi_color_shader(1, script_pos);
    u32 mode = mode_read.result;

    if (mode == NAVI_SHADER_MODE_DEFAULT) {
        /* Default shader: one operand byte, already consumed. */
        call_SetDefaultOWPlayerNaviColorShader();
        out.r4 = mode;
        out.r6 = 1;
        out.add_lhs = (u32)(uintptr_t)mode_read.base;
        out.add_rhs = 2;
    } else {
        /* Custom shader: read the halfword operand and apply it. */
        call_ReadMapScriptHalfword_result_CutsceneCmd_set_ow_player_navi_color_shader shader_read =
            call_ReadMapScriptHalfword_CutsceneCmd_set_ow_player_navi_color_shader(2, mode_read.base);
        call_SetOWPlayerNaviColorShader(shader_read.halfword);
        out.r4 = shader_read.halfword;
        out.r6 = shader_read.low_byte;
        out.add_lhs = shader_read.value;
        out.add_rhs = 4;
    }

    out.script_pos = out.add_lhs + out.add_rhs;
    out.r0 = 1;
    return out;
}

Next CutsceneCmd_set_ow_player_navi_color_shader(void) {
    NaviColorShaderCmdResult res = cutscene_set_ow_player_navi_color_shader(G(u8, R7));
    R0 = res.r0;
    R4 = res.r4;
    R6 = res.r6;
    R7 = res.script_pos;
    SET_FLAGS_ADD(res.add_lhs, res.add_rhs);  /* C and V from the final ADDS */
    SET_FLAGS_NZ(R0);                         /* N and Z from MOVS r0, #1 */
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_write_or_offset_ow_player_fixed_anim_select_8037dac ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result; u8 *base; } call_ReadMapScriptByte_result_CutsceneCmd_write_or_offset_ow_player_fixed_anim_select_8037dac;
u8 read_map_script_byte(u8 *base, u32 offset);
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_CutsceneCmd_write_or_offset_ow_player_fixed_anim_select_8037dac call_ReadMapScriptByte_CutsceneCmd_write_or_offset_ow_player_fixed_anim_select_8037dac(u32 offset, u8 *base) {
    u8 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_CutsceneCmd_write_or_offset_ow_player_fixed_anim_select_8037dac){ result, base };
}

u32 get_ow_player_facing_direction(u32 unused);
/* generated wrapper: GetOWPlayerFacingDirection calls its typed function get_ow_player_facing_direction directly (C values, no guest registers) */
static inline u32 call_GetOWPlayerFacingDirection(void) {
    return get_ow_player_facing_direction(A_eToolkit);
}

void set_owPlayer_fixed_animation_select(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c(u32 animation_select) {
    set_owPlayer_fixed_animation_select((u8)animation_select);
}

/* Values the command computes for its caller. */
typedef struct {
    u32 last_value;     /* the mode byte (0), or the animation index in relative mode */
    u32 next_script_pos;
} FixedAnimSelectResult;

/* Read the animation index and mode from the map script, then set the player's
 * fixed animation. Mode 0 uses the index as-is; mode != 0 offsets it by the
 * player's facing direction. */
static FixedAnimSelectResult write_fixed_anim_select(const u8 *script_vars, u8 *script_pos) {
    enum {
        PARAM_MODE = 1,
        PARAM_INDEX_SOURCE = 2,
        PARAM_INDEX_IMMEDIATE = 3,
        INDEX_IS_IMMEDIATE = 0xFF,
        COMMAND_SIZE_CutsceneCmd_write_or_offset_ow_player_fixed_anim_select_8037dac = 4
    };
    FixedAnimSelectResult out;
    call_ReadMapScriptByte_result_CutsceneCmd_write_or_offset_ow_player_fixed_anim_select_8037dac read;
    u32 anim_index, anim_select, last_value;

    /* Index source byte: the marker means the real index follows as an immediate
     * byte; otherwise it selects an entry of the script's variable table. */
    read = call_ReadMapScriptByte_CutsceneCmd_write_or_offset_ow_player_fixed_anim_select_8037dac(PARAM_INDEX_SOURCE, script_pos);
    script_pos = read.base;
    if (read.result == INDEX_IS_IMMEDIATE) {
        read = call_ReadMapScriptByte_CutsceneCmd_write_or_offset_ow_player_fixed_anim_select_8037dac(PARAM_INDEX_IMMEDIATE, script_pos);
        script_pos = read.base;
        anim_index = read.result;
    } else {
        anim_index = script_vars[read.result];
    }

    /* Mode byte: 0 = absolute, nonzero = relative to facing direction. */
    read = call_ReadMapScriptByte_CutsceneCmd_write_or_offset_ow_player_fixed_anim_select_8037dac(PARAM_MODE, script_pos);
    script_pos = read.base;
    last_value = read.result;
    anim_select = anim_index;
    if (last_value != 0) {
        last_value = anim_index;
        anim_select = call_GetOWPlayerFacingDirection() + anim_index;
    }

    call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c(anim_select);

    out.last_value = last_value;
    out.next_script_pos = (uintptr_t)script_pos + COMMAND_SIZE_CutsceneCmd_write_or_offset_ow_player_fixed_anim_select_8037dac;
    return out;
}

/* Thin adapter: r5 = script variable table, r7 = script position in; r4, r7 out
 * (r1 and r3 stay as the last callee leaves them); flags as MOV r0, #1 leaves them. */
Next CutsceneCmd_write_or_offset_ow_player_fixed_anim_select_8037dac(void) {
    FixedAnimSelectResult res = write_fixed_anim_select(G(u8, R5), G(u8, R7));
    R4 = res.last_value;
    R7 = res.next_script_pos;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_set_player_coords_anim_facing_as_npc ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r7; } call_ReadMapScriptByte_result_CutsceneCmd_set_player_coords_anim_facing_as_npc;
/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_CutsceneCmd_set_player_coords_anim_facing_as_npc call_ReadMapScriptByte_CutsceneCmd_set_player_coords_anim_facing_as_npc(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_CutsceneCmd_set_player_coords_anim_facing_as_npc){ R4, R7 };
}

/* register form: generated wrapper: owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4 has no typed C interface yet */
static inline void call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4);
}

void set_owPlayer_fixed_animation_select(u8 animation_select);
/* generated wrapper: owPlayer_setS200ace0_fixedAnimationSelect_809e13c calls its typed function set_owPlayer_fixed_animation_select directly (C values, no guest registers) */
static inline void call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_CutsceneCmd_set_player_coords_anim_facing_as_npc(u32 animation_select) {
    set_owPlayer_fixed_animation_select((u8)animation_select);
}

typedef struct { u32 r3; } call_SetOWPlayerFacingDirection_result;
/* register form: generated wrapper: SetOWPlayerFacingDirection has no typed C interface yet */
static inline call_SetOWPlayerFacingDirection_result call_SetOWPlayerFacingDirection_CutsceneCmd_set_player_coords_anim_facing_as_npc(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetOWPlayerFacingDirection);
    return (call_SetOWPlayerFacingDirection_result){ R3 };
}

/* Result of CutsceneCmd_set_player_coords_anim_facing_as_npc.
 * facingByte: second script byte, passed to SetOWPlayerFacingDirection (final r4).
 * scriptPtrBefore: script pointer before skipping the 3 operand bytes (the ADDS flags come from it).
 * scriptPtrAfter: script pointer after skipping them (final r7). */
typedef struct {
    u32 facingByte;
    u32 scriptPtrBefore;
    u32 scriptPtrAfter;
} NpcPlayerCoordsResult;

/* Move the player onto the NPC's position and animation, then face the player
 * in the direction given by the next script byte. Skips the 3 operand bytes. */
static NpcPlayerCoordsResult set_player_coords_anim_facing_as_npc(u32 scriptPtr) {
    NpcPlayerCoordsResult result;
    call_ReadMapScriptByte_result_CutsceneCmd_set_player_coords_anim_facing_as_npc indexRead;
    call_ReadMapScriptByte_result_CutsceneCmd_set_player_coords_anim_facing_as_npc facingRead;
    u32 *npc;

    /* First script byte is the NPC index; NPC objects are fixed-size records. */
    indexRead = call_ReadMapScriptByte_CutsceneCmd_set_player_coords_anim_facing_as_npc(1, scriptPtr);
    npc = G(u32, A_eOverworldNPCObjects + indexRead.r4 * (u32)sizeof(OverworldNPCObject));

    /* Place the player at the NPC's coordinates and copy its animation. */
    call_owPlayer_indirectlySetPlayerCoordsMaybe_809e1a4(
        npc[9],
        npc[10],
        npc[11]);
    call_owPlayer_setS200ace0_fixedAnimationSelect_809e13c_CutsceneCmd_set_player_coords_anim_facing_as_npc(
        G(OverworldNPCObject, npc)->AnimationSelect);

    /* Second script byte is the facing direction. */
    facingRead = call_ReadMapScriptByte_CutsceneCmd_set_player_coords_anim_facing_as_npc(2, indexRead.r7);
    call_SetOWPlayerFacingDirection_CutsceneCmd_set_player_coords_anim_facing_as_npc(facingRead.r4);

    result.facingByte = facingRead.r4;
    result.scriptPtrBefore = facingRead.r7;
    result.scriptPtrAfter = facingRead.r7 + 3;
    return result;
}

/* CutsceneCmd_set_player_coords_anim_facing_as_npc (0x08037DE0).
 * Returns r0 = 1.
 * Flags: ADDS r7, #3 sets C/V; the final MOVS r0, #1 sets N/Z. */
Next CutsceneCmd_set_player_coords_anim_facing_as_npc(void) {
    NpcPlayerCoordsResult res = set_player_coords_anim_facing_as_npc(R7);
    R0 = 1;
    R4 = res.facingByte;
    R7 = res.scriptPtrAfter;
    SET_FLAGS_ADD(res.scriptPtrBefore, 3);
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_spawn_free_ow_map_object_specials ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 script_byte, script_pointer; } call_ReadMapScriptByte_result_CutsceneCmd_spawn_free_ow_map_object_specials;
/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_CutsceneCmd_spawn_free_ow_map_object_specials call_ReadMapScriptByte_CutsceneCmd_spawn_free_ow_map_object_specials(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_CutsceneCmd_spawn_free_ow_map_object_specials){ R4, R7 };
}

/* Sub-command handler call through a code address. Thumb table entries are passed
 * straight to GUEST_CALL_ADDR. The handler also receives the script byte, and the
 * value it leaves in that place is returned, since a handler may replace it.
 * Flags and other results are left as the handler leaves them. */
static u32 call_subcmd_handler(u32 handler, u32 script_byte, u32 nibble_bits, u32 table_offset) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = script_byte;
    R1 = nibble_bits;
    R2 = table_offset;
    R3 = handler;
    R4 = script_byte;
    GUEST_CALL_ADDR(handler);
    return R4;
}

/* The high nibble of the script byte selects the map object sub-command. */
#define SUBCMD_SELECT_MASK 0xF0

/* Read one script byte, then run the sub-command (spawn or free overworld map
 * objects) its high nibble selects. The table holds one 4-byte Thumb address per
 * sub-command, indexed by (byte & SUBCMD_SELECT_MASK) >> 2.
 * Returns the script byte value as the handler leaves it. */
static u32 run_cutscene_special(u32 script_pointer) {
    call_ReadMapScriptByte_result_CutsceneCmd_spawn_free_ow_map_object_specials read = call_ReadMapScriptByte_CutsceneCmd_spawn_free_ow_map_object_specials(1, script_pointer);
    u32 script_byte = read.script_byte;
    u32 nibble_bits = script_byte & SUBCMD_SELECT_MASK;
    u32 table_offset = nibble_bits >> 2;    /* 4 bytes per table entry */
    u32 handler = off_8037E38[table_offset / sizeof(*off_8037E38)];
    return call_subcmd_handler(handler, script_byte, nibble_bits, table_offset);
}

/* Thin adapter: the flags and the other result registers come from the handler
 * call; only the script byte value is written back here. */
Next CutsceneCmd_spawn_free_ow_map_object_specials(void) {
    R4 = run_cutscene_special(R7);
    RETURN_TO_CALLER();
}

/* ── MapScriptSubCmd_spawn_ow_map_object ── */
/* MapScriptSubCmd_spawn_ow_map_object (0x08037E4C): map script subcommand that
 * spawns an overworld map object and records it in one of the cutscene state's
 * 16 owMapObjectPtrs slots. */

u8 read_map_script_byte(u8 *base, u32 offset);
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline u32 call_read_map_script_byte_MapScriptSubCmd_spawn_ow_map_object(u8 *command, u32 byte_offset) {
    return read_map_script_byte(command, byte_offset);
}

MapScriptHalfword read_map_script_halfword(const u8 *operand);
/* generated wrapper: ReadMapScriptHalfword calls its typed function read_map_script_halfword directly (C values, no guest registers) */
static inline u32 call_read_map_script_halfword_MapScriptSubCmd_spawn_ow_map_object(u8 *command, u32 byte_offset) {
    return read_map_script_halfword(G(u8, (u32)(uintptr_t)command + byte_offset)).halfword;
}

MapScriptWord map_script_word_at(u32 offset, u32 script);
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline u32 call_read_map_script_word_MapScriptSubCmd_spawn_ow_map_object(u32 command, u32 byte_offset) {
    return map_script_word_at(byte_offset, command).word;
}

/* register form: calls SpawnOverworldMapObject outside this file, which has no typed C interface yet */
static u32 spawn_overworld_map_object(u32 type, u32 halfword_3, u32 halfword_5, u32 halfword_7,
                                      u32 word_9, u32 slot_address, u32 command) {
    R0 = type;
    R1 = halfword_3 << 16;   /* the halfword parameters ride in the top 16 bits of r1..r3 */
    R2 = halfword_5 << 16;
    R3 = halfword_7 << 16;
    R4 = word_9;
    R6 = slot_address;       /* the cutscene-state slot the new object belongs in */
    R7 = command;
    GUEST_CALL(SpawnOverworldMapObject);
    return R5;               /* the new object's pointer comes back in r5 */
}

/* What the subcommand leaves for the script interpreter: r4 = the command's
 * word parameter, r5 = the cutscene state pointer (unchanged), r7 = the script
 * pointer past this 13-byte command.  r1/r2 are not carried here: the original
 * just leaves whatever SpawnOverworldMapObject last put in them. */
typedef struct {
    u32 word_param;
    u32 cutscene_state;
    u32 next_command;
} OwMapObjectSpawnResult;

/* Handle the "spawn overworld map object" subcommand.
 * cutscene_state (r5) is the running cutscene state, slot (r4) is the slot
 * number taken from the script (only the low 4 bits count, selecting one of
 * the 16 owMapObjectPtrs entries), command (r7) points at the current script
 * command, laid out as:
 *   +2        byte      object type
 *   +3,+5,+7  halfword  parameters handed to the spawn, packed up top
 *   +9        word      extra parameter */
static OwMapObjectSpawnResult spawn_ow_map_object_from_script(u32 cutscene_state_addr, u32 slot, u8 *command) {
    CutsceneState *cutscene_state = G(CutsceneState, cutscene_state_addr);
    u32 *slot_address = G(u32, cutscene_state_addr + oCutsceneState_owMapObjectPtrs_44 + (slot & 0xF) * 4);

    u32 type       = call_read_map_script_byte_MapScriptSubCmd_spawn_ow_map_object(command, 2);
    u32 halfword_3 = call_read_map_script_halfword_MapScriptSubCmd_spawn_ow_map_object(command, 3);
    u32 halfword_5 = call_read_map_script_halfword_MapScriptSubCmd_spawn_ow_map_object(command, 5);
    u32 halfword_7 = call_read_map_script_halfword_MapScriptSubCmd_spawn_ow_map_object(command, 7);
    u32 word_9     = call_read_map_script_word_MapScriptSubCmd_spawn_ow_map_object((uintptr_t)command, 9);

    u32 object = spawn_overworld_map_object(type, halfword_3, halfword_5, halfword_7,
                                            word_9, (u32)(uintptr_t)slot_address, (uintptr_t)command);
    *slot_address = object;   /* the slot now owns the spawned object */

    OwMapObjectSpawnResult result;
    result.word_param     = word_9;          /* r4: word parameter passed on to the interpreter */
    result.cutscene_state = cutscene_state_addr;  /* r5: the original preserves it */
    result.next_command   = (uintptr_t)command + 13;    /* r7: skip the 13-byte command */
    return result;
}

/* MapScriptSubCmd_spawn_ow_map_object(r4 = slot, r5 = cutscene state, r7 = script command)
 * -> nz r1 r2 r4 r5 r7 */
Next MapScriptSubCmd_spawn_ow_map_object(void) {
    OwMapObjectSpawnResult r = spawn_ow_map_object_from_script(R5, R4, G(u8, R7));
    R4 = r.word_param;
    R5 = r.cutscene_state;
    R7 = r.next_command;
    R0 = 1;            /* subcommand handled; "mov r0, #1" also sets the final nz */
    SET_FLAGS_NZ(R0);  /* r1/r2 stay exactly as SpawnOverworldMapObject left them */
    RETURN_TO_CALLER();
}

/* ── MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_player ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; } call_ReadOWPlayerObjectCoords_result;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result call_ReadOWPlayerObjectCoords(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result){ R0, R1, R2, R3 };
}

typedef struct { u32 r4, r7; } call_ReadMapScriptHalfword_result_MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_player;
/* register form: generated wrapper: ReadMapScriptHalfword has no typed C interface yet */
static inline call_ReadMapScriptHalfword_result_MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_player call_ReadMapScriptHalfword_MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_player(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptHalfword);
    return (call_ReadMapScriptHalfword_result_MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_player){ R4, R7 };
}

typedef struct { u32 r4, r7; } call_ReadMapScriptByte_result_MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_player;
/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_player call_ReadMapScriptByte_MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_player(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_player){ R4, R7 };
}

typedef struct { u32 r4, r7; } call_ReadMapScriptWord_result_MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_player;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_player call_ReadMapScriptWord_MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_player(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_player){ R4, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6; } call_SpawnOverworldMapObject_result;
/* register form: generated wrapper: SpawnOverworldMapObject has no typed C interface yet */
static inline call_SpawnOverworldMapObject_result call_SpawnOverworldMapObject(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(SpawnOverworldMapObject);
    return (call_SpawnOverworldMapObject_result){ R1, R2, R3, R4, R5, R6 };
}

/* Offsets of this command's arguments from the script pointer */
enum {
    ARG_OBJECT_TYPE = 2,    /* byte */
    ARG_X_OFFSET    = 3,    /* halfword */
    ARG_Y_OFFSET    = 5,    /* halfword */
    ARG_Z_OFFSET    = 7,    /* halfword */
    ARG_SPAWN_PARAM = 9,    /* word */
    COMMAND_LENGTH  = 0xD
};

/* Spawn an overworld map object at an offset from the overworld player, and
 * keep its pointer in one of the cutscene's 16 map object slots.
 * Returns the script pointer advanced past this command. */
static u32 spawn_map_object_near_player(u32 slot_arg, u32 cutscene_state_addr, u32 script) {
    CutsceneState *cutscene_state = G(CutsceneState, cutscene_state_addr);
    u32 *slot = G(u32, cutscene_state_addr + oCutsceneState_owMapObjectPtrs_44 + ((slot_arg & 0xF) << 2));

    call_ReadOWPlayerObjectCoords_result player = call_ReadOWPlayerObjectCoords();

    /* The script's offsets are whole units; coordinates are 16.16 fixed point */
    call_ReadMapScriptHalfword_result_MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_player x_offset = call_ReadMapScriptHalfword_MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_player(ARG_X_OFFSET, script);
    call_ReadMapScriptHalfword_result_MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_player y_offset = call_ReadMapScriptHalfword_MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_player(ARG_Y_OFFSET, x_offset.r7);
    call_ReadMapScriptHalfword_result_MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_player z_offset = call_ReadMapScriptHalfword_MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_player(ARG_Z_OFFSET, y_offset.r7);
    u32 x = player.r0 + (x_offset.r4 << 16);
    u32 y = player.r1 + (y_offset.r4 << 16);
    u32 z = player.r2 + (z_offset.r4 << 16);

    call_ReadMapScriptByte_result_MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_player type = call_ReadMapScriptByte_MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_player(ARG_OBJECT_TYPE, z_offset.r7);
    call_ReadMapScriptWord_result_MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_player param = call_ReadMapScriptWord_MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_player(ARG_SPAWN_PARAM, type.r7);

    /* r5 of the result is the new object */
    call_SpawnOverworldMapObject_result spawned =
        call_SpawnOverworldMapObject(type.r4, x, y, z, param.r4);
    *slot = spawned.r5;

    return param.r7 + COMMAND_LENGTH;
}

/* MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_player(r4 = slot, r5 = cutscene state,
 * r7 = script pointer) -> r7; r5 is kept, Z clear (continue the script) */
Next MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_player(void) {
    u32 cutscene_state = R5;    /* spawning leaves the new object in r5 */
    R7 = spawn_map_object_near_player(R4, cutscene_state, R7);
    R5 = cutscene_state;
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_npc ── */
/* ------------------------------------------------------------------ */
/* Register-form call helpers                                         */
/* ------------------------------------------------------------------ */

u8 read_map_script_byte(u8 *base, u32 offset);
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline u32 call_read_script_byte(u32 offset, u32 slot_addr, u8 *script_cursor) {
    return read_map_script_byte(script_cursor, offset);
}

MapScriptHalfword read_map_script_halfword(const u8 *operand);
/* generated wrapper: ReadMapScriptHalfword calls its typed function read_map_script_halfword directly (C values, no guest registers) */
static inline u32 call_read_script_halfword_MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_npc(u32 offset, u32 slot_addr, u8 *script_cursor) {
    return read_map_script_halfword(G(u8, (u32)(uintptr_t)script_cursor + offset)).halfword;
}

MapScriptWord map_script_word_at(u32 offset, u32 script);
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline u32 call_read_script_word(u32 offset, u32 slot_addr, u32 script_cursor) {
    return map_script_word_at(offset, script_cursor).word;
}

/* register form: calls SpawnOverworldMapObject outside this file, which has no typed C interface yet */
static u32 spawn_overworld_map_object_MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_npc(u32 kind, u32 x, u32 y, u32 z, u32 arg_word,
                                      u32 slot_addr, u32 script_cursor) {
    R0 = kind;
    R1 = x;
    R2 = y;
    R3 = z;
    R4 = arg_word;                  /* extra argument the spawner reads from r4 */
    R5 = slot_addr;                 /* slot pointer goes in r5 as well... */
    R6 = slot_addr;                 /* ...and in r6 */
    R7 = script_cursor;
    GUEST_CALL(SpawnOverworldMapObject);
    return R5;                      /* the spawned object's pointer comes back in r5 */
}

/* ------------------------------------------------------------------ */
/* Typed implementation                                               */
/* ------------------------------------------------------------------ */

/* Values the command leaves behind for its caller besides r0 = 1. */
typedef struct {
    u32 x, y, z;      /* exit r1..r3: the position the object was spawned at */
    u32 arg_word;     /* exit r4: the script word handed to the spawner */
    u32 slot_addr;    /* exit r6: cutscene-state slot that now holds the object */
} SpawnRelativeResult;

/* Map script sub-command 0x?? (14 bytes): spawn an overworld map object at an
 * overworld NPC's position plus fixed-point offsets, and remember the new
 * object in one of the cutscene state's ow-map-object pointer slots.
 *   byte 2      index of the NPC to spawn relative to
 *   byte 3      object kind (r0 of the spawner)
 *   halfword 4  x offset (fixed point, added shifted left by 16)
 *   halfword 6  y offset
 *   halfword 8  z offset
 *   word   0xA  extra argument passed to the spawner in r4 */
static SpawnRelativeResult spawn_map_object_relative_to_npc(
        u32 slot_sel, u32 cutscene_state_addr, u8 *script_cursor)
{
    CutsceneState *cutscene_state = G(CutsceneState, cutscene_state_addr);
    /* low nibble of the selector picks one of 16 pointer slots in the state */
    u32 *slot_addr = G(u32, cutscene_state_addr + oCutsceneState_owMapObjectPtrs_44
                  + (slot_sel & 0xF) * 4);

    u32 npc_index = call_read_script_byte(2, (u32)(uintptr_t)slot_addr, script_cursor);
    OverworldNPCObject *npc = G(OverworldNPCObject, A_eOverworldNPCObjects + npc_index * sizeof(OverworldNPCObject));
    u32 npc_x = LD32((uintptr_t)npc + oOverworldNPCObject_X);
    u32 npc_y = LD32((uintptr_t)npc + oOverworldNPCObject_Y);
    u32 npc_z = LD32((uintptr_t)npc + oOverworldNPCObject_Z);

    u32 off_x = call_read_script_halfword_MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_npc(4, (u32)(uintptr_t)slot_addr, script_cursor) << 16;
    u32 off_y = call_read_script_halfword_MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_npc(6, (u32)(uintptr_t)slot_addr, script_cursor) << 16;
    u32 off_z = call_read_script_halfword_MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_npc(8, (u32)(uintptr_t)slot_addr, script_cursor) << 16;

    u32 new_x = npc_x + off_x;
    u32 new_y = npc_y + off_y;
    u32 new_z = npc_z + off_z;

    u32 kind = call_read_script_byte(3, (u32)(uintptr_t)slot_addr, script_cursor);
    u32 arg_word = call_read_script_word(0xA, (u32)(uintptr_t)slot_addr, (u32)(uintptr_t)script_cursor);

    u32 spawned = spawn_overworld_map_object_MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_npc(kind, new_x, new_y, new_z,
                                             arg_word, (u32)(uintptr_t)slot_addr, (u32)(uintptr_t)script_cursor);
    *slot_addr = spawned;       /* cutscene state keeps the new object's pointer */

    SpawnRelativeResult out = { new_x, new_y, new_z, arg_word, (u32)(uintptr_t)slot_addr };
    return out;
}

/* ------------------------------------------------------------------ */
/* Thin adapter                                                       */
/* ------------------------------------------------------------------ */

/* MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_npc
 * (r4 = pointer-slot selector, r5 = cutscene state, r7 = script cursor)
 * -> r0 = 1, r1..r3 = spawn position, r4 = script word, r5 unchanged,
 *    r6 = pointer slot, r7 = cursor advanced by the 0xE-byte command;
 *    c/v from the cursor addition, nz from the final r0 = 1. */
Next MapScriptSubCmd_spawn_ow_map_object_relative_to_ow_npc(void) {
    u32 saved_r5 = R5, script_cursor = R7;
    SpawnRelativeResult r = spawn_map_object_relative_to_npc(R4, R5, G(u8, script_cursor));
    R0 = 1, R1 = r.x, R2 = r.y, R3 = r.z;
    R4 = r.arg_word, R5 = saved_r5, R6 = r.slot_addr, R7 = script_cursor + 0xE;
    SET_FLAGS_ADD(script_cursor, 0xE);   /* `adds r7, r7, #0xE` cursor advance */
    SET_FLAGS_NZ(1);                     /* final `mov r0, #1` */
    RETURN_TO_CALLER();
}

/* ── MapScriptSubCmd_free_ow_map_object ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_FreeOverworldMapObject_result_MapScriptSubCmd_free_ow_map_object;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result_MapScriptSubCmd_free_ow_map_object call_FreeOverworldMapObject_MapScriptSubCmd_free_ow_map_object(OverworldMapObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result_MapScriptSubCmd_free_ow_map_object){ R1, R2, R3 };
}

/* MapScriptSubCmd_free_ow_map_object: 08037F6E-08037F90 THUMB, bn6f map_script_cutscene.s:5533 */

/* Results of the typed body. r1 is 0xF when the slot is empty, else the callee's r1. */
typedef struct {
    u32 r1, r4, r5, r7;
} FreeOwMapObjectResult;

/* Frees the overworld map object in cutscene slot (r4 & 0xF), if one is set.
 * r4 gets the computed slot offset, r5 comes back unchanged, r7 advances by 2.
 * The clear is stored through the loaded object pointer, as the original does. */
static FreeOwMapObjectResult free_ow_map_object_slot(u32 r4, CutsceneState *r5, u32 r7) {
    FreeOwMapObjectResult res;
    u32 index = ((r4 & 0xF) << 2) + oCutsceneState_owMapObjectPtrs_44;
    OverworldMapObject *object = G(OverworldMapObject, LD32((u32)(uintptr_t)r5 + index));

    res.r4 = index;
    res.r5 = (u32)(uintptr_t)r5;
    res.r7 = r7 + 2;

    if (object == 0) {
        res.r1 = 0xF;
        return res;
    }

    ST32((u32)(uintptr_t)object + index, 0);
    call_FreeOverworldMapObject_result_MapScriptSubCmd_free_ow_map_object freed = call_FreeOverworldMapObject_MapScriptSubCmd_free_ow_map_object(object);
    res.r1 = freed.r1;
    return res;
}

/* MapScriptSubCmd_free_ow_map_object(r4 = slot, r5 = cutscene state, r7 = script pointer)
 * Flags: nz from the final mov r0, #1 (always nonzero). */
Next MapScriptSubCmd_free_ow_map_object(void) {
    FreeOwMapObjectResult res = free_ow_map_object_slot(R4, G(CutsceneState, R5), R7);
    R1 = res.r1;
    R4 = res.r4;
    R5 = res.r5;
    R7 = res.r7;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptSubCmd_free_all_spawned_ow_map_objects ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result_word0, result_word1, result_word2; } call_FreeOverworldMapObject_result;
/* register form: generated wrapper: FreeOverworldMapObject has no typed C interface yet */
static inline call_FreeOverworldMapObject_result call_FreeOverworldMapObject(OverworldMapObject *object) {
    R5 = (u32)(uintptr_t)object;
    GUEST_CALL(FreeOverworldMapObject);
    return (call_FreeOverworldMapObject_result){ R1, R2, R3 };
}

/* The script pointer steps past this sub-command, which is one halfword. */
enum { SCRIPT_SUBCMD_BYTES = 2 };

/* Results of the free-all loop: end_offset is the offset one past the last slot,
 * script_pos is the script pointer stepped past this command. */
typedef struct {
    u32 end_offset;
    u32 script_pos;
} FreeMapObjectsResult;

/* Free every overworld map object pointer in the cutscene state. Each slot from
 * owMapObjectPtrs_44 to the end of the array is cleared and its object freed if non-null. */
static FreeMapObjectsResult free_all_spawned_ow_map_objects(CutsceneState *state, u32 script_pos) {
    FreeMapObjectsResult res;
    u32 *slots = (u32 *)state->owMapObjectPtrs_44;
    u32 slot_count = sizeof(state->owMapObjectPtrs_44) / sizeof(u32);
    u32 i;

    for (i = 0; i < slot_count; i++) {
        u32 object = slots[i];
        if (object != 0) {
            slots[i] = 0;
            call_FreeOverworldMapObject(G(OverworldMapObject, object));
        }
    }

    /* the offset one past the last slot: the start of the array plus its size */
    res.end_offset = offsetof(CutsceneState, owMapObjectPtrs_44) + sizeof(state->owMapObjectPtrs_44);
    res.script_pos = script_pos + SCRIPT_SUBCMD_BYTES;
    return res;
}

/* MapScriptSubCmd_free_all_spawned_ow_map_objects: r5 = cutscene state base, r7 = script pointer.
 * Returns with r0 = 1 and N/Z from that value (N=0, Z=0). */
Next MapScriptSubCmd_free_all_spawned_ow_map_objects(void) {
    u32 state_base = R5;
    FreeMapObjectsResult res = free_all_spawned_ow_map_objects(G(CutsceneState, state_base), R7);
    R0 = 1;
    R4 = res.end_offset;
    R5 = state_base;
    R7 = res.script_pos;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_spawn_or_free_ow_map_or_npc_objects ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r7; } call_ReadMapScriptByte_result;
/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result call_ReadMapScriptByte(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result){ R4, R7 };
}

typedef struct { u32 *r4; u32 r6, r7; } call_ReadMapScriptWord_result_CutsceneCmd_spawn_or_free_ow_map_or_npc_objects;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_CutsceneCmd_spawn_or_free_ow_map_or_npc_objects call_ReadMapScriptWord_CutsceneCmd_spawn_or_free_ow_map_or_npc_objects(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_CutsceneCmd_spawn_or_free_ow_map_or_npc_objects){ G(u32, R4), R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_SpawnObjectsFromList_result;
/* register form: generated wrapper: SpawnObjectsFromList has no typed C interface yet */
static inline call_SpawnObjectsFromList_result call_SpawnObjectsFromList(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(SpawnObjectsFromList);
    return (call_SpawnObjectsFromList_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_FreeAllObjectsOfSpecifiedTypes_result;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result call_FreeAllObjectsOfSpecifiedTypes(u32 r0) {
    R0 = r0;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r7, r8, r9, r10, r11, r12; } call_npc_freeAllObjectsThenSpawnObjectsFromList_result;
/* register form: generated wrapper: npc_freeAllObjectsThenSpawnObjectsFromList has no typed C interface yet */
static inline call_npc_freeAllObjectsThenSpawnObjectsFromList_result call_npc_freeAllObjectsThenSpawnObjectsFromList(u32 r0) {
    R0 = r0;
    GUEST_CALL(npc_freeAllObjectsThenSpawnObjectsFromList);
    return (call_npc_freeAllObjectsThenSpawnObjectsFromList_result){ R1, R2, R3, R4, R5, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_npc_spawnOverworldNPCObjectsForMap_result;
/* register form: generated wrapper: npc_spawnOverworldNPCObjectsForMap has no typed C interface yet */
static inline call_npc_spawnOverworldNPCObjectsForMap_result call_npc_spawnOverworldNPCObjectsForMap(void) {
    GUEST_CALL(npc_spawnOverworldNPCObjectsForMap);
    return (call_npc_spawnOverworldNPCObjectsForMap_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r7, r8, r9, r10, r11, r12; } call_mapObject_spawnMapObjectsForMap_result;
/* register form: generated wrapper: mapObject_spawnMapObjectsForMap has no typed C interface yet */
static inline call_mapObject_spawnMapObjectsForMap_result call_mapObject_spawnMapObjectsForMap(u32 r5) {
    R5 = r5;
    GUEST_CALL(mapObject_spawnMapObjectsForMap);
    return (call_mapObject_spawnMapObjectsForMap_result){ R1, R2, R3, R4, R5, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_npc_freeAllObjectsIfDifferentMap_80351b4_result;
/* register form: generated wrapper: npc_freeAllObjectsIfDifferentMap_80351b4 has no typed C interface yet */
static inline call_npc_freeAllObjectsIfDifferentMap_80351b4_result call_npc_freeAllObjectsIfDifferentMap_80351b4(void) {
    GUEST_CALL(npc_freeAllObjectsIfDifferentMap_80351b4);
    return (call_npc_freeAllObjectsIfDifferentMap_80351b4_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Script mode values read by CutsceneCmd_spawn_or_free_ow_map_or_npc_objects.
 * Any other value means "spawn the object list at the word pointer". */
enum {
    SPAWN_MODE_FREE_ALL_OF_TYPES        = 1,
    SPAWN_MODE_FREE_THEN_SPAWN_NPCS     = 2,
    SPAWN_MODE_SPAWN_NPCS_FOR_MAP       = 3,
    SPAWN_MODE_SPAWN_MAP_OBJECTS        = 4,
    SPAWN_MODE_FREE_NPCS_IF_OTHER_MAP   = 5,
};

/* Reads one spawn/free command from the map script at script_cursor, runs it, and
 * returns the script cursor advanced past the command's operands.
 * list_arg is the caller's r5, used by the map-object and object-list spawns. */
static u32 run_spawn_or_free_command(u32 script_cursor, u32 list_arg) {
    /* The first operand is a one-byte mode that selects the operation. */
    call_ReadMapScriptByte_result mode_read = call_ReadMapScriptByte(1, script_cursor);
    u32 mode = mode_read.r4;
    script_cursor = mode_read.r7;

    if (mode == SPAWN_MODE_FREE_ALL_OF_TYPES) {
        /* One byte of object type, then free every object of those types. */
        call_ReadMapScriptByte_result type_read = call_ReadMapScriptByte(2, script_cursor);
        call_FreeAllObjectsOfSpecifiedTypes_result freed =
            call_FreeAllObjectsOfSpecifiedTypes(type_read.r4);
        return freed.r7 + 3;
    }

    if (mode == SPAWN_MODE_FREE_THEN_SPAWN_NPCS) {
        /* A word pointer to an NPC script, then free and respawn NPCs from it. */
        call_ReadMapScriptWord_result_CutsceneCmd_spawn_or_free_ow_map_or_npc_objects ptr_read = call_ReadMapScriptWord_CutsceneCmd_spawn_or_free_ow_map_or_npc_objects(2, script_cursor);
        call_npc_freeAllObjectsThenSpawnObjectsFromList_result spawned =
            call_npc_freeAllObjectsThenSpawnObjectsFromList((u32)(uintptr_t)ptr_read.r4);
        return spawned.r7 + 6;
    }

    if (mode == SPAWN_MODE_SPAWN_NPCS_FOR_MAP) {
        call_npc_spawnOverworldNPCObjectsForMap_result spawned =
            call_npc_spawnOverworldNPCObjectsForMap();
        return spawned.r7 + 2;
    }

    if (mode == SPAWN_MODE_SPAWN_MAP_OBJECTS) {
        call_mapObject_spawnMapObjectsForMap_result spawned =
            call_mapObject_spawnMapObjectsForMap(list_arg);
        return spawned.r7 + 2;
    }

    if (mode == SPAWN_MODE_FREE_NPCS_IF_OTHER_MAP) {
        call_npc_freeAllObjectsIfDifferentMap_80351b4_result freed =
            call_npc_freeAllObjectsIfDifferentMap_80351b4();
        return freed.r7 + 2;
    }

    /* Default: a word pointer to an object spawn list. */
    call_ReadMapScriptWord_result_CutsceneCmd_spawn_or_free_ow_map_or_npc_objects list_read = call_ReadMapScriptWord_CutsceneCmd_spawn_or_free_ow_map_or_npc_objects(2, script_cursor);
    call_SpawnObjectsFromList_result spawned =
        call_SpawnObjectsFromList((u32)(uintptr_t)list_read.r4, list_arg);
    return spawned.r7 + 6;
}

/* CutsceneCmd_spawn_or_free_ow_map_or_npc_objects: 08037FB8-08038028 THUMB
 * inputs: r5 r7; the command always returns r0 = 1 (flags reflect that MOV).
 * Returns the advanced script cursor in r7. */
Next CutsceneCmd_spawn_or_free_ow_map_or_npc_objects(void) {
    R7 = run_spawn_or_free_command(R7, R5);
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_call_native_with_return_value ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 routine_address, script_aux, cursor; bool z, n; } call_ReadMapScriptWord_result_CutsceneCmd_call_native_with_return_value;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_CutsceneCmd_call_native_with_return_value call_ReadMapScriptWord_CutsceneCmd_call_native_with_return_value(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_CutsceneCmd_call_native_with_return_value){ R4, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* CutsceneCmd_call_native_with_return_value: 08038028-08038040 THUMB, bn6f map_script_cutscene.s:5679
 *   inputs:  r1 r2 r3 r5 r7 r8 r9 r10 r11 r12 lr
 *   outputs: nz r1 r2 r3 r4 r5 r7 r8 r9 r10 r11 r12
 *   clobbers (unused by callers): c v r0 r6 lr
 *   preserved: - */

/* Calls the native routine whose address ReadMapScriptWord returned. The routine
 * returns success in the Z flag. On success the script cursor moves past this
 * command (5 bytes). Returns true on success. */
/* register form: the routine is called through its address with GUEST_CALL_ADDR, and the
 * cursor advance must add 5 to the R7 that the routine leaves behind, which only the
 * guest register holds after the call. */
static bool call_native_and_advance(u32 routine_address, u32 cursor) {
    R7 = cursor;
    GUEST_CALL_ADDR(routine_address);
    if (!ZERO_FLAG())
        return false;
    R7 = R7 + 5;
    return true;
}

/* Reads the routine address from the script, runs it, and returns 1 on success, 0 on halt. */
static u32 run_native_command(u32 cursor) {
    call_ReadMapScriptWord_result_CutsceneCmd_call_native_with_return_value read = call_ReadMapScriptWord_CutsceneCmd_call_native_with_return_value(1, cursor);
    return call_native_and_advance(read.routine_address, read.cursor) ? 1 : 0;
}

Next CutsceneCmd_call_native_with_return_value(void) {
    R0 = run_native_command(R7);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_warp_cmd_8038040 ── */
/*
 * Cutscene map-script command "warp" (08038040).
 *
 * Reads a parameter byte from the script, then:
 *   bit 0x40 set -> warp again to the warp entry the warp system currently
 *                   holds (no operands);
 *   bit 0x20 set -> store the following halfword as the pending warp
 *                   argument in the cutscene state;
 *   otherwise    -> warp now, with the following halfword as argument (or
 *                   the pending argument kept in the cutscene state when
 *                   bit 0x80 is set), followed by one more byte; bit 0 of
 *                   the parameter picks the flavour (subsystem setup 0x14
 *                   instead of 0x10).
 *
 * Always reports r0 = 1 ("keep running the script") and advances the script
 * cursor r7 by the command length.  n/z come from the final `mov r0,#1`,
 * c/v from the `adds r7,#len` cursor update.
 *
 * Register flow worth noting: after the first read the parameter byte lives
 * in r3 for the whole command.  ReadMapScriptByte/Word preserve r3, but the
 * warp_setSubsystemIndex* callees do NOT - they leave their own value in r3
 * (and the original passes whatever warp_getCurrentWarpEntry left in r3 on
 * to warp_setSubsystemIndex).  So r3 is only ever written by the original's
 * single `mov r3, r4` and otherwise simply flows through the calls; the same
 * is done here, and the value the last warp callee leaves in r3 is what the
 * command returns in r3.
 */

/* register form: calls ReadMapScriptByte outside this file, which has no typed C interface yet */
static u32 read_param_byte(void) {
    R6 = 1;                    /* operand width selector the script reader expects in r6 */
    GUEST_CALL(ReadMapScriptByte);
    R3 = R4;                   /* the original's `mov r3, r4`: parameter byte stays in r3 */
    return R4;
}

/* register form: calls ReadMapScriptWord outside this file, which has no typed C interface yet */
static u32 read_operand_word(u32 selector) {
    R0 = 0x20;                 /* r0 still holds the last tst mask when the call is made */
    R6 = selector;             /* 3: warp argument halfword, 2: pending-argument halfword */
    GUEST_CALL(ReadMapScriptWord);
    return R4;
}

/* register form: calls ReadMapScriptByte outside this file, which has no typed C interface yet */
static u32 read_screen_byte(u32 warp_arg) {
    /* The original keeps the warp argument in r0/r2 and zeroes r1 across this read. */
    R0 = warp_arg;
    R1 = 0;
    R2 = warp_arg;
    R6 = 2;
    GUEST_CALL(ReadMapScriptByte);
    return R4;
}

/* register form: calls warp_getCurrentWarpEntry_8005f32 outside this file, which has no typed C interface yet */
static void load_current_warp_entry(void) {
    R0 = 0x40;                 /* r0 still holds the 0x40 tst mask when the call is made */
    GUEST_CALL(warp_getCurrentWarpEntry_8005f32);
    /* Leaves the current warp entry in r0-r2; r3 flows through untouched. */
}

/* register form: calls warp_setSubsystemIndexTo0x10AndOthers_8005f00 outside this file, which has no typed C interface yet */
static void rewarp_to_subsystem_0x10(void) {
    /* Consumes the warp entry the previous call left in r0-r2 (r3 included as-is). */
    GUEST_CALL(warp_setSubsystemIndexTo0x10AndOthers_8005f00);
    /* Does not preserve r3: whatever it leaves there is the command's exit r3. */
}

/* register form: calls warp_setSubsystemIndexTo0x10AndOthers_8005f00 outside this file, which has no typed C interface yet */
static void warp_to_subsystem_0x10(u32 warp_arg, u32 screen) {
    R0 = warp_arg;
    R1 = 0;
    R2 = screen;
    GUEST_CALL(warp_setSubsystemIndexTo0x10AndOthers_8005f00);
    /* Does not preserve r3: whatever it leaves there is the command's exit r3. */
}

/* register form: calls warp_setSubsystemIndexTo0x14AndOthers_8005f14 outside this file, which has no typed C interface yet */
static void warp_to_subsystem_0x14(u32 warp_arg, u32 screen) {
    R0 = warp_arg;
    R1 = 0;
    R2 = screen;
    GUEST_CALL(warp_setSubsystemIndexTo0x14AndOthers_8005f14);
    /* Does not preserve r3: whatever it leaves there is the command's exit r3. */
}

/* Handle one "warp" cutscene command; returns how far the script cursor moves. */
static u32 cutscene_warp_cmd(CutsceneState *cutscene) {
    u32 param = read_param_byte();

    if (param & 0x40) {
        /* Re-warp to the warp entry the warp system currently holds (no operands). */
        load_current_warp_entry();
        rewarp_to_subsystem_0x10();
        return 2;
    }

    if (param & 0x20) {
        /* Remember the following halfword as the argument of a later warp. */
        u32 pending = read_operand_word(2);
        cutscene->DefaultScriptTable = pending;
        return 6;
    }

    /* Warp now: argument halfword (or the pending one for bit 0x80), then a byte. */
    u32 warp_arg = read_operand_word(3);
    if (param & 0x80)
        warp_arg = cutscene->DefaultScriptTable;

    u32 screen = read_screen_byte(warp_arg);

    if (param & 0x01)
        warp_to_subsystem_0x14(warp_arg, screen);   /* bit 0 picks the 0x14 flavour */
    else
        warp_to_subsystem_0x10(warp_arg, screen);

    return 7;
}

/* CutsceneCmd_warp_cmd_8038040(r5 = cutscene state, r7 = script cursor) -> nz c v r0-r7 */
Next CutsceneCmd_warp_cmd_8038040(void) {
    u32 advance = cutscene_warp_cmd(G(CutsceneState, R5));
    R0 = 1;                          /* report "keep running the script" */
    SET_FLAGS_ADD(R7, advance);      /* c/v from the cursor update `adds r7, #len` */
    R7 = R7 + advance;
    SET_FLAGS_NZ(R0);                /* n/z as the original's final `mov r0,#1` leaves them */
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_play_sound ── */
typedef struct {
    u32 sound_id, low_byte, script_ptr;
} call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_play_sound;

/* register form: generated wrapper: ReadMapScriptHalfword has no typed C interface yet */
static inline call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_play_sound call_ReadMapScriptHalfword_MapScriptCutsceneCmd_play_sound(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptHalfword);
    return (call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_play_sound){ R4, R6, R7 };
}

typedef struct {
    u32 saved_arg1, sound_arg, saved_arg3, sound_id;
    u32 saved_context, low_byte, script_ptr, toolkit;
} call_PlaySoundEffect_result;

/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R1, R2, R3, R4, R5, R6, R7, R10 };
}

enum {
    PLAY_SOUND_COMMAND_SIZE = 3
};

/* Play the sound ID following the opcode and advance to the next command. */
static u32 cutscene_play_sound(u32 script_ptr, u32 sound_arg) {
    call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_play_sound operand =
        call_ReadMapScriptHalfword_MapScriptCutsceneCmd_play_sound(1, script_ptr);
    call_PlaySoundEffect_result playback =
        call_PlaySoundEffect(operand.sound_id, sound_arg);

    return playback.script_ptr + PLAY_SOUND_COMMAND_SIZE;
}

Next MapScriptCutsceneCmd_play_sound(void) {
    R7 = cutscene_play_sound(R7, R2);
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_play_music ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_map_script_signed_halfword(u8 *base, u32 offset);
typedef struct { u32 song_id; u8 *script_ptr; } call_ReadMapScriptSignedHalfword_result_MapScriptCutsceneCmd_play_music;
/* generated wrapper: ReadMapScriptSignedHalfword calls its typed function read_map_script_signed_halfword directly (C values, no guest registers) */
static inline call_ReadMapScriptSignedHalfword_result_MapScriptCutsceneCmd_play_music call_ReadMapScriptSignedHalfword_MapScriptCutsceneCmd_play_music(u32 offset, u8 *base) {
    u32 result = read_map_script_signed_halfword(base, offset);
    return (call_ReadMapScriptSignedHalfword_result_MapScriptCutsceneCmd_play_music){ result, base };
}

typedef struct { u32 out_a, event_track, out_c, out_d, out_e, out_f; } call_playCertainMapMusicBasedOnEventByte_8036e44_result;
/* register form: generated wrapper: playCertainMapMusicBasedOnEventByte_8036e44 has no typed C interface yet */
static inline call_playCertainMapMusicBasedOnEventByte_8036e44_result call_playCertainMapMusicBasedOnEventByte_8036e44(void) {
    GUEST_CALL(playCertainMapMusicBasedOnEventByte_8036e44);
    return (call_playCertainMapMusicBasedOnEventByte_8036e44_result){ R1, R2, R4, R5, R6, R7 };
}

typedef struct { u32 out_a, track_id, out_c, out_d, out_e, out_f; u8 *script_ptr; u32 toolkit_out; } call_PlayMapMusic_result;
/* register form: generated wrapper: PlayMapMusic has no typed C interface yet */
static inline call_PlayMapMusic_result call_PlayMapMusic(u32 r2) {
    R2 = r2;
    GUEST_CALL(PlayMapMusic);
    return (call_PlayMapMusic_result){ R1, R2, R3, R4, R5, R6, G(u8, R7), R10 };
}

typedef struct { u32 out_a, track_id, out_c, out_d, out_e, out_f; u8 *script_ptr; u32 toolkit_out; } call_PlayMusic_result;
/* register form: generated wrapper: PlayMusic has no typed C interface yet */
static inline call_PlayMusic_result call_PlayMusic(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlayMusic);
    return (call_PlayMusic_result){ R1, R2, R3, R4, R5, R6, G(u8, R7), R10 };
}

/* Size of the play-music command in the script: opcode plus a halfword song id. */
enum { PLAY_MUSIC_COMMAND_SIZE = 3 };

/* Cutscene command: play music. The halfword that follows is a song id. A negative
 * value selects the map's event-byte music instead. Returns the script pointer
 * advanced past the command. The song id read and the final track value are
 * handed back through out-parameters. The track value stays as passed in on the
 * song-id path. */
static u32 map_script_play_music(u32 *track_id, u8 *script, u32 *song_id_out) {
    call_ReadMapScriptSignedHalfword_result_MapScriptCutsceneCmd_play_music song =
        call_ReadMapScriptSignedHalfword_MapScriptCutsceneCmd_play_music(1, script);
    script = song.script_ptr;
    *song_id_out = song.song_id;

    if ((s32)song.song_id < 0) {
        /* Event-byte music, then the map's default music. */
        call_playCertainMapMusicBasedOnEventByte_8036e44_result event_music =
            call_playCertainMapMusicBasedOnEventByte_8036e44();
        call_PlayMapMusic_result map_music = call_PlayMapMusic(event_music.event_track);
        script = map_music.script_ptr;
        *track_id = map_music.track_id;
    } else {
        call_PlayMusic_result music = call_PlayMusic(song.song_id, *track_id);
        script = music.script_ptr;
    }

    return (u32)(uintptr_t)script + PLAY_MUSIC_COMMAND_SIZE;
}

/* sub_80380C8(r2 = track, r7 = script pointer) -> r7 advanced, r4 = song id, r2 = track, flags from mov r0, #1 */
Next MapScriptCutsceneCmd_play_music(void) {
    u32 track_id = R2;
    u32 song_id;
    R7 = map_script_play_music(&track_id, G(u8, R7), &song_id);
    R4 = song_id;
    R2 = track_id;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_sound_cmd_80380ea ── */
/* Note: the call_ wrappers below are kept. ReadMapScriptHalfword, ReadMapScriptByte and
 * sound_80006A2 have no typed C interface yet, so they can only be reached through these
 * wrappers. Removing them would drop the calls and change behaviour. The R1 result of
 * sound_80006A2 now travels through the typed function and is written by the adapter. */

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 value, script_ptr; } call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_sound_cmd_80380ea;
/* register form: generated wrapper: ReadMapScriptHalfword has no typed C interface yet */
static inline call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_sound_cmd_80380ea call_ReadMapScriptHalfword_MapScriptCutsceneCmd_sound_cmd_80380ea(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptHalfword);
    return (call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_sound_cmd_80380ea){ R4, R7 };
}

typedef struct { u32 value, script_ptr; } call_ReadMapScriptByte_result_MapScriptCutsceneCmd_sound_cmd_80380ea;
/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_sound_cmd_80380ea call_ReadMapScriptByte_MapScriptCutsceneCmd_sound_cmd_80380ea(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_sound_cmd_80380ea){ R4, R7 };
}

typedef struct { u32 bgm_arg1, spare2, spare3, spare4, spare5, spare6, script_ptr, spare8, spare9, spare10, spare12; } call_sound_80006A2_result;
/* register form: generated wrapper: sound_80006A2 has no typed C interface yet */
static inline call_sound_80006A2_result call_sound_80006A2(u32 r0, u32 r1, u32 r2, u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R12 = r12;
    GUEST_CALL(sound_80006A2);
    return (call_sound_80006A2_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R12 };
}

/* Result of the sound command: the advanced script pointer and the BGM argument 1
 * that the driver leaves behind (the entry returns it in R1). */
typedef struct { u32 script_ptr; u32 bgm_arg1; } SoundCommandResult;

/* Map script sound command: reads a 16-bit sound ID and two 8-bit parameters
 * from the script stream, plays the sound via the driver, then advances the
 * script pointer past 5 bytes of command overhead. */
static SoundCommandResult play_sound_command(u32 script_ptr, u32 ch_index) {
    call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_sound_cmd_80380ea sound =
        call_ReadMapScriptHalfword_MapScriptCutsceneCmd_sound_cmd_80380ea(1, script_ptr);
    u32 sound_id = sound.value;
    script_ptr = sound.script_ptr;

    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_sound_cmd_80380ea channel_read =
        call_ReadMapScriptByte_MapScriptCutsceneCmd_sound_cmd_80380ea(3, script_ptr);
    u32 channel_byte = channel_read.value;
    script_ptr = channel_read.script_ptr;

    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_sound_cmd_80380ea volume_read =
        call_ReadMapScriptByte_MapScriptCutsceneCmd_sound_cmd_80380ea(4, script_ptr);
    u32 volume = volume_read.value;
    script_ptr = volume_read.script_ptr;

    /* The driver call also advances the script pointer; skip 5 bytes of command overhead. */
    call_sound_80006A2_result snd = call_sound_80006A2(sound_id, channel_byte, volume, ch_index);
    SoundCommandResult result = { snd.script_ptr + 5, snd.bgm_arg1 };
    return result;
}

/* MapScriptCutsceneCmd_sound_cmd_80380ea(script ptr in/out, ch_index in) -> BGM arg1 out
 * Flags always N=0 Z=0 from the final "mov r0, #1". */
Next MapScriptCutsceneCmd_sound_cmd_80380ea(void) {
    SoundCommandResult result = play_sound_command(R7, R12);
    R7 = result.script_ptr;
    R1 = result.bgm_arg1;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_sound_cmd_803810e ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 result; u8 *base; } call_ReadMapScriptByte_result_MapScriptCutsceneCmd_sound_cmd_803810e;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_sound_cmd_803810e call_ReadMapScriptByte_MapScriptCutsceneCmd_sound_cmd_803810e(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_sound_cmd_803810e){ result, base };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_sound_dispatchCueHandler_800068A_result;
/* register form: generated wrapper: sound_dispatchCueHandler_800068A has no typed C interface yet */
static inline call_sound_dispatchCueHandler_800068A_result call_sound_dispatchCueHandler_800068A(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sound_dispatchCueHandler_800068A);
    return (call_sound_dispatchCueHandler_800068A_result){ R2, R3, R4, R5, R6, R7, R10 };
}

enum {
    SOUND_CMD_FIRST_ARG_OFFSET = 1,
    SOUND_CMD_SECOND_ARG_OFFSET = 2,
    SOUND_CMD_LENGTH = 3,          /* script bytes consumed after the sound cue */
    BGM_INDICATOR_CHANGED = 0x63
};

/* Cutscene command: reads two script bytes, plays the sound cue they name,
 * then sets the BG music indicator to its "changed" value.
 * Returns the GameState pointer, the script position advanced past the
 * command, and the values the cue dispatch leaves for the caller. */
typedef struct {
    GameState *game_state;
    u32 script_pos;
    u32 handler_result;
    u32 cue_id;
} CutsceneSoundCmdResult;

/* register form: the second script byte is still in r4 when the cue is dispatched,
 * and the handler passes r4 through to this command's caller (or overwrites it);
 * the script-byte wrapper does not leave it there. */
static call_sound_dispatchCueHandler_800068A_result dispatch_script_cue(u32 cue, u32 arg, u32 live_r4) {
    R4 = live_r4;
    return call_sound_dispatchCueHandler_800068A(cue, arg);
}

static CutsceneSoundCmdResult map_script_cutscene_sound_cmd(u8 *script_pos) {
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_sound_cmd_803810e first =
        call_ReadMapScriptByte_MapScriptCutsceneCmd_sound_cmd_803810e(SOUND_CMD_FIRST_ARG_OFFSET, script_pos);

    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_sound_cmd_803810e second =
        call_ReadMapScriptByte_MapScriptCutsceneCmd_sound_cmd_803810e(SOUND_CMD_SECOND_ARG_OFFSET, first.base);

    /* The cue handler takes the second byte first and the first byte second. */
    call_sound_dispatchCueHandler_800068A_result sound =
        dispatch_script_cue(second.result, first.result, second.result);

    /* Read the game state after the cue, as the original does. */
    GameState *state = eToolkit.GameStatePtr;
    state->BGMusicIndicator = BGM_INDICATOR_CHANGED;

    CutsceneSoundCmdResult result = { state, sound.r7 + SOUND_CMD_LENGTH, sound.r2, sound.r4 };
    return result;
}

Next MapScriptCutsceneCmd_sound_cmd_803810e(void) {
    CutsceneSoundCmdResult result = map_script_cutscene_sound_cmd(G(u8, R7));
    R1 = (u32)(uintptr_t)result.game_state;
    R2 = result.handler_result;
    R4 = result.cue_id;
    R7 = result.script_pos;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_stop_sound ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3, r4, r5, r6, r7, r10; } call_musicGameState_8000784_result;
/* register form: generated wrapper: musicGameState_8000784 has no typed C interface yet */
static inline call_musicGameState_8000784_result call_musicGameState_8000784(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(musicGameState_8000784);
    return (call_musicGameState_8000784_result){ R1, R3, R4, R5, R6, R7, R10 };
}

/* Returns r7 as left by musicGameState_8000784 (before the +1 in the caller). */
static u32 stop_sound_callee_r7(u32 r0, u32 r2) {
    call_musicGameState_8000784_result res = call_musicGameState_8000784(r0, r2);
    return res.r7;
}

/* MapScriptCutsceneCmd_stop_sound: stops the cutscene music, advances the
 * command pointer r7 by one, and returns 1 in r0.
 * Flags: C and V come from the ADDS r7, #1; MOV r0, #1 then sets N and Z. */
Next MapScriptCutsceneCmd_stop_sound(void) {
    u32 r7_before = stop_sound_callee_r7(R0, R2);
    R7 = r7_before + 1;
    SET_FLAGS_ADD(r7_before, 1);
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_give_or_take_item ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 value; u32 script_cursor; } call_ReadMapScriptByte_result_MapScriptCutsceneCmd_give_or_take_item;
/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_give_or_take_item call_ReadMapScriptByte_MapScriptCutsceneCmd_give_or_take_item(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_give_or_take_item){ R4, R7 };
}

typedef struct {
    u32 result_code;
    u32 out_a;
    u32 out_b;
    u32 out_c;
    u32 out_d;
    u32 out_e;
    u32 script_cursor;
    u32 out_f;
    u32 out_g;
    u32 out_h;
    u32 out_i;
    u32 out_j;
} call_GiveItem_result;
/* register form: generated wrapper: GiveItem has no typed C interface yet */
static inline call_GiveItem_result call_GiveItem(u32 r0, u32 r1, u32 r5, u32 r7, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(GiveItem);
    return (call_GiveItem_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct {
    u32 result_code;
    u32 aux_a;
    u32 aux_b;
    u32 aux_c;
    u32 aux_d;
    u32 script_cursor;
} call_TakeItem_result;
/* register form: generated wrapper: TakeItem has no typed C interface yet */
static inline call_TakeItem_result call_TakeItem(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TakeItem);
    return (call_TakeItem_result){ R2, R3, R4, R5, R6, R7 };
}

/* Script command: read item id, quantity and mode bytes from the map script.
 * Mode 1 takes the item, any other value gives it. Then skip the 4 bytes of
 * command arguments. Returns the action result (always 1), the item result
 * (GiveItem's result when the item is given, the quantity when it is taken)
 * and the advanced script cursor. */
typedef struct {
    u32 action_result;
    u32 item_result;
    u32 script_cursor;
} GiveTakeResult;

static GiveTakeResult give_or_take_item(u32 give_ctx_a, u32 script_cursor, u32 give_ctx_b, u32 give_ctx_c, u32 give_ctx_d) {
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_give_or_take_item rd;
    u32 item_id, quantity, mode;
    u32 item_result;

    rd = call_ReadMapScriptByte_MapScriptCutsceneCmd_give_or_take_item(2, script_cursor);
    script_cursor = rd.script_cursor;
    item_id = rd.value;

    rd = call_ReadMapScriptByte_MapScriptCutsceneCmd_give_or_take_item(3, script_cursor);
    script_cursor = rd.script_cursor;
    quantity = rd.value;

    rd = call_ReadMapScriptByte_MapScriptCutsceneCmd_give_or_take_item(1, script_cursor);
    script_cursor = rd.script_cursor;
    mode = rd.value;

    if (mode == 1) {
        call_TakeItem_result taken = call_TakeItem(item_id, quantity);
        script_cursor = taken.script_cursor;
        /* TakeItem does not change its quantity argument, so the item result stays the quantity. */
        item_result = quantity;
    } else {
        call_GiveItem_result given = call_GiveItem(item_id, quantity, give_ctx_a, script_cursor, give_ctx_b, give_ctx_c, give_ctx_d);
        script_cursor = given.script_cursor;
        item_result = given.result_code;
    }

    /* Skip the command's argument bytes. */
    script_cursor += 4;

    return (GiveTakeResult){ 1, item_result, script_cursor };
}

/* MapScriptCutsceneCmd_give_or_take_item: 0803813E-0803816A THUMB */
Next MapScriptCutsceneCmd_give_or_take_item(void) {
    GiveTakeResult res = give_or_take_item(R5, R7, R9, R11, R12);
    R0 = res.action_result;
    R1 = res.item_result;
    R7 = res.script_cursor;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_run_or_stop_cutscene_camera_script ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 result; u32 stream_pos; } call_ReadMapScriptByte_result_CutsceneCmd_run_or_stop_cutscene_camera_script;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_CutsceneCmd_run_or_stop_cutscene_camera_script call_ReadMapScriptByte_CutsceneCmd_run_or_stop_cutscene_camera_script(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_CutsceneCmd_run_or_stop_cutscene_camera_script){ result, (u32)(uintptr_t)base };
}

MapScriptWord map_script_word_at(u32 offset, u32 script);
typedef struct { u32 script_ptr; u32 stream_pos; } call_ReadMapScriptWord_result_CutsceneCmd_run_or_stop_cutscene_camera_script;
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline call_ReadMapScriptWord_result_CutsceneCmd_run_or_stop_cutscene_camera_script call_ReadMapScriptWord_CutsceneCmd_run_or_stop_cutscene_camera_script(u32 offset, u32 script) {
    MapScriptWord result = map_script_word_at(offset, script);
    return (call_ReadMapScriptWord_result_CutsceneCmd_run_or_stop_cutscene_camera_script){ result.word, script };
}

typedef struct { u32 camera_x, camera_y; } call_SetCutsceneCameraScript_result;
u32 set_cutscene_camera_script(u32 script_ptr);
/* generated wrapper: SetCutsceneCameraScript calls its typed function set_cutscene_camera_script directly (C values, no guest registers) */
static inline call_SetCutsceneCameraScript_result call_SetCutsceneCameraScript(u32 script_ptr) {
    u32 result = set_cutscene_camera_script(script_ptr);
    return (call_SetCutsceneCameraScript_result){ A_eCutsceneCameraInfo, result };
}

typedef struct { u32 camera_x, camera_y; } call_cutsceneCamera_focusCameraOnPlayerMaybe_8036faa_result;
/* register form: generated wrapper: cutsceneCamera_focusCameraOnPlayerMaybe_8036faa has no typed C interface yet */
static inline call_cutsceneCamera_focusCameraOnPlayerMaybe_8036faa_result call_cutsceneCamera_focusCameraOnPlayerMaybe_8036faa(void) {
    GUEST_CALL(cutsceneCamera_focusCameraOnPlayerMaybe_8036faa);
    return (call_cutsceneCamera_focusCameraOnPlayerMaybe_8036faa_result){ R1, R2 };
}

/* Byte offsets and command lengths of the map script stream. */
enum {
    CAMERA_CMD_BYTE_OFFSET = 1,    /* byte read after the command opcode */
    CAMERA_CMD_WORD_OFFSET = 2,    /* start command: pointer word follows the opcode and its byte */
    CAMERA_STOP_CMD_SIZE = 2,      /* stop command: opcode and one byte */
    CAMERA_START_CMD_SIZE = 6,     /* start command: opcode, one byte, 4-byte pointer */
};

/* Result of one camera-script command: the camera position from the focus or
 * setup call, the value the command produced, and the new script position. */
typedef struct {
    u32 camera_x, camera_y;
    u32 result_value;
    u32 script_pos;
} CutsceneCameraCmdResult;

/* Runs one camera-script command. A nonzero command byte stops the script and
 * refocuses the camera on the player. A zero byte reads a script pointer,
 * stores it, starts the camera script, and advances the script position. */
static CutsceneCameraCmdResult run_or_stop_cutscene_camera(CutsceneState *cutscene, u8 *script_pos) {
    CutsceneCameraCmdResult out;
    call_ReadMapScriptByte_result_CutsceneCmd_run_or_stop_cutscene_camera_script byte =
        call_ReadMapScriptByte_CutsceneCmd_run_or_stop_cutscene_camera_script(CAMERA_CMD_BYTE_OFFSET, script_pos);

    if (byte.result != 0) {
        /* Stop: clear the script pointer, refocus the camera, mark the script inactive */
        cutscene->CutsceneCameraScriptPtr = 0;
        call_cutsceneCamera_focusCameraOnPlayerMaybe_8036faa_result focus =
            call_cutsceneCamera_focusCameraOnPlayerMaybe_8036faa();
        cutscene->CutsceneCameraScriptActive = FALSE;

        out.camera_x = focus.camera_x;
        out.camera_y = focus.camera_y;
        out.result_value = byte.result;
        out.script_pos = byte.stream_pos + CAMERA_STOP_CMD_SIZE;
        return out;
    }

    /* Start: read the script pointer, store it, and run the camera script */
    call_ReadMapScriptWord_result_CutsceneCmd_run_or_stop_cutscene_camera_script word =
        call_ReadMapScriptWord_CutsceneCmd_run_or_stop_cutscene_camera_script(CAMERA_CMD_WORD_OFFSET, byte.stream_pos);
    cutscene->CutsceneCameraScriptPtr = word.script_ptr;
    call_SetCutsceneCameraScript_result setup = call_SetCutsceneCameraScript(word.script_ptr);
    cutscene->CutsceneCameraScriptActive = TRUE;

    out.camera_x = setup.camera_x;
    out.camera_y = setup.camera_y;
    out.result_value = word.script_ptr;
    out.script_pos = word.stream_pos + CAMERA_START_CMD_SIZE;
    return out;
}

/* CutsceneCmd_run_or_stop_cutscene_camera_script(cutscene state, script position)
 * -> camera x/y, result value, script position; flags set from the final MOV, #1 */
Next CutsceneCmd_run_or_stop_cutscene_camera_script(void) {
    CutsceneCameraCmdResult res = run_or_stop_cutscene_camera(G(CutsceneState, R5), G(u8, R7));
    R1 = res.camera_x;
    R2 = res.camera_y;
    R4 = res.result_value;
    R7 = res.script_pos;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_start_fixed_battle ── */
/* Map script command: start a fixed battle.
 *
 * r7 is the script's position counter and r10 the toolkit. The command reads
 * one halfword operand (the battle preset index), starts that battle from
 * battle list 0, reads the operand again for the battle-setup helper, and
 * fades the screen out into the battle. On map groups below the Internet
 * block it first resets the Beast Out counter and the navi's stats/mood, so
 * they don't carry into the fight. It returns 1 to the script runner and
 * advances the position by 3 (opcode byte + one halfword operand).
 *
 * ReadMapScriptHalfword consumes the operand and delivers it in r4 (it
 * preserves r0/r1/r7/r10), so both consumers below take the value from r4. */

struct StartFixedBattleResult {
    u32 returnValue; /* r0: always 1, the command's result for the script runner */
    u32 scriptPos;   /* r7: position advanced past this command */
};

/* register form: calls SetBeastOutCounterTo3 outside this file, which has no typed C interface yet */
static void set_beast_out_counter_to_3(void) {
    GUEST_CALL(SetBeastOutCounterTo3);
}

/* register form: calls ZeroAllNaviStatsMood outside this file, which has no typed C interface yet */
static void zero_all_navi_stats_mood(void) {
    GUEST_CALL(ZeroAllNaviStatsMood);
}

/* register form: calls ReadMapScriptHalfword outside this file, which has no typed C interface yet */
static u32 read_map_script_halfword_CutsceneCmd_start_fixed_battle(void) {
    R6 = 1;                 /* one halfword operand */
    GUEST_CALL(ReadMapScriptHalfword);
    return R4;              /* the halfword comes back in r4 */
}

/* register form: calls getBattleSettingsFromList0 outside this file, which has no typed C interface yet */
static u32 get_battle_settings_from_list0(u32 battleSettingsIdx) {
    R0 = battleSettingsIdx;
    GUEST_CALL(getBattleSettingsFromList0);
    return R0;              /* BattleSettings*, passed through opaquely */
}

/* register form: calls StartBattle outside this file, which has no typed C interface yet */
static void start_battle(u32 settings) {
    R0 = settings;
    R1 = 1;                 /* script-started battles always set this flag */
    GUEST_CALL(StartBattle);
}

/* register form: calls handleDriveOutEvents_803522E outside this file, which has no typed C interface yet */
static void battle_setup_helper(u32 operand) {
    R0 = operand;
    GUEST_CALL(handleDriveOutEvents_803522E);
}

/* register form: calls SetScreenFade outside this file, which has no typed C interface yet */
static void set_screen_fade_CutsceneCmd_start_fixed_battle(u32 fadeTarget, u32 fadeSpeed) {
    R0 = fadeTarget;
    R1 = fadeSpeed;
    GUEST_CALL(SetScreenFade);
}

/* Body of the command; returns the advanced script position (r7). */
static struct StartFixedBattleResult start_fixed_battle(u32 scriptPos, Toolkit *toolkit) {
    struct StartFixedBattleResult res;

    /* Outside the Internet map block, reset the Beast Out counter and the
     * navi's stats/mood before the battle takes over. */
    GameState *gameState = toolkit->GameStatePtr;
    u32 mapGroup = gameState->MapGroup;
    if (mapGroup < INTERNET_MAP_GROUP_START) {
        set_beast_out_counter_to_3();
        zero_all_navi_stats_mood();
    }

    /* Operand: index into battle list 0 of the preset to fight. */
    u32 battleIdx = read_map_script_halfword_CutsceneCmd_start_fixed_battle();
    start_battle(get_battle_settings_from_list0(battleIdx));

    /* The operand is read a second time and handed to the battle-setup helper. */
    u32 setupOperand = read_map_script_halfword_CutsceneCmd_start_fixed_battle();
    battle_setup_helper(setupOperand);

    /* Fade the screen out into the battle. */
    set_screen_fade_CutsceneCmd_start_fixed_battle(0x2C, 0x10);

    res.returnValue = 1;
    res.scriptPos = scriptPos + 3;
    return res;
}

/* CutsceneCmd_start_fixed_battle(r7 = script position, r10 = toolkit)
 * -> r0 = 1, r7 += 3; flags: c/v from `adds r7, #3`, n/z from `movs r0, #1`.
 * r1/r2/r3/r4/r6 are left as the callees left them. */
Next CutsceneCmd_start_fixed_battle(void) {
    u32 scriptPos = R7;
    struct StartFixedBattleResult res = start_fixed_battle(scriptPos, G(Toolkit, R10));
    R0 = res.returnValue;
    R7 = res.scriptPos;
    SET_FLAGS_ADD(scriptPos, 3);    /* c/v from `adds r7, #3` */
    SET_FLAGS_NZ(res.returnValue);  /* n/z from `movs r0, #1` */
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_start_random_battle ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_chooseRandomEncounterMaybe_80aa5e4_result;
/* register form: generated wrapper: chooseRandomEncounterMaybe_80aa5e4 has no typed C interface yet */
static inline call_chooseRandomEncounterMaybe_80aa5e4_result call_chooseRandomEncounterMaybe_80aa5e4(void) {
    GUEST_CALL(chooseRandomEncounterMaybe_80aa5e4);
    return (call_chooseRandomEncounterMaybe_80aa5e4_result){ R0, R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r10; } call_StartBattle_result;
/* register form: generated wrapper: StartBattle has no typed C interface yet */
static inline call_StartBattle_result call_StartBattle(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(StartBattle);
    return (call_StartBattle_result){ R2, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r1, r2, r3, r5; } call_SetScreenFade_result_CutsceneCmd_start_random_battle;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_CutsceneCmd_start_random_battle call_SetScreenFade_CutsceneCmd_start_random_battle(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_CutsceneCmd_start_random_battle){ R1, R2, R3, R5 };
}

/* Starts a random encounter battle, then fades the screen with parameters 0x2C / 0x10.
 * Returns r7 as it stands after the battle call; the adapter adds 1 to it. */
static u32 start_random_battle_and_fade(void) {
    call_chooseRandomEncounterMaybe_80aa5e4_result encounter =
        call_chooseRandomEncounterMaybe_80aa5e4();
    call_StartBattle_result battle = call_StartBattle(encounter.r0, 1, encounter.r2);
    call_SetScreenFade_CutsceneCmd_start_random_battle(0x2C, 0x10);
    return battle.r7;
}

/* CutsceneCmd_start_random_battle (0x080381E0): r7 += 1, r0 = 1.
 * The original's ADDS sets C and V, then MOVS sets N and Z, so flags are set in that order. */
Next CutsceneCmd_start_random_battle(void) {
    u32 counter = start_random_battle_and_fade();
    SET_FLAGS_ADD(counter, 1);
    R7 = counter + 1;
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_init_eStruct200a6a0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 value, offset, cursor; } call_ReadMapScriptWord_result_MapScriptCutsceneCmd_init_eStruct200a6a0;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_MapScriptCutsceneCmd_init_eStruct200a6a0 call_ReadMapScriptWord_MapScriptCutsceneCmd_init_eStruct200a6a0(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_MapScriptCutsceneCmd_init_eStruct200a6a0){ R4, R6, R7 };
}

typedef struct { u32 first_out, second_out, third_out, fourth_out, fifth_out, cursor; } call_Initialize_eStruct200a6a0_result;
/* register form: generated wrapper: Initialize_eStruct200a6a0 has no typed C interface yet */
static inline call_Initialize_eStruct200a6a0_result call_Initialize_eStruct200a6a0(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(Initialize_eStruct200a6a0);
    return (call_Initialize_eStruct200a6a0_result){ R1, R2, R3, R4, R5, R7 };
}

/* Offsets of the three script words inside the command, and the command's total size. */
enum {
    CUTSCENE_INIT_FIRST_WORD_OFFSET = 1,
    CUTSCENE_INIT_SECOND_WORD_OFFSET = 5,
    CUTSCENE_INIT_THIRD_WORD_OFFSET = 9,
    CUTSCENE_INIT_COMMAND_SIZE = 0xD
};

/* Reads the three script words of the command, runs the cutscene
 * initializer with them, and returns the script cursor after the command:
 * the cursor the initializer leaves behind, plus the command size. */
static u32 run_cutscene_init_command(u32 script_cursor) {
    call_ReadMapScriptWord_result_MapScriptCutsceneCmd_init_eStruct200a6a0 word;
    u32 first_arg, second_arg, third_arg;
    call_Initialize_eStruct200a6a0_result init;

    word = call_ReadMapScriptWord_MapScriptCutsceneCmd_init_eStruct200a6a0(CUTSCENE_INIT_FIRST_WORD_OFFSET, script_cursor);
    first_arg = word.value;
    script_cursor = word.cursor;

    word = call_ReadMapScriptWord_MapScriptCutsceneCmd_init_eStruct200a6a0(CUTSCENE_INIT_SECOND_WORD_OFFSET, script_cursor);
    second_arg = word.value;
    script_cursor = word.cursor;

    word = call_ReadMapScriptWord_MapScriptCutsceneCmd_init_eStruct200a6a0(CUTSCENE_INIT_THIRD_WORD_OFFSET, script_cursor);
    third_arg = word.value;
    script_cursor = word.cursor;

    /* The initializer's other results are left in the guest registers by its wrapper. */
    init = call_Initialize_eStruct200a6a0(first_arg, second_arg, third_arg);
    return init.cursor + CUTSCENE_INIT_COMMAND_SIZE;
}

/* MapScriptCutsceneCmd_init_eStruct200a6a0: thin adapter.
 * Result flags come from the constant 1 that the original loads into r0. */
Next MapScriptCutsceneCmd_init_eStruct200a6a0(void) {
    R7 = run_cutscene_init_command(R7);
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_run_eStruct200a6a0_callback ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 out_1, out_2, out_3, out_4, out_5, out_6;
    u32 callback_script_counter, out_8, out_9, out_10, out_11, out_12;
} call_run_eStruct200a6a0_Callback_8002484_result;
/* register form: generated wrapper: run_eStruct200a6a0_Callback_8002484 has no typed C interface yet */
static inline call_run_eStruct200a6a0_Callback_8002484_result call_run_eStruct200a6a0_Callback_8002484(void) {
    GUEST_CALL(run_eStruct200a6a0_Callback_8002484);
    return (call_run_eStruct200a6a0_Callback_8002484_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Map-script command "run cutscene callback": invoke the cutscene callback,
 * then advance the map-script program counter past this command. The callback
 * leaves the advanced counter in its result. Always returns 1 ("keep running"). */
static u32 run_cutscene_cmd(u32 *script_counter) {
    call_run_eStruct200a6a0_Callback_8002484_result res =
        call_run_eStruct200a6a0_Callback_8002484();
    *script_counter = res.callback_script_counter + 1;
    return 1;
}

/* MapScriptCutsceneCmd_run_eStruct200a6a0_callback -> nz r2..r5, r7..r12 */
Next MapScriptCutsceneCmd_run_eStruct200a6a0_callback(void) {
    u32 script_counter;
    u32 status = run_cutscene_cmd(&script_counter);
    R7 = script_counter;
    SET_FLAGS_NZ(status);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_do_camera_shake ── */
/* Script-argument offsets and the size of the command, in bytes. */
enum {
    SHAKE_MAGNITUDE_OFFSET = 1,   /* first argument byte after the opcode */
    SHAKE_DURATION_OFFSET = 2,    /* second argument byte */
    SHAKE_CMD_BYTES = 4           /* bytes the command consumes from the script */
};

/* Result of reading one map script byte: the byte value and the cursor after the read. */
typedef struct {
    u32 value;
    u8 *cursor;
} map_script_byte_read;

u8 read_map_script_byte(u8 *base, u32 offset);
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline map_script_byte_read call_read_map_script_byte_CutsceneCmd_do_camera_shake(u8 *script_cursor, u32 offset) {
    u8 result = read_map_script_byte(script_cursor, offset);
    return (map_script_byte_read){ result, script_cursor };
}

/* register form: camera_initShakeEffect_80302a8 has no typed C interface yet; it
 * starts the camera shake with the magnitude and duration passed in as arguments. */
static void start_camera_shake(u32 magnitude, u32 duration) {
    R0 = magnitude;
    R1 = duration;
    GUEST_CALL(camera_initShakeEffect_80302a8);
}

/* Result of the shake command: where the script cursor ends up,
 * and the duration byte the command read last. */
typedef struct {
    u32 next_cursor;
    u32 duration;
} camera_shake_script_result;

/* CutsceneCmd_do_camera_shake: reads the magnitude and duration bytes from the
 * script, starts the camera shake with them, and moves the cursor past the command. */
static camera_shake_script_result camera_shake_from_script(u8 *script_cursor) {
    map_script_byte_read magnitude = call_read_map_script_byte_CutsceneCmd_do_camera_shake(script_cursor, SHAKE_MAGNITUDE_OFFSET);
    map_script_byte_read duration = call_read_map_script_byte_CutsceneCmd_do_camera_shake(magnitude.cursor, SHAKE_DURATION_OFFSET);
    start_camera_shake(magnitude.value, duration.value);

    camera_shake_script_result result = { (u32)(uintptr_t)duration.cursor + SHAKE_CMD_BYTES, duration.value };
    return result;
}

/* CutsceneCmd_do_camera_shake (0x0803822A): returns 1 and sets NZ from it. */
Next CutsceneCmd_do_camera_shake(void) {
    camera_shake_script_result shake = camera_shake_from_script(G(u8, R7));
    R7 = shake.next_cursor;
    R4 = shake.duration;
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_nop_8038246 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r7; } call_ReadMapScriptByte_result_CutsceneCmd_nop_8038246;
/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_CutsceneCmd_nop_8038246 call_ReadMapScriptByte_CutsceneCmd_nop_8038246(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_CutsceneCmd_nop_8038246){ R4, R7 };
}

/* Reads one script byte via ReadMapScriptByte (r6 = 1). Returns the script pointer
 * that the callee leaves in r7, before this command's two-byte advance. */
static u32 read_script_byte_and_get_pointer(u32 script_ptr) {
    call_ReadMapScriptByte_result_CutsceneCmd_nop_8038246 res = call_ReadMapScriptByte_CutsceneCmd_nop_8038246(1, script_ptr);
    return res.r7;
}

/* CutsceneCmd_nop_8038246: no-op cutscene command. Reads and discards one script
 * byte, then steps the script pointer r7 forward by 2. The original ends with
 * MOVS r0, #1, so r0 is 1 and N and Z are cleared; C and V come from the final ADDS. */
Next CutsceneCmd_nop_8038246(void) {
    u32 ptr = read_script_byte_and_get_pointer(R7);
    R0 = 1;
    R6 = 1;
    R7 = ptr + 2;
    SET_FLAGS_ADD(ptr, 2);
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_nop_8038256 ── */
/* CutsceneCmd_nop_8038256: a no-op cutscene command. It bumps the script
 * counter in r7 by one and returns 1 in r0. */

/* Advance the cutscene script counter by one. */
static u32 advance_script_counter(u32 counter) {
    return counter + 1;
}

/* CutsceneCmd_nop_8038256(r7 = script counter, lr = return) -> r0 = 1, r7 + 1.
 * Flags: C and V come from the ADDS r7, #1; N and Z come from the MOVS r0, #1
 * (MOVS leaves C and V alone), so the flags are set in that order. */
Next CutsceneCmd_nop_8038256(void) {
    u32 old_counter = R7;
    R7 = advance_script_counter(R7);
    R0 = 1;
    SET_FLAGS_ADD(old_counter, 1);
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_nop_803825e ── */
/* Advance the cutscene command pointer past this no-op command.
 * The original's ADD sets C and V; the following MOVS #1 sets only N and Z. */
static u32 cutscene_cmd_nop_advance(u32 counter) {
    return counter + 1;
}

/* CutsceneCmd_nop_803825e: r7 = r7 + 1, r0 = 1.
 * Flags: N/Z come from r0 = 1 (MOVS), C/V come from the ADD of the old r7 + 1. */
Next CutsceneCmd_nop_803825e(void) {
    u32 counter_before = R7;
    R7 = cutscene_cmd_nop_advance(counter_before);
    R0 = 1;
    SET_FLAGS_ADD(counter_before, 1);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_nop_8038266 ── */
/* CutsceneCmd_nop_8038266: a no-op cutscene command. It only advances the
 * script counter in r7 by one. */
static u32 cutscene_nop_advance(u32 counter) {
    return counter + 1;
}

/* Original leaves r0 = 1. The flags come from two instructions: ADD r7, #1
 * sets C and V (N and Z are then overwritten by MOV r0, #1, which sets only
 * N and Z from the value 1). */
Next CutsceneCmd_nop_8038266(void) {
    u32 counter_before = R7;
    R7 = cutscene_nop_advance(R7);
    SET_FLAGS_ADD(counter_before, 1);
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_terminate_bg_scroll_effect ── */
/* Installs the no-op scroll handlers and the dummy HBlank handler. The value it
 * returns is the one the original handed back to its caller. */
u32 install_dummy_bg_scroll_callbacks(void);

/* Result telling the cutscene interpreter how to proceed after this command.
 * 1 presumably means "go straight on to the next command". */
#define CUTSCENE_CMD_CONTINUE 1

/* What the terminate command hands back: the install's result, and the script
 * position just past the command byte. */
typedef struct {
    u32 install_result;
    u32 next_script_pos;
} TerminateBgScrollResult;

/* Cutscene command with no parameters: stop the background scroll effect by
 * installing the dummy scroll callbacks, then step past the command byte. */
static TerminateBgScrollResult terminate_bg_scroll_effect(u32 script_pos) {
    TerminateBgScrollResult result;
    result.install_result = install_dummy_bg_scroll_callbacks();
    result.next_script_pos = script_pos + 1;
    return result;
}

/* CutsceneCmd_terminate_bg_scroll_effect(R7 = script position) -> R0, R1, R7 */
Next CutsceneCmd_terminate_bg_scroll_effect(void) {
    TerminateBgScrollResult result = terminate_bg_scroll_effect(R7);
    R1 = result.install_result;
    R7 = result.next_script_pos;
    R0 = CUTSCENE_CMD_CONTINUE;
    SET_FLAGS_ADD(R7 - 1, 1);   /* C and V come from advancing the script position */
    SET_FLAGS_NZ(R0);           /* N and Z come from loading the result */
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_init_scenario_effect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 value;
    u32 scriptPos;
} call_ReadMapScriptByte_result_MapScriptCutsceneCmd_init_scenario_effect;

/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_init_scenario_effect call_ReadMapScriptByte_MapScriptCutsceneCmd_init_scenario_effect(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_init_scenario_effect){ R4, R7 };
}

typedef struct {
    u32 unusedResult;
    u32 preservedFirst;
    u32 preservedSecond;
    u32 unusedEffectResult;
    u32 preservedThird;
    u32 unusedTemporary;
    u32 scriptPos;
} call_initScenarioEffect_8003914_result;

/* register form: generated wrapper: initScenarioEffect_8003914 has no typed C interface yet */
static inline call_initScenarioEffect_8003914_result call_initScenarioEffect_8003914(u32 r0) {
    R0 = r0;
    GUEST_CALL(initScenarioEffect_8003914);
    return (call_initScenarioEffect_8003914_result){ R1, R2, R3, R4, R5, R6, R7 };
}

enum {
    INIT_SCENARIO_EFFECT_CMD_SIZE = 2
};

/* Start the scenario effect specified by the byte after the opcode. */
static u32 init_scenario_effect_cmd(u32 scriptPos)
{
    u32 effectId = call_ReadMapScriptByte_MapScriptCutsceneCmd_init_scenario_effect(1, scriptPos).value;
    call_initScenarioEffect_8003914_result effect = call_initScenarioEffect_8003914(effectId);

    return effect.scriptPos + INIT_SCENARIO_EFFECT_CMD_SIZE;
}

Next MapScriptCutsceneCmd_init_scenario_effect(void)
{
    R7 = init_scenario_effect_cmd(R7);
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_end_scenario_effect ── */
/* Map script command "end_scenario_effect": tears down the running scenario
 * effect and advances the script cursor by one slot.
 *
 * Porting notes: the generated call wrapper is gone; the one call to
 * endScenarioEffectMaybe_8003940 now sits in a register-form helper, since
 * the callee has no typed interface. The state names below are placeholders
 * until the callee's use of each value is known. */

/* Values the callee leaves behind, plus the script cursor this command advances. */
typedef struct {
    u32 effect_state;   /* value the callee returns in its first state slot */
    u32 effect_aux;     /* value the callee returns in its second state slot */
    u32 effect_arg;     /* passed through unchanged by the callee */
    u32 work_a;
    u32 work_b;
    u32 work_c;
    u32 work_d;
    u32 script_cursor;
} EndEffectRegs;

/* register form: endScenarioEffectMaybe_8003940 has no typed C interface and
 * takes and returns its state only in registers, so the call is made here and
 * the registers it leaves are gathered into a struct. */
static EndEffectRegs invoke_end_scenario_effect(u32 effect_state, u32 effect_aux, u32 effect_arg,
                                                u32 hold_value, u32 work_a, u32 work_b,
                                                u32 work_c, u32 work_d)
{
    R2 = effect_state;
    R3 = effect_aux;
    R4 = effect_arg;
    R6 = hold_value;
    R8 = work_a;
    R9 = work_b;
    R11 = work_c;
    R12 = work_d;
    GUEST_CALL(endScenarioEffectMaybe_8003940);
    return (EndEffectRegs){ .effect_state = R2, .effect_aux = R3, .effect_arg = R4,
                            .work_a = R8, .work_b = R9, .work_c = R11, .work_d = R12 };
}

/* Tears down the running effect and advances the script cursor past this
 * one-slot command. The callee leaves the cursor alone. */
static EndEffectRegs run_end_scenario_effect(u32 effect_state, u32 effect_aux, u32 effect_arg,
                                             u32 hold_value, u32 work_a, u32 work_b,
                                             u32 work_c, u32 work_d, u32 script_cursor)
{
    EndEffectRegs out = invoke_end_scenario_effect(effect_state, effect_aux, effect_arg,
                                                   hold_value, work_a, work_b, work_c, work_d);

    /* This command is one script slot long. */
    out.script_cursor = script_cursor + 1;
    return out;
}

Next MapScriptCutsceneCmd_end_scenario_effect(void) {
    EndEffectRegs out = run_end_scenario_effect(R2, R3, R4, R6, R8, R9, R11, R12, R7);

    /* The callee preserves the hold value and the toolkit, so those need no write-back.
     * The value the callee leaves in the effect argument is written back here. */
    R2 = out.effect_state, R3 = out.effect_aux, R4 = out.effect_arg, R7 = out.script_cursor,
    R8 = out.work_a, R9 = out.work_b, R11 = out.work_c, R12 = out.work_d;

    /* Command result: 1 ("done"). */
    R0 = 1;

    /* Setting from the constant 1 clears N and Z. */
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_init_minigame_effect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 effect_id;
    u32 script_cursor;
} call_ReadMapScriptByte_result_MapScriptCutsceneCmd_init_minigame_effect;

/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_init_minigame_effect call_ReadMapScriptByte_MapScriptCutsceneCmd_init_minigame_effect(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_init_minigame_effect){ R4, R7 };
}

typedef struct {
    u32 cleared_value;
    u32 saved_argument;
    u32 saved_context;
    u32 effect_id;
    u32 saved_object;
    u32 operand_offset;
    u32 script_cursor;
} call_initMinigameEffect_8003a64_result;

/* register form: generated wrapper: initMinigameEffect_8003a64 has no typed C interface yet */
static inline call_initMinigameEffect_8003a64_result call_initMinigameEffect_8003a64(u32 r0) {
    R0 = r0;
    GUEST_CALL(initMinigameEffect_8003a64);
    return (call_initMinigameEffect_8003a64_result){ R1, R2, R3, R4, R5, R6, R7 };
}

enum {
    MINIGAME_EFFECT_ID_OFFSET = 1,
    MINIGAME_EFFECT_COMMAND_SIZE = 2
};

/* Start the requested minigame effect and advance past the opcode and ID. */
static u32 run_init_minigame_effect_cmd(u32 cursor, u32 *effect_id) {
    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_init_minigame_effect operand =
        call_ReadMapScriptByte_MapScriptCutsceneCmd_init_minigame_effect(
            MINIGAME_EFFECT_ID_OFFSET, cursor);

    *effect_id = operand.effect_id;
    call_initMinigameEffect_8003a64(operand.effect_id);
    return operand.script_cursor + MINIGAME_EFFECT_COMMAND_SIZE;
}

Next MapScriptCutsceneCmd_init_minigame_effect(void) {
    u32 effect_id;
    R7 = run_init_minigame_effect_cmd(R7, &effect_id);
    R4 = effect_id;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_end_minigame_effect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 handler_result, handler_state, handler_out3, handler_out4, handler_out5;
    u32 cmd_counter, out8, out9, toolkit, out11, out12;
} call_endMinigameEffectMaybe_8003a90_result;
/* register form: generated wrapper: endMinigameEffectMaybe_8003a90 has no typed C interface yet */
static inline call_endMinigameEffectMaybe_8003a90_result call_endMinigameEffectMaybe_8003a90(u32 r2, u32 r3, u32 r4, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(endMinigameEffectMaybe_8003a90);
    return (call_endMinigameEffectMaybe_8003a90_result){ R1, R2, R3, R4, R5, R7, R8, R9, R10, R11, R12 };
}

/* Result of ending the minigame effect: the cutscene command counter advanced
 * past this command, and the callee's state word, which the caller passes on. */
typedef struct {
    u32 cmd_counter;
    u32 callee_state;
} EndMinigameResult;

/* Run the minigame-end effect, then advance the cutscene command counter past
 * this operand-free command. */
static EndMinigameResult end_minigame_effect_and_advance(u32 in_a, u32 in_b, u32 in_c, u32 in_d,
                                                         u32 in_e, u32 in_f, u32 in_g, u32 in_h) {
    call_endMinigameEffectMaybe_8003a90_result out =
        call_endMinigameEffectMaybe_8003a90(in_a, in_b, in_c, in_d, in_e, in_f, in_g, in_h);
    EndMinigameResult result = { out.cmd_counter + 1, out.handler_state };
    return result;
}

/* MapScriptCutsceneCmd_end_minigame_effect: 080382AE-080382BA
 * Returns 1 (success), with flags set from it. The command counter and the
 * callee's state word are written back to the caller. */
Next MapScriptCutsceneCmd_end_minigame_effect(void) {
    EndMinigameResult result = end_minigame_effect_and_advance(R2, R3, R4, R6, R8, R9, R11, R12);
    R7 = result.cmd_counter;
    R2 = result.callee_state;
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_add_bbs_message_range ── */
/* MapScriptCutsceneCmd_add_bbs_message_range (0x080382BA)
 * Map-script cutscene command: add a range of BBS (bulletin-board) messages,
 * then advance the script cursor (r7) past the 4-byte command:
 *   +0 opcode, +1 u16 id of the first message, +3 u8 message count. */

#define BBS_RANGE_FIRST_ID_OFFSET 1 /* u16 at command+1: first message id */
#define BBS_RANGE_COUNT_OFFSET    3 /* u8 at command+3: how many to add   */
#define BBS_RANGE_CMD_SIZE        4 /* bytes consumed by the command      */

/* register form: calls ReadMapScriptHalfword outside this file, which has no typed C interface yet */
static u32 read_map_script_halfword_MapScriptCutsceneCmd_add_bbs_message_range(u32 offset) {
    /* Reads the u16 at command+`offset`; this helper answers in r4 instead of r0. */
    R6 = offset;
    GUEST_CALL(ReadMapScriptHalfword);
    return R4;
}

/* What the byte reader hands back; the command consumes both. */
typedef struct {
    u32 start_id; /* r0: id the queued range starts from  */
    s32 count;    /* r4: repeat count read from the script */
} BbsMessageRange;

/* register form: calls ReadMapScriptByte outside this file, which has no typed C interface yet */
static BbsMessageRange read_map_script_byte_MapScriptCutsceneCmd_add_bbs_message_range(u32 start_id, u32 offset) {
    BbsMessageRange range;
    /* Reads the u8 at command+`offset`. The original calls it with the halfword in
     * r0, starts its loop from the r0 it gets back, and takes the repeat count from
     * the r4 it leaves behind — not from the earlier halfword read. */
    R0 = start_id;
    R6 = offset;
    GUEST_CALL(ReadMapScriptByte);
    range.start_id = R0;
    range.count = (s32)R4;
    return range;
}

/* register form: calls reqBBS_addBBSMessage_813e5dc outside this file, which has no typed C interface yet */
static void queue_bbs_message(u32 message_id, u32 count_remaining) {
    /* Queues one BBS message (r0 = id); the original enters this call with the id
     * mirrored in r6 and the remaining count in r4. */
    R0 = message_id;
    R6 = message_id;
    R4 = count_remaining;
    GUEST_CALL(reqBBS_addBBSMessage_813e5dc);
}

/* What the command hands back through the adapter. */
typedef struct {
    u32 script_cursor; /* r7 out: advanced past the whole command            */
    s32 messages_left; /* r4 out: counter remainder (0, or -1 if count was 0) */
} BbsMessageRangeResult;

/* Queue `count` consecutive BBS messages starting at `start_id`, then step the script
 * cursor past the command. The body always runs at least once — the original only
 * tests the counter after the first request — so a count of 0 still queues one
 * message and leaves a remainder of -1. */
static BbsMessageRangeResult add_bbs_message_range(u32 script_cursor) {
    BbsMessageRangeResult result;
    BbsMessageRange range;
    u32 first_id;
    u32 message_id;
    s32 messages_left;

    /* u16 at +1: id the range starts from, handed on to the byte reader in r0. */
    first_id = read_map_script_halfword_MapScriptCutsceneCmd_add_bbs_message_range(BBS_RANGE_FIRST_ID_OFFSET);
    /* u8 at +3: how many messages to add (count comes back in r4, start id in r0). */
    range = read_map_script_byte_MapScriptCutsceneCmd_add_bbs_message_range(first_id, BBS_RANGE_COUNT_OFFSET);

    message_id = range.start_id;
    messages_left = range.count;
    do {
        queue_bbs_message(message_id, messages_left);
        message_id++;
        messages_left--;
    } while (messages_left > 0);

    result.script_cursor = script_cursor + BBS_RANGE_CMD_SIZE;
    result.messages_left = messages_left;
    return result;
}

/* MapScriptCutsceneCmd_add_bbs_message_range(r7 = script cursor)
 * -> r0 = 1, r7 = cursor + 4, r4 = counter remainder, nz from r0 = 1;
 *    r1/r2 keep whatever the last guest call left in them. */
Next MapScriptCutsceneCmd_add_bbs_message_range(void) {
    BbsMessageRangeResult result = add_bbs_message_range(R7);
    R7 = result.script_cursor;
    R4 = (u32)result.messages_left;
    R0 = 1; /* command handled */
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_encryption_cmd_80382de ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r6, r7; } call_ReadMapScriptHalfword_result_CutsceneCmd_encryption_cmd_80382de;
/* register form: generated wrapper: ReadMapScriptHalfword has no typed C interface yet */
static inline call_ReadMapScriptHalfword_result_CutsceneCmd_encryption_cmd_80382de call_ReadMapScriptHalfword_CutsceneCmd_encryption_cmd_80382de(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptHalfword);
    return (call_ReadMapScriptHalfword_result_CutsceneCmd_encryption_cmd_80382de){ R4, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_encryption_applyPack_8006e70_result;
/* register form: generated wrapper: encryption_applyPack_8006e70 has no typed C interface yet */
static inline call_encryption_applyPack_8006e70_result call_encryption_applyPack_8006e70(u32 r0) {
    R0 = r0;
    GUEST_CALL(encryption_applyPack_8006e70);
    return (call_encryption_applyPack_8006e70_result){ R1, R2, R3, R4, R5, R6, R7 };
}

/* Encryption cutscene command: reads the halfword operand at the script cursor
 * (r6 = 1 selects the halfword read), applies the index to the encryption pack,
 * and returns the script cursor as the pack call left it. */
static u32 encryption_cmd_cursor(u32 script_cursor) {
    call_ReadMapScriptHalfword_result_CutsceneCmd_encryption_cmd_80382de read = call_ReadMapScriptHalfword_CutsceneCmd_encryption_cmd_80382de(1, script_cursor);
    call_encryption_applyPack_8006e70_result pack = call_encryption_applyPack_8006e70(read.r4);
    return pack.r7;
}

/* CutsceneCmd_encryption_cmd_80382de: the cursor advances by 3 bytes past this command's
 * operands. The flags come from that ADDS, then MOV r0, #1 overwrites N and Z. */
Next CutsceneCmd_encryption_cmd_80382de(void) {
    u32 cursor = encryption_cmd_cursor(R7);
    SET_FLAGS_ADD(cursor, 3);
    R7 = cursor + 3;
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_navi_cmd_80340f6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 status;        /* first result of the NaviSetup handler */
    u32 count;
    u32 value_a;
    u32 value_b;
    u32 script_ptr;    /* cutscene script pointer, advanced by the command */
    u32 value_c;
    u32 value_d;
    u32 toolkit;
    u32 value_e;
    u32 value_f;
} call_endOfSection_NaviSetup_80340F6_result;
/* register form: generated wrapper: endOfSection_NaviSetup_80340F6 has no typed C interface yet */
static inline call_endOfSection_NaviSetup_80340F6_result call_endOfSection_NaviSetup_80340F6(u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(endOfSection_NaviSetup_80340F6);
    return (call_endOfSection_NaviSetup_80340F6_result){ R2, R3, R4, R5, R7, R8, R9, R10, R11, R12 };
}

/* One "navi cmd" cutscene command: run the NaviSetup end-of-section handler on
 * the current script state, then advance the script pointer past this command.
 * The handler's results are passed straight through. The toolkit is the global
 * eToolkit, so it is not a parameter. */
static call_endOfSection_NaviSetup_80340F6_result navi_cmd_step(
    u32 arg_a, u32 arg_b, u32 arg_c, u32 script_ptr, u32 arg_d, u32 arg_e, u32 arg_f, u32 arg_g)
{
    call_endOfSection_NaviSetup_80340F6_result out =
        call_endOfSection_NaviSetup_80340F6(arg_a, arg_b, arg_c, script_ptr, arg_d, arg_e, arg_f, arg_g);

    out.script_ptr += 1; /* advance the cutscene script pointer to the next command */
    return out;
}

/* CutsceneCmd_navi_cmd_80340f6 -> nz, r2 r3 r4 r5 r7 r8 r9 r10 r11 r12 */
Next CutsceneCmd_navi_cmd_80340f6(void) {
    call_endOfSection_NaviSetup_80340F6_result out =
        navi_cmd_step(R4, R5, R6, R7, R8, R9, R11, R12);

    R2 = out.status, R3 = out.count, R4 = out.value_a, R5 = out.value_b, R7 = out.script_ptr,
    R8 = out.value_c, R9 = out.value_d, R10 = out.toolkit, R11 = out.value_e, R12 = out.value_f;

    SET_FLAGS_NZ(1); /* success result of the command */
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_change_navi_maybe_80382fe ── */
/* Cutscene command: switch the PET navi to the one the map script names,
 * reload its base stats and stat boosts, refill its HP, and advance the
 * script cursor past the bytes this command consumed.
 * The callees have no typed interface yet, so their call_ wrappers stay in
 * register form. The navi index is only read here, not returned: the
 * original's final R4 comes from SetCurNaviHPToFull, which the wrapper
 * already leaves there. */

enum { CHANGE_NAVI_CMD_SIZE = 2 };   /* script bytes this command consumes */

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void write_cur_pet_navi_to_s2001c04_writeCurPETNaviToS2001c04_Unk07_80010c6(Toolkit *toolkit);
/* generated wrapper: writeCurPETNaviToS2001c04_Unk07_80010c6 calls its typed function write_cur_pet_navi_to_s2001c04_writeCurPETNaviToS2001c04_Unk07_80010c6 directly (C values, no guest registers) */
static inline void call_writeCurPETNaviToS2001c04_Unk07_80010c6(void) {
    write_cur_pet_navi_to_s2001c04_writeCurPETNaviToS2001c04_Unk07_80010c6(&eToolkit);
}

typedef struct {
    u32 script_byte;               /* byte read from the script */
    u32 script_cursor_leftover;
} call_ReadMapScriptByte_result_CutsceneCmd_change_navi_maybe_80382fe;
/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_CutsceneCmd_change_navi_maybe_80382fe call_ReadMapScriptByte_CutsceneCmd_change_navi_maybe_80382fe(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_CutsceneCmd_change_navi_maybe_80382fe){ R4, R7 };
}

/* register form: generated wrapper: SetCurPETNavi has no typed C interface yet */
typedef struct { u32 setter_leftover; } call_SetCurPETNavi_result;
static inline call_SetCurPETNavi_result call_SetCurPETNavi(u32 r0) { /* register form: calls SetCurPETNavi, which has no typed C interface yet (noted by the tool) */
    R0 = r0;
    GUEST_CALL(SetCurPETNavi);
    return (call_SetCurPETNavi_result){ R3 };
}

typedef struct {
    u32 base_leftover_a, base_leftover_b;
    u32 stats_word_0, stats_word_1, stats_word_2, stats_word_3;
    u32 base_leftover_c;
    u32 stats_word_4;
    u32 toolkit_leftover;
    u32 stats_word_5, stats_word_6;
    bool carry_out, overflow_out;
} call_reloadCurNaviBaseStats_8120df0_result;
/* register form: generated wrapper: reloadCurNaviBaseStats_8120df0 has no typed C interface yet */
static inline call_reloadCurNaviBaseStats_8120df0_result call_reloadCurNaviBaseStats_8120df0(u32 r5, u32 r8, u32 r9, u32 r11, u32 r12) {
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviBaseStats_8120df0);
    return (call_reloadCurNaviBaseStats_8120df0_result){ R1, R2, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 boost_leftover_a, boost_leftover_b;
    u32 boost_word_0, boost_word_1, boost_word_2, boost_word_3;
    u32 boost_leftover_c;
    u32 boost_word_4;
    u32 toolkit_leftover_b;
    u32 boost_word_5, boost_word_6;
    bool carry_out, overflow_out;
} call_reloadCurNaviStatBoosts_813c3ac_result;
/* register form: generated wrapper: reloadCurNaviStatBoosts_813c3ac has no typed C interface yet */
static inline call_reloadCurNaviStatBoosts_813c3ac_result call_reloadCurNaviStatBoosts_813c3ac(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(reloadCurNaviStatBoosts_813c3ac);
    return (call_reloadCurNaviStatBoosts_813c3ac_result){ R1, R2, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: SetCurNaviHPToFull has no typed C interface yet */
typedef struct {
    u32 refill_leftover_a, refill_leftover_b, refill_leftover_c, refill_leftover_d;
    u32 refill_leftover_e, refill_leftover_f;
    u32 cursor_after_refill;
} call_SetCurNaviHPToFull_result;
static inline call_SetCurNaviHPToFull_result call_SetCurNaviHPToFull(void) { /* register form: calls SetCurNaviHPToFull, which has no typed C interface yet (noted by the tool) */
    GUEST_CALL(SetCurNaviHPToFull);
    return (call_SetCurNaviHPToFull_result){ R1, R2, R3, R4, R5, R6, R7 };
}

/* Swap in the navi chosen by the map script, reload its stats and boosts,
 * refill its HP, and advance the script cursor past this command.
 * Returns the new script cursor. */
static u32 change_navi_and_refill_hp(u32 base_arg_a, u32 script_cursor,
                                     u32 base_arg_b, u32 base_arg_c,
                                     u32 base_arg_d, u32 base_arg_e) {
    call_writeCurPETNaviToS2001c04_Unk07_80010c6();

    /* Read the navi index from the script (offset 1 selects the byte) */
    call_ReadMapScriptByte_result_CutsceneCmd_change_navi_maybe_80382fe script =
        call_ReadMapScriptByte_CutsceneCmd_change_navi_maybe_80382fe(1, script_cursor);
    call_SetCurPETNavi(script.script_byte);

    /* Reload base stats, then the stat boosts layered on top of them */
    call_reloadCurNaviBaseStats_8120df0_result base =
        call_reloadCurNaviBaseStats_8120df0(base_arg_a, base_arg_b, base_arg_c,
                                            base_arg_d, base_arg_e);
    call_reloadCurNaviStatBoosts_813c3ac(base.stats_word_0, base.stats_word_1,
                                         base.stats_word_2, base.stats_word_3,
                                         base.stats_word_4, base.stats_word_5,
                                         base.stats_word_6);

    call_SetCurNaviHPToFull();

    /* Advance the script cursor past the bytes this command consumed */
    call_SetCurNaviHPToFull_result hp = call_SetCurNaviHPToFull();
    return hp.cursor_after_refill + CHANGE_NAVI_CMD_SIZE;
}

/* CutsceneCmd_change_navi_maybe_80382fe: returns 1, flags from that result. */
Next CutsceneCmd_change_navi_maybe_80382fe(void) {
    R7 = change_navi_and_refill_hp(R5, R7, R8, R9, R11, R12);
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_add_mail_range ── */
/* Cutscene script command "add mail range": queue a run of mails into the
 * inbox. The command's position in the script is the cursor. The operand
 * readers get that same cursor every time and never advance it; the cursor
 * moves only by the final step past this command.
 *
 * The halfword read's own value is discarded, but its second output is a
 * working value that the byte read receives as its argument. The byte read
 * yields the id of the first mail and leaves the run length beside it. The
 * loop tests after the first mail, so one mail is queued even for a zero
 * length. */

/* Operand selector for the first mail id, and the size of this command in
 * the script in bytes. */
enum {
    MAIL_RANGE_FIRST_ID_OPERAND = 3,
    MAIL_RANGE_CMD_BYTES = 4
};

typedef struct {
    s32 mailsLeft;     /* the run counter once the loop is done */
    u32 scriptCursor;  /* the cursor stepped past this command */
} MailRangeResult;

MapScriptHalfword read_map_script_halfword(const u8 *operand);
/* generated wrapper: ReadMapScriptHalfword calls its typed function read_map_script_halfword directly (C values, no guest registers) */
static inline u32 call_read_map_script_halfword_MapScriptCutsceneCmd_add_mail_range(u32 argument, u32 operand, u8 *scriptCursor) {
    return read_map_script_halfword(G(u8, (u32)(uintptr_t)scriptCursor + operand)).halfword;
}

u8 read_map_script_byte(u8 *base, u32 offset);
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline u32 call_read_map_script_byte_MapScriptCutsceneCmd_add_mail_range(u32 argument, u32 operand, u8 *scriptCursor, s32 *runLengthOut) {
    u8 result = read_map_script_byte(scriptCursor, operand);
    *runLengthOut = (s32)result;
    return argument;
}

/* register form: calls addMail_802f238 outside this file, which has no typed C interface yet */
static void add_mail(u32 mailId, s32 mailsLeft, u32 scriptCursor) {
    R0 = mailId;    /* addMail takes the mail id in r0 and r6, the remaining
                     * count in r4 and the cursor in r7; its r0/r1/r2 results
                     * are not used by this command */
    R4 = (u32)mailsLeft;
    R6 = mailId;
    R7 = scriptCursor;
    GUEST_CALL(addMail_802f238);
}

static MailRangeResult add_mail_range(u32 commandArg, u8 *scriptCursor) {
    MailRangeResult result;
    u32 mailId;
    s32 runLength;
    u32 workingValue;

    /* operand 1: a halfword the command does not use */
    workingValue = call_read_map_script_halfword_MapScriptCutsceneCmd_add_mail_range(commandArg, 1, scriptCursor);

    /* the id of the first mail of the run; the byte read also yields the run length */
    mailId = call_read_map_script_byte_MapScriptCutsceneCmd_add_mail_range(workingValue, MAIL_RANGE_FIRST_ID_OPERAND, scriptCursor, &runLength);

    /* queue mailId, mailId + 1, ... (always at least one mail) */
    do {
        add_mail(mailId, runLength, (uintptr_t)scriptCursor);
        mailId++;
    } while (--runLength > 0);

    result.mailsLeft = runLength;
    result.scriptCursor = (uintptr_t)scriptCursor + MAIL_RANGE_CMD_BYTES;   /* skip the rest of the command */
    return result;
}

Next MapScriptCutsceneCmd_add_mail_range(void) {
    MailRangeResult result = add_mail_range(R0, G(u8, R7));   /* r0 rides through to the first operand read */
    R4 = (u32)result.mailsLeft;
    R7 = result.scriptCursor;
    R0 = 1;            /* the command's status result */
    SET_FLAGS_NZ(1);   /* mov r0, #1: Z clear, N clear */
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_cmd_8038346 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 word, aux, cursor; } call_ReadMapScriptWord_result_MapScriptCutsceneCmd_cmd_8038346;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_MapScriptCutsceneCmd_cmd_8038346 call_ReadMapScriptWord_MapScriptCutsceneCmd_cmd_8038346(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_MapScriptCutsceneCmd_cmd_8038346){ R4, R6, R7 };
}

typedef struct { u32 slot_index, slot_address, queue_count, script_cursor; } call_req_enqueue_result;
/* register form: generated wrapper: req_enqueue has no typed C interface yet */
static inline call_req_enqueue_result call_req_enqueue(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(req_enqueue);
    return (call_req_enqueue_result){ R3, R4, R5, R7 };
}

/* Map script command: plays a cutscene step. Reads two script words (mode 1,
 * then mode 5), queues the request with the two read values, and advances the
 * script cursor by 9 bytes.
 * Original: 08038346-08038362 THUMB. */

enum {
    MAP_SCRIPT_READ_MODE_FIRST_WORD = 1,
    MAP_SCRIPT_READ_MODE_SECOND_WORD = 5,
    CUTSCENE_CMD_SIZE_MapScriptCutsceneCmd_cmd_8038346 = 9,   /* bytes the script cursor advances past this command */
};

/* Results of the command as the adapter writes them to registers.
 * status is always 1, the value the original leaves in its first result register
 * (its flags come from it). */
typedef struct {
    u32 status;
    u32 second_word, slot_index, slot_address, queue_count, script_cursor;
} MapScriptCutsceneResult;

static MapScriptCutsceneResult map_script_cutscene_cmd(u32 script_cursor) {
    MapScriptCutsceneResult out;

    /* First script word, read in the first-word mode. */
    call_ReadMapScriptWord_result_MapScriptCutsceneCmd_cmd_8038346 first =
        call_ReadMapScriptWord_MapScriptCutsceneCmd_cmd_8038346(MAP_SCRIPT_READ_MODE_FIRST_WORD, script_cursor);

    /* Second script word, read in the second-word mode, continuing from the advanced cursor. */
    call_ReadMapScriptWord_result_MapScriptCutsceneCmd_cmd_8038346 second =
        call_ReadMapScriptWord_MapScriptCutsceneCmd_cmd_8038346(MAP_SCRIPT_READ_MODE_SECOND_WORD, first.cursor);

    /* Queue the request with both read values. */
    call_req_enqueue_result enq = call_req_enqueue(first.word, second.word);

    /* req_enqueue passes the second word through unchanged, so it is still the value to report. */
    out.second_word = second.word;
    out.slot_index = enq.slot_index;
    out.slot_address = enq.slot_address;
    out.queue_count = enq.queue_count;

    /* Advance the script cursor past this command. */
    out.script_cursor = enq.script_cursor + CUTSCENE_CMD_SIZE_MapScriptCutsceneCmd_cmd_8038346;
    out.status = 1;
    return out;
}

/* MapScriptCutsceneCmd_cmd_8038346(r7 = script cursor) -> r1 r3 r4 r5 r7, flags from r0 = 1 */
Next MapScriptCutsceneCmd_cmd_8038346(void) {
    MapScriptCutsceneResult res = map_script_cutscene_cmd(R7);
    R1 = res.second_word; R3 = res.slot_index; R4 = res.slot_address; R5 = res.queue_count; R7 = res.script_cursor;
    SET_FLAGS_NZ(res.status);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_give_or_take_zenny ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r7; } call_ReadMapScriptHalfword_result_CutsceneCmd_give_or_take_zenny;
/* register form: generated wrapper: ReadMapScriptHalfword has no typed C interface yet */
static inline call_ReadMapScriptHalfword_result_CutsceneCmd_give_or_take_zenny call_ReadMapScriptHalfword_CutsceneCmd_give_or_take_zenny(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptHalfword);
    return (call_ReadMapScriptHalfword_result_CutsceneCmd_give_or_take_zenny){ R4, R7 };
}

typedef struct { u32 r4, r7; } call_ReadMapScriptByte_result_CutsceneCmd_give_or_take_zenny;
/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_CutsceneCmd_give_or_take_zenny call_ReadMapScriptByte_CutsceneCmd_give_or_take_zenny(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_CutsceneCmd_give_or_take_zenny){ R4, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_GiveZenny_result;
/* register form: generated wrapper: GiveZenny has no typed C interface yet */
static inline call_GiveZenny_result call_GiveZenny(u32 r0) {
    R0 = r0;
    GUEST_CALL(GiveZenny);
    return (call_GiveZenny_result){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_TakeZenny_result;
/* register form: generated wrapper: TakeZenny has no typed C interface yet */
static inline call_TakeZenny_result call_TakeZenny(u32 r0) {
    R0 = r0;
    GUEST_CALL(TakeZenny);
    return (call_TakeZenny_result){ R1, R2, R3, R4, R5, R6, R7 };
}

/* Give or take zenny from a map-script cutscene command.
 * Reads a 16-bit amount and an 8-bit mode from the script. Mode 1 takes zenny,
 * any other mode gives it. Returns the script pointer after the command's
 * data, before the 4-byte advance that the caller applies. */
static u32 give_or_take_zenny(u32 scriptPtr) {
    call_ReadMapScriptHalfword_result_CutsceneCmd_give_or_take_zenny amountRead = call_ReadMapScriptHalfword_CutsceneCmd_give_or_take_zenny(2, scriptPtr);
    u32 amount = amountRead.r4;

    call_ReadMapScriptByte_result_CutsceneCmd_give_or_take_zenny modeRead = call_ReadMapScriptByte_CutsceneCmd_give_or_take_zenny(1, amountRead.r7);
    u32 nextPtr;
    if (modeRead.r4 == 1)
        nextPtr = call_TakeZenny(amount).r7;
    else
        nextPtr = call_GiveZenny(amount).r7;

    return nextPtr;
}

/* CutsceneCmd_give_or_take_zenny: 08038362-08038386 THUMB, bn6f map_script_cutscene.s:6489
 *   inputs:  r7 r10 lr
 *   outputs: nz c v r0 r1 r2 r3 r4 r5 r6 r7 lr
 *   preserved: r5 */
Next CutsceneCmd_give_or_take_zenny(void) {
    u32 ptrAfterCall = give_or_take_zenny(R7);
    R7 = ptrAfterCall + 4;              /* add r7, #4 */
    SET_FLAGS_ADD(ptrAfterCall, 4);     /* ADDS sets C and V; the MOV below sets N and Z */
    SET_FLAGS_NZ(1);
    R0 = 1;                             /* mov r0, #1 */
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_give_or_take_bugfrags ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r7; } call_ReadMapScriptHalfword_result_CutsceneCmd_give_or_take_bugfrags;
/* register form: generated wrapper: ReadMapScriptHalfword has no typed C interface yet */
static inline call_ReadMapScriptHalfword_result_CutsceneCmd_give_or_take_bugfrags call_ReadMapScriptHalfword_CutsceneCmd_give_or_take_bugfrags(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptHalfword);
    return (call_ReadMapScriptHalfword_result_CutsceneCmd_give_or_take_bugfrags){ R4, R7 };
}

typedef struct { u32 r4, r7; } call_ReadMapScriptByte_result_CutsceneCmd_give_or_take_bugfrags;
/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_CutsceneCmd_give_or_take_bugfrags call_ReadMapScriptByte_CutsceneCmd_give_or_take_bugfrags(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_CutsceneCmd_give_or_take_bugfrags){ R4, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_GiveBugfrags_result;
/* register form: generated wrapper: GiveBugfrags has no typed C interface yet */
static inline call_GiveBugfrags_result call_GiveBugfrags(u32 r0) {
    R0 = r0;
    GUEST_CALL(GiveBugfrags);
    return (call_GiveBugfrags_result){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_TakeBugfrags_result;
/* register form: generated wrapper: TakeBugfrags has no typed C interface yet */
static inline call_TakeBugfrags_result call_TakeBugfrags(u32 r0) {
    R0 = r0;
    GUEST_CALL(TakeBugfrags);
    return (call_TakeBugfrags_result){ R1, R2, R3, R4, R5, R6, R7 };
}

/* CutsceneCmd_give_or_take_bugfrags (08038386): read a bugfrag amount and a mode
 * from the map script. Mode 1 takes bugfrags away, any other mode gives them.
 * Returns the script pointer r7 after the callee, before the +4 advance. */
static u32 cutscene_give_or_take_bugfrags(u32 script_ptr) {
    call_ReadMapScriptHalfword_result_CutsceneCmd_give_or_take_bugfrags amount_read =
        call_ReadMapScriptHalfword_CutsceneCmd_give_or_take_bugfrags(2, script_ptr);
    u32 amount = amount_read.r4;

    call_ReadMapScriptByte_result_CutsceneCmd_give_or_take_bugfrags mode_read =
        call_ReadMapScriptByte_CutsceneCmd_give_or_take_bugfrags(1, amount_read.r7);
    u32 mode = mode_read.r4;

    if (mode == 1) {
        call_TakeBugfrags_result take = call_TakeBugfrags(amount);
        return take.r7;
    }
    call_GiveBugfrags_result give = call_GiveBugfrags(amount);
    return give.r7;
}

/* CutsceneCmd_give_or_take_bugfrags: r7 = script pointer -> r7 + 4, r0 = 1.
 * The add r7, #4 sets C and V. The final mov r0, #1 sets N and Z. */
Next CutsceneCmd_give_or_take_bugfrags(void) {
    u32 script_ptr = cutscene_give_or_take_bugfrags(R7);
    SET_FLAGS_ADD(script_ptr, 4);   /* C and V from the advance */
    SET_FLAGS_NZ(1);                /* N and Z from the result r0 = 1 */
    R7 = script_ptr + 4;
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_give_or_take_chips ── */
/* Command layout: a 6-byte command, read at fixed offsets from the script pointer. */
enum {
    CHIP_CMD_MODE_OFFSET = 1,
    CHIP_CMD_CHIP_ID_OFFSET = 2,
    CHIP_CMD_CHIP_CODE_OFFSET = 4,
    CHIP_CMD_CHIP_COUNT_OFFSET = 5,
    CHIP_CMD_SIZE = 6,
};

/* Mode byte value that takes chips away; any other value gives them. */
enum {
    CHIP_MODE_TAKE = 1,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 value, script; } call_ReadMapScriptHalfword_result_CutsceneCmd_give_or_take_chips;
/* register form: generated wrapper: ReadMapScriptHalfword has no typed C interface yet */
static inline call_ReadMapScriptHalfword_result_CutsceneCmd_give_or_take_chips call_ReadMapScriptHalfword_CutsceneCmd_give_or_take_chips(u32 offset, u32 script) {
    R6 = offset;
    R7 = script;
    GUEST_CALL(ReadMapScriptHalfword);
    return (call_ReadMapScriptHalfword_result_CutsceneCmd_give_or_take_chips){ R4, R7 };
}

typedef struct { u32 value, script; } call_ReadMapScriptByte_result_CutsceneCmd_give_or_take_chips;
/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_CutsceneCmd_give_or_take_chips call_ReadMapScriptByte_CutsceneCmd_give_or_take_chips(u32 offset, u32 script) {
    R6 = offset;
    R7 = script;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_CutsceneCmd_give_or_take_chips){ R4, R7 };
}

typedef struct { u32 chip_out_1, chip_out_2, chip_out_3, chip_out_4, chip_out_5, chip_out_6, script; } call_GiveChips_result;
/* register form: generated wrapper: GiveChips has no typed C interface yet */
static inline call_GiveChips_result call_GiveChips(u32 chip_id, u32 chip_code, u32 chip_count) {
    R0 = chip_id;
    R1 = chip_code;
    R2 = chip_count;
    GUEST_CALL(GiveChips);
    return (call_GiveChips_result){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 chip_out_1, chip_out_2, chip_out_3, chip_out_4, script; } call_TakeChips_result;
/* register form: generated wrapper: TakeChips has no typed C interface yet */
static inline call_TakeChips_result call_TakeChips(u32 chip_id, u32 chip_code, u32 chip_count) {
    R0 = chip_id;
    R1 = chip_code;
    R2 = chip_count;
    GUEST_CALL(TakeChips);
    return (call_TakeChips_result){ R1, R2, R3, R4, R7 };
}

/* Script command: give chips to the player or take them away.
 * Returns the script pointer advanced past the command. */
static u32 give_or_take_chips(u32 script) {
    call_ReadMapScriptHalfword_result_CutsceneCmd_give_or_take_chips chip_id =
        call_ReadMapScriptHalfword_CutsceneCmd_give_or_take_chips(CHIP_CMD_CHIP_ID_OFFSET, script);
    call_ReadMapScriptByte_result_CutsceneCmd_give_or_take_chips chip_code =
        call_ReadMapScriptByte_CutsceneCmd_give_or_take_chips(CHIP_CMD_CHIP_CODE_OFFSET, chip_id.script);
    call_ReadMapScriptByte_result_CutsceneCmd_give_or_take_chips chip_count =
        call_ReadMapScriptByte_CutsceneCmd_give_or_take_chips(CHIP_CMD_CHIP_COUNT_OFFSET, chip_code.script);
    call_ReadMapScriptByte_result_CutsceneCmd_give_or_take_chips mode =
        call_ReadMapScriptByte_CutsceneCmd_give_or_take_chips(CHIP_CMD_MODE_OFFSET, chip_count.script);

    if (mode.value == CHIP_MODE_TAKE) {
        call_TakeChips_result taken = call_TakeChips(chip_id.value, chip_code.value, chip_count.value);
        script = taken.script;
    } else {
        call_GiveChips_result given = call_GiveChips(chip_id.value, chip_code.value, chip_count.value);
        script = given.script;
    }

    return script + CHIP_CMD_SIZE;
}

/* CutsceneCmd_give_or_take_chips(R7 = script pointer) -> R7 = next command. */
Next CutsceneCmd_give_or_take_chips(void) {
    R7 = give_or_take_chips(R7);
    R0 = 1; /* continue running the script */
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_give_or_take_navicust_programs ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r7; } call_ReadMapScriptHalfword_result_CutsceneCmd_give_or_take_navicust_programs;
/* register form: generated wrapper: ReadMapScriptHalfword has no typed C interface yet */
static inline call_ReadMapScriptHalfword_result_CutsceneCmd_give_or_take_navicust_programs call_ReadMapScriptHalfword_CutsceneCmd_give_or_take_navicust_programs(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptHalfword);
    return (call_ReadMapScriptHalfword_result_CutsceneCmd_give_or_take_navicust_programs){ R4, R7 };
}

typedef struct { u32 r4, r7; } call_ReadMapScriptByte_result_CutsceneCmd_give_or_take_navicust_programs;
/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_CutsceneCmd_give_or_take_navicust_programs call_ReadMapScriptByte_CutsceneCmd_give_or_take_navicust_programs(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_CutsceneCmd_give_or_take_navicust_programs){ R4, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_GiveNaviCustPrograms_result;
/* register form: generated wrapper: GiveNaviCustPrograms has no typed C interface yet */
static inline call_GiveNaviCustPrograms_result call_GiveNaviCustPrograms(u32 r0, u32 r1, u32 r2, u32 r5, u32 r7, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(GiveNaviCustPrograms);
    return (call_GiveNaviCustPrograms_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_TakeNaviCustPrograms_result;
/* register form: generated wrapper: TakeNaviCustPrograms has no typed C interface yet */
static inline call_TakeNaviCustPrograms_result call_TakeNaviCustPrograms(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(TakeNaviCustPrograms);
    return (call_TakeNaviCustPrograms_result){ R1, R2, R3, R4, R5, R6, R7 };
}

/* Read the script operands for the give/take NaviCust programs command:
 * a halfword, then two bytes, then an action byte (1 = take, else give).
 * Returns r7 after the chosen call (the caller advances the script pointer by 6). */
static u32 give_or_take_navicust_programs(u32 r5, u32 r7, u32 r9, u32 r11, u32 r12) {
    call_ReadMapScriptHalfword_result_CutsceneCmd_give_or_take_navicust_programs program_result = call_ReadMapScriptHalfword_CutsceneCmd_give_or_take_navicust_programs(2, r7);
    r7 = program_result.r7;
    u32 program_id = program_result.r4;

    call_ReadMapScriptByte_result_CutsceneCmd_give_or_take_navicust_programs arg1_result = call_ReadMapScriptByte_CutsceneCmd_give_or_take_navicust_programs(4, r7);
    r7 = arg1_result.r7;
    u32 arg1 = arg1_result.r4;

    call_ReadMapScriptByte_result_CutsceneCmd_give_or_take_navicust_programs arg2_result = call_ReadMapScriptByte_CutsceneCmd_give_or_take_navicust_programs(5, r7);
    r7 = arg2_result.r7;
    u32 arg2 = arg2_result.r4;

    call_ReadMapScriptByte_result_CutsceneCmd_give_or_take_navicust_programs action_result = call_ReadMapScriptByte_CutsceneCmd_give_or_take_navicust_programs(1, r7);
    r7 = action_result.r7;
    u32 take_flag = action_result.r4;

    if (take_flag == 1)
        return call_TakeNaviCustPrograms(program_id, arg1, arg2).r7;

    return call_GiveNaviCustPrograms(program_id, arg1, arg2, r5, r7, r9, r11, r12).r7;
}

/* Script command: give or take NaviCust programs, then advance the script pointer by 6.
 * The original's final MOV r0, #1 sets the N/Z flags; the ADDS sets C and V from r7 + 6. */
Next CutsceneCmd_give_or_take_navicust_programs(void) {
    u32 r7_after_call = give_or_take_navicust_programs(R5, R7, R9, R11, R12);
    SET_FLAGS_ADD(r7_after_call, 6);
    R7 = r7_after_call + 6;
    R0 = 1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_cutscene_run_or_end_secondary_continuous_map_script ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 result; u32 base; } call_ReadMapScriptByte_result_CutsceneCmd_cutscene_run_or_end_secondary_continuous_map_script;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_CutsceneCmd_cutscene_run_or_end_secondary_continuous_map_script call_ReadMapScriptByte_CutsceneCmd_cutscene_run_or_end_secondary_continuous_map_script(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_CutsceneCmd_cutscene_run_or_end_secondary_continuous_map_script){ result, (u32)(uintptr_t)base };
}

MapScriptWord map_script_word_at(u32 offset, u32 script);
typedef struct { u32 word; u32 first_byte; u32 script; } call_ReadMapScriptWord_result;
/* generated wrapper: ReadMapScriptWord calls its typed function map_script_word_at directly (C values, no guest registers) */
static inline call_ReadMapScriptWord_result call_ReadMapScriptWord_CutsceneCmd_cutscene_run_or_end_secondary_continuous_map_script(u32 offset, u32 script) {
    MapScriptWord result = map_script_word_at(offset, script);
    return (call_ReadMapScriptWord_result){ result.word, result.first_byte, script };
}

/* CutsceneCmd_cutscene_run_or_end_secondary_continuous_map_script: 08038412-0803843C THUMB, bn6f map_script_cutscene.s:6611
 *   inputs:  r7 (script cursor), lr
 *   outputs: nz c v r0 r3 r4 r6 r7 lr
 *
 * Reads the next map-script command byte. A value of 1 ends the secondary
 * continuous map script: its pointer is cleared and the 2-byte command is skipped.
 * Any other value starts it: the 4-byte script pointer that follows the command is
 * stored in eMapScriptState and the 6-byte command is skipped.
 * The final ADDS on the cursor sets C and V; MOVS r0, #1 sets N and Z. */

typedef struct {
    u32 r4;             /* value left in r4 */
    u32 r6;             /* value left in r6 */
    u32 r7;             /* script cursor after this command */
    u32 flags_src;      /* cursor before the final add, used for C/V */
    u32 flags_addend;   /* amount added to the cursor (6 or 2) */
} ScriptCursorResult;

static ScriptCursorResult run_or_end_secondary_continuous_map_script_CutsceneCmd_cutscene_run_or_end_secondary_continuous_map_script(u8 *cursor) {
    ScriptCursorResult out;
    call_ReadMapScriptByte_result_CutsceneCmd_cutscene_run_or_end_secondary_continuous_map_script cmd = call_ReadMapScriptByte_CutsceneCmd_cutscene_run_or_end_secondary_continuous_map_script(1, cursor);

    if (cmd.result == 1) {
        /* End of the secondary continuous map script: clear its pointer, skip 2 bytes */
        eMapScriptState.SecondaryContinuousMapScriptPtr = 0;
        out.r4 = 1;
        out.r6 = 1;
        out.r7 = cmd.base + 2;
        out.flags_src = cmd.base;
        out.flags_addend = 2;
        return out;
    }

    /* Start the secondary continuous map script: store its pointer, skip 6 bytes */
    call_ReadMapScriptWord_result script = call_ReadMapScriptWord_CutsceneCmd_cutscene_run_or_end_secondary_continuous_map_script(2, cmd.base);
    eMapScriptState.SecondaryContinuousMapScriptPtr = script.word;
    out.r4 = script.word;
    out.r6 = script.first_byte;
    out.r7 = script.script + 6;
    out.flags_src = script.script;
    out.flags_addend = 6;
    return out;
}

Next CutsceneCmd_cutscene_run_or_end_secondary_continuous_map_script(void) {
    ScriptCursorResult res = run_or_end_secondary_continuous_map_script_CutsceneCmd_cutscene_run_or_end_secondary_continuous_map_script(G(u8, R7));
    R3 = A_eMapScriptState;
    R4 = res.r4, R6 = res.r6, R7 = res.r7;
    R0 = 1;
    SET_FLAGS_ADD(res.flags_src, res.flags_addend);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_store_or_load_game_progress_buffer_maybe_803843c ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r7; } call_ReadMapScriptByte_result_CutsceneCmd_store_or_load_game_progress_buffer_maybe_803843c;
/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_CutsceneCmd_store_or_load_game_progress_buffer_maybe_803843c call_ReadMapScriptByte_CutsceneCmd_store_or_load_game_progress_buffer_maybe_803843c(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_CutsceneCmd_store_or_load_game_progress_buffer_maybe_803843c){ R4, R7 };
}

void store_game_progress(u32 slot);
/* generated wrapper: storeGameProgressToGameProgressBuffer_8035364 calls its typed function store_game_progress directly (C values, no guest registers) */
static inline void call_storeGameProgressToGameProgressBuffer_8035364(u32 slot) {
    store_game_progress(slot);
}

void copy_game_progress_byte(u32 save_offset);
/* generated wrapper: loadGameProgressFromGameProgressBuffer_8035354 calls its typed function copy_game_progress_byte directly (C values, no guest registers) */
static inline void call_loadGameProgressFromGameProgressBuffer_8035354(u32 save_offset) {
    copy_game_progress_byte(save_offset);
}

/* Cutscene script command: reads a 1-byte progress-slot ID and a 1-byte selector
 * from the map script, then either stores or loads game progress.
 * Selector == 0 -> store; otherwise -> load.
 * The game-state pointer and the toolkit address are returned to the caller;
 * the store/load routine leaves its own results behind, and the script position
 * is advanced past the command. */

enum {
    PROGRESS_SLOT_SCRIPT_OFFSET = 2,   /* script byte offset of the progress-slot ID */
    SELECTOR_SCRIPT_OFFSET = 1,        /* script byte offset of the selector */
    PROGRESS_CMD_LENGTH = 3,           /* bytes this command occupies in the script */
};

typedef struct {
    u32 game_state_addr;   /* game state pointer read from the toolkit */
    u32 toolkit_addr;      /* address of the toolkit */
} ProgressCmdResult;

static ProgressCmdResult execute_progress_cmd(u32 script_pos) {
    GameState *game_state_addr = eToolkit.GameStatePtr;

    /* Read the progress-slot ID from the script */
    call_ReadMapScriptByte_result_CutsceneCmd_store_or_load_game_progress_buffer_maybe_803843c slot_read =
        call_ReadMapScriptByte_CutsceneCmd_store_or_load_game_progress_buffer_maybe_803843c(PROGRESS_SLOT_SCRIPT_OFFSET, script_pos);
    u32 progress_slot = slot_read.r4;

    /* Read the selector: 0 = store, nonzero = load */
    u32 selector = call_ReadMapScriptByte_CutsceneCmd_store_or_load_game_progress_buffer_maybe_803843c(SELECTOR_SCRIPT_OFFSET, slot_read.r7).r4;

    if (selector == 0) {
        call_storeGameProgressToGameProgressBuffer_8035364(progress_slot);
    } else {
        call_loadGameProgressFromGameProgressBuffer_8035354(progress_slot);
    }

    return (ProgressCmdResult){
        .game_state_addr = (u32)(uintptr_t)game_state_addr,
        .toolkit_addr = A_eToolkit,
    };
}

/* 0803843C: r7 = script pos -> r2 r3 r4 r5 r7, nz */
Next CutsceneCmd_store_or_load_game_progress_buffer_maybe_803843c(void) {
    ProgressCmdResult res = execute_progress_cmd(R7);
    R2 = res.game_state_addr;
    R3 = res.toolkit_addr;
    R7 += PROGRESS_CMD_LENGTH;  /* advance past this command's script bytes */
    SET_FLAGS_NZ(1);  /* result 1: Z=0, N=0 */
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_flag_cmd_8038466 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 operand, script_ptr;
} call_ReadMapScriptByte_result_CutsceneCmd_flag_cmd_8038466;

/* register form: generated wrapper: ReadMapScriptByte has no typed C interface yet */
static inline call_ReadMapScriptByte_result_CutsceneCmd_flag_cmd_8038466 call_ReadMapScriptByte_CutsceneCmd_flag_cmd_8038466(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptByte);
    return (call_ReadMapScriptByte_result_CutsceneCmd_flag_cmd_8038466){ R4, R7 };
}

typedef struct {
    u32 flag_mask, flag_address, flag_value, context, script_ptr;
} call_testSetClearFlags_803553c_result;

/* register form: generated wrapper: testSetClearFlags_803553c has no typed C interface yet */
static inline call_testSetClearFlags_803553c_result call_testSetClearFlags_803553c(void) {
    GUEST_CALL(testSetClearFlags_803553c);
    return (call_testSetClearFlags_803553c_result){ R1, R3, R4, R5, R7 };
}

typedef struct {
    u32 flag_mask, flag_address, flag_value, context, script_ptr;
} call_clearSetFlags_80355a8_result;

/* register form: generated wrapper: clearSetFlags_80355a8 has no typed C interface yet */
static inline call_clearSetFlags_80355a8_result call_clearSetFlags_80355a8(void) {
    GUEST_CALL(clearSetFlags_80355a8);
    return (call_clearSetFlags_80355a8_result){ R1, R3, R4, R5, R7 };
}

enum {
    FLAG_CMD_OPERAND_OFFSET = 1,
    FLAG_CMD_SIZE = 2
};

/* Synchronize derived story flags for a zero operand, or reset them otherwise. */
static u32 run_flag_cmd(u32 script_ptr, u32 *flag_value) {
    u32 operand = call_ReadMapScriptByte_CutsceneCmd_flag_cmd_8038466(
        FLAG_CMD_OPERAND_OFFSET, script_ptr).operand;

    if (operand == 0) {
        call_testSetClearFlags_803553c_result sync = call_testSetClearFlags_803553c();
        *flag_value = sync.flag_value;
        script_ptr = sync.script_ptr;
    } else {
        call_clearSetFlags_80355a8_result reset = call_clearSetFlags_80355a8();
        *flag_value = reset.flag_value;
        script_ptr = reset.script_ptr;
    }

    return script_ptr + FLAG_CMD_SIZE;
}

Next CutsceneCmd_flag_cmd_8038466(void) {
    u32 flag_value;
    R7 = run_flag_cmd(R7, &flag_value);
    R4 = flag_value;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_add_request_range ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
MapScriptHalfword read_map_script_halfword(const u8 *operand);
typedef struct { u32 value; u8 *script_cursor; } call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_add_request_range;
/* generated wrapper: ReadMapScriptHalfword calls its typed function read_map_script_halfword directly (C values, no guest registers) */
static inline call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_add_request_range call_ReadMapScriptHalfword_MapScriptCutsceneCmd_add_request_range(u32 r6, u8 *r7) {
    MapScriptHalfword result = read_map_script_halfword(G(u8, (u32)(uintptr_t)r7 + r6));
    return (call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_add_request_range){ result.halfword, r7 };
}

u8 read_map_script_byte(u8 *base, u32 offset);
typedef struct { u32 value; u8 *script_cursor; } call_ReadMapScriptByte_result_MapScriptCutsceneCmd_add_request_range;
/* generated wrapper: ReadMapScriptByte calls its typed function read_map_script_byte directly (C values, no guest registers) */
static inline call_ReadMapScriptByte_result_MapScriptCutsceneCmd_add_request_range call_ReadMapScriptByte_MapScriptCutsceneCmd_add_request_range(u32 offset, u8 *base) {
    u32 result = read_map_script_byte(base, offset);
    return (call_ReadMapScriptByte_result_MapScriptCutsceneCmd_add_request_range){ result, base };
}

typedef struct { u32 result_a, result_b, result_c; u8 *script_cursor; } call_reqBBS_addRequest_813F9A0_result;
/* register form: generated wrapper: reqBBS_addRequest_813F9A0 has no typed C interface yet */
static inline call_reqBBS_addRequest_813F9A0_result call_reqBBS_addRequest_813F9A0(u32 r0) {
    R0 = r0;
    GUEST_CALL(reqBBS_addRequest_813F9A0);
    return (call_reqBBS_addRequest_813F9A0_result){ R1, R2, R3, G(u8, R7) };
}

enum {
    REQUEST_COUNT_OPERAND_OFFSET = 3,   /* the count byte sits 3 bytes into the command */
    REQUEST_RANGE_CMD_SIZE = 4,         /* the whole command is 4 bytes: skip it */
};

/* MapScriptCutsceneCmd_add_request_range.
 * Script operands: a halfword (first request id) and a byte (count).
 * Queues `count` requests starting at the first id, then skips the
 * 4 bytes of the command. The loop runs at least once: a count of 0
 * still queues one request.
 */
typedef struct {
    u32 last_result_a, last_result_b, last_result_c;   /* the last request's result words */
    u32 remaining;                                     /* final counter */
    u32 script_cursor;                                 /* advanced cursor */
} RequestRangeResult;

static RequestRangeResult queue_request_range(u8 *cursor) {
    RequestRangeResult out;
    call_ReadMapScriptHalfword_result_MapScriptCutsceneCmd_add_request_range first = call_ReadMapScriptHalfword_MapScriptCutsceneCmd_add_request_range(1, cursor);
    u32 first_id = first.value;
    cursor = first.script_cursor;

    call_ReadMapScriptByte_result_MapScriptCutsceneCmd_add_request_range count = call_ReadMapScriptByte_MapScriptCutsceneCmd_add_request_range(REQUEST_COUNT_OPERAND_OFFSET, cursor);
    cursor = count.script_cursor;

    /* The counter runs down once per request; the id goes up by one each time. */
    u32 remaining = count.value;
    u32 id = first_id;
    call_reqBBS_addRequest_813F9A0_result last;
    do {
        last = call_reqBBS_addRequest_813F9A0(id);
        cursor = last.script_cursor;
        id++;
    } while (remaining-- > 1);

    out.last_result_a = last.result_a;
    out.last_result_b = last.result_b;
    out.last_result_c = last.result_c;
    out.remaining = remaining;
    out.script_cursor = (u32)(uintptr_t)cursor + REQUEST_RANGE_CMD_SIZE;   /* skip the rest of the command's operands */
    return out;
}

/* MapScriptCutsceneCmd_add_request_range: takes the script cursor as its argument.
 * Returns the last request's result words, the final counter and the advanced cursor.
 * The result is always 1, so N=0 and Z=0. */
Next MapScriptCutsceneCmd_add_request_range(void) {
    RequestRangeResult out = queue_request_range(G(u8, R7));
    R1 = out.last_result_a;
    R2 = out.last_result_b;
    R3 = out.last_result_c;
    R4 = out.remaining;
    R7 = out.script_cursor;
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── MapScriptCutsceneCmd_rush_food_cmd_80384A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CheckKeyItemResult check_key_item_CheckKeyItem(u32 keyIndex, Toolkit *toolkit);
typedef struct { u32 value; bool z; } call_CheckKeyItem_result_MapScriptCutsceneCmd_rush_food_cmd_80384A8;
/* generated wrapper: CheckKeyItem calls its typed function check_key_item_CheckKeyItem directly (C values, no guest registers) */
static inline call_CheckKeyItem_result_MapScriptCutsceneCmd_rush_food_cmd_80384A8 call_CheckKeyItem_MapScriptCutsceneCmd_rush_food_cmd_80384A8(u32 keyIndex) {
    CheckKeyItemResult result = check_key_item_CheckKeyItem(keyIndex, &eToolkit);
    return (call_CheckKeyItem_result_MapScriptCutsceneCmd_rush_food_cmd_80384A8){ result.r1, result.r0 == 0 };
}

typedef struct { u32 r4, r6; } call_ReadMapScriptWord_result_MapScriptCutsceneCmd_rush_food_cmd_80384A8;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_MapScriptCutsceneCmd_rush_food_cmd_80384A8 call_ReadMapScriptWord_MapScriptCutsceneCmd_rush_food_cmd_80384A8(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_MapScriptCutsceneCmd_rush_food_cmd_80384A8){ R4, R6 };
}

/* MapScriptCutsceneCmd_rush_food_cmd_80384A8: 080384A8-080384D0 THUMB, bn6f map_script_cutscene.s:6728 */

#define KEY_ITEM_RUSH_FOOD 0x2C
#define COMMAND_SIZE_MapScriptCutsceneCmd_rush_food_cmd_80384A8       8   /* size of this script command in bytes */
#define READ_WORD_LENGTH   4

/* Result of one step: the new script cursor (r7), the r1 value the original
 * leaves behind, and the operands of the final ADDS whose N/Z/C/V the
 * original leaves behind. */
typedef struct {
    u32 script_ptr;
    u32 r1;
    u32 flags_lhs;
    u32 flags_rhs;
} RushFoodStep;

/* If the player has Rush Food and presses A, read the script word that follows
 * this command and continue there. Otherwise skip the 8-byte command. */
static RushFoodStep rush_food_cutscene_step(u32 script_ptr) {
    RushFoodStep step;
    call_CheckKeyItem_result_MapScriptCutsceneCmd_rush_food_cmd_80384A8 key = call_CheckKeyItem_MapScriptCutsceneCmd_rush_food_cmd_80384A8(KEY_ITEM_RUSH_FOOD);
    bool a_pressed = false;

    if (key.z) {
        /* No Rush Food: the original branches to .done with r1 from CheckKeyItem. */
        step.r1 = key.value;
    } else {
        /* Has Rush Food: the original reads the joypad and leaves r1 = JOYPAD_A. */
        Joypad *joypad = eToolkit.JoypadPtr;
        u32 pressed = joypad->Pressed;
        step.r1 = JOYPAD_A;
        a_pressed = (pressed & JOYPAD_A) != 0;
    }

    if (a_pressed) {
        /* Read the script word at the cursor and continue from it. */
        call_ReadMapScriptWord_result_MapScriptCutsceneCmd_rush_food_cmd_80384A8 word = call_ReadMapScriptWord_MapScriptCutsceneCmd_rush_food_cmd_80384A8(READ_WORD_LENGTH, script_ptr);
        step.script_ptr = word.r4;
        step.flags_lhs = word.r4;   /* mov r7, r4 sets flags from r4 + 0 */
        step.flags_rhs = 0;
    } else {
        /* Skip this command: advance the cursor by 8 bytes. */
        step.script_ptr = script_ptr + COMMAND_SIZE_MapScriptCutsceneCmd_rush_food_cmd_80384A8;
        step.flags_lhs = script_ptr;
        step.flags_rhs = COMMAND_SIZE_MapScriptCutsceneCmd_rush_food_cmd_80384A8;
    }
    return step;
}

/* sub_80384A8: r7 = script cursor; returns r0 = 1, r7 updated, r1 and flags as the original leaves them. */
Next MapScriptCutsceneCmd_rush_food_cmd_80384A8(void) {
    RushFoodStep step = rush_food_cutscene_step(R7);
    R7 = step.script_ptr;
    R1 = step.r1;
    R0 = 1;
    SET_FLAGS_ADD(step.flags_lhs, step.flags_rhs);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_set_beast_out_counter_to_3 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3; } call_SetBeastOutCounterTo3_result;
/* register form: generated wrapper: SetBeastOutCounterTo3 has no typed C interface yet */
static inline call_SetBeastOutCounterTo3_result call_SetBeastOutCounterTo3(void) {
    GUEST_CALL(SetBeastOutCounterTo3);
    return (call_SetBeastOutCounterTo3_result){ R1, R2, R3 };
}

/* Cutscene command: reset the Beast Out counter to 3 (via SetBeastOutCounterTo3),
 * then advance the cutscene script counter (r7) by one.
 * Returns the new script counter. */
static u32 cutscene_cmd_set_beast_out_counter_to_3(u32 script_counter) {
    call_SetBeastOutCounterTo3();   /* r1-r3 are left as the callee set them */
    return script_counter + 1;
}

/* CutsceneCmd_set_beast_out_counter_to_3(r7 = script counter, lr) -> r7, r0 = 1.
 * Flags: C and V come from the ADDS of r7 + 1; N and Z come from the MOVS r0, #1 that follows it. */
Next CutsceneCmd_set_beast_out_counter_to_3(void) {
    u32 old_counter = R7;
    R7 = cutscene_cmd_set_beast_out_counter_to_3(old_counter);
    SET_FLAGS_ADD(old_counter, 1);  /* C and V from the add */
    SET_FLAGS_NZ(1);                /* N and Z from mov r0, #1 (C and V unchanged) */
    R0 = 1;
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_jump_if_req_bbs_master_rank ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 rank;   /* the player's Request BBS rank */
    u32 aux1;   /* other result register, not used by this command */
    u32 aux4;   /* other result register, not used by this command */
    u32 aux5;   /* other result register, not used by this command */
    u32 aux6;   /* other result register, not used by this command */
    u32 aux7;   /* other result register, not used by this command */
} call_reqBBS_getRequestBBSRank_result;
/* register form: generated wrapper: reqBBS_getRequestBBSRank has no typed C interface yet */
static inline call_reqBBS_getRequestBBSRank_result call_reqBBS_getRequestBBSRank(void) {
    GUEST_CALL(reqBBS_getRequestBBSRank);
    return (call_reqBBS_getRequestBBSRank_result){ R0, R1, R4, R5, R6, R7 };
}

typedef struct {
    u32 word;     /* the 32-bit word read from the script stream */
    u32 cursor;   /* the script cursor after the read */
} call_ReadMapScriptWord_result_CutsceneCmd_jump_if_req_bbs_master_rank;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_CutsceneCmd_jump_if_req_bbs_master_rank call_ReadMapScriptWord_CutsceneCmd_jump_if_req_bbs_master_rank(u32 skipBytes, u32 scriptCursor) {
    R6 = skipBytes;
    R7 = scriptCursor;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_CutsceneCmd_jump_if_req_bbs_master_rank){ R4, R6 };
}

#define REQUEST_BBS_MASTER_RANK 4
#define CUTSCENE_CMD_SIZE       8   /* bytes in one cutscene command, skipped when not jumping */

/* Cutscene command: jump if the Request BBS rank is Master.
 * At Master rank, the script position becomes the word stored after the
 * command's first 32-bit word (the jump target). Otherwise the 8-byte command is skipped.
 * Returns the new script position. */
static u32 jump_if_request_bbs_master_rank(u32 scriptPos) {
    if (call_reqBBS_getRequestBBSRank().rank == REQUEST_BBS_MASTER_RANK)
        return call_ReadMapScriptWord_CutsceneCmd_jump_if_req_bbs_master_rank(sizeof(u32), scriptPos).word;

    return scriptPos + CUTSCENE_CMD_SIZE;
}

/* CutsceneCmd_jump_if_req_bbs_master_rank(r7 = script position) -> r7 */
Next CutsceneCmd_jump_if_req_bbs_master_rank(void) {
    R7 = jump_if_request_bbs_master_rank(R7);
    R0 = 1;             /* both paths return 1 */
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── CutsceneCmd_if_in_real_world_jump_else_jump ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r6; } call_ReadMapScriptWord_result_CutsceneCmd_if_in_real_world_jump_else_jump;
/* register form: generated wrapper: ReadMapScriptWord has no typed C interface yet */
static inline call_ReadMapScriptWord_result_CutsceneCmd_if_in_real_world_jump_else_jump call_ReadMapScriptWord_CutsceneCmd_if_in_real_world_jump_else_jump(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(ReadMapScriptWord);
    return (call_ReadMapScriptWord_result_CutsceneCmd_if_in_real_world_jump_else_jump){ R4, R6 };
}

/* Cutscene command result: carry on with the next command. */
enum { CUTSCENE_CMD_CONTINUE_CutsceneCmd_if_in_real_world_jump_else_jump = 1 };

/* Offsets of the two jump destinations within the command's arguments. */
enum {
    REAL_WORLD_DESTINATION = 4,
    INTERNET_DESTINATION = 8
};

/* Cutscene command: jump to one script address if the player is in the real
 * world, or to another if they are on the Internet.
 * Returns the new script position. */
static u32 jump_by_world(u32 script) {
    GameState *game_state = eToolkit.GameStatePtr;
    u32 map_group = game_state->MapGroup;
    u32 destination_offset;

    if (map_group < INTERNET_MAP_GROUP_START)
        destination_offset = REAL_WORLD_DESTINATION;
    else
        destination_offset = INTERNET_DESTINATION;

    return call_ReadMapScriptWord_CutsceneCmd_if_in_real_world_jump_else_jump(destination_offset, script).r4;
}

/* CutsceneCmd_if_in_real_world_jump_else_jump(r7 = script) -> r0, r7 = new script */
Next CutsceneCmd_if_in_real_world_jump_else_jump(void) {
    R7 = jump_by_world(R7);
    R0 = CUTSCENE_CMD_CONTINUE_CutsceneCmd_if_in_real_world_jump_else_jump;
    SET_FLAGS_ADD(R7, 0);   /* mov r7, r4 clears C and V */
    SET_FLAGS_NZ(R0);       /* mov r0, #1 sets N and Z */
    RETURN_TO_CALLER();
}

/* ── RunCutscene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r5, r10, r11; } call_RunCutsceneCameraCommand_result;
/* register form: generated wrapper: RunCutsceneCameraCommand has no typed C interface yet */
static inline call_RunCutsceneCameraCommand_result call_RunCutsceneCameraCommand(u32 r3) {
    R3 = r3;
    GUEST_CALL(RunCutsceneCameraCommand);
    return (call_RunCutsceneCameraCommand_result){ R0, R5, R10, R11 };
}

typedef struct { u32 r5; bool z, n, c; } call_TryCutsceneSkip_result;
/* register form: generated wrapper: TryCutsceneSkip has no typed C interface yet */
static inline call_TryCutsceneSkip_result call_TryCutsceneSkip(void) {
    GUEST_CALL(TryCutsceneSkip);
    return (call_TryCutsceneSkip_result){ R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG() };
}

typedef struct { u32 r1; bool c; } call_ClearCutsceneFlag_result_RunCutscene;
/* register form: generated wrapper: ClearCutsceneFlag has no typed C interface yet */
static inline call_ClearCutsceneFlag_result_RunCutscene call_ClearCutsceneFlag_RunCutscene(u32 r0, CutsceneState *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(ClearCutsceneFlag);
    return (call_ClearCutsceneFlag_result_RunCutscene){ R1, CARRY_FLAG() };
}

/* register form: Cutscene command handlers share a register-based interpreter
 * context and advance the script cursor in R7. The camera command also takes
 * the R3 value left by the last handler. */
static bool execute_cutscene_command(u32 handler) {
    R0 = handler;
    GUEST_CALL_ADDR(handler);
    return ZERO_FLAG();
}

/* register form: The indirect handlers share R4-R8 and R12 across commands
 * and scripts. Preserve the caller's registers around the entire interpreter. */
static void run_cutscene(void) {
    u32 saved4 = R4;
    u32 saved5 = R5;
    u32 saved6 = R6;
    u32 saved7 = R7;
    u32 saved8 = R8;
    u32 saved12 = R12;

    R4 = saved8;
    R5 = LD32(A_eToolkit + oToolkit_CutsceneStatePtr);
    ST8(R5 + oCutsceneState_WhichCutsceneScript, 0);

    /* Run each script until a command signals that it should yield. */
    R8 = oCutsceneState_CutsceneScriptPos;
    do {
        R12 = A_CutsceneCommandJumptable;
        R7 = LD32(R5 + R8);

        for (;;) {
            R6 = R12;
            u32 opcode = LD8(R7);
            u32 handler = LD32(R6 + opcode * 4);

            if (execute_cutscene_command(handler))
                break;
        }

        u32 scriptIndex = LD8(R5 + oCutsceneState_WhichCutsceneScript);
        ST8(R5 + oCutsceneState_WhichCutsceneScript, scriptIndex + 1);

        /* Keep the sentinel if a command replaced this script's position. */
        R1 = LD32(R5 + R8);
        if (R1 != CUTSCENE_SCRIPT_UNK_MAGIC_SCRIPT_VALUE_0x1)
            ST32(R5 + R8, R7);

        R8 += 4;
    } while ((s32)R8 <= oCutsceneState_CutsceneScriptPos4);

    CutsceneState *state = G(CutsceneState, R5);
    if (LD32((u32)(uintptr_t)state + oCutsceneState_CutsceneCameraScriptPtr) != 0) {
        u32 active = call_RunCutsceneCameraCommand(R3).r0;
        ST8((u32)(uintptr_t)state + oCutsceneState_CutsceneCameraScriptActive, active);
    }

    if (!call_TryCutsceneSkip().z) {
        u32 skipScript = LD32((u32)(uintptr_t)state + oCutsceneState_CutsceneScriptAfterCutsceneSkip);

        if (skipScript != 0) {
            /* Switch to the post-skip script and resume all four scripts. */
            ST32((u32)(uintptr_t)state + oCutsceneState_CutsceneScriptPos, skipScript);
            ST32((u32)(uintptr_t)state + oCutsceneState_CutsceneScriptAfterCutsceneSkip, 0);

            call_ClearCutsceneFlag_RunCutscene(CUTSCENE_FLAG_SCRIPT_1_PAUSED, state);
            call_ClearCutsceneFlag_RunCutscene(CUTSCENE_FLAG_SCRIPT_2_PAUSED, state);
            call_ClearCutsceneFlag_RunCutscene(CUTSCENE_FLAG_SCRIPT_3_PAUSED, state);
            call_ClearCutsceneFlag_RunCutscene(CUTSCENE_FLAG_SCRIPT_4_PAUSED, state);
            call_ClearCutsceneFlag_RunCutscene(CUTSCENE_FLAG_SCRIPT_1_PAUSED_LONG, state);
            call_ClearCutsceneFlag_RunCutscene(CUTSCENE_FLAG_SCRIPT_2_PAUSED_LONG, state);
            call_ClearCutsceneFlag_RunCutscene(CUTSCENE_FLAG_SCRIPT_3_PAUSED_LONG, state);
            call_ClearCutsceneFlag_RunCutscene(CUTSCENE_FLAG_SCRIPT_4_PAUSED_LONG, state);
        }
    }

    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    R8 = saved8;
    R12 = saved12;
}

Next RunCutscene(void) {
    run_cutscene();
    RETURN_TO_CALLER();
}

/* ── SetCutsceneFlag ── */
/* Width of the cutscene flag word in bits. */
enum { CUTSCENE_FLAG_WORD_BITS = 32 };

/* Set bit `flag_index` (taken modulo 256, as the ARM register shift does) in the
 * cutscene state's flag word. Shifts of 32 or more produce 0, so the flag word
 * is left unchanged for those indices. */
void set_cutscene_flag_bit(CutsceneState *state, u32 flag_index) {
    u32 bit_shift = flag_index & 0xFF;
    u32 flag_bit = (bit_shift < CUTSCENE_FLAG_WORD_BITS) ? (1u << bit_shift) : 0;
    state->CutsceneFlags |= flag_bit;
}

/* SetCutsceneFlag: 080385C0 (flag index in r0, cutscene state in r5). The flags
 * are clobbered; r1 is preserved and no results are returned. */
Next SetCutsceneFlag(void) {
    set_cutscene_flag_bit(G(CutsceneState, R5), R0);
    RETURN_TO_CALLER();
}

/* ── ClearCutsceneFlag ── */
/* Clear one flag bit in the cutscene state's flags word.
 * Only the low byte of the bit index counts; indices of 32 or more clear nothing. */
static void clear_cutscene_flag(u32 cutsceneState, u32 flagIndex) {
    u32 bit = flagIndex & 0xFF;
    u32 mask = bit < 32 ? 1u << bit : 0;
    u32 flags = LD32(cutsceneState + oCutsceneState_CutsceneFlags);

    ST32(cutsceneState + oCutsceneState_CutsceneFlags, flags & ~mask);
}

/* ClearCutsceneFlag(r0 = flag bit index, r5 = cutscene state); r1 is preserved */
Next ClearCutsceneFlag(void) {
    clear_cutscene_flag(R5, R0);
    RETURN_TO_CALLER();
}

/* ── TestCutsceneFlag ── */
/* Test one flag in the cutscene's flag word.
 * Returns the flag's bit if it is set, else 0. Only the low byte of the flag
 * number counts, and numbers from 32 up match no bit. */
static u32 test_cutscene_flag(u32 flag_number, u32 cutscene_state) {
    u32 shift = flag_number & 0xFF;
    u32 flag_bit = shift < 32 ? (u32)1 << shift : 0;

    return LD32(cutscene_state + oCutsceneState_CutsceneFlags) & flag_bit;
}

/* TestCutsceneFlag(r0 = flag number, r5 = cutscene state) -> Z clear if the flag is set */
Next TestCutsceneFlag(void) {
    u32 masked = test_cutscene_flag(R0, R5);
    SET_FLAGS_NZ(masked);
    RETURN_TO_CALLER();
}
