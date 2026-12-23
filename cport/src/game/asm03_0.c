/*
 * asm03_0.c: readable functions of bn6f asm03_0.s, up to 0x080299B6, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_findTargetablePanelInOffsets_8026450 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_object_getFrontDirection_result;
/* register form: generated wrapper: object_getFrontDirection has no typed C interface yet */
static inline call_object_getFrontDirection_result call_object_getFrontDirection(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_getFrontDirection);
    return (call_object_getFrontDirection_result){ R0, R1 };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7; } call_object_checkEnemyOrAllyPanel_800E680_result;
/* register form: generated wrapper: object_checkEnemyOrAllyPanel_800E680 has no typed C interface yet */
static inline call_object_checkEnemyOrAllyPanel_800E680_result call_object_checkEnemyOrAllyPanel_800E680(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_checkEnemyOrAllyPanel_800E680);
    return (call_object_checkEnemyOrAllyPanel_800E680_result){ R0, R2, R3, R4, R5, R6, R7 };
}

/* Sentinel that ends the (dx, dy) offset table at the candidate pointer. */
#define END_OF_LIST 0x7F
/* Valid offsets after the facing mirror: columns 0..6, rows 0..3. */
#define GRID_X_MAX 6
#define GRID_Y_MAX 3

/* keep_rN == 0xFFFFFFFF: rN still holds what the last call left in it;
 * keep_rN == 0: use rN. The adapter selects between the two without branching. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r2;
    u32 keep_r1;
    u32 keep_r2;
} FindPanelResult;

/* Scans the (dx, dy) offset table for a panel that passes the enemy/ally check.
 * Offsets are mirrored by the unit's facing; x must stay in 0..GRID_X_MAX,
 * y in 0..GRID_Y_MAX, and column * facing must not exceed range * facing.
 * Returns the first matching column and row, or column 0 if none matches. */
static FindPanelResult find_targetable_panel(u32 x_offset, u32 y_offset, u32 table,
                                             u32 unit, u32 range) {
    FindPanelResult res;
    u32 facing = call_object_getFrontDirection(unit).r0;

    /* Scratch values the loop leaves in r1 and r2 (the original's temporaries). */
    u32 scratch_r1 = 0, scratch_r2 = 0;
    bool r1_is_scratch = false, r2_is_scratch = false;

    for (u32 p = table; ; p += 2) {
        s32 dx = LDS8(p);
        if (dx == END_OF_LIST)
            break;

        u32 col = dx * facing + x_offset;
        r2_is_scratch = true;
        scratch_r2 = x_offset;
        if (col < 0 || col > GRID_X_MAX)
            continue;

        r1_is_scratch = true;
        scratch_r1 = col * facing;
        r2_is_scratch = true;
        scratch_r2 = range * facing;
        if ((s32)(col * facing) > (s32)(range * facing))
            continue;

        s32 dy = LDS8(p + 1);
        r2_is_scratch = true;
        scratch_r2 = y_offset;
        u32 row = dy + y_offset;
        r1_is_scratch = true;
        scratch_r1 = row;
        if (row < 0 || row > GRID_Y_MAX)
            continue;

        if (call_object_checkEnemyOrAllyPanel_800E680(col, row, unit).r0 != 0) {
            res.r0 = col;
            res.r1 = row;
            res.r2 = 0;
            res.keep_r1 = 0;
            res.keep_r2 = 0xFFFFFFFFu;  /* r2 is left by the callee */
            return res;
        }
        r2_is_scratch = false;          /* the callee left its own r2 */
    }

    res.r0 = 0;
    res.r1 = scratch_r1;
    res.r2 = scratch_r2;
    res.keep_r1 = r1_is_scratch ? 0 : 0xFFFFFFFFu;
    res.keep_r2 = r2_is_scratch ? 0 : 0xFFFFFFFFu;
    return res;
}

/* battle_findTargetablePanelInOffsets_8026450(r0 = x offset, r1 = y offset, r2 = table, r5 = unit, r6 = range) -> r0 r1 r2 */
Next battle_findTargetablePanelInOffsets_8026450(void) {
    FindPanelResult res = find_targetable_panel(R0, R1, R2, R5, R6);
    R0 = res.r0;
    /* Keep r1/r2 as the last call left them unless the loop wrote its own value. */
    R1 = (R1 & res.keep_r1) | (res.r1 & ~res.keep_r1);
    R2 = (R2 & res.keep_r2) | (res.r2 & ~res.keep_r2);
    RETURN_TO_CALLER();
}

/* ── battle_scanPanelOffsetPattern ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
typedef struct { u32 facing_multiplier; u32 direction_flip; } call_object_getFrontDirection_result_battle_scanPanelOffsetPattern;
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline call_object_getFrontDirection_result_battle_scanPanelOffsetPattern call_object_getFrontDirection_battle_scanPanelOffsetPattern(BattleObject *obj) {
    FrontDirection result = front_direction_of(obj);
    return (call_object_getFrontDirection_result_battle_scanPanelOffsetPattern){ result.facing_multiplier, result.direction_flip };
}

u32 check_enemy_or_ally_panel_object_checkEnemyOrAllyPanel_800E680(u32 x, u32 y, BattleObject *obj);
/* generated wrapper: object_checkEnemyOrAllyPanel_800E680 calls its typed function check_enemy_or_ally_panel_object_checkEnemyOrAllyPanel_800E680 directly (C values, no guest registers) */
static inline u32 call_object_checkEnemyOrAllyPanel_800E680_battle_scanPanelOffsetPattern(u32 x, u32 y, BattleObject *obj) {
    return check_enemy_or_ally_panel_object_checkEnemyOrAllyPanel_800E680(x, y, obj);
}

typedef struct { u32 r0, r2, r3, r4, r5, r6; } call_sub_8026510_result;
/* register form: generated wrapper: sub_8026510 has no typed C interface yet */
static inline call_sub_8026510_result call_sub_8026510(u32 r0, u32 r1, u32 r2, u32 r3, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R5 = r5;
    GUEST_CALL(sub_8026510);
    return (call_sub_8026510_result){ R0, R2, R3, R4, R5, R6 };
}

/* Result of battle_scanPanelOffsetPattern: the matched panel column and row.
 * The original returns r0 = 0 when nothing matched, so x is 0 on a miss.
 * On a miss, y holds whatever r1 last held in the original (see below). */

/* Walk a pattern of (dx, dy) byte pairs, relative to the start panel and mirrored by the
 * object's facing direction, until the 0x7F terminator. Return the first panel that is inside
 * the field and passes both the enemy/ally panel check and the follow-up check. */
PanelScanResult_battle_scanPanelOffsetPattern scan_panel_offset_pattern(u32 start_x, u32 start_y, u32 pattern,
                                                 u32 saved_r6, u32 saved_r7, BattleObject *object) {
    /* object_getFrontDirection clobbers r1, and the original then keeps that value
     * in r1 until a later step overwrites it. */
    call_object_getFrontDirection_result_battle_scanPanelOffsetPattern front = call_object_getFrontDirection_battle_scanPanelOffsetPattern(object);
    u32 dir = front.facing_multiplier;                 /* +1 or -1 depending on facing */
    u32 leftover_y = front.direction_flip;          /* r1 as the original leaves it on a miss */
    u32 limit = saved_r6 * dir;         /* upper bound for column * dir */

    for (u32 p = pattern; (s32)LDS8(p) != 0x7F; p += 2) {
        /* Column: must be on the 7-wide field. */
        u32 col = (u32)(s32)LDS8(p) * dir + start_x;
        if ((s32)col < 0 || (s32)col > 6)
            continue;

        /* Column scaled by facing must not pass the caller's bound. */
        leftover_y = col * dir;
        if ((s32)leftover_y > (s32)limit)
            continue;

        /* Row: must be on the 4-high field. */
        u32 row = (u32)(s32)LDS8(p + 1) + start_y;
        leftover_y = row;
        if ((s32)row < 0 || (s32)row > 3)
            continue;

        /* The panel must be an enemy or ally panel, and the second check must pass too. */
        if (call_object_checkEnemyOrAllyPanel_800E680_battle_scanPanelOffsetPattern(col, row, object) == 0)
            continue;
        if (call_sub_8026510(col, row, saved_r6, saved_r7, (u32)(uintptr_t)object).r0 != 0) {
            PanelScanResult_battle_scanPanelOffsetPattern hit = { col, row };
            return hit;
        }
    }

    /* No match: r0 = 0, and r1 keeps the last value computed above. */
    PanelScanResult_battle_scanPanelOffsetPattern miss = { 0, leftover_y };
    return miss;
}

/* battle_scanPanelOffsetPattern (0x080264A8): r0 = start x, r1 = start y, r2 = pattern,
 * r5 = object, r6/r7 = caller values passed through. Returns r0 = x, r1 = y. */
Next battle_scanPanelOffsetPattern(void) {
    PanelScanResult_battle_scanPanelOffsetPattern hit = scan_panel_offset_pattern(R0, R1, R2, R6, R7, G(BattleObject, R5));
    R0 = hit.x;
    R1 = hit.y;
    RETURN_TO_CALLER();
}

/* ── sub_8026510 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_8026510(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

typedef struct { u32 r2, r3; } call_GetAllianceDependentPanelParamArgs_result;
/* register form: generated wrapper: GetAllianceDependentPanelParamArgs has no typed C interface yet */
static inline call_GetAllianceDependentPanelParamArgs_result call_GetAllianceDependentPanelParamArgs(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(GetAllianceDependentPanelParamArgs);
    return (call_GetAllianceDependentPanelParamArgs_result){ R2, R3 };
}

typedef struct { u32 r0, r2, r3, r4, r5; } call_object_checkPanelParameters_result;
/* register form: generated wrapper: object_checkPanelParameters has no typed C interface yet */
static inline call_object_checkPanelParameters_result call_object_checkPanelParameters(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(object_checkPanelParameters);
    return (call_object_checkPanelParameters_result){ R0, R2, R3, R4, R5 };
}

/* Walk the row from (x, y) in the direction the object faces, up to but not
 * including end_x, testing each panel against the object's alliance-dependent
 * panel parameters (byte_8026544).
 * Returns false at the first panel that fails, true if every panel passes. */
static bool all_panels_ahead_pass(u32 x, u32 y, u32 end_x, BattleObject *object) {
    u32 step = call_object_getFrontDirection_sub_8026510(object);

    do {
        call_GetAllianceDependentPanelParamArgs_result params =
            call_GetAllianceDependentPanelParamArgs(A_byte_8026544, (u32)(uintptr_t)object);

        if (call_object_checkPanelParameters(x, y, params.r2, params.r3).r0 == 0)
            return false;

        x += step;
    } while (x != end_x);

    return true;
}

/* sub_8026510(r0 = panel x, r1 = panel y, r2 = end panel x, r5 = battle object) -> r0
 * r1 (panel y) is returned unchanged. */
Next sub_8026510(void) {
    u32 panel_y = R1;
    R0 = all_panels_ahead_pass(R0, panel_y, R2, G(BattleObject, R5));
    R1 = panel_y; /* the panel check overwrites r1; the original restores it */
    RETURN_TO_CALLER();
}

/* ── battle_beastJumpLockOn_8026554 ── */
/*
 * Beast Out jump lock-on dispatch (0x08026554).
 *
 * The caller supplies a panel coordinate (x, y) and a check id. If the
 * coordinate is inside the 6x3 playfield, the check id selects a handler from
 * the game's jump table; otherwise entry 0 (the "own panel" lookup) runs. The
 * handler runs with the caller's live register state, so the dispatch
 * prepares that state and calls the handler through its address. The handler's
 * results are this function's outputs. The caller's coordinate registers are
 * restored on return.
 */

/* Jump table at jt_8026584: one handler address per lock-on check id. */
#define LOCKON_JUMP_TABLE A_jt_8026584

/* Look up the handler address for check `mode` at panel (x, y).
 * A panel outside the 6x3 playfield uses check 0 (the "own panel" lookup). */
static u32 lockon_handler_for(u32 panel_x, u32 panel_y, u32 mode) {
    if (panel_x < 1 || panel_x > 6 || (s32)panel_y < 1 || panel_y > 3)
        mode = 0;
    return jt_8026584[mode];
}

/* Run the lock-on check selected by `mode` for panel (x, y).
 *
 * register form: no C form exists. The handler is reached through a code
 * address and must be entered with the live register state: the panel
 * coordinates in the argument registers and the coordinate registers, the
 * handler's entry address and the jump table address in the scratch registers,
 * and the caller's coordinate registers restored afterwards. It leaves its
 * results in the output registers, which this function outputs. A typed call
 * cannot pass that state through, so the guest registers are driven directly
 * around the single indirect call, and this function is left as it is.
 */
void run_lockon_check(u32 x, u32 y, u32 mode) {
    u32 handler = lockon_handler_for(x, y, mode);
    u32 saved_coord_x = R6;     /* caller's coordinate registers, restored after the call */
    u32 saved_coord_y = R7;
    u32 table = LOCKON_JUMP_TABLE;

    R0 = x;                     /* handler arguments: panel coords */
    R1 = y;
    R6 = x;                     /* handlers read the coords from the coordinate registers */
    R7 = y;
    R2 = handler;               /* dispatch leaves the handler entry address ... */
    R3 = table;                 /* ... and the jump table address */

    GUEST_CALL_ADDR(handler);

    R6 = saved_coord_x;
    R7 = saved_coord_y;
}

/* battle_beastJumpLockOn_8026554(panel x, panel y, check id).
 * Everything the selected handler leaves in the output registers is already
 * in place, so there is nothing to write back here. */
Next battle_beastJumpLockOn_8026554(void) {
    run_lockon_check(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── battle_checkFacingOffsets ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_sub_8026450_result_battle_checkFacingOffsets;
/* register form: generated wrapper: battle_findTargetablePanelInOffsets_8026450 has no typed C interface yet */
static inline call_sub_8026450_result_battle_checkFacingOffsets call_sub_8026450_battle_checkFacingOffsets(u32 r0, u32 r1, u32 r2, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_findTargetablePanelInOffsets_8026450);
    return (call_sub_8026450_result_battle_checkFacingOffsets){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_checkFacingOffsets(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

/* Scan the facing-offset table (byte_8026735, terminated by 0x7F):
 * for each signed offset, compute front_direction × offset + base and
 * test it against the target position via battle_findTargetablePanelInOffsets_8026450.
 * Returns the first non-zero hit, or 0 when the table is exhausted.
 * Also returns r1-r3 as left by the final battle_findTargetablePanelInOffsets_8026450 call. */
struct facing_offsets_result {
    u32 r0, r1, r2, r3;
};

static struct facing_offsets_result scan_facing_offsets(u32 target, BattleObject *objPtr, u32 base, u32 dir) {
    struct facing_offsets_result out;
    u32 candidate = base;
    const s8 *table = byte_8026735;

    for (;;) {
        call_sub_8026450_result_battle_checkFacingOffsets res = call_sub_8026450_battle_checkFacingOffsets(candidate, dir, target, (u32)(uintptr_t)objPtr, base, dir);
        if (res.r0 != 0) {
            out.r0 = res.r0;
            out.r1 = res.r1;
            out.r2 = res.r2;
            out.r3 = res.r3;
            return out;
        }

        u32 front = call_object_getFrontDirection_battle_checkFacingOffsets(objPtr);
        s32 off = *table;
        if (off == 0x7f) {
            /* table terminator reached */
            out.r0 = 0;
            out.r1 = off;   /* r1 = 0x7f from the ldrsb */
            out.r2 = res.r2;
            out.r3 = res.r3;
            return out;
        }
        table += 1;
        candidate = front * off + base;
    }
}

/* battle_checkFacingOffsets(r0 = target, r5 = object ptr, r6 = base, r7 = dir) -> r0 r1 r2 r3; nz c v */
Next battle_checkFacingOffsets(void) {
    struct facing_offsets_result r = scan_facing_offsets(R0, G(BattleObject, R5), R6, R7);
    R0 = r.r0;
    R1 = r.r1;
    R2 = r.r2;
    R3 = r.r3;
    SET_FLAGS_CMP(R0, 0);
    RETURN_TO_CALLER();
}

/* ── battle_validateFacingPanelAlliance_80265FE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 check_result;   /* the callee's validation result */
    u32 scratch_a;      /* left by the callee; not used here */
    u32 scratch_b;
    u32 scratch_c;
    u32 scratch_d;
    u32 scratch_e;
    u32 scratch_f;
} call_object_checkEnemyOrAllyPanel_800E680_result_sub_80265FE;
/* register form: generated wrapper: object_checkEnemyOrAllyPanel_800E680 has no typed C interface yet */
static inline call_object_checkEnemyOrAllyPanel_800E680_result_sub_80265FE call_object_checkEnemyOrAllyPanel_800E680_sub_80265FE(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(object_checkEnemyOrAllyPanel_800E680);
    return (call_object_checkEnemyOrAllyPanel_800E680_result_sub_80265FE){ R0, R2, R3, R4, R5, R6, R7 };
}

/* battle_validateFacingPanelAlliance_80265FE: asks object_checkEnemyOrAllyPanel_800E680 whether
 * the facing panel is valid for the battle object, using a fixed check mode argument.
 * If the check result is nonzero, the second value becomes SECOND_VALUE_IF_VALID.
 * If it is zero, the facing panel and second value are returned unchanged.
 *
 * Flags come from the last flag-setting instruction on each path:
 *   nonzero result: compare the check result with 0
 *   zero result:    add the second value and 0 (the final move of second_value)
 * The adapter sets them with one SET_FLAGS_ADD(a, b), so the typed function
 * returns operands whose N, Z, C and V match each path. */

#define PANEL_CHECK_MODE          2             /* argument passed to the panel check */
#define SECOND_VALUE_IF_VALID     2             /* second value when the panel check passes */
#define U32_ALL_ONES              0xFFFFFFFFu
#define SIGN_BIT_U32              0x80000000u
#define MAX_POSITIVE_S32_U32      0x7FFFFFFFu
#define FLAG_OPERAND_NEG          0xC0000000u   /* two of these sum past 2^32 with bit 31 set */
#define FLAG_OPERAND_OVERFLOW     0x80000002u   /* with 0x7FFFFFFF gives a sum of 0x100000001 */

typedef struct {
    u32 a;
    u32 b;
} FlagOperands;

/* Operands for ADDS a, b whose N, Z, C and V equal those of CMP value, #0,
 * for value != 0. CMP gives N = bit31(value), Z = 0, C = 1, V = 0. */
static FlagOperands cmp_nonzero_flag_operands(u32 value) {
    FlagOperands ops;
    if (value == U32_ALL_ONES) {
        ops.a = FLAG_OPERAND_NEG; ops.b = FLAG_OPERAND_NEG;          /* sum 0x180000000: N=1, C=1, V=0 */
    } else if (value == MAX_POSITIVE_S32_U32) {
        ops.a = MAX_POSITIVE_S32_U32; ops.b = FLAG_OPERAND_OVERFLOW; /* sum 0x100000001: N=0, C=1, V=0 */
    } else if (value < SIGN_BIT_U32) {
        ops.a = value + 1u; ops.b = U32_ALL_ONES;                    /* sum = value + 2^32 */
    } else {
        ops.a = U32_ALL_ONES; ops.b = value + 1u;                    /* sum = value + 2^32 */
    }
    return ops;
}

typedef struct {
    u32 facing_panel;
    u32 second_value;
    FlagOperands flags;
} PanelCheckResult;

static PanelCheckResult check_enemy_or_ally_panel(u32 facing_panel, u32 second_value, u32 battle_object) {
    call_object_checkEnemyOrAllyPanel_800E680_result_sub_80265FE check =
        call_object_checkEnemyOrAllyPanel_800E680_sub_80265FE(facing_panel, PANEL_CHECK_MODE, battle_object);
    PanelCheckResult out;

    out.facing_panel = facing_panel;
    if (check.check_result != 0) {
        out.second_value = SECOND_VALUE_IF_VALID;
        out.flags = cmp_nonzero_flag_operands(check.check_result);  /* flags of comparing check_result with 0 */
    } else {
        out.second_value = second_value;
        out.flags.a = second_value;                                  /* flags of adding second_value and 0 */
        out.flags.b = 0;
    }
    return out;
}

/* battle_validateFacingPanelAlliance_80265FE: thin adapter; the typed function does the work. */
Next battle_validateFacingPanelAlliance_80265FE(void) {
    PanelCheckResult res = check_enemy_or_ally_panel(R0, R1, R5);
    R0 = res.facing_panel;
    R1 = res.second_value;
    SET_FLAGS_ADD(res.flags.a, res.flags.b);
    RETURN_TO_CALLER();
}

/* ── battle_getObjectPanelXY ── */
typedef struct {
    u8 x;
    u8 y;
} PanelXY;

/* Get the battle grid panel (column, row) that a battle object occupies. */
static PanelXY get_object_panel_xy(BattleObject *object) {
    PanelXY panel;

    panel.x = object->PanelX;
    panel.y = object->PanelY;
    return panel;
}

/* battle_getObjectPanelXY(r5 = battle object) -> r0 = panel X, r1 = panel Y */
Next battle_getObjectPanelXY(void) {
    PanelXY panel = get_object_panel_xy(G(BattleObject, R5));
    R0 = panel.x;
    R1 = panel.y;
    RETURN_TO_CALLER();
}

/* ── battle_probePanelChainRows_8026622 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_battle_findTargetablePanelInOffsets_8026450_result_battle_probePanelChainRows_8026622;
/* register form: generated wrapper: battle_findTargetablePanelInOffsets_8026450 has no typed C interface yet */
static inline call_battle_findTargetablePanelInOffsets_8026450_result_battle_probePanelChainRows_8026622 call_battle_findTargetablePanelInOffsets_8026450_battle_probePanelChainRows_8026622(u32 r0, u32 r1, u32 r2, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_findTargetablePanelInOffsets_8026450);
    return (call_battle_findTargetablePanelInOffsets_8026450_result_battle_probePanelChainRows_8026622){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

/* Result of the panel probe: the (r0, r1) pair the routine leaves behind. */
typedef struct { u32 r0; u32 r1; } PanelProbe;

/*
 * Walk the signed-byte offset table at byte_8026730, probing one candidate
 * panel per entry with battle_findTargetablePanelInOffsets_8026450. The first probe tests the object's own
 * panel X on row `row`, using table byte_802673A when the object already
 * stands on that row and byte_802673C otherwise. Each later entry gives a
 * Y offset from `row` and is probed at the object's panel X with byte_802673C.
 * Stop at the first nonzero probe result, or at the table's 0x7F terminator.
 */
static PanelProbe probe_panel_chain(BattleObject *object, u32 probeX, u32 row) {
    u32 table = (object->PanelY == row)
                    ? A_byte_802673A : A_byte_802673C;
    u32 y = row;
    const s8 *entry = byte_8026730;

    for (;;) {
        u32 x = object->PanelX;
        call_battle_findTargetablePanelInOffsets_8026450_result_battle_probePanelChainRows_8026622 hit =
            call_battle_findTargetablePanelInOffsets_8026450_battle_probePanelChainRows_8026622(x, y, table, (u32)(uintptr_t)object, probeX, row);
        if (hit.r0 != 0)
            return (PanelProbe){ hit.r0, hit.r1 };

        s32 yOffset = *entry;
        if (yOffset == 0x7F)
            return (PanelProbe){ 0, 0x7F };

        entry += 1;
        y = yOffset + row;
        table = A_byte_802673C;
    }
}

/* battle_probePanelChainRows_8026622(r5 = object, r6 = probeX, r7 = row) -> r0 r1 (r5 unchanged) */
Next battle_probePanelChainRows_8026622(void) {
    u32 object = R5;
    PanelProbe result = probe_panel_chain(G(BattleObject, object), R6, R7);
    R0 = result.r0;
    R1 = result.r1;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_beastJumpCheckFacingTableA_8026650 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* hit_result: value returned by the facing scan; candidate_pos: position it last tested;
 * scratch_a/scratch_b: scratch values left behind; ctx_a..ctx_d: caller context passed through */
typedef struct { u32 hit_result, candidate_pos, scratch_a, scratch_b, ctx_a, ctx_b, ctx_c, ctx_d; bool z, n, c, v; } call_battle_checkFacingOffsets_result_sub_8026650;
/* register form: generated wrapper: battle_checkFacingOffsets has no typed C interface yet */
static inline call_battle_checkFacingOffsets_result_sub_8026650 call_battle_checkFacingOffsets_sub_8026650(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_checkFacingOffsets);
    return (call_battle_checkFacingOffsets_result_sub_8026650){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the facing-relative offset check using the offset table at byte_8026753.
 * The caller's context is handed straight to the check, and its results
 * (hit result, candidate position, object) are left in place for our caller. */
static void check_facing_offsets_8026753(u32 ctx_a, u32 object, u32 ctx_c, u32 ctx_d) {
    call_battle_checkFacingOffsets_sub_8026650(A_byte_8026753, ctx_a, object, ctx_c, ctx_d);
}

/* battle_beastJumpCheckFacingTableA_8026650(ctx_a, object, ctx_c, ctx_d) -> hit result, candidate position, object
 * (as left by battle_checkFacingOffsets) */
Next battle_beastJumpCheckFacingTableA_8026650(void) {
    check_facing_offsets_8026753(R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_runFacingOffsetCheck_802665A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 hitPosition;
    u32 hitOffset;
    u32 scanTemp2;
    u32 scanTemp3;
    u32 scanCtx4;
    u32 hitTarget;
    u32 scanCtx6;
    u32 scanCtx7;
} call_battle_checkFacingOffsets_result_sub_802665A;
/* register form: generated wrapper: battle_checkFacingOffsets has no typed C interface yet */
static inline call_battle_checkFacingOffsets_result_sub_802665A call_battle_checkFacingOffsets_sub_802665A(u32 offsetTable, u32 ctxA, u32 ctxB, u32 ctxC, u32 ctxD) {
    R0 = offsetTable;
    R4 = ctxA;
    R5 = ctxB;
    R6 = ctxC;
    R7 = ctxD;
    GUEST_CALL(battle_checkFacingOffsets);
    return (call_battle_checkFacingOffsets_result_sub_802665A){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct {
    u32 panelPosition;
    u32 panelResult;
    u32 validateTemp2;
    u32 validateTemp3;
    u32 validateTemp4;
    u32 panelActor;
    u32 validateTemp6;
    u32 validateTemp7;
    bool z, n, c, v;
} call_sub_80265FE_result;
/* register form: generated wrapper: battle_validateFacingPanelAlliance_80265FE has no typed C interface yet */
static inline call_sub_80265FE_result call_sub_80265FE(u32 panelPosition, u32 panelResultIn, u32 actor) {
    R0 = panelPosition;
    R1 = panelResultIn;
    R5 = actor;
    GUEST_CALL(battle_validateFacingPanelAlliance_80265FE);
    return (call_sub_80265FE_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_runFacingOffsetCheck_802665A: run the facing-offset check for the current actor against the
 * table at byte_802675A, then post-process the result with battle_validateFacingPanelAlliance_80265FE.
 * The battle-context words are the values both callees expect; the position, panel result and actor
 * coming back from the panel validation are the results callers use. */

typedef struct {
    u32 position;
    u32 panelResult;
    u32 actor;
} FacingCheckResult;

static FacingCheckResult sub_802665A_body(u32 ctxA, u32 ctxB, u32 ctxC, u32 ctxD) {
    /* Run the shared facing-offset check; it reads the battle context passed in. */
    call_battle_checkFacingOffsets_result_sub_802665A facing =
        call_battle_checkFacingOffsets_sub_802665A(A_byte_802675A, ctxA, ctxB, ctxC, ctxD);

    /* Post-process the hit with the panel alliance check. */
    call_sub_80265FE_result panel =
        call_sub_80265FE(facing.hitPosition, facing.hitOffset, facing.hitTarget);

    FacingCheckResult out;
    out.position = panel.panelPosition;
    out.panelResult = panel.panelResult;
    out.actor = panel.panelActor;
    return out;
}

/* battle_runFacingOffsetCheck_802665A() -> position, panel result and actor (other registers and flags are scratch for callers) */
Next battle_runFacingOffsetCheck_802665A(void) {
    FacingCheckResult result = sub_802665A_body(R4, R5, R6, R7);
    R0 = result.position;
    R1 = result.panelResult;
    R5 = result.actor;
    RETURN_TO_CALLER();
}

/* ── battle_runFacingOffsetCheck_8026668 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_checkFacingOffsets_result_sub_8026668;
/* register form: generated wrapper: battle_checkFacingOffsets has no typed C interface yet */
static inline call_battle_checkFacingOffsets_result_sub_8026668 call_battle_checkFacingOffsets_sub_8026668(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_checkFacingOffsets);
    return (call_battle_checkFacingOffsets_result_sub_8026668){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the facing-direction offset check using this routine's offset list (byte_8026761).
 * r4-r7 are handed straight through to the check; its results stay in the registers
 * it leaves them in. */
static void check_facing_offsets_8026761(u32 arg_r4, u32 arg_r5, u32 arg_r6, u32 arg_r7) {
    call_battle_checkFacingOffsets_sub_8026668(A_byte_8026761, arg_r4, arg_r5, arg_r6, arg_r7);
}

/* battle_runFacingOffsetCheck_8026668(r4, r5, r6, r7) -> r0, r1, r5 (as left by battle_checkFacingOffsets) */
Next battle_runFacingOffsetCheck_8026668(void) {
    check_facing_offsets_8026761(R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_checkFacingOffsets_table_8026672 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 result, result_b, aux_a, aux_b;
    u32 front_direction, base_position, target_position, target_extra;
    bool z, n, c, v;
} call_battle_checkFacingOffsets_result_sub_8026672;
/* register form: generated wrapper: battle_checkFacingOffsets has no typed C interface yet */
static inline call_battle_checkFacingOffsets_result_sub_8026672 call_battle_checkFacingOffsets_sub_8026672(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_checkFacingOffsets);
    return (call_battle_checkFacingOffsets_result_sub_8026672){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_checkFacingOffsets_table_8026672: run battle_checkFacingOffsets against the facing-offset table
 * baked into the code at byte_802676E. The four context values are
 * passed straight through unchanged; the callee's first two results come back
 * as this function's result, and the callee's fifth-to-eighth values are whatever it left behind. */
static call_battle_checkFacingOffsets_result_sub_8026672 check_facing_offsets_table(u32 front_direction, u32 base_position, u32 target_position, u32 target_extra) {
    return call_battle_checkFacingOffsets_sub_8026672(A_byte_802676E, front_direction, base_position, target_position, target_extra);
}

Next battle_checkFacingOffsets_table_8026672(void) {
    call_battle_checkFacingOffsets_result_sub_8026672 res = check_facing_offsets_table(R4, R5, R6, R7);
    R0 = res.result;
    R1 = res.result_b;
    RETURN_TO_CALLER();
}

/* ── battle_checkFacingPanelAlliance_802667C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 panelPos, panelOffset, spare2, spare3, frontDirection, object, baseCol, baseRow; } call_battle_checkFacingOffsets_result_sub_802667C;
/* register form: generated wrapper: battle_checkFacingOffsets has no typed C interface yet */
static inline call_battle_checkFacingOffsets_result_sub_802667C call_battle_checkFacingOffsets_sub_802667C(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_checkFacingOffsets);
    return (call_battle_checkFacingOffsets_result_sub_802667C){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 panelPos, allianceCheck, spare2, spare3, spare4, spare5, spare6, spare7; bool z, n, c, v; } call_sub_80265FE_result_sub_802667C;
/* register form: generated wrapper: battle_validateFacingPanelAlliance_80265FE has no typed C interface yet */
static inline call_sub_80265FE_result_sub_802667C call_sub_80265FE_sub_802667C(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_validateFacingPanelAlliance_80265FE);
    return (call_sub_80265FE_result_sub_802667C){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the facing-relative offset check with the table at byte_8026781, then hand its
 * results (panel position, panel offset and the battle object) to
 * battle_validateFacingPanelAlliance_80265FE. The final panel position, panel offset and
 * object are whatever that last call leaves. */
static void check_facing_offsets_and_apply(u32 frontDirection, u32 object, u32 baseCol, u32 baseRow) {
    call_battle_checkFacingOffsets_result_sub_802667C check =
        call_battle_checkFacingOffsets_sub_802667C(A_byte_8026781, frontDirection, object, baseCol, baseRow);

    call_sub_80265FE_sub_802667C(check.panelPos, check.panelOffset, check.object);
}

/* battle_checkFacingPanelAlliance_802667C(frontDirection, battle object, baseCol, baseRow) ->
 * panel position, panel offset and battle object (left by battle_validateFacingPanelAlliance_80265FE) */
Next battle_checkFacingPanelAlliance_802667C(void) {
    check_facing_offsets_and_apply(R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_beastJumpCheckFacingTableB_802668A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_checkFacingOffsets_result_sub_802668A;
/* register form: generated wrapper: battle_checkFacingOffsets has no typed C interface yet */
static inline call_battle_checkFacingOffsets_result_sub_802668A call_battle_checkFacingOffsets_sub_802668A(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_checkFacingOffsets);
    return (call_battle_checkFacingOffsets_result_sub_802668A){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the facing-offset check using the offset table at byte_802678E.
 * The other arguments are handed straight through to battle_checkFacingOffsets,
 * and its results (r0, r1, r5) are left in place for the caller. */
static void check_facing_offsets_802678E(u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    call_battle_checkFacingOffsets_sub_802668A(A_byte_802678E, arg4, arg5, arg6, arg7);
}

/* battle_beastJumpCheckFacingTableB_802668A(r4, r5, r6, r7) -> r0, r1, r5 (as left by battle_checkFacingOffsets) */
Next battle_beastJumpCheckFacingTableB_802668A(void) {
    check_facing_offsets_802678E(R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_runFixedFacingOffsetCheck_8026694 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 hit_result, hit_position, candidate_position, table_entry;
    u32 base_position, scan_cursor, facing_offset, target_position;
    bool z, n, c, v;
} call_battle_checkFacingOffsets_result_sub_8026694;
/* register form: generated wrapper: battle_checkFacingOffsets has no typed C interface yet */
static inline call_battle_checkFacingOffsets_result_sub_8026694 call_battle_checkFacingOffsets_sub_8026694(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_checkFacingOffsets);
    return (call_battle_checkFacingOffsets_result_sub_8026694){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_runFixedFacingOffsetCheck_8026694: run battle_checkFacingOffsets on a fixed parameter block.
 *
 * The only work here is passing the address of the fixed table byte_8026791 as the
 * first argument and forwarding the four incoming parameters unchanged to
 * battle_checkFacingOffsets. That callee produces this function's results and
 * leaves the pass-through parameters as it received them, so its results are the
 * final answer: nothing needs to be copied through the typed function or the adapter.
 */
static void sub_8026694_body(u32 base_position, u32 scan_cursor, u32 facing_offset, u32 target_position)
{
    call_battle_checkFacingOffsets_sub_8026694(A_byte_8026791, base_position, scan_cursor, facing_offset, target_position);
}

Next battle_runFixedFacingOffsetCheck_8026694(void) {
    sub_8026694_body(R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── sub_802669E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 found_panel, found_row, aux_2, aux_3, aux_4, aux_5, aux_6, aux_7; } call_battle_checkFacingOffsets_result_sub_802669E;
/* register form: generated wrapper: battle_checkFacingOffsets has no typed C interface yet */
static inline call_battle_checkFacingOffsets_result_sub_802669E call_battle_checkFacingOffsets_sub_802669E(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_checkFacingOffsets);
    return (call_battle_checkFacingOffsets_result_sub_802669E){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 panel_arg, result_row, aux_2, aux_3, aux_4, aux_5, aux_6, aux_7; bool z, n, c, v; } call_sub_80265FE_result_sub_802669E;
/* register form: generated wrapper: battle_validateFacingPanelAlliance_80265FE has no typed C interface yet */
static inline call_sub_80265FE_result_sub_802669E call_sub_80265FE_sub_802669E(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_validateFacingPanelAlliance_80265FE);
    return (call_sub_80265FE_result_sub_802669E){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Check the table of offsets at byte_8026794, relative to the way the object faces,
 * then hand the check's two results to battle_validateFacingPanelAlliance_80265FE.
 * The registers and flags the caller reads are the ones battle_validateFacingPanelAlliance_80265FE leaves behind. */
static void check_facing_offsets_and_apply_sub_802669E(u32 target, u32 object, u32 base_position, u32 facing_scale) {
    call_battle_checkFacingOffsets_result_sub_802669E found =
        call_battle_checkFacingOffsets_sub_802669E(A_byte_8026794, target, object, base_position, facing_scale);

    call_sub_80265FE_sub_802669E(found.found_panel, found.found_row, object);
}

/* sub_802669E(r4, r5 = battle object, r6, r7) -> r0-r3 and flags from battle_validateFacingPanelAlliance_80265FE */
Next sub_802669E(void) {
    check_facing_offsets_and_apply_sub_802669E(R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_scanObjectPanelPattern ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelScanResult_battle_scanPanelOffsetPattern scan_panel_offset_pattern(u32 start_x, u32 start_y, u32 pattern, u32 saved_r6, u32 saved_r7, BattleObject *object);
typedef struct { u32 x; u32 y; } call_battle_scanPanelOffsetPattern_result;
/* generated wrapper: battle_scanPanelOffsetPattern calls its typed function scan_panel_offset_pattern directly (C values, no guest registers) */
static inline call_battle_scanPanelOffsetPattern_result call_battle_scanPanelOffsetPattern(u32 start_x, u32 start_y, u32 pattern, BattleObject *object, u32 saved_r6, u32 saved_r7) {
    PanelScanResult_battle_scanPanelOffsetPattern result = scan_panel_offset_pattern(start_x, start_y, pattern, saved_r6, saved_r7, object);
    return (call_battle_scanPanelOffsetPattern_result){ result.x, result.y };
}

/* battle_scanObjectPanelPattern: 080266AC-080266BA THUMB, bn6f asm03_0.s:398.
 * Forwards the panel coordinates in r6/r7 to battle_scanPanelOffsetPattern with
 * the byte_802679B pattern table. The callee's flags are left as they are.
 * Returns the callee's r0 and r1. */

typedef struct {
    u32 r0;
    u32 r1;
} ScanPanelResult;

static ScanPanelResult scan_object_panel_pattern(u32 panel_x, u32 panel_y, BattleObject *caller_r5) {
    /* r5 is passed through unchanged; r6/r7 are copied into r0/r1 and also kept in r6/r7. */
    call_battle_scanPanelOffsetPattern_result scan =
        call_battle_scanPanelOffsetPattern(panel_x, panel_y, A_byte_802679B,
                                           caller_r5, panel_x, panel_y);
    ScanPanelResult out = { scan.x, scan.y };
    return out;
}

/* battle_scanObjectPanelPattern(r5, r6, r7) -> r0, r1 (flags from the callee) */
Next battle_scanObjectPanelPattern(void) {
    ScanPanelResult result = scan_object_panel_pattern(R6, R7, G(BattleObject, R5));
    R0 = result.r0;
    R1 = result.r1;
    RETURN_TO_CALLER();
}

/* ── battle_checkFacingTileMatch ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_checkFacingOffsets_result_battle_checkFacingTileMatch;
/* register form: generated wrapper: battle_checkFacingOffsets has no typed C interface yet */
static inline call_battle_checkFacingOffsets_result_battle_checkFacingTileMatch call_battle_checkFacingOffsets_battle_checkFacingTileMatch(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_checkFacingOffsets);
    return (call_battle_checkFacingOffsets_result_battle_checkFacingTileMatch){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_checkFacingTileMatch: 080266BA-080266DE THUMB, bn6f asm03_0.s:412.
 * Computes a facing index from the object's alliance and direction flip:
 *   facing_index = ((alliance ^ direction_flip) ^ 1) * 5 + 1
 * If it matches expected_index, the second tile-offset entry (+2) is used.
 * Then battle_checkFacingOffsets is called with the selected table pointer. */
typedef struct {
    u32 r0;
    u32 r1;
} FacingTileResult;

static FacingTileResult checkFacingTileMatch(u32 r4_arg, BattleObject *object, u32 expected_index, u32 r7_arg) {
    u32 alliance = object->Alliance;
    u32 direction_flip = object->DirectionFlip;
    u32 facing_index = ((alliance ^ direction_flip) ^ 1u) * 5u + 1u;

    u32 table_offset = 0;
    if (facing_index == expected_index)
        table_offset = 2;

    call_battle_checkFacingOffsets_result_battle_checkFacingTileMatch res =
        call_battle_checkFacingOffsets_battle_checkFacingTileMatch(A_byte_80267A6 + table_offset, r4_arg, (u32)(uintptr_t)object, expected_index, r7_arg);
    return (FacingTileResult){res.r0, res.r1};
}

/* battle_checkFacingTileMatch(r4, r5 = object, r6 = expected index, r7) -> r0, r1 */
Next battle_checkFacingTileMatch(void) {
    FacingTileResult res = checkFacingTileMatch(R4, G(BattleObject, R5), R6, R7);
    R0 = res.r0;
    R1 = res.r1;
    RETURN_TO_CALLER();
}

/* ── battle_checkFacingOffsetsDefaultTable_80266DE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* Field names are inferred from battle_checkFacingOffsets' summary (frontDirection, offset, base, target).
 * The argument-to-meaning mapping of r4-r7 is a best guess and should be checked against the callee. */
typedef struct {
    u32 hit_x, hit_y, scan_tmp_a, scan_tmp_b,
        front_direction, hit_index, base_pos, scan_mode;
    bool z, n, c, v;
} call_battle_checkFacingOffsets_result_sub_80266DE;
/* register form: generated wrapper: battle_checkFacingOffsets has no typed C interface yet */
static inline call_battle_checkFacingOffsets_result_sub_80266DE call_battle_checkFacingOffsets_sub_80266DE(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_checkFacingOffsets);
    return (call_battle_checkFacingOffsets_result_sub_80266DE){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Scan the fixed default facing-offset table at byte_80267AB with battle_checkFacingOffsets.
 * The caller's front direction, target position and base position are passed straight through,
 * with the scan mode as the fourth argument. The hit position (hit_x, hit_y) and hit_index
 * are what the scan leaves behind; flags are not part of this function's contract. */
static call_battle_checkFacingOffsets_result_sub_80266DE check_facing_default_table(u32 front_direction, u32 target_pos, u32 base_pos, u32 scan_mode) {
    return call_battle_checkFacingOffsets_sub_80266DE(A_byte_80267AB, front_direction, target_pos, base_pos, scan_mode);
}

/* battle_checkFacingOffsetsDefaultTable_80266DE() -> hit position and hit index
 * (the preserved values and the clobbered flags/scratch registers are handled by the adapter's contract) */
Next battle_checkFacingOffsetsDefaultTable_80266DE(void) {
    call_battle_checkFacingOffsets_result_sub_80266DE res = check_facing_default_table(R4, R5, R6, R7);
    R0 = res.hit_x;
    R1 = res.hit_y;
    R5 = res.hit_index;
    RETURN_TO_CALLER();
}

/* ── battle_beastJumpCheckFacingOffsets_80266E8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_checkFacingOffsets_result_sub_80266E8;
/* register form: generated wrapper: battle_checkFacingOffsets has no typed C interface yet */
static inline call_battle_checkFacingOffsets_result_sub_80266E8 call_battle_checkFacingOffsets_sub_80266E8(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_checkFacingOffsets);
    return (call_battle_checkFacingOffsets_result_sub_80266E8){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the facing-offset check using the offset table at byte_80267AE.
 * r4-r7 are the caller's context, handed straight to the check (r5 is
 * conventionally the current battle object). All results and flags are
 * those left by battle_checkFacingOffsets. */
static void check_facing_offsets_80267AE(u32 r4_value, u32 object, u32 r6_value, u32 r7_value) {
    call_battle_checkFacingOffsets_sub_80266E8(A_byte_80267AE, r4_value, object, r6_value, r7_value);
}

/* battle_beastJumpCheckFacingOffsets_80266E8(r4, r5, r6, r7) -> r0-r7 and nz/c/v as left by the callee */
Next battle_beastJumpCheckFacingOffsets_80266E8(void) {
    check_facing_offsets_80267AE(R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_findJumpLockOnTarget_80266F2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_battle_findTargetablePanelInOffsets_8026450_result;
/* register form: generated wrapper: battle_findTargetablePanelInOffsets_8026450 has no typed C interface yet */
static inline call_battle_findTargetablePanelInOffsets_8026450_result call_battle_findTargetablePanelInOffsets_8026450(u32 r0, u32 r1, u32 r2, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_findTargetablePanelInOffsets_8026450);
    return (call_battle_findTargetablePanelInOffsets_8026450_result){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_validateFacingPanelAlliance_80265FE_result;
/* register form: generated wrapper: battle_validateFacingPanelAlliance_80265FE has no typed C interface yet */
static inline call_battle_validateFacingPanelAlliance_80265FE_result call_battle_validateFacingPanelAlliance_80265FE(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_validateFacingPanelAlliance_80265FE);
    return (call_battle_validateFacingPanelAlliance_80265FE_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Finds the panel a jump lock-on targets (search from the panel in r6/r7 using the
 * byte_802679B offset table), then checks that panel's facing and alliance.
 * Returns the validator's r0/r1 results. */
typedef struct {
    u32 r0;
    u32 r1;
} JumpLockOnResult;

static JumpLockOnResult find_jump_lock_on_target(u32 r5, u32 r6, u32 r7) {
    call_battle_findTargetablePanelInOffsets_8026450_result found =
        call_battle_findTargetablePanelInOffsets_8026450(r6, r7, A_byte_802679B, r5, r6, r7);

    /* Validate the panel that was found, keeping r5 as the search returned it. */
    call_battle_validateFacingPanelAlliance_80265FE_result checked =
        call_battle_validateFacingPanelAlliance_80265FE(found.r0, found.r1, found.r5);

    JumpLockOnResult result;
    result.r0 = checked.r0;
    result.r1 = checked.r1;
    return result;
}

/* battle_findJumpLockOnTarget_80266F2(r5, r6, r7) -> r0, r1 */
Next battle_findJumpLockOnTarget_80266F2(void) {
    JumpLockOnResult result = find_jump_lock_on_target(R5, R6, R7);
    R0 = result.r0;
    R1 = result.r1;
    RETURN_TO_CALLER();
}

/* ── battle_beastJumpLockOnFacingCheck_8026704 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_checkFacingOffsets_result_battle_beastJumpLockOnFacingCheck_8026704;
/* register form: generated wrapper: battle_checkFacingOffsets has no typed C interface yet */
static inline call_battle_checkFacingOffsets_result_battle_beastJumpLockOnFacingCheck_8026704 call_battle_checkFacingOffsets_battle_beastJumpLockOnFacingCheck_8026704(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_checkFacingOffsets);
    return (call_battle_checkFacingOffsets_result_battle_beastJumpLockOnFacingCheck_8026704){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_beastJumpLockOnFacingCheck_8026704: tail-calls the facing check with the
 * beast jump lock-on offset table (byte_80267B9). Passes the result registers
 * straight through. */
static call_battle_checkFacingOffsets_result_battle_beastJumpLockOnFacingCheck_8026704 beast_jump_lockon_facing_check(
        u32 r4, u32 r5, u32 r6, u32 r7) {
    return call_battle_checkFacingOffsets_battle_beastJumpLockOnFacingCheck_8026704(A_byte_80267B9, r4, r5, r6, r7);
}

Next battle_beastJumpLockOnFacingCheck_8026704(void) {
    call_battle_checkFacingOffsets_result_battle_beastJumpLockOnFacingCheck_8026704 res =
        beast_jump_lockon_facing_check(R4, R5, R6, R7);
    R0 = res.r0;
    R1 = res.r1;
    R4 = res.r4;
    R5 = res.r5;
    R6 = res.r6;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── battle_beastJumpCheckFacingAndValidate_802670E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 found_panel, found_offset, out2, out3, out4, object, out6, out7; } call_battle_checkFacingOffsets_result_sub_802670E;
/* register form: generated wrapper: battle_checkFacingOffsets has no typed C interface yet */
static inline call_battle_checkFacingOffsets_result_sub_802670E call_battle_checkFacingOffsets_sub_802670E(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_checkFacingOffsets);
    return (call_battle_checkFacingOffsets_result_sub_802670E){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 checked_panel, checked_value, out2, out3, out4, out5, out6, out7; bool z, n, c, v; } call_sub_80265FE_result_sub_802670E;
/* register form: generated wrapper: battle_validateFacingPanelAlliance_80265FE has no typed C interface yet */
static inline call_sub_80265FE_result_sub_802670E call_sub_80265FE_sub_802670E(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_validateFacingPanelAlliance_80265FE);
    return (call_sub_80265FE_result_sub_802670E){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the facing-relative offset check over the offset table at byte_8026791 for the battle object,
 * then validate the panel it finds for that same object. All outputs, including the flags,
 * are the ones the callees leave behind. */
static void check_facing_offsets_and_apply_sub_802670E(u32 front_direction, u32 object, u32 base_position, u32 target_position) {
    call_battle_checkFacingOffsets_result_sub_802670E check =
        call_battle_checkFacingOffsets_sub_802670E(A_byte_8026791, front_direction, object, base_position, target_position);

    call_sub_80265FE_sub_802670E(check.found_panel, check.found_offset, check.object);
}

Next battle_beastJumpCheckFacingAndValidate_802670E(void) {
    check_facing_offsets_and_apply_sub_802670E(R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_runFacingTileCheck ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battle_checkFacingOffsets_result_battle_runFacingTileCheck;
/* register form: generated wrapper: battle_checkFacingOffsets has no typed C interface yet */
static inline call_battle_checkFacingOffsets_result_battle_runFacingTileCheck call_battle_checkFacingOffsets_battle_runFacingTileCheck(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_checkFacingOffsets);
    return (call_battle_checkFacingOffsets_result_battle_runFacingTileCheck){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_runFacingTileCheck: 0802671C-08026726 THUMB, bn6f asm03_0.s:494.
 * Runs the facing-offset check with the tile table at byte_80267CC.
 * The original tail-calls battle_checkFacingOffsets: it saves lr, loads the
 * table address into r0, calls, and pops lr back into pc. The callee's r1-r7
 * and flags are left in place by the wrapper call. */
static u32 run_facing_tile_check(u32 r4, u32 r5, u32 r6, u32 r7) {
    return call_battle_checkFacingOffsets_battle_runFacingTileCheck(A_byte_80267CC, r4, r5, r6, r7).r0;
}

/* battle_runFacingTileCheck(r4..r7) -> r0 */
Next battle_runFacingTileCheck(void) {
    R0 = run_facing_tile_check(R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_checkAnyAdjacentTile ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 hit_result, candidate_x, candidate_y, table_index,
        check_param1, check_param2, check_param3, check_param4;
    bool z, n, c, v;
} call_battle_checkFacingOffsets_result;
/* register form: generated wrapper: battle_checkFacingOffsets has no typed C interface yet */
static inline call_battle_checkFacingOffsets_result call_battle_checkFacingOffsets(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_checkFacingOffsets);
    return (call_battle_checkFacingOffsets_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run the facing-relative offset check over the eight tiles that surround the
 * origin tile. byte_80267D5 is a 0x7F-terminated list of signed offset pairs:
 * every neighbour, including the diagonals.
 * The four check parameters are handed through unchanged. The
 * result values and flags are the ones the check leaves behind. */
static void check_any_adjacent_tile(u32 check_param1, u32 check_param2, u32 check_param3, u32 check_param4) {
    call_battle_checkFacingOffsets(A_byte_80267D5, check_param1, check_param2, check_param3, check_param4);
}

/* Adapter: passes the four check parameters through and returns the check's results and flags. */
Next battle_checkAnyAdjacentTile(void) {
    check_any_adjacent_tile(R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_initCustomScreen_8026840 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_battle_initCustomScreen_8026840(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

void flag_field_change_if_pending(BattleState *battleState_addr);
/* generated wrapper: battle_setUnk20349A5Flag_802A210 calls its typed function flag_field_change_if_pending directly (C values, no guest registers) */
static inline void call_battle_setUnk20349A5Flag_802A210(BattleState *battleState_addr) {
    flag_field_change_if_pending(battleState_addr);
}

void clear_cust_gauge(void);
/* generated wrapper: ClearCustGauge calls its typed function clear_cust_gauge directly (C values, no guest registers) */
static inline void call_ClearCustGauge_battle_initCustomScreen_8026840(void) {
    clear_cust_gauge();
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DACC_result_battle_initCustomScreen_8026840;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_battle_initCustomScreen_8026840 call_dispatch_801DACC_battle_initCustomScreen_8026840(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_battle_initCustomScreen_8026840){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2; } call_flags_clearBits_eStruct2035280_801BED6_result_battle_initCustomScreen_8026840;
/* register form: generated wrapper: flags_clearBits_eStruct2035280_801BED6 has no typed C interface yet */
static inline call_flags_clearBits_eStruct2035280_801BED6_result_battle_initCustomScreen_8026840 call_flags_clearBits_eStruct2035280_801BED6_battle_initCustomScreen_8026840(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
    return (call_flags_clearBits_eStruct2035280_801BED6_result_battle_initCustomScreen_8026840){ R2 };
}

u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
/* generated wrapper: GetBattleNaviStatsByte calls its typed function get_navi_stats_byte_GetBattleNaviStatsByte directly (C values, no guest registers) */
static inline u32 call_GetBattleNaviStatsByte(u32 alliance, u32 offset) {
    return get_navi_stats_byte_GetBattleNaviStatsByte(alliance, offset);
}

typedef struct { u32 r0, r4; } call_sub_8029F70_result;
/* register form: generated wrapper: sub_8029F70 has no typed C interface yet */
static inline call_sub_8029F70_result call_sub_8029F70(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_8029F70);
    return (call_sub_8029F70_result){ R0, R4 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6; } call_battle_getActorEmotion_802A564_result_battle_initCustomScreen_8026840;
/* register form: generated wrapper: battle_getActorEmotion_802A564 has no typed C interface yet */
static inline call_battle_getActorEmotion_802A564_result_battle_initCustomScreen_8026840 call_battle_getActorEmotion_802A564_battle_initCustomScreen_8026840(Rec_battle_getActorEmotion_actor *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_getActorEmotion_802A564);
    return (call_battle_getActorEmotion_802A564_result_battle_initCustomScreen_8026840){ R0, R1, R2, R3, R4, R5, R6 };
}

u32 count_unmasked_event_flags(void);
/* generated wrapper: countUnmaskedEventFlags_8029EC8 calls its typed function count_unmasked_event_flags directly (C values, no guest registers) */
static inline u32 call_countUnmaskedEventFlags_8029EC8(void) {
    return count_unmasked_event_flags();
}

/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline void call_CopyByEightWords_battle_initCustomScreen_8026840(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
}

typedef struct { u32 r2, r4, r6; } call_tilemap_stampTileIndexRect_8027CCC_result;
/* register form: generated wrapper: tilemap_stampTileIndexRect_8027CCC has no typed C interface yet */
static inline call_tilemap_stampTileIndexRect_8027CCC_result call_tilemap_stampTileIndexRect_8027CCC(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(tilemap_stampTileIndexRect_8027CCC);
    return (call_tilemap_stampTileIndexRect_8027CCC_result){ R2, R4, R6 };
}

u32 list_selectable_candidates(u8 *work);
/* generated wrapper: battle_buildSelectableNaviList_8029EF8 calls its typed function list_selectable_candidates directly (C values, no guest registers) */
static inline u32 call_battle_buildSelectableNaviList_8029EF8(u8 *work) {
    return list_selectable_candidates(work);
}

typedef struct { u32 r4, r5, r6; } call_gfx_flushDataListAndContinue_802811C_result;
/* register form: generated wrapper: gfx_flushDataListAndContinue_802811C has no typed C interface yet */
static inline call_gfx_flushDataListAndContinue_802811C_result call_gfx_flushDataListAndContinue_802811C(u32 r5) {
    R5 = r5;
    GUEST_CALL(gfx_flushDataListAndContinue_802811C);
    return (call_gfx_flushDataListAndContinue_802811C_result){ R4, R5, R6 };
}

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_initCustomScreen_8026840(void) {
    return get_battle_mode();
}

typedef struct { u32 r4, r5, r6; } call_tickBeastOutCounter_802A49C_result;
/* register form: generated wrapper: tickBeastOutCounter_802A49C has no typed C interface yet */
static inline call_tickBeastOutCounter_802A49C_result call_tickBeastOutCounter_802A49C(u32 r5) {
    R5 = r5;
    GUEST_CALL(tickBeastOutCounter_802A49C);
    return (call_tickBeastOutCounter_802A49C_result){ R4, R5, R6 };
}

void beast_update_out_counter(Toolkit *toolkit, S20364C0 *dest);
/* generated wrapper: battle_updateBeastOutCounter_802A40C calls its typed function beast_update_out_counter directly (C values, no guest registers) */
static inline void call_battle_updateBeastOutCounter_802A40C_battle_initCustomScreen_8026840(S20364C0 *dest) {
    beast_update_out_counter(&eToolkit, dest);
}

void compact_folder_chip_list(void);
/* generated wrapper: battle_compactFolderChipList_802945A calls its typed function compact_folder_chip_list directly (C values, no guest registers) */
static inline void call_battle_compactFolderChipList_802945A_battle_initCustomScreen_8026840(void) {
    compact_folder_chip_list();
}

void expire_battle_flag(Rec_expire_battle_flag_battleObject *battleObject);
/* generated wrapper: expireBattleFlag_802A646 calls its typed function expire_battle_flag directly (C values, no guest registers) */
static inline void call_expireBattleFlag_802A646(u32 battleObject) {
    expire_battle_flag(G(Rec_expire_battle_flag_battleObject, battleObject));
}

typedef struct { u32 r0, r2, r3, r4; } call_battle_countFolderChips_8027D58_result;
/* register form: generated wrapper: battle_countFolderChips_8027D58 has no typed C interface yet */
static inline call_battle_countFolderChips_8027D58_result call_battle_countFolderChips_8027D58(void) {
    GUEST_CALL(battle_countFolderChips_8027D58);
    return (call_battle_countFolderChips_8027D58_result){ R0, R2, R3, R4 };
}

void init_chip_select_turn(S20364C0 *chipSelect);
/* generated wrapper: battle_initChipSelectTurn_8027E2C calls its typed function init_chip_select_turn directly (C values, no guest registers) */
static inline void call_battle_initChipSelectTurn_8027E2C(S20364C0 *chipSelect) {
    init_chip_select_turn(chipSelect);
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_customScreenReloadFromChipEntries_8028250_result_battle_initCustomScreen_8026840;
/* register form: generated wrapper: battle_customScreenReloadFromChipEntries_8028250 has no typed C interface yet */
static inline call_battle_customScreenReloadFromChipEntries_8028250_result_battle_initCustomScreen_8026840 call_battle_customScreenReloadFromChipEntries_8028250_battle_initCustomScreen_8026840(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_customScreenReloadFromChipEntries_8028250);
    return (call_battle_customScreenReloadFromChipEntries_8028250_result_battle_initCustomScreen_8026840){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7; } call_sprite_CopyObjTilesToVramSlot_80281D4_result_battle_initCustomScreen_8026840;
/* register form: generated wrapper: sprite_CopyObjTilesToVramSlot_80281D4 has no typed C interface yet */
static inline call_sprite_CopyObjTilesToVramSlot_80281D4_result_battle_initCustomScreen_8026840 call_sprite_CopyObjTilesToVramSlot_80281D4_battle_initCustomScreen_8026840(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_CopyObjTilesToVramSlot_80281D4);
    return (call_sprite_CopyObjTilesToVramSlot_80281D4_result_battle_initCustomScreen_8026840){ R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6; } call_customScreen_redrawChipSlot_8029CD4_result_battle_initCustomScreen_8026840;
/* register form: generated wrapper: customScreen_redrawChipSlot_8029CD4 has no typed C interface yet */
static inline call_customScreen_redrawChipSlot_8029CD4_result_battle_initCustomScreen_8026840 call_customScreen_redrawChipSlot_8029CD4_battle_initCustomScreen_8026840(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(customScreen_redrawChipSlot_8029CD4);
    return (call_customScreen_redrawChipSlot_8029CD4_result_battle_initCustomScreen_8026840){ R2, R3, R4, R5, R6 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battleObject_runCustomScreenChipPickerEffect_8028476_result_battle_initCustomScreen_8026840;
/* register form: generated wrapper: battleObject_runCustomScreenChipPickerEffect_8028476 has no typed C interface yet */
static inline call_battleObject_runCustomScreenChipPickerEffect_8028476_result_battle_initCustomScreen_8026840 call_battleObject_runCustomScreenChipPickerEffect_8028476_battle_initCustomScreen_8026840(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_runCustomScreenChipPickerEffect_8028476);
    return (call_battleObject_runCustomScreenChipPickerEffect_8028476_result_battle_initCustomScreen_8026840){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void update_player_object_slot(void);
/* generated wrapper: sub_8015940 calls its typed function update_player_object_slot directly (C values, no guest registers) */
static inline void call_sub_8015940(void) {
    update_player_object_slot();
}

typedef struct { u32 r2; } call_battle_ClearPendingEventFlag_802A0EC_result;
/* register form: generated wrapper: battle_ClearPendingEventFlag_802A0EC has no typed C interface yet */
static inline call_battle_ClearPendingEventFlag_802A0EC_result call_battle_ClearPendingEventFlag_802A0EC_battle_initCustomScreen_8026840(void) {
    GUEST_CALL(battle_ClearPendingEventFlag_802A0EC);
    return (call_battle_ClearPendingEventFlag_802A0EC_result){ R2 };
}

static void init_custom_screen(BattleState *actor) {
    const u32 screen = A_eS20364C0;
    BattleState *battle = eToolkit.BattleStatePtr;

    /* Reset shared battle data on the first turn. */
    if (battle->BattlePhase == 0) {
        call_ZeroFillByWord_battle_initCustomScreen_8026840(A_dword_20349A0, 0x14);
        call_battle_setUnk20349A5Flag_802A210(actor);
    }

    call_ClearCustGauge_battle_initCustomScreen_8026840();
    call_dispatch_801DACC_battle_initCustomScreen_8026840(0x30172);
    call_dispatch_801DACC_battle_initCustomScreen_8026840(0x400);
    call_flags_clearBits_eStruct2035280_801BED6_battle_initCustomScreen_8026840(0x20130);

    /* Choose the layout with Navi selection when available. */
    battle = eToolkit.BattleStatePtr;
    u32 side = battle->PlayerSide;
    u32 navi = call_GetBattleNaviStatsByte(side, 0x29);
    u32 tilemap = A_byte_86E625C;

    if (navi == 0) {
        u32 canSelect = call_sub_8029F70(screen).r0;
        if (canSelect != 0) {
            u32 emotion = call_battle_getActorEmotion_802A564_battle_initCustomScreen_8026840(G(Rec_battle_getActorEmotion_actor, screen)).r0;
            if (emotion != 5) {
                u32 available = call_countUnmaskedEventFlags_8029EC8();
                if (available != 0)
                    tilemap = A_battleCustomScreenTilemap_86E64B4;
            }
        }
    }

    call_CopyByEightWords_battle_initCustomScreen_8026840(tilemap, A_unk_2035000, 0x258);

    /* Continue the tile sequence across rectangles and palette changes. */
    const Rec_byte_8027B2C *rect = byte_8027B2C;
    u32 tile = 0x9B;
    u32 height;
    do {
        tile = (tile & 0xFFF) | (rect->unk_04 << 12);
        u32 x = rect->unk_00;
        u32 y = rect->unk_01;
        u32 width = rect->unk_02;
        height = rect->unk_03;
        u32 layer = rect->unk_05;

        tile = call_tilemap_stampTileIndexRect_8027CCC(
            x, y, tile, width, height, layer).r2;
        rect += 1;
    } while (rect->unk_00 != 0xFF);

    /* Initialize the Custom Screen for the player's current Navi. */
    call_ZeroFillByWord_battle_initCustomScreen_8026840(screen, 0x70);
    battle = eToolkit.BattleStatePtr;
    side = battle->PlayerSide;
    navi = call_GetBattleNaviStatsByte(side, 0x29);

    ST8(screen + 0x10, navi);
    ST8(screen + 0x11, navi);
    ST8(screen + 0x15, navi);
    ST16(screen + 0x3A, 0);
    ST16(screen + 0x38, 0);
    ST8(screen + 0x04, 1);
    ST8(screen + 0x0C, 0xFF);

    u32 canSelect = call_sub_8029F70(screen).r0;
    if (canSelect != 0) {
        u32 emotion = call_battle_getActorEmotion_802A564_battle_initCustomScreen_8026840(G(Rec_battle_getActorEmotion_actor, screen)).r0;
        if (emotion != 5) {
            u32 naviCount = call_battle_buildSelectableNaviList_8029EF8(G(u8, screen));
            ST8(screen + 0x18, naviCount);
        }
    }

    call_gfx_flushDataListAndContinue_802811C(screen);
    ST8(screen + 0x09, 0x1A);
    ST16(screen + 0x20, 0xFFFF);

    /* Advance the battle phase and apply the mode-specific selection. */
    battle = eToolkit.BattleStatePtr;
    u32 phase = battle->BattlePhase;
    battle->BattlePhase = phase + 1;

    u32 mode = call_GetBattleMode_battle_initCustomScreen_8026840();
    if (phase == 0) {
        ST8(screen + 0x0C, byte_80269BC[mode]);
    } else if (mode == 5) {
        call_battle_getActorEmotion_802A564_result_battle_initCustomScreen_8026840 emotion =
            call_battle_getActorEmotion_802A564_battle_initCustomScreen_8026840(G(Rec_battle_getActorEmotion_actor, screen));
        if (emotion.r3 == 0)
            ST8(screen + 0x0C, 5);
    }

    /* Update turn counters and prepare the remaining folder chips. */
    call_tickBeastOutCounter_802A49C(screen);
    call_battle_updateBeastOutCounter_802A40C_battle_initCustomScreen_8026840(G(S20364C0, screen));
    call_battle_compactFolderChipList_802945A_battle_initCustomScreen_8026840();
    call_expireBattleFlag_802A646(screen);

    u32 chipCount = call_battle_countFolderChips_8027D58().r0;
    ST8(screen + 0x05, chipCount);
    call_battle_initChipSelectTurn_8027E2C(G(S20364C0, screen));
    call_battle_customScreenReloadFromChipEntries_8028250_battle_initCustomScreen_8026840(1);

    /* Reset all five chip slots before starting the picker effect. */
    call_customScreen_redrawChipSlot_8029CD4_result_battle_initCustomScreen_8026840 redraw;
    for (s32 slot = 4; slot >= 0; --slot) {
        call_sprite_CopyObjTilesToVramSlot_80281D4_battle_initCustomScreen_8026840(0x1FF, slot);
        redraw = call_customScreen_redrawChipSlot_8029CD4_battle_initCustomScreen_8026840(slot, 0, 1);
    }

    call_battleObject_runCustomScreenChipPickerEffect_8028476_battle_initCustomScreen_8026840(
        redraw.r2, redraw.r3, height, screen, (uintptr_t)rect);
    call_sub_8015940();
    call_battle_ClearPendingEventFlag_802A0EC_battle_initCustomScreen_8026840();
}

Next battle_initCustomScreen_8026840(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    init_custom_screen(G(BattleState, saved5));
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── camera_isObjectInFrontOfCamera_80269D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 objectByte; u32 auxResult; bool carry; bool overflow; } call_battle_GetObjectByteAt14_800A9E2_result;
/* register form: generated wrapper: battle_GetObjectByteAt14_800A9E2 has no typed C interface yet */
static inline call_battle_GetObjectByteAt14_800A9E2_result call_battle_GetObjectByteAt14_800A9E2(u32 objectIndex) {
    R0 = objectIndex;
    GUEST_CALL(battle_GetObjectByteAt14_800A9E2);
    return (call_battle_GetObjectByteAt14_800A9E2_result){ R0, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Mask for the object-byte test: bits 0 and 2 mark an object in front of the camera. */
enum { OBJECT_IN_FRONT_MASK = 5 };

/* Returns 1 if the object byte (queried for slot 0) has any in-front bit set, else 0. */
u32 object_isInFrontOfCamera(void) {
    u32 objectByte = call_battle_GetObjectByteAt14_800A9E2(0).objectByte;

    if ((objectByte & OBJECT_IN_FRONT_MASK) == 0)
        return 0;
    return 1;
}

/* camera_isObjectInFrontOfCamera_80269D0: returns 1 if the current battle actor is in front of
 * the camera, else 0; the second output is the in-front mask. */
Next camera_isObjectInFrontOfCamera_80269D0(void) {
    R0 = object_isInFrontOfCamera();
    R1 = OBJECT_IN_FRONT_MASK;
    RETURN_TO_CALLER();
}

/* ── camera_shouldApplyBgScrollToBothLayerPairs_80269E2 ── */
/* Jump offsets the chip-select check accepts as the first byte. */
static const u8 CHIP_SELECT_FIRST_BYTE_ALLOWED[] = {
    0x00, 0x08,
};

/* Jump offsets the chip-select check accepts as the second byte. */
static const u8 CHIP_SELECT_SECOND_BYTE_ALLOWED[] = {
    0x00, 0x08, 0x04, 0x0C, 0x2C, 0x30,
    0x34, 0x10, 0x14, 0x18, 0x1C, 0x20,
};

/* Value the rejected path compares the second byte against. It is itself in the
 * allowed list, so a rejected second byte can never equal it, and the not-equal
 * flags are left set. */
enum {
    CHIP_SELECT_REJECT_COMPARE = 0x20,
};

/* Result of the chip-select check. allowed is 1 or 0. cmp_lhs and cmp_rhs are the
 * operands of the last compare, which sets the flags the caller sees. */

/* True when value appears in the first count entries of table. */
static bool table_contains(const u8 *table, u32 count, u8 value) {
    for (u32 i = 0; i < count; i++) {
        if (table[i] == value)
            return true;
    }
    return false;
}

/* Byte 0 of the chip-select table is allowed when it is in the first-byte list. */
static bool is_allowed_first_byte(u8 value) {
    return table_contains(CHIP_SELECT_FIRST_BYTE_ALLOWED,
                          sizeof(CHIP_SELECT_FIRST_BYTE_ALLOWED) / sizeof(CHIP_SELECT_FIRST_BYTE_ALLOWED[0]),
                          value);
}

/* Byte 1 of the chip-select table is allowed when it is in the second-byte list. */
static bool is_allowed_second_byte(u8 value) {
    return table_contains(CHIP_SELECT_SECOND_BYTE_ALLOWED,
                          sizeof(CHIP_SELECT_SECOND_BYTE_ALLOWED) / sizeof(CHIP_SELECT_SECOND_BYTE_ALLOWED[0]),
                          value);
}

ChipSelectCheck check_chip_select_offsets(void) {
    u8 first_byte = eS20364C0.JumpOffset00;
    u8 second_byte = eS20364C0.JumpOffset01;
    ChipSelectCheck check;

    if (is_allowed_first_byte(first_byte)) {
        check.allowed = 1;
        check.cmp_lhs = first_byte;
        check.cmp_rhs = first_byte;
    } else if (is_allowed_second_byte(second_byte)) {
        check.allowed = 1;
        check.cmp_lhs = second_byte;
        check.cmp_rhs = second_byte;
    } else {
        /* Not allowed: the last compare is the second byte against the reject value,
         * which differs, so the not-equal flags stay set. */
        check.allowed = 0;
        check.cmp_lhs = second_byte;
        check.cmp_rhs = CHIP_SELECT_REJECT_COMPARE;
    }
    return check;
}

/* camera_shouldApplyBgScrollToBothLayerPairs_80269E2() -> allowed flag, sets flags from the last compare. */
Next camera_shouldApplyBgScrollToBothLayerPairs_80269E2(void) {
    ChipSelectCheck check = check_chip_select_offsets();
    R0 = check.allowed;
    SET_FLAGS_CMP((u32)check.cmp_lhs, (u32)check.cmp_rhs);
    RETURN_TO_CALLER();
}

/* ── battle_endSequenceDispatchStateTick_8026A28 ── */
/* Dispatch one step of the state machine whose object lives at eS20364C0.
 *
 * The object's state byte (oS20364C0_JumpOffset00) selects an entry in the
 * handler table at off_8026A3C:
 *   +0  battle_allocActorAndStartAffine_8026A50
 *   +4  custMenuMainMaybe_8026A88        (custom menu main loop)
 *   +8  object_runFrameUpdate_8026A6C
 * The chosen handler is called with the object pointer set to the state
 * object, and the state byte and table entry left as they are. Whatever the
 * handler leaves behind passes straight through to this routine's caller.
 * Only the object pointer is restored afterwards, matching the original's
 * saved-register push and pop. */

/* Typed lookups used by the dispatcher. */

/* Read the state byte of the state object. */
static u32 object_stateByte(void) {
    return eS20364C0.JumpOffset00;
}

/* Read the handler address for a state byte from the jump table. */
static u32 state_handlerAddress(u32 stateByte) {
    return off_8026A3C[stateByte / sizeof(*off_8026A3C)];
}

/* register form: the handler is reached through the object's jump table by a
 * code-address call, and the register state it leaves behind is this routine's
 * output contract. No typed signature can express a call that returns many
 * live values at once, so run_state_step cannot be made register-free and
 * stays in register form. Its lookups are typed and live above. */
static void run_state_step(void) {
    u32 callerObjectPointer = R5;        /* saved caller's object pointer */

    R5 = A_eS20364C0;                    /* the state object (self) */
    u32 stateByte = object_stateByte();
    R0 = stateByte;                      /* live at handler entry, as in the original */
    R1 = state_handlerAddress(stateByte);

    GUEST_CALL_ADDR(R1);                 /* run the selected handler */

    R5 = callerObjectPointer;            /* restore the caller's object pointer */
}

Next battle_endSequenceDispatchStateTick_8026A28(void) {
    run_state_step();
    RETURN_TO_CALLER();
}

/* ── battle_allocActorAndStartAffine_8026A50 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 actor_index; } call_battle_allocateActorIndex_802FE48_result;
/* register form: generated wrapper: battle_allocateActorIndex_802FE48 has no typed C interface yet */
static inline call_battle_allocateActorIndex_802FE48_result call_battle_allocateActorIndex_802FE48(void) {
    GUEST_CALL(battle_allocateActorIndex_802FE48);
    return (call_battle_allocateActorIndex_802FE48_result){ R0 };
}

typedef struct { u32 scratch_a, scratch_b, scratch_c, scratch_d, scratch_e, scratch_f, scratch_g; bool c, v; } call_sprite_setAffineTransform_802FE7A_result;
/* register form: generated wrapper: sprite_setAffineTransform_802FE7A has no typed C interface yet */
static inline call_sprite_setAffineTransform_802FE7A_result call_sprite_setAffineTransform_802FE7A(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_setAffineTransform_802FE7A);
    return (call_sprite_setAffineTransform_802FE7A_result){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    AFFINE_START_SIZE = 0x40,   /* width and height given to a new actor's affine transform */
    ACTOR_STATE_AFFINE_STARTED = 4  /* state the actor moves to once its transform is set up */
};

/* Set up a freshly spawned actor for affine sprite drawing: allocate an actor
 * index, store it in the actor record, start the affine transform for that
 * index, then advance the actor's state. Always returns 0. */
static u32 init_affine_actor(S20364C0 *actor) {
    u32 actor_index = call_battle_allocateActorIndex_802FE48().actor_index;

    actor->ActorIndex = actor_index;

    call_sprite_setAffineTransform_802FE7A(0, AFFINE_START_SIZE, AFFINE_START_SIZE, actor_index);

    /* one word store: sets the state byte and clears the three step bytes after it */
    *(u32 *)&actor->JumpOffset00 = ACTOR_STATE_AFFINE_STARTED;
    return 0;
}

/* Allocate an actor index for the object and start its affine transform. */
Next battle_allocActorAndStartAffine_8026A50(void) {
    R0 = init_affine_actor(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── object_runFrameUpdate_8026A6C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r8, r9, r10, r11, r12; } call_battle_customGauge_EndTurn_8027D78_result;
/* register form: generated wrapper: battle_customGauge_EndTurn_8027D78 has no typed C interface yet */
static inline call_battle_customGauge_EndTurn_8027D78_result call_battle_customGauge_EndTurn_8027D78_object_runFrameUpdate_8026A6C(void) {
    GUEST_CALL(battle_customGauge_EndTurn_8027D78);
    return (call_battle_customGauge_EndTurn_8027D78_result){ R4, R5, R6, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3; } call_flags_clearFlagWordBit_802FE6A_result;
/* register form: generated wrapper: flags_clearFlagWordBit_802FE6A has no typed C interface yet */
static inline call_flags_clearFlagWordBit_802FE6A_result call_flags_clearFlagWordBit_802FE6A(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearFlagWordBit_802FE6A);
    return (call_flags_clearFlagWordBit_802FE6A_result){ R3 };
}

typedef struct { u32 r5; } call_screenFade_resetSecondSlot_80062EC_result;
/* register form: generated wrapper: screenFade_resetSecondSlot_80062EC has no typed C interface yet */
static inline call_screenFade_resetSecondSlot_80062EC_result call_screenFade_resetSecondSlot_80062EC(u32 r5) {
    R5 = r5;
    GUEST_CALL(screenFade_resetSecondSlot_80062EC);
    return (call_screenFade_resetSecondSlot_80062EC_result){ R5 };
}

typedef struct { u32 r3, r4, r5, r6, r10; } call_sound_playCrossTransformationJingle_802A3CC_result;
/* register form: generated wrapper: sound_playCrossTransformationJingle_802A3CC has no typed C interface yet */
static inline call_sound_playCrossTransformationJingle_802A3CC_result call_sound_playCrossTransformationJingle_802A3CC(void) {
    GUEST_CALL(sound_playCrossTransformationJingle_802A3CC);
    return (call_sound_playCrossTransformationJingle_802A3CC_result){ R3, R4, R5, R6, R10 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r8, r9, r10, r11, r12; } call_battle_DispatchPendingEvent_802A0F8_result;
/* register form: generated wrapper: battle_DispatchPendingEvent_802A0F8 has no typed C interface yet */
static inline call_battle_DispatchPendingEvent_802A0F8_result call_battle_DispatchPendingEvent_802A0F8(void) {
    GUEST_CALL(battle_DispatchPendingEvent_802A0F8);
    return (call_battle_DispatchPendingEvent_802A0F8_result){ R2, R3, R4, R5, R6, R8, R9, R10, R11, R12 };
}

/* Per-frame update for a battle object: runs the custom gauge end-turn step,
 * clears the object's flag bit, then dispatches pending battle events.
 * Each step may hand back the object pointer in r5, so later steps use the
 * latest one. Returns the object's byte at +4 (the original's final ldrb). */
static u32 battle_object_frame_update(S20364C0 *object) {
    u32 flagBit;

    object = G(S20364C0, call_battle_customGauge_EndTurn_8027D78_object_runFrameUpdate_8026A6C().r5);

    flagBit = object->ActorIndex;
    call_flags_clearFlagWordBit_802FE6A(flagBit);

    object = G(S20364C0, call_screenFade_resetSecondSlot_80062EC((u32)(uintptr_t)object).r5);

    object = G(S20364C0, call_sound_playCrossTransformationJingle_802A3CC().r5);

    object = G(S20364C0, call_battle_DispatchPendingEvent_802A0F8().r5);

    return object->Unk_04;
}

/* object_runFrameUpdate_8026A6C: r5 = object -> r0 = byte at object+4 */
Next object_runFrameUpdate_8026A6C(void) {
    R0 = battle_object_frame_update(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── custMenuMainMaybe_8026A88 ── */
/* Register contract for the custom-menu state machine step:
 * dispatches the handler selected by oS20364C0_JumpOffset01 from the table at
 * off_8026AA4, then runs the shared per-frame update custMenu_dispatchState_802A2B0. Both are
 * called with the menu work area (0x020364C0) in r5; the state handler also
 * receives the raw table offset in r0 and its own table entry in r1, exactly
 * as the original's jump-table dispatch leaves the registers. */

/* register form: calls the custom-menu state handlers (battle_custMenuAnimateCursorToOK_8026B04,
 * custMenuUpdateWaitSelectionState_8026CCC, scrollStrip_update_8026BF4, battleObject_chipSelectOverlayTick,
 * sub_8026DB0, battle_endChipSelectionBeginTurn_8026DC4, chatbox_stateMaybeFinishText_8026E4C,
 * battle_updateObjectByKind_8026E98, battle_runTutorialDialog_8026FC0, battleObject_chipSelectStateTick, customScreen_runShuffleFrameStep_80271F8,
 * chatbox_dispatchStateHandler_802728C, battleObject_dispatchModeHandler_80273A4, chatbox_resetTextStateIfHidden_80273EC,
 * customScreen_chipSelectTick_8027406, sub_802753E, battleObject_chipSelectUpdate, battleObjectStep, battleObject_chipSelectAnimTick_802770C,
 * battle_customScreen_playOpenAnimStep_8027834, battle_customScreenChipUseAnimStep, battle_customScreen_refreshSlotStrip_802794A, battleObject_chipSelectTick, battleObject_tickPhaseDispatch_8027A58) outside
 * this file; they have no typed C interface yet */
static void run_state_handler(u32 state_offset, S20364C0 *self) {
    u32 handler = LD32(A_off_8026AA4 + state_offset);

    R0 = state_offset;  /* handlers see the table offset in r0 */
    R1 = handler;       /* the original holds the table entry in r1 across bx */
    R5 = (u32)(uintptr_t)self;          /* handlers receive the menu work area in r5 */

    /* JumpOffset01 always holds one of the word offsets into the handler
     * table, so switch on it directly; the table entry above is what the
     * original would have jumped through. */
    switch (state_offset) {
    case 0x00: GUEST_CALL(battle_custMenuAnimateCursorToOK_8026B04); break;
    case 0x04: GUEST_CALL(custMenuUpdateWaitSelectionState_8026CCC); break;
    case 0x08: GUEST_CALL(scrollStrip_update_8026BF4); break;
    case 0x0C: GUEST_CALL(battleObject_chipSelectOverlayTick); break;
    case 0x10: GUEST_CALL(sub_8026DB0); break;
    case 0x14: GUEST_CALL(battle_endChipSelectionBeginTurn_8026DC4); break;
    case 0x18: GUEST_CALL(chatbox_stateMaybeFinishText_8026E4C); break;
    case 0x1C: GUEST_CALL(battle_updateObjectByKind_8026E98); break;
    case 0x20: GUEST_CALL(battle_runTutorialDialog_8026FC0); break;
    case 0x24: GUEST_CALL(battleObject_chipSelectStateTick); break;
    case 0x28: GUEST_CALL(customScreen_runShuffleFrameStep_80271F8); break;
    case 0x2C: GUEST_CALL(chatbox_dispatchStateHandler_802728C); break;
    case 0x30: GUEST_CALL(battleObject_dispatchModeHandler_80273A4); break;
    case 0x34: GUEST_CALL(chatbox_resetTextStateIfHidden_80273EC); break;
    case 0x38: GUEST_CALL(customScreen_chipSelectTick_8027406); break;
    case 0x3C: GUEST_CALL(sub_802753E); break;
    case 0x40: GUEST_CALL(battleObject_chipSelectUpdate); break;
    case 0x44: GUEST_CALL(battleObjectStep); break;
    case 0x48: GUEST_CALL(battleObject_chipSelectAnimTick_802770C); break;
    case 0x4C: GUEST_CALL(battle_customScreen_playOpenAnimStep_8027834); break;
    case 0x50: GUEST_CALL(battle_customScreenChipUseAnimStep); break;
    case 0x54: GUEST_CALL(battle_customScreen_refreshSlotStrip_802794A); break;
    case 0x58: GUEST_CALL(battleObject_chipSelectTick); break;
    case 0x5C: GUEST_CALL(battleObject_tickPhaseDispatch_8027A58); break;
    default: break; /* unreachable: the state byte is always a table offset */
    }
}

/* register form: calls custMenu_dispatchState_802A2B0 outside this file, which has no typed C interface yet */
static void run_menu_update(u32 self) {
    R5 = self;  /* custMenu_dispatchState_802A2B0 receives the menu work area in r5 */
    GUEST_CALL(custMenu_dispatchState_802A2B0);
}

typedef struct CustMenuStepResult {
    u32 result;      /* value for r0: always 0 */
    u32 caller_r5;   /* value for r5: the original pushes/pops r5 around the dispatch */
} CustMenuStepResult;

/* Advance the custom menu state machine one frame: run the handler for the
 * current state, then the shared per-frame update. r0 comes back 0 (the
 * original's `movs r0,#0`, which sets Z set / N clear and leaves C/V alone). */
static CustMenuStepResult cust_menu_main_step(u32 caller_r5) {
                    /* fixed work area 0x020364C0 */
    u32 state_offset = eS20364C0.JumpOffset01;

    run_state_handler(state_offset, &eS20364C0);
    run_menu_update(A_eS20364C0);

    {
        CustMenuStepResult out;
        out.result = 0;
        out.caller_r5 = caller_r5;
        return out;
    }
}

/* custMenuMainMaybe_8026A88(void) -> r0 = 0 with Z set / N clear (from the
 * original's final `movs r0,#0`), r5 preserved, other registers as the
 * callees leave them. */
Next custMenuMainMaybe_8026A88(void) {
    CustMenuStepResult out = cust_menu_main_step(R5);
    R0 = out.result;
    R5 = out.caller_r5;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_custMenuAnimateCursorToOK_8026B04 ── */
/* Number of tile entries per animation row */
#define TILEMAP_COLS       0x14
/* Byte stride between successive tilemap columns */
#define TILEMAP_STRIDE     0x1E
/* Total animation countdown value */
#define TILE_ANIM_TOTAL    0x78
/* Tile rows per animation frame */
#define TILE_ROW_COUNT     0xF
/* Camera scroll step (dword_8026CC8) */
#define CAMERA_SCROLL_STEP 0x18000
/* Jump offset for the trigger-selection state */
#define JUMP_OFFSET_TRIGGER   0x2C
/* Jump offset for wait-selection state */
#define JUMP_OFFSET_WAIT_SEL  4

/* register form: calls PlaySoundEffect outside this file, which has no typed C interface yet */
static void play_sound_effect(u32 sound_id) {
    R0 = sound_id;
    GUEST_CALL(PlaySoundEffect);
}

/* register form: calls battle_setNaviStatusGfx_801E71C outside this file, which has no typed C interface yet */
static void bg_scroll_apply(u32 scroll_delta, u32 progress) {
    R0 = scroll_delta;
    R1 = progress;
    GUEST_CALL(battle_setNaviStatusGfx_801E71C);
}

/* register form: calls dispatch_801DACC outside this file, which has no typed C interface yet */
static void dispatch_bg_flags(u32 flags) {
    R0 = flags;
    GUEST_CALL(dispatch_801DACC);
}

/* register form: calls battle_eStruct2035280_postEvent_801E0A0 outside this file, which has no typed C interface yet */
static void tile_bg_setup(u32 rows, u32 start) {
    R0 = rows;
    R1 = start;
    GUEST_CALL(battle_eStruct2035280_postEvent_801E0A0);
}

/* register form: calls bgmap_WriteTileIdAtBlock_800187C outside this file, which has no typed C interface yet */
static void write_bg_tile(u32 row, u32 col, u32 bg_index, u16 tile_id) {
    R0 = row;
    R1 = col;
    R2 = bg_index;
    R3 = tile_id;
    GUEST_CALL(bgmap_WriteTileIdAtBlock_800187C);
}

/* register form: calls GetBattleMode outside this file, which has no typed C interface yet */
static u32 get_battle_mode_sub_8026B04(void) {
    GUEST_CALL(GetBattleMode);
    return R0;
}

/* register form: calls RetrieveAndRenderEnemyVirusNamesInBattle_801E574 outside this file, which has no typed C interface yet */
static void render_enemy_virus_names(void) {
    GUEST_CALL(RetrieveAndRenderEnemyVirusNamesInBattle_801E574);
}

/* register form: calls battle_damagePlayerLeave1HP_8013FD0 outside this file, which has no typed C interface yet */
static void damage_player_leave_1hp(u32 player_index) {
    R0 = player_index;
    GUEST_CALL(battle_damagePlayerLeave1HP_8013FD0);
}

/* register form: battleObject_chipSelectAnimTick_8029C08 reads r2-r7 as object method state carried across the
 * entire function's register flow (camera ptr in r2, scroll const in r3, etc.).
 * Typed C cannot express "value lives in a specific guest register across multiple calls." */
static void s20364c0_finalize(u32 self) {
    R5 = self;
    GUEST_CALL(battleObject_chipSelectAnimTick_8029C08);
}

/* Update the tile-scrolling battle object (S20364C0).
 * self:    pointer to the state struct (r5)
 * toolkit: global toolkit pointer (r10)
 * r4, r6:  caller-saved values that battleObject_chipSelectAnimTick_8029C08 reads via those registers.
 * R2/R3 are written as guest registers inside the camera path because the game
 * passes them forward through multiple GUEST_CALLs to battleObject_chipSelectAnimTick_8029C08. */
static void s20364c0_update(S20364C0 *self, Toolkit *toolkit, u32 r4, u32 r6) {
    /* --- Initialization (only when state flag is zero) --- */
    if (LD8((u32)(uintptr_t)self + oS20364C0_StateHandled) == 0) {
        play_sound_effect(SOUND_SELECT_79);

        Rec_s20364c0_update_render_info *render_info = G(Rec_s20364c0_update_render_info, LD32((u32)(uintptr_t)toolkit + oToolkit_RenderInfoPtr));
        ST16((u32)(uintptr_t)render_info + 0x18, TILE_ANIM_TOTAL);

        bg_scroll_apply(0, (u32)(uintptr_t)render_info);
        dispatch_bg_flags(0x80);
        tile_bg_setup(TILE_ROW_COUNT, 0);

        ST32((u32)(uintptr_t)self + 0x44, TILE_ROW_COUNT);
        ST32((u32)(uintptr_t)self + 0x40, TILE_ANIM_TOTAL);
        ST8((u32)(uintptr_t)self + oS20364C0_StateHandled, TILE_ANIM_TOTAL);
    }

    /* --- Tile-rendering loop --- */
    u32 progress = LD32((u32)(uintptr_t)self + 0x40) - 0xc;
    u32 rows = ((4 & progress) >> 2) + 1;

    for (u32 row_iter = 0; row_iter < rows; row_iter++) {
        u32 tile_index = LD32((u32)(uintptr_t)self + 0x44) - 1;
        ST32((u32)(uintptr_t)self + 0x44, tile_index);
        u32 tilemap_ptr = A_unk_2035000 + tile_index * 2;

        for (u32 col = 0; col < TILEMAP_COLS; col++) {
            u16 tile_id = LD16(tilemap_ptr);
            write_bg_tile(tile_index, col, 3, tile_id);
            tilemap_ptr += TILEMAP_STRIDE;
        }
    }

    /* --- Camera adjustment: if not in battle mode 1, scroll camera up --- */
    if (get_battle_mode_sub_8026B04() != 1) {
        Rec_s20364c0_update_camera *camera = G(Rec_s20364c0_update_camera, LD32((u32)(uintptr_t)toolkit + oToolkit_CameraPtr));
        ST32((u32)(uintptr_t)camera + 0x34, LD32((u32)(uintptr_t)camera + 0x34) - CAMERA_SCROLL_STEP);
        /* register form: battleObject_chipSelectAnimTick_8029C08 reads r2/r3 as accumulated register state; C locals
         * cannot flow into those guest registers through the intervening GUEST_CALLs */
        R2 = (u32)(uintptr_t)camera;
        R3 = CAMERA_SCROLL_STEP;
    }

    /* --- Write back progress and scroll position --- */
    ST32((u32)(uintptr_t)self + 0x40, progress);
    Rec_s20364c0_update_render_info *render_info = G(Rec_s20364c0_update_render_info, LD32((u32)(uintptr_t)toolkit + oToolkit_RenderInfoPtr));
    ST16((u32)(uintptr_t)render_info + 0x18, progress);
    bg_scroll_apply(TILE_ANIM_TOTAL - progress, progress);

    /* --- When animation completes (progress reached zero): resolve outcome --- */
    if (progress == 0) {
        BattleState *battle_state = G(BattleState, LD32((u32)(uintptr_t)toolkit + oToolkit_BattleStatePtr));

        if (LD8((u32)(uintptr_t)battle_state + oBattleState_BattlePhase) == 1) {
            render_enemy_virus_names();
        } else {
            damage_player_leave_1hp(0);
            damage_player_leave_1hp(1);
        }

        /* Choose next state based on the mode byte in self */
        u8 mode = LD8((u32)(uintptr_t)self + oS20364C0_FirstBattleTutorialStep);
        bool go_wait;

        if (mode == 0xFF) {
            go_wait = true;
        } else if (mode != 5) {
            go_wait = false;
        } else {
            Rec_s20364c0_update_bs *bs = G(Rec_s20364c0_update_bs, LD32((u32)(uintptr_t)toolkit + oToolkit_BattleStatePtr));
            go_wait = (LD8((u32)(uintptr_t)bs + 7) >= 5);
        }

        if (go_wait) {
            ST8((u32)(uintptr_t)self + oS20364C0_JumpOffset01, JUMP_OFFSET_WAIT_SEL);
        } else {
            ST8((u32)(uintptr_t)self + oS20364C0_JumpOffset01, JUMP_OFFSET_TRIGGER);
        }
        ST16((u32)(uintptr_t)self + oS20364C0_StateHandled, 0);
    }

    /* --- Finalize: call object method that produces this function's return registers --- */
    s20364c0_finalize((u32)(uintptr_t)self);
}

/* battle_custMenuAnimateCursorToOK_8026B04(r5=self, r10=toolkit, r4, r6=state for battleObject_chipSelectAnimTick_8029C08) -> all regs + flags */
Next battle_custMenuAnimateCursorToOK_8026B04(void) {
    s20364c0_update(G(S20364C0, R5), G(Toolkit, R10), R4, R6);
    RETURN_TO_CALLER();
}

/* ── scrollStrip_update_8026BF4 ── */
/* register form: calls dispatch_801DACC outside this file, which has no typed C interface yet */
static void call_dispatch_801DACC(u32 flags) {
    R0 = flags;
    GUEST_CALL(dispatch_801DACC);
}

/* register form: calls sub_8029D80 outside this file, which has no typed C interface yet */
static void call_sub_8029D80(void) {
    GUEST_CALL(sub_8029D80);
}

/* register form: calls clearBattleStateUnk11Flag_800A9D6 outside this file, which has no typed C interface yet */
static void call_clear_battle_state_unk11_flag(u32 bit) {
    R0 = bit;
    GUEST_CALL(clearBattleStateUnk11Flag_800A9D6);
}

/* register form: CopyBackgroundTiles takes 6 args in R0-R5 and clobbers R4-R7
 * which hold the loop's saved self/scroll state; R1-R3 output values flow into
 * the subsequent battleObject_chipSelectAnimTick_8029C08 call as register arguments. */
static void call_copy_bg_tiles(u32 j, u32 i, u32 block, u32 tile_ids, u32 j_size, u32 i_size) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = j; R1 = i; R2 = block; R3 = tile_ids; R4 = j_size; R5 = i_size;
    GUEST_CALL(CopyBackgroundTiles);
    R4 = saved_r4; R5 = saved_r5; R6 = saved_r6; R7 = saved_r7;
}

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_get_battle_mode(void) {
    return get_battle_mode();
}

void set_navi_status_gfx(u8 status_gfx);
/* generated wrapper: battle_setNaviStatusGfx_801E71C calls its typed function set_navi_status_gfx directly (C values, no guest registers) */
static inline void call_sub_801E71C(u32 delta, u32 value) {
    set_navi_status_gfx((u8)delta);
}

ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 chip_select_tick_battleObject_chipSelectAnimTick_8029C08(S20364C0 *obj, Toolkit *toolkit);
/* generated wrapper: battleObject_chipSelectAnimTick_8029C08 calls its typed function chip_select_tick_battleObject_chipSelectAnimTick_8029C08 directly (C values, no guest registers) */
static inline void call_sub_8029C08(S20364C0 *self) {
    chip_select_tick_battleObject_chipSelectAnimTick_8029C08(self, &eToolkit);
}

#define TILE_BLOCK_ALL_ZERO  ((u32)0x08026C88)

/* Background-scroll state update (S20364C0 object in r5, toolkit in r10):
 *  - one-shot init (zero extra pointers, dispatch BG update, clear a battle flag)
 *  - scroll the tile map one column (or two) and copy background tiles
 *  - shift camera by one tile-block unless in battle mode 1
 *  - publish scroll position to state object and render-info
 *  - notify scroll subsystem; wrap at end of strip
 *  - per-frame update callback                                    */
static void sub_8026BF4_impl(S20364C0 *self, Toolkit *toolkit) {
    /* First-run init: set the gate flag, clear extra pointers, dispatch
     * a BG update, and clear battle-state bit 2 of unk11. */
    if (LD8((u32)(uintptr_t)self + oS20364C0_StateHandled) == FALSE) {
        ST32((u32)(uintptr_t)self + oS20364C0_StepTimer2, 0);
        ST32((u32)(uintptr_t)self + oS20364C0_StepTimer, 0);
        ST8((u32)(uintptr_t)self + oS20364C0_StateHandled, TRUE);
        call_dispatch_801DACC(0x2000);
        call_sub_8029D80();
        call_clear_battle_state_unk11_flag(4);
    }

    /* Compute the new scroll position and how many tile columns to copy
     * (2 if bit-2 of scroll_pos is clear, else 1). */
    u32 scroll_pos = LD32((u32)(uintptr_t)self + oS20364C0_StepTimer) + 0xC;
    u32 iterations = (((4u & scroll_pos) >> 2) ^ 1u) + 1u;

    /* Increment the tile counter and copy one column of BG tiles per pass. */
    for (u32 n = iterations; n != 0; n--) {
        u32 j = LD32((u32)(uintptr_t)self + oS20364C0_StepTimer2);
        ST32((u32)(uintptr_t)self + oS20364C0_StepTimer2, j + 1);
        call_copy_bg_tiles(j, 0, 3, TILE_BLOCK_ALL_ZERO, 1, 0x14);
    }

    /* Outside battle mode 1, shift the camera Y by one tile-block (0x18000).
     * R2/R3 must hold the camera pointer and constant as register arguments
     * for the battleObject_chipSelectAnimTick_8029C08 call that follows. */
    if (call_get_battle_mode() != 1) {
        Rec_sub_8026BF4_impl_camera *camera = G(Rec_sub_8026BF4_impl_camera, LD32((u32)(uintptr_t)toolkit + oToolkit_CameraPtr));
        ST32((u32)(uintptr_t)camera + 0x34, LD32((u32)(uintptr_t)camera + 0x34) + 0x18000);
        /* register form: R2/R3 are register args consumed by battleObject_chipSelectAnimTick_8029C08 below */
        R2 = (u32)(uintptr_t)camera;
        R3 = 0x18000;
    }

    /* Publish the new scroll position to the state object and render-info. */
    ST32((u32)(uintptr_t)self + oS20364C0_StepTimer, scroll_pos);
    Rec_sub_8026BF4_impl_render_info *render_info = G(Rec_sub_8026BF4_impl_render_info, LD32((u32)(uintptr_t)toolkit + oToolkit_RenderInfoPtr));
    ST16((u32)(uintptr_t)render_info + 0x18, scroll_pos);

    /* Notify the scrolling subsystem; wrap the strip when fully scrolled. */
    call_sub_801E71C(0x78 - scroll_pos, scroll_pos);
    if (scroll_pos == 0x78) {
        ST8((u32)(uintptr_t)self + 0x1, LD8((u32)(uintptr_t)self + 0xB));
        ST8((u32)(uintptr_t)self + 0x2, 0);
    }

    /* Per-frame update callback. */
    call_sub_8029C08(self);
}

/* scrollStrip_update_8026BF4(self: * S20364C0 $r5, toolkit: * $r10) */
Next scrollStrip_update_8026BF4(void) {
    sub_8026BF4_impl(G(S20364C0, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── custMenuUpdateWaitSelectionState_8026CCC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4; S20364C0 *r5; u32 r6; } call_battleObject_computePuppeteerSwitchElement_802A220_result_custMenuUpdateWaitSelectionState_8026CCC;
/* register form: generated wrapper: battleObject_computePuppeteerSwitchElement_802A220 has no typed C interface yet */
static inline call_battleObject_computePuppeteerSwitchElement_802A220_result_custMenuUpdateWaitSelectionState_8026CCC call_battleObject_computePuppeteerSwitchElement_802A220_custMenuUpdateWaitSelectionState_8026CCC(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(battleObject_computePuppeteerSwitchElement_802A220);
    return (call_battleObject_computePuppeteerSwitchElement_802A220_result_custMenuUpdateWaitSelectionState_8026CCC){ R0, R1, R2, R3, R4, G(S20364C0, R5), R6 };
}

typedef struct { u32 r4, r5, r6, r8, r9, r10, r11, r12; } call_custMenuSomeHandler_8028B74_result;
/* register form: generated wrapper: custMenuSomeHandler_8028B74 has no typed C interface yet */
static inline call_custMenuSomeHandler_8028B74_result call_custMenuSomeHandler_8028B74(u32 r2, u32 r3, S20364C0 *r5, u32 r6, u32 r7) {
    R2 = r2;
    R3 = r3;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(custMenuSomeHandler_8028B74);
    return (call_custMenuSomeHandler_8028B74_result){ R4, R5, R6, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r8, r9, r10, r11, r12; } call_battle_custMenuDispatchSelection_8028820_result;
/* register form: generated wrapper: battle_custMenuDispatchSelection_8028820 has no typed C interface yet */
static inline call_battle_custMenuDispatchSelection_8028820_result call_battle_custMenuDispatchSelection_8028820(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_custMenuDispatchSelection_8028820);
    return (call_battle_custMenuDispatchSelection_8028820_result){ R2, R3, R4, R5, R6, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_battleObject_chipSelectAnimTick_8029C08_result_custMenuUpdateWaitSelectionState_8026CCC;
/* register form: generated wrapper: battleObject_chipSelectAnimTick_8029C08 has no typed C interface yet */
static inline call_battleObject_chipSelectAnimTick_8029C08_result_custMenuUpdateWaitSelectionState_8026CCC call_battleObject_chipSelectAnimTick_8029C08_custMenuUpdateWaitSelectionState_8026CCC(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_chipSelectAnimTick_8029C08);
    return (call_battleObject_chipSelectAnimTick_8029C08_result_custMenuUpdateWaitSelectionState_8026CCC){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4; Rec_update_ending_background_object *r5; u32 r6, r7; bool c, v; } call_battleStreamingGfxTransfer_802899C_result_custMenuUpdateWaitSelectionState_8026CCC;
/* register form: generated wrapper: battleStreamingGfxTransfer_802899C has no typed C interface yet */
static inline call_battleStreamingGfxTransfer_802899C_result_custMenuUpdateWaitSelectionState_8026CCC call_battleStreamingGfxTransfer_802899C_custMenuUpdateWaitSelectionState_8026CCC(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleStreamingGfxTransfer_802899C);
    return (call_battleStreamingGfxTransfer_802899C_result_custMenuUpdateWaitSelectionState_8026CCC){ R2, R3, R4, G(Rec_update_ending_background_object, R5), R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r4; S20364C0 *r5; u32 r6; } call_battle_endingBgUpdate_8029D34_result_custMenuUpdateWaitSelectionState_8026CCC;
/* register form: generated wrapper: battle_endingBgUpdate_8029D34 has no typed C interface yet */
static inline call_battle_endingBgUpdate_8029D34_result_custMenuUpdateWaitSelectionState_8026CCC call_battle_endingBgUpdate_8029D34_custMenuUpdateWaitSelectionState_8026CCC(Rec_update_ending_background_object *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_endingBgUpdate_8029D34);
    return (call_battle_endingBgUpdate_8029D34_result_custMenuUpdateWaitSelectionState_8026CCC){ R2, R3, R4, G(S20364C0, R5), R6 };
}

/* Mirrors the registers that custMenuUpdateWaitSelectionState_8026CCC returns.
 * r10 is never changed on any path, so it is not returned. */
typedef struct {
    u32 r2, r3, r4, r5, r6, r8, r9, r11, r12;
} CustMenuWaitRegs;

/* Wait-for-selection step of the custom menu. Once the puppeteer switch element
 * is known, it is latched and the menu moves on. Until then, each menu sub-system
 * is ticked in order, and the wait counter at +0x40 is advanced.
 * r8, r9, r11 and r12 are passed through unchanged on the latch path. */
static CustMenuWaitRegs custMenuUpdateWaitSelection(u32 r2, u32 r5, u32 r6,
                                                    u32 r8, u32 r9, Toolkit *r10,
                                                    u32 r11, u32 r12) {
    call_battleObject_computePuppeteerSwitchElement_802A220_result_custMenuUpdateWaitSelectionState_8026CCC sw =
        call_battleObject_computePuppeteerSwitchElement_802A220_custMenuUpdateWaitSelectionState_8026CCC(r2, r5);

    if (sw.r0 != 0xFF) {
        /* A switch element was chosen: latch it, request the chip select
         * update, and reset the wait counter. */
        sw.r5->PuppeteerSwitchElement = sw.r0;
        sw.r5->JumpOffset01 = 0x40;
        sw.r5->StateHandled = 0;
        sw.r5->StepTimer = 0;

        CustMenuWaitRegs latched = { sw.r2, sw.r3, sw.r4, (u32)(uintptr_t)sw.r5, sw.r6, r8, r9, r11, r12 };
        return latched;
    }

    /* Nothing chosen yet: run the menu sub-systems and count the wait. */
    Joypad *joypad = r10->JoypadPtr;

    call_custMenuSomeHandler_8028B74_result menu =
        call_custMenuSomeHandler_8028B74(sw.r2, sw.r3, sw.r5, sw.r6, (uintptr_t)joypad);
    call_battle_custMenuDispatchSelection_8028820_result dispatch =
        call_battle_custMenuDispatchSelection_8028820(menu.r5, menu.r6);
    call_battleObject_chipSelectAnimTick_8029C08_result_custMenuUpdateWaitSelectionState_8026CCC anim =
        call_battleObject_chipSelectAnimTick_8029C08_custMenuUpdateWaitSelectionState_8026CCC(dispatch.r5);
    call_battleStreamingGfxTransfer_802899C_result_custMenuUpdateWaitSelectionState_8026CCC sub =
        call_battleStreamingGfxTransfer_802899C_custMenuUpdateWaitSelectionState_8026CCC(anim.r5);
    call_battle_endingBgUpdate_8029D34_result_custMenuUpdateWaitSelectionState_8026CCC bg =
        call_battle_endingBgUpdate_8029D34_custMenuUpdateWaitSelectionState_8026CCC(sub.r5);

    bg.r5->StepTimer = bg.r5->StepTimer + 1;

    CustMenuWaitRegs waiting = { bg.r2, bg.r3, bg.r4, (u32)(uintptr_t)bg.r5, bg.r6,
                                 dispatch.r8, dispatch.r9, dispatch.r11, dispatch.r12 };
    return waiting;
}

/* custMenuUpdateWaitSelectionState_8026CCC(r2, r5, r6, r10) -> r2..r6, r8..r12 */
Next custMenuUpdateWaitSelectionState_8026CCC(void) {
    /* r7 is preserved by the original (push/pop). The calls above overwrite it
     * with the joypad pointer and other values, so save the entry value here
     * and put it back before returning. */
    u32 entry_r7 = R7;
    CustMenuWaitRegs o = custMenuUpdateWaitSelection(R2, R5, R6, R8, R9, G(Toolkit, R10), R11, R12);
    R2 = o.r2, R3 = o.r3, R4 = o.r4, R5 = o.r5, R6 = o.r6;
    R8 = o.r8, R9 = o.r9, R11 = o.r11, R12 = o.r12;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_chipSelectOverlayTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_setNaviStatusGfx_801E71C has no typed C interface yet */
static inline void call_battle_setNaviStatusGfx_801E71C(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_setNaviStatusGfx_801E71C);
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_dispatch_801DACC_result_battleObject_chipSelectOverlayTick;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_battleObject_chipSelectOverlayTick call_dispatch_801DACC_battleObject_chipSelectOverlayTick(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_battleObject_chipSelectOverlayTick){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r6, r7; } call_sub_8029D80_result;
/* register form: generated wrapper: sub_8029D80 has no typed C interface yet */
static inline call_sub_8029D80_result call_sub_8029D80_battleObject_chipSelectOverlayTick(void) {
    GUEST_CALL(sub_8029D80);
    return (call_sub_8029D80_result){ R6, R7 };
}

typedef struct { u32 r1, r2, r4, r5, r6, r7; } call_call_sub_3005EBA_result;
/* register form: generated wrapper: call_sub_3005EBA has no typed C interface yet */
static inline call_call_sub_3005EBA_result call_call_sub_3005EBA(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(call_sub_3005EBA);
    return (call_call_sub_3005EBA_result){ R1, R2, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool z, n, c, v; } call_PlaySoundEffect_result_battleObject_chipSelectOverlayTick;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battleObject_chipSelectOverlayTick call_PlaySoundEffect_battleObject_chipSelectOverlayTick(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battleObject_chipSelectOverlayTick){ R1, R2, R3, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r4, r5, r6, r7; } call_battleObject_computePuppeteerSwitchElement_802A220_result_battleObject_chipSelectOverlayTick;
/* register form: generated wrapper: battleObject_computePuppeteerSwitchElement_802A220 has no typed C interface yet */
static inline call_battleObject_computePuppeteerSwitchElement_802A220_result_battleObject_chipSelectOverlayTick call_battleObject_computePuppeteerSwitchElement_802A220_battleObject_chipSelectOverlayTick(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(battleObject_computePuppeteerSwitchElement_802A220);
    return (call_battleObject_computePuppeteerSwitchElement_802A220_result_battleObject_chipSelectOverlayTick){ R0, R1, R2, R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r6, r7; } call_CopyBackgroundTiles_result_battleObject_chipSelectOverlayTick;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_battleObject_chipSelectOverlayTick call_CopyBackgroundTiles_battleObject_chipSelectOverlayTick(u32 r0, u32 r1, u32 r2, u16 *r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = (u32)(uintptr_t)r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_battleObject_chipSelectOverlayTick){ R2, R3, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_battleObject_chipSelectAnimTick_8029C08_result_battleObject_chipSelectOverlayTick;
/* register form: generated wrapper: battleObject_chipSelectAnimTick_8029C08 has no typed C interface yet */
static inline call_battleObject_chipSelectAnimTick_8029C08_result_battleObject_chipSelectOverlayTick call_battleObject_chipSelectAnimTick_8029C08_battleObject_chipSelectOverlayTick(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_chipSelectAnimTick_8029C08);
    return (call_battleObject_chipSelectAnimTick_8029C08_result_battleObject_chipSelectOverlayTick){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_dispatch_801DA48_result_battleObject_chipSelectOverlayTick;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result_battleObject_chipSelectOverlayTick call_dispatch_801DA48_battleObject_chipSelectOverlayTick(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result_battleObject_chipSelectOverlayTick){ R0, R1, R2, R3, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* self (S20364C0) fields used here */
#define SELF_NEXT_MODE 1
#define SELF_STATE     2

enum {
    OVERLAY_OPEN  = 0,  /* draw the overlay */
    OVERLAY_SHOWN = 1,  /* wait for a button press */
    OVERLAY_CLOSE = 2   /* finish up and leave this mode */
};

#define RENDER_INFO_OVERLAY_OFFSET 0x18
#define OVERLAY_HUD_FLAGS          0x2000

/* stack depths of the original, in bytes */
#define TICK_FRAME_SIZE   12  /* r4, r5, lr */
#define SAVED_R3_SIZE     4
#define SAVED_R4_R5_SIZE  8

typedef struct {
    u32 r0;
    u32 r3;
    u32 carryA, carryB; /* operands of an ADD that gives the final C and V */
    u32 nzValue;        /* value that gives the final N and Z */
} OverlayResult;

static OverlayResult overlay_result(u32 r0, u32 r3, bool n, bool z, bool c, bool v) {
    OverlayResult result;

    result.r0 = r0;
    result.r3 = r3;

    if (c && v) {
        result.carryA = 0x80000000u;
        result.carryB = 0x80000000u;
    } else if (c) {
        result.carryA = 0xFFFFFFFFu;
        result.carryB = 1;
    } else if (v) {
        result.carryA = 0x7FFFFFFFu;
        result.carryB = 1;
    } else {
        result.carryA = 0;
        result.carryB = 0;
    }

    if (z)
        result.nzValue = 0;
    else if (n)
        result.nzValue = 0x80000000u;
    else
        result.nzValue = 1;

    return result;
}

/* Per-frame tick of the chip select overlay. */
/* register form: callees can leave r3 (an output) as they found it or with stack
 * addresses, so r3 must hold the render info pointer as in the original, and SP
 * must be at the original depth during the calls made with extra registers saved */
static OverlayResult chip_select_overlay_tick(u32 entryR2, S20364C0 *self) {
    Rec_chip_select_overlay_tick_renderInfo *renderInfo = G(Rec_chip_select_overlay_tick_renderInfo, LD32(A_eToolkit + oToolkit_RenderInfoPtr));
    u32 state = LD8((u32)(uintptr_t)self + SELF_STATE);
    R3 = (u32)(uintptr_t)renderInfo;

    if (state == OVERLAY_CLOSE) {
        call_battleObject_chipSelectAnimTick_8029C08_result_battleObject_chipSelectOverlayTick anim =
            call_battleObject_chipSelectAnimTick_8029C08_battleObject_chipSelectOverlayTick((u32)(uintptr_t)self);
        ST8((u32)(uintptr_t)self + SELF_NEXT_MODE, 4);
        ST16((u32)(uintptr_t)self + SELF_STATE, 0);   /* also resets the byte after the state */
        return overlay_result(0, anim.r3, false, true, anim.c, anim.v);
    }

    if (state == OVERLAY_OPEN) {
        ST8((u32)(uintptr_t)self + SELF_STATE, OVERLAY_SHOWN);
        ST16((u32)(uintptr_t)renderInfo + RENDER_INFO_OVERLAY_OFFSET, 0x78);
        call_battle_setNaviStatusGfx_801E71C(0);
        call_dispatch_801DACC_battleObject_chipSelectOverlayTick(OVERLAY_HUD_FLAGS);
        call_sub_8029D80_battleObject_chipSelectOverlayTick();
        call_call_sub_3005EBA_result fill = call_call_sub_3005EBA(0, 0, 3, 0, 0xF, 0x14);
        call_PlaySoundEffect_result_battleObject_chipSelectOverlayTick sound = call_PlaySoundEffect_battleObject_chipSelectOverlayTick(SOUND_CUR_MOVE_80, fill.r2);
        return overlay_result(SOUND_CUR_MOVE_80, sound.r3, sound.n, sound.z, sound.c, sound.v);
    }

    /* Shown: close on any button press, or when the puppeteer element check asks for it */
    Joypad *joypad = G(Joypad, LD32(A_eToolkit + oToolkit_JoypadPtr));
    if (LD16((u32)(uintptr_t)joypad + oJoypad_Pressed) == 0) {
        SP -= SAVED_R3_SIZE;
        call_battleObject_computePuppeteerSwitchElement_802A220_result_battleObject_chipSelectOverlayTick element =
            call_battleObject_computePuppeteerSwitchElement_802A220_battleObject_chipSelectOverlayTick(entryR2, (u32)(uintptr_t)self);
        SP += SAVED_R3_SIZE;
        R3 = (u32)(uintptr_t)renderInfo;   /* the original restores r3 after the check */
        if (element.r0 == 0xFF)
            return overlay_result(element.r0, (u32)(uintptr_t)renderInfo, false, true, true, false);
    }

    ST8((u32)(uintptr_t)self + SELF_STATE, OVERLAY_CLOSE);
    ST16((u32)(uintptr_t)renderInfo + RENDER_INFO_OVERLAY_OFFSET, 0);
    call_battle_setNaviStatusGfx_801E71C(0x78);
    SP -= SAVED_R4_R5_SIZE;
    call_CopyBackgroundTiles_battleObject_chipSelectOverlayTick(0, 0, 3, unk_2035000, 0xF, 0x14);
    SP += SAVED_R4_R5_SIZE;
    call_battleObject_chipSelectAnimTick_8029C08_result_battleObject_chipSelectOverlayTick anim =
        call_battleObject_chipSelectAnimTick_8029C08_battleObject_chipSelectOverlayTick((u32)(uintptr_t)self);
    call_PlaySoundEffect_result_battleObject_chipSelectOverlayTick sound = call_PlaySoundEffect_battleObject_chipSelectOverlayTick(SOUND_CUR_MOVE_80, anim.r2);

    u32 battleMode = LD8(LD32(A_eToolkit + oToolkit_BattleStatePtr) + 7);
    if (battleMode != 1) {
        u32 difference = battleMode - 1;
        return overlay_result(battleMode, sound.r3, (difference >> 31) != 0, false,
                              battleMode >= 1, false);
    }

    call_dispatch_801DA48_result_battleObject_chipSelectOverlayTick hud = call_dispatch_801DA48_battleObject_chipSelectOverlayTick(OVERLAY_HUD_FLAGS);
    return overlay_result(hud.r0, hud.r3, hud.n, hud.z, hud.c, hud.v);
}

/* Run the tick inside the original's stack frame, keeping the caller's r4 and r5. */
/* register form: callees can leave stack addresses in r3 (an output), so SP must
 * match the original; the calls also overwrite r4 and r5, which are preserved */
static OverlayResult tick_in_original_frame(u32 entryR2, S20364C0 *self) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;

    SP -= TICK_FRAME_SIZE;
    OverlayResult result = chip_select_overlay_tick(entryR2, self);
    SP += TICK_FRAME_SIZE;

    R4 = savedR4;
    R5 = savedR5;
    return result;
}

/* battleObject_chipSelectOverlayTick(r5 = self) */
Next battleObject_chipSelectOverlayTick(void) {
    OverlayResult result = tick_in_original_frame(R2, G(S20364C0, R5));
    R0 = result.r0;
    R3 = result.r3;
    SET_FLAGS_ADD(result.carryA, result.carryB);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── sub_8026DB0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4; Rec_enter_state_14_if_ready_self *r5; u32 r6, r8, r9, r10, r11, r12; } call_sub_802B734_result;
/* register form: generated wrapper: stateMachine_updateAndDispatch_802B734 has no typed C interface yet */
static inline call_sub_802B734_result call_sub_802B734(u32 r2, u32 r4, u32 r6, u32 r7) {
    R2 = r2;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(stateMachine_updateAndDispatch_802B734);
    return (call_sub_802B734_result){ R0, R1, R2, R3, R4, G(Rec_enter_state_14_if_ready_self, R5), R6, R8, R9, R10, R11, R12 };
}

enum {
    OBJ_STATE_OFFSET = 1,    /* u8: current state of the object at r5 */
    OBJ_SUBSTATE_OFFSET = 2, /* u16: progress within that state, reset on entry */
    OBJ_STATE_14 = 0x14,
};

/* Run the check in stateMachine_updateAndDispatch_802B734; if it succeeds, switch the object to state 0x14
 * and restart that state from the beginning. The object pointer used is the one
 * stateMachine_updateAndDispatch_802B734 leaves in r5. */
static void enter_state_14_if_ready(u32 r2, u32 r4, u32 r6, u32 r7) {
    call_sub_802B734_result check = call_sub_802B734(r2, r4, r6, r7);

    if (check.r0 != 0) {
        Rec_enter_state_14_if_ready_self *self = check.r5;

        self->unk_01 = OBJ_STATE_14;
        self->unk_02 = 0;
    }
}

/* sub_8026DB0(r2, r4, r6, r7 passed on to stateMachine_updateAndDispatch_802B734; r5 = object).
 * The output registers are those stateMachine_updateAndDispatch_802B734 leaves behind. */
Next sub_8026DB0(void) {
    enter_state_14_if_ready(R2, R4, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_endChipSelectionBeginTurn_8026DC4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void custom_gauge_end_turn(Toolkit *toolkit);
/* generated wrapper: battle_customGauge_EndTurn_8027D78 calls its typed function custom_gauge_end_turn directly (C values, no guest registers) */
static inline void call_battle_customGauge_EndTurn_8027D78(void) {
    custom_gauge_end_turn(G(Toolkit, A_eToolkit));
}

void tally_chips_by_class(void);
/* generated wrapper: folder_tallyChipsByClass_802A4FC calls its typed function tally_chips_by_class directly (C values, no guest registers) */
static inline void call_folder_tallyChipsByClass_802A4FC(void) {
    tally_chips_by_class();
}

void backup_battle_state_for_restart(Toolkit *toolkit);
/* generated wrapper: battle_backupStateForRestart_800B3A2 calls its typed function backup_battle_state_for_restart directly (C values, no guest registers) */
static inline void call_battle_backupStateForRestart_800B3A2(void) {
    backup_battle_state_for_restart(G(Toolkit, A_eToolkit));
}

u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_endChipSelectionBeginTurn_8026DC4(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

typedef struct { u32 r4, r5, r6, r8, r9, r10, r11, r12; } call_battle_setHudVariant_result;
/* register form: generated wrapper: battle_setHudVariant has no typed C interface yet */
static inline call_battle_setHudVariant_result call_battle_setHudVariant(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_setHudVariant);
    return (call_battle_setHudVariant_result){ R4, R5, R6, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3; bool v; } call_battle_doBothTrackedIdsMatch_800B46C_result;
/* register form: generated wrapper: battle_doBothTrackedIdsMatch_800B46C has no typed C interface yet */
static inline call_battle_doBothTrackedIdsMatch_800B46C_result call_battle_doBothTrackedIdsMatch_800B46C(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_doBothTrackedIdsMatch_800B46C);
    return (call_battle_doBothTrackedIdsMatch_800B46C_result){ R0, R1, R2, R3, OVERFLOW_FLAG() };
}

void battle_resetLinkSyncFlags(void);
/* generated wrapper: battle_resetLinkSyncFlags_800B460 calls its typed function battle_resetLinkSyncFlags directly (C values, no guest registers) */
static inline void call_battle_resetLinkSyncFlags_800B460(void) {
    battle_resetLinkSyncFlags();
}

void transfer_battle_hand_navi_stats(void);
/* generated wrapper: transferBattleHandNaviStats_800B3D8 calls its typed function transfer_battle_hand_navi_stats directly (C values, no guest registers) */
static inline void call_transferBattleHandNaviStats_800B3D8(void) {
    transfer_battle_hand_navi_stats();
}

typedef struct { u32 r1, r2; } call_flags_clearBits_eStruct2035280_801BED6_result;
/* register form: generated wrapper: flags_clearBits_eStruct2035280_801BED6 has no typed C interface yet */
static inline call_flags_clearBits_eStruct2035280_801BED6_result call_flags_clearBits_eStruct2035280_801BED6(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
    return (call_flags_clearBits_eStruct2035280_801BED6_result){ R1, R2 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_dispatch_801DACC_result;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result call_dispatch_801DACC_battle_endChipSelectionBeginTurn_8026DC4(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DA48_result;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result call_dispatch_801DA48(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_eStruct2035280_SetRequestBits_801BECC_result;
/* register form: generated wrapper: eStruct2035280_SetRequestBits_801BECC has no typed C interface yet */
static inline call_eStruct2035280_SetRequestBits_801BECC_result call_eStruct2035280_SetRequestBits_801BECC(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct2035280_SetRequestBits_801BECC);
    return (call_eStruct2035280_SetRequestBits_801BECC_result){ R1, R2 };
}

/* battle_endChipSelectionBeginTurn_8026DC4 (0x08026DC4): end chip selection and begin the turn.
 * state = the battle state struct, passed in r5. Results are written through the
 * wrapper calls and the struct, so the adapter needs no outputs of its own. */
static void battle_endChipSelectionBeginTurn(S20364C0 *state) {
    /* First pass this turn: end the custom gauge, tally chips, back up state. */
    if (state->StateHandled == 0) {
        call_battle_customGauge_EndTurn_8027D78();
        state->StateHandled = 1;
        call_folder_tallyChipsByClass_802A4FC();
        call_battle_backupStateForRestart_800B3A2();
        if (call_GetBattleEffects_battle_endChipSelectionBeginTurn_8026DC4() & 8)      /* effect bit 8: reset HUD variant */
            call_battle_setHudVariant(0);
    }

    /* Continue only when the tracked IDs match. */
    u32 idsMatch = call_battle_doBothTrackedIdsMatch_800B46C(0x56789123).r0;
    if (idsMatch == 0)
        return;

    call_battle_resetLinkSyncFlags_800B460();
    call_transferBattleHandNaviStats_800B3D8();
    if (call_GetBattleEffects_battle_endChipSelectionBeginTurn_8026DC4() & 8) {    /* effect bit 8: clear and dispatch flag 0x1000 */
        call_flags_clearBits_eStruct2035280_801BED6(0x1000);
        call_dispatch_801DACC_battle_endChipSelectionBeginTurn_8026DC4(0x1000);
    }
    call_dispatch_801DA48(2);
    call_eStruct2035280_SetRequestBits_801BECC(2);

    /* Mode 0xFF, 3, 4 or 5 sends the state to 8; anything else resets the
     * fields at +1 and +2. */
    {
        u8 mode = state->FirstBattleTutorialStep;
        if (mode == 0xFF || mode == 3 || mode == 4 || mode == 5) {
            state->JumpOffset00 = 8;
        } else {
            state->JumpOffset01 = 0x30;
            state->StateHandledAndCustMenuStep = 0;
        }
    }
}

/* Thin adapter: r5 holds the battle state pointer. */
Next battle_endChipSelectionBeginTurn_8026DC4(void) {
    battle_endChipSelectionBeginTurn(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_stateMaybeFinishText_8026E4C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline u32 call_chatbox_mask_eFlags2009F38_chatbox_stateMaybeFinishText_8026E4C(u32 flag_mask) {
    return chatbox_mask_eFlags(flag_mask);
}

typedef struct { u32 switchElement, scratchA, textArg, scratchB, scratchC; S20364C0 *object; u32 scratchD, scratchE; } call_battleObject_computePuppeteerSwitchElement_802A220_result;
/* register form: generated wrapper: battleObject_computePuppeteerSwitchElement_802A220 has no typed C interface yet */
static inline call_battleObject_computePuppeteerSwitchElement_802A220_result call_battleObject_computePuppeteerSwitchElement_802A220(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(battleObject_computePuppeteerSwitchElement_802A220);
    return (call_battleObject_computePuppeteerSwitchElement_802A220_result){ R0, R1, R2, R3, R4, G(S20364C0, R5), R6, R7 };
}

typedef struct { u32 scratch, textArg, object; } call_chatbox_8040818_result;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result call_chatbox_8040818(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result){ R1, R2, R5 };
}

typedef struct { u32 textArg, scratchA, scratchB; S20364C0 *object; u32 scratchC, scratchD, toolkit; } call_PlaySoundEffect_result_chatbox_stateMaybeFinishText_8026E4C;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_chatbox_stateMaybeFinishText_8026E4C call_PlaySoundEffect_chatbox_stateMaybeFinishText_8026E4C(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_chatbox_stateMaybeFinishText_8026E4C){ R2, R3, R4, G(S20364C0, R5), R6, R7, R10 };
}

ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 chip_select_tick_battleObject_chipSelectAnimTick_8029C08(S20364C0 *obj, Toolkit *toolkit);
/* generated wrapper: battleObject_chipSelectAnimTick_8029C08 calls its typed function chip_select_tick_battleObject_chipSelectAnimTick_8029C08 directly (C values, no guest registers) */
static inline void call_battleObject_chipSelectAnimTick_8029C08_chatbox_stateMaybeFinishText_8026E4C(S20364C0 *obj) {
    chip_select_tick_battleObject_chipSelectAnimTick_8029C08(obj, &eToolkit);
}

/* Chatbox text-finished step. While the chatbox flag 0x80 is set and the puppeteer
 * switch element is not "no switch", the chatbox is finished (chatbox_8040818) and the
 * finish sound plays. The object then moves to state 4 with its timer cleared.
 * The chip-select animation ticks on every path. */
#define CHATBOX_FINISH_FLAG   0x80
#define SFX_TEXT_FINISH       0x9E
#define CHATBOX_STATE_DONE    4
#define PUPPETEER_NO_SWITCH   0xFF

static void chatbox_finishText(u32 textArg, GFXAnimState *anim, u32 object) {
    if (call_chatbox_mask_eFlags2009F38_chatbox_stateMaybeFinishText_8026E4C(CHATBOX_FINISH_FLAG) != 0) {
        call_battleObject_computePuppeteerSwitchElement_802A220_result puppet =
            call_battleObject_computePuppeteerSwitchElement_802A220(textArg, object);
        if (puppet.switchElement == PUPPETEER_NO_SWITCH) {
            /* Not ready to finish yet: just run the animation tick. */
            call_battleObject_chipSelectAnimTick_8029C08_chatbox_stateMaybeFinishText_8026E4C(puppet.object);
            return;
        }
        call_chatbox_8040818_result chat = call_chatbox_8040818();
        textArg = chat.textArg;
    }

    call_PlaySoundEffect_result_chatbox_stateMaybeFinishText_8026E4C sound = call_PlaySoundEffect_chatbox_stateMaybeFinishText_8026E4C(SFX_TEXT_FINISH, textArg);
    anim->Index = CHATBOX_STATE_DONE;
    anim->Timer = 0;
    call_battleObject_chipSelectAnimTick_8029C08_chatbox_stateMaybeFinishText_8026E4C(sound.object);
}

Next chatbox_stateMaybeFinishText_8026E4C(void) {
    chatbox_finishText(R2, G(GFXAnimState, R5), R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_chipSelectTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline u32 call_chatbox_mask_eFlags2009F38_battleObject_chipSelectTick(u32 flag_mask) {
    return chatbox_mask_eFlags(flag_mask);
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_battleObject_chipSelectTick;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battleObject_chipSelectTick call_PlaySoundEffect_battleObject_chipSelectTick(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battleObject_chipSelectTick){ R2, R3, R4, R5, R6, R7, R10 };
}

ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 chip_select_tick_battleObject_chipSelectAnimTick_8029C08(S20364C0 *obj, Toolkit *toolkit);
/* generated wrapper: battleObject_chipSelectAnimTick_8029C08 calls its typed function chip_select_tick_battleObject_chipSelectAnimTick_8029C08 directly (C values, no guest registers) */
static inline void call_battleObject_chipSelectAnimTick_8029C08_battleObject_chipSelectTick(S20364C0 *obj) {
    chip_select_tick_battleObject_chipSelectAnimTick_8029C08(obj, &eToolkit);
}

enum {
    CHIP_SELECT_CHATBOX_FLAG = 0x80,
    CHIP_SELECT_SOUND        = 0x9E,
    CHIP_SELECT_NEXT_STATE   = 0x54,

    /* byte offsets in the chip select object */
    CHIP_SELECT_STATE        = 1,
    CHIP_SELECT_STATE_DATA   = 2,
};

/* Per-frame chip select update: while the chatbox flag is clear, play a sound
 * and move to the next state. The animation is ticked either way.
 * sound_r2 is the caller's r2, which PlaySoundEffect also takes. */
static void chip_select_tick(S20364C0 *self, u32 sound_r2) {
    if (call_chatbox_mask_eFlags2009F38_battleObject_chipSelectTick(CHIP_SELECT_CHATBOX_FLAG) == 0) {
        call_PlaySoundEffect_battleObject_chipSelectTick(CHIP_SELECT_SOUND, sound_r2);
        self->JumpOffset01 = CHIP_SELECT_NEXT_STATE;
        self->StateHandledAndCustMenuStep = 0;
    }
    call_battleObject_chipSelectAnimTick_8029C08_battleObject_chipSelectTick(self);
}

/* battleObject_chipSelectTick(r5 = self, r2); output registers and flags are
 * those left by the animation tick. */
Next battleObject_chipSelectTick(void) {
    chip_select_tick(G(S20364C0, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_updateObjectByKind_8026E98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects_battle_updateObjectByKind_8026E98(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

typedef struct { u32 scratch0, scratch1, scratch2, scratch3, object, scratch6, scratch7; bool z, n, c, v; } call_battleObject_chipSelectAnimTick_8029C08_result_battle_updateObjectByKind_8026E98;
/* register form: generated wrapper: battleObject_chipSelectAnimTick_8029C08 has no typed C interface yet */
static inline call_battleObject_chipSelectAnimTick_8029C08_result_battle_updateObjectByKind_8026E98 call_battleObject_chipSelectAnimTick_8029C08_battle_updateObjectByKind_8026E98(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_chipSelectAnimTick_8029C08);
    return (call_battleObject_chipSelectAnimTick_8029C08_result_battle_updateObjectByKind_8026E98){ R0, R1, R2, R3, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Battle-effect bit that makes the handlers run with the menu flag set. */
enum {
    BATTLE_EFFECT_MENU_FLAG_BIT = 0x200000,
    HANDLER_MENU_FLAG_ON = 4
};

/* Runs the battle handler at handler_addr for one object kind. The handler takes its
 * kind in r0, the menu flag in r4 and the object in r5, and returns the object in r5. */
/* register form: the handler also reads r4 and r5 as inputs. The original restores r4
 * from the stack after the call, so r4 is saved and restored here. */
static u32 run_battle_handler(u32 handler_addr, u32 kind, u32 menu_flag, u32 self) {
    u32 saved_r4 = R4;
    R0 = kind;
    R4 = menu_flag;
    R5 = self;
    GUEST_CALL_ADDR(handler_addr);
    u32 self_after = R5;
    R4 = saved_r4;
    return self_after;
}

/* Runs the handler for this object's kind, then ticks its chip-select animation.
 * The wrapper leaves the scratch registers as the original does, so nothing is returned. */
static void battle_updateObjectByKind(BattleObject *object) {
    /* The battle-effect menu bit selects the handler's menu flag; otherwise it is 0. */
    u32 menu_flag = 0;
    if (call_GetBattleEffects_battle_updateObjectByKind_8026E98() & BATTLE_EFFECT_MENU_FLAG_BIT)
        menu_flag = HANDLER_MENU_FLAG_ON;

    /* The object's type indexes the handler table. */
    u32 kind = object->Type;
    u32 handler_addr = off_8026EBC[kind / sizeof(*off_8026EBC)]; /* Handler table indexed by object type */

    u32 object_addr = run_battle_handler(handler_addr, kind, menu_flag, (uintptr_t)object);
    call_battleObject_chipSelectAnimTick_8029C08_battle_updateObjectByKind_8026E98(object_addr);
}

Next battle_updateObjectByKind_8026E98(void) {
    battle_updateObjectByKind(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── runBattleDialog_8026EC8 ── */
/* Register form: GetBattleEffects has no typed C interface yet. */
static u32 get_battle_effects(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

/* Register form: GetBattleMode has no typed C interface yet. */
static u32 get_battle_mode_sub_8026EC8(void) {
    GUEST_CALL(GetBattleMode);
    return R0;
}

/* Register form: chatbox_runScript has no typed C interface yet. */
static void chatbox_run_script(u32 archive, u32 script_idx) {
    R0 = archive;
    R1 = script_idx;
    GUEST_CALL(chatbox_runScript);
}

/* Register form: PlaySoundEffect has no typed C interface yet. */
static void play_sound_effect_sub_8026EC8(u32 id) {
    R0 = id;
    GUEST_CALL(PlaySoundEffect);
}

/* Runs the tutorial/battle-run dialog script appropriate for the current state
 * and plays the unselect jingle. r5 points to a small battle-state object
 * (+2 = script-result slot, +0xC = tutorial-index byte); r4 is a base pointer
 * into the per-row text-script indices used by the run-away dialog. */
static void run_battle_dialog(u32 base_r4, S20364C0 *state_ptr) {
    u32 effects = get_battle_effects();

    if (effects & 0x20) {
        state_ptr->StateHandledAndCustMenuStep = 4;
        chatbox_run_script(A_TextScriptBattleRunDialog, base_r4);
    } else {
        state_ptr->StateHandledAndCustMenuStep = 8;
        if (get_battle_mode_sub_8026EC8() == 5) {
            chatbox_run_script(LD32(A_TextScriptFirstBattleTutorials + 0x0C), 0x23);
        } else {
            u32 idx = state_ptr->FirstBattleTutorialStep;
            if (idx == 0xFF) {
                chatbox_run_script(A_TextScriptBattleRunDialog, base_r4 + 3);
            } else {
                chatbox_run_script(TextScriptFirstBattleTutorials[idx],
                                   byte_8027034[idx]);
            }
        }
    }

    play_sound_effect_sub_8026EC8(SOUND_UNSELECT_7B);
}

Next runBattleDialog_8026EC8(void) {
    run_battle_dialog(R4, G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_custMenuTickPlayerChipCursor_8026F1A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline u32 call_chatbox_mask_eFlags2009F38_battle_custMenuTickPlayerChipCursor_8026F1A(u32 flag_mask) {
    return chatbox_mask_eFlags(flag_mask);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_battleObject_computePuppeteerSwitchElement_802A220_result_battle_custMenuTickPlayerChipCursor_8026F1A;
/* register form: generated wrapper: battleObject_computePuppeteerSwitchElement_802A220 has no typed C interface yet */
static inline call_battleObject_computePuppeteerSwitchElement_802A220_result_battle_custMenuTickPlayerChipCursor_8026F1A call_battleObject_computePuppeteerSwitchElement_802A220_battle_custMenuTickPlayerChipCursor_8026F1A(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(battleObject_computePuppeteerSwitchElement_802A220);
    return (call_battleObject_computePuppeteerSwitchElement_802A220_result_battle_custMenuTickPlayerChipCursor_8026F1A){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r5; } call_chatbox_8040818_result_battle_custMenuTickPlayerChipCursor_8026F1A;
/* register form: generated wrapper: chatbox_8040818 has no typed C interface yet */
static inline call_chatbox_8040818_result_battle_custMenuTickPlayerChipCursor_8026F1A call_chatbox_8040818_battle_custMenuTickPlayerChipCursor_8026F1A(void) {
    GUEST_CALL(chatbox_8040818);
    return (call_chatbox_8040818_result_battle_custMenuTickPlayerChipCursor_8026F1A){ R1, R2, R5 };
}

typedef struct { u32 r0, r1; } call_chatbox_GetState_8045F4C_result;
/* register form: generated wrapper: chatbox_GetState_8045F4C has no typed C interface yet */
static inline call_chatbox_GetState_8045F4C_result call_chatbox_GetState_8045F4C(void) {
    GUEST_CALL(chatbox_GetState_8045F4C);
    return (call_chatbox_GetState_8045F4C_result){ R0, R1 };
}

/* register form: generated wrapper: GetBattleSettingsUnk01 has no typed C interface yet */
static inline u32 call_GetBattleSettingsUnk01(void) {
    GUEST_CALL(GetBattleSettingsUnk01);
    return R0;
}

u32 get_navi_stats_hword_GetBattleNaviStatsHword(u32 alliance, u32 offset);
/* generated wrapper: GetBattleNaviStatsHword calls its typed function get_navi_stats_hword_GetBattleNaviStatsHword directly (C values, no guest registers) */
static inline u32 call_GetBattleNaviStatsHword(u32 alliance, u32 offset) {
    return get_navi_stats_hword_GetBattleNaviStatsHword(alliance, offset);
}

typedef struct { u32 r0, r3, r7; } call_GetRNGSecondary_result;
/* register form: generated wrapper: GetRNGSecondary has no typed C interface yet */
static inline call_GetRNGSecondary_result call_GetRNGSecondary(void) {
    GUEST_CALL(GetRNGSecondary);
    return (call_GetRNGSecondary_result){ R0, R3, R7 };
}

static u32 chip_cursor_divide_by_five(u32 value) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = value;
    R1 = 5;
    swi_call(6);
    return R0;
}

static void tick_player_chip_cursor(u32 switch_arg, S20364C0 *cursor, u32 *roll_mask) {
    if (call_chatbox_mask_eFlags2009F38_battle_custMenuTickPlayerChipCursor_8026F1A(0x80) != 0) {
        if (call_battleObject_computePuppeteerSwitchElement_802A220_battle_custMenuTickPlayerChipCursor_8026F1A(switch_arg, (u32)(uintptr_t)cursor).r0 == 0xFF)
            return;

        call_chatbox_8040818_battle_custMenuTickPlayerChipCursor_8026F1A();
    } else if (call_chatbox_GetState_8045F4C().r0 != 1) {
        byte_20366C0 = 0xFF;

        s32 setting = call_GetBattleSettingsUnk01();
        BattleState *battle = eToolkit.BattleStatePtr;
        u32 player = battle->PlayerSide;
        u32 stat = call_GetBattleNaviStatsHword(player, 0x3E);
        u32 threshold = chip_cursor_divide_by_five(stat + 4);

        bool set_mode = (s32)threshold > setting;
        if (!set_mode) {
            /* Select the chance table using half-threshold increments. */
            u32 step = threshold >> 1;
            u32 table_offset = 8;
            if (setting >= (s32)(threshold + step)) {
                table_offset = 4;
                if (setting >= (s32)(threshold + step + step))
                    table_offset = 0;
            }

            u8 *table = off_8027014[table_offset / sizeof(*off_8027014)];
            u32 index = dword_20349A8;
            dword_20349A8 = index + 1;

            u32 chance = table[index];
            u32 roll = call_GetRNGSecondary().r0;
            *roll_mask = 0xF;
            set_mode = (roll & 0xF) < chance;
        }

        if (set_mode)
            cursor->Unk_04 = 2;

        cursor->CustMenuStepTimer = 0x20;
        cursor->JumpOffset01 = 8;
        cursor->StateHandledAndCustMenuStep = 0;
        return;
    }

    /* Resume cursor handling after the chatbox. */
    cursor->JumpOffset01 = 4;
    cursor->StateHandledAndCustMenuStep = 0;
}

Next battle_custMenuTickPlayerChipCursor_8026F1A(void) {
    u32 saved_r4 = R4;
    tick_player_chip_cursor(R2, G(S20364C0, R5), &R2);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── chip_advanceStateIfChatFlagClear ── */
typedef struct {
    u32 masked_flags;
    u32 chatbox_flags;
} call_chatbox_mask_eFlags2009F38_result_chip_advanceStateIfChatFlagClear;

/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_chip_advanceStateIfChatFlagClear call_chatbox_mask_eFlags2009F38_chip_advanceStateIfChatFlagClear(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_chip_advanceStateIfChatFlagClear){ R0, R1 };
}

#define CHATBOX_FLAG_WAIT 0x80
#define CHIP_STEP_NEXT    4

/* Advance the chip and reset its counter when the chatbox releases it. */
static u32 advance_chip_state_if_chat_flag_clear(u8 *state_bytes, u16 *state_halfwords) {
    u32 chat_flag = call_chatbox_mask_eFlags2009F38_chip_advanceStateIfChatFlagClear(CHATBOX_FLAG_WAIT).masked_flags;

    if (chat_flag == 0) {
        state_bytes[1] = CHIP_STEP_NEXT;
        state_halfwords[1] = 0;
    }
    return chat_flag;
}

Next chip_advanceStateIfChatFlagClear(void) {
    R0 = advance_chip_state_if_chat_flag_clear(G(u8, R5), G(u16, R5));
    SET_FLAGS_CMP(R0, 0);
    RETURN_TO_CALLER();
}

/* ── battle_runTutorialDialog_8026FC0 ── */
/* Struct offsets for the battle-run tutorial state object (S20364C0). */
#define oBattleRunSelf_Timer  1
#define oBattleRunSelf_State  2
#define oBattleRunSelf_Mode   4

u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

/* register form: calls battle_ClearPendingEventFlag_802A0EC outside this file, which has no typed C interface yet */
static void call_battle_ClearPendingEventFlag_802A0EC(void) {
    GUEST_CALL(battle_ClearPendingEventFlag_802A0EC);
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline u32 call_chatbox_mask_eFlags2009F38(u32 flag) {
    return chatbox_mask_eFlags(flag);
}

/* register form: calls chatbox_runScript outside this file, which has no typed C interface yet */
static void call_chatbox_runScript(u32 archive, u32 script_idx) {
    R0 = archive;
    R1 = script_idx;
    GUEST_CALL(chatbox_runScript);
}

/* Drive the "battle is about to run away" tutorial dialog.
 *  - On first entry (state == 0): mark the tutorial seen (state := 1),
 *    clear the pending event flag, then run the tutorial script at page
 *    1 (mode == 2) or page 2 (mode != 2), plus the page offset (4) that
 *    comes from GetBattleEffects() & 0x200000.
 *  - On subsequent entries, while chatbox flag 0x80 is busy, do nothing.
 *    Once it clears, set timer = 0x14 and zero the 16-bit state field. */
static u32 run_battle_run_tutorial(S20364C0 *self) {
    u32 page_offset = (call_GetBattleEffects() & 0x200000u) ? 4u : 0u;

    u8 state = self->StateHandled;
    if (state == 0) {
        self->StateHandled = 1;
        call_battle_ClearPendingEventFlag_802A0EC();
        /* mov r1, #1; if (mode != 2) mov r1, #2; add r1, r4
         * So r1 == 1 when mode == 2, else r1 == 2; then +page_offset. */
        u32 script_idx = (self->Unk_04 == 2) ? 1u : 2u;
        script_idx += page_offset;
        call_chatbox_runScript(A_TextScriptBattleRunDialog, script_idx);
        return 0;
    }

    u32 mask = call_chatbox_mask_eFlags2009F38(0x80);
    if (mask != 0)
        return mask;
    self->JumpOffset01 = 0x14;
    self->StateHandledAndCustMenuStep = 0;
    return 0;
}

Next battle_runTutorialDialog_8026FC0(void) {
    u32 result = run_battle_run_tutorial(G(S20364C0, R5));
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── battleObject_chipSelectStateTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_battleObject_chipSelectAnimTick_8029C08_result_battleObject_chipSelectStateTick;
/* register form: generated wrapper: battleObject_chipSelectAnimTick_8029C08 has no typed C interface yet */
static inline call_battleObject_chipSelectAnimTick_8029C08_result_battleObject_chipSelectStateTick call_battleObject_chipSelectAnimTick_8029C08_battleObject_chipSelectStateTick(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_chipSelectAnimTick_8029C08);
    return (call_battleObject_chipSelectAnimTick_8029C08_result_battleObject_chipSelectStateTick){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battleStreamingGfxTransfer_802899C_result_battleObject_chipSelectStateTick;
/* register form: generated wrapper: battleStreamingGfxTransfer_802899C has no typed C interface yet */
static inline call_battleStreamingGfxTransfer_802899C_result_battleObject_chipSelectStateTick call_battleStreamingGfxTransfer_802899C_battleObject_chipSelectStateTick(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleStreamingGfxTransfer_802899C);
    return (call_battleStreamingGfxTransfer_802899C_result_battleObject_chipSelectStateTick){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Calls the chip-select state handler for this battle object.
 * The handler is looked up in a table at A_off_8027060, indexed by the byte at object+2
 * (the index is added unscaled, as in the original ldr r1, [r1, r0]).
 * r0 = state index, r1 = handler address, r5 = battle object. */
static void call_chip_select_state_handler(u32 state, u32 handler, u32 battle_object) {
    /* register form: the handler is a guest code address reached via mov lr, pc; bx rN,
     * and it takes its battle object in r5 */
    R0 = state;
    R1 = handler;
    R5 = battle_object;
    GUEST_CALL_ADDR(handler);
}

/* One tick of the chip-select state machine: run the current state's handler,
 * then advance the chip-select animation and stream the chip graphics. */
static void tick_chip_select_state(S20364C0 *battle_object) {
    /* The state byte lives at object+2 and selects the handler from the table */
    u32 state = battle_object->StateHandled;
    u32 handler = off_8027060[state / sizeof(*off_8027060)];

    call_chip_select_state_handler(state, handler, (u32)(uintptr_t)battle_object);
    call_battleObject_chipSelectAnimTick_8029C08_battleObject_chipSelectStateTick((u32)(uintptr_t)battle_object);
    call_battleStreamingGfxTransfer_802899C_battleObject_chipSelectStateTick((u32)(uintptr_t)battle_object);
}

/* battleObject_chipSelectStateTick: 08027044-08027058 THUMB */
Next battleObject_chipSelectStateTick(void) {
    tick_chip_select_state(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_queueActiveChipGfx ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_queue_active_chip_gfx_chip_info *r0; } call_getLocOfActiveChips_8027E1C_result_battle_queueActiveChipGfx;
/* register form: generated wrapper: getLocOfActiveChips_8027E1C has no typed C interface yet */
static inline call_getLocOfActiveChips_8027E1C_result_battle_queueActiveChipGfx call_getLocOfActiveChips_8027E1C_battle_queueActiveChipGfx(u32 r0) {
    R0 = r0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return (call_getLocOfActiveChips_8027E1C_result_battle_queueActiveChipGfx){ G(Rec_queue_active_chip_gfx_chip_info, R0) };
}

typedef struct { u32 r3, r4, r5, r6, r7; bool c, v; } call_QueueEightWordAlignedGFXTransfer_result_battle_queueActiveChipGfx;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_battle_queueActiveChipGfx call_QueueEightWordAlignedGFXTransfer_battle_queueActiveChipGfx(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_battle_queueActiveChipGfx){ R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_queueActiveChipGfx: queue the chip-icon tiles and the shared UI palette for the
 * active chip, and record the icon's tile offset in the chip state. */
static void queue_active_chip_gfx(Rec_queue_active_chip_gfx_chip_state *chip_state) {
    /* Clear the counter at +0x40 before queueing. */
    chip_state->unk_40 = 0;

    /* Find the active chip's info block. */
    Rec_queue_active_chip_gfx_chip_info *chip_info = call_getLocOfActiveChips_8027E1C_battle_queueActiveChipGfx(0xB).r0;

    /* Use icon slot 0xD when the byte at +6 is set, otherwise the byte at +5. */
    u32 icon_slot;
    if (chip_info->unk_06 != 0)
        icon_slot = 0xD;
    else
        icon_slot = chip_info->unk_05;

    /* Upload this chip's 0x80-byte icon tile block to VRAM. */
    u32 icon_tiles = A_chipIconTileBlocks_8725894 + icon_slot * 0x80;
    call_QueueEightWordAlignedGFXTransfer_battle_queueActiveChipGfx(icon_tiles, 0x60172C0, 0x80);

    /* Store the icon's tile offset: (byte at +8) * 0x10 + 0x18. */
    chip_state->unk_44 = (u32)chip_state->unk_08 * 0x10 + 0x18;

    /* Upload the shared UI palette through the decompression work buffer. */
    call_QueueEightWordAlignedGFXTransfer_battle_queueActiveChipGfx(A_sharedUiPalette_872CF94, A_gfxDecompressWorkBuffer, 0x20);

    /* Mark the chip state as step 4. */
    chip_state->unk_02 = 4;
}

Next battle_queueActiveChipGfx(void) {
    queue_active_chip_gfx(G(Rec_queue_active_chip_gfx_chip_state, R5));
    SET_FLAGS_NZ(4);
    RETURN_TO_CALLER();
}

/* ── sub_80270D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void push_object_record(S20364C0 *object);
/* generated wrapper: sub_80298D8 calls its typed function push_object_record directly (C values, no guest registers) */
static inline void call_sub_80298D8_sub_80270D0(S20364C0 *object) {
    push_object_record(object);
}

/* Per-object cycle timer: after the shared update, count the object's timer up
 * and, on reaching 16, restart it and set the object's state field to 8. */
#define OBJ_CYCLE_TIMER   0x40   /* u32 frame counter in the object */
#define OBJ_STATE_FIELD   2      /* u16 state field in the object */
#define CYCLE_LENGTH      0x10
#define CYCLE_STATE_VALUE 8

static void advance_cycle_timer(S20364C0 *object) {
    call_sub_80298D8_sub_80270D0(object);

    s32 timer = object->StepTimer + 1;
    object->StepTimer = timer;

    if (timer < CYCLE_LENGTH)
        return;

    object->StepTimer = 0;
    object->StateHandledAndCustMenuStep = CYCLE_STATE_VALUE;
}

/* sub_80270D0(r5 = object) */
Next sub_80270D0(void) {
    advance_cycle_timer(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── object_timerFadeStateTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5; } call_SetScreenFade_result_object_timerFadeStateTick;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_object_timerFadeStateTick call_SetScreenFade_object_timerFadeStateTick(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_object_timerFadeStateTick){ R1, R2, R3, R5 };
}

typedef struct { u32 r4; S20364C0 *r5; u32 r6, r7, r10; } call_PlaySoundEffect_result_object_timerFadeStateTick;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_object_timerFadeStateTick call_PlaySoundEffect_object_timerFadeStateTick(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_object_timerFadeStateTick){ R4, G(S20364C0, R5), R6, R7, R10 };
}

void push_object_record(S20364C0 *object);
/* generated wrapper: sub_80298D8 calls its typed function push_object_record directly (C values, no guest registers) */
static inline void call_sub_80298D8_object_timerFadeStateTick(S20364C0 *object) {
    push_object_record(object);
}

#define OBJ_FADE_OFFSET   0x44   /* counter stepped down by 2 each tick */
#define OBJ_FADE_FRAME    0x40   /* frame counter, reset when it reaches the limit */
#define OBJ_STATE_object_timerFadeStateTick         0x02   /* object state halfword */
#define FADE_FRAME_LIMIT  8
#define STATE_FADE_DONE   0x0C
#define SCREEN_FADE_ARG_A_object_timerFadeStateTick 0x34
#define SCREEN_FADE_ARG_B_object_timerFadeStateTick 0x20
#define SOUND_FADE_CUE    0x91

/* Advance the fade step and frame counter. When the frame counter reaches the
 * limit, restart it, start the screen fade and sound cue, and move the object
 * to its fade-done state. The sprite-state update always runs afterwards. */
static void tick_fade_state(S20364C0 *object) {
    u32 frame;

    object->StepTimer2 = object->StepTimer2 - 2;
    frame = object->StepTimer + 1;
    object->StepTimer = frame;

    if ((s32)frame >= FADE_FRAME_LIMIT) {
        call_SetScreenFade_result_object_timerFadeStateTick fade;
        call_PlaySoundEffect_result_object_timerFadeStateTick sound;

        object->StepTimer = 0;
        fade = call_SetScreenFade_object_timerFadeStateTick(SCREEN_FADE_ARG_A_object_timerFadeStateTick, SCREEN_FADE_ARG_B_object_timerFadeStateTick);
        /* The original passes along the r2 left by SetScreenFade. */
        sound = call_PlaySoundEffect_object_timerFadeStateTick(SOUND_FADE_CUE, fade.r2);
        object = sound.r5;
        object->StateHandledAndCustMenuStep = STATE_FADE_DONE;
    }

    call_sub_80298D8_object_timerFadeStateTick(object);
}

/* object_timerFadeStateTick: THUMB 080270EA-08027118, bn6f asm03_0.s:1865 */
Next object_timerFadeStateTick(void) {
    tick_fade_state(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_chipSelectWaitFadeThenAdvance_8027118 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_IsScreenFadeActive_result_battleObject_chipSelectWaitFadeThenAdvance_8027118;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_battleObject_chipSelectWaitFadeThenAdvance_8027118 call_IsScreenFadeActive_battleObject_chipSelectWaitFadeThenAdvance_8027118(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_battleObject_chipSelectWaitFadeThenAdvance_8027118){ R0 };
}

typedef struct { SubMenu *r5; } call_SetScreenFade_result_battleObject_chipSelectWaitFadeThenAdvance_8027118;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_battleObject_chipSelectWaitFadeThenAdvance_8027118 call_SetScreenFade_battleObject_chipSelectWaitFadeThenAdvance_8027118(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_battleObject_chipSelectWaitFadeThenAdvance_8027118){ G(SubMenu, R5) };
}

void push_object_record(S20364C0 *object);
/* generated wrapper: sub_80298D8 calls its typed function push_object_record directly (C values, no guest registers) */
static inline void call_sub_80298D8(S20364C0 *object) {
    push_object_record(object);
}

/* Chip-select wait: while a screen fade is running, do nothing. Once it has finished,
 * set the battle object's state field (+2) to 0x10 and start the fade with parameters
 * 0x30/0x20. Then run the common update. Returns the battle object pointer (r5), which
 * SetScreenFade may change. */
static u32 chipSelectWaitFadeThenAdvance(u32 battleObject) {
    if (call_IsScreenFadeActive_battleObject_chipSelectWaitFadeThenAdvance_8027118().r0 == 0) {
        ST16(battleObject + 2, 0x10);
        battleObject = (u32)(uintptr_t)call_SetScreenFade_battleObject_chipSelectWaitFadeThenAdvance_8027118(0x30, 0x20).r5;
    }
    call_sub_80298D8(G(S20364C0, battleObject));
    return battleObject;
}

/* battleObject_chipSelectWaitFadeThenAdvance_8027118: r5 = battle object -> r5 */
Next battleObject_chipSelectWaitFadeThenAdvance_8027118(void) {
    R5 = chipSelectWaitFadeThenAdvance(R5);
    RETURN_TO_CALLER();
}

/* ── triggerScreenFadeOut ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_IsScreenFadeActive_result_triggerScreenFadeOut;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_triggerScreenFadeOut call_IsScreenFadeActive_triggerScreenFadeOut(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_triggerScreenFadeOut){ R0 };
}

typedef struct { SubMenu *r5; } call_SetScreenFade_result_triggerScreenFadeOut;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_triggerScreenFadeOut call_SetScreenFade_triggerScreenFadeOut(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_triggerScreenFadeOut){ G(SubMenu, R5) };
}

void push_object_record(S20364C0 *object);
/* generated wrapper: sub_80298D8 calls its typed function push_object_record directly (C values, no guest registers) */
static inline void call_sub_80298D8_triggerScreenFadeOut(S20364C0 *object) {
    push_object_record(object);
}

/* Fade-out state written into the object at offset 2 (u16) when a fade-out starts. */
#define OBJ_FADE_STATE_OFFSET   2
#define FADE_STATE_FADING_OUT   0x14
#define FADE_OUT_MODE           4
#define FADE_OUT_PARAM          0x20

/* Start a fade-out if no fade is running, then run the per-frame update (sub_80298D8)
 * on the object. SetScreenFade returns the object pointer in r5, and the original
 * writes the fade state through that returned value, so use it.
 * Returns the object pointer (r5) as it stands after the call. */
static u32 trigger_screen_fade_out(u32 object) {
    if (call_IsScreenFadeActive_triggerScreenFadeOut().r0 == 0) {
        object = (u32)(uintptr_t)call_SetScreenFade_triggerScreenFadeOut(FADE_OUT_MODE, FADE_OUT_PARAM).r5;
        ST16(object + OBJ_FADE_STATE_OFFSET, FADE_STATE_FADING_OUT);
    }
    call_sub_80298D8_triggerScreenFadeOut(G(S20364C0, object));
    return object;
}

/* triggerScreenFadeOut: 08027134-08027150 THUMB, bn6f asm03_0.s:1912
 * inputs: r5 lr   outputs: r2 r3 r4 r5 r6 r7 lr   clobbers: c nz r0 r1 v */
Next triggerScreenFadeOut(void) {
    R5 = trigger_screen_fade_out(R5);
    RETURN_TO_CALLER();
}

/* ── submenu_shiftChipSelectUp ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_IsScreenFadeActive_result_submenu_shiftChipSelectUp;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_submenu_shiftChipSelectUp call_IsScreenFadeActive_submenu_shiftChipSelectUp(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_submenu_shiftChipSelectUp){ R0 };
}

typedef struct { Rec_shift_chip_select_up_chip_info *r0; } call_getLocOfActiveChips_8027E1C_result_submenu_shiftChipSelectUp;
/* register form: generated wrapper: getLocOfActiveChips_8027E1C has no typed C interface yet */
static inline call_getLocOfActiveChips_8027E1C_result_submenu_shiftChipSelectUp call_getLocOfActiveChips_8027E1C_submenu_shiftChipSelectUp(u32 r0) {
    R0 = r0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return (call_getLocOfActiveChips_8027E1C_result_submenu_shiftChipSelectUp){ G(Rec_shift_chip_select_up_chip_info, R0) };
}

typedef struct { u32 r4, r5, r6, r7; } call_sprite_CopyObjTilesToVramSlot_80281D4_result_submenu_shiftChipSelectUp;
/* register form: generated wrapper: sprite_CopyObjTilesToVramSlot_80281D4 has no typed C interface yet */
static inline call_sprite_CopyObjTilesToVramSlot_80281D4_result_submenu_shiftChipSelectUp call_sprite_CopyObjTilesToVramSlot_80281D4_submenu_shiftChipSelectUp(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_CopyObjTilesToVramSlot_80281D4);
    return (call_sprite_CopyObjTilesToVramSlot_80281D4_result_submenu_shiftChipSelectUp){ R4, R5, R6, R7 };
}

void queue_indexed_tile_block(u32 src_index, u32 dest_index);
/* generated wrapper: sprite_queueIndexedTileBlock calls its typed function queue_indexed_tile_block directly (C values, no guest registers) */
static inline void call_sprite_queueIndexedTileBlock(u32 src_index, u32 dest_index) {
    queue_indexed_tile_block(src_index, dest_index);
}

S20364C0 *customScreen_exitSequence(S20364C0 *selectedSlot);
/* generated wrapper: customScreen_ExitSequence_8028E32 calls its typed function customScreen_exitSequence directly (C values, no guest registers) */
static inline void call_customScreen_ExitSequence_8028E32_submenu_shiftChipSelectUp(S20364C0 *selectedSlot) {
    customScreen_exitSequence(selectedSlot);
}

typedef struct { u32 r1, r2, r3, r5; } call_SetScreenFade_result_submenu_shiftChipSelectUp;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_submenu_shiftChipSelectUp call_SetScreenFade_submenu_shiftChipSelectUp(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_submenu_shiftChipSelectUp){ R1, R2, R3, R5 };
}

typedef struct { u32 r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_submenu_shiftChipSelectUp;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_submenu_shiftChipSelectUp call_PlaySoundEffect_submenu_shiftChipSelectUp(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_submenu_shiftChipSelectUp){ R4, R5, R6, R7, R10 };
}

void push_object_record(S20364C0 *object);
/* generated wrapper: sub_80298D8 calls its typed function push_object_record directly (C values, no guest registers) */
static inline void call_sub_80298D8_submenu_shiftChipSelectUp(S20364C0 *object) {
    push_object_record(object);
}

/* Slides the chip-select list up one slot and starts the fade-out, unless a fade is already running.
 * Input: r5 = chip-select menu object. */
static void shift_chip_select_up(S20364C0 *menu) {
    if (call_IsScreenFadeActive_submenu_shiftChipSelectUp().r0 == 0) {
        /* Move each listed chip one slot up, starting from the end of the list,
         * and upload its sprite tiles into the matching VRAM slot. */
        u32 remaining = (u32)menu->NumChipsSelected - 1;
        u32 slot = (u32)(uintptr_t)menu + 0x48 + remaining;
        while (remaining != 0) {
            slot -= 1;
            u32 chip = LD8(slot);
            ST8(slot + 1, chip);

            /* Tile index is the low 9 bits of the 16-bit word the chip's info block points to. */
            Rec_shift_chip_select_up_chip_info *chip_info = call_getLocOfActiveChips_8027E1C_submenu_shiftChipSelectUp(chip).r0;
            u16 *sprite_data = G(u16, chip_info->unk_08);
            u32 tile_index = *sprite_data & 0x1FF;
            call_sprite_CopyObjTilesToVramSlot_80281D4_submenu_shiftChipSelectUp(tile_index, remaining);
            remaining -= 1;
        }

        /* Mark the freed top slot with end-of-list marker 0x0B. */
        ST8(slot, 0x0B);

        /* Set up the cursor entry and queue its icon tiles. */
        Rec_shift_chip_select_up_chip_info *cursor_info = call_getLocOfActiveChips_8027E1C_submenu_shiftChipSelectUp(0x0B).r0;
        cursor_info->unk_07 = 2;
        u32 icon;
        if (cursor_info->unk_06 != 0)
            icon = 0x0D;
        else
            icon = cursor_info->unk_05;
        call_sprite_queueIndexedTileBlock(icon, 0);

        call_customScreen_ExitSequence_8028E32_submenu_shiftChipSelectUp(menu);

        /* Start the fade-out, then play the shift sound, passing along r2 left by the fade call. */
        u32 r2_after_fade = call_SetScreenFade_submenu_shiftChipSelectUp(0, 0x20).r2;
        call_PlaySoundEffect_submenu_shiftChipSelectUp(0x92, r2_after_fade);

        /* Set the menu state to 0x18. */
        menu->StateHandledAndCustMenuStep = 0x18;
    }
    call_sub_80298D8_submenu_shiftChipSelectUp(menu);
}

/* submenu_shiftChipSelectUp: 08027150-080271C2 THUMB */
Next submenu_shiftChipSelectUp(void) {
    shift_chip_select_up(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── sub_80271C2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; } call_IsScreenFadeActive_result_sub_80271C2;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sub_80271C2 call_IsScreenFadeActive_sub_80271C2(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sub_80271C2){ R0, R1, R3 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_chatbox_runScript_result_sub_80271C2;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_sub_80271C2 call_chatbox_runScript_sub_80271C2(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_sub_80271C2){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fields of the battle object (r5) used here, as byte offsets:
 *   +0x01  u8   state/phase byte (set to 4, then 0x34 after the tutorial starts)
 *   +0x02  u16  companion timer, cleared alongside the phase byte
 *   +0x0C  u8   tutorial index; the tutorial plays only when this is 3
 *   +0x0D  u8   tutorial-done marker, set to 4 once the text has been queued
 */
#define FIRST_BATTLE_TUTORIAL_INDEX  3u
#define TUTORIAL_CHATBOX_TEXT_ID     0xAu

/* Once the screen fade has finished, start the first-battle tutorial text if
 * this battle object's tutorial index is 3. Returns the r2 value the original
 * leaves: r2_in when the fade is still running, the tutorial index when the
 * index does not match, and the value the chatbox call leaves in r2 otherwise. */
static u32 start_first_battle_tutorial(Rec_start_first_battle_tutorial_battle_obj *battle_obj, u32 r2_in) {
    if (call_IsScreenFadeActive_sub_80271C2().r0 != 0)
        return r2_in;

    /* Mark the object as in the tutorial phase and clear its timer. */
    battle_obj->unk_01 = 4;
    battle_obj->unk_02 = 0;

    u32 tutorial_index = battle_obj->unk_0C;
    if (tutorial_index != FIRST_BATTLE_TUTORIAL_INDEX)
        return tutorial_index;

    /* Table of tutorial script archives, indexed by 4-byte pointers. */
    u32 archive = TextScriptFirstBattleTutorials[tutorial_index];
    u32 r2_after_chatbox = call_chatbox_runScript_sub_80271C2(archive, TUTORIAL_CHATBOX_TEXT_ID).r2;

    /* Tutorial text has been queued: mark it done and set the phase byte. */
    battle_obj->unk_0D = 4;
    battle_obj->unk_01 = 0x34;
    battle_obj->unk_02 = 0;
    return r2_after_chatbox;
}

Next sub_80271C2(void) {
    R2 = start_first_battle_tutorial(G(Rec_start_first_battle_tutorial_battle_obj, R5), R2);
    RETURN_TO_CALLER();
}

/* ── customScreen_runShuffleFrameStep_80271F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scratch1, scratch2, scratch3, scratch4, screen_addr, scratch6, scratch7; } call_battleObject_chipSelectAnimTick_8029C08_result_sub_80271F8;
/* register form: generated wrapper: battleObject_chipSelectAnimTick_8029C08 has no typed C interface yet */
static inline call_battleObject_chipSelectAnimTick_8029C08_result_sub_80271F8 call_battleObject_chipSelectAnimTick_8029C08_sub_80271F8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_chipSelectAnimTick_8029C08);
    return (call_battleObject_chipSelectAnimTick_8029C08_result_sub_80271F8){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 result, scratch1, scratch2, scratch3, scratch4, screen_addr, scratch6, scratch7; bool z, n, c, v; } call_battleStreamingGfxTransfer_802899C_result;
/* register form: generated wrapper: battleStreamingGfxTransfer_802899C has no typed C interface yet */
static inline call_battleStreamingGfxTransfer_802899C_result call_battleStreamingGfxTransfer_802899C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleStreamingGfxTransfer_802899C);
    return (call_battleStreamingGfxTransfer_802899C_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run one state handler from the jump table. The handlers receive the state offset in r0
 * and their own address in r1. */
static void run_custom_screen_state(u32 state, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame custom screen update: run the current state's handler
 * (initial shuffle or the shuffle animation), then tick the chip select animation
 * and stream its graphics. */
static void custom_screen_tick(S20364C0 *screen, u32 screen_addr) {
    u32 state = screen->StateHandled;  /* byte offset into the handler table */

    /* State handler jump table in ROM */
    run_custom_screen_state(state, off_8027214[state / sizeof(*off_8027214)]);

    call_battleObject_chipSelectAnimTick_8029C08_result_sub_80271F8 anim =
        call_battleObject_chipSelectAnimTick_8029C08_sub_80271F8(screen_addr);
    call_battleStreamingGfxTransfer_802899C(anim.screen_addr);
}

/* customScreen_runShuffleFrameStep_80271F8(r5 = self); registers and flags are left as the last callee sets them */
Next customScreen_runShuffleFrameStep_80271F8(void) {
    custom_screen_tick(G(S20364C0, R5), R5);
    RETURN_TO_CALLER();
}

/* ── sub_802721C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void rebuild_and_shuffle_chip_list(S20364C0 *deck, Toolkit *toolkit);
/* generated wrapper: customScreen_buildShuffledChipList_8029788 calls its typed function rebuild_and_shuffle_chip_list directly (C values, no guest registers) */
static inline void call_sub_8029788(S20364C0 *deck) {
    rebuild_and_shuffle_chip_list(deck, G(Toolkit, A_eToolkit));
}

typedef struct { Rec_begin_custom_screen_exit_chip_location *r0; } call_getLocOfActiveChips_8027E1C_result_sub_802721C;
/* register form: generated wrapper: getLocOfActiveChips_8027E1C has no typed C interface yet */
static inline call_getLocOfActiveChips_8027E1C_result_sub_802721C call_getLocOfActiveChips_8027E1C_sub_802721C(u32 r0) {
    R0 = r0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return (call_getLocOfActiveChips_8027E1C_result_sub_802721C){ G(Rec_begin_custom_screen_exit_chip_location, R0) };
}

S20364C0 *customScreen_exitSequence(S20364C0 *selectedSlot);
/* generated wrapper: customScreen_ExitSequence_8028E32 calls its typed function customScreen_exitSequence directly (C values, no guest registers) */
static inline void call_customScreen_ExitSequence_8028E32_sub_802721C(S20364C0 *selectedSlot) {
    customScreen_exitSequence(selectedSlot);
}

/* Field offsets in the state block passed in r5 (named from how this function uses them). */
enum {
    EXIT_STATE_STEP = 0x02,       /* halfword: current step of the state machine */
    EXIT_STATE_WORK = 0x40,       /* word: cleared before leaving */
    ACTIVE_CHIP_ENTRY_FLAG = 0x07 /* byte in the active-chip location record */
};

/* Close out the custom screen: reset its work word, mark the active-chip
 * record for slot 8, run the exit sequence and advance to step 4.
 * Returns the new step. */
static u32 begin_custom_screen_exit(S20364C0 *state) {
    u32 step = 4;

    state->StepTimer = 0;
    call_sub_8029788(state);

    Rec_begin_custom_screen_exit_chip_location *chip_location = call_getLocOfActiveChips_8027E1C_sub_802721C(8).r0;
    chip_location->unk_07 = 2;

    call_customScreen_ExitSequence_8028E32_sub_802721C(state);

    state->StateHandledAndCustMenuStep = step;
    return step;
}

/* sub_802721C(r5 = state) -> r0 = new step, N/Z from it; C/V are left by the exit sequence */
Next sub_802721C(void) {
    R0 = begin_custom_screen_exit(G(S20364C0, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── customScreen_shuffleAnimationTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r6, r7; } call_sub_802983C_result;
/* register form: generated wrapper: customScreen_refillFolderFromShuffle_802983C has no typed C interface yet */
static inline call_sub_802983C_result call_sub_802983C(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(customScreen_refillFolderFromShuffle_802983C);
    return (call_sub_802983C_result){ R3, R4, R6, R7 };
}

typedef struct { Rec_tick_shuffle_animation_entry *r0; } call_getLocOfActiveChips_8027E1C_result_customScreen_shuffleAnimationTick;
/* register form: generated wrapper: getLocOfActiveChips_8027E1C has no typed C interface yet */
static inline call_getLocOfActiveChips_8027E1C_result_customScreen_shuffleAnimationTick call_getLocOfActiveChips_8027E1C_customScreen_shuffleAnimationTick(u32 r0) {
    R0 = r0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return (call_getLocOfActiveChips_8027E1C_result_customScreen_shuffleAnimationTick){ G(Rec_tick_shuffle_animation_entry, R0) };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battleObject_runCustomScreenChipPickerEffect_8028476_result_customScreen_shuffleAnimationTick;
/* register form: generated wrapper: battleObject_runCustomScreenChipPickerEffect_8028476 has no typed C interface yet */
static inline call_battleObject_runCustomScreenChipPickerEffect_8028476_result_customScreen_shuffleAnimationTick call_battleObject_runCustomScreenChipPickerEffect_8028476_customScreen_shuffleAnimationTick(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_runCustomScreenChipPickerEffect_8028476);
    return (call_battleObject_runCustomScreenChipPickerEffect_8028476_result_customScreen_shuffleAnimationTick){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7; } call_sub_8029688_result;
/* register form: generated wrapper: customScreen_shuffleBattleFolderStep_8029688 has no typed C interface yet */
static inline call_sub_8029688_result call_sub_8029688(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(customScreen_shuffleBattleFolderStep_8029688);
    return (call_sub_8029688_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_customScreen_ExitSequence_8028E32_result_customScreen_shuffleAnimationTick;
/* register form: generated wrapper: customScreen_ExitSequence_8028E32 has no typed C interface yet */
static inline call_customScreen_ExitSequence_8028E32_result_customScreen_shuffleAnimationTick call_customScreen_ExitSequence_8028E32_customScreen_shuffleAnimationTick(S20364C0 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(customScreen_ExitSequence_8028E32);
    return (call_customScreen_ExitSequence_8028E32_result_customScreen_shuffleAnimationTick){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool z, n, c, v; } call_PlaySoundEffect_result_customScreen_shuffleAnimationTick;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_customScreen_shuffleAnimationTick call_PlaySoundEffect_customScreen_shuffleAnimationTick(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_customScreen_shuffleAnimationTick){ R1, R2, R3, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    SHUFFLE_STEP_FRAMES  = 4,           /* one animation step every 4 frames */
    SHUFFLE_ANIM_STEPS   = 8,           /* steps before the shuffle is committed */
    SHUFFLE_SOUND_EFFECT = 0x14 + 0xFF,
};

/* register form: only a waiting frame sets r0, r1 and the flags; on a stepping frame
 * the values PlaySoundEffect leaves must survive, so the adapter cannot write them. */
static void leave_waiting_results(u32 frames, u32 phase) {
    R0 = frames;
    R1 = phase;
    SET_FLAGS_ADD(frames - 1, 1);   /* C and V from the frame counter increment */
    SET_FLAGS_NZ(phase);            /* N and Z from the step phase test */
}

/* Advance the Custom Screen's chip shuffle animation by one frame.
 * `screen` is the Custom Screen state; `r2` is passed through to the callees. */
static void tick_shuffle_animation(u32 r2, S20364C0 *screen) {
    u32 frames = screen->StepTimer + 1;
    screen->StepTimer = frames;

    u32 phase = frames % SHUFFLE_STEP_FRAMES;
    if (phase != 0) {
        leave_waiting_results(frames, phase);
        return;
    }

    if ((frames / SHUFFLE_STEP_FRAMES) >= SHUFFLE_ANIM_STEPS) {
        /* animation finished: commit the shuffle */
        call_sub_802983C_result shuffled = call_sub_802983C(r2, (u32)(uintptr_t)screen);
        screen->Unk_16 = (u32)screen->Unk_16 + 1;     /* count this shuffle */

        /* use up one count in active chip entry 8, and flag it when none are left */
        Rec_tick_shuffle_animation_entry *entry = call_getLocOfActiveChips_8027E1C_customScreen_shuffleAnimationTick(8).r0;
        u32 remaining = (u32)entry->unk_04 - 1;
        u32 used_up = 0;
        entry->unk_04 = remaining;
        if (remaining == 0)
            used_up = 1;
        entry->unk_07 = used_up;

        call_battleObject_runCustomScreenChipPickerEffect_8028476_result_customScreen_shuffleAnimationTick effect =
            call_battleObject_runCustomScreenChipPickerEffect_8028476_customScreen_shuffleAnimationTick(
                used_up, shuffled.r3, shuffled.r4, (u32)(uintptr_t)screen, shuffled.r6);
        r2 = effect.r2;
        screen = G(S20364C0, effect.r5);

        screen->JumpOffset01 = 4;     /* move to the next Custom Screen state */
        screen->StateHandledAndCustMenuStep = 0;    /* and reset its substates */
    } else {
        screen = G(S20364C0, call_sub_8029688(r2, (u32)(uintptr_t)screen).r5);       /* next animation step */
    }

    call_customScreen_ExitSequence_8028E32_result_customScreen_shuffleAnimationTick exit_seq =
        call_customScreen_ExitSequence_8028E32_customScreen_shuffleAnimationTick(screen);
    call_PlaySoundEffect_customScreen_shuffleAnimationTick(SHUFFLE_SOUND_EFFECT, exit_seq.r2);
}

Next customScreen_shuffleAnimationTick(void) {
    tick_shuffle_animation(R2, G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_dispatchStateHandler_802728C ── */
/* Battle chat window object (S20364C0): fields used by the state dispatcher. */
#define oChatbox_State 2     /* u8: state byte, used as a raw BYTE offset into the
                              * handler table below, so live states are 0,4,8,12,16 */
#define oChatbox_Work  0x40  /* word handed to every state handler in r4 */

/* State-handler table.  The original picks the target with an unscaled
 * "ldr r1,[r1,r0]": the state byte indexes the table in bytes, one word slot
 * per state value (0x00,0x04,0x08,0x0C,0x10). */
#define CHATBOX_HANDLER_TABLE 0x080272A4

/* The five table entries (function addresses with the Thumb bit set). */
#define CHATBOX_H_LOAD_OBJ_AND_SET_STATE4 (0x080272B8 + 1) /* state 0x00 */
#define CHATBOX_H_80272D0                 (0x080272D0 + 1) /* state 0x04 */
#define CHATBOX_H_SET_STATE4_IF_FLAG80    (0x08027320 + 1) /* state 0x08 */
#define CHATBOX_H_8027332                 (0x08027332 + 1) /* state 0x0C */
#define CHATBOX_H_8027394                 (0x08027394 + 1) /* state 0x10 */

/* register form: calls battle_loadObjTableEntryAndSetState4_80272B8 outside this file, which has no typed C interface yet */
static void chatbox_state_load_obj_table_entry(u32 self, u32 work, u32 state) {
    R0 = state;                                  /* the state byte itself */
    R1 = CHATBOX_H_LOAD_OBJ_AND_SET_STATE4;      /* handler's own address, as the table load leaves r1 */
    R4 = work;
    R5 = self;
    GUEST_CALL(battle_loadObjTableEntryAndSetState4_80272B8);
}

/* register form: calls battle_tutorialRunScriptStep outside this file, which has no typed C interface yet */
static void chatbox_state_80272D0(S20364C0 *self, Rec_tutorial_runScriptStep_scriptPtr *work, u32 state) {
    R0 = state;
    R1 = CHATBOX_H_80272D0;
    R4 = (u32)(uintptr_t)work;
    R5 = (u32)(uintptr_t)self;
    GUEST_CALL(battle_tutorialRunScriptStep);
}

/* register form: calls chatbox_setState4IfFlag80Clear_8027320 outside this file, which has no typed C interface yet */
static void chatbox_state_set_state4_if_flag80_clear(u32 self, u32 work, u32 state) {
    R0 = state;
    R1 = CHATBOX_H_SET_STATE4_IF_FLAG80;
    R4 = work;
    R5 = self;
    GUEST_CALL(chatbox_setState4IfFlag80Clear_8027320);
}

/* register form: calls battle_runScriptBatchAndWait_8027332 outside this file, which has no typed C interface yet */
static void chatbox_state_8027332(u32 self, u32 work, u32 state) {
    R0 = state;
    R1 = CHATBOX_H_8027332;
    R4 = work;
    R5 = self;
    GUEST_CALL(battle_runScriptBatchAndWait_8027332);
}

/* register form: calls sub_8027394 outside this file, which has no typed C interface yet */
static void chatbox_state_8027394(u32 self, u32 work, u32 state) {
    R0 = state;
    R1 = CHATBOX_H_8027394;
    R4 = work;
    R5 = self;
    GUEST_CALL(sub_8027394);
}

/* register form: calls battleObject_chipSelectAnimTick_8029C08 outside this file, which has no typed C interface yet */
static void chatbox_common_update(void) {
    /* No argument: run with the r5 the state handler left behind, exactly as
     * the original's "bl battleObject_chipSelectAnimTick_8029C08" does (it never reloads r5). */
    GUEST_CALL(battleObject_chipSelectAnimTick_8029C08);
}

/* Advance the battle chat window one frame: run the handler picked by the
 * state byte from the table at 0x080272A4, then always run the common
 * follow-up update.  Returns the caller's r4, which the original only saves
 * and restores around the whole sequence. */
static u32 chatbox_step(S20364C0 *self, u32 saved_r4) {
    u32 work = self->StepTimer;
    u32 state = self->StateHandled;

    /* Same fetch the original performs: an unscaled word load from the handler
     * table at the raw byte offset stored in the state field. */
    u32 handler = LD32(CHATBOX_HANDLER_TABLE + state);

    switch (handler) {
    case CHATBOX_H_LOAD_OBJ_AND_SET_STATE4: /* load obj table entry, move to state 4 */
        chatbox_state_load_obj_table_entry((uintptr_t)self, work, state);
        break;
    case CHATBOX_H_80272D0:
        chatbox_state_80272D0(self, G(Rec_tutorial_runScriptStep_scriptPtr, work), state);
        break;
    case CHATBOX_H_SET_STATE4_IF_FLAG80:    /* state 4 unless flag 0x80 is set */
        chatbox_state_set_state4_if_flag80_clear((uintptr_t)self, work, state);
        break;
    case CHATBOX_H_8027332:
        chatbox_state_8027332((uintptr_t)self, work, state);
        break;
    case CHATBOX_H_8027394:
        chatbox_state_8027394((uintptr_t)self, work, state);
        break;
    default:
        /* Unreachable with live game data: any other state byte would send
         * the original's bx outside the table (a crash). */
        break;
    }

    chatbox_common_update();
    return saved_r4;
}

/* chatbox_dispatchStateHandler_802728C(r5 = chat window object).
 * r2/r3/r5/r6/r8-r12 end up as whatever the callees leave behind. */
Next chatbox_dispatchStateHandler_802728C(void) {
    R4 = chatbox_step(G(S20364C0, R5), R4);
    RETURN_TO_CALLER();
}

/* ── battle_loadObjTableEntryAndSetState4_80272B8 ── */
enum {
    BATTLE_STATE_TABLE_ENTRY_LOADED = 4
};

/* Load the table entry for the current tutorial step and advance the state. */
static void battle_loadObjTableEntryAndSetState4(S20364C0 *obj) {
    u8 table_index = obj->FirstBattleTutorialStep;

    obj->StepTimer = off_8027BEC[table_index];
    obj->StateHandledAndCustMenuStep = BATTLE_STATE_TABLE_ENTRY_LOADED;
}

Next battle_loadObjTableEntryAndSetState4_80272B8(void) {
    battle_loadObjTableEntryAndSetState4(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_tutorialRunScriptStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4; OverworldNPCObject *r5; u32 r6, r7; } call_chatbox_runScript_result;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result call_chatbox_runScript_battle_tutorialRunScriptStep(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result){ R0, R1, R2, R3, R4, G(OverworldNPCObject, R5), R6, R7 };
}

typedef struct { u32 r0, r1, r2, r4; BattleObject *r5; u32 r6; } call_battle_setPlayerNaviStatsField0E_8015BEC_result;
/* register form: generated wrapper: battle_setPlayerNaviStatsField0E_8015BEC has no typed C interface yet */
static inline call_battle_setPlayerNaviStatsField0E_8015BEC_result call_battle_setPlayerNaviStatsField0E_8015BEC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_setPlayerNaviStatsField0E_8015BEC);
    return (call_battle_setPlayerNaviStatsField0E_8015BEC_result){ R0, R1, R2, R4, G(BattleObject, R5), R6 };
}

/* Script opcodes read from the tutorial script at r4. */
enum {
    TUTORIAL_OP_RUN_TEXT_SCRIPT = 0,  /* show a chatbox text script, advance the cursor */
    TUTORIAL_OP_SET_TIMER       = 1,  /* set the step state and a 0x50-frame timer */
    TUTORIAL_OP_SET_NAVI_STAT   = 2,  /* apply a navi stat change, advance the cursor */
};

/* Offsets into the tutorial state object (r5). */
#define TUTORIAL_STATE_OFF         0x02  /* u16 step state */
#define TUTORIAL_ARCHIVE_INDEX_OFF 0x0C  /* u8 index into the archive table */
#define TUTORIAL_SCRIPT_PTR_OFF    0x40  /* u32 current script position */
#define TUTORIAL_TIMER_OFF         0x44  /* u32 frame timer */

/* One step of the tutorial script. The script pointer and state object are
 * taken as parameters. After a callee runs, the original code continues from
 * the callee's returned r4 and r5, so those are used here too. */
static void tutorial_runScriptStep(Rec_tutorial_runScriptStep_scriptPtr *scriptPtr, u32 tutorial, Toolkit *toolkit) {
    u8 opcode = scriptPtr->unk_00;

    switch (opcode) {
    case TUTORIAL_OP_RUN_TEXT_SCRIPT: {
        ST16(tutorial + TUTORIAL_STATE_OFF, 8);

        /* Pick the archive for this tutorial and run the script it names. */
        u8 archiveIndex = LD8(tutorial + TUTORIAL_ARCHIVE_INDEX_OFF);
        u32 archive = TextScriptFirstBattleTutorials[archiveIndex];
        u8 scriptIndex = scriptPtr->unk_01;

        call_chatbox_runScript_result res = call_chatbox_runScript_battle_tutorialRunScriptStep(archive, scriptIndex);

        /* Move past the two-byte opcode and remember where we are. */
        scriptPtr = G(Rec_tutorial_runScriptStep_scriptPtr, res.r4 + 2);
        tutorial = (u32)(uintptr_t)res.r5;
        ST32(tutorial + TUTORIAL_SCRIPT_PTR_OFF, (u32)(uintptr_t)scriptPtr);
        break;
    }

    case TUTORIAL_OP_SET_TIMER:
        ST16(tutorial + TUTORIAL_STATE_OFF, 0xC);
        ST32(tutorial + TUTORIAL_TIMER_OFF, 0x50);
        break;

    case TUTORIAL_OP_SET_NAVI_STAT: {
        /* Read the navi stat from the battle state and apply it with the operand. */
        BattleState *battleState = toolkit->BattleStatePtr;
        u8 naviValue = battleState->PlayerSide;
        u8 operand = scriptPtr->unk_01;

        call_battle_setPlayerNaviStatsField0E_8015BEC_result res =
            call_battle_setPlayerNaviStatsField0E_8015BEC(naviValue, operand);

        /* Move past the two-byte opcode and remember where we are. */
        scriptPtr = G(Rec_tutorial_runScriptStep_scriptPtr, res.r4 + 2);
        tutorial = (u32)(uintptr_t)res.r5;
        ST32(tutorial + TUTORIAL_SCRIPT_PTR_OFF, (u32)(uintptr_t)scriptPtr);
        break;
    }

    default:
        ST16(tutorial + TUTORIAL_STATE_OFF, 0x10);
        break;
    }
}

/* battle_tutorialRunScriptStep: r4 = script pointer, r5 = tutorial state,
 * r10 = toolkit. Results are left in memory and in the callees' registers. */
Next battle_tutorialRunScriptStep(void) {
    tutorial_runScriptStep(G(Rec_tutorial_runScriptStep_scriptPtr, R4), R5, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── chatbox_setState4IfFlag80Clear_8027320 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline u32 call_chatbox_mask_eFlags2009F38_chatbox_setState4IfFlag80Clear_8027320(u32 flag_mask) {
    return chatbox_mask_eFlags(flag_mask);
}

enum {
    CHATBOX_EVENT_FLAG_HOLD_STATE = 0x80,   /* while set, the chatbox state is left alone */
    CHATBOX_STATE_AFTER_HOLD = 4            /* state entered once that flag is clear */
};

/* Move the chatbox on to its next state unless the hold flag is still set. */
static void chatbox_set_state4_if_flag80_clear(Chatbox *chatbox) {
    u32 holdFlag = call_chatbox_mask_eFlags2009F38_chatbox_setState4IfFlag80Clear_8027320(CHATBOX_EVENT_FLAG_HOLD_STATE);

    if (holdFlag == 0) {
        /* The store is a halfword: it starts at the current line byte and also clears the byte after it. */
        *(u16 *)&chatbox->CurrLine = CHATBOX_STATE_AFTER_HOLD;
    }
}

/* chatbox_setState4IfFlag80Clear_8027320(r5 = chatbox) -> none */
Next chatbox_setState4IfFlag80Clear_8027320(void) {
    chatbox_set_state4_if_flag80_clear(G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── battle_runScriptBatchAndWait_8027332 ── */
/* battle_runScriptBatchAndWait_8027332 -- a scripted-batch step: spawn the rest of the current batch of
 * entries (one sub_8001040 call each), then count the step's wait timer down
 * and end the step when it expires or the player cuts it short with buttons. */

/* fields of the owning object (r5) */
#define oScriptStep_State      0x02  /* halfword: state number; 4 moves the step on */
#define oScriptStep_ScriptPos  0x40  /* word: where to resume the script           */
#define oScriptStep_WaitTimer  0x44  /* word: frames of waiting left               */

/* ROM table (byte_8027388) supplying sub_8001040's r2 argument, indexed by the
 * low 7 bits of an entry's flags byte (first words 0, 0x40000000, then the ROM
 * data that follows -- as far in as the original can read). */
#define ENTRY_ARG2_TABLE byte_8027388

/* register form: calls sub_8001040 outside this file, which has no typed C interface yet.
 * register form: also returns the call's leftover r3 -- the original hands that value back
 * to its callers whenever it skips the joypad read, and it exists only in the guest
 * register file, so C cannot reconstruct it. */
static u32 spawn_batch_entry(u8 a, u8 b, u32 arg2) {
    R0 = a;
    R1 = b;
    R2 = arg2;
    R3 = 0xB37A;  /* fixed arguments at this call site */
    R4 = 1;
    GUEST_CALL(sub_8001040);
    return R3;
}

/* Entries are three bytes (a, b, flags) beginning one byte past script_pos; bit 7 of
 * the flags byte marks the batch's last entry, its low 7 bits pick the r2 argument.
 * After the batch, the wait timer ticks down and the step ends -- script position
 * saved, state 4 -- when it reaches zero, or early on the A button once no more than
 * 0x44 frames remain, or on the B button at any point in that window.
 * Returns the value to leave in r3: the joypad pointer when it was read, otherwise
 * the last spawn call's leftover r3. */
static u32 run_batch_and_wait(u32 script_pos, S20364C0 *owner, Toolkit *toolkit) {
    u32 pos = script_pos + 1;  /* skip the byte in front of the first entry */
    u32 leftover_r3;

    bool last_entry;
    do {
        u8 flags = LD8(pos + 2);
        leftover_r3 = spawn_batch_entry(LD8(pos), LD8(pos + 1),
                          ENTRY_ARG2_TABLE[(flags & 0x7F)]);
        last_entry = (LD8(pos + 2) & 0x80) != 0;  /* re-read after the call, as the original does */
        pos += 3;
    } while (!last_entry);

    u32 frames_left = owner->StepTimer2 - 1;
    owner->StepTimer2 = frames_left;

    u32 r3 = leftover_r3;
    bool step_done = frames_left == 0;
    if (!step_done && (s32)frames_left <= 0x44) {
        Joypad *joypad = toolkit->JoypadPtr;
        r3 = (uintptr_t)joypad;  /* the original keeps the joypad pointer in r3 from here on */
        step_done = (joypad->Pressed & 1) != 0   /* A held    */
                 || (joypad->LowSensitivityHeld & 2) != 0;  /* B pressed */
    }

    if (step_done) {
        owner->StepTimer = pos;
        owner->StateHandledAndCustMenuStep = 4;
    }

    return r3;
}

/* battle_runScriptBatchAndWait_8027332(r4 = entry-list position, r5 = owning object, r10 = toolkit).
 * r2 keeps whatever the last spawn call left there; r5/r6/r10 are untouched. */
Next battle_runScriptBatchAndWait_8027332(void) {
    R3 = run_batch_and_wait(R4, G(S20364C0, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── sub_8027394 ── */
/* Battle state index this routine switches to. */
enum {
    BATTLE_STATE_INDEX_RESET = 4
};

/* Puts the battle state into its reset state index and clears its phase/init-flag halfword.
 * Called by sub_8027394 with the state pointer. */
static void reset_object_state(BattleState *state) {
    state->Index_01 = BATTLE_STATE_INDEX_RESET;
    state->StatePhaseAndInitFlag = 0;
}

/* sub_8027394(r5 = battle state) */
Next sub_8027394(void) {
    reset_object_state(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchModeHandler_80273A4 ── */
/* Battle-object mode dispatcher (battleObject_dispatchModeHandler_80273A4).
 *
 * The original is a trampoline: it reads the object's mode byte,
 * loads the object's handler context, looks the handler up in a jump
 * table indexed by the raw mode byte, and tail-calls it.
 * The callee's register results and flags are whatever the handler leaves
 * behind; the trailing pop restores the caller's r4 and returns.
 * The table lookup is not range-checked, so any mode byte outside 0..0x10
 * still jumps to whatever word sits at table+mode - reproduced here with a
 * call through the computed address. */

/* register form: the handler address comes from a jump table at runtime, so
 * the call must go through its code address; the handler is entered with
 * r0 = mode byte, r1 = table entry (as the original leaves it), r4 = context. */
void call_mode_handler(u32 target, u32 mode, u32 context) {
    R0 = mode;
    R1 = target;
    R4 = context;
    GUEST_CALL_ADDR(target);
}

static void dispatch_battle_object_mode(BattleObject *obj) {
    u32 context = obj->XVelocity;             /* per-object handler context */
    u32 mode    = obj->Type;                  /* handler selector byte */
    /* Byte-indexed jump table of mode handlers (header has no type for it) */
    u32 target  = off_80273B8[mode / sizeof(*off_80273B8)];

    call_mode_handler(target, mode, context);
}

/* battleObject_dispatchModeHandler_80273A4(r5 = battle object, r10/lr pass through to the handler)
 * -> r2 r3 r5 r6 r8 r9 r10 r11 r12 from the handler; r4 preserved. */
Next battleObject_dispatchModeHandler_80273A4(void) {
    u32 r4_in = R4;
    dispatch_battle_object_mode(G(BattleObject, R5));
    R4 = r4_in;                /* pop {r4,pc} restores the caller's r4 */
    RETURN_TO_CALLER();
}

/* ── battle_object_SelectHandlerByMode_80273CC ── */
enum {
    HANDLER_SELECTED_STATE = 4
};

/* Select the next routine for the object's mode and advance its state. */
static void battle_object_select_handler_by_mode(S20364C0 *object) {
    u8 mode = object->FirstBattleTutorialStep;

    object->StepTimer = off_8027C84[mode];
    object->StateHandledAndCustMenuStep = HANDLER_SELECTED_STATE;
}

/* battle_object_SelectHandlerByMode_80273CC: r5 = battle object, lr = return address */
Next battle_object_SelectHandlerByMode_80273CC(void) {
    battle_object_select_handler_by_mode(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_setStateByteTo8_80273E4 ── */
enum {
    THIRD_STATE_HANDLER_OFFSET = 8
};

void store_byte_eight(S20364C0 *state) {
    state->JumpOffset00 = THIRD_STATE_HANDLER_OFFSET;
}

Next battleObject_setStateByteTo8_80273E4(void) {
    store_byte_eight(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── chatbox_resetTextStateIfHidden_80273EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline u32 call_chatbox_mask_eFlags2009F38_chatbox_resetTextStateIfHidden_80273EC(u32 flag_mask) {
    return chatbox_mask_eFlags(flag_mask);
}

ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 chip_select_tick_battleObject_chipSelectAnimTick_8029C08(S20364C0 *obj, Toolkit *toolkit);
/* generated wrapper: battleObject_chipSelectAnimTick_8029C08 calls its typed function chip_select_tick_battleObject_chipSelectAnimTick_8029C08 directly (C values, no guest registers) */
static inline void call_battleObject_chipSelectAnimTick_8029C08_chatbox_resetTextStateIfHidden_80273EC(u32 obj) {
    chip_select_tick_battleObject_chipSelectAnimTick_8029C08(G(S20364C0, obj), &eToolkit);
}

/* Flag passed to the chatbox mask test: set while the chatbox is hidden. */
#define CHATBOX_HIDDEN_FLAG 0x80

/* Resets the chatbox text state unless the chatbox is hidden, then ticks its
 * chip-select animation. The hidden check uses the mask-flag result, and the
 * animation tick runs on every path. */
static void reset_text_state_if_hidden(S20364C0 *chatbox) {
    if (call_chatbox_mask_eFlags2009F38_chatbox_resetTextStateIfHidden_80273EC(CHATBOX_HIDDEN_FLAG) == 0) {
        /* Copy the stored text-state byte into the active slot, then clear the counter. */
        chatbox->JumpOffset01 = chatbox->Unk_0d;
        chatbox->StateHandledAndCustMenuStep = 0;
    }
    call_battleObject_chipSelectAnimTick_8029C08_chatbox_resetTextStateIfHidden_80273EC((uintptr_t)chatbox);
}

/* chatbox_resetTextStateIfHidden_80273EC: r5 = chatbox. No results of its own;
 * r2-r6 are left by the animation tick. */
Next chatbox_resetTextStateIfHidden_80273EC(void) {
    reset_text_state_if_hidden(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── customScreen_chipSelectTick_8027406 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 ChipEntryAddr; } call_getLocOfActiveChips_8027E1C_result_sub_8027406;
/* register form: generated wrapper: getLocOfActiveChips_8027E1C has no typed C interface yet */
static inline call_getLocOfActiveChips_8027E1C_result_sub_8027406 call_getLocOfActiveChips_8027E1C_sub_8027406(u32 r0) {
    R0 = r0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return (call_getLocOfActiveChips_8027E1C_result_sub_8027406){ R0 };
}

typedef struct { u32 Out1, Out2, Out3, Out4, ChipSelectObjectAddr, Out6, Out7; } call_battleObject_chipSelectAnimTick_8029C08_result_sub_8027406;
/* register form: generated wrapper: battleObject_chipSelectAnimTick_8029C08 has no typed C interface yet */
static inline call_battleObject_chipSelectAnimTick_8029C08_result_sub_8027406 call_battleObject_chipSelectAnimTick_8029C08_sub_8027406(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_chipSelectAnimTick_8029C08);
    return (call_battleObject_chipSelectAnimTick_8029C08_result_sub_8027406){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 Out0, Out1, Out2, Out3, Out5, Out6, Out7; bool z, n, c, v; } call_battleStreamingGfxTransfer_802899C_result_sub_8027406;
/* register form: generated wrapper: battleStreamingGfxTransfer_802899C has no typed C interface yet */
static inline call_battleStreamingGfxTransfer_802899C_result_sub_8027406 call_battleStreamingGfxTransfer_802899C_sub_8027406(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleStreamingGfxTransfer_802899C);
    return (call_battleStreamingGfxTransfer_802899C_result_sub_8027406){ R0, R1, R2, R3, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* index of the active-chip entry looked up for the chip select step */
enum { CHIP_SELECT_ACTIVE_CHIP_INDEX = 8 };

/* register form: the current step is looked up in a jump table (no struct) and
 * called through its code address; it takes the active chips pointer in r4,
 * which this function must leave as it found it. */
static void run_chip_select_state(S20364C0 *self_addr, u32 chips) {
    u32 saved_r4 = R4;
    u32 state = self_addr->StateHandled;
    u32 handler = LD32(A_off_8027428 + state);
    R0 = state;
    R1 = handler;
    R4 = chips;
    GUEST_CALL_ADDR(handler);
    R4 = saved_r4;
}

/* One frame of chip selection on the custom screen: run the current step,
 * then animate the selection and stream its graphics. */
void update_chip_select(S20364C0 *self_addr) {
    u32 active_chips = call_getLocOfActiveChips_8027E1C_sub_8027406(CHIP_SELECT_ACTIVE_CHIP_INDEX).ChipEntryAddr;

    run_chip_select_state(self_addr, active_chips);

    u32 chip_select_object = call_battleObject_chipSelectAnimTick_8029C08_sub_8027406((uintptr_t)self_addr).ChipSelectObjectAddr;
    call_battleStreamingGfxTransfer_802899C_sub_8027406(chip_select_object);
}

/* customScreen_chipSelectTick_8027406(r5 = custom screen state) */
Next customScreen_chipSelectTick_8027406(void) {
    update_chip_select(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── customScreen_resetChipSelectState_8027434 ── */
enum {
    LIST_OFFSET = 0x60,
    LIST_ENTRIES = 8,
    LIST_EMPTY = 0xFFFF
};

/* Reset the work state at `work`: initialise its counters, empty its 8-entry
 * halfword list and set the halfword at +2 to 4.
 * Returns the address of the list (the original leaves it in r2). */
static u32 reset_work_state(S20364C0 *work) {
    u16 *list = G(u16, (uintptr_t)work + LIST_OFFSET);

    work->StepTimer = 0x18;
    work->StepTimer2 = 0;
    work->DiscardCount = 0;

    for (u32 i = 0; i < LIST_ENTRIES; i++)
        list[i] = LIST_EMPTY;

    work->StateHandledAndCustMenuStep = 4;
    return (u32)(uintptr_t)list;
}

/* customScreen_resetChipSelectState_8027434(r5 = work state) -> r2 = address of its list */
Next customScreen_resetChipSelectState_8027434(void) {
    R2 = reset_work_state(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── customScreen_consumeSelectedChipsStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_getLocOfActiveChips_8027E1C_result_customScreen_consumeSelectedChipsStep;
/* register form: generated wrapper: getLocOfActiveChips_8027E1C has no typed C interface yet */
static inline call_getLocOfActiveChips_8027E1C_result_customScreen_consumeSelectedChipsStep call_getLocOfActiveChips_8027E1C_customScreen_consumeSelectedChipsStep(u32 r0) {
    R0 = r0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return (call_getLocOfActiveChips_8027E1C_result_customScreen_consumeSelectedChipsStep){ R0 };
}

typedef struct { u32 r4; S20364C0 *r5; u32 r6, r7; } call_sprite_CopyObjTilesToVramSlot_80281D4_result_customScreen_consumeSelectedChipsStep;
/* register form: generated wrapper: sprite_CopyObjTilesToVramSlot_80281D4 has no typed C interface yet */
static inline call_sprite_CopyObjTilesToVramSlot_80281D4_result_customScreen_consumeSelectedChipsStep call_sprite_CopyObjTilesToVramSlot_80281D4_customScreen_consumeSelectedChipsStep(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_CopyObjTilesToVramSlot_80281D4);
    return (call_sprite_CopyObjTilesToVramSlot_80281D4_result_customScreen_consumeSelectedChipsStep){ R4, G(S20364C0, R5), R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6; } call_customScreen_redrawChipSlot_8029CD4_result_customScreen_consumeSelectedChipsStep;
/* register form: generated wrapper: customScreen_redrawChipSlot_8029CD4 has no typed C interface yet */
static inline call_customScreen_redrawChipSlot_8029CD4_result_customScreen_consumeSelectedChipsStep call_customScreen_redrawChipSlot_8029CD4_customScreen_consumeSelectedChipsStep(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(customScreen_redrawChipSlot_8029CD4);
    return (call_customScreen_redrawChipSlot_8029CD4_result_customScreen_consumeSelectedChipsStep){ R2, R3, R4, R5, R6 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battleObject_runCustomScreenChipPickerEffect_8028476_result_customScreen_consumeSelectedChipsStep;
/* register form: generated wrapper: battleObject_runCustomScreenChipPickerEffect_8028476 has no typed C interface yet */
static inline call_battleObject_runCustomScreenChipPickerEffect_8028476_result_customScreen_consumeSelectedChipsStep call_battleObject_runCustomScreenChipPickerEffect_8028476_customScreen_consumeSelectedChipsStep(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_runCustomScreenChipPickerEffect_8028476);
    return (call_battleObject_runCustomScreenChipPickerEffect_8028476_result_customScreen_consumeSelectedChipsStep){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4; S20364C0 *r5; u32 r6, r7, r10; } call_PlaySoundEffect_result_customScreen_consumeSelectedChipsStep;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_customScreen_consumeSelectedChipsStep call_PlaySoundEffect_customScreen_consumeSelectedChipsStep(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_customScreen_consumeSelectedChipsStep){ R2, R3, R4, G(S20364C0, R5), R6, R7, R10 };
}

typedef struct { u32 r4, r6; } call_battle_compactFolderChipList_802945A_result;
/* register form: generated wrapper: battle_compactFolderChipList_802945A has no typed C interface yet */
static inline call_battle_compactFolderChipList_802945A_result call_battle_compactFolderChipList_802945A(void) {
    GUEST_CALL(battle_compactFolderChipList_802945A);
    return (call_battle_compactFolderChipList_802945A_result){ R4, R6 };
}

/* register form: generated wrapper: battle_refillFolderFromDiscardPile has no typed C interface yet */
static inline void call_battle_refillFolderFromDiscardPile(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_refillFolderFromDiscardPile);
}

typedef struct { u32 r2, r3; } call_battle_clearActiveChipState2_result;
/* register form: generated wrapper: battle_clearActiveChipState2 has no typed C interface yet */
static inline call_battle_clearActiveChipState2_result call_battle_clearActiveChipState2(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_clearActiveChipState2);
    return (call_battle_clearActiveChipState2_result){ R2, R3 };
}

/* register form: none needed for the typed code; only the BIOS divide and the adapter touch registers. */

#define CHIP_CONSUME_PERIOD   25       /* frames between two consumed chips */
#define CHIP_GLOW_FRAMES      0x14     /* how long slot 8 stays highlighted afterwards */
#define EMPTY_CHIP_SLOT       0xFFFF

/* BIOS Div (svc 6): returns num / den. It also leaves |quotient| in r3, which callers see. */
static u32 bios_div(u32 num, u32 den) {
    R0 = num;
    R1 = den;
    swi_call(6);
    return R0;
}

/* Nothing left to consume: tidy the folder, refill it and advance the screen to state 8. */
static void finish_chip_consumption(S20364C0 *screen) {
    call_battle_compactFolderChipList_802945A();
    call_battle_refillFolderFromDiscardPile((uintptr_t)screen);
    call_battle_clearActiveChipState2((uintptr_t)screen);
    screen->StateHandledAndCustMenuStep = 8;
}

/* Take the last selected chip out of its slot, record it and redraw the screen.
 * Returns the screen pointer (r5) as the callees leave it. */
static S20364C0 *consume_chip(S20364C0 *screen, Rec_consume_chip_chipInfo *chipInfo, Toolkit *toolkit) {
    if (chipInfo->unk_04 & 1) {
        BattleState *battleState = toolkit->BattleStatePtr;
        battleState->BeastOutFlag = 0;
    }

    /* empty the chip's folder slot and append the chip to the consumed list */
    u16 *folderSlot = chipInfo->unk_08;
    u32 chip = *folderSlot;
    *folderSlot = EMPTY_CHIP_SLOT;

    u32 consumedCount = screen->DiscardCount;
    ST16((u32)(uintptr_t)screen + 0x60 + consumedCount * 2, chip);
    screen->DiscardCount = consumedCount + 1;

    u32 selectedCount = (u32)screen->NumChipsSelected - 1;
    screen->NumChipsSelected = selectedCount;

    screen = call_sprite_CopyObjTilesToVramSlot_80281D4_customScreen_consumeSelectedChipsStep(0x1FF, selectedCount).r5;

    call_customScreen_redrawChipSlot_8029CD4_result_customScreen_consumeSelectedChipsStep redraw =
        call_customScreen_redrawChipSlot_8029CD4_customScreen_consumeSelectedChipsStep(screen->NumChipsSelected, 0, 0);
    call_battleObject_runCustomScreenChipPickerEffect_8028476_result_customScreen_consumeSelectedChipsStep effect =
        call_battleObject_runCustomScreenChipPickerEffect_8028476_customScreen_consumeSelectedChipsStep(
            redraw.r2, redraw.r3, (u32)(uintptr_t)chipInfo, redraw.r5, redraw.r6);
    screen = call_PlaySoundEffect_customScreen_consumeSelectedChipsStep(0x97 + 0xFF, effect.r2).r5;

    screen->StepTimer2 = CHIP_GLOW_FRAMES;
    return screen;
}

static void consume_selected_chips_step(S20364C0 *screen, Toolkit *toolkit) {
    u32 frame = screen->StepTimer + 1;
    screen->StepTimer = frame;

    u32 remainder = frame - bios_div(frame, CHIP_CONSUME_PERIOD) * CHIP_CONSUME_PERIOD;
    if (remainder == 0) {
        u32 selectedCount = screen->NumChipsSelected;
        if (selectedCount == 0) {
            finish_chip_consumption(screen);
            return;
        }

        u32 slot = LD8((u32)(uintptr_t)screen + 0x47 + selectedCount);
        u32 chipInfo = call_getLocOfActiveChips_8027E1C_customScreen_consumeSelectedChipsStep(slot).r0;
        if (LD8(chipInfo) != 0) {
            finish_chip_consumption(screen);
            return;
        }

        screen = consume_chip(screen, G(Rec_consume_chip_chipInfo, chipInfo), toolkit);
    }

    /* highlight slot 8 while the glow timer is running */
    u32 glowTimer = screen->StepTimer2;
    if (glowTimer != 0) {
        screen->StepTimer2 = glowTimer - 1;
        Rec_consume_selected_chips_step_slotInfo *slotInfo = G(Rec_consume_selected_chips_step_slotInfo, call_getLocOfActiveChips_8027E1C_customScreen_consumeSelectedChipsStep(8).r0);
        slotInfo->unk_07 = 3;
    } else {
        Rec_consume_selected_chips_step_slotInfo *slotInfo = G(Rec_consume_selected_chips_step_slotInfo, call_getLocOfActiveChips_8027E1C_customScreen_consumeSelectedChipsStep(8).r0);
        slotInfo->unk_07 = 0;
    }
}

Next customScreen_consumeSelectedChipsStep(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    consume_selected_chips_step(G(S20364C0, R5), G(Toolkit, R10));
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── customScreen_confirmChipSelection ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_confirm_chip_selection_activeChips *r0; } call_getLocOfActiveChips_8027E1C_result_customScreen_confirmChipSelection;
/* register form: generated wrapper: getLocOfActiveChips_8027E1C has no typed C interface yet */
static inline call_getLocOfActiveChips_8027E1C_result_customScreen_confirmChipSelection call_getLocOfActiveChips_8027E1C_customScreen_confirmChipSelection(u32 r0) {
    R0 = r0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return (call_getLocOfActiveChips_8027E1C_result_customScreen_confirmChipSelection){ G(Rec_confirm_chip_selection_activeChips, R0) };
}

typedef struct { u32 r2, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_customScreen_confirmChipSelection;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_customScreen_confirmChipSelection call_PlaySoundEffect_customScreen_confirmChipSelection(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_customScreen_confirmChipSelection){ R2, R4, R5, R6, R7, R10 };
}

S20364C0 *customScreen_exitSequence(S20364C0 *selectedSlot);
/* generated wrapper: customScreen_ExitSequence_8028E32 calls its typed function customScreen_exitSequence directly (C values, no guest registers) */
static inline void call_customScreen_ExitSequence_8028E32_customScreen_confirmChipSelection(S20364C0 *selectedSlot) {
    customScreen_exitSequence(selectedSlot);
}

/* Custom screen state, as offsets from the structure in r5 */
#define CUSTOM_SCREEN_STATE        0x01
#define CUSTOM_SCREEN_SUBSTATE     0x02  /* halfword */
#define CUSTOM_SCREEN_CONFIRMS     0x30  /* word: number of confirmed selections */

/* Fields of the active-chips record returned by getLocOfActiveChips */
#define ACTIVE_CHIPS_COUNTDOWN     0x04
#define ACTIVE_CHIPS_EXPIRED_FLAG  0x07

#define CUSTOM_SCREEN_STATE_EXIT   4
#define SOUND_CONFIRM_SELECTION    0x182

/* The player confirms the chosen chips: tick the active-chips countdown,
 * play the confirm sound and start closing the custom screen. */
static void confirm_chip_selection(S20364C0 *screen) {
    screen->ConfirmCount = screen->ConfirmCount + 1;

    Rec_confirm_chip_selection_activeChips *activeChips = call_getLocOfActiveChips_8027E1C_customScreen_confirmChipSelection(8).r0;

    /* The record is marked with 2 on the confirm that brings its countdown to zero */
    u32 countdown = (u32)activeChips->unk_04 - 1;
    u32 expiredFlag = 0;
    activeChips->unk_04 = countdown;
    if (countdown == 0)
        expiredFlag = 2;
    activeChips->unk_07 = expiredFlag;

    screen->JumpOffset01 = CUSTOM_SCREEN_STATE_EXIT;
    screen->StateHandledAndCustMenuStep = 0;

    /* PlaySoundEffect also receives r2, which still holds the flag value here */
    call_PlaySoundEffect_customScreen_confirmChipSelection(SOUND_CONFIRM_SELECTION, expiredFlag);
    call_customScreen_ExitSequence_8028E32_customScreen_confirmChipSelection(screen);
}

/* customScreen_confirmChipSelection(r5 = custom screen state) */
Next customScreen_confirmChipSelection(void) {
    confirm_chip_selection(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── sub_802753E ── */
/* Writes 4 to the byte at object+1 and 0 to the halfword at object+2.
 * Returns 0, which the adapter reports as r0 with Z set. */
static u32 reset_object_display_fields(S20364C0 *object) {
    object->JumpOffset01 = 4;
    object->StateHandledAndCustMenuStep = 0;
    return 0;
}

/* sub_802753E(r5 = object) -> r0, nz */
Next sub_802753E(void) {
    R0 = reset_object_display_fields(G(S20364C0, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_chipSelectUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4; S20364C0 *r5; u32 r6, r7; } call_battleObject_chipSelectAnimTick_8029C08_result_battleObject_chipSelectUpdate;
/* register form: generated wrapper: battleObject_chipSelectAnimTick_8029C08 has no typed C interface yet */
static inline call_battleObject_chipSelectAnimTick_8029C08_result_battleObject_chipSelectUpdate call_battleObject_chipSelectAnimTick_8029C08_battleObject_chipSelectUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_chipSelectAnimTick_8029C08);
    return (call_battleObject_chipSelectAnimTick_8029C08_result_battleObject_chipSelectUpdate){ R1, R2, R3, R4, G(S20364C0, R5), R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battleStreamingGfxTransfer_802899C_result_battleObject_chipSelectUpdate;
/* register form: generated wrapper: battleStreamingGfxTransfer_802899C has no typed C interface yet */
static inline call_battleStreamingGfxTransfer_802899C_result_battleObject_chipSelectUpdate call_battleStreamingGfxTransfer_802899C_battleObject_chipSelectUpdate(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleStreamingGfxTransfer_802899C);
    return (call_battleStreamingGfxTransfer_802899C_result_battleObject_chipSelectUpdate){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleObject_chipSelectUpdate: 08027548-08027574 THUMB, bn6f asm03_0.s:2559.
 * Runs the handler for the object's current chip-select state (byte at +2),
 * then advances the chip-select animation and the streaming graphics transfer. */

/* register form: the handler is chosen at run time from a jump table, so it is
 * called through a code address (mov lr, pc; bx r1). The handler may change r5,
 * so the object pointer it leaves in r5 is returned for the calls that follow. */
static S20364C0 *call_chip_select_handler(u32 handler, u32 state, u32 object) {
    R0 = state;
    R1 = handler;
    R5 = object;
    GUEST_CALL_ADDR(handler);
    return G(S20364C0, R5);
}

static void chipSelect_update(S20364C0 *object) {
    /* The state byte selects the handler. The table is indexed by this byte
     * as a plain byte offset, exactly as the original ldr r1, [r1, r0] does. */
    u32 state = (u32)object->StateHandled;
    u32 handler = off_8027564[state / sizeof(*off_8027564)];

    object = call_chip_select_handler(handler, state, (u32)(uintptr_t)object);

    /* The animation step returns the object pointer in r5 for the transfer. */
    object = call_battleObject_chipSelectAnimTick_8029C08_battleObject_chipSelectUpdate((u32)(uintptr_t)object).r5;
    call_battleStreamingGfxTransfer_802899C_battleObject_chipSelectUpdate((u32)(uintptr_t)object);
}

Next battleObject_chipSelectUpdate(void) {
    chipSelect_update(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── sub_8027574 ── */
/* Clears the 32-bit word at obj+0x40 and writes 4 to the halfword at obj+2.
 * Leaves no return value or flags. */
static void clear_obj_word_and_set_halfword(Rec_clear_obj_word_and_set_halfword_obj *obj) {
    obj->unk_40 = 0;
    obj->unk_02 = 4;
}

/* sub_8027574(r5 = object pointer) */
Next sub_8027574(void) {
    clear_obj_word_and_set_halfword(G(Rec_clear_obj_word_and_set_halfword_obj, R5));
    RETURN_TO_CALLER();
}

/* ── startFadeStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_SetScreenFade_result_startFadeStep;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_startFadeStep call_SetScreenFade_startFadeStep(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_startFadeStep){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fade object field offsets (fade object pointer is in r5). */
#define oFadeObj_StepCounter    0x40  /* word: frames elapsed in the current fade step */
#define oFadeObj_State          0x02  /* halfword: state the fade object moves to when the step completes */

#define FADE_STEP_FRAMES        0x10  /* frames per fade step */
#define FADE_STATE_STEP_DONE    0x08  /* state value written when a step completes */
#define FADE_TYPE_SCREEN        0x04  /* SetScreenFade type argument */
#define FADE_PARAM_SCREEN       0x20  /* SetScreenFade parameter argument */

/* Count one frame of a screen fade. When a step's frames have elapsed, restart
 * the counter, start the screen fade, and move the fade object to its done state. */
static void advance_fade_step(Rec_advance_fade_step_fade_obj *fade_obj) {
    u32 counter = fade_obj->unk_40 + 1;
    fade_obj->unk_40 = counter;

    if ((s32)counter < FADE_STEP_FRAMES)
        return;

    fade_obj->unk_40 = 0;
    call_SetScreenFade_startFadeStep(FADE_TYPE_SCREEN, FADE_PARAM_SCREEN);
    fade_obj->unk_02 = FADE_STATE_STEP_DONE;
}

/* startFadeStep(r5 = fade object) */
Next startFadeStep(void) {
    advance_fade_step(G(Rec_advance_fade_step_fade_obj, R5));
    RETURN_TO_CALLER();
}

/* ── sub_802759E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; } call_IsScreenFadeActive_result_sub_802759E;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sub_802759E call_IsScreenFadeActive_sub_802759E(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sub_802759E){ R0, R1, R3 };
}

typedef struct { SubMenu *r5; bool c; } call_SetScreenFade_result_sub_802759E;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_802759E call_SetScreenFade_sub_802759E(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_802759E){ G(SubMenu, R5), CARRY_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5, r6; } call_sub_802A0C8_result;
/* register form: generated wrapper: sub_802A0C8 has no typed C interface yet */
static inline call_sub_802A0C8_result call_sub_802A0C8(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_802A0C8);
    return (call_sub_802A0C8_result){ R1, R2, R3, R5, R6 };
}

typedef struct { u32 r1, r2, r3; Rec_PlaySoundEffect_result_sub_802759E_r5 *r5; u32 r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_sub_802759E;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_802759E call_PlaySoundEffect_sub_802759E(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_802759E){ R1, R2, R3, G(Rec_PlaySoundEffect_result_sub_802759E_r5, R5), R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Object field offsets used by the fade-start routine (the struct's name is not known yet). */
#define OBJ_REQUEST_STATE  0x38  /* u16: state requested by the caller */
#define OBJ_ACTIVE_STATE   0x3A  /* u16: copy of the requested state */
#define OBJ_TIMER_sub_802759E          0x02  /* u16: set to 0xC once the fade has started */

/* Start a screen fade for the object in r5, unless a fade is already running.
 * Sets the object's bit in the flag halfword at word_20349AE, then plays sound 0x92. */
static void start_fade_for_object(u32 obj) {
    if (call_IsScreenFadeActive_sub_802759E().r0 != 0)
        return;

    /* The callee may change r5, so continue with the r5 it returns. */
    obj = (u32)(uintptr_t)call_SetScreenFade_sub_802759E(0, 0x20).r5;

    u16 state = LD16(obj + OBJ_REQUEST_STATE);
    ST16(obj + OBJ_ACTIVE_STATE, state);

    /* ARM LSL by a register: the low byte is the shift count, and shifts of 32 or more give 0. */
    u32 shift = state & 0xFF;
    u32 bit = (shift < 32) ? (1u << shift) : 0;
    word_20349AE[0] = (u16)(word_20349AE[0] | bit);

    /* sub_802A0C8 returns r2, which the original passes on as PlaySoundEffect's r2. */
    call_sub_802A0C8_result queued = call_sub_802A0C8(state);
    call_PlaySoundEffect_result_sub_802759E sound = call_PlaySoundEffect_sub_802759E(0x92, queued.r2);

    /* Use the r5 that the last callee returned. */
    sound.r5->unk_02 = 0xC;
}

/* sub_802759E(r5 = object) */
Next sub_802759E(void) {
    start_fade_for_object(R5);
    RETURN_TO_CALLER();
}

/* ── state_waitFadeEndThenAdvance ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; } call_IsScreenFadeActive_result_state_waitFadeEndThenAdvance;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_state_waitFadeEndThenAdvance call_IsScreenFadeActive_state_waitFadeEndThenAdvance(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_state_waitFadeEndThenAdvance){ R0, R1, R3 };
}

/* Wait while the screen fade is running. Once it has ended, move the
 * state object to the next state (4) and reset its sub-step counter. */
static void wait_fade_then_advance(Rec_wait_fade_then_advance_stateObj *stateObj) {
    if (call_IsScreenFadeActive_state_waitFadeEndThenAdvance().r0 != 0)
        return;
    stateObj->unk_01 = 4;   /* next state */
    stateObj->unk_02 = 0;  /* sub-step counter */
}

/* state_waitFadeEndThenAdvance(r5 = state object) */
Next state_waitFadeEndThenAdvance(void) {
    wait_fade_then_advance(G(Rec_wait_fade_then_advance_stateObj, R5));
    RETURN_TO_CALLER();
}

/* ── battleObjectStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_battleObject_chipSelectAnimTick_8029C08_result_battleObjectStep;
/* register form: generated wrapper: battleObject_chipSelectAnimTick_8029C08 has no typed C interface yet */
static inline call_battleObject_chipSelectAnimTick_8029C08_result_battleObjectStep call_battleObject_chipSelectAnimTick_8029C08_battleObjectStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_chipSelectAnimTick_8029C08);
    return (call_battleObject_chipSelectAnimTick_8029C08_result_battleObjectStep){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Run one state handler through its code address.
 * The handler is entered with r0 = its table offset and r1 = its own address,
 * and r5 still pointing at the battle object. */
static void call_state_handler(u32 stateOffset, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = stateOffset;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame battle object update: run the handler for the current state,
 * then advance the chip select animation. */
static void battle_object_step(S20364C0 *self) {
    /* The byte at +2 is the current state, stored as a byte offset into the handler table:
     * battleObject_enterState4_8027618, t4_waitThenFadeScreen, objectWaitFramesThenSetStateC,
     * customScreen_rotateSelectedChipsAndExit_8027672, battle_runFirstTutorialChatboxStep. */
    u32 stateOffset = self->StateHandled;
    u32 handler = off_8027604[stateOffset / sizeof(*off_8027604)];

    call_state_handler(stateOffset, handler);
    call_battleObject_chipSelectAnimTick_8029C08_battleObjectStep((uintptr_t)self);
}

/* battleObjectStep(r5 = battle object) */
Next battleObjectStep(void) {
    battle_object_step(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_enterState4_8027618 ── */
/* Put the battle state into phase 4 and clear the chip use frame counter.
 * Returns the new phase, which callers see in the result register. */
static u32 enter_state_4(BattleState *state) {
    const u16 new_phase = 4; /* state ID: no existing name */

    state->ChipUseFrameCounter = 0;
    state->StatePhaseAndInitFlag = new_phase;
    return new_phase;
}

/* battleObject_enterState4_8027618(r5 = battle state) -> r0, nz */
Next battleObject_enterState4_8027618(void) {
    R0 = enter_state_4(G(BattleState, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── t4_waitThenFadeScreen ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r5; } call_SetScreenFade_result_t4_waitThenFadeScreen;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_t4_waitThenFadeScreen call_SetScreenFade_t4_waitThenFadeScreen(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_t4_waitThenFadeScreen){ R3, R5 };
}

typedef struct { u32 r2; } call_cameraSetShake_result;
/* register form: generated wrapper: cameraSetShake has no typed C interface yet */
static inline call_cameraSetShake_result call_cameraSetShake(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(cameraSetShake);
    return (call_cameraSetShake_result){ R2 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_t4_waitThenFadeScreen;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_t4_waitThenFadeScreen call_PlaySoundEffect_t4_waitThenFadeScreen(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_t4_waitThenFadeScreen){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    FADE_WAIT_FRAMES   = 0x10,
    FADE_MODE          = 0x64,
    FADE_SPEED_t4_waitThenFadeScreen         = 8,
    SHAKE_INTENSITY    = 1,
    SHAKE_FRAMES       = 0x28,
    SOUND_FADE_FIRST   = 0x94 + 0xFF,
    SOUND_FADE_SECOND  = 0xBC,
    NEXT_STATE         = 8,

    OFS_STATE          = 0x02,
    OFS_WAIT_TIMER     = 0x40
};

typedef struct {
    u32 r0;           /* timer while waiting, else the new state */
    u32 nz_value;     /* result that sets N and Z */
    u32 cmp_a, cmp_b; /* a compare that yields the final C and V */
} WaitFadeResult;

/* Operands of a compare (a - b) that produces the given carry and overflow. */
static void compare_operands_for_cv(bool carry, bool overflow, u32 *a, u32 *b) {
    if (overflow) {
        *a = carry ? 0x80000000u : 0x7FFFFFFFu;
        *b = carry ? 1u : 0xFFFFFFFFu;
    } else {
        *a = carry ? 1u : 0u;
        *b = carry ? 0u : 1u;
    }
}

/* Wait 16 frames, then start the screen fade with a camera shake and two
 * sound effects, and move the object on to its next state. */
static WaitFadeResult wait_then_fade_screen(Rec_wait_then_fade_screen_obj *obj) {
    WaitFadeResult result;
    u32 timer = obj->unk_40 + 1;

    obj->unk_40 = timer;
    if ((s32)timer < FADE_WAIT_FRAMES) {
        result.r0 = timer;
        result.nz_value = timer - FADE_WAIT_FRAMES;
        result.cmp_a = timer;
        result.cmp_b = FADE_WAIT_FRAMES;
        return result;
    }

    obj->unk_40 = 0;
    call_SetScreenFade_t4_waitThenFadeScreen(FADE_MODE, FADE_SPEED_t4_waitThenFadeScreen);

    /* r2 is handed on from each call to the next sound effect */
    u32 r2 = call_cameraSetShake(SHAKE_INTENSITY, SHAKE_FRAMES).r2;
    r2 = call_PlaySoundEffect_t4_waitThenFadeScreen(SOUND_FADE_FIRST, r2).r2;
    call_PlaySoundEffect_result_t4_waitThenFadeScreen sound = call_PlaySoundEffect_t4_waitThenFadeScreen(SOUND_FADE_SECOND, r2);

    obj->unk_02 = NEXT_STATE;

    result.r0 = NEXT_STATE;
    result.nz_value = NEXT_STATE;
    /* C and V are still those left by the last sound effect */
    compare_operands_for_cv(sound.c, sound.v, &result.cmp_a, &result.cmp_b);
    return result;
}

/* t4_waitThenFadeScreen(r5 = object) -> r0, flags */
Next t4_waitThenFadeScreen(void) {
    WaitFadeResult result = wait_then_fade_screen(G(Rec_wait_then_fade_screen_obj, R5));
    R0 = result.r0;
    SET_FLAGS_CMP(result.cmp_a, result.cmp_b);
    SET_FLAGS_NZ(result.nz_value);
    RETURN_TO_CALLER();
}

/* ── objectWaitFramesThenSetStateC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; } call_IsScreenFadeActive_result_objectWaitFramesThenSetStateC;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_objectWaitFramesThenSetStateC call_IsScreenFadeActive_objectWaitFramesThenSetStateC(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_objectWaitFramesThenSetStateC){ R0, R1, R3 };
}

#define WAIT_TIMER_OFFSET   0x40    /* u32 frame counter in the object */
#define OBJECT_STATE_OFFSET 0x2     /* halfword written when the wait is over */

enum {
    WAIT_FRAMES     = 0x32,
    STATE_AFTER_WAIT = 0xC
};

/* Final r0, plus the values that determine the condition flags on return. */
typedef struct {
    u32 r0;
    u32 cmp_lhs, cmp_rhs;   /* last comparison made (sets C and V) */
    u32 nz_value;           /* last value that set N and Z */
} WaitResult;

/* Count one frame on the object. Once at least WAIT_FRAMES have passed and no
 * screen fade is running, move the object to state 0xC. */
static WaitResult wait_frames_then_set_state_c(S20364C0 *object) {
    u32 frames = object->StepTimer + 1;
    object->StepTimer = frames;

    if ((s32)frames < WAIT_FRAMES)
        return (WaitResult){ frames, frames, WAIT_FRAMES, frames - WAIT_FRAMES };

    u32 fading = call_IsScreenFadeActive_objectWaitFramesThenSetStateC().r0;
    if (fading != 0)
        return (WaitResult){ fading, fading, 0, fading };

    object->StateHandledAndCustMenuStep = STATE_AFTER_WAIT;
    /* C and V still come from the "fade finished" comparison of 0 with 0 */
    return (WaitResult){ STATE_AFTER_WAIT, 0, 0, STATE_AFTER_WAIT };
}

/* objectWaitFramesThenSetStateC(r5 = object) -> r0, flags */
Next objectWaitFramesThenSetStateC(void) {
    WaitResult result = wait_frames_then_set_state_c(G(S20364C0, R5));
    R0 = result.r0;
    SET_FLAGS_CMP(result.cmp_lhs, result.cmp_rhs);
    SET_FLAGS_NZ(result.nz_value);
    RETURN_TO_CALLER();
}

/* ── customScreen_rotateSelectedChipsAndExit_8027672 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r5, r7; } call_e_loadHudBattleFormByte_result_sub_8027672;
/* register form: generated wrapper: e_loadHudBattleFormByte has no typed C interface yet */
static inline call_e_loadHudBattleFormByte_result_sub_8027672 call_e_loadHudBattleFormByte_sub_8027672(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_loadHudBattleFormByte);
    return (call_e_loadHudBattleFormByte_result_sub_8027672){ R5, R7 };
}

typedef struct { Rec_load_selected_chip_icon_chipLoc *r0; } call_getLocOfActiveChips_8027E1C_result_sub_8027672;
/* register form: generated wrapper: getLocOfActiveChips_8027E1C has no typed C interface yet */
static inline call_getLocOfActiveChips_8027E1C_result_sub_8027672 call_getLocOfActiveChips_8027E1C_sub_8027672(u32 r0) {
    R0 = r0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return (call_getLocOfActiveChips_8027E1C_result_sub_8027672){ G(Rec_load_selected_chip_icon_chipLoc, R0) };
}

typedef struct { u32 r4, r5, r6, r7; } call_sprite_CopyObjTilesToVramSlot_80281D4_result_sub_8027672;
/* register form: generated wrapper: sprite_CopyObjTilesToVramSlot_80281D4 has no typed C interface yet */
static inline call_sprite_CopyObjTilesToVramSlot_80281D4_result_sub_8027672 call_sprite_CopyObjTilesToVramSlot_80281D4_sub_8027672(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_CopyObjTilesToVramSlot_80281D4);
    return (call_sprite_CopyObjTilesToVramSlot_80281D4_result_sub_8027672){ R4, R5, R6, R7 };
}

S20364C0 *customScreen_exitSequence(S20364C0 *selectedSlot);
/* generated wrapper: customScreen_ExitSequence_8028E32 calls its typed function customScreen_exitSequence directly (C values, no guest registers) */
static inline void call_customScreen_ExitSequence_8028E32_sub_8027672(S20364C0 *selectedSlot) {
    customScreen_exitSequence(selectedSlot);
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_SetScreenFade_result_sub_8027672;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_8027672 call_SetScreenFade_sub_8027672(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_8027672){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Offsets in the custom screen struct (r5) */
#define CUSTOM_SCREEN_STATE_sub_8027672          2
#define CUSTOM_SCREEN_NUM_SELECTED   8
#define CUSTOM_SCREEN_SELECTED_LIST  0x48

/* Copy the icon of one selected chip into the VRAM slot for its list position. */
static void load_selected_chip_icon(u32 selection, u32 slot) {
    Rec_load_selected_chip_icon_chipLoc *chipLoc = call_getLocOfActiveChips_8027E1C_sub_8027672(selection).r0;
    u32 iconId = LD16(chipLoc->unk_08) & 0x1FF;

    call_sprite_CopyObjTilesToVramSlot_80281D4_sub_8027672(iconId, slot);
}

/* Move the last selected chip to the front of the selection list (the others
 * shift back by one), redraw their icons, then leave the custom screen with a
 * screen fade. Returns the new custom screen state. */
static u32 rotate_selected_chips_and_exit(S20364C0 *customScreen) {
    call_e_loadHudBattleFormByte_sub_8027672(0);

    u8 *list = &customScreen->Unk_48;
    u32 index = customScreen->NumChipsSelected - 1;
    u32 lastSelection = list[index];

    while (index != 0) {
        u32 selection = LD8((u32)(uintptr_t)list + index - 1);
        list[index] = selection;
        load_selected_chip_icon(selection, index);
        index--;
    }

    *list = lastSelection;
    load_selected_chip_icon(lastSelection, 0);

    call_customScreen_ExitSequence_8028E32_sub_8027672(customScreen);
    call_SetScreenFade_sub_8027672(0x60, 8);

    u32 nextState = 0x10;
    customScreen->StateHandledAndCustMenuStep = nextState;
    return nextState;
}

/* customScreen_rotateSelectedChipsAndExit_8027672(r5 = custom screen) -> r0 = new state; c and v are left by SetScreenFade */
Next customScreen_rotateSelectedChipsAndExit_8027672(void) {
    R0 = rotate_selected_chips_and_exit(G(S20364C0, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_runFirstTutorialChatboxStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; } call_IsScreenFadeActive_result_battle_runFirstTutorialChatboxStep;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_battle_runFirstTutorialChatboxStep call_IsScreenFadeActive_battle_runFirstTutorialChatboxStep(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_battle_runFirstTutorialChatboxStep){ R0, R1, R3 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_chatbox_runScript_result_battle_runFirstTutorialChatboxStep;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_battle_runFirstTutorialChatboxStep call_chatbox_runScript_battle_runFirstTutorialChatboxStep(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_battle_runFirstTutorialChatboxStep){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fields of the battle step state that r5 points to */
#define TUTORIAL_STATE_PHASE        0x1   /* u8: current battle phase */
#define TUTORIAL_STATE_PHASE_STEP   0x2   /* u16: progress within that phase */
#define TUTORIAL_STATE_TUTORIAL_ID  0xC   /* u8: which first-battle tutorial this is */
#define TUTORIAL_STATE_CHAT_STATE   0xD   /* u8 */

#define TUTORIAL_ID_WITH_CHAT   3
#define TUTORIAL_SCRIPT_INDEX   0xA

/* What the step leaves in r0, r2 and the flags */
typedef struct {
    u32 r0;
    u32 r2;
    u32 signZeroValue;       /* value the N and Z flags describe */
    u32 cmpLhs, cmpRhs;      /* a comparison that yields the final C and V flags */
} TutorialStepResult;

/* Pick comparison operands that produce the given carry and overflow flags,
 * so that the flags left by the chatbox script can be handed back to the caller. */
static void operands_for_carry_overflow(bool carry, bool overflow, u32 *lhs, u32 *rhs) {
    if (overflow) {
        *lhs = carry ? 0x80000000u : 0x7FFFFFFFu;
        *rhs = carry ? 1u : 0xFFFFFFFFu;
    } else {
        *lhs = 0;
        *rhs = carry ? 0 : 1;
    }
}

/* Once the screen fade is over, move on to the next phase. For the tutorial that
 * has a chat, also start its text script and go to the chatbox phase instead. */
static TutorialStepResult run_first_tutorial_chatbox_step(S20364C0 *state, u32 entryR2) {
    TutorialStepResult result;

    u32 fadeActive = call_IsScreenFadeActive_battle_runFirstTutorialChatboxStep().r0;
    if (fadeActive != 0) {
        result.r0 = fadeActive;
        result.r2 = entryR2;
        result.cmpLhs = fadeActive;
        result.cmpRhs = 0;
        result.signZeroValue = fadeActive;
        return result;
    }

    state->JumpOffset01 = 4;
    state->StateHandledAndCustMenuStep = 0;

    u32 tutorialId = state->FirstBattleTutorialStep;
    if (tutorialId != TUTORIAL_ID_WITH_CHAT) {
        result.r0 = 0;
        result.r2 = tutorialId;
        result.cmpLhs = tutorialId;
        result.cmpRhs = TUTORIAL_ID_WITH_CHAT;
        result.signZeroValue = tutorialId - TUTORIAL_ID_WITH_CHAT;
        return result;
    }

    u32 archive = TextScriptFirstBattleTutorials[tutorialId];
    call_chatbox_runScript_result_battle_runFirstTutorialChatboxStep script = call_chatbox_runScript_battle_runFirstTutorialChatboxStep(archive, TUTORIAL_SCRIPT_INDEX);

    state->Unk_0d = 4;
    state->JumpOffset01 = 0x34;
    state->StateHandledAndCustMenuStep = 0;

    result.r0 = 0;
    result.r2 = script.r2;
    result.signZeroValue = 0;
    operands_for_carry_overflow(script.c, script.v, &result.cmpLhs, &result.cmpRhs);
    return result;
}

/* battle_runFirstTutorialChatboxStep(r5 = battle step state) */
Next battle_runFirstTutorialChatboxStep(void) {
    TutorialStepResult result = run_first_tutorial_chatbox_step(G(S20364C0, R5), R2);
    R0 = result.r0;
    R2 = result.r2;
    SET_FLAGS_CMP(result.cmpLhs, result.cmpRhs);
    SET_FLAGS_NZ(result.signZeroValue);
    RETURN_TO_CALLER();
}

/* ── battleObject_chipSelectAnimTick_802770C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scratch0, scratch1, pulseValueA, pulseValueB, pulseValueC, objectAddr, pulseValueD, scratch7; bool z, n, c, v; } call_battleObject_chipSelectAnimTick_8029C08_result;
/* register form: generated wrapper: battleObject_chipSelectAnimTick_8029C08 has no typed C interface yet */
static inline call_battleObject_chipSelectAnimTick_8029C08_result call_battleObject_chipSelectAnimTick_8029C08(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_chipSelectAnimTick_8029C08);
    return (call_battleObject_chipSelectAnimTick_8029C08_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleObject_chipSelectAnimTick_802770C -- one tick of the chip-select
 * animation for a battle object.
 *
 * The object's current animation step lives in the StateHandled byte.  That
 * byte is a byte offset into the handler table at off_8027724, and the tick
 * starts by calling the selected handler through it, passing the step and the
 * handler address.  After the handler returns, the shared pulse animation
 * tick runs on the (possibly updated) object pointer.
 *
 * The state handler's outputs in the high registers stay in the guest
 * register file and never pass through C; the final low-register results come
 * from the pulse animation tick and are returned to the adapter explicitly.
 */

struct ChipSelectTickResult {
    u32 pulseValueA;
    u32 pulseValueB;
    u32 pulseValueC;
    u32 objectAddr;
    u32 pulseValueD;
};

/* register form: the step handler is reached through a jump-table address
 * (the table has no struct, so it is read here), called with the step as
 * its first argument and its own address still in the second argument
 * register.  The handler's updated object pointer has to be read back out of
 * the guest register file after the call.  Its other results are left in the
 * guest registers on purpose: the high registers must survive into this
 * function's callers, and the toolkit register is consumed directly from
 * there by the pulse tick wrapper. */
static u32 run_chip_select_state_handler(u32 step) {
    u32 handler = LD32(A_off_8027724 + step); /* no struct: step handler jump table */
    R0 = step;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    return R5;
}

static struct ChipSelectTickResult chip_select_anim_tick(S20364C0 *self) {
    u32 step = self->StateHandled;

    /* the handler may update the object; its new address stays a plain number */
    u32 updatedObjectAddr = run_chip_select_state_handler(step);

    call_battleObject_chipSelectAnimTick_8029C08_result tick =
        call_battleObject_chipSelectAnimTick_8029C08(updatedObjectAddr);

    struct ChipSelectTickResult out;
    out.pulseValueA = tick.pulseValueA;
    out.pulseValueB = tick.pulseValueB;
    out.pulseValueC = tick.pulseValueC;
    out.objectAddr = tick.objectAddr;
    out.pulseValueD = tick.pulseValueD;
    return out;
}

/* battleObject_chipSelectAnimTick_802770C(r5 = self, r10) -> r2 r3 r4 r5 r6
 * (r8-r12 pass through from the state handler) */
Next battleObject_chipSelectAnimTick_802770C(void) {
    struct ChipSelectTickResult out = chip_select_anim_tick(G(S20364C0, R5));
    R2 = out.pulseValueA;
    R3 = out.pulseValueB;
    R4 = out.pulseValueC;
    R5 = out.objectAddr;
    R6 = out.pulseValueD;
    RETURN_TO_CALLER();
}

/* ── object_setStatePhase4_8027738 ── */
enum { OBJECT_STATE_PHASE_4 = 4 };

static void init_object_state(BattleObject *object) {
    const u16 phase = OBJECT_STATE_PHASE_4;

    object->XVelocity = 0;
    object->DirectionFlip = 1;
    object->ContactState = 1;
    /* The phase occupies two bytes starting at the Type alias. */
    __builtin_memcpy(&object->Type, &phase, sizeof(phase));
}

Next object_setStatePhase4_8027738(void) {
    init_object_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── startFadeShakeTransition_802774C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 fade_out_a, fade_out_b; } call_SetScreenFade_result_sub_802774C;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_802774C call_SetScreenFade_sub_802774C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_802774C){ R3, R5 };
}

u32 camera_set_shake(u32 shake_index, u32 shake_frames);
/* generated wrapper: cameraSetShake calls its typed function camera_set_shake directly (C values, no guest registers) */
static inline u32 call_sub_80302B6(u32 shake_index, u32 shake_frames) {
    return camera_set_shake(shake_index, shake_frames);
}

typedef struct { u32 sound_out_a, sound_chain, sound_out_b, sound_out_c, sound_out_d, sound_out_e, sound_out_f, sound_out_g; bool c, v; } call_PlaySoundEffect_result_sub_802774C;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_802774C call_PlaySoundEffect_sub_802774C(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_802774C){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    TRANSITION_FADE_ID = 100,
    FADE_SPEED = 8,
    CAMERA_SHAKE_PATTERN = 1,
    CAMERA_SHAKE_FRAMES = 40,
    SOUND_TRANSITION_START = 0x193,
    SOUND_TRANSITION_END = 0xBC,
    TRANSITION_STATE_FADING = 8
};

/* Open a scripted transition: clear the frame counter, set up a screen fade,
 * start a camera shake, play three sound effects, then advance the object to
 * state 8. Returns the value the last sound call leaves for the caller. */
static u32 start_screen_fade_transition(BattleState *state) {
    state->ChipUseFrameCounter = 0;

    call_SetScreenFade_sub_802774C(TRANSITION_FADE_ID, FADE_SPEED);

    u32 chain = call_sub_80302B6(CAMERA_SHAKE_PATTERN, CAMERA_SHAKE_FRAMES);
    chain = call_PlaySoundEffect_sub_802774C(SOUND_TRANSITION_START, chain).sound_chain;
    chain = call_PlaySoundEffect_sub_802774C(SOUND_MENU_SELECT, chain).sound_chain;
    chain = call_PlaySoundEffect_sub_802774C(SOUND_TRANSITION_END, chain).sound_chain;

    state->StatePhaseAndInitFlag = TRANSITION_STATE_FADING;
    return chain;
}

/* startFadeShakeTransition_802774C(r5 = state object, r10 = toolkit)
 * -> r2 result of the last sound call; r3 r4 r5 r6 r10 as the callees left them. */
Next startFadeShakeTransition_802774C(void) {
    R2 = start_screen_fade_transition(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── object_tickFadeHoldThenSetState12_802777C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; } call_IsScreenFadeActive_result;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result call_IsScreenFadeActive(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result){ R0, R1, R3 };
}

/* Advance the fade-hold counter stored at [obj+0x40].  Once it has counted up
 * to 50 and no screen fade is currently running, write 0xC into the halfword
 * state field at [obj+2].  While the counter is still below 50, or while a
 * fade is active, nothing else happens this tick.
 *
 * r3 is untouched by this code itself; on the path that calls
 * IsScreenFadeActive it is simply whatever that callee leaves behind, so the
 * wrapper call takes care of it and nothing is passed through here. */
static void tick_fade_hold_counter(S20364C0 *obj) {
    u32 count = obj->StepTimer + 1;
    obj->StepTimer = count;

    if ((s32)count >= 0x32 && call_IsScreenFadeActive().r0 == 0)
        obj->StateHandledAndCustMenuStep = 0xC;
}

/* object_tickFadeHoldThenSetState12_802777C(r5 = object work area) */
Next object_tickFadeHoldThenSetState12_802777C(void) {
    tick_fade_hold_counter(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_customScreenExitRotateChips_8027796 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5, r6; } call_battle_getActorEmotion_802A564_result_sub_8027796;
/* register form: generated wrapper: battle_getActorEmotion_802A564 has no typed C interface yet */
static inline call_battle_getActorEmotion_802A564_result_sub_8027796 call_battle_getActorEmotion_802A564_sub_8027796(S20364C0 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_getActorEmotion_802A564);
    return (call_battle_getActorEmotion_802A564_result_sub_8027796){ R0, R2, R3, R4, R5, R6 };
}

typedef struct { u32 r5, r7; } call_e_loadHudBattleFormByte_result;
/* register form: generated wrapper: e_loadHudBattleFormByte has no typed C interface yet */
static inline call_e_loadHudBattleFormByte_result call_e_loadHudBattleFormByte(u32 r0) {
    R0 = r0;
    GUEST_CALL(e_loadHudBattleFormByte);
    return (call_e_loadHudBattleFormByte_result){ R5, R7 };
}

typedef struct { Rec_custom_screen_exit_chip *r0; } call_getLocOfActiveChips_8027E1C_result_sub_8027796;
/* register form: generated wrapper: getLocOfActiveChips_8027E1C has no typed C interface yet */
static inline call_getLocOfActiveChips_8027E1C_result_sub_8027796 call_getLocOfActiveChips_8027E1C_sub_8027796(u32 r0) {
    R0 = r0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return (call_getLocOfActiveChips_8027E1C_result_sub_8027796){ G(Rec_custom_screen_exit_chip, R0) };
}

typedef struct { u32 r4, r5, r6, r7; } call_sprite_CopyObjTilesToVramSlot_80281D4_result;
/* register form: generated wrapper: sprite_CopyObjTilesToVramSlot_80281D4 has no typed C interface yet */
static inline call_sprite_CopyObjTilesToVramSlot_80281D4_result call_sprite_CopyObjTilesToVramSlot_80281D4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_CopyObjTilesToVramSlot_80281D4);
    return (call_sprite_CopyObjTilesToVramSlot_80281D4_result){ R4, R5, R6, R7 };
}

u32 get_fixed_result(void);
/* generated wrapper: sub_802A034 calls its typed function get_fixed_result directly (C values, no guest registers) */
static inline u32 call_sub_802A034(void) {
    return get_fixed_result();
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_customScreen_ExitSequence_8028E32_result;
/* register form: generated wrapper: customScreen_ExitSequence_8028E32 has no typed C interface yet */
static inline call_customScreen_ExitSequence_8028E32_result call_customScreen_ExitSequence_8028E32(S20364C0 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(customScreen_ExitSequence_8028E32);
    return (call_customScreen_ExitSequence_8028E32_result){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_SetScreenFade_result_sub_8027796;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_8027796 call_SetScreenFade_sub_8027796(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_8027796){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Exit sequence for the chip custom screen: rotate the chip-id list, release
 * the freed chip's sprite tiles, mark the new slot as taken and start leaving
 * the screen.
 *
 * The original pushes r4/r6 and pops them at the end, so their entry values
 * must be handed back unchanged; the adapter therefore passes them through.
 * Every other output register (r2, r3, r5, r8-r12) is left behind by the
 * callees themselves, so nothing needs to be computed for them here. */
struct ExitRegs { u32 r4; u32 r6; };

static struct ExitRegs custom_screen_exit(S20364C0 *battleObj, u32 r4in, u32 r6in) {
    /* Pick the HUD form byte: 0xC when the actor's emotion is 1, else 0. */
    u32 form = 0;
    if (call_battle_getActorEmotion_802A564_sub_8027796(battleObj).r0 == 1)
        form = 0xC;
    call_e_loadHudBattleFormByte(form);

    /* Rotate the chip-id list at battleObj+0x48 down one slot; its length
     * lives at [battleObj+8]. The byte falling off the end is kept aside and
     * written into the slot that opens up at the front. */
    u32 count = battleObj->NumChipsSelected - 1;
    u32 slot = (uintptr_t)battleObj + 0x48 + count;
    u32 overflow = LD8(slot);

    while (count != 0) {
        slot--;
        u32 chipId = LD8(slot);
        ST8(slot + 1, chipId);

        /* Re-upload this chip's sprite tiles into its VRAM slot; the tile
         * number is the low 9 bits of the chip header halfword. */
        Rec_custom_screen_exit_chip *chip = call_getLocOfActiveChips_8027E1C_sub_8027796(chipId).r0;
        u32 tileNum = (LD16(chip->unk_08) << 23) >> 23;
        call_sprite_CopyObjTilesToVramSlot_80281D4(tileNum, count);
        count--;
    }

    /* The vacated first slot receives the byte pushed off the end. */
    battleObj->Unk_48 = overflow;

    /* Free slot 0's sprite, then mark chip slot 0xB as taken (state 2). */
    u32 sprite = call_sub_802A034();
    call_sprite_CopyObjTilesToVramSlot_80281D4(sprite, 0);

    Rec_custom_screen_exit_chip *slotB = call_getLocOfActiveChips_8027E1C_sub_8027796(0xB).r0;
    slotB->unk_07 = 2;

    /* Run the custom-screen exit sequence and start the fade-out. */
    call_customScreen_ExitSequence_8028E32(battleObj);
    call_SetScreenFade_sub_8027796(0x60, 8);

    /* HUD state 0x10 = currently leaving the custom screen. */
    battleObj->StateHandledAndCustMenuStep = 0x10;

    struct ExitRegs kept = { r4in, r6in };
    return kept;
}

/* battle_customScreenExitRotateChips_8027796(r5 = battle object, r10 = ...) -> r2 r3 r4 r5 r6 r8 r9 r10 r11 r12 */
Next battle_customScreenExitRotateChips_8027796(void) {
    struct ExitRegs kept = custom_screen_exit(G(S20364C0, R5), R4, R6);
    R4 = kept.r4;
    R6 = kept.r6;
    RETURN_TO_CALLER();
}

/* ── battle_advanceScriptStateOnFadeDone ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; } call_IsScreenFadeActive_result_battle_advanceScriptStateOnFadeDone;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_battle_advanceScriptStateOnFadeDone call_IsScreenFadeActive_battle_advanceScriptStateOnFadeDone(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_battle_advanceScriptStateOnFadeDone){ R0, R1, R3 };
}

/* battle_advanceScriptStateOnFadeDone: 08027806-08027834 THUMB, bn6f asm03_0.s:2935
 *   inputs:  r5 (battle object), r2 (passed in; left unchanged while the screen is still fading)
 *   outputs: r2 (the object's phase byte, as loaded)
 *   clobbers: nz c v r0 r1 lr
 *   preserved: -
 *
 * Waits for the screen fade to finish, then advances the object's script state.
 * If the object was in phase 3 (waiting for the fade), it moves on to the next phase.
 */

/* Byte/halfword offsets inside the battle object */
#define OBJ_STATE      0x01   /* u8:  script state */
#define OBJ_TIMER      0x02   /* u16: script timer */
#define OBJ_PHASE      0x0C   /* u8:  phase; 3 = waiting for the fade to finish */
#define OBJ_SUBPHASE   0x0D   /* u8:  sub-phase set when the phase advances */

#define STATE_AFTER_FADE    0x04
#define STATE_TUTORIAL_TEXT 0x2C

/* Returns the phase byte as loaded (the original keeps it in r2 even after changing it).
 * While the fade is still running, returns r2_in unchanged. */
static u32 advance_script_state_on_fade_done(S20364C0 *obj, u32 r2_in) {
    if (call_IsScreenFadeActive_battle_advanceScriptStateOnFadeDone().r0 != 0)
        return r2_in;                              /* still fading: nothing changes */

    obj->JumpOffset01 = STATE_AFTER_FADE;
    obj->StateHandledAndCustMenuStep = 0;

    u8 phase = obj->FirstBattleTutorialStep;
    if (phase == 3) {
        obj->FirstBattleTutorialStep = 4;
        obj->Unk_0d = 4;
        obj->JumpOffset01 = STATE_TUTORIAL_TEXT;
        obj->StateHandledAndCustMenuStep = 0;
    }
    return phase;
}

/* battle_advanceScriptStateOnFadeDone(r5 = battle object, r2 = phase) -> r2 */
Next battle_advanceScriptStateOnFadeDone(void) {
    R2 = advance_script_state_on_fade_done(G(S20364C0, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_customScreen_playOpenAnimStep_8027834 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_sub_8027834;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_8027834 call_PlaySoundEffect_sub_8027834(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_8027834){ R2, R3, R4, R5, R6, R7, R10 };
}

/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline void call_CopyByEightWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
}

typedef struct { u32 r2, r6; } call_sub_8027CCC_result_sub_8027834;
/* register form: generated wrapper: tilemap_stampTileIndexRect_8027CCC has no typed C interface yet */
static inline call_sub_8027CCC_result_sub_8027834 call_sub_8027CCC_sub_8027834(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(tilemap_stampTileIndexRect_8027CCC);
    return (call_sub_8027CCC_result_sub_8027834){ R2, R6 };
}

typedef struct { u32 r2, r3, r6, r7; } call_CopyBackgroundTiles_result_sub_8027834;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_sub_8027834 call_CopyBackgroundTiles_sub_8027834(u32 r0, u32 r1, u32 r2, u16 *r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = (u32)(uintptr_t)r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_sub_8027834){ R2, R3, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r8, r9, r10, r11, r12; } call_sub_802794A_result;
/* register form: generated wrapper: battle_customScreen_refreshSlotStrip_802794A has no typed C interface yet */
static inline call_sub_802794A_result call_sub_802794A(u32 r2, S20364C0 *r5) {
    R2 = r2;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_customScreen_refreshSlotStrip_802794A);
    return (call_sub_802794A_result){ R2, R3, R4, R5, R6, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r8, r9, r10, r11, r12; } call_battle_customScreen_clearSelection_80279C8_result_sub_8027834;
/* register form: generated wrapper: battle_customScreen_clearSelection_80279C8 has no typed C interface yet */
static inline call_battle_customScreen_clearSelection_80279C8_result_sub_8027834 call_battle_customScreen_clearSelection_80279C8_sub_8027834(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_customScreen_clearSelection_80279C8);
    return (call_battle_customScreen_clearSelection_80279C8_result_sub_8027834){ R2, R3, R4, R5, R6, R8, R9, R10, R11, R12 };
}

/* Fields of the custom screen object (r5) used by this animation */
#define CS_STATE        0x01
#define CS_SUBSTATE     0x02
#define CS_FRAME_INDEX  0x18   /* picks the final picture (1-based) */
#define CS_TIMER        0x40
#define CS_ANIM_STEP    0x44

#define ANIM_LAST_TICK       0x14
#define ANIM_TICKS_PER_STEP  3
#define ANIM_INTRO_STEPS     3
#define ANIM_NEXT_STATE      0x54
#define ANIM_TILEMAP_SIZE    0x258
#define ANIM_FIRST_TILE      0xE1
#define BIOS_DIV             6

/* BIOS Div: returns the remainder (r1); the call also leaves its r3 result behind. */
static u32 bios_div_remainder(u32 numerator, u32 denominator) { /* register form: a BIOS call (svc BIOS_DIV) (noted by the tool) */
    R0 = numerator;
    R1 = denominator;
    swi_call(BIOS_DIV);
    return R1;
}

/* Build the tilemap picture in the work buffer, stamp the extra tile blocks on it
 * and copy it to background block 3. Returns the r2 left by the final copy. */
/* register form: the original saves r4-r6 around these calls (push/pop). The call
 * wrappers overwrite them, and the callee run afterwards hands them on to our caller. */
static u32 draw_anim_picture(u32 picture) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;

    call_CopyByEightWords(picture, A_unk_2035000, ANIM_TILEMAP_SIZE);

    /* 6-byte records {x, y, width, height, palette, arg}, ended by 0xFF.
     * The tile number carries on from one block to the next. */
    u32 tile = ANIM_FIRST_TILE;
    u32 block = A_byte_8027B4A;
    do {
        u32 attributes = (LD8(block + 4) << 12) | (tile & 0xFFF);
        tile = call_sub_8027CCC_sub_8027834(LD8(block), LD8(block + 1), attributes,
                                LD8(block + 2), LD8(block + 3), LD8(block + 5)).r2;
        block += 6;
    } while (LD8(block) != 0xFF);

    u32 result_r2 = call_CopyBackgroundTiles_sub_8027834(0, 0, 3, unk_2035000, 0xF, 0x14).r2;

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    return result_r2;
}

/* One tick of the custom screen's opening animation: every third tick draw the
 * next picture; after the last one (or after 20 ticks) move to the next state. */
static void update_custom_screen_anim(S20364C0 *self, u32 r2) {
    if (self->StateHandled == 0) {
        self->StepTimer2 = 0;
        self->StepTimer = 0;
        self->StateHandled = 1;
        r2 = call_PlaySoundEffect_sub_8027834(SOUND_SELECT_7A, r2).r2;
    }

    u32 timer = self->StepTimer + 1;
    self->StepTimer = timer;

    if ((s32)timer <= ANIM_LAST_TICK) {
        if (bios_div_remainder(timer, ANIM_TICKS_PER_STEP) != 0) {
            call_battle_customScreen_clearSelection_80279C8_sub_8027834((uintptr_t)self);
            return;
        }

        /* Table: three intro pictures, then one per frame index */
        u32 step = self->StepTimer2;
        u32 table_offset;
        if ((s32)step < ANIM_INTRO_STEPS)
            table_offset = step << 2;
        else
            table_offset = ((self->BattleInitFlag - 1) << 2) + ANIM_INTRO_STEPS * 4;
        r2 = draw_anim_picture(off_80278E0[table_offset / sizeof(*off_80278E0)]);

        if ((s32)self->StepTimer2 < ANIM_INTRO_STEPS) {
            self->StepTimer2 = self->StepTimer2 + 1;
            call_battle_customScreen_clearSelection_80279C8_sub_8027834((uintptr_t)self);
            return;
        }
    }

    /* Animation finished */
    self->JumpOffset01 = ANIM_NEXT_STATE;
    self->StateHandledAndCustMenuStep = 0;
    call_sub_802794A(r2, self);
}

/* battle_customScreen_playOpenAnimStep_8027834(r5 = custom screen object); the output registers are left by the callees */
Next battle_customScreen_playOpenAnimStep_8027834(void) {
    update_custom_screen_anim(G(S20364C0, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_customScreenChipUseAnimStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4; S20364C0 *r5; u32 r6, r7, r10; } call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R2, R3, R4, G(S20364C0, R5), R6, R7, R10 };
}

typedef struct { u32 r4, r5, r6; } call_initBackgroundTilemap_result;
/* register form: generated wrapper: initBackgroundTilemap has no typed C interface yet */
static inline call_initBackgroundTilemap_result call_initBackgroundTilemap(void) {
    GUEST_CALL(initBackgroundTilemap);
    return (call_initBackgroundTilemap_result){ R4, R5, R6 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r8, r9, r10, r11, r12; } call_battle_customScreen_clearSelection_80279C8_result;
/* register form: generated wrapper: battle_customScreen_clearSelection_80279C8 has no typed C interface yet */
static inline call_battle_customScreen_clearSelection_80279C8_result call_battle_customScreen_clearSelection_80279C8(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_customScreen_clearSelection_80279C8);
    return (call_battle_customScreen_clearSelection_80279C8_result){ R2, R3, R4, R5, R6, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4; S20364C0 *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_battleObject_runCustomScreenChipPickerEffect_8028476_result;
/* register form: generated wrapper: battleObject_runCustomScreenChipPickerEffect_8028476 has no typed C interface yet */
static inline call_battleObject_runCustomScreenChipPickerEffect_8028476_result call_battleObject_runCustomScreenChipPickerEffect_8028476(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_runCustomScreenChipPickerEffect_8028476);
    return (call_battleObject_runCustomScreenChipPickerEffect_8028476_result){ R2, R3, R4, G(S20364C0, R5), R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_battleObject_chipSelectAnimTick_8029C08_result_battle_customScreenChipUseAnimStep;
/* register form: generated wrapper: battleObject_chipSelectAnimTick_8029C08 has no typed C interface yet */
static inline call_battleObject_chipSelectAnimTick_8029C08_result_battle_customScreenChipUseAnimStep call_battleObject_chipSelectAnimTick_8029C08_battle_customScreenChipUseAnimStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_chipSelectAnimTick_8029C08);
    return (call_battleObject_chipSelectAnimTick_8029C08_result_battle_customScreenChipUseAnimStep){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sub_802899C_result_battle_customScreenChipUseAnimStep;
/* register form: generated wrapper: battleStreamingGfxTransfer_802899C has no typed C interface yet */
static inline call_sub_802899C_result_battle_customScreenChipUseAnimStep call_sub_802899C_battle_customScreenChipUseAnimStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleStreamingGfxTransfer_802899C);
    return (call_sub_802899C_result_battle_customScreenChipUseAnimStep){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Custom-screen chip-use animation, advanced one step per frame.
 * The phase byte at +2 is 0 until the animation starts. The first step resets the
 * frame counter (+0x40, +0x44) and plays the sound. Once the counter passes 5, the
 * screen moves on to the chip picker and sets the phase to 4, then 0. The entry r2
 * is only read by the sound call. */
static void chip_use_anim_step(u32 entry_r2, S20364C0 *obj) {
    if (obj->StateHandled == 0) {
        obj->StepTimer2 = 0;
        obj->StepTimer = 0;
        obj->StateHandled = 1;
        call_PlaySoundEffect_result sound = call_PlaySoundEffect(SOUND_UNK_7D, entry_r2);
        obj = sound.r5;
    }

    u32 frame = obj->StepTimer + 1;
    obj->StepTimer = frame;

    if ((s32)frame > 5) {
        call_initBackgroundTilemap_result tilemap = call_initBackgroundTilemap();
        call_battle_customScreen_clearSelection_80279C8_result sel =
            call_battle_customScreen_clearSelection_80279C8(tilemap.r5);
        call_battleObject_runCustomScreenChipPickerEffect_8028476_result picker =
            call_battleObject_runCustomScreenChipPickerEffect_8028476(sel.r2, sel.r3, sel.r4, sel.r5, sel.r6);
        obj = picker.r5;
        obj->JumpOffset01 = 4;
        obj->StateHandledAndCustMenuStep = 0;
    }

    call_battleObject_chipSelectAnimTick_8029C08_result_battle_customScreenChipUseAnimStep tick =
        call_battleObject_chipSelectAnimTick_8029C08_battle_customScreenChipUseAnimStep((u32)(uintptr_t)obj);
    call_sub_802899C_battle_customScreenChipUseAnimStep(tick.r5);
}

Next battle_customScreenChipUseAnimStep(void) {
    chip_use_anim_step(R2, G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_customScreen_refreshSlotStrip_802794A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { S20364C0 *r5; u32 r6, r10; } call_sub_8028A78_result;
/* register form: generated wrapper: chipSelect_handleInputTick_8028A78 has no typed C interface yet */
static inline call_sub_8028A78_result call_sub_8028A78(u32 r2, u32 r5, u32 r7) {
    R2 = r2;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(chipSelect_handleInputTick_8028A78);
    return (call_sub_8028A78_result){ G(S20364C0, R5), R6, R10 };
}

typedef struct { S20364C0 *r5; u32 r6, r8, r9, r10, r11, r12; } call_battle_customScreen_clearSelection_80279C8_result_sub_802794A;
/* register form: generated wrapper: battle_customScreen_clearSelection_80279C8 has no typed C interface yet */
static inline call_battle_customScreen_clearSelection_80279C8_result_sub_802794A call_battle_customScreen_clearSelection_80279C8_sub_802794A(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_customScreen_clearSelection_80279C8);
    return (call_battle_customScreen_clearSelection_80279C8_result_sub_802794A){ G(S20364C0, R5), R6, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4; S20364C0 *r5; u32 r6; } call_sprite_queueTileGfx_result;
/* register form: generated wrapper: sprite_queueTileGfx has no typed C interface yet */
static inline call_sprite_queueTileGfx_result call_sprite_queueTileGfx(u32 r0) {
    R0 = r0;
    GUEST_CALL(sprite_queueTileGfx);
    return (call_sprite_queueTileGfx_result){ R4, G(S20364C0, R5), R6 };
}

typedef struct { u32 r4; S20364C0 *r5; u32 r6; } call_beastsp_uploadBeastImageAndTiles_result;
/* register form: generated wrapper: beastsp_uploadBeastImageAndTiles has no typed C interface yet */
static inline call_beastsp_uploadBeastImageAndTiles_result call_beastsp_uploadBeastImageAndTiles(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(beastsp_uploadBeastImageAndTiles);
    return (call_beastsp_uploadBeastImageAndTiles_result){ R4, G(S20364C0, R5), R6 };
}

typedef struct { u32 r2, r3, r4; S20364C0 *r5; u32 r6; } call_sprite_pushStrip_80289E4_result;
/* register form: generated wrapper: sprite_pushStrip_80289E4 has no typed C interface yet */
static inline call_sprite_pushStrip_80289E4_result call_sprite_pushStrip_80289E4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_pushStrip_80289E4);
    return (call_sprite_pushStrip_80289E4_result){ R2, R3, R4, G(S20364C0, R5), R6 };
}

/* battle_customScreen_refreshSlotStrip_802794A: battle custom screen sprite strip update.
 * Entry: r2 = entry_r2 (passed to chipSelect_handleInputTick_8028A78 on the later-phase path), r5 = screen object,
 *        r10 = toolkit.
 * Exit:  the output registers are left by the callee wrappers (r2..r6 from sprite_pushStrip,
 *        r8..r12 from clearSelection), so the adapter writes no results, only the restored r7. */

#define OBJ_PHASE_sub_802794A        0x02  /* byte: 0 until the first call, then 1 */
#define OBJ_TIMER_A      0x40  /* word: incremented on every call */
#define OBJ_TIMER_B      0x44  /* word: cleared on the first call */
#define OBJ_SLOT_COUNT   0x18  /* byte: number of sprite slots */
#define OBJ_SEL_INDEX    0x1B  /* byte: slot that is currently selected */
#define SLOT_TILE_TABLE  0x50  /* per-slot tile index (off_80279C0) */
#define SLOT_FLAG_TABLE  0x55  /* per-slot highlight flag (dword_80279C4) */

static void sprite_strip_update(u32 entry_r2, S20364C0 *obj, Toolkit *toolkit) {
    u32 i;
    u32 idx;

    /* First call: reset the timers and move to phase 1.
     * Later calls: poll the joypad through chipSelect_handleInputTick_8028A78 first. */
    if (LD8((u32)(uintptr_t)obj + OBJ_PHASE_sub_802794A) == 0) {
        ST32((u32)(uintptr_t)obj + OBJ_TIMER_B, 0);
        ST32((u32)(uintptr_t)obj + OBJ_TIMER_A, 0);
        ST8((u32)(uintptr_t)obj + OBJ_PHASE_sub_802794A, 1);
    } else {
        u32 joypad = LD32((u32)(uintptr_t)toolkit + oToolkit_JoypadPtr);
        obj = call_sub_8028A78(entry_r2, (u32)(uintptr_t)obj, joypad).r5;
    }

    obj = call_battle_customScreen_clearSelection_80279C8_sub_802794A((u32)(uintptr_t)obj).r5;

    /* Pass 1: queue a tile graphic for the selected slot.
     * The loop counter is the original's r4, which later callees can pass through,
     * so it is mirrored into the guest r4 after every step. */
    i = 0;
    /* register form: the original's loop counter lives in r4, which sprite_pushStrip can
     * pass through; the wrappers only set r4 from callee results, so mirror i into it */
    R4 = i;
    do {
        if (i == LD8((u32)(uintptr_t)obj + OBJ_SEL_INDEX)) {
            u32 highlight = 0;
            call_sprite_queueTileGfx_result queued;
            if (LD8((u32)(uintptr_t)obj + SLOT_FLAG_TABLE + i) != 0)
                highlight = 5;
            queued = call_sprite_queueTileGfx(LD8((u32)(uintptr_t)obj + SLOT_TILE_TABLE + i) + highlight);
            i = queued.r4;
            obj = queued.r5;
        }
        i = i + 1;
        /* register form: same counter mirror as above, after the add r4,#1 step */
        R4 = i;
    } while ((s32)i < (s32)LD8((u32)(uintptr_t)obj + OBJ_SLOT_COUNT));

    /* Pass 2: upload the beast image and tiles for every slot.
     * Slots other than the selected one use mode 2; the selected one uses mode 0. */
    idx = 0;
    do {
        u32 mode = 2;
        u32 tile;
        call_beastsp_uploadBeastImageAndTiles_result uploaded;
        if (idx == LD8((u32)(uintptr_t)obj + OBJ_SEL_INDEX))
            mode = 0;
        tile = LD8((u32)(uintptr_t)obj + SLOT_TILE_TABLE + idx);
        uploaded = call_beastsp_uploadBeastImageAndTiles(idx, tile, mode);
        obj = uploaded.r5;
        idx = idx + 1;
    } while ((s32)idx < (s32)LD8((u32)(uintptr_t)obj + OBJ_SLOT_COUNT));

    /* Push the strip and advance the frame timer on the (possibly moved) object. */
    obj = call_sprite_pushStrip_80289E4((u32)(uintptr_t)obj).r5;
    ST32((u32)(uintptr_t)obj + OBJ_TIMER_A, LD32((u32)(uintptr_t)obj + OBJ_TIMER_A) + 1);
}

Next battle_customScreen_refreshSlotStrip_802794A(void) {
    /* register form: the original saves and restores r7 (push {r7,lr} / pop {r7,pc});
     * the callee wrappers overwrite it, so put the entry value back before returning */
    u32 entry_r7 = R7;
    sprite_strip_update(R2, G(S20364C0, R5), G(Toolkit, R10));
    /* register form: restores the preserved r7 described above */
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_customScreen_clearSelection_80279C8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py)
 * The callees have no typed C interface yet, so they are still reached through
 * these wrappers. A wrapper returns only what its caller uses. Its call leaves
 * the other registers as the callee does. */

ChipSelectTickResult_battleObject_chipSelectAnimTick_8029C08 chip_select_tick_battleObject_chipSelectAnimTick_8029C08(S20364C0 *obj, Toolkit *toolkit);
/* generated wrapper: battleObject_chipSelectAnimTick_8029C08 calls its typed function chip_select_tick_battleObject_chipSelectAnimTick_8029C08 directly (C values, no guest registers) */
static inline void call_battleObject_chipSelectAnimTick_8029C08_battle_customScreen_clearSelection_80279C8(S20364C0 *screen_addr) {
    chip_select_tick_battleObject_chipSelectAnimTick_8029C08(screen_addr, &eToolkit);
}

u32 queue_frame_tiles(S20364C0 *object_ptr, Toolkit *toolkit_ptr);
/* generated wrapper: battleStreamingGfxTransfer_802899C calls its typed function queue_frame_tiles directly (C values, no guest registers) */
static inline void call_sub_802899C_battle_customScreen_clearSelection_80279C8(S20364C0 *screen_addr) {
    queue_frame_tiles(screen_addr, &eToolkit);
}

/* register form: generated wrapper: battle_endingBgUpdate_8029D34 has no typed C interface yet */
static inline void call_battle_endingBgUpdate_8029D34(S20364C0 *screen_addr) {
    R5 = (u32)(uintptr_t)screen_addr;
    GUEST_CALL(battle_endingBgUpdate_8029D34);
}

/* register form: generated wrapper: customScreen_redrawChipSlot_8029CD4 has no typed C interface yet */
static inline void call_customScreen_redrawChipSlot_8029CD4_battle_customScreen_clearSelection_80279C8(u32 slot_index, u32 slot_occupied, u32 tile_upload_mode) {
    R0 = slot_index;
    R1 = slot_occupied;
    R2 = tile_upload_mode;
    GUEST_CALL(customScreen_redrawChipSlot_8029CD4);
}

/* register form: generated wrapper: customScreen_ExitSequence_8028E32 has no typed C interface yet.
 * Returns the screen address the exit sequence leaves in its output register. */
static inline S20364C0 *call_customScreen_ExitSequence_8028E32_battle_customScreen_clearSelection_80279C8(S20364C0 *screen_addr) {
    R5 = (u32)(uintptr_t)screen_addr;
    GUEST_CALL(customScreen_ExitSequence_8028E32);
    return G(S20364C0, R5);
}

#define LAST_SELECTION_SLOT 4  /* selection slots are 0..4 */

/* One frame of clearing the custom screen's chip selection: run the screen's
 * animations, redraw all five selection slots, then run the exit sequence.
 * Returns the value the exit sequence leaves behind. */
static S20364C0 *clear_chip_selection(S20364C0 *screen_addr, S20364C0 *screen) {
    call_battleObject_chipSelectAnimTick_8029C08_battle_customScreen_clearSelection_80279C8(screen_addr);
    call_sub_802899C_battle_customScreen_clearSelection_80279C8(screen_addr);
    call_battle_endingBgUpdate_8029D34(screen_addr);

    for (s32 slot = LAST_SELECTION_SLOT; slot >= 0; slot--) {
        /* slots below the selected count hold a chip */
        u32 slot_occupied = slot < screen->NumChipsSelected;
        call_customScreen_redrawChipSlot_8029CD4_battle_customScreen_clearSelection_80279C8(slot, slot_occupied, 0);
    }

    return call_customScreen_ExitSequence_8028E32_battle_customScreen_clearSelection_80279C8(screen_addr);
}

/* battle_customScreen_clearSelection_80279C8: screen_addr = custom screen state */
Next battle_customScreen_clearSelection_80279C8(void) {
    R5 = (u32)(uintptr_t)clear_chip_selection(G(S20364C0, R5), G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── initBackgroundTilemap ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: CopyByEightWords has no typed C interface yet */
static inline void call_CopyByEightWords_initBackgroundTilemap(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyByEightWords);
}

u32 fill_grid_rect(u32 column, u32 row, u32 firstTile, u32 width, u32 height, u32 columnWise);
/* generated wrapper: tilemap_stampTileIndexRect_8027CCC calls its typed function fill_grid_rect directly (C values, no guest registers) */
static inline u32 call_sub_8027CCC(u32 column, u32 row, u32 firstTile, u32 width, u32 height, u32 columnWise) {
    return fill_grid_rect(column, row, firstTile, width, height, columnWise);
}

typedef struct { u32 r2, r3, r6, r7; } call_CopyBackgroundTiles_result_initBackgroundTilemap;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result_initBackgroundTilemap call_CopyBackgroundTiles_initBackgroundTilemap(u32 r0, u32 r1, u32 r2, u16 *r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = (u32)(uintptr_t)r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result_initBackgroundTilemap){ R2, R3, R6, R7 };
}

/*
 * initBackgroundTilemap: copies the compressed tileset into the working tile buffer,
 * iterates the 6-byte tile-attribute entries (terminator 0xFF) calling tilemap_stampTileIndexRect_8027CCC
 * for each, then renders the full 15×20 tile block 3 into the background.
 *
 * r4/r5/r6 are saved and restored to their entry values (the loop and CopyBackgroundTiles
 * clobber them, but pops bring them back). They are returned unchanged.
 *
 * tilemap_stampTileIndexRect_8027CCC returns a modified r2 (the tile attribute) which feeds the AND mask on
 * the next iteration — this is the critical data-flow the previous attempt missed.
 */

struct InitBgTilemapResult { u32 r4, r5, r6; };

static struct InitBgTilemapResult init_bg_tilemap(u32 r4, u32 r5, u32 r6) {
    /* Copy 0x258 bytes of tile data into the working buffer at unk_2035000 */
    call_CopyByEightWords_initBackgroundTilemap(A_battleCustomScreenTilemap_86E64B4, A_unk_2035000, 0x258);

    /* Process each 6-byte tile-attribute entry until the terminator (0xFF). */
    u32 attr = 0x9B;            /* initial low-12-bit attribute carried between iterations */
    const Rec_byte_8027B2C *entry = byte_8027B2C; /* current entry pointer */

    for (;;) {
        /* Build the 16-bit attribute: low 12 bits from previous call's r2, high 4 from byte[4] */
        u32 lo = attr & 0xFFF;
        u32 hi = (u32)entry->unk_04 << 12;
        attr = hi | lo;

        /* Each entry: [b0=b1][b2=b1][attr_hi][b3][attr_lo_high][b5] — 6 bytes */
        u32 b0 = entry->unk_00;
        u32 b1 = entry->unk_01;
        u32 b2 = entry->unk_02;
        u32 b3 = entry->unk_03;
        u32 b5 = entry->unk_05;

        u32 call_result = call_sub_8027CCC(b0, b1, attr, b2, b3, b5);
        attr = call_result;  /* tilemap_stampTileIndexRect_8027CCC returns a modified r2 used on the next iteration */

        entry += 1;
        if (entry->unk_00 == 0xFF)
            break;
    }

    /* Render tile block 3 (32×32 background) with the populated tile-id grid */
    call_CopyBackgroundTiles_initBackgroundTilemap(0, 0, 3, unk_2035000, 0xF, 0x14);

    /* r4/r5/r6 were saved on entry and restored by the stack pops — return them unchanged */
    struct InitBgTilemapResult out = { r4, r5, r6 };
    return out;
}

/* initBackgroundTilemap(r4, r5, r6) -> r4, r5, r6 (all restored to entry values) */
Next initBackgroundTilemap(void) {
    struct InitBgTilemapResult out = init_bg_tilemap(R4, R5, R6);
    R4 = out.r4;
    R5 = out.r5;
    R6 = out.r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickPhaseDispatch_8027A58 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py).
 * Result field names follow each callee's summary; fields this part does not read are provisional. */
typedef struct {
    u32 oam_record;
    u32 fifo_slot;
    u32 pulse_addr;
    u32 pulse_value;
    u32 object;
    u32 affine_index;
    u32 affine_scratch;
} call_sub_8029C08_result;
/* register form: generated wrapper: battleObject_chipSelectAnimTick_8029C08 has no typed C interface yet */
static inline call_sub_8029C08_result call_sub_8029C08_sub_8027A58(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_chipSelectAnimTick_8029C08);
    return (call_sub_8029C08_result){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct {
    u32 gfx_source;
    u32 gfx_bank;
    u32 fifo_head;
    u32 fifo_tail;
    u32 fifo_free_slots;
    u32 object;
    u32 transfer_state;
    u32 transfer_status;
    bool zero, negative, carry, overflow;
} call_sub_802899C_result;
/* register form: generated wrapper: battleStreamingGfxTransfer_802899C has no typed C interface yet */
static inline call_sub_802899C_result call_sub_802899C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleStreamingGfxTransfer_802899C);
    return (call_sub_802899C_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Dispatch to the per-kind update handler for this battle object (jump table at
 * off_8027A74, indexed by the object's kind byte), then run the two standard
 * post-update passes (battleObject_chipSelectAnimTick_8029C08 and
 * battleStreamingGfxTransfer_802899C).
 *
 * The kind byte is pre-scaled (0/4/8/12) so the table load is word-aligned.
 * The handler may change the object pointer it was given, so the object
 * returned by the handler is the one passed to the post-update passes.
 */

/* register form: jump-table dispatch via GUEST_CALL_ADDR; the handler may
 * write R5 (the object pointer), so we must read it back after the call. */
static u32 run_kind_handler(u32 self, u32 kind) {
    u32 handler = LD32(A_off_8027A74 + kind);
    R0 = kind;
    R1 = handler;
    R5 = self;
    GUEST_CALL_ADDR(handler);
    return R5;
}

typedef struct {
    u32 fifo_head;
    u32 fifo_tail;
    u32 fifo_free_slots;
    u32 object;
    u32 transfer_state;
} Sub8027A58Result;

static Sub8027A58Result sub_8027A58_body(u32 self_addr, S20364C0 *self) {
    u32 kind = self->StateHandled;
    u32 object_after_handler = run_kind_handler(self_addr, kind);
    call_sub_8029C08_result chip_select = call_sub_8029C08_sub_8027A58(object_after_handler);
    call_sub_802899C_result gfx = call_sub_802899C(chip_select.object);

    Sub8027A58Result res;
    res.fifo_head = gfx.fifo_head;
    res.fifo_tail = gfx.fifo_tail;
    res.fifo_free_slots = gfx.fifo_free_slots;
    res.object = gfx.object;
    res.transfer_state = gfx.transfer_state;
    return res;
}

/* battleObject_tickPhaseDispatch_8027A58(r4, r5 = self, r6, r10) -> r2 r3 r4 r5 r6 r8 r9 r10 r11 r12 */
Next battleObject_tickPhaseDispatch_8027A58(void) {
    Sub8027A58Result res = sub_8027A58_body(R5, G(S20364C0, R5));
    R2 = res.fifo_head;
    R3 = res.fifo_tail;
    R4 = res.fifo_free_slots;
    R5 = res.object;
    R6 = res.transfer_state;
    RETURN_TO_CALLER();
}

/* ── sub_8027A84 ── */
/* Value of the phase marker written when the work counter is restarted. */
enum { RESET_TIMER_PHASE_MARKER = 4 };

/* Restart the battle object's work counter (kept in the XVelocity field) and set its
 * phase marker. */
static void reset_actor_fields(BattleObject *actor) {
    actor->XVelocity = 0;
    /* the marker is a halfword: it covers the Type byte and the byte after it */
    *(u16 *)&actor->Type = RESET_TIMER_PHASE_MARKER;
}

/* sub_8027A84(r5 = actor) -> nothing */
Next sub_8027A84(void) {
    reset_actor_fields(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── screenFadeWaitStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 fadeArg; u32 fadeOut2; u32 fadeOut3; u32 objectPtr; bool c, v; } call_SetScreenFade_result;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result call_SetScreenFade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    FADE_WAIT_FRAMES_screenFadeWaitStep = 16,
    WAIT_FADE_ID = 4,
    WAIT_FADE_PARAM = 0x20,
    STATE_PHASE_AFTER_FADE = 8,
};

/* Advances the frame counter by one each call. Once it reaches 16 frames, resets
 * the counter, starts a screen fade and moves the state phase on.
 * The state pointer is untouched; the fade routine leaves it in place. */
static void screen_fade_wait_step(BattleState *state) {
    state->ChipUseFrameCounter++;
    if ((s32)state->ChipUseFrameCounter < FADE_WAIT_FRAMES_screenFadeWaitStep)
        return;

    state->ChipUseFrameCounter = 0;
    call_SetScreenFade(WAIT_FADE_ID, WAIT_FADE_PARAM);
    state->StatePhaseAndInitFlag = STATE_PHASE_AFTER_FADE;
}

/* screenFadeWaitStep(r5 = battle state); the pointer register stays as the callee left it */
Next screenFadeWaitStep(void) {
    screen_fade_wait_step(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_customScreenConfirmSelectedChip ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; } call_IsScreenFadeActive_result_battle_customScreenConfirmSelectedChip;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_battle_customScreenConfirmSelectedChip call_IsScreenFadeActive_battle_customScreenConfirmSelectedChip(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_battle_customScreenConfirmSelectedChip){ R0, R1, R3 };
}

typedef struct { u32 r2, r3, r5; } call_SetScreenFade_result_battle_customScreenConfirmSelectedChip;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_battle_customScreenConfirmSelectedChip call_SetScreenFade_battle_customScreenConfirmSelectedChip(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_battle_customScreenConfirmSelectedChip){ R2, R3, R5 };
}

typedef struct { u32 r4, r5, r6; } call_sub_802A088_result;
/* register form: generated wrapper: battle_loadPlayerEmotionStatusGfx_802A088 has no typed C interface yet */
static inline call_sub_802A088_result call_sub_802A088(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_loadPlayerEmotionStatusGfx_802A088);
    return (call_sub_802A088_result){ R4, R5, R6 };
}

typedef struct { u32 r4, r5, r6; } call_initBackgroundTilemap_result_battle_customScreenConfirmSelectedChip;
/* register form: generated wrapper: initBackgroundTilemap has no typed C interface yet */
static inline call_initBackgroundTilemap_result_battle_customScreenConfirmSelectedChip call_initBackgroundTilemap_battle_customScreenConfirmSelectedChip(void) {
    GUEST_CALL(initBackgroundTilemap);
    return (call_initBackgroundTilemap_result_battle_customScreenConfirmSelectedChip){ R4, R5, R6 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r8, r9, r10, r11, r12; } call_battle_customScreen_clearSelection_80279C8_result_battle_customScreenConfirmSelectedChip;
/* register form: generated wrapper: battle_customScreen_clearSelection_80279C8 has no typed C interface yet */
static inline call_battle_customScreen_clearSelection_80279C8_result_battle_customScreenConfirmSelectedChip call_battle_customScreen_clearSelection_80279C8_battle_customScreenConfirmSelectedChip(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_customScreen_clearSelection_80279C8);
    return (call_battle_customScreen_clearSelection_80279C8_result_battle_customScreenConfirmSelectedChip){ R2, R3, R4, R5, R6, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battleObject_runCustomScreenChipPickerEffect_8028476_result_battle_customScreenConfirmSelectedChip;
/* register form: generated wrapper: battleObject_runCustomScreenChipPickerEffect_8028476 has no typed C interface yet */
static inline call_battleObject_runCustomScreenChipPickerEffect_8028476_result_battle_customScreenConfirmSelectedChip call_battleObject_runCustomScreenChipPickerEffect_8028476_battle_customScreenConfirmSelectedChip(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_runCustomScreenChipPickerEffect_8028476);
    return (call_battleObject_runCustomScreenChipPickerEffect_8028476_result_battle_customScreenConfirmSelectedChip){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r5, r7, r10; bool c, v; } call_PlaySoundEffect_result_battle_customScreenConfirmSelectedChip;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_customScreenConfirmSelectedChip call_PlaySoundEffect_battle_customScreenConfirmSelectedChip(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_customScreenConfirmSelectedChip){ R1, R2, R3, R5, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define SOUND_CUSTOM_CONFIRM_CHIP   0x92
#define CUSTOM_SCREEN_STATE_CONFIRMED 0x0C

/* Confirm the chip selection on the custom screen.
 * customScreen is the custom-screen state struct (r5 on entry).
 * Each callee takes the r2..r6 left by the previous one, as in the original. */
static void confirm_selected_chip(S20364C0 *customScreen) {
    /* Do nothing while a screen fade is still running. */
    if (call_IsScreenFadeActive_battle_customScreenConfirmSelectedChip().r0 != 0)
        return;

    call_SetScreenFade_battle_customScreenConfirmSelectedChip(0, 0x20);
    call_sub_802A088(customScreen->EmotionSpriteVariant);
    call_initBackgroundTilemap_result_battle_customScreenConfirmSelectedChip tilemap = call_initBackgroundTilemap_battle_customScreenConfirmSelectedChip();

    call_battle_customScreen_clearSelection_80279C8_result_battle_customScreenConfirmSelectedChip cleared =
        call_battle_customScreen_clearSelection_80279C8_battle_customScreenConfirmSelectedChip(tilemap.r5);

    call_battleObject_runCustomScreenChipPickerEffect_8028476_result_battle_customScreenConfirmSelectedChip picked =
        call_battleObject_runCustomScreenChipPickerEffect_8028476_battle_customScreenConfirmSelectedChip(
            cleared.r2, cleared.r3, cleared.r4, cleared.r5, cleared.r6);

    call_PlaySoundEffect_battle_customScreenConfirmSelectedChip(SOUND_CUSTOM_CONFIRM_CHIP, picked.r2);

    /* Move the custom screen on to its "confirmed" state. */
    ST16(picked.r5 + 2, CUSTOM_SCREEN_STATE_CONFIRMED);
}

/* battle_customScreenConfirmSelectedChip(r5 = custom screen); r4/r6 restored by the original's pop */
Next battle_customScreenConfirmSelectedChip(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    confirm_selected_chip(G(S20364C0, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_tickTutorialCustomScreen ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; } call_IsScreenFadeActive_result_battle_tickTutorialCustomScreen;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_battle_tickTutorialCustomScreen call_IsScreenFadeActive_battle_tickTutorialCustomScreen(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_battle_tickTutorialCustomScreen){ R0, R1, R3 };
}

typedef struct { u32 r4, r5, r6; } call_initBackgroundTilemap_result_battle_tickTutorialCustomScreen;
/* register form: generated wrapper: initBackgroundTilemap has no typed C interface yet */
static inline call_initBackgroundTilemap_result_battle_tickTutorialCustomScreen call_initBackgroundTilemap_battle_tickTutorialCustomScreen(void) {
    GUEST_CALL(initBackgroundTilemap);
    return (call_initBackgroundTilemap_result_battle_tickTutorialCustomScreen){ R4, R5, R6 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r8, r9, r10, r11, r12; } call_battle_customScreen_clearSelection_80279C8_result_battle_tickTutorialCustomScreen;
/* register form: generated wrapper: battle_customScreen_clearSelection_80279C8 has no typed C interface yet */
static inline call_battle_customScreen_clearSelection_80279C8_result_battle_tickTutorialCustomScreen call_battle_customScreen_clearSelection_80279C8_battle_tickTutorialCustomScreen(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_customScreen_clearSelection_80279C8);
    return (call_battle_customScreen_clearSelection_80279C8_result_battle_tickTutorialCustomScreen){ R2, R3, R4, R5, R6, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battleObject_runCustomScreenChipPickerEffect_8028476_result_battle_tickTutorialCustomScreen;
/* register form: generated wrapper: battleObject_runCustomScreenChipPickerEffect_8028476 has no typed C interface yet */
static inline call_battleObject_runCustomScreenChipPickerEffect_8028476_result_battle_tickTutorialCustomScreen call_battleObject_runCustomScreenChipPickerEffect_8028476_battle_tickTutorialCustomScreen(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_runCustomScreenChipPickerEffect_8028476);
    return (call_battleObject_runCustomScreenChipPickerEffect_8028476_result_battle_tickTutorialCustomScreen){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r4; OverworldNPCObject *r5; u32 r6, r7; bool c, v; } call_chatbox_runScript_result_battle_tickTutorialCustomScreen;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_battle_tickTutorialCustomScreen call_chatbox_runScript_battle_tickTutorialCustomScreen(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_battle_tickTutorialCustomScreen){ R1, R2, R3, R4, G(OverworldNPCObject, R5), R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define TUTORIAL_CUSTOM_SCREEN_MODE_FIRST_BATTLE 6

/* Per-frame tick of the tutorial custom screen.
 * Once the screen fade has finished, rebuild the custom screen background, clear the
 * selection and run the chip picker effect, then reset the state machine.
 * In the first-battle tutorial (mode 6), start the tutorial text script and switch to
 * the state that waits for it.
 * Returns the final r2: unchanged while fading, else the mode, or what the script start
 * leaves there. The other output registers are left by the callees. */
static u32 tick_tutorial_custom_screen(u32 r2) {
    if (call_IsScreenFadeActive_battle_tickTutorialCustomScreen().r0 != 0)
        return r2;

    call_initBackgroundTilemap_result_battle_tickTutorialCustomScreen bg = call_initBackgroundTilemap_battle_tickTutorialCustomScreen();
    call_battle_customScreen_clearSelection_80279C8_result_battle_tickTutorialCustomScreen clr =
        call_battle_customScreen_clearSelection_80279C8_battle_tickTutorialCustomScreen(bg.r5);
    call_battleObject_runCustomScreenChipPickerEffect_8028476_result_battle_tickTutorialCustomScreen pick =
        call_battleObject_runCustomScreenChipPickerEffect_8028476_battle_tickTutorialCustomScreen(clr.r2, clr.r3, clr.r4, clr.r5, clr.r6);

    u32 screen = pick.r5;

    ST8(screen + 1, 4);
    ST16(screen + 2, 0);

    u32 mode = LD8(screen + 0xC);
    if (mode != TUTORIAL_CUSTOM_SCREEN_MODE_FIRST_BATTLE)
        return mode;

    u32 archive = TextScriptFirstBattleTutorials[mode];
    call_chatbox_runScript_result_battle_tickTutorialCustomScreen script = call_chatbox_runScript_battle_tickTutorialCustomScreen(archive, 2);
    screen = (u32)(uintptr_t)script.r5;

    ST8(screen + 0xD, 4);
    ST8(screen + 1, 0x34);
    ST16(screen + 2, 0);
    return script.r2;
}

/* battle_tickTutorialCustomScreen(r5 = custom screen state, r10 = toolkit) */
Next battle_tickTutorialCustomScreen(void) {
    R2 = tick_tutorial_custom_screen(R2);
    RETURN_TO_CALLER();
}

/* ── tilemap_stampTileIndexRect_8027CCC ── */
/* unk_2035000 is a grid of u16 entries (tile indices); one row of the grid
 * is 30 bytes, i.e. 15 entries. */
#define UNK_2035000_ROW_BYTES 0x1E

/* Stamp a width x height rectangle of running tile indices into the grid at
 * 0x02035000, starting with firstTile at (column, row).
 *
 * columnWise (r5 == 1): consecutive indices run down a column; stepping one
 *   column right advances by the rectangle's height, and the next row of the
 *   rectangle starts one index after the row above.
 * otherwise: consecutive indices run across a row, and each row continues
 *   where the row above ended.
 *
 * Returns the index that follows the filled rectangle (firstTile plus the
 * number of cells written), which the original leaves in r2. */
u32 fill_grid_rect(u32 column, u32 row, u32 firstTile, u32 width, u32 height, u32 columnWise) {
    u32 step = (columnWise == 1) ? height : 1; /* index change per column */

    u32 rowAddr = A_unk_2035000 + row * UNK_2035000_ROW_BYTES + column * 2;
    u32 rowStartTile = firstTile; /* first index written on the current row */
    u32 tile = firstTile;         /* running index (original r2) */

    do {
        u32 addr = rowAddr;
        u32 remaining = width;

        tile = rowStartTile;
        do {
            ST16(addr, tile);
            addr += 2;
            tile += step;
        } while (--remaining != 0);

        rowAddr += UNK_2035000_ROW_BYTES; /* one grid row down */

        if (step == 1) {
            rowStartTile = tile; /* next row simply carries on from here */
        } else {
            rowStartTile += 1;   /* next row starts one index later */
            tile -= step - 1;    /* index that follows the rectangle so far */
        }
    } while (--height != 0);

    return tile;
}

/* tilemap_stampTileIndexRect_8027CCC(r0 = column, r1 = row, r2 = first tile index, r3 = width,
 *             r4 = height, r5 = numbering order) -> r2 = index after the block.
 * The original pushes r6/r7 and pops them back before returning, so it leaves
 * them (and r0/r1/r3-r5) as the caller had them; they are simply not touched. */
Next tilemap_stampTileIndexRect_8027CCC(void) {
    R2 = fill_grid_rect(R0, R1, R2, R3, R4, R5);
    RETURN_TO_CALLER();
}

/* ── chip_SelectNameTextTable_8027D10 ── */
enum {
    CHIP_NAME_ID_MASK = 0x1FF,
    CHIP_NAME_INDEX_MASK = 0xFF
};

/* The ninth bit of the chip ID selects the second chip-name table. */
NameTextTableSelection select_name_text_table(u32 chip_id) {
    NameTextTableSelection sel;
    const u32 *table_slot = off_8027D2C;

    sel.index = chip_id & CHIP_NAME_ID_MASK;
    if (sel.index > CHIP_NAME_INDEX_MASK) {
        ++table_slot;
        sel.index &= CHIP_NAME_INDEX_MASK;
    }
    sel.text_table = *table_slot;
    return sel;
}

/* chip_SelectNameTextTable_8027D10(r0 = chip id) -> r0 = text table, r1 = index */
Next chip_SelectNameTextTable_8027D10(void) {
    NameTextTableSelection sel = select_name_text_table(R0);
    R0 = sel.text_table;
    R1 = sel.index;
    RETURN_TO_CALLER();
}

/* ── chip_getScript_8027D34 ── */
enum {
    CHIP_DESCRIPTION_ID_MASK = 0x1FF,
    CHIP_DESCRIPTION_INDEX_MASK = 0xFF
};

typedef struct {
    u32 script;
    u32 index;
} ChipScriptLookup;

/* Look up the description table and the chip's index within it. */
static ChipScriptLookup chip_script_lookup(u32 chip_id) {
    ChipScriptLookup result;
    const u32 *table_entry = off_8027D50;
    u32 index = chip_id & CHIP_DESCRIPTION_ID_MASK;

    if (index > CHIP_DESCRIPTION_INDEX_MASK) {
        /* The upper half of the chip list uses the second table. */
        ++table_entry;
        index &= CHIP_DESCRIPTION_INDEX_MASK;
    }

    result.script = *table_entry;
    result.index = index;
    return result;
}

Next chip_getScript_8027D34(void) {
    ChipScriptLookup lookup = chip_script_lookup(R0);
    R0 = lookup.script;
    R1 = lookup.index;
    RETURN_TO_CALLER();
}

/* ── battle_countFolderChips_8027D58 ── */
/* battle_countFolderChips_8027D58: 08027D58-08027D78 THUMB, bn6f asm03_0.s:3589
 *
 * Scans the battle folder for the first 0xFFFF end marker, looking at most
 * 30 chip slots. Returns the number of chips before the marker (capped at 30),
 * the address of the slot where the scan stopped, and how many slots were
 * left unscanned. The original restores r4 with its pop, so r4 is not written. */

#define FOLDER_CHIP_SLOTS 30
#define FOLDER_END_MARKER 0xFFFF

typedef struct {
    u32 count;      /* chips found before the end marker */
    u32 entryAddr;  /* address of the slot where the scan stopped */
    u32 slotsLeft;  /* unscanned slots remaining (0 if none found) */
} FolderScan;

static FolderScan scan_folder_chips(void) {
    /* The scan can reach slots 28 and 29, past the 28-entry table, as the original does. */
    u32 slot = 0;
    u32 slotsLeft = FOLDER_CHIP_SLOTS;

    while (slotsLeft != 0) {
        if (eBattleFolder[slot] == FOLDER_END_MARKER)
            break;
        slot++;
        slotsLeft--;
    }

    FolderScan scan;
    scan.count = FOLDER_CHIP_SLOTS - slotsLeft;
    scan.entryAddr = A_eBattleFolder + slot * sizeof(eBattleFolder[0]);
    scan.slotsLeft = slotsLeft;
    return scan;
}

/* battle_countFolderChips_8027D58(lr) -> r0 (count), r2 (entry), r3 (slots left) */
Next battle_countFolderChips_8027D58(void) {
    FolderScan scan = scan_folder_chips();
    R0 = scan.count;
    R2 = scan.entryAddr;
    R3 = scan.slotsLeft;
    RETURN_TO_CALLER();
}

/* ── battle_customGauge_EndTurn_8027D78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_navi_status_gfx(u8 status_gfx);
/* generated wrapper: battle_setNaviStatusGfx_801E71C calls its typed function set_navi_status_gfx directly (C values, no guest registers) */
static inline void call_sub_801E71C_battle_customGauge_EndTurn_8027D78(u32 status_gfx) {
    set_navi_status_gfx((u8)status_gfx);
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DACC_result_battle_customGauge_EndTurn_8027D78;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_battle_customGauge_EndTurn_8027D78 call_dispatch_801DACC_battle_customGauge_EndTurn_8027D78(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_battle_customGauge_EndTurn_8027D78){ R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_801E0A0_result;
/* register form: generated wrapper: battle_eStruct2035280_postEvent_801E0A0 has no typed C interface yet */
static inline call_sub_801E0A0_result call_sub_801E0A0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_eStruct2035280_postEvent_801E0A0);
    return (call_sub_801E0A0_result){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

SetRequestBitsResult set_request_bits_eStruct2035280_SetRequestBits_801BECC(u32 request_bits);
/* generated wrapper: eStruct2035280_SetRequestBits_801BECC calls its typed function set_request_bits_eStruct2035280_SetRequestBits_801BECC directly (C values, no guest registers) */
static inline void call_eStruct2035280_SetRequestBits_801BECC_battle_customGauge_EndTurn_8027D78(u32 request_bits) {
    set_request_bits_eStruct2035280_SetRequestBits_801BECC(request_bits);
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DA48_result_battle_customGauge_EndTurn_8027D78;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result_battle_customGauge_EndTurn_8027D78 call_dispatch_801DA48_battle_customGauge_EndTurn_8027D78(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result_battle_customGauge_EndTurn_8027D78){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r3; } call_battle_IsBattleEnding_800A97A_result;
/* register form: generated wrapper: battle_IsBattleEnding_800A97A has no typed C interface yet */
static inline call_battle_IsBattleEnding_800A97A_result call_battle_IsBattleEnding_800A97A(void) {
    GUEST_CALL(battle_IsBattleEnding_800A97A);
    return (call_battle_IsBattleEnding_800A97A_result){ R0, R3 };
}

u32 is_battle_flag_0x40_set(void);
/* generated wrapper: battle_testFlag0x40_800A8F8 calls its typed function is_battle_flag_0x40_set directly (C values, no guest registers) */
static inline u32 call_battle_testFlag0x40_800A8F8(void) {
    return is_battle_flag_0x40_set();
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_801DF0C_result;
/* register form: generated wrapper: battle_customGaugeResetForNewTurn has no typed C interface yet */
static inline call_sub_801DF0C_result call_sub_801DF0C(void) {
    GUEST_CALL(battle_customGaugeResetForNewTurn);
    return (call_sub_801DF0C_result){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_customGauge_EndTurn_8027D78(void) {
    return get_battle_mode();
}

typedef struct { u32 r4, r5, r6, r8, r9, r10, r11, r12; } call_sub_801DEEE_result;
/* register form: generated wrapper: battle_customGaugeResetGfxAndRequest has no typed C interface yet */
static inline call_sub_801DEEE_result call_sub_801DEEE(void) {
    GUEST_CALL(battle_customGaugeResetGfxAndRequest);
    return (call_sub_801DEEE_result){ R4, R5, R6, R8, R9, R10, R11, R12 };
}

void custGauge_Init(void);
/* generated wrapper: custGauge_Init_801DED0 calls its typed function custGauge_Init directly (C values, no guest registers) */
static inline void call_custGauge_Init_801DED0(void) {
    custGauge_Init();
}

void clear_cust_gauge(void);
/* generated wrapper: ClearCustGauge calls its typed function clear_cust_gauge directly (C values, no guest registers) */
static inline void call_ClearCustGauge(void) {
    clear_cust_gauge();
}

/* Request-bit constants used with dispatch_801DA48 / SetRequestBits pairs. */
#define REQ_ENDING      0x400u
#define REQ_CUSTOM      0x20000u
#define REQ_GAUGE_MODE1 0x20u
#define REQ_GAUGE_OTHER 0x10u

/* End-of-turn Custom Gauge handler.  Clears the pending-trigger field,
 * resets the gauge counter, then picks an ending / re-initialisation path
 * depending on battle state and flag 0x40.  `toolkit` is the r10 value
 * (Toolkit pointer) that callers pass in. */
void custom_gauge_end_turn(Toolkit *toolkit) {
    /* Zero the pending-trigger halfword in the render-info structure. */
    RenderInfo *render = toolkit->RenderInfoPtr;
    render->BG2ScrollX = 0;

    call_sub_801E71C_battle_customGauge_EndTurn_8027D78(0);            /* gauge display reset */
    call_dispatch_801DACC_battle_customGauge_EndTurn_8027D78(0x80);    /* mark end-of-turn request */
    call_sub_801E0A0(0, 0);         /* clear gauge counter */

    /* Request battle-ending flag 0x400 (SetRequestBits first, then dispatch). */
    call_eStruct2035280_SetRequestBits_801BECC_battle_customGauge_EndTurn_8027D78(REQ_ENDING);
    call_dispatch_801DA48_battle_customGauge_EndTurn_8027D78(REQ_ENDING);

    /* Abort if the battle is already ending. */
    if (!call_battle_IsBattleEnding_800A97A().r0) {
        BattleState *bstate = toolkit->BattleStatePtr;
        u32 state7 = bstate->BattlePhase;

        if (state7 == 1) {
            /* Normal ending path (battle-state byte 7 == 1). */
            if (call_battle_testFlag0x40_800A8F8()) {
                call_sub_801DF0C();               /* flag-set end-of-turn */
            } else if (call_GetBattleMode_battle_customGauge_EndTurn_8027D78() == 1) {
                call_sub_801DEEE();               /* mode-1 cleanup */
            } else {
                call_custGauge_Init_801DED0();    /* re-initialise gauge */
            }
        } else {
            /* Alternate path (battle-state byte 7 != 1). */
            if (call_battle_testFlag0x40_800A8F8()) {
                call_dispatch_801DA48_battle_customGauge_EndTurn_8027D78(REQ_CUSTOM);
                call_eStruct2035280_SetRequestBits_801BECC_battle_customGauge_EndTurn_8027D78(REQ_CUSTOM);
            } else {
                call_ClearCustGauge();
                if (call_GetBattleMode_battle_customGauge_EndTurn_8027D78() == 1) {
                    call_dispatch_801DA48_battle_customGauge_EndTurn_8027D78(REQ_GAUGE_MODE1);
                    call_eStruct2035280_SetRequestBits_801BECC_battle_customGauge_EndTurn_8027D78(REQ_GAUGE_MODE1);
                } else {
                    call_dispatch_801DA48_battle_customGauge_EndTurn_8027D78(REQ_GAUGE_OTHER);
                    call_eStruct2035280_SetRequestBits_801BECC_battle_customGauge_EndTurn_8027D78(REQ_GAUGE_OTHER);
                }
            }
        }
    }
}

Next battle_customGauge_EndTurn_8027D78(void) {
    custom_gauge_end_turn(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── getLocOfActiveChips_8027E1C ── */
enum { ACTIVE_CHIP_ENTRY_SIZE = 0xC };

typedef struct {
    u32 entry;   /* address of the requested slot's entry */
    u32 entries; /* base address of the active-chip list */
} ActiveChipLoc;

/* Locate one slot's entry in the active-chip list. */
static ActiveChipLoc locate_active_chip(u32 slot) {
    ActiveChipLoc loc;

    loc.entries = A_activeChipEntries;
    loc.entry = loc.entries + slot * ACTIVE_CHIP_ENTRY_SIZE;
    return loc;
}

/* getLocOfActiveChips_8027E1C(r0 = slot) -> r0 = entry address, r1 = list base */
Next getLocOfActiveChips_8027E1C(void) {
    ActiveChipLoc loc = locate_active_chip(R0);
    R0 = loc.entry;
    R1 = loc.entries;
    RETURN_TO_CALLER();
}

/* ── battle_initChipSelectTurn_8027E2C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_reset_battle_record_slot_array_ptr *r0; } call_getLocOfActiveChips_8027E1C_result_battle_initChipSelectTurn_8027E2C;
/* register form: generated wrapper: getLocOfActiveChips_8027E1C has no typed C interface yet */
static inline call_getLocOfActiveChips_8027E1C_result_battle_initChipSelectTurn_8027E2C call_getLocOfActiveChips_8027E1C_battle_initChipSelectTurn_8027E2C(u32 r0) {
    R0 = r0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return (call_getLocOfActiveChips_8027E1C_result_battle_initChipSelectTurn_8027E2C){ G(Rec_reset_battle_record_slot_array_ptr, R0) };
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_battle_initChipSelectTurn_8027E2C(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

void beast_update_out_counter(Toolkit *toolkit, S20364C0 *dest);
/* generated wrapper: battle_updateBeastOutCounter_802A40C calls its typed function beast_update_out_counter directly (C values, no guest registers) */
static inline void call_battle_updateBeastOutCounter_802A40C(u32 dest) {
    beast_update_out_counter(&eToolkit, G(S20364C0, dest));
}

typedef struct { u32 r4, r5; } call_resetBattleRecordSlots_8027E90_result;
/* register form: generated wrapper: resetBattleRecordSlots_8027E90 has no typed C interface yet */
static inline call_resetBattleRecordSlots_8027E90_result call_resetBattleRecordSlots_8027E90(u32 r4, u32 r5) {
    R4 = r4;
    R5 = r5;
    GUEST_CALL(resetBattleRecordSlots_8027E90);
    return (call_resetBattleRecordSlots_8027E90_result){ R4, R5 };
}

void build_folder_entry_records(u32 records, S20364C0 *source, u32 limit);
/* generated wrapper: battle_BuildFolderEntryRecords_8027EE8 calls its typed function build_folder_entry_records directly (C values, no guest registers) */
static inline void call_battle_BuildFolderEntryRecords_8027EE8(u32 records, S20364C0 *source, u32 limit) {
    build_folder_entry_records(records, source, limit);
}

call_sub_8015BA8_result sub_8015B5C_forward(u32 arg);
/* generated wrapper: battle_getPlayerEmotionPriorityThunk_8015B5C calls its typed function sub_8015B5C_forward directly (C values, no guest registers) */
static inline u32 call_battle_getPlayerEmotionPriorityThunk_8015B5C(u32 arg) {
    return sub_8015B5C_forward(arg).r1;
}

typedef struct { u32 r1, r2, r3, r4, r5, r6; } call_callPossiblyGetBattleEmotion_8015B54_result;
/* register form: generated wrapper: callPossiblyGetBattleEmotion_8015B54 has no typed C interface yet */
static inline call_callPossiblyGetBattleEmotion_8015B54_result call_callPossiblyGetBattleEmotion_8015B54(u32 r0) {
    R0 = r0;
    GUEST_CALL(callPossiblyGetBattleEmotion_8015B54);
    return (call_callPossiblyGetBattleEmotion_8015B54_result){ R1, R2, R3, R4, R5, R6 };
}

u32 init_beast_out_chip_entry(u32 entry, u32 slot, S20364C0 *battle_obj, u32 kind);
/* generated wrapper: battle_initBeastOutChipEntry calls its typed function init_beast_out_chip_entry directly (C values, no guest registers) */
static inline void call_battle_initBeastOutChipEntry(u32 slot, u32 entry, S20364C0 *battle_obj, u32 kind) {
    init_beast_out_chip_entry(entry, slot, battle_obj, kind);
}

u32 spawn_mirror_facing_helper(u32 slot, S20364C0 *owner);
/* generated wrapper: battle_spawnMirrorFacingHelper_80280E0 calls its typed function spawn_mirror_facing_helper directly (C values, no guest registers) */
static inline void call_battle_spawnMirrorFacingHelper_80280E0(u32 slot, u32 owner) {
    spawn_mirror_facing_helper(slot, G(S20364C0, owner));
}

typedef struct { u32 r4; } call_selectChipTableEntryIntoActiveSlot9_80280A2_result;
/* register form: generated wrapper: selectChipTableEntryIntoActiveSlot9_80280A2 has no typed C interface yet */
static inline call_selectChipTableEntryIntoActiveSlot9_80280A2_result call_selectChipTableEntryIntoActiveSlot9_80280A2(u32 r5) {
    R5 = r5;
    GUEST_CALL(selectChipTableEntryIntoActiveSlot9_80280A2);
    return (call_selectChipTableEntryIntoActiveSlot9_80280A2_result){ R4 };
}

void init_active_chip_entries(void);
/* generated wrapper: battle_initActiveChipEntries calls its typed function init_active_chip_entries directly (C values, no guest registers) */
static inline void call_battle_initActiveChipEntries(void) {
    init_active_chip_entries();
}

u32 find_first_free_entry(u32 table, S20364C0 *owner);
/* generated wrapper: table_findFirstOccupiedEntry_8028050 calls its typed function find_first_free_entry directly (C values, no guest registers) */
static inline void call_table_findFirstOccupiedEntry_8028050(u32 table, S20364C0 *owner) {
    find_first_free_entry(table, owner);
}

u32 find_first_chip_with_flag(Rec_find_first_chip_with_flag_slot *folder_slots, S20364C0 *status);
/* generated wrapper: folder_findFirstChipWithFlag_802806C calls its typed function find_first_chip_with_flag directly (C values, no guest registers) */
static inline void call_folder_findFirstChipWithFlag_802806C(Rec_find_first_chip_with_flag_slot *folder_slots, u32 status) {
    find_first_chip_with_flag(folder_slots, G(S20364C0, status));
}

void init_chip_select_turn(S20364C0 *chipSelect) {
    u32 activeChips = (u32)(uintptr_t)call_getLocOfActiveChips_8027E1C_battle_initChipSelectTurn_8027E2C(0).r0;
    call_ZeroFillByWord_battle_initChipSelectTurn_8027E2C(activeChips, 0x90);

    call_battle_updateBeastOutCounter_802A40C((uintptr_t)chipSelect);
    call_resetBattleRecordSlots_8027E90(activeChips, (uintptr_t)chipSelect);

    /* Carry the Beast Out state into this turn's chip selection. */
    BattleState *battleState = eToolkit.BattleStatePtr;
    if (battleState->BeastOutFlag != 0)
        ST8(activeChips + 4, 1);

    call_battle_BuildFolderEntryRecords_8027EE8(
        activeChips, chipSelect, chipSelect->Unk_06);

    /* Determine which transformation to show on the Beast Out entry. */
    battleState = eToolkit.BattleStatePtr;
    u8 playerSide = battleState->PlayerSide;
    u32 transformation;
    if (chipSelect->ScrollPending == 0 && chipSelect->Unk_15 != 0)
        transformation = call_battle_getPlayerEmotionPriorityThunk_8015B5C(playerSide);
    else
        transformation = call_callPossiblyGetBattleEmotion_8015B54(playerSide).r1;

    call_battle_initBeastOutChipEntry(
        transformation, activeChips, chipSelect, transformation);
    call_battle_spawnMirrorFacingHelper_80280E0(activeChips, (uintptr_t)chipSelect);

    /* Populate the active slots and find the initial chip selections. */
    call_selectChipTableEntryIntoActiveSlot9_80280A2((uintptr_t)chipSelect);
    call_battle_initActiveChipEntries();
    call_table_findFirstOccupiedEntry_8028050(activeChips, chipSelect);
    call_folder_findFirstChipWithFlag_802806C(G(Rec_find_first_chip_with_flag_slot, activeChips), (uintptr_t)chipSelect);
}

Next battle_initChipSelectTurn_8027E2C(void) {
    u32 saved4 = R4, saved6 = R6, saved7 = R7;
    init_chip_select_turn(G(S20364C0, R5));
    R4 = saved4;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── resetBattleRecordSlots_8027E90 ── */
/* Battle mode flag used to select the panel-status branch. */
enum {
    BATTLE_MODE_SINGLE = 1,
};

/* Offsets into a battle-record slot (12 slots, 0xC bytes each). */
#define SLOT_SIZE         0xC
#define SLOT_COUNT_sub_8027E90        12
#define PANEL_MODE_OFFSET 0x84
#define PANEL_FLAG_OFFSET 0x8B
#define PANEL_MODE_VALUE_SINGLE 3
#define PANEL_MODE_VALUE_OTHER  2

/* ROM address of the per-slot template table (each entry: 4-byte panel-id pointer). */
#define SLOT_TEMPLATE_TABLE_PTR dword_802A7CC

/* RAM address of the battle-mode configuration struct. */
#define BATTLE_CONFIG_PTR A_dword_20349A0

/* register form: calls GetBattleMode outside this file, which has no typed C interface yet */
static u32 get_battle_mode_sub_8027E90(void) {
    GUEST_CALL(GetBattleMode);
    return R0;
}

/* register form: calls checkBattleEventGate_8029FB4 outside this file, which has no typed C interface yet */
static bool sub_8029FB4_retbool(void) {
    GUEST_CALL(checkBattleEventGate_8029FB4);
    return R0 != 0;
}

/* register form: calls battle_checkEmotionAllowsAction_802A57E outside this file, which has no typed C interface yet */
static bool sub_802A57E_retbool(void) {
    GUEST_CALL(battle_checkEmotionAllowsAction_802A57E);
    return R0 != 0;
}

/* resetBattleRecordSlots_8027E90: initialise the 12 battle-record slots from the ROM template, then set the
 * panel-status byte on the slot array header according to the current battle mode.
 * slot_array_ptr (r4) points to the slot array. Returns the address one past the last slot
 * (r4 + 12 * 0xC), matching the original's final r2. */
static u32 reset_battle_record(Rec_reset_battle_record_slot_array_ptr *slot_array_ptr) {
    const u32 *template_addr = SLOT_TEMPLATE_TABLE_PTR;
    Rec_reset_battle_record_slot_array_ptr *slot_addr = slot_array_ptr;
    for (u32 i = 0; i < SLOT_COUNT_sub_8027E90; i++) {
        slot_addr->unk_00 = *template_addr;
        slot_addr->unk_04 = 0;
        slot_addr->unk_08 = 0;
        template_addr += 1;
        slot_addr += 1;
    }

    u32 mode = get_battle_mode_sub_8027E90();
    if (mode == BATTLE_MODE_SINGLE) {
        if (LD8(BATTLE_CONFIG_PTR + 4) == 0) {
            slot_array_ptr[11].unk_00_u8 = PANEL_MODE_VALUE_SINGLE;
        }
    } else if (sub_8029FB4_retbool()) {
        u32 flag = 1;
        if (sub_802A57E_retbool()) {
            flag = 0;
        }
        slot_array_ptr[11].unk_00_u8 = PANEL_MODE_VALUE_OTHER;
        slot_array_ptr[11].unk_07 = flag;
    }

    return (u32)(uintptr_t)slot_addr;
}

Next resetBattleRecordSlots_8027E90(void) {
    R2 = reset_battle_record(G(Rec_reset_battle_record_slot_array_ptr, R4));
    RETURN_TO_CALLER();
}

/* ── battle_BuildFolderEntryRecords_8027EE8 ── */
/* Fill up to `limit` folder-entry records at `records` (12 bytes each) from the
 * count stored at source+5. Each record gets a zeroed flag byte at offset 0 and
 * a pointer to eBattleFolder (advancing by 2 per record) at offset 8. Does
 * nothing if the count or limit is zero. */
void build_folder_entry_records(u32 records, S20364C0 *source, u32 limit) {
    u32 count = source->Unk_05;

    if (count == 0 || limit == 0)
        return;

    /* Signed minimum of count and limit. */
    if ((s32)count >= (s32)limit)
        count = limit;

    u32 record = records;
    u32 folder_entry = A_eBattleFolder;

    /* count is nonzero here, so a do-while matches the original loop. */
    do {
        ST8(record, 0);
        ST32(record + 8, folder_entry);
        record += 12;
        folder_entry += 2;
    } while (--count != 0);
}

/* battle_BuildFolderEntryRecords_8027EE8(r4 = records, r5 = source, r6 = limit).
 * r4 is returned unchanged (the original restores it from the stack). */
Next battle_BuildFolderEntryRecords_8027EE8(void) {
    build_folder_entry_records(R4, G(S20364C0, R5), R6);
    RETURN_TO_CALLER();
}

/* ── battle_initBeastOutChipEntry ── */
/* Beast-out chip list entry: fields are at entry + 0x60 (r1 in the original).
 * Writes the entry's fields only when the battle object's state byte is 0
 * and the kind is 0x0A or 0x16. Otherwise only the common tail is written,
 * to the caller's slot pointer. Always returns entry unchanged. */
#define BEAST_OUT_ENTRY_OFFSET 0x60
#define BEAST_OUT_KIND_A       0x0A
#define BEAST_OUT_KIND_B       0x16

u32 init_beast_out_chip_entry(u32 entry, u32 slot, S20364C0 *battle_obj, u32 kind) {
    u32 base = slot;

    if (battle_obj->ScrollPending != 0)
        return entry;

    if (kind == BEAST_OUT_KIND_A || kind == BEAST_OUT_KIND_B) {
        base = entry + BEAST_OUT_ENTRY_OFFSET;
        ST8(base, 8);
        ST8(base + 0x0C, 9);
        ST8(base + 4, 1 - battle_obj->ConfirmCount);
        ST8(base + 7, 1);
    }

    ST8(base + 3, 0x0B);
    ST8(base + 0x0E, 7);
    return entry;
}

/* battle_initBeastOutChipEntry(r1 = slot, r4 = entry, r5 = battle object, r7 = kind) -> r4 */
Next battle_initBeastOutChipEntry(void) {
    R4 = init_beast_out_chip_entry(R4, R1, G(S20364C0, R5), R7);
    RETURN_TO_CALLER();
}

/* ── battle_initActiveChipEntries ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_getLocOfActiveChips_8027E1C_result_battle_initActiveChipEntries;
/* register form: generated wrapper: getLocOfActiveChips_8027E1C has no typed C interface yet */
static inline call_getLocOfActiveChips_8027E1C_result_battle_initActiveChipEntries call_getLocOfActiveChips_8027E1C_battle_initActiveChipEntries(u32 r0) {
    R0 = r0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return (call_getLocOfActiveChips_8027E1C_result_battle_initActiveChipEntries){ R0, R1 };
}

typedef struct { u32 r7; } call_battle_clearActiveChipIfMegaGiga_8027F6A_result;
/* register form: generated wrapper: battle_clearActiveChipIfMegaGiga_8027F6A has no typed C interface yet */
static inline call_battle_clearActiveChipIfMegaGiga_8027F6A_result call_battle_clearActiveChipIfMegaGiga_8027F6A(u32 r7) {
    R7 = r7;
    GUEST_CALL(battle_clearActiveChipIfMegaGiga_8027F6A);
    return (call_battle_clearActiveChipIfMegaGiga_8027F6A_result){ R7 };
}

typedef struct { u32 r6, r7; } call_battle_updateActiveChipSlotId_8027F84_result;
/* register form: generated wrapper: battle_updateActiveChipSlotId_8027F84 has no typed C interface yet */
static inline call_battle_updateActiveChipSlotId_8027F84_result call_battle_updateActiveChipSlotId_8027F84(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_updateActiveChipSlotId_8027F84);
    return (call_battle_updateActiveChipSlotId_8027F84_result){ R6, R7 };
}

typedef struct { u32 r6; } call_sub_8027FDC_result;
/* register form: generated wrapper: sub_8027FDC has no typed C interface yet */
static inline call_sub_8027FDC_result call_sub_8027FDC(u32 r6, u32 r7) {
    R6 = r6;
    R7 = r7;
    GUEST_CALL(sub_8027FDC);
    return (call_sub_8027FDC_result){ R6 };
}

/* Walks the active-chip slots from 11 down to 0. Entries whose chip type is 0x0A
 * or 0x0B are skipped. Every other entry is cleared if it is Mega/Giga, has its
 * slot id updated, and is then passed to sub_8027FDC. */
void init_active_chip_entries(void) {
    u32 slot = 11;
    do {
        u32 chip_entry = call_getLocOfActiveChips_8027E1C_battle_initActiveChipEntries(slot).r0;
        u8 chip_type = LD8(chip_entry);
        if (chip_type != 0xA && chip_type != 0xB) {
            chip_entry = call_battle_clearActiveChipIfMegaGiga_8027F6A(chip_entry).r7;
            call_battle_updateActiveChipSlotId_8027F84_result updated =
                call_battle_updateActiveChipSlotId_8027F84(slot, chip_entry);
            slot = updated.r6;
            chip_entry = updated.r7;
            slot = call_sub_8027FDC(slot, chip_entry).r6;
        }
        slot -= 1;
    } while ((s32)slot >= 0);
}

/* Entry point. The callees overwrite r6 and r7, but the original restores them
 * from the stack on return, so the caller's values are put back here. r4 is
 * never touched. */
Next battle_initActiveChipEntries(void) {
    u32 entry_r6 = R6;
    u32 entry_r7 = R7;
    init_active_chip_entries();
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── battle_clearActiveChipIfMegaGiga_8027F6A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u8 *r0; } call_getLocOfActiveChips_8027E1C_result_battle_clearActiveChipIfMegaGiga_8027F6A;
/* register form: generated wrapper: getLocOfActiveChips_8027E1C has no typed C interface yet */
static inline call_getLocOfActiveChips_8027E1C_result_battle_clearActiveChipIfMegaGiga_8027F6A call_getLocOfActiveChips_8027E1C_battle_clearActiveChipIfMegaGiga_8027F6A(u32 r0) {
    R0 = r0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return (call_getLocOfActiveChips_8027E1C_result_battle_clearActiveChipIfMegaGiga_8027F6A){ G(u8, R0) };
}

/* Active-chip slot byte of the object at r7, and the chip kinds that get cleared. */
#define OFFSET_ACTIVE_CHIP_SLOT   1
#define ACTIVE_CHIP_NONE          0xFF
#define ACTIVE_CHIP_KIND_MEGA     0x0A
#define ACTIVE_CHIP_KIND_GIGA     0x0B

/* If the active chip in this object's slot is a Mega or Giga chip, clear the slot. */
static void clear_active_chip_if_mega_giga(u32 object) {
    u8 *slot_addr = G(u8, object + OFFSET_ACTIVE_CHIP_SLOT);
    u8 *chip_info = call_getLocOfActiveChips_8027E1C_battle_clearActiveChipIfMegaGiga_8027F6A(*slot_addr).r0;
    u8 chip_kind = *chip_info;

    if (chip_kind == ACTIVE_CHIP_KIND_MEGA || chip_kind == ACTIVE_CHIP_KIND_GIGA)
        *slot_addr = ACTIVE_CHIP_NONE;
}

/* battle_clearActiveChipIfMegaGiga_8027F6A(r7 = object) */
Next battle_clearActiveChipIfMegaGiga_8027F6A(void) {
    clear_active_chip_if_mega_giga(R7);
    RETURN_TO_CALLER();
}

/* ── battle_updateActiveChipSlotId_8027F84 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u8 *r0; } call_getLocOfActiveChips_8027E1C_result_battle_updateActiveChipSlotId_8027F84;
/* register form: generated wrapper: getLocOfActiveChips_8027E1C has no typed C interface yet */
static inline call_getLocOfActiveChips_8027E1C_result_battle_updateActiveChipSlotId_8027F84 call_getLocOfActiveChips_8027E1C_battle_updateActiveChipSlotId_8027F84(u32 r0) {
    R0 = r0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return (call_getLocOfActiveChips_8027E1C_result_battle_updateActiveChipSlotId_8027F84){ G(u8, R0) };
}

u32 find_first_regular_chip_slot(u32 slot_addr);
/* generated wrapper: battle_findFirstRegularChipSlot calls its typed function find_first_regular_chip_slot directly (C values, no guest registers) */
static inline u32 call_battle_findFirstRegularChipSlot(u32 slot_addr) {
    return find_first_regular_chip_slot(slot_addr);
}

/* Chip slot state values that make a slot eligible for update. */
#define CHIP_STATE_ACTIVE_A 0x0A
#define CHIP_STATE_ACTIVE_B 0x0B
#define CHIP_SLOT_NONE      0xFF

/* Recomputes the active chip slot for the chip at chip_ptr (its slot id at +2).
 * slot is the current lookup index; it may be decremented before the search.
 * If the search finds the same slot again, the id is cleared to CHIP_SLOT_NONE. */
static void update_active_chip_slot(u32 slot, Rec_update_active_chip_slot_chip_ptr *chip_ptr) {
    u8 *loc = call_getLocOfActiveChips_8027E1C_battle_updateActiveChipSlotId_8027F84(chip_ptr->unk_02).r0;
    u32 state = *loc;
    if (state != CHIP_STATE_ACTIVE_A && state != CHIP_STATE_ACTIVE_B)
        return;

    /* Pick the search table; slots 5 and up (except 0xA) use the alternate table. */
    u32 table_base = A_off_802A7FC;
    if (slot != 0x0A && (s32)slot >= 5) {
        table_base = A_byte_802A804;
        u32 kind = chip_ptr->unk_00;
        if (kind == 9 || kind == 5)
            slot -= 1;
    }

    u32 offset = byte_8027FD0[slot];
    u32 found = call_battle_findFirstRegularChipSlot(table_base + offset);
    if (found == slot)
        found = CHIP_SLOT_NONE;
    chip_ptr->unk_02 = found;
}

/* battle_updateActiveChipSlotId_8027F84: r6 = slot, r7 = chip pointer. Clobbers r0, r1, flags. */
Next battle_updateActiveChipSlotId_8027F84(void) {
    update_active_chip_slot(R6, G(Rec_update_active_chip_slot_chip_ptr, R7));
    RETURN_TO_CALLER();
}

/* ── sub_8027FDC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u8 *r0; } call_getLocOfActiveChips_8027E1C_result_sub_8027FDC;
/* register form: generated wrapper: getLocOfActiveChips_8027E1C has no typed C interface yet */
static inline call_getLocOfActiveChips_8027E1C_result_sub_8027FDC call_getLocOfActiveChips_8027E1C_sub_8027FDC(u32 r0) {
    R0 = r0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return (call_getLocOfActiveChips_8027E1C_result_sub_8027FDC){ G(u8, R0) };
}

u32 find_first_regular_chip_slot(u32 slot_addr);
/* generated wrapper: battle_findFirstRegularChipSlot calls its typed function find_first_regular_chip_slot directly (C values, no guest registers) */
static inline u32 call_battle_findFirstRegularChipSlot_sub_8027FDC(u32 slot_addr) {
    return find_first_regular_chip_slot(slot_addr);
}

/* Replace a special chip slot with the first eligible regular chip slot. */
static void update_regular_chip_slot(u32 slot, Rec_update_regular_chip_slot_selection *selection) {
    u8 *activeChips = call_getLocOfActiveChips_8027E1C_sub_8027FDC(selection->unk_03).r0;
    u8 activeSlot = *activeChips;
    if (activeSlot != 10 && activeSlot != 11)
        return;

    u32 searchTable = A_byte_802A817;
    if (slot != 10 && (s32)slot >= 5) {
        searchTable = A_byte_802A81F;
        u8 mode = selection->unk_00;
        if (mode == 8 || mode == 4)
            slot++;
    }

    u8 offset = byte_8028028[slot];
    u32 regularSlot = call_battle_findFirstRegularChipSlot_sub_8027FDC(searchTable + offset);

    /* Clear the selection if the search returns the same slot. */
    if (regularSlot == slot)
        regularSlot = 0xFF;
    selection->unk_03 = regularSlot;
}

Next sub_8027FDC(void) {
    update_regular_chip_slot(R6, G(Rec_update_regular_chip_slot_selection, R7));
    RETURN_TO_CALLER();
}

/* ── battle_findFirstRegularChipSlot ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u8 *r0; u32 r1; } call_getLocOfActiveChips_8027E1C_result_battle_findFirstRegularChipSlot;
/* register form: generated wrapper: getLocOfActiveChips_8027E1C has no typed C interface yet */
static inline call_getLocOfActiveChips_8027E1C_result_battle_findFirstRegularChipSlot call_getLocOfActiveChips_8027E1C_battle_findFirstRegularChipSlot(u32 r0) {
    R0 = r0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return (call_getLocOfActiveChips_8027E1C_result_battle_findFirstRegularChipSlot){ G(u8, R0), R1 };
}

/* battle_findFirstRegularChipSlot: starting at a slot-list pointer, skip slots whose
 * active chip has kind 0x0A or 0x0B, and return the first slot value that isn't.
 * Returns the slot byte (the original leaves it in r0). */
u32 find_first_regular_chip_slot(u32 slot_addr) {
    for (;;) {
        u32 chip_id = LD8(slot_addr);
        u8 *chip_info = call_getLocOfActiveChips_8027E1C_battle_findFirstRegularChipSlot(chip_id).r0;
        u32 chip_kind = *chip_info;

        if (chip_kind != 0x0A && chip_kind != 0x0B)
            return LD8(slot_addr);

        slot_addr += 1;
    }
}

/* battle_findFirstRegularChipSlot(r0 = slot list pointer) -> r0 */
Next battle_findFirstRegularChipSlot(void) {
    R0 = find_first_regular_chip_slot(R0);
    RETURN_TO_CALLER();
}

/* ── table_findFirstOccupiedEntry_8028050 ── */
/* Table layout: 12 entries of 12 bytes each. An entry whose first byte is
 * 0x0A or 0x0B is skipped. The owner's slot byte (at +7) receives the index
 * of the first other entry, or 0x0A if every entry was skipped. */
#define TABLE_ENTRY_SIZE      0xC
#define TABLE_ENTRY_COUNT     0xC
#define ENTRY_SKIP_MARK_A     0xA
#define ENTRY_SKIP_MARK_B     0xB
#define SLOT_NONE_FOUND       0xA
#define OWNER_SLOT_OFFSET     7

static bool entry_is_skipped(u8 mark) {
    return mark == ENTRY_SKIP_MARK_A || mark == ENTRY_SKIP_MARK_B;
}

/* Finds the first entry of the table that is not skipped and stores its index
 * in the owner's slot byte. Returns the table pointer unchanged (the original
 * restores r4 from the stack on return). */
u32 find_first_free_entry(u32 table, S20364C0 *owner) {
    u32 entry = table;
    u32 index = 0;

    while (index < TABLE_ENTRY_COUNT) {
        if (!entry_is_skipped(LD8(entry)))
            break;
        entry += TABLE_ENTRY_SIZE;
        index++;
    }

    {
        u32 slot = (index == TABLE_ENTRY_COUNT) ? SLOT_NONE_FOUND : index;
        owner->ChipSelectCursorPos = slot;
    }

    return table;
}

/* table_findFirstOccupiedEntry_8028050(r4 = table, r5 = owner) -> r4 */
Next table_findFirstOccupiedEntry_8028050(void) {
    R4 = find_first_free_entry(R4, G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── folder_findFirstChipWithFlag_802806C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6; } call_battle_getChipWordIfUsable_result;
/* register form: generated wrapper: battle_getChipWordIfUsable has no typed C interface yet */
static inline call_battle_getChipWordIfUsable_result call_battle_getChipWordIfUsable(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_getChipWordIfUsable);
    return (call_battle_getChipWordIfUsable_result){ R0, R4, R5, R6 };
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_find_first_chip_with_flag_chip_data *call_getChip8021DA8_folder_findFirstChipWithFlag_802806C(u32 which_chip) {
    return G(Rec_find_first_chip_with_flag_chip_data, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

/* Folder search layout (bn6f). */
#define FOLDER_SLOT_COUNT_folder_findFirstChipWithFlag_802806C        10
#define FOLDER_SLOT_SIZE         12
#define FOLDER_SLOT_SKIP_BYTE    0    /* non-zero: slot is not a candidate */
#define FOLDER_SLOT_CHIP_PTR     8    /* pointer to the slot's chip word */
#define SEARCH_RESULT_BYTE       7    /* non-zero: result already chosen, skip search */
#define CHIP_DATA_FLAGS          9    /* flags byte in chip data */
#define CHIP_FLAG_MASK           0x20
#define CHIP_ID_MASK_folder_findFirstChipWithFlag_802806C             0x1FF

/* Finds the first folder slot whose chip has the flag bit set and stores its
 * index in the result byte. Skipped if a result is already set. A stored index
 * of 0 looks the same as "no result", as in the original. Returns status
 * unchanged, since the original never modifies r5. */
u32 find_first_chip_with_flag(Rec_find_first_chip_with_flag_slot *folder_slots, S20364C0 *status) {
    if (status->ChipSelectCursorPos != 0)
        return (uintptr_t)status;

    for (u32 index = 0; index < FOLDER_SLOT_COUNT_folder_findFirstChipWithFlag_802806C; index++) {
        Rec_find_first_chip_with_flag_slot *slot = G(Rec_find_first_chip_with_flag_slot, (u32)(uintptr_t)folder_slots + index * FOLDER_SLOT_SIZE);
        if (slot->unk_00 != 0)
            continue;

        u32 chip_word = call_battle_getChipWordIfUsable(
            LD16(slot->unk_08)).r0;
        u32 chip_id = chip_word & CHIP_ID_MASK_folder_findFirstChipWithFlag_802806C;
        Rec_find_first_chip_with_flag_chip_data *chip_data = call_getChip8021DA8_folder_findFirstChipWithFlag_802806C(chip_id);

        if ((chip_data->unk_09 & CHIP_FLAG_MASK) != 0) {
            status->ChipSelectCursorPos = index;
            break;
        }
    }
    return (uintptr_t)status;
}

/* folder_findFirstChipWithFlag_802806C(r4 = folder slots, r5 = status) -> r5 */
Next folder_findFirstChipWithFlag_802806C(void) {
    R5 = find_first_chip_with_flag(G(Rec_find_first_chip_with_flag_slot, R4), G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── selectChipTableEntryIntoActiveSlot9_80280A2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_select_chip_table_entry_slot *r0; } call_getLocOfActiveChips_8027E1C_result_selectChipTableEntryIntoActiveSlot9_80280A2;
/* register form: generated wrapper: getLocOfActiveChips_8027E1C has no typed C interface yet */
static inline call_getLocOfActiveChips_8027E1C_result_selectChipTableEntryIntoActiveSlot9_80280A2 call_getLocOfActiveChips_8027E1C_selectChipTableEntryIntoActiveSlot9_80280A2(u32 r0) {
    R0 = r0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return (call_getLocOfActiveChips_8027E1C_result_selectChipTableEntryIntoActiveSlot9_80280A2){ G(Rec_select_chip_table_entry_slot, R0) };
}

/* Chip-table entry layout and bn6f globals used by selectChipTableEntryIntoActiveSlot9_80280A2. */
#define CHIP_ID_OFFSET           0x10  /* u8 chip ID in the caller's object */
#define CHIP_TABLE_RESULT_OFFSET 0x22  /* halfword table value stored in the object */
#define IN_USE_FLAGS_ADDR        word_20349AC  /* halfword at word_20349AC: bit N set = chip N in use */
#define CHIP_TABLE_BASE          byte_802A828           /* halfword table, one entry per chip ID 1..11 */
#define ACTIVE_CHIP_SLOT         9

/* If the object's chip ID is 1..11 and that chip is not already in use,
 * copy its table value into the object and set up the active-chip slot
 * (slot 9) to point at that value. Otherwise do nothing. */
static void select_chip_table_entry(S20364C0 *obj) {
    u32 chip_id = obj->ScrollPending;
    if (chip_id == 0 || chip_id > 11)
        return;

    u32 in_use_flags = IN_USE_FLAGS_ADDR;
    if (in_use_flags & (1u << chip_id))
        return;

    u16 *entry_addr = &CHIP_TABLE_BASE[(chip_id - 1)];
    u16 *result_addr = G(u16, (u32)(uintptr_t)obj + CHIP_TABLE_RESULT_OFFSET);
    *result_addr = *entry_addr;

    Rec_select_chip_table_entry_slot *slot = call_getLocOfActiveChips_8027E1C_selectChipTableEntryIntoActiveSlot9_80280A2(ACTIVE_CHIP_SLOT).r0;
    slot->unk_00 = 0;
    slot->unk_04 = 0;
    slot->unk_08 = (u32)(uintptr_t)result_addr;
}

/* Thin adapter. r4 is restored by the original's pop, so it is never written here. */
Next selectChipTableEntryIntoActiveSlot9_80280A2(void) {
    select_chip_table_entry(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnMirrorFacingHelper_80280E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4; } call_battle_checkActiveSlot8NaviStatReady_802A5DA_result;
/* register form: generated wrapper: battle_checkActiveSlot8NaviStatReady_802A5DA has no typed C interface yet */
static inline call_battle_checkActiveSlot8NaviStatReady_802A5DA_result call_battle_checkActiveSlot8NaviStatReady_802A5DA(void) {
    GUEST_CALL(battle_checkActiveSlot8NaviStatReady_802A5DA);
    return (call_battle_checkActiveSlot8NaviStatReady_802A5DA_result){ R0, R4 };
}

/* Set up the mirror facing helper record when the owner is idle and the
 * active slot-8 Navi is ready. The helper record lives at 0x60 + slot.
 * Returns the slot value that the caller sees in r4 (the callee may change it). */
u32 spawn_mirror_facing_helper(u32 slot, S20364C0 *owner) {
    if (owner->ScrollPending != 0)
        return slot;

    call_battle_checkActiveSlot8NaviStatReady_802A5DA_result ready =
        call_battle_checkActiveSlot8NaviStatReady_802A5DA();
    slot = ready.r4;
    if (ready.r0 == 0)
        return slot;

    Rec_spawn_mirror_facing_helper_record *record = G(Rec_spawn_mirror_facing_helper_record, 0x60 + slot);
    record->unk_00 = 4;
    record->unk_0C = 5;

    /* Facing is 1 for the normal orientation and 0 when the owner's flag at +0x16 is set. */
    u32 facing = 1u - (u32)owner->Unk_16;
    record->unk_04 = facing;
    if (facing == 0)
        record->unk_07 = 1;

    record->unk_03 = 0xB;
    record->unk_0E = 7;
    return slot;
}

Next battle_spawnMirrorFacingHelper_80280E0(void) {
    R4 = spawn_mirror_facing_helper(R4, G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── gfx_flushDataListAndContinue_802811C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4; Rec_QueueGFXTransfersInList_result_r5 *r5; u32 r6, r7; } call_QueueGFXTransfersInList_result;
/* register form: generated wrapper: QueueGFXTransfersInList has no typed C interface yet */
static inline call_QueueGFXTransfersInList_result call_QueueGFXTransfersInList(u32 r0) {
    R0 = r0;
    GUEST_CALL(QueueGFXTransfersInList);
    return (call_QueueGFXTransfersInList_result){ R4, G(Rec_QueueGFXTransfersInList_result_r5, R5), R6, R7 };
}

typedef struct { u32 r4, r5, r6; } call_gfx_queueIndexedRecordTiles_802812C_result;
/* register form: generated wrapper: gfx_queueIndexedRecordTiles_802812C has no typed C interface yet */
static inline call_gfx_queueIndexedRecordTiles_802812C_result call_gfx_queueIndexedRecordTiles_802812C(u32 r0) {
    R0 = r0;
    GUEST_CALL(gfx_queueIndexedRecordTiles_802812C);
    return (call_gfx_queueIndexedRecordTiles_802812C_result){ R4, R5, R6 };
}

/* gfx_flushDataListAndContinue_802811C: 0802811C-0802812C THUMB, bn6f asm03_0.s:4201
 *
 * Queues the GFX data list, then queues the indexed tiles for the record
 * whose pointer is left in r5 by the first call (byte at offset 0x10).
 * Returns the registers left by the second queue call. */
typedef struct {
    u32 r4, r5, r6;
} gfx_flush_outputs;

static gfx_flush_outputs gfx_flushDataListAndContinue(void) {
    /* QueueGFXTransfersInList also leaves the record pointer in r5. */
    call_QueueGFXTransfersInList_result first =
        call_QueueGFXTransfersInList(A_off_802A744);

    /* Tile index for the record, read from the pointer the first call left in r5. */
    u8 tileIndex = first.r5->unk_10;

    call_gfx_queueIndexedRecordTiles_802812C_result second =
        call_gfx_queueIndexedRecordTiles_802812C(tileIndex);

    gfx_flush_outputs out;
    out.r4 = second.r4;
    out.r5 = second.r5;
    out.r6 = second.r6;
    return out;
}

/* Thin adapter: outputs r4 r5 r6 only, no flags. */
Next gfx_flushDataListAndContinue_802811C(void) {
    gfx_flush_outputs out = gfx_flushDataListAndContinue();
    R4 = out.r4;
    R5 = out.r5;
    R6 = out.r6;
    RETURN_TO_CALLER();
}

/* ── gfx_queueIndexedRecordTiles_802812C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 indexed_80h_record_ptr(u32 index);
/* generated wrapper: getIndexed80hRecordPtr_8028164 calls its typed function indexed_80h_record_ptr directly (C values, no guest registers) */
static inline u32 call_getIndexed80hRecordPtr_8028164(u32 index) {
    return indexed_80h_record_ptr(index);
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_QueueEightWordAlignedGFXTransfer_result_gfx_queueIndexedRecordTiles_802812C;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_gfx_queueIndexedRecordTiles_802812C call_QueueEightWordAlignedGFXTransfer_gfx_queueIndexedRecordTiles_802812C(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_gfx_queueIndexedRecordTiles_802812C){ R3, R4, R5, R6, R7 };
}

u32 permuted_record_address(u32 index);
/* generated wrapper: getPermutedRecord32_8028172 calls its typed function permuted_record_address directly (C values, no guest registers) */
static inline u32 call_getPermutedRecord32_8028172(u32 index) {
    return permuted_record_address(index);
}

/* VRAM destinations and sizes for gfx_queueIndexedRecordTiles_802812C */
#define VRAM_INDEXED_TILES_LO   0x60170E0
#define VRAM_INDEXED_TILES_HI   0x6017160
#define INDEXED_TILE_HALF_SIZE  0x40
#define PERMUTED_RECORD_SIZE    0x20

/* Queue the indexed record's two tile halves, then the permuted record's
 * 32 bytes into the IWRAM transfer buffer, for VRAM transfer. */
static void queue_indexed_record_tiles(u32 record_index) {
    u32 indexed_record = call_getIndexed80hRecordPtr_8028164(record_index);
    call_QueueEightWordAlignedGFXTransfer_gfx_queueIndexedRecordTiles_802812C(indexed_record, VRAM_INDEXED_TILES_LO, INDEXED_TILE_HALF_SIZE);
    call_QueueEightWordAlignedGFXTransfer_gfx_queueIndexedRecordTiles_802812C(indexed_record + INDEXED_TILE_HALF_SIZE,
                                          VRAM_INDEXED_TILES_HI, INDEXED_TILE_HALF_SIZE);

    u32 permuted_record = call_getPermutedRecord32_8028172(record_index);
    call_QueueEightWordAlignedGFXTransfer_gfx_queueIndexedRecordTiles_802812C(permuted_record, A_gfxIWRAMTransferBuffer, PERMUTED_RECORD_SIZE);
}

Next gfx_queueIndexedRecordTiles_802812C(void) {
    queue_indexed_record_tiles(R0);
    RETURN_TO_CALLER();
}

/* ── getIndexed80hRecordPtr_8028164 ── */
/* Size in bytes of one battle tile record. */
enum {
    BATTLE_TILE_RECORD_SIZE = 0x80
};

/* getIndexed80hRecordPtr_8028164: return the address of the 80h-byte record for `index`.
 * The index is first mapped through a byte table; records start at battleTileRecordTable_86F5834. */
u32 indexed_80h_record_ptr(u32 index) {
    /* Byte lookup table that maps an index to a record number */
    u32 record_index = byte_802819C[index];
    return A_battleTileRecordTable_86F5834 + record_index * BATTLE_TILE_RECORD_SIZE;
}

/* getIndexed80hRecordPtr_8028164(index) -> record pointer */
Next getIndexed80hRecordPtr_8028164(void) {
    R0 = indexed_80h_record_ptr(R0);
    RETURN_TO_CALLER();
}

/* ── getPermutedRecord32_8028172 ── */
/* Table of 8-bit slot numbers starting at off_802818C (bn6f asm03_0.s). */

enum {
    PALETTE_RECORD_SIZE = 0x20, /* bytes per record in the battle palette record table */
};

/* Returns the address of the 0x20-byte record for table index `index`.
 * Each table byte selects a slot, and slots are laid out from battlePaletteRecordTable_86E56FC. */
u32 permuted_record_address(u32 index) {
    /* ROM permutation table of slot numbers; */
    u32 slot = off_802818C[index];
    return A_battlePaletteRecordTable_86E56FC + slot * PALETTE_RECORD_SIZE;
}

/* getPermutedRecord32_8028172(r0 = index) -> r0 = record address */
Next getPermutedRecord32_8028172(void) {
    R0 = permuted_record_address(R0);
    RETURN_TO_CALLER();
}

/* ── battle_getChipElementData_80281A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_get_chip_element_data_chip_data *call_getChip8021DA8_battle_getChipElementData_80281A8(u32 which_chip) {
    return G(Rec_get_chip_element_data_chip_data, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

/* Mask of the chip id bits; the masked value 0x1FF is a sentinel meaning "no chip". */
#define CHIP_ID_MASK 0x1FF
/* Offset of the element field inside a ChipData record. */
#define CHIP_DATA_ELEMENT_OFFSET 0x20

/* Returns the element data for a chip id. The sentinel id maps to the static
 * default entry; any other id is looked up and its element field is read. */
static u32 get_chip_element_data(u32 chip_id) {
    u32 index = chip_id & CHIP_ID_MASK;
    if (index == CHIP_ID_MASK)
        return A_battleNoChipElementData_86E601C;
    Rec_get_chip_element_data_chip_data *chip_data = call_getChip8021DA8_battle_getChipElementData_80281A8(index);
    return chip_data->unk_20;
}

/* battle_getChipElementData_80281A8(r0 = chip id) -> r0 = element data.
 * The lookup call clobbers r1 and r2; the original restores them from its stack,
 * so the entry values are saved here and written back before returning. */
Next battle_getChipElementData_80281A8(void) {
    u32 entry_r1 = R1;
    u32 entry_r2 = R2;
    R0 = get_chip_element_data(R0);
    R1 = entry_r1;
    R2 = entry_r2;
    RETURN_TO_CALLER();
}

/* ── gfx_QueueNextChunkedGfxTransfer_80281C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 source, dest; } call_battle_getChipElementData_80281A8_result;
/* register form: generated wrapper: battle_getChipElementData_80281A8 has no typed C interface yet */
static inline call_battle_getChipElementData_80281A8_result call_battle_getChipElementData_80281A8(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_getChipElementData_80281A8);
    return (call_battle_getChipElementData_80281A8_result){ R0, R1 };
}

typedef struct { u32 result_a, result_b, result_c, result_d; } call_QueueEightWordAlignedGFXTransfer_result_gfx_QueueNextChunkedGfxTransfer_80281C4;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_gfx_QueueNextChunkedGfxTransfer_80281C4 call_QueueEightWordAlignedGFXTransfer_gfx_QueueNextChunkedGfxTransfer_80281C4(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_gfx_QueueNextChunkedGfxTransfer_80281C4){ R4, R5, R6, R7 };
}

/* Bytes of graphics queued by one call to the transfer queue. */
enum { GFX_CHUNK_BYTES = 0x80 };

/* Result of queue_next_chunked_gfx_transfer: the advanced destination, plus the
 * two caller words the original restores from its stack before returning. */
typedef struct {
    u32 dest;
    u32 caller_word_a;
    u32 caller_word_b;
} chunked_gfx_result;

/* Queue the next chunk of a chip element's graphics. The chunk source and
 * destination come from battle_getChipElementData; the destination advances
 * by one chunk. The caller's two words are passed in and returned unchanged. */
static chunked_gfx_result queue_next_chunked_gfx_transfer(u32 chip_element_id, u32 caller_word_a, u32 caller_word_b) {
    call_battle_getChipElementData_80281A8_result chip = call_battle_getChipElementData_80281A8(chip_element_id);
    call_QueueEightWordAlignedGFXTransfer_gfx_QueueNextChunkedGfxTransfer_80281C4(chip.source, chip.dest, GFX_CHUNK_BYTES);

    chunked_gfx_result result;
    result.dest = chip.dest + GFX_CHUNK_BYTES;
    result.caller_word_a = caller_word_a;
    result.caller_word_b = caller_word_b;
    return result;
}

/* Chip element id in; advanced destination out. The caller's two words are restored. */
Next gfx_QueueNextChunkedGfxTransfer_80281C4(void) {
    chunked_gfx_result result = queue_next_chunked_gfx_transfer(R0, R2, R3);
    R1 = result.dest;
    R2 = result.caller_word_a;
    R3 = result.caller_word_b;
    RETURN_TO_CALLER();
}

/* ── sprite_CopyObjTilesToVramSlot_80281D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4; S20364C0 *r5; u32 r6, r7; } call_gfx_QueueNextChunkedGfxTransfer_80281C4_result_sprite_CopyObjTilesToVramSlot_80281D4;
/* register form: generated wrapper: gfx_QueueNextChunkedGfxTransfer_80281C4 has no typed C interface yet */
static inline call_gfx_QueueNextChunkedGfxTransfer_80281C4_result_sprite_CopyObjTilesToVramSlot_80281D4 call_gfx_QueueNextChunkedGfxTransfer_80281C4_sprite_CopyObjTilesToVramSlot_80281D4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(gfx_QueueNextChunkedGfxTransfer_80281C4);
    return (call_gfx_QueueNextChunkedGfxTransfer_80281C4_result_sprite_CopyObjTilesToVramSlot_80281D4){ R3, R4, G(S20364C0, R5), R6, R7 };
}

/* VRAM address of OBJ tile slot `slot`: the slot table starts at 0x600A4A0 and each slot is 0x80 bytes. */
#define OBJ_TILE_TABLE_VRAM   0x600A4A0u
#define OBJ_TILE_SLOT_BYTES   0x80u

/* Queue a chunked transfer of `source` into the OBJ tile slot `slot`.
 * Returns the callee's result registers (r3..r7) unchanged. */
static call_gfx_QueueNextChunkedGfxTransfer_80281C4_result_sprite_CopyObjTilesToVramSlot_80281D4
copy_obj_tiles_to_vram_slot(u32 source, u32 slot) {
    u32 vram_dest = OBJ_TILE_TABLE_VRAM + slot * OBJ_TILE_SLOT_BYTES;
    return call_gfx_QueueNextChunkedGfxTransfer_80281C4_sprite_CopyObjTilesToVramSlot_80281D4(source, vram_dest);
}

/* sprite_CopyObjTilesToVramSlot_80281D4(r0 = source, r1 = slot) -> r4..r7
 * r1 and r2 are restored to their entry values, as the original's pop does. */
Next sprite_CopyObjTilesToVramSlot_80281D4(void) {
    u32 entry_r1 = R1, entry_r2 = R2;
    call_gfx_QueueNextChunkedGfxTransfer_80281C4_result_sprite_CopyObjTilesToVramSlot_80281D4 res =
        copy_obj_tiles_to_vram_slot(R0, entry_r1);
    R4 = res.r4, R5 = (u32)(uintptr_t)res.r5, R6 = res.r6, R7 = res.r7;
    R1 = entry_r1, R2 = entry_r2;
    RETURN_TO_CALLER();
}

/* ── sprite_queueIndexedTileBlock ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_QueueEightWordAlignedGFXTransfer_result_sprite_queueIndexedTileBlock;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_sprite_queueIndexedTileBlock call_QueueEightWordAlignedGFXTransfer_sprite_queueIndexedTileBlock(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_sprite_queueIndexedTileBlock){ R4, R5, R6, R7 };
}

/* Tile block sizes are 0x80 bytes. The source is an index into the chip icon tile
 * blocks, and the destination is an index into the sprite tile VRAM area. */
#define TILE_BLOCK_BYTES        0x80u
#define SPRITE_TILE_VRAM_BASE   0x0600A4A0u

/* Queue one 0x80-byte icon tile block from ROM to the sprite VRAM slot.
 * The transfer queue's registers are left as the callee set them. */
void queue_indexed_tile_block(u32 src_index, u32 dest_index) {
    u32 src = A_chipIconTileBlocks_8725894 + src_index * TILE_BLOCK_BYTES;
    u32 dest = SPRITE_TILE_VRAM_BASE + dest_index * TILE_BLOCK_BYTES;
    call_QueueEightWordAlignedGFXTransfer_sprite_queueIndexedTileBlock(src, dest, TILE_BLOCK_BYTES);
}

/* sprite_queueIndexedTileBlock(r0 = src index, r1 = dest index) -> r5 r6 r7 (left by the transfer queue).
 * The original pushes and pops r1-r3, so they are restored to their entry values here. */
Next sprite_queueIndexedTileBlock(void) {
    u32 saved_r1 = R1;
    u32 saved_r2 = R2;
    u32 saved_r3 = R3;
    queue_indexed_tile_block(R0, R1);
    R1 = saved_r1;
    R2 = saved_r2;
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── gfx_QueueNext64ByteChunk_8028204 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 record_ptr_by_id(u32 record_id);
/* generated wrapper: data_getRecordPtrById_8028214 calls its typed function record_ptr_by_id directly (C values, no guest registers) */
static inline u32 call_data_getRecordPtrById_8028214(u32 record_id) {
    return record_ptr_by_id(record_id);
}

/* Field names are provisional: the callee's summary does not say what r4..r7 hold. */
typedef struct { u32 queue_slot, copy_type, queue_count, queue_tail; } call_QueueEightWordAlignedGFXTransfer_result_gfx_QueueNext64ByteChunk_8028204;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_gfx_QueueNext64ByteChunk_8028204 call_QueueEightWordAlignedGFXTransfer_gfx_QueueNext64ByteChunk_8028204(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_gfx_QueueNext64ByteChunk_8028204){ R4, R5, R6, R7 };
}

/* gfx_QueueNext64ByteChunk_8028204: 08028204-08028214 THUMB, bn6f asm03_0.s:4363.
 *
 * Queues a 64-byte graphics transfer for a record, then returns the advanced
 * destination address (dest + 0x40). The adapter reads the destination left
 * behind by the transfer call and advances it.
 * The two saved registers are restored to their entry values, matching the
 * original's pop. */

/* One chunk of a record's graphics data is 64 bytes. */
enum { GFX_CHUNK_BYTES_gfx_QueueNext64ByteChunk_8028204 = 0x40 };

/* Queue one 64-byte chunk of a record's graphics data.
 * Returns the record pointer. Caveat: the callee's contract does not list the
 * return register as an output, so the adapter's R0 is only the record pointer
 * if the transfer call leaves it unchanged. */
static u32 queue_next_64_byte_chunk(u32 record_id, u32 dest) {
    u32 record = call_data_getRecordPtrById_8028214(record_id);
    call_QueueEightWordAlignedGFXTransfer_gfx_QueueNext64ByteChunk_8028204(record, dest, GFX_CHUNK_BYTES_gfx_QueueNext64ByteChunk_8028204);
    return record;
}

/* Record id and transfer destination in; record pointer out in R0, and the
 * advanced destination (leftover destination + chunk size) in R1, with flags as ADDS. */
Next gfx_QueueNext64ByteChunk_8028204(void) {
    u32 saved_r2 = R2, saved_r3 = R3;
    R0 = queue_next_64_byte_chunk(R0, R1);
    u32 dest = R1;                  /* destination left behind by the transfer call */
    SET_FLAGS_ADD(dest, GFX_CHUNK_BYTES_gfx_QueueNext64ByteChunk_8028204);
    R1 = dest + GFX_CHUNK_BYTES_gfx_QueueNext64ByteChunk_8028204;
    R2 = saved_r2;
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── data_getRecordPtrById_8028214 ── */
/* Record ids 0x1B and 0x1C both map to the special record at byte_802A700.
 * Any other id at or above 0x1C is clamped to 0x1B. Each record is 0x40 bytes
 * into the table at dword_86E591C. */
#define RECORD_ID_SPECIAL_A  0x1B
#define RECORD_ID_SPECIAL_B  0x1C
#define RECORD_ID_LAST_TABLE 0x1B
#define RECORD_SIZE_SHIFT    6

u32 record_ptr_by_id(u32 record_id) {
    if (record_id == RECORD_ID_SPECIAL_A || record_id == RECORD_ID_SPECIAL_B)
        return A_byte_802A700;

    /* Signed compare, as the original's blt does. Ids below 0x1C keep their value. */
    if ((s32)record_id >= RECORD_ID_SPECIAL_B)
        record_id = RECORD_ID_LAST_TABLE;

    return (record_id << RECORD_SIZE_SHIFT) + A_dword_86E591C;
}

/* data_getRecordPtrById_8028214(r0 = record id) -> r0 = record pointer */
Next data_getRecordPtrById_8028214(void) {
    R0 = record_ptr_by_id(R0);
    RETURN_TO_CALLER();
}

/* ── sprite_clearObjVramEntry_8028238 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7; } call_gfx_QueueNextChunkedGfxTransfer_80281C4_result_sprite_clearObjVramEntry_8028238;
/* register form: generated wrapper: gfx_QueueNextChunkedGfxTransfer_80281C4 has no typed C interface yet */
static inline call_gfx_QueueNextChunkedGfxTransfer_80281C4_result_sprite_clearObjVramEntry_8028238 call_gfx_QueueNextChunkedGfxTransfer_80281C4_sprite_clearObjVramEntry_8028238(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(gfx_QueueNextChunkedGfxTransfer_80281C4);
    return (call_gfx_QueueNextChunkedGfxTransfer_80281C4_result_sprite_clearObjVramEntry_8028238){ R2, R4, R5, R6, R7 };
}

/* OBJ VRAM entries are 0xC0 bytes apart, starting at 0x6009C20. */
#define OBJ_VRAM_ENTRY_SIZE  0xC0u
#define OBJ_VRAM_ENTRY_BASE  0x6009C20u
/* Fixed argument passed as the first transfer parameter. */
#define OBJ_VRAM_CLEAR_ARG   0x1FFu

/* Queue the chunked transfer that clears OBJ VRAM entry `index`.
 * The callee's extra results (r4-r7) are left in place by the wrapper,
 * so nothing is returned here. */
void clear_obj_vram_entry(u32 index) {
    u32 entry_addr = OBJ_VRAM_ENTRY_BASE + index * OBJ_VRAM_ENTRY_SIZE;
    call_gfx_QueueNextChunkedGfxTransfer_80281C4_sprite_clearObjVramEntry_8028238(OBJ_VRAM_CLEAR_ARG, entry_addr);
}

/* sprite_clearObjVramEntry_8028238(r0 = entry index) */
Next sprite_clearObjVramEntry_8028238(void) {
    clear_obj_vram_entry(R0);
    RETURN_TO_CALLER();
}

/* ── battle_customScreenReloadFromChipEntries_8028250 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_getLocOfActiveChips_8027E1C_result_battle_customScreenReloadFromChipEntries_8028250;
/* register form: generated wrapper: getLocOfActiveChips_8027E1C has no typed C interface yet */
static inline call_getLocOfActiveChips_8027E1C_result_battle_customScreenReloadFromChipEntries_8028250 call_getLocOfActiveChips_8027E1C_battle_customScreenReloadFromChipEntries_8028250(u32 r0) {
    R0 = r0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return (call_getLocOfActiveChips_8027E1C_result_battle_customScreenReloadFromChipEntries_8028250){ R0 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_bg_ReloadTileBlock3Screen_80283B0_result;
/* register form: generated wrapper: bg_ReloadTileBlock3Screen_80283B0 has no typed C interface yet */
static inline call_bg_ReloadTileBlock3Screen_80283B0_result call_bg_ReloadTileBlock3Screen_80283B0(void) {
    GUEST_CALL(bg_ReloadTileBlock3Screen_80283B0);
    return (call_bg_ReloadTileBlock3Screen_80283B0_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; bool c, v; } call_sub_80283C8_result;
/* register form: generated wrapper: recolorActiveChipIcons_80283C8 has no typed C interface yet */
static inline call_sub_80283C8_result call_sub_80283C8(void) {
    GUEST_CALL(recolorActiveChipIcons_80283C8);
    return (call_sub_80283C8_result){ R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: the chip handler is called through its code address
 * (mov lr, pc; bx r0). It takes r0 = its address, r1 = VRAM destination,
 * r2 = handler table base, r4 = chip entry, r7 = entries left. The original
 * reloads r1, r4 and r7 after the call, so they are read back into the
 * caller's locals. */
static void call_chip_handler(u32 handler, u32 *vram, u32 *entry, u32 *left) {
    R0 = handler;
    R1 = *vram;
    R2 = A_off_8028370;
    R4 = *entry;
    R7 = *left;
    GUEST_CALL_ADDR(handler);
    *vram = R1;
    *entry = R4;
    *left = R7;
}

/* Runs the handler for each of the 12 active chip entries (12 bytes each; the
 * first byte selects the handler), then reloads the BG tile block. The final
 * wrapper call leaves its r1-r3 and flags in place for the caller. */
static void reload_custom_screen_from_chip_entries(u32 selector) {
    u32 entry = call_getLocOfActiveChips_8027E1C_battle_customScreenReloadFromChipEntries_8028250(0).r0;
    u32 vram = 0x6009C20;
    u32 left = 12;

    while (left != 0) {
        u32 handler = off_8028370[LD8(entry)];
        call_chip_handler(handler, &vram, &entry, &left);
        entry += 12;
        left -= 1;
    }

    if (selector != 0)
        call_sub_80283C8();
    else
        call_bg_ReloadTileBlock3Screen_80283B0();
}

/* r0 = selector. The original pops r4-r7 on exit, so they are restored to
 * their entry values here. Outputs r1-r3 and the flags are left by the final
 * wrapper call. */
Next battle_customScreenReloadFromChipEntries_8028250(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    reload_custom_screen_from_chip_entries(R0);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── chipSelect_QueueEntryIconGfx_8028284 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_getChipID_802A54E_result_chipSelect_QueueEntryIconGfx_8028284;
/* register form: generated wrapper: getChipID_802A54E has no typed C interface yet */
static inline call_getChipID_802A54E_result_chipSelect_QueueEntryIconGfx_8028284 call_getChipID_802A54E_chipSelect_QueueEntryIconGfx_8028284(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChipID_802A54E);
    return (call_getChipID_802A54E_result_chipSelect_QueueEntryIconGfx_8028284){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_gfx_QueueNextChunkedGfxTransfer_80281C4_result_chipSelect_QueueEntryIconGfx_8028284;
/* register form: generated wrapper: gfx_QueueNextChunkedGfxTransfer_80281C4 has no typed C interface yet */
static inline call_gfx_QueueNextChunkedGfxTransfer_80281C4_result_chipSelect_QueueEntryIconGfx_8028284 call_gfx_QueueNextChunkedGfxTransfer_80281C4_chipSelect_QueueEntryIconGfx_8028284(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(gfx_QueueNextChunkedGfxTransfer_80281C4);
    return (call_gfx_QueueNextChunkedGfxTransfer_80281C4_result_chipSelect_QueueEntryIconGfx_8028284){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r5, r6, r7; bool z, n, c, v; } call_gfx_QueueNext64ByteChunk_8028204_result_chipSelect_QueueEntryIconGfx_8028284;
/* register form: generated wrapper: gfx_QueueNext64ByteChunk_8028204 has no typed C interface yet */
static inline call_gfx_QueueNext64ByteChunk_8028204_result_chipSelect_QueueEntryIconGfx_8028284 call_gfx_QueueNext64ByteChunk_8028204_chipSelect_QueueEntryIconGfx_8028284(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(gfx_QueueNext64ByteChunk_8028204);
    return (call_gfx_QueueNext64ByteChunk_8028204_result_chipSelect_QueueEntryIconGfx_8028284){ R0, R1, R2, R3, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* chipSelect_QueueEntryIconGfx_8028284: 08028284-080282AC THUMB, bn6f asm03_0.s:4458 */

#define CHIP_ICON_FIXED_INDEX 0x1FF   /* icon index used for entries of type 2 */

typedef struct {
    u32 r1;
    u32 r3;
    u32 r4;
    u32 r7;
} ChipIconQueueRegs;

/* The entry holds a pointer at offset 8, and that pointer refers to a halfword chip ID. */
static u32 entry_chip_id(Rec_entry_chip_id_entry *entry) {
    return *entry->unk_08;
}

/* Queue the chunked graphics for one chip-select entry's icon.
 * r1 is passed through unless the chip lookup replaces it; the entry (r4) is preserved. */
static ChipIconQueueRegs queue_entry_icon_gfx(u32 r1, Rec_entry_chip_id_entry *entry) {
    u32 icon_index;
    u32 chunk_r1 = r1;
    ChipIconQueueRegs out;

    /* Type-2 entries use a fixed icon index; others look it up from their chip ID. */
    if (entry->unk_07 == 2) {
        icon_index = CHIP_ICON_FIXED_INDEX;
    } else {
        call_getChipID_802A54E_result_chipSelect_QueueEntryIconGfx_8028284 chip = call_getChipID_802A54E_chipSelect_QueueEntryIconGfx_8028284(entry_chip_id(entry));
        icon_index = chip.r0;
        chunk_r1 = chip.r1;
    }
    call_gfx_QueueNextChunkedGfxTransfer_80281C4_chipSelect_QueueEntryIconGfx_8028284(icon_index, chunk_r1);

    /* Second lookup: the upper bits of the chip ID select the 64-byte chunk. */
    {
        call_getChipID_802A54E_result_chipSelect_QueueEntryIconGfx_8028284 chip = call_getChipID_802A54E_chipSelect_QueueEntryIconGfx_8028284(entry_chip_id(entry));
        call_gfx_QueueNext64ByteChunk_8028204_result_chipSelect_QueueEntryIconGfx_8028284 tail =
            call_gfx_QueueNext64ByteChunk_8028204_chipSelect_QueueEntryIconGfx_8028284(chip.r0 >> 9, chip.r1);
        out.r1 = tail.r1;
        out.r3 = tail.r3;
        out.r4 = (uintptr_t)entry;
        out.r7 = tail.r7;
    }
    return out;
}

/* chipSelect_QueueEntryIconGfx_8028284(r1, r4 = entry) -> r1 r3 r4 r7 */
Next chipSelect_QueueEntryIconGfx_8028284(void) {
    ChipIconQueueRegs out = queue_entry_icon_gfx(R1, G(Rec_entry_chip_id_entry, R4));
    R1 = out.r1;
    R3 = out.r3;
    R4 = out.r4;
    R7 = out.r7;
    RETURN_TO_CALLER();
}

/* ── nullsub_14 ── */
/* nullsub_14 (080282AC): does nothing. Callers use it as an empty hook. */
static void null_hook(void) {
}

/* nullsub_14(lr) -> (none). Returns straight to the caller. */
Next nullsub_14(void) {
    null_hook();
    RETURN_TO_CALLER();
}

/* ── battle_queueGfxVariant ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
#define GFX_VARIANT_BYTES 0x100   /* one graphics variant: 0x100 bytes of tiles */

typedef struct {
    u32 queue_entry_ptr;   /* was r3: transfer queue entry the copy was placed in */
    u32 queue_next;        /* was r4: queue position after the copy was added */
    u32 queue_flags;       /* was r5 */
    u32 queue_index;       /* was r6 */
    u32 queue_state;       /* was r7 */
    bool z, n, c, v;
} call_QueueEightWordAlignedGFXTransfer_result_battle_queueGfxVariant;

/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_battle_queueGfxVariant call_QueueEightWordAlignedGFXTransfer_battle_queueGfxVariant(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_battle_queueGfxVariant){ R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_queueGfxVariant (0x080282AE)
 * Queues a 0x100-byte graphics transfer for a battle object. The source is
 * byte_86E79CC, or byte_86E79CC plus one variant when the object's Param4
 * field is nonzero (the object uses the second variant of the graphics).
 * Everything except the source selection is delegated to
 * QueueEightWordAlignedGFXTransfer, whose queue results and flags are the
 * outputs of this function as well. */
static call_QueueEightWordAlignedGFXTransfer_result_battle_queueGfxVariant queue_battle_gfx(u32 dest, BattleObject *object) {
    u32 src = A_byte_86E79CC;

    if (object->Param4 != 0)
        src += GFX_VARIANT_BYTES;

    return call_QueueEightWordAlignedGFXTransfer_battle_queueGfxVariant(src, dest, GFX_VARIANT_BYTES);
}

/* battle_queueGfxVariant(dest, battle object, lr) -> queue results (+ nz c v) */
Next battle_queueGfxVariant(void) {
    call_QueueEightWordAlignedGFXTransfer_result_battle_queueGfxVariant queued = queue_battle_gfx(R1, G(BattleObject, R4));

    R3 = queued.queue_entry_ptr;
    R4 = queued.queue_next;
    R7 = queued.queue_state;
    /* nz/c/v are whatever QueueEightWordAlignedGFXTransfer left behind; the
     * wrapper call above already produced them, so nothing to set here. */
    RETURN_TO_CALLER();
}

/* ── sub_80282C2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; bool z, n, c, v; } call_QueueEightWordAlignedGFXTransfer_result_sub_80282C2;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_sub_80282C2 call_QueueEightWordAlignedGFXTransfer_sub_80282C2(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_sub_80282C2){ R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Queue a 0x100-byte GFX transfer from byte_86E79CC + 0x200 into dest.
 * The original's r0 and r2 are scratch; the callee's r3-r7 and flags are left as the callee set them. */
#define GFX_TRANSFER_SRC  (A_byte_86E79CC + 0x200u)
#define GFX_TRANSFER_SIZE 0x100u

static void queue_gfx_transfer(u32 dest) {
    call_QueueEightWordAlignedGFXTransfer_sub_80282C2(GFX_TRANSFER_SRC, dest, GFX_TRANSFER_SIZE);
}

/* sub_80282C2(r1 = dest) -> (tail-returns to lr) */
Next sub_80282C2(void) {
    queue_gfx_transfer(R1);
    RETURN_TO_CALLER();
}

/* ── queueIndexedGfxChunk ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; } call_QueueEightWordAlignedGFXTransfer_result_queueIndexedGfxChunk;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_queueIndexedGfxChunk call_QueueEightWordAlignedGFXTransfer_queueIndexedGfxChunk(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_queueIndexedGfxChunk){ R3, R4, R5, R6, R7 };
}

#define GFX_CHUNK_SIZE     0x180
#define HALF_CHUNK_SIZE    0xC0
#define OWNER_GFX_CHUNK_ID 7    /* byte in the caller's struct selecting the chunk */

/* Queue the owner's battle graphics chunk for transfer to dest.
 * Returns the destination just past the chunk, ready for the next one. */
static u32 queue_indexed_gfx_chunk_queueIndexedGfxChunk(Rec_queue_indexed_gfx_chunk_queueIndexedGfxChunk_owner *owner, u32 dest) {
    u32 chunk_id = owner->unk_07;
    u32 src = A_IndexedBattleGfxChunks + chunk_id * GFX_CHUNK_SIZE;

    call_QueueEightWordAlignedGFXTransfer_queueIndexedGfxChunk(src, dest, GFX_CHUNK_SIZE);
    return dest + GFX_CHUNK_SIZE;
}

/* queueIndexedGfxChunk(r4 = owner struct, r1 = destination) -> r1 = next destination */
Next queueIndexedGfxChunk(void) {
    R1 = queue_indexed_gfx_chunk_queueIndexedGfxChunk(G(Rec_queue_indexed_gfx_chunk_queueIndexedGfxChunk_owner, R4), R1);
    /* the original advances r1 in two 0xC0 steps; flags come from the second */
    SET_FLAGS_ADD(R1 - HALF_CHUNK_SIZE, HALF_CHUNK_SIZE);
    RETURN_TO_CALLER();
}

/* ── battle_queueChipIconGfx ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; } call_getChipID_802A54E_result_battle_queueChipIconGfx;
/* register form: generated wrapper: getChipID_802A54E has no typed C interface yet */
static inline call_getChipID_802A54E_result_battle_queueChipIconGfx call_getChipID_802A54E_battle_queueChipIconGfx(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChipID_802A54E);
    return (call_getChipID_802A54E_result_battle_queueChipIconGfx){ R0, R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_gfx_QueueNextChunkedGfxTransfer_80281C4_result_battle_queueChipIconGfx;
/* register form: generated wrapper: gfx_QueueNextChunkedGfxTransfer_80281C4 has no typed C interface yet */
static inline call_gfx_QueueNextChunkedGfxTransfer_80281C4_result_battle_queueChipIconGfx call_gfx_QueueNextChunkedGfxTransfer_80281C4_battle_queueChipIconGfx(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(gfx_QueueNextChunkedGfxTransfer_80281C4);
    return (call_gfx_QueueNextChunkedGfxTransfer_80281C4_result_battle_queueChipIconGfx){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_gfx_QueueNext64ByteChunk_8028204_result_battle_queueChipIconGfx;
/* register form: generated wrapper: gfx_QueueNext64ByteChunk_8028204 has no typed C interface yet */
static inline call_gfx_QueueNext64ByteChunk_8028204_result_battle_queueChipIconGfx call_gfx_QueueNext64ByteChunk_8028204_battle_queueChipIconGfx(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(gfx_QueueNext64ByteChunk_8028204);
    return (call_gfx_QueueNext64ByteChunk_8028204_result_battle_queueChipIconGfx){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Queue the graphics transfers that draw a chip's icon.
 * chip_slot: slot struct. Byte +7 is the slot state; the u16 chip ID is reached
 * through the pointer at +8. State 2 means no chip, so the first transfer uses
 * the fixed index 0x1FF instead of a chip-derived one.
 * transfer_param: passed through the transfer calls (the original's r1). */
static void queue_chip_icon_gfx(Rec_queue_chip_icon_gfx_chip_slot *chip_slot, u32 transfer_param) {
    u32 first_index;

    if (chip_slot->unk_07 == 2) {
        first_index = 0x1FF;
    } else {
        first_index = call_getChipID_802A54E_battle_queueChipIconGfx(*chip_slot->unk_08).r0;
    }

    /* First chunk: the wrapper's r1 result feeds the second transfer. */
    transfer_param = call_gfx_QueueNextChunkedGfxTransfer_80281C4_battle_queueChipIconGfx(first_index, transfer_param).r1;

    /* Second chunk: the chip's ID, shifted down by 9 to select the 64-byte block. */
    {
        u32 chip_id = call_getChipID_802A54E_battle_queueChipIconGfx(*chip_slot->unk_08).r0;
        call_gfx_QueueNext64ByteChunk_8028204_battle_queueChipIconGfx(chip_id >> 9, transfer_param);
    }
}

/* battle_queueChipIconGfx: 080282E8-0802830E THUMB, inputs r1 r4, no results in r0 */
Next battle_queueChipIconGfx(void) {
    queue_chip_icon_gfx(G(Rec_queue_chip_icon_gfx_chip_slot, R4), R1);
    RETURN_TO_CALLER();
}

/* ── battle_endActionSetup_8028310 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* Battle counter value that the end-of-action bookkeeping resets to. */
enum { BATTLE_COUNTER_RESET_VALUE = 0x1FF };

/* Scripted action that the end of a battle action fires. */
enum { END_OF_ACTION_SCRIPT_ACTION = 0x1D };

typedef struct { u32 next_dest, aux2, aux3, aux4, aux5, aux6, aux7; } call_gfx_QueueNextChunkedGfxTransfer_80281C4_result;
/* register form: generated wrapper: gfx_QueueNextChunkedGfxTransfer_80281C4 has no typed C interface yet */
static inline call_gfx_QueueNextChunkedGfxTransfer_80281C4_result call_gfx_QueueNextChunkedGfxTransfer_80281C4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(gfx_QueueNextChunkedGfxTransfer_80281C4);
    return (call_gfx_QueueNextChunkedGfxTransfer_80281C4_result){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 result, next_dest, aux2, aux3, aux4, aux5, aux6, aux7; bool zero, negative, carry, overflow; } call_gfx_QueueNext64ByteChunk_8028204_result;
/* register form: generated wrapper: gfx_QueueNext64ByteChunk_8028204 has no typed C interface yet */
static inline call_gfx_QueueNext64ByteChunk_8028204_result call_gfx_QueueNext64ByteChunk_8028204(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(gfx_QueueNext64ByteChunk_8028204);
    return (call_gfx_QueueNext64ByteChunk_8028204_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Queue the 0x1FF chunked transfer, then the 64-byte chunk that fires the end-of-action script.
 * The second transfer takes the destination pointer the first one left behind. */
static void battle_end_action_setup(u32 dest_ptr) {
    call_gfx_QueueNextChunkedGfxTransfer_80281C4_result first =
        call_gfx_QueueNextChunkedGfxTransfer_80281C4(BATTLE_COUNTER_RESET_VALUE, dest_ptr);
    call_gfx_QueueNext64ByteChunk_8028204(END_OF_ACTION_SCRIPT_ACTION, first.next_dest);
}

/* battle_endActionSetup_8028310: r1 in; r1 r3 r4 r7 are left by the callees. */
Next battle_endActionSetup_8028310(void) {
    battle_end_action_setup(R1);
    RETURN_TO_CALLER();
}

/* ── battle_loadGfxChunkBySelector_8028320 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 queueState, savedContext, savedObject, savedData, selector;
    bool z, n, c, v;
} call_QueueEightWordAlignedGFXTransfer_result_battle_loadGfxChunkBySelector_8028320;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_battle_loadGfxChunkBySelector_8028320 call_QueueEightWordAlignedGFXTransfer_battle_loadGfxChunkBySelector_8028320(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_battle_loadGfxChunkBySelector_8028320){ R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 destination, transferSize, remainingRows, savedContext, savedObject, savedData, selector;
} call_battle_loadGfxChunkBySelectorWithRows_802868C_result_battle_loadGfxChunkBySelector_8028320;
/* register form: generated wrapper: battle_loadGfxChunkBySelectorWithRows_802868C has no typed C interface yet */
static inline call_battle_loadGfxChunkBySelectorWithRows_802868C_result_battle_loadGfxChunkBySelector_8028320 call_battle_loadGfxChunkBySelectorWithRows_802868C_battle_loadGfxChunkBySelector_8028320(u32 r0, u32 r1, u32 r3) {
    R0 = r0;
    R1 = r1;
    R3 = r3;
    GUEST_CALL(battle_loadGfxChunkBySelectorWithRows_802868C);
    return (call_battle_loadGfxChunkBySelectorWithRows_802868C_result_battle_loadGfxChunkBySelector_8028320){ R1, R2, R3, R4, R5, R6, R7 };
}

enum {
    BATTLE_GFX_FIXED_CHUNK_OFFSET = 0x300,
    BATTLE_GFX_FIXED_CHUNK_SIZE = 0x100,
    BATTLE_GFX_ROW_COUNT = 3,
    BATTLE_GFX_ROW_SIZE = 0x40,
    BATTLE_GFX_ROWS_SIZE = BATTLE_GFX_ROW_COUNT * BATTLE_GFX_ROW_SIZE
};

/* Queue the fixed graphics chunk or load three rows from the graphics table. */
static u32 load_gfx_chunk_by_selector(u32 destination, u32 selector) {
    if (selector == 1) {
        call_QueueEightWordAlignedGFXTransfer_battle_loadGfxChunkBySelector_8028320(
            A_byte_86E79CC + BATTLE_GFX_FIXED_CHUNK_OFFSET,
            destination, BATTLE_GFX_FIXED_CHUNK_SIZE);
        return destination;
    }

    call_battle_loadGfxChunkBySelectorWithRows_802868C_result_battle_loadGfxChunkBySelector_8028320 rows =
        call_battle_loadGfxChunkBySelectorWithRows_802868C_battle_loadGfxChunkBySelector_8028320(
            A_byte_802A700, destination, BATTLE_GFX_ROW_COUNT);

    /* Advance another three rows past the destination returned by the loader. */
    return rows.destination + BATTLE_GFX_ROWS_SIZE;
}

/* battle_loadGfxChunkBySelector_8028320(r1 = destination, r7 = selector) -> r1 */
Next battle_loadGfxChunkBySelector_8028320(void) {
    R1 = load_gfx_chunk_by_selector(R1, R7);
    RETURN_TO_CALLER();
}

/* ── battle_queueIndexedGfxChunk ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7; } call_QueueEightWordAlignedGFXTransfer_result_battle_queueIndexedGfxChunk;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_battle_queueIndexedGfxChunk call_QueueEightWordAlignedGFXTransfer_battle_queueIndexedGfxChunk(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_battle_queueIndexedGfxChunk){ R3, R4, R5, R6, R7 };
}

/* Each indexed battle graphics chunk is 0x180 bytes of tile data. */
#define INDEXED_GFX_CHUNK_SIZE 0x180
/* Offset of the chunk index byte in the record passed in r4. */
#define GFX_RECORD_CHUNK_INDEX 7

/* Queue the record's graphics chunk for transfer to `dest`.
 * Returns the destination just past the chunk, ready for the next one. */
static u32 queue_indexed_gfx_chunk(Rec_queue_indexed_gfx_chunk_record *record, u32 dest) {
    u32 chunkIndex = record->unk_07;
    u32 src = A_battleIndexedGfxChunks_86E4D9C + chunkIndex * INDEXED_GFX_CHUNK_SIZE;

    call_QueueEightWordAlignedGFXTransfer_battle_queueIndexedGfxChunk(src, dest, INDEXED_GFX_CHUNK_SIZE);
    return dest + INDEXED_GFX_CHUNK_SIZE;
}

/* battle_queueIndexedGfxChunk(r1 = dest, r4 = record) -> r1 = next dest
 * (r3, r4 and r7 are left as the transfer-queueing call leaves them) */
Next battle_queueIndexedGfxChunk(void) {
    R1 = queue_indexed_gfx_chunk(G(Rec_queue_indexed_gfx_chunk_record, R4), R1);
    RETURN_TO_CALLER();
}

/* ── bg_ReloadTileBlock3Screen_80283B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: recolorActiveChipIcons_80283C8 has no typed C interface yet */
static inline void call_recolorActiveChipIcons_80283C8(void) {
    GUEST_CALL(recolorActiveChipIcons_80283C8);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_CopyBackgroundTiles_result;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result call_CopyBackgroundTiles(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Reload the tile block for the third background screen: clear the earlier
 * pass (recolorActiveChipIcons_80283C8), then copy a 15x6 block of tile ids starting at
 * tile block 3 into the background layer at (0, 13). The callee leaves r1-r3
 * and the C/V flags in place, so nothing is written back here. */
static void reload_tile_block3_screen(void) {
    enum {
        TILE_BLOCK_ROW = 0,
        TILE_BLOCK_COL = 0xD,
        TILE_BLOCK_32X32 = 3,
        TILE_BLOCK_ROWS = 0xF,
        TILE_BLOCK_COLS = 6,
    };

    call_recolorActiveChipIcons_80283C8();
    call_CopyBackgroundTiles(TILE_BLOCK_ROW, TILE_BLOCK_COL, TILE_BLOCK_32X32,
                             A_unk_2035186, TILE_BLOCK_ROWS, TILE_BLOCK_COLS);
}

/* bg_ReloadTileBlock3Screen_80283B0 (080283B0): no arguments. The original
 * pushes r4/r5 and pops them before returning, so the callee's use of r4/r5
 * as its size arguments must not leak out: save them on entry and restore
 * them before RETURN_TO_CALLER. r1-r3 and C/V are left by the callees. */
Next bg_ReloadTileBlock3Screen_80283B0(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    reload_tile_block3_screen();
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── recolorActiveChipIcons_80283C8 ── */
/* recolorActiveChipIcons_80283C8: set the sprite palettes of the ten active-chip (custom screen)
 * icons from each slot's kind byte.
 *
 * Kinds 1-3 keep whatever palette their icon already has; kind 0xA uses the
 * standard palette; kinds 0/6/7 pick between the standard and an alternate
 * palette via the flag byte at offset 7; any other kind uses a third palette.
 * The chosen palette goes into the top six bits of the four attribute
 * halfwords of the slot's icon sprites; the low ten bits are kept.
 *
 * The original leaves loop leftovers in r0/r1/r2 and callers may read them, so
 * they are reproduced exactly: r0 ends as the last value it held -- the last
 * stored attribute halfword, or the last slot's kind byte if that slot was
 * skipped -- r1 as 0x3FF once any icon was recolored (otherwise the leftover
 * r1 of getLocOfActiveChips), r2 as the last palette used, or 0 if the last
 * slot was skipped. */

#define ACTIVE_CHIP_SLOT_COUNT 10
#define ACTIVE_CHIP_STRIDE     0xC
#define ACTIVE_CHIP_KIND       0    /* slot's kind byte: selects the palette */
#define ACTIVE_CHIP_FLAG_BYTE  7    /* kinds 0/6/7 only: 1 picks the alternate palette */

#define ATTR_PALETTE_MASK      0x3FF /* low 10 bits of each attribute halfword are kept */

/* the four attribute halfwords per icon: two sprites, two halfwords each */
static const u8 iconAttrOffsets[4] = { 0x00, 0x02, 0x1E, 0x20 };

/* indices into the palette halfword table at byte_8028470: 0xB000, 0xC000, 0x9000 */
enum { PALETTE_STANDARD = 0, PALETTE_ALTERNATE = 1, PALETTE_OTHER = 2 };

/* register form: calls getLocOfActiveChips_8027E1C outside this file, which has no typed C interface yet */
static u32 active_chip_slots(u32 *leftoverR1) {
    R0 = 0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    *leftoverR1 = R1;           /* becomes our r1 output if no icon is recolored */
    return R0;
}

/* Register values recolorActiveChipIcons_80283C8 leaves behind for its caller. */
typedef struct {
    u32 lastAttrStored; /* r0: last stored attribute halfword, or the last
                           slot's kind byte if that slot was skipped */
    u32 attrMask;       /* r1: 0x3FF after the first recolor, otherwise the
                           leftover r1 of getLocOfActiveChips */
    u32 lastPalette;    /* r2: palette applied to the last slot, 0 if skipped */
} ChipIconPaletteResults;

static ChipIconPaletteResults recolor_active_chip_icons(void) {
    u32 leftoverR1;
    u32 chip = active_chip_slots(&leftoverR1);

    ChipIconPaletteResults out;
    out.lastAttrStored = chip;  /* r0 holds the chip-list pointer until the first kind read */
    out.attrMask = leftoverR1;  /* r1 keeps the callee's leftover until a recolor runs */
    out.lastPalette = 0;

    for (u32 slot = 0; slot < ACTIVE_CHIP_SLOT_COUNT; slot++, chip += ACTIVE_CHIP_STRIDE) {
        out.lastPalette = 0;        /* the original re-clears r2 at the top of every pass */

        u8 kind = LD8(chip + ACTIVE_CHIP_KIND);
        out.lastAttrStored = kind;  /* r0 now holds this slot's kind byte */

        if (kind == 1 || kind == 2 || kind == 3)
            continue;               /* these kinds keep the palette they already have */

        int paletteIndex;
        if (kind == 0xA) {
            paletteIndex = PALETTE_STANDARD;
        } else if (kind == 0 || kind == 6 || kind == 7) {
            paletteIndex = (LD8(chip + ACTIVE_CHIP_FLAG_BYTE) == 1)
                               ? PALETTE_ALTERNATE : PALETTE_STANDARD;
        } else {
            paletteIndex = PALETTE_OTHER;
        }
        u16 palette = byte_8028470[paletteIndex];

        u32 icon = off_802843C[slot]; /* this slot's icon sprites */
        for (int i = 0; i < 4; i++) {
            u16 *attr = G(u16, icon + iconAttrOffsets[i]);
            out.lastAttrStored = (*attr & ATTR_PALETTE_MASK) | palette;
            *attr = out.lastAttrStored;
        }
        out.attrMask = ATTR_PALETTE_MASK;
        out.lastPalette = palette;
    }

    return out;
}

Next recolorActiveChipIcons_80283C8(void) {
    ChipIconPaletteResults out = recolor_active_chip_icons();
    R0 = out.lastAttrStored;
    R1 = out.attrMask;
    R2 = out.lastPalette;
    SET_FLAGS_CMP(ACTIVE_CHIP_SLOT_COUNT, ACTIVE_CHIP_SLOT_COUNT); /* loop always finishes all ten slots */
    RETURN_TO_CALLER();
}

/* ── battleObject_runCustomScreenChipPickerEffect_8028476 ── */
/* battleObject_runCustomScreenChipPickerEffect_8028476 - run whatever is recorded as the "active" chip entry for the side
 * the given battle object fights on.  getLocOfActiveChips returns the side's
 * active-chip record; the record's first byte (the entry kind) picks the
 * handler.  That kind byte is also loaded into r1 before the dispatch, so it is
 * this function's r1 output whenever no handler runs (unknown kinds). */

/* Battle object byte at +7: the side (alliance) whose active chips to look up. */
#define BATTLEOBJ_SIDE 7

/* Offsets inside the active-chip record returned by getLocOfActiveChips. */
#define ACTIVE_REC_KIND    0 /* u8:  kind of active entry (dispatch below)      */
#define ACTIVE_REC_ID_DATA 8 /* u32*: record whose first u16 is a raw chip id */

/* register form: calls getLocOfActiveChips_8027E1C outside this file, which has no typed C
 * interface yet, then performs the original's follow-up "ldrb r1,[r0]": the kind byte is
 * loaded into guest r1, an output register the caller sees whenever no handler runs, so it
 * has to be written here rather than returned through C. */
static Rec_run_active_chip_rec *locate_active_chips(u32 side, u8 *kind) {
    R0 = side;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    *kind = LD8(R0);
    R1 = *kind;
    return G(Rec_run_active_chip_rec, R0);
}

/* register form: calls getChipID_802A54E outside this file, which has no typed C interface yet */
static u32 get_chip_id_sub_8028476(u32 raw_id, u8 kind) {
    R0 = raw_id;
    R1 = kind; /* the original still has the kind byte in r1 at this call */
    GUEST_CALL(getChipID_802A54E);
    return R0;
}

/* register form: calls battleObject_loadChipPanelGfx_80284E2 outside this file, which has no typed C interface yet */
static void activate_chip(u32 chip_id) {
    R0 = chip_id;
    /* r1 stays as getChipID left it, exactly as in the original's tail call */
    GUEST_CALL(battleObject_loadChipPanelGfx_80284E2);
}

/* register form: calls beastout_QueuePaletteGFXAndSheets_80286D4 outside this file, which has no typed C interface yet */
static void active_kind_1(u32 rec, u8 kind) {
    R0 = rec;
    R1 = kind;
    GUEST_CALL(beastout_QueuePaletteGFXAndSheets_80286D4);
}

/* register form: calls beastout_loadSelectionScreenChipUseGfx outside this file, which has no typed C interface yet */
static void active_kind_2(u32 rec, u8 kind) {
    R0 = rec;
    R1 = kind;
    GUEST_CALL(beastout_loadSelectionScreenChipUseGfx);
}

/* register form: calls beastout_loadCustomScreenGfx outside this file, which has no typed C interface yet */
static void active_kind_3(u32 rec, u8 kind) {
    R0 = rec;
    R1 = kind;
    GUEST_CALL(beastout_loadCustomScreenGfx);
}

/* register form: calls beastout_loadSelectionScreenGfx outside this file, which has no typed C interface yet */
static void active_kind_4_or_5(u32 rec, u8 kind) {
    R0 = rec;
    R1 = kind;
    GUEST_CALL(beastout_loadSelectionScreenGfx);
}

/* register form: calls battle_drawCustomChipPreview outside this file, which has no typed C interface yet */
static void active_kind_6_or_7(u32 raw_id, u8 kind) {
    R0 = raw_id;
    R1 = kind;
    GUEST_CALL(battle_drawCustomChipPreview);
}

/* register form: calls beastout_loadChipUseGfx outside this file, which has no typed C interface yet */
static void active_kind_8_or_9(u32 rec, u8 kind) {
    R0 = rec;
    R1 = kind;
    GUEST_CALL(beastout_loadChipUseGfx);
}

/* Dispatch on the active-chip record's kind byte.  Kind 0 is a plain chip: its
 * raw id is resolved to a real chip id and then activated.  Kinds 6/7 also
 * fetch the raw id but hand it over unresolved.  Every other known kind has
 * its own handler and receives the record itself; unknown kinds run nothing. */
static void run_active_chip(S20364C0 *object) {
    u8 kind;
    Rec_run_active_chip_rec *rec = locate_active_chips(object->ChipSelectCursorPos, &kind);

    switch (kind) {
    case 0:
        activate_chip(get_chip_id_sub_8028476(LD16(rec->unk_08), kind));
        break;
    case 1:
        active_kind_1((u32)(uintptr_t)rec, kind);
        break;
    case 2:
        active_kind_2((u32)(uintptr_t)rec, kind);
        break;
    case 3:
        active_kind_3((u32)(uintptr_t)rec, kind);
        break;
    case 4:
    case 5:
        active_kind_4_or_5((u32)(uintptr_t)rec, kind);
        break;
    case 6:
    case 7:
        active_kind_6_or_7(LD16(rec->unk_08), kind);
        break;
    case 8:
    case 9:
        active_kind_8_or_9((u32)(uintptr_t)rec, kind);
        break;
    default:
        /* Unknown kind: nothing runs and r1 keeps the kind byte that
         * locate_active_chips already wrote there, as in the original. */
        break;
    }
}

/* battleObject_runCustomScreenChipPickerEffect_8028476(r5 = battle object).  All outputs (r1-r12, lr) are whatever the
 * guest handlers left in the register file; the port computes none itself. */
Next battleObject_runCustomScreenChipPickerEffect_8028476(void) {
    run_active_chip(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_loadChipPanelGfx_80284E2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_chip_SelectNameTextTable_8027D10_result;
/* register form: generated wrapper: chip_SelectNameTextTable_8027D10 has no typed C interface yet */
static inline call_chip_SelectNameTextTable_8027D10_result call_chip_SelectNameTextTable_8027D10(u32 r0) {
    R0 = r0;
    GUEST_CALL(chip_SelectNameTextTable_8027D10);
    return (call_chip_SelectNameTextTable_8027D10_result){ R0, R1 };
}

typedef struct { u32 r8, r9; Toolkit *r10; u32 r11, r12; } call_renderTextGfx_8045F8C_result;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result call_renderTextGfx_8045F8C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result){ R8, R9, G(Toolkit, R10), R11, R12 };
}

typedef struct { u32 r0, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_chipEffectDispatcher_80109A4_result;
/* register form: generated wrapper: battle_chipEffectDispatcher_80109A4 has no typed C interface yet */
static inline call_battle_chipEffectDispatcher_80109A4_result call_battle_chipEffectDispatcher_80109A4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_chipEffectDispatcher_80109A4);
    return (call_battle_chipEffectDispatcher_80109A4_result){ R0, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { Rec_chip_panel_row_chip *r0; } call_getChip8021DA8_result;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result call_getChip8021DA8(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result){ G(Rec_chip_panel_row_chip, R0) };
}

typedef struct { u32 r4, r5, r6, r7; } call_QueueEightWordAlignedGFXTransfer_result_battleObject_loadChipPanelGfx_80284E2;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_battleObject_loadChipPanelGfx_80284E2 call_QueueEightWordAlignedGFXTransfer_battleObject_loadChipPanelGfx_80284E2(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_battleObject_loadChipPanelGfx_80284E2){ R4, R5, R6, R7 };
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_QueueWordAlignedGFXTransfer_result;
/* register form: generated wrapper: QueueWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueWordAlignedGFXTransfer_result call_QueueWordAlignedGFXTransfer(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueWordAlignedGFXTransfer);
    return (call_QueueWordAlignedGFXTransfer_result){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r2, r3, r7; } call_memory_bcdConvert_result;
/* register form: generated wrapper: memory_bcdConvert has no typed C interface yet */
static inline call_memory_bcdConvert_result call_memory_bcdConvert(u32 r0) {
    R0 = r0;
    GUEST_CALL(memory_bcdConvert);
    return (call_memory_bcdConvert_result){ R0, R2, R3, R7 };
}

typedef struct { u32 r0, r1; } call_countHexDigits_8000C5C_result;
/* register form: generated wrapper: countHexDigits_8000C5C has no typed C interface yet */
static inline call_countHexDigits_8000C5C_result call_countHexDigits_8000C5C(u32 r0) {
    R0 = r0;
    GUEST_CALL(countHexDigits_8000C5C);
    return (call_countHexDigits_8000C5C_result){ R0, R1 };
}

typedef struct { u32 r1, r2, r4, r5, r6, r7; } call_battle_loadGfxChunkBySelectorWithRows_802868C_result;
/* register form: generated wrapper: battle_loadGfxChunkBySelectorWithRows_802868C has no typed C interface yet */
static inline call_battle_loadGfxChunkBySelectorWithRows_802868C_result call_battle_loadGfxChunkBySelectorWithRows_802868C(u32 r0, u32 r1, u32 r3) {
    R0 = r0;
    R1 = r1;
    R3 = r3;
    GUEST_CALL(battle_loadGfxChunkBySelectorWithRows_802868C);
    return (call_battle_loadGfxChunkBySelectorWithRows_802868C_result){ R1, R2, R4, R5, R6, R7 };
}

/* battleObject_loadChipPanelGfx_80284E2 (0x080284E2): queue the graphics for one chip panel.
 * Entry: r0 = chip id (low 9 bits select the chip), r4-r7 and r10 = battle toolkit.
 * Exit: r3 = 0, r4-r7 as on entry, r2 and r8-r12 as the last callee left them. */

#define CHIP_PANEL_NAME_VRAM        0x6009360  /* chip name text destination */
#define CHIP_PANEL_ICON_VRAM        0x6009560  /* chip icon destination */
#define CHIP_PANEL_ICON_BYTES       0x540
#define CHIP_PANEL_ATTR_VRAM_A      0x6009AA0
#define CHIP_PANEL_ATTR_VRAM_B      0x6009AE0
#define CHIP_PANEL_ROWS_VRAM        0x6009B60  /* digit-slot rows chunk destination */
#define CHIP_PANEL_DIGITS_VRAM      0x6009BE0  /* first digit tile destination (counts down) */
#define CHIP_PANEL_CHIP_ID_MASK     0x1FF
#define CHIP_PANEL_SPECIAL_ID       0x55       /* this chip always shows the fixed value 0xAAA */
#define CHIP_PANEL_SPECIAL_DISPLAY  0xAAA

#define CHIP_PANEL_OFF_ATTR         0x06       /* byte: attribute index */
#define CHIP_PANEL_OFF_KIND         0x07       /* byte: panel kind, 0..2 normal */
#define CHIP_PANEL_OFF_FLAGS        0x09       /* byte: flag bits */
#define CHIP_PANEL_OFF_GFX_MAIN     0x24       /* pointer: main graphics (0 = none) */
#define CHIP_PANEL_OFF_GFX_EXTRA    0x28       /* pointer: secondary graphics */

typedef struct {
    u32 r3, r4, r5, r6, r7;
} chip_panel_regs;

/* Panel frame row: 0 for kinds above 2, 3 when flag 0x20 is set, else the kind. */
static u32 chip_panel_row(Rec_chip_panel_row_chip *chip) {
    u32 kind = chip->unk_07;
    if (kind > 2)
        return 0;
    if (chip->unk_09 & 0x20)
        return 3;
    return kind;
}

static chip_panel_regs load_chip_panel_gfx(u32 chipArg, u32 entryR4, u32 entryR5,
                                           u32 entryR6, u32 entryR7) {
    chip_panel_regs out;

    /* Chip name text */
    call_chip_SelectNameTextTable_8027D10_result nameText =
        call_chip_SelectNameTextTable_8027D10(chipArg);
    call_renderTextGfx_8045F8C_result rendered = call_renderTextGfx_8045F8C(
        nameText.r0, nameText.r1, A_byte_203C4E0, CHIP_PANEL_NAME_VRAM,
        8, 1, A_dword_86B7AE0, 8);
    Toolkit *toolkit = rendered.r10;

    /* Chip data and the value that drives the digits */
    u32 chipId = chipArg & CHIP_PANEL_CHIP_ID_MASK;
    BattleState *battleState = G(BattleState, G(Toolkit, toolkit)->BattleStatePtr);
    u32 playerSide = battleState->PlayerSide;
    u32 effectResult = call_battle_chipEffectDispatcher_80109A4(chipId, playerSide).r0;
    u32 chip = (u32)(uintptr_t)call_getChip8021DA8(chipId).r0;

    /* Chip icon, only when the chip has main graphics */
    u32 mainGfx = LD32(chip + CHIP_PANEL_OFF_GFX_MAIN);
    if (mainGfx != 0) {
        call_QueueEightWordAlignedGFXTransfer_battleObject_loadChipPanelGfx_80284E2(mainGfx, CHIP_PANEL_ICON_VRAM,
                                              CHIP_PANEL_ICON_BYTES);
        call_QueueEightWordAlignedGFXTransfer_battleObject_loadChipPanelGfx_80284E2(LD32(chip + CHIP_PANEL_OFF_GFX_EXTRA),
                                              A_unk_3001AA0, 0x20);
    }

    /* Panel frame row */
    call_QueueEightWordAlignedGFXTransfer_battleObject_loadChipPanelGfx_80284E2(chip_panel_row(G(Rec_chip_panel_row_chip, chip)) * 0x20 + A_chipPanelGfxRows_86E587C,
                                          A_iGfxTransferBuffer, 0x20);

    /* Tiles selected by the chip id (index 0x1C is clamped to 0x1B) */
    u32 idx = chipArg >> 9;
    if (idx == 0x1C)
        idx = 0x1B;
    call_QueueEightWordAlignedGFXTransfer_battleObject_loadChipPanelGfx_80284E2(idx * 0x40 + A_chipPanelGfxTable_86E2E98,
                                          CHIP_PANEL_ATTR_VRAM_A, 0x40);

    /* Tiles selected by the attribute index */
    u32 flagsMasked = LD8(chip + CHIP_PANEL_OFF_FLAGS) & 0x12;
    u32 attr = LD8(chip + CHIP_PANEL_OFF_ATTR);
    call_QueueEightWordAlignedGFXTransfer_battleObject_loadChipPanelGfx_80284E2(attr * 0x80 + A_chipPanelGfxVariants_86E3598,
                                          CHIP_PANEL_ATTR_VRAM_B, 0x80);
    call_QueueWordAlignedGFXTransfer(attr * 0xC + A_chipAttrPanelTiles_86E3B18, A_unk_3001AD4, 0xC);

    /* Power digits: the nibbles to draw (lowest first) and how many */
    u32 nibbles = 0;
    u32 digitCount = 0;
    if (flagsMasked != 0) {
        if (chipArg == CHIP_PANEL_SPECIAL_ID) {
            nibbles = CHIP_PANEL_SPECIAL_DISPLAY;
            digitCount = 3;
        } else {
            nibbles = call_memory_bcdConvert(effectResult).r0;
            digitCount = call_countHexDigits_8000C5C(nibbles).r0;
        }
    }

    /* Load the panel chunk for the digit slots not in use (none when all 3 are used).
     * The chunk loader keeps the nibble value, so nibbles is unchanged. */
    u32 unusedSlots = 3 - digitCount;
    if (unusedSlots != 0)
        call_battle_loadGfxChunkBySelectorWithRows_802868C(A_byte_802A6C0,
                                                           CHIP_PANEL_ROWS_VRAM,
                                                           unusedSlots);

    /* One tile per digit, destinations counting down by 0x40 */
    u32 digitDest = CHIP_PANEL_DIGITS_VRAM;
    for (u32 i = 0; i < digitCount; i++) {
        u32 digit = nibbles & 0xF;
        nibbles >>= 4;
        call_QueueEightWordAlignedGFXTransfer_battleObject_loadChipPanelGfx_80284E2(digit * 0x40 + A_battleNumberDigitTiles_86E411C,
                                              digitDest, 0x40);
        digitDest -= 0x40;
    }

    /* The original ends with r3 = 0 and restores r4-r7 from the entry values */
    out.r3 = 0;
    out.r4 = entryR4;
    out.r5 = entryR5;
    out.r6 = entryR6;
    out.r7 = entryR7;
    return out;
}

Next battleObject_loadChipPanelGfx_80284E2(void) {
    chip_panel_regs regs = load_chip_panel_gfx(R0, R4, R5, R6, R7);
    R3 = regs.r3;
    R4 = regs.r4;
    R5 = regs.r5;
    R6 = regs.r6;
    R7 = regs.r7;
    RETURN_TO_CALLER();
}

/* ── battle_drawCustomChipPreview ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NameTextTableSelection select_name_text_table(u32 chip_id);
typedef struct { u32 text_table; u32 index; } call_chip_SelectNameTextTable_8027D10_result_battle_drawCustomChipPreview;
/* generated wrapper: chip_SelectNameTextTable_8027D10 calls its typed function select_name_text_table directly (C values, no guest registers) */
static inline call_chip_SelectNameTextTable_8027D10_result_battle_drawCustomChipPreview call_chip_SelectNameTextTable_8027D10_battle_drawCustomChipPreview(u32 chip_id) {
    NameTextTableSelection result = select_name_text_table(chip_id);
    return (call_chip_SelectNameTextTable_8027D10_result_battle_drawCustomChipPreview){ result.text_table, result.index };
}

typedef struct { u32 r8, r9, r10, r11, r12; } call_renderTextGfx_8045F8C_result_battle_drawCustomChipPreview;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_battle_drawCustomChipPreview call_renderTextGfx_8045F8C_battle_drawCustomChipPreview(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_battle_drawCustomChipPreview){ R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r2; } call_getChip8021DA8_result_battle_drawCustomChipPreview;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result_battle_drawCustomChipPreview call_getChip8021DA8_battle_drawCustomChipPreview(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result_battle_drawCustomChipPreview){ R0, R2 };
}

typedef struct { u32 r4, r5, r6, r7; } call_QueueEightWordAlignedGFXTransfer_result_battle_drawCustomChipPreview;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_battle_drawCustomChipPreview call_QueueEightWordAlignedGFXTransfer_battle_drawCustomChipPreview(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_battle_drawCustomChipPreview){ R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r5, r6, r7; } call_beastout_LoadSelectionScreenSpriteSheets_802869E_result;
/* register form: generated wrapper: beastout_LoadSelectionScreenSpriteSheets_802869E has no typed C interface yet */
static inline call_beastout_LoadSelectionScreenSpriteSheets_802869E_result call_beastout_LoadSelectionScreenSpriteSheets_802869E_battle_drawCustomChipPreview(void) {
    GUEST_CALL(beastout_LoadSelectionScreenSpriteSheets_802869E);
    return (call_beastout_LoadSelectionScreenSpriteSheets_802869E_result){ R2, R3, R5, R6, R7 };
}

/* battle_drawCustomChipPreview: 080285FE-0802868C THUMB, bn6f asm03_0.s:5067
 * Draws the custom chip preview: renders the chip's name text, queues the chip's
 * graphics if it has any, then loads the selection screen sprite sheets.
 * Only the low 9 bits of the chip index select the chip.
 * The original saves r4-r7 around its calls and restores them, so they are
 * passed in and returned unchanged. */
typedef struct {
    u32 r4, r5, r6, r7;
} preserved_r4_r7;

static preserved_r4_r7 draw_custom_chip_preview(u32 chip_index, preserved_r4_r7 saved) {
    /* Look up the name text for this chip, then render it with the
     * layout parameters the original passes. */
    call_chip_SelectNameTextTable_8027D10_result_battle_drawCustomChipPreview name_text =
        call_chip_SelectNameTextTable_8027D10_battle_drawCustomChipPreview(chip_index);
    call_renderTextGfx_8045F8C_battle_drawCustomChipPreview(name_text.text_table, name_text.index,
                               A_byte_203C4E0, 0x6009360,
                               8, 1, A_dword_86B7AE0, 8);

    /* Queue the chip's graphics when the chip data has them.
     * Chip data: +0x24 = main graphics source, +0x28 = secondary graphics source. */
    u32 chip = call_getChip8021DA8_battle_drawCustomChipPreview(chip_index & 0x1FF).r0;
    u32 graphics_src = LD32(chip + 0x24);
    if (graphics_src != 0) {
        call_QueueEightWordAlignedGFXTransfer_battle_drawCustomChipPreview(graphics_src, 0x6009560, 0x540);
        call_QueueEightWordAlignedGFXTransfer_battle_drawCustomChipPreview(LD32(chip + 0x28), A_unk_3001AA0, 0x20);
    }

    /* Load the selection screen sprite sheets (always). */
    call_beastout_LoadSelectionScreenSpriteSheets_802869E_battle_drawCustomChipPreview();

    return saved;
}

/* Thin adapter: r0 = chip index. r4-r7 are read before any callee runs and
 * written back afterwards, as the original's push/pop does. */
Next battle_drawCustomChipPreview(void) {
    preserved_r4_r7 saved = { R4, R5, R6, R7 };
    saved = draw_custom_chip_preview(R0, saved);
    R4 = saved.r4;
    R5 = saved.r5;
    R6 = saved.r6;
    R7 = saved.r7;
    RETURN_TO_CALLER();
}

/* ── battle_loadGfxChunkBySelectorWithRows_802868C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_QueueEightWordAlignedGFXTransfer_result_battle_loadGfxChunkBySelectorWithRows_802868C;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_battle_loadGfxChunkBySelectorWithRows_802868C call_QueueEightWordAlignedGFXTransfer_battle_loadGfxChunkBySelectorWithRows_802868C(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_battle_loadGfxChunkBySelectorWithRows_802868C){ R4, R5, R6, R7 };
}

/* Bytes per transfer, also the step between destination rows */
#define GFX_ROW_BYTES 0x40

/* Queue the same 0x40-byte graphics row `rowCount` times, to consecutive
 * destinations. The count is tested after each transfer, so it must be nonzero. */
void queue_repeated_gfx_row(u32 src, u32 dest, u32 rowCount) {
    do {
        call_QueueEightWordAlignedGFXTransfer_battle_loadGfxChunkBySelectorWithRows_802868C(src, dest, GFX_ROW_BYTES);
        dest += GFX_ROW_BYTES;
    } while (--rowCount != 0);
}

/* battle_loadGfxChunkBySelectorWithRows_802868C(r0 = source, r1 = destination, r3 = row count)
 * r0-r3 come back unchanged. */
Next battle_loadGfxChunkBySelectorWithRows_802868C(void) {
    u32 src = R0, dest = R1, entryR2 = R2, rowCount = R3;
    queue_repeated_gfx_row(src, dest, rowCount);
    R0 = src;       /* the transfer calls overwrite these; restore them */
    R1 = dest;
    R2 = entryR2;
    R3 = rowCount;
    RETURN_TO_CALLER();
}

/* ── beastout_LoadSelectionScreenSpriteSheets_802869E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 dest_end;        /* destination after the last chunk: advanced by 0x40 per chunk */
    u32 loop_count_left; /* r2: loop counter left over after the copy */
    u32 rom_src_end;     /* r3: ROM source position after the copy */
    u32 scratch_a;       /* r4: callee scratch, the caller does not use it */
    u32 scratch_b;       /* r5: callee scratch, the caller does not use it */
    u32 scratch_c;       /* r6: callee scratch, the caller does not use it */
    u32 scratch_d;       /* r7: callee scratch, the caller does not use it */
} call_battle_loadGfxChunkBySelectorWithRows_802868C_result_beastout_LoadSelectionScreenSpriteSheets_802869E;
/* register form: generated wrapper: battle_loadGfxChunkBySelectorWithRows_802868C has no typed C interface yet */
static inline call_battle_loadGfxChunkBySelectorWithRows_802868C_result_beastout_LoadSelectionScreenSpriteSheets_802869E call_battle_loadGfxChunkBySelectorWithRows_802868C_beastout_LoadSelectionScreenSpriteSheets_802869E(u32 r0, u32 r1, u32 r3) {
    R0 = r0;
    R1 = r1;
    R3 = r3;
    GUEST_CALL(battle_loadGfxChunkBySelectorWithRows_802868C);
    return (call_battle_loadGfxChunkBySelectorWithRows_802868C_result_beastout_LoadSelectionScreenSpriteSheets_802869E){ R1, R2, R3, R4, R5, R6, R7 };
}

/* Sprite-sheet VRAM destinations for the battle selection screen. */
#define SELECTION_SHEET_VRAM_1 0x6009AA0
#define SELECTION_SHEET_VRAM_2 0x6009AE0
#define SELECTION_SHEET_VRAM_3 0x6009B60

/* Selector row count for each selection-screen sprite sheet. */
enum {
    SELECTION_SHEET_1_SELECTOR_ROWS = 1,
    SELECTION_SHEET_2_SELECTOR_ROWS = 2,
    SELECTION_SHEET_3_SELECTOR_ROWS = 3,
};

/* Load the three selection-screen sprite sheets, each with its own selector row count.
 * The wrapper leaves the callee's final r2..r7 in the guest registers, so nothing is returned. */
void load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E(void) {
    call_battle_loadGfxChunkBySelectorWithRows_802868C_beastout_LoadSelectionScreenSpriteSheets_802869E(A_byte_802A6C0, SELECTION_SHEET_VRAM_1, SELECTION_SHEET_1_SELECTOR_ROWS);
    call_battle_loadGfxChunkBySelectorWithRows_802868C_beastout_LoadSelectionScreenSpriteSheets_802869E(A_byte_802A680, SELECTION_SHEET_VRAM_2, SELECTION_SHEET_2_SELECTOR_ROWS);
    call_battle_loadGfxChunkBySelectorWithRows_802868C_beastout_LoadSelectionScreenSpriteSheets_802869E(A_byte_802A6C0, SELECTION_SHEET_VRAM_3, SELECTION_SHEET_3_SELECTOR_ROWS);
}

/* beastout_LoadSelectionScreenSpriteSheets_802869E: 0802869E-080286D4 THUMB, bn6f asm03_0.s:5059
 * inputs: lr; outputs: r2 r3 r4 r5 r6 r7; preserved: r2 r4 r5 r6 r7 */
Next beastout_LoadSelectionScreenSpriteSheets_802869E(void) {
    load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E();
    RETURN_TO_CALLER();
}

/* ── beastout_QueuePaletteGFXAndSheets_80286D4 ── */
void load_one_sprite_tile_row(void);
/* generated wrapper: loadOneSpriteTileRow_80287D2 calls its typed function load_one_sprite_tile_row directly (C values, no guest registers) */
static inline void call_sub_80287D2(void) {
    load_one_sprite_tile_row();
}

/* register form: calls QueueEightWordAlignedGFXTransfer outside this file, which has no typed C interface yet */
static void queue_gfx(u32 src, u32 dest, u32 size) {
    R0 = src;
    R1 = dest;
    R2 = size;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
}

void load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E(void);
/* generated wrapper: beastout_LoadSelectionScreenSpriteSheets_802869E calls its typed function load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E directly (C values, no guest registers) */
static inline void call_load_selection_screen_sprite_sheets(void) {
    load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E();
}

/* Queue two DMA tile transfers (map + tileset) selected by a palette index in the
 * battle state's alliance field, then load the selection-screen sprite sheets. */
static void do_palette_gfx_and_sheets(S20364C0 *state) {
    call_sub_80287D2();
    u32 idx = (state->NumChipsSelected != 0) ? 4 : 0;
    u32 gfx_src = off_8028708[idx / sizeof(*off_8028708)];
    queue_gfx(gfx_src, 0x6009560, 0x540);
    u32 tileset_src = off_8028714[idx / sizeof(*off_8028714)];
    queue_gfx(tileset_src, A_unk_3001AA0, 0x20);
    call_load_selection_screen_sprite_sheets();
}

Next beastout_QueuePaletteGFXAndSheets_80286D4(void) {
    do_palette_gfx_and_sheets(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── beastout_loadSelectionScreenChipUseGfx ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void load_one_sprite_tile_row(void);
/* generated wrapper: loadOneSpriteTileRow_80287D2 calls its typed function load_one_sprite_tile_row directly (C values, no guest registers) */
static inline void call_loadOneSpriteTileRow_80287D2(void) {
    load_one_sprite_tile_row();
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_QueueEightWordAlignedGFXTransfer_result_beastout_loadSelectionScreenChipUseGfx;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_beastout_loadSelectionScreenChipUseGfx call_QueueEightWordAlignedGFXTransfer_beastout_loadSelectionScreenChipUseGfx(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_beastout_loadSelectionScreenChipUseGfx){ R3, R4, R5, R6, R7 };
}

typedef struct { Rec_beastout_loadSelectionScreenChipUseGfx_typed_chipList *r0; } call_getLocOfActiveChips_8027E1C_result_beastout_loadSelectionScreenChipUseGfx;
/* register form: generated wrapper: getLocOfActiveChips_8027E1C has no typed C interface yet */
static inline call_getLocOfActiveChips_8027E1C_result_beastout_loadSelectionScreenChipUseGfx call_getLocOfActiveChips_8027E1C_beastout_loadSelectionScreenChipUseGfx(u32 r0) {
    R0 = r0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return (call_getLocOfActiveChips_8027E1C_result_beastout_loadSelectionScreenChipUseGfx){ G(Rec_beastout_loadSelectionScreenChipUseGfx_typed_chipList, R0) };
}

void load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E(void);
/* generated wrapper: beastout_LoadSelectionScreenSpriteSheets_802869E calls its typed function load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E directly (C values, no guest registers) */
static inline void call_beastout_LoadSelectionScreenSpriteSheets_802869E(void) {
    load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E();
}

/* Beast-out selection screen: load the chip-use graphics.
 *
 * The original queues two GFX DMA transfers and then reloads the
 * selection-screen sprite sheets:
 *   1. loadOneSpriteTileRow_80287D2 stages one tile row of chip-use art,
 *   2. that staged row is queued to the VRAM tile area at 0x6009560,
 *   3. the 0x20-byte icon sheet of the currently selected chip (slot 11 in
 *      the active-chip list, byte at +6 = chip index) is staged in IWRAM
 *      and queued as a second transfer,
 *   4. beastout_LoadSelectionScreenSpriteSheets_802869E finishes by
 *      reloading the sprite sheets.
 *
 * All of r2-r7 are left behind by the last callee, and the intermediates
 * flow through the guest registers the wrappers preserve, so the typed
 * function itself returns nothing.
 */
static void beastout_loadSelectionScreenChipUseGfx_typed(void) {
    /* Stage the chip-use tile row that gets transferred below. */
    call_loadOneSpriteTileRow_80287D2();

    /* Queue the staged tile row: src beastoutSelectionScreenChipUseGfx -> VRAM 0x6009560, 0x540 bytes. */
    call_QueueEightWordAlignedGFXTransfer_beastout_loadSelectionScreenChipUseGfx(A_beastoutSelectionScreenChipUseGfx, 0x6009560, 0x540);

    /* Look up the selected chip in the active-chip list (kind 0xB) and read
     * its index from offset 6; each icon sheet is 0x20 bytes. */
    Rec_beastout_loadSelectionScreenChipUseGfx_typed_chipList *chipList = call_getLocOfActiveChips_8027E1C_beastout_loadSelectionScreenChipUseGfx(0xB).r0;
    u32 chipIndex = chipList->unk_06;
    u32 iconSrc = A_dword_8725814 + chipIndex * 0x20;

    /* Queue the selected chip's icon sheet: iconSrc -> IWRAM unk_3001AA0, 0x20 bytes. */
    call_QueueEightWordAlignedGFXTransfer_beastout_loadSelectionScreenChipUseGfx(iconSrc, A_unk_3001AA0, 0x20);

    /* Reload the selection-screen sprite sheets on top of the new graphics. */
    call_beastout_LoadSelectionScreenSpriteSheets_802869E();
}

/* beastout_loadSelectionScreenChipUseGfx: - -> r2 r3 r4 r5 r6 r7 */
Next beastout_loadSelectionScreenChipUseGfx(void) {
    beastout_loadSelectionScreenChipUseGfx_typed();
    RETURN_TO_CALLER();
}

/* ── beastout_loadCustomScreenGfx ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void load_one_sprite_tile_row(void);
/* generated wrapper: loadOneSpriteTileRow_80287D2 calls its typed function load_one_sprite_tile_row directly (C values, no guest registers) */
static inline void call_loadOneSpriteTileRow_80287D2_beastout_loadCustomScreenGfx(void) {
    load_one_sprite_tile_row();
}

typedef struct { u32 r4, r5, r6, r7; } call_QueueEightWordAlignedGFXTransfer_result_beastout_loadCustomScreenGfx;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_beastout_loadCustomScreenGfx call_QueueEightWordAlignedGFXTransfer_beastout_loadCustomScreenGfx(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_beastout_loadCustomScreenGfx){ R4, R5, R6, R7 };
}

void load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E(void);
/* generated wrapper: beastout_LoadSelectionScreenSpriteSheets_802869E calls its typed function load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E directly (C values, no guest registers) */
static inline void call_beastout_LoadSelectionScreenSpriteSheets_802869E_beastout_loadCustomScreenGfx(void) {
    load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E();
}

/* beastout_loadCustomScreenGfx: 08028754-08028772 THUMB, bn6f asm03_0.s:5266.
 * Queues the custom screen's tile graphics and sprite buffer for transfer, then
 * loads the selection screen sprite sheets. Returns nothing: the outputs r2-r7
 * are left by the final callee, as in the original. */
static void load_custom_screen_gfx(void) {
    call_loadOneSpriteTileRow_80287D2_beastout_loadCustomScreenGfx();

    /* Tile graphics to sprite VRAM at 0x06009560, 0x540 bytes. */
    call_QueueEightWordAlignedGFXTransfer_beastout_loadCustomScreenGfx(A_beastoutCustomScreenTiles_87225B4,
                                          0x6009560, 0x540);

    /* 0x20 bytes of sprite buffer data to work RAM at unk_3001AA0. */
    call_QueueEightWordAlignedGFXTransfer_beastout_loadCustomScreenGfx(A_beastoutCustomScreenSpriteBuffer_87257D4,
                                          A_unk_3001AA0, 0x20);

    call_beastout_LoadSelectionScreenSpriteSheets_802869E_beastout_loadCustomScreenGfx();
}

Next beastout_loadCustomScreenGfx(void) {
    load_custom_screen_gfx();
    RETURN_TO_CALLER();
}

/* ── beastout_loadChipUseGfx ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void load_one_sprite_tile_row(void);
/* generated wrapper: loadOneSpriteTileRow_80287D2 calls its typed function load_one_sprite_tile_row directly (C values, no guest registers) */
static inline void call_loadOneSpriteTileRow_80287D2_beastout_loadChipUseGfx(void) {
    load_one_sprite_tile_row();
}

typedef struct { u32 r4, r5, r6, r7; } call_QueueEightWordAlignedGFXTransfer_result_beastout_loadChipUseGfx;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_beastout_loadChipUseGfx call_QueueEightWordAlignedGFXTransfer_beastout_loadChipUseGfx(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_beastout_loadChipUseGfx){ R4, R5, R6, R7 };
}

void load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E(void);
/* generated wrapper: beastout_LoadSelectionScreenSpriteSheets_802869E calls its typed function load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E directly (C values, no guest registers) */
static inline void call_beastout_LoadSelectionScreenSpriteSheets_802869E_beastout_loadChipUseGfx(void) {
    load_selection_screen_sprite_sheets_beastout_LoadSelectionScreenSpriteSheets_802869E();
}

#define CHIP_PREVIEW_VRAM       0x6009560  /* object VRAM slot for the chip preview tiles */
#define CHIP_PREVIEW_TILES_SIZE 0x540
#define CHIP_PREVIEW_PAL_SIZE   0x20       /* one 16-colour palette */

/* Load the graphics used while the Beast Out chip selection is in use:
 * a sprite tile row, the chip preview tiles and palette, and the
 * selection screen sprite sheets. */
static void load_chip_use_gfx(void) {
    call_loadOneSpriteTileRow_80287D2_beastout_loadChipUseGfx();
    call_QueueEightWordAlignedGFXTransfer_beastout_loadChipUseGfx(A_chipPreviewTilesBase_8733E74,
                                          CHIP_PREVIEW_VRAM,
                                          CHIP_PREVIEW_TILES_SIZE);
    call_QueueEightWordAlignedGFXTransfer_beastout_loadChipUseGfx(A_dword_87343D4,
                                          A_unk_3001AA0,
                                          CHIP_PREVIEW_PAL_SIZE);
    call_beastout_LoadSelectionScreenSpriteSheets_802869E_beastout_loadChipUseGfx();
}

/* beastout_loadChipUseGfx() -> r2..r7 as left by the sprite sheet loader */
Next beastout_loadChipUseGfx(void) {
    load_chip_use_gfx();
    RETURN_TO_CALLER();
}

/* ── beastout_loadSelectionScreenGfx ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void load_one_sprite_tile_row(void);
/* generated wrapper: loadOneSpriteTileRow_80287D2 calls its typed function load_one_sprite_tile_row directly (C values, no guest registers) */
static inline void call_loadOneSpriteTileRow_80287D2_beastout_loadSelectionScreenGfx(void) {
    load_one_sprite_tile_row();
}

typedef struct { u32 r4, r5, r6, r7; } call_QueueEightWordAlignedGFXTransfer_result_beastout_loadSelectionScreenGfx;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_beastout_loadSelectionScreenGfx call_QueueEightWordAlignedGFXTransfer_beastout_loadSelectionScreenGfx(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_beastout_loadSelectionScreenGfx){ R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_beastout_LoadSelectionScreenSpriteSheets_802869E_result_beastout_loadSelectionScreenGfx;
/* register form: generated wrapper: beastout_LoadSelectionScreenSpriteSheets_802869E has no typed C interface yet */
static inline call_beastout_LoadSelectionScreenSpriteSheets_802869E_result_beastout_loadSelectionScreenGfx call_beastout_LoadSelectionScreenSpriteSheets_802869E_beastout_loadSelectionScreenGfx(void) {
    GUEST_CALL(beastout_LoadSelectionScreenSpriteSheets_802869E);
    return (call_beastout_LoadSelectionScreenSpriteSheets_802869E_result_beastout_loadSelectionScreenGfx){ R2, R3, R4, R5, R6, R7 };
}

#define BEASTOUT_TILES_VRAM      0x6009560
#define BEASTOUT_TILES_SIZE      0x540
#define BEASTOUT_PALETTE_SIZE    0x20

/* Load the graphics for the Beast Out selection screen: one sprite tile row,
 * the selection tiles (to VRAM), their 0x20-byte palette block (to its RAM
 * buffer), then the sprite sheets.
 * The original also fetches a byte from the caller's struct, but only parks it
 * on the stack and discards it, so nothing here depends on it. */
static void load_beastout_selection_screen_gfx(void) {
    call_loadOneSpriteTileRow_80287D2_beastout_loadSelectionScreenGfx();
    call_QueueEightWordAlignedGFXTransfer_beastout_loadSelectionScreenGfx(A_beastoutSelectionScreenTileGfxA,
                                          BEASTOUT_TILES_VRAM,
                                          BEASTOUT_TILES_SIZE);
    call_QueueEightWordAlignedGFXTransfer_beastout_loadSelectionScreenGfx(A_beastOutSelectionSpriteTileRow_8725854,
                                          A_unk_3001AA0,
                                          BEASTOUT_PALETTE_SIZE);
    /* leaves r2-r7 as this function's outputs */
    call_beastout_LoadSelectionScreenSpriteSheets_802869E_beastout_loadSelectionScreenGfx();
}

Next beastout_loadSelectionScreenGfx(void) {
    load_beastout_selection_screen_gfx();
    RETURN_TO_CALLER();
}

/* ── loadOneSpriteTileRow_80287D2 ── */
void queue_repeated_gfx_row(u32 src, u32 dest, u32 rowCount);
/* generated wrapper: battle_loadGfxChunkBySelectorWithRows_802868C calls its typed function queue_repeated_gfx_row directly (C values, no guest registers) */
static inline void call_sprite_descriptor_fill(void) {
    queue_repeated_gfx_row((u32)A_byte_802A6C0, 0x6009360, 8);
}

/* register form: calls QueueEightWordAlignedGFXTransfer outside this file,
 * which has no typed C interface yet */
static void queue_sprite_tile_gfx(void) {
    /* Queue a 0x20-byte tile row from ROM (chipPanelGfxRows_86E587C) into VRAM
     * (iGfxTransferBuffer). */
    R0 = (u32)A_chipPanelGfxRows_86E587C;
    R1 = (u32)A_iGfxTransferBuffer;
    R2 = 0x20;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
}

/* Queue a sprite tile row into VRAM and prime the sprite descriptor slot. */
void load_one_sprite_tile_row(void) {
    call_sprite_descriptor_fill();
    queue_sprite_tile_gfx();
}

/* loadOneSpriteTileRow_80287D2(r2, r4, r5, r6, r7, lr) -> r4 r5 r6 r7 (preserved) */
Next loadOneSpriteTileRow_80287D2(void) {
    load_one_sprite_tile_row();
    RETURN_TO_CALLER();
}

/* ── battle_custMenuDispatchSelection_8028820 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u8 *r0; } call_getLocOfActiveChips_8027E1C_result_battle_custMenuDispatchSelection_8028820;
/* register form: generated wrapper: getLocOfActiveChips_8027E1C has no typed C interface yet */
static inline call_getLocOfActiveChips_8027E1C_result_battle_custMenuDispatchSelection_8028820 call_getLocOfActiveChips_8027E1C_battle_custMenuDispatchSelection_8028820(u32 r0) {
    R0 = r0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return (call_getLocOfActiveChips_8027E1C_result_battle_custMenuDispatchSelection_8028820){ G(u8, R0) };
}

typedef struct { u32 r4, r6, r7; } call_fifo_pushRecord16_8009FF8_result_battle_custMenuDispatchSelection_8028820;
/* register form: generated wrapper: fifo_pushRecord16_8009FF8 has no typed C interface yet */
static inline call_fifo_pushRecord16_8009FF8_result_battle_custMenuDispatchSelection_8028820 call_fifo_pushRecord16_8009FF8_battle_custMenuDispatchSelection_8028820(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(fifo_pushRecord16_8009FF8);
    return (call_fifo_pushRecord16_8009FF8_result_battle_custMenuDispatchSelection_8028820){ R4, R6, R7 };
}

#define CUST_SPRITE_ATTR2_BASE 0xB764   /* second record word; the side bit is added to it */

/* What a selection handler reports about the highlighted menu entry. */
typedef struct {
    u32 x;        /* position of the highlight */
    u32 y;
    u32 records;  /* table of four record words per side */
    Rec_CustSelectionLayout_menu *menu;     /* menu state pointer after the handler */
} CustSelectionLayout;

/* register form: the handler is called through a jump table and returns values in
 * r0, r1 and r6 (and r5 is read after it); r4-r6 are restored afterwards, as the
 * original's push/pop does. */
static CustSelectionLayout call_selection_handler(u32 handler) {
    CustSelectionLayout layout;
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;

    R0 = handler;
    R1 = A_jt_802886C;
    GUEST_CALL_ADDR(handler);

    layout.x = R0;
    layout.y = R1;
    layout.records = R6;
    layout.menu = G(Rec_CustSelectionLayout_menu, R5);

    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    return layout;
}

/* Queue the four highlight pieces for the current Custom Menu selection. */
static void draw_cust_menu_selection(S20364C0 *menu) {
    /* The type of the selected slot picks the handler that lays out the highlight. */
    u8 *slot = call_getLocOfActiveChips_8027E1C_battle_custMenuDispatchSelection_8028820(menu->ChipSelectCursorPos).r0;
    u32 selectionType = *slot;
    CustSelectionLayout layout =
        call_selection_handler(jt_802886C[selectionType]);

    u32 side = (layout.menu->unk_40 >> 3) & 1;
    /* x in the upper halfword, y in the lower, both shifted up-left by 3 pixels */
    u32 position = ((layout.x - 3) << 16) + (layout.y - 3);
    u32 sideRecords = layout.records + side * 16;

    for (s32 offset = 0xC; offset >= 0; offset -= 4) {
        call_fifo_pushRecord16_8009FF8_battle_custMenuDispatchSelection_8028820(LD32(sideRecords + offset) + position,
                                       CUST_SPRITE_ATTR2_BASE + side, 1, 0);
    }
}

/* battle_custMenuDispatchSelection_8028820(r5 = menu state) */
Next battle_custMenuDispatchSelection_8028820(void) {
    draw_cust_menu_selection(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_computeBButtonOffsets_8028894 ── */
/* Battle-object B-button offsets: the B-button chip slot byte (Param4) selects a row.
 * Slots from BBUTTON_COLUMN2_FIRST_SLOT up use the second column set (base
 * BBUTTON_COLUMN2_BASE, slot rebased to 0). Returns the offset pair plus the address
 * of the offset table, which the caller reads through the table register. */
enum {
    BBUTTON_COLUMN2_FIRST_SLOT = 5,
    BBUTTON_COLUMN2_BASE = 0x18,
    BBUTTON_HORIZONTAL_BASE = 0x68,
    BBUTTON_VERTICAL_BASE = 8,
};

typedef struct {
    u32 verticalOffset;    /* (slot << 4) + BBUTTON_VERTICAL_BASE */
    u32 horizontalOffset;  /* column base + BBUTTON_HORIZONTAL_BASE */
    u32 offsetTableAddr;   /* address of the B-button offset table */
} BButtonOffsets;

static BButtonOffsets compute_bbutton_offsets(BattleObject *obj) {
    BButtonOffsets result;
    u32 columnBase = 0;
    u32 slot = obj->Param4;  /* B-button chip slot */

    if (slot >= BBUTTON_COLUMN2_FIRST_SLOT) {
        columnBase = BBUTTON_COLUMN2_BASE;
        slot -= BBUTTON_COLUMN2_FIRST_SLOT;
    }

    result.verticalOffset = (slot << 4) + BBUTTON_VERTICAL_BASE;
    result.horizontalOffset = columnBase + BBUTTON_HORIZONTAL_BASE;
    result.offsetTableAddr = A_byte_80288B0;
    return result;
}

/* battleObject_computeBButtonOffsets_8028894(r5 = battle object) -> r0, r1, r6 */
Next battleObject_computeBButtonOffsets_8028894(void) {
    BButtonOffsets offsets = compute_bbutton_offsets(G(BattleObject, R5));
    R0 = offsets.verticalOffset;
    R1 = offsets.horizontalOffset;
    R6 = offsets.offsetTableAddr;
    RETURN_TO_CALLER();
}

/* ── loadConstArgsAndPairTable_80288D0 ── */
/* Two constant arguments for the caller's next operation (dialog or animation
 * parameters), and the address of the 16-entry byte pair table. */
enum {
    PAIR_TABLE_ARG_FIRST = (0x58 + 3),  /* 0x5B */
    PAIR_TABLE_ARG_SECOND = (0x70 - 2), /* 0x6E */
};

typedef struct {
    u32 first_arg;
    u32 second_arg;
    u32 pair_table;
} PairTableArgs;

/* Returns the two constant arguments and the pair table address.
 * The original's flag results are clobbered by callers, so none are reported. */
static PairTableArgs load_const_args_and_pair_table(void) {
    PairTableArgs args;
    args.first_arg = PAIR_TABLE_ARG_FIRST;
    args.second_arg = PAIR_TABLE_ARG_SECOND;
    args.pair_table = A_byte_80288E4;   /* pair table used by the caller */
    return args;
}

/* loadConstArgsAndPairTable_80288D0: returns the two constant arguments and the
 * pair table address to the caller. */
Next loadConstArgsAndPairTable_80288D0(void) {
    PairTableArgs args = load_const_args_and_pair_table();
    R0 = args.first_arg;
    R1 = args.second_arg;
    R6 = args.pair_table;
    RETURN_TO_CALLER();
}

/* ── chatbox_getWindowLayout_8028904 ── */
/* chatbox_getWindowLayout_8028904: returns a fixed set-up for a text/message box:
 *   r0 = 0x5B and r1 = 0x87 (box coordinates: x=91, y=135),
 *   r6 = address of the byte table at byte_8028918 (entry data used by the caller).
 * The constants are the tail of "mov r0,#0x58; add r0,#3" / "mov r1,#0x88; sub r1,#1". */

enum {
    TEXTBOX_X = 0x5B,   /* message window x: 0x58 + 3 in the original */
    TEXTBOX_Y = 0x87,   /* message window y: 0x88 - 1 in the original */
};

typedef struct {
    u32 box_x;
    u32 box_y;
    u32 entry_table;
} TextBoxSetup;

static TextBoxSetup get_textbox_setup(void) {
    TextBoxSetup setup;
    setup.box_x = TEXTBOX_X;
    setup.box_y = TEXTBOX_Y;
    setup.entry_table = A_byte_8028918;
    return setup;
}

/* chatbox_getWindowLayout_8028904(lr = return address) -> r0, r1, r6 */
Next chatbox_getWindowLayout_8028904(void) {
    TextBoxSetup setup = get_textbox_setup();
    R0 = setup.box_x;
    R1 = setup.box_y;
    R6 = setup.entry_table;
    RETURN_TO_CALLER();
}

/* ── customMenu_getPairCoordParams_8028938 ── */
/* Fixed constants of the custom menu's coordinate-pair parameter set.
 * Their game meaning is not known yet; they are named by role only. */
enum {
    CUSTOM_MENU_CONST0 = 0x38,   /* returned in r0 */
    CUSTOM_MENU_CONST1 = 0x80,   /* returned in r1 */
};

/* The fixed parameter set this routine hands to its caller. */
typedef struct {
    u32 value0;   /* returned in r0 */
    u32 value1;   /* returned in r1 */
    u32 data;     /* returned in r6: address of the byte table */
} Params8028938;

/* Return the two constants and the address of the byte table that follows
 * the function in ROM. */
static Params8028938 get_params_8028938(void) {
    Params8028938 params;

    params.value0 = CUSTOM_MENU_CONST0;
    params.value1 = CUSTOM_MENU_CONST1;
    params.data = A_byte_8028948;
    return params;
}

/* customMenu_getPairCoordParams_8028938() -> r0 = 0x38, r1 = 0x80, r6 = byte_8028948 */
Next customMenu_getPairCoordParams_8028938(void) {
    Params8028938 params = get_params_8028938();
    R0 = params.value0;
    R1 = params.value1;
    R6 = params.data;
    RETURN_TO_CALLER();
}

/* ── sub_8028968 ── */
/* Loads two constants and the address of the byte table byte_802897C into
 * r0, r1 and r6; the original then returns straight to its caller. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r6;
} Sub8028968Result;

static Sub8028968Result sub_8028968_values(void) {
    Sub8028968Result result;
    result.r0 = 0x58 + 3;                 /* 0x5B */
    result.r1 = 0x88 - 2;                 /* 0x86 */
    result.r6 = A_byte_802897C;           /* pointer to the table below */
    return result;
}

/* sub_8028968(lr = return address) -> r0, r1, r6 */
Next sub_8028968(void) {
    Sub8028968Result res = sub_8028968_values();
    R0 = res.r0;
    R1 = res.r1;
    R6 = res.r6;
    RETURN_TO_CALLER();
}

/* ── battleStreamingGfxTransfer_802899C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_QueueEightWordAlignedGFXTransfer_result;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result call_QueueEightWordAlignedGFXTransfer(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r7; bool z, n, c, v; } call_fifo_pushRecord16_8009FF8_result_battleStreamingGfxTransfer_802899C;
/* register form: generated wrapper: fifo_pushRecord16_8009FF8 has no typed C interface yet */
static inline call_fifo_pushRecord16_8009FF8_result_battleStreamingGfxTransfer_802899C call_fifo_pushRecord16_8009FF8_battleStreamingGfxTransfer_802899C(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(fifo_pushRecord16_8009FF8);
    return (call_fifo_pushRecord16_8009FF8_result_battleStreamingGfxTransfer_802899C){ R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleStreamingGfxTransfer_802899C: 0802899C-080289E4 THUMB, bn6f asm03_0.s:5444
 * Per-frame sprite-tile upload. While the battle is active, uploads the tile block
 * for the object's current animation frame (only on frames whose low 3 bits are 0),
 * then pushes one FIFO record. */

#define BATTLE_ACTIVE_OFFSET   0x17
#define FRAME_INDEX_MASK       0x7
#define FRAME_BANK_BIT         0x8
#define FRAME_BANK_SHIFT       6
#define TILE_SRC_BASE          A_battleEffectGfxBanks_86E1238
#define TILE_VRAM_DEST         0x6016CC0
#define TILE_UPLOAD_SIZE       0x200
#define FIFO_RECORD_ADDR       0x80020064
#define FIFO_RECORD_VALUE      0xB766
#define OBJ_FRAME_FIELD        0x40

/* Returns what the original leaves in r0: 0 when the battle is inactive (nothing is
 * done), else the FIFO record address passed to the final push. */
u32 queue_frame_tiles(S20364C0 *object_ptr, Toolkit *toolkit_ptr) {
    BattleState *battle_state = toolkit_ptr->BattleStatePtr;
    u32 active = battle_state->BeastOutFlag;
    if (active == 0)
        return 0;

    u32 frame = object_ptr->StepTimer;
    if ((frame & FRAME_INDEX_MASK) == 0) {
        /* Upload only on frames aligned to the 8-frame cycle; bit 3 picks the tile bank. */
        u32 bank_offset = (frame & FRAME_BANK_BIT) << FRAME_BANK_SHIFT;
        call_QueueEightWordAlignedGFXTransfer(TILE_SRC_BASE + bank_offset,
                                              TILE_VRAM_DEST, TILE_UPLOAD_SIZE);
    }

    call_fifo_pushRecord16_8009FF8_battleStreamingGfxTransfer_802899C(FIFO_RECORD_ADDR, FIFO_RECORD_VALUE, 1, 0);
    return FIFO_RECORD_ADDR;
}

/* Adapter. Inputs: r5 = object pointer, r10 = toolkit pointer. */
Next battleStreamingGfxTransfer_802899C(void) {
    R0 = queue_frame_tiles(G(S20364C0, R5), G(Toolkit, R10));
    SET_FLAGS_CMP(R0, 0);
    RETURN_TO_CALLER();
}

/* ── sprite_pushStrip_80289E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 fifo_push_record16(u32 word0, u32 word1, u32 word2, u32 word3);
/* generated wrapper: fifo_pushRecord16_8009FF8 calls its typed function fifo_push_record16 directly (C values, no guest registers) */
static inline void call_fifo_pushRecord16_8009FF8(u32 word0, u32 word1, u32 word2, u32 word3) {
    fifo_push_record16(word0, word1, word2, word3);
}

enum {
    STRIP_ORIGIN_PX = 8,
    STRIP_INSET_PX = 3,
    STRIP_COLUMN_WIDTH_PX = 16,
    STRIP_TILE_BASE = 0xE792,
    STRIP_TILE_BANK_STRIDE = 2,
    STRIP_SPRITE_COUNT = 18,
    STRIP_TILE_CHANGE_INDEX = 4
};

/* Queue one animation frame at the selected column. */
static void push_sprite_strip(S20364C0 *state) {
    u32 column = state->SelectedColumn;
    u32 step_timer = state->StepTimer;

    u32 y = STRIP_ORIGIN_PX - STRIP_INSET_PX;
    u32 x = STRIP_ORIGIN_PX + column * STRIP_COLUMN_WIDTH_PX - STRIP_INSET_PX;
    u32 base_xy = (y << 16) + x;

    /* The step timer selects between two tile banks. */
    u32 tile_bank = (step_timer >> 3) & 1;
    u32 tile_base = STRIP_TILE_BASE + tile_bank * STRIP_TILE_BANK_STRIDE;

    for (u32 i = 0; i < STRIP_SPRITE_COUNT; ++i) {
        u32 attr = byte_8028A30[i] + base_xy;

        /* The fifth sprite and all subsequent sprites use the next tile. */
        if (i == STRIP_TILE_CHANGE_INDEX)
            ++tile_base;

        call_fifo_pushRecord16_8009FF8(attr, tile_base, 1, 0);
    }
}

/* sprite_pushStrip_80289E4(r5 = object state ptr) -> r2 r3 r4 r5 r6
 * r4-r6 are preserved via push/pop; only r2=1, r3=0 are real outputs. */
Next sprite_pushStrip_80289E4(void) {
    push_sprite_strip(G(S20364C0, R5));
    R2 = 1;
    R3 = 0;
    RETURN_TO_CALLER();
}

/* ── chipSelect_handleInputTick_8028A78 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r5, r6, r7, r10; } call_PlaySoundEffect_result_sub_8028A78;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_8028A78 call_PlaySoundEffect_sub_8028A78(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_8028A78){ R2, R3, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r2, r4, r5, r6; } call_custMenu_80298F4_result_sub_8028A78;
/* register form: generated wrapper: custMenu_80298F4 has no typed C interface yet */
static inline call_custMenu_80298F4_result_sub_8028A78 call_custMenu_80298F4_sub_8028A78(u32 r5) {
    R5 = r5;
    GUEST_CALL(custMenu_80298F4);
    return (call_custMenu_80298F4_result_sub_8028A78){ R0, R2, R4, R5, R6 };
}

typedef struct { u32 r0, r2, r5, r6; } call_battleTutorial_first_checkTextStep_8029B1C_result_sub_8028A78;
/* register form: generated wrapper: battleTutorial_first_checkTextStep_8029B1C has no typed C interface yet */
static inline call_battleTutorial_first_checkTextStep_8029B1C_result_sub_8028A78 call_battleTutorial_first_checkTextStep_8029B1C_sub_8028A78(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleTutorial_first_checkTextStep_8029B1C);
    return (call_battleTutorial_first_checkTextStep_8029B1C_result_sub_8028A78){ R0, R2, R5, R6 };
}

/* register form: generated wrapper: getLocOfActiveChips_8027E1C has no typed C interface yet */
static inline void call_getLocOfActiveChips_8027E1C_sub_8028A78(u32 r0) {
    R0 = r0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_chatbox_runScript_result_sub_8028A78;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_sub_8028A78 call_chatbox_runScript_sub_8028A78(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_sub_8028A78){ R1, R2, R3, R4, R5, R6, R7 };
}

/* Chip-select menu: one frame of input handling.
 * menu (r5): menu state struct. pad (r7): input state, +2 pressed, +4 held.
 * sound_arg (r2): the value the sound routine receives, as on entry. */

/* Choose the item at index `cursor`. If it was already chosen, play the "can't jack in" sound. */
static void chip_select_choose(S20364C0 *menu, u32 cursor, u32 sound_arg) {
    if (LD8((u32)(uintptr_t)menu + 0x55 + cursor) == 1) {
        call_PlaySoundEffect_sub_8028A78(SOUND_CANT_JACK_IN, sound_arg);
        return;
    }
    ST8((u32)(uintptr_t)menu + 0x55 + cursor, 1);
    menu->EmotionSpriteVariant = LD8((u32)(uintptr_t)menu + 0x50 + cursor);
    menu->HasPendingAction = 1;
    call_PlaySoundEffect_sub_8028A78(SOUND_MENU_SELECT, sound_arg);
    menu->JumpOffset01 = 0x5C;
    menu->StateHandledAndCustMenuStep = 0;
}

/* Button handling when no cursor movement or selection is pending: B, the 0x8 and 0x100 buttons. */
static void chip_select_secondary(S20364C0 *menu, Joypad *pad, u32 sound_arg) {
    u32 pressed = pad->Pressed;

    if (pressed & 2) {
        /* B: run the tutorial check; only leave the menu if it passes */
        call_battleTutorial_first_checkTextStep_8029B1C_result_sub_8028A78 tutorial =
            call_battleTutorial_first_checkTextStep_8029B1C_sub_8028A78((u32)(uintptr_t)menu);
        if (tutorial.r0 != 0)
            return;
        menu->JumpOffset01 = 0x50;
        menu->StateHandledAndCustMenuStep = 0;
        return;
    }
    if (pressed & 8) {
        menu->ChipSelectCursorPos = 0xA;
        menu->JumpOffset01 = 0x50;
        menu->StateHandledAndCustMenuStep = 0;
        call_PlaySoundEffect_sub_8028A78(SOUND_MENU_CUR_MOVE, sound_arg);
        return;
    }
    if (pressed & 4)
        return;
    if (!(pressed & 0x100))
        return;

    /* 0x100: show the chip description for the item under the cursor */
    call_getLocOfActiveChips_8027E1C_sub_8028A78(menu->ChipSelectCursorPos);
    {
        u32 script_idx = LD8((u32)(uintptr_t)menu + 0x50 + (u32)menu->SelectedColumn) + 5;
        call_chatbox_runScript_result_sub_8028A78 script =
            call_chatbox_runScript_sub_8028A78(A_TextScriptChipDesc86EF4D4, script_idx);
        call_PlaySoundEffect_sub_8028A78(0x9C, script.r2);
    }
    menu->JumpOffset01 = 0x58;
    menu->StateHandledAndCustMenuStep = 0;
}

/* One frame of cursor movement, selection and button input. */
static void chip_select_update(S20364C0 *menu, Joypad *pad, u32 sound_arg) {
    u32 held = pad->LowSensitivityHeld;
    /* The cursor as it was on entry. Read it before any call: the original
     * keeps it in a register across the custMenu call, and the wrapper does
     * not supply that register, so the memory value is the one to use. */
    u32 cursor = menu->SelectedColumn;
    u32 entry_cursor = cursor;
    s32 last_index = (s32)menu->BattleInitFlag - 1;

    if (menu->HasPendingAction != 0) {
        /* A choice is already in progress */
        chip_select_secondary(menu, pad, sound_arg);
        return;
    }
    if (held & 0x40) {
        /* Up: wrap from the first item to the last */
        cursor = cursor - 1;
        if ((s32)cursor < 0)
            cursor = last_index;
    } else if (held & 0x80) {
        /* Down: wrap from the last item to the first */
        cursor = cursor + 1;
        if ((s32)cursor > last_index)
            cursor = 0;
    } else {
        if (!(pad->Pressed & 1)) {
            chip_select_secondary(menu, pad, sound_arg);
            return;
        }
        /* A: confirm the menu page; the callee may change the sound arg */
        call_custMenu_80298F4_result_sub_8028A78 custom = call_custMenu_80298F4_sub_8028A78((u32)(uintptr_t)menu);
        if (custom.r0 != 0)
            return;
        chip_select_choose(menu, entry_cursor, custom.r2);
        return;
    }

    /* Cursor moved: store it and play the move sound if there is more than one item */
    menu->SelectedColumn = cursor;
    if ((u32)menu->BattleInitFlag > 1)
        call_PlaySoundEffect_sub_8028A78(SOUND_MENU_CUR_MOVE, sound_arg);
}

Next chipSelect_handleInputTick_8028A78(void) {
    chip_select_update(G(S20364C0, R5), G(Joypad, R7), R2);
    RETURN_TO_CALLER();
}

/* ── custMenuSomeHandler_8028B74 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_handle_custom_menu_input_entry *r0; } call_getLocOfActiveChips_8027E1C_result_custMenuSomeHandler_8028B74;
/* register form: generated wrapper: getLocOfActiveChips_8027E1C has no typed C interface yet */
static inline call_getLocOfActiveChips_8027E1C_result_custMenuSomeHandler_8028B74 call_getLocOfActiveChips_8027E1C_custMenuSomeHandler_8028B74(u32 r0) {
    R0 = r0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return (call_getLocOfActiveChips_8027E1C_result_custMenuSomeHandler_8028B74){ G(Rec_handle_custom_menu_input_entry, R0) };
}

/* register form: generated wrapper: GetBattleMode has no typed C interface yet */
static inline u32 call_GetBattleMode(void) {
    GUEST_CALL(GetBattleMode);
    return R0;
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_custMenuSomeHandler_8028B74;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_custMenuSomeHandler_8028B74 call_PlaySoundEffect_custMenuSomeHandler_8028B74(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_custMenuSomeHandler_8028B74){ R2, R3, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r2, r3, r5, r6, r7, r8, r9, r10, r11, r12; } call_battleObject_runCustomScreenChipPickerEffect_8028476_result_custMenuSomeHandler_8028B74;
/* register form: generated wrapper: battleObject_runCustomScreenChipPickerEffect_8028476 has no typed C interface yet */
static inline call_battleObject_runCustomScreenChipPickerEffect_8028476_result_custMenuSomeHandler_8028B74 call_battleObject_runCustomScreenChipPickerEffect_8028476_custMenuSomeHandler_8028B74(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_runCustomScreenChipPickerEffect_8028476);
    return (call_battleObject_runCustomScreenChipPickerEffect_8028476_result_custMenuSomeHandler_8028B74){ R2, R3, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r2, r4, r5, r6; } call_custMenu_80298F4_result;
/* register form: generated wrapper: custMenu_80298F4 has no typed C interface yet */
static inline call_custMenu_80298F4_result call_custMenu_80298F4(u32 r5) {
    R5 = r5;
    GUEST_CALL(custMenu_80298F4);
    return (call_custMenu_80298F4_result){ R0, R2, R4, R5, R6 };
}

typedef struct { u32 r5, r6; } call_firstBattleTutorial_step_8029A56_result;
/* register form: generated wrapper: firstBattleTutorial_step_8029A56 has no typed C interface yet */
static inline call_firstBattleTutorial_step_8029A56_result call_firstBattleTutorial_step_8029A56(u32 r5) {
    R5 = r5;
    GUEST_CALL(firstBattleTutorial_step_8029A56);
    return (call_firstBattleTutorial_step_8029A56_result){ R5, R6 };
}

typedef struct { u32 r0, r2, r4, r5, r6; } call_battleTutorial_first_checkTextStep_8029B1C_result;
/* register form: generated wrapper: battleTutorial_first_checkTextStep_8029B1C has no typed C interface yet */
static inline call_battleTutorial_first_checkTextStep_8029B1C_result call_battleTutorial_first_checkTextStep_8029B1C(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleTutorial_first_checkTextStep_8029B1C);
    return (call_battleTutorial_first_checkTextStep_8029B1C_result){ R0, R2, R4, R5, R6 };
}

typedef struct { u32 r5, r6, r8, r9, r10, r11, r12; } call_customScreen_ExitAction_8029032_result;
/* register form: generated wrapper: customScreen_ExitAction_8029032 has no typed C interface yet */
static inline call_customScreen_ExitAction_8029032_result call_customScreen_ExitAction_8029032(u32 r2, u32 r4, u32 r5, u32 r6) {
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    GUEST_CALL(customScreen_ExitAction_8029032);
    return (call_customScreen_ExitAction_8029032_result){ R5, R6, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r4, r5, r6, r7; } call_getChipID_802A54E_result_custMenuSomeHandler_8028B74;
/* register form: generated wrapper: getChipID_802A54E has no typed C interface yet */
static inline call_getChipID_802A54E_result_custMenuSomeHandler_8028B74 call_getChipID_802A54E_custMenuSomeHandler_8028B74(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChipID_802A54E);
    return (call_getChipID_802A54E_result_custMenuSomeHandler_8028B74){ R0, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1; } call_chip_getScript_8027D34_result;
/* register form: generated wrapper: chip_getScript_8027D34 has no typed C interface yet */
static inline call_chip_getScript_8027D34_result call_chip_getScript_8027D34(u32 r0) {
    R0 = r0;
    GUEST_CALL(chip_getScript_8027D34);
    return (call_chip_getScript_8027D34_result){ R0, R1 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_chatbox_runScript_result_custMenuSomeHandler_8028B74;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_custMenuSomeHandler_8028B74 call_chatbox_runScript_custMenuSomeHandler_8028B74(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_custMenuSomeHandler_8028B74){ R1, R2, R3, R4, R5, R6, R7 };
}

static void set_custom_menu_state(S20364C0 *menu, u8 state) {
    menu->JumpOffset01 = state;
    menu->StateHandledAndCustMenuStep = 0;
}

static u32 call_custom_menu_action(u32 address, u32 entry, u32 menu,
                                   u32 *updatedMenu) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = address;
    R1 = A_off_8028C9C;
    R4 = entry;
    R5 = menu;
    GUEST_CALL_ADDR(address);
    *updatedMenu = R5;
    return R0;
}

static void handle_custom_menu_input(u32 effectArg, u32 effectData,
                                     u32 menu, u32 battle, Joypad *joypad) {
    u32 cursor = G(S20364C0, menu)->ChipSelectCursorPos;
    Rec_handle_custom_menu_input_entry *entry = call_getLocOfActiveChips_8027E1C_custMenuSomeHandler_8028B74(cursor).r0;
    u16 directions = joypad->LowSensitivityHeld;
    u32 nextCursor;

    if (directions & 0xC0) {
        /* Up from the top row or OK can start the opening animation. */
        if (call_GetBattleMode() != 1) {
            effectArg = G(S20364C0, menu)->ScrollPending;
            if (effectArg == 0) {
                effectArg = G(S20364C0, menu)->ChipSelectReady;
                if (effectArg == 0) {
                    effectArg = G(S20364C0, menu)->BattleInitFlag;
                    if (effectArg != 0 && (directions & 0x40)) {
                        cursor = G(S20364C0, menu)->ChipSelectCursorPos;
                        if (cursor <= 4 || cursor == 10) {
                            set_custom_menu_state(G(S20364C0, menu), 0x4C);
                            return;
                        }
                    }
                }
            }
        }
        nextCursor = entry->unk_01;
    } else if (directions & 0x20) {
        nextCursor = entry->unk_02;
    } else if (directions & 0x10) {
        nextCursor = entry->unk_03;
    } else {
        u16 pressed = joypad->Pressed;

        if (pressed & 1) {
            /* A confirms the action associated with the current entry. */
            call_custMenu_80298F4_result check = call_custMenu_80298F4(menu);
            if (check.r0 != 0)
                return;

            u32 action = off_8028C9C[entry->unk_00];
            if (call_custom_menu_action(action, (u32)(uintptr_t)entry, check.r5, &menu) != 0)
                return;

            if (G(S20364C0, menu)->FirstBattleTutorialStep != 0xFF)
                call_firstBattleTutorial_step_8029A56(menu);
            return;
        }

        if (pressed & 2) {
            /* B cancels unless the tutorial is blocking input. */
            call_battleTutorial_first_checkTextStep_8029B1C_result check =
                call_battleTutorial_first_checkTextStep_8029B1C(menu);
            if (check.r0 == 0)
                call_customScreen_ExitAction_8029032(check.r2, (u32)(uintptr_t)entry,
                                                     check.r5, check.r6);
            return;
        }

        if (pressed & 8) {
            /* Start moves directly to OK. */
            nextCursor = 10;
        } else if (pressed & 4) {
            /* Select opens the chip selection overlay. */
            set_custom_menu_state(G(S20364C0, menu), 0x0C);
            return;
        } else if (pressed & 0x100) {
            /* R displays the selected chip's description. */
            cursor = G(S20364C0, menu)->ChipSelectCursorPos;
            Rec_handle_custom_menu_input_entry *selected = call_getLocOfActiveChips_8027E1C_custMenuSomeHandler_8028B74(cursor).r0;
            u8 kind = selected->unk_00;
            if (kind != 6 && kind != 7 && kind != 0)
                return;

            u16 *chip = G(u16, selected->unk_08);
            u32 chipId = call_getChipID_802A54E_custMenuSomeHandler_8028B74(*chip).r0;
            call_chip_getScript_8027D34_result script =
                call_chip_getScript_8027D34(chipId);
            call_chatbox_runScript_result_custMenuSomeHandler_8028B74 chat =
                call_chatbox_runScript_custMenuSomeHandler_8028B74(script.r0, script.r1);
            call_PlaySoundEffect_custMenuSomeHandler_8028B74(0x9C, chat.r2);
            set_custom_menu_state(G(S20364C0, menu), 0x18);
            return;
        } else {
            if ((pressed & 0x200) && call_GetBattleMode() != 1)
                set_custom_menu_state(G(S20364C0, menu), 0x1C);
            return;
        }
    }

    /* A missing neighbor blocks movement and the picker effect. */
    if (nextCursor == 0xFF)
        return;

    if (nextCursor != G(S20364C0, menu)->ChipSelectCursorPos) {
        G(S20364C0, menu)->ChipSelectCursorPos = nextCursor;
        effectData = call_PlaySoundEffect_custMenuSomeHandler_8028B74(SOUND_MENU_CUR_MOVE, effectArg).r3;
    }

    call_battleObject_runCustomScreenChipPickerEffect_8028476_custMenuSomeHandler_8028B74(
        effectArg, effectData, (u32)(uintptr_t)entry, menu, battle);
}

Next custMenuSomeHandler_8028B74(void) {
    u32 savedR4 = R4;
    handle_custom_menu_input(R2, R3, R5, R6, G(Joypad, R7));
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── customScreen_confirmPlaceChip ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r4, r5, r6, r7; } call_getChipID_802A54E_result_customScreen_confirmPlaceChip;
/* register form: generated wrapper: getChipID_802A54E has no typed C interface yet */
static inline call_getChipID_802A54E_result_customScreen_confirmPlaceChip call_getChipID_802A54E_customScreen_confirmPlaceChip(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChipID_802A54E);
    return (call_getChipID_802A54E_result_customScreen_confirmPlaceChip){ R0, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_sprite_CopyObjTilesToVramSlot_80281D4_result_customScreen_confirmPlaceChip;
/* register form: generated wrapper: sprite_CopyObjTilesToVramSlot_80281D4 has no typed C interface yet */
static inline call_sprite_CopyObjTilesToVramSlot_80281D4_result_customScreen_confirmPlaceChip call_sprite_CopyObjTilesToVramSlot_80281D4_customScreen_confirmPlaceChip(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_CopyObjTilesToVramSlot_80281D4);
    return (call_sprite_CopyObjTilesToVramSlot_80281D4_result_customScreen_confirmPlaceChip){ R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6; } call_customScreen_redrawChipSlot_8029CD4_result_customScreen_confirmPlaceChip;
/* register form: generated wrapper: customScreen_redrawChipSlot_8029CD4 has no typed C interface yet */
static inline call_customScreen_redrawChipSlot_8029CD4_result_customScreen_confirmPlaceChip call_customScreen_redrawChipSlot_8029CD4_customScreen_confirmPlaceChip(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(customScreen_redrawChipSlot_8029CD4);
    return (call_customScreen_redrawChipSlot_8029CD4_result_customScreen_confirmPlaceChip){ R2, R3, R4, R5, R6 };
}

void clear_obj_vram_entry(u32 index);
/* generated wrapper: sprite_clearObjVramEntry_8028238 calls its typed function clear_obj_vram_entry directly (C values, no guest registers) */
static inline void call_sprite_clearObjVramEntry_8028238(u32 index) {
    clear_obj_vram_entry(index);
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_customScreen_ExitSequence_8028E32_result_customScreen_confirmPlaceChip;
/* register form: generated wrapper: customScreen_ExitSequence_8028E32 has no typed C interface yet */
static inline call_customScreen_ExitSequence_8028E32_result_customScreen_confirmPlaceChip call_customScreen_ExitSequence_8028E32_customScreen_confirmPlaceChip(S20364C0 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(customScreen_ExitSequence_8028E32);
    return (call_customScreen_ExitSequence_8028E32_result_customScreen_confirmPlaceChip){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_customScreen_confirmPlaceChip;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_customScreen_confirmPlaceChip call_PlaySoundEffect_customScreen_confirmPlaceChip(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_customScreen_confirmPlaceChip){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 matches_special_id(u32 id);
/* generated wrapper: customScreen_checkSpecialIdMatch_802A00C calls its typed function matches_special_id directly (C values, no guest registers) */
static inline u32 call_sub_802A00C(u32 id) {
    return matches_special_id(id);
}

/* Capacity of the placement list (the original's `cmp r0, #5` / `bge`). */
#define MAX_PLACED_CHIPS 5

/* Confirms a chip placement from the customScreen.
 * - screen:    the screen state (+7 = phase byte, +8 = pointer to the chip code, a u16).
 * - placement: the placement list (+7 = chip index, +8 = count, +0xF = done flag,
 *              +0x48 + count = slot table, +1 and +2 = result fields).
 * entryR2 is the caller's r2, which the failure sound path passes through unchanged.
 * Returns 1 if the placement was refused (sound played), 0 if it was accepted. */
static u32 confirm_place_chip(u32 entryR2, Rec_confirm_place_chip_screen *screen, S20364C0 *placement) {
    /* Refuse if the screen is not idle or the list is full. */
    if (screen->unk_07 != 0 || (u32)placement->NumChipsSelected >= MAX_PLACED_CHIPS) {
        call_PlaySoundEffect_customScreen_confirmPlaceChip(SOUND_CANT_JACK_IN, entryR2);
        return 1;
    }

    /* Append the current chip index to the placement list. */
    u32 count = placement->NumChipsSelected;
    placement->NumChipsSelected = count + 1;
    ST8((u32)(uintptr_t)placement + 0x48 + count, placement->ChipSelectCursorPos);

    /* Look up the chip ID and load its object tiles into the new slot. */
    u32 chipId = call_getChipID_802A54E_customScreen_confirmPlaceChip(*screen->unk_08).r0;
    call_sprite_CopyObjTilesToVramSlot_80281D4_customScreen_confirmPlaceChip(chipId, (u32)placement->NumChipsSelected - 1);

    /* Redraw the slot just filled, then clear the VRAM entry of the chosen chip. */
    call_customScreen_redrawChipSlot_8029CD4_customScreen_confirmPlaceChip((u32)placement->NumChipsSelected - 1, 1, 0);
    call_sprite_clearObjVramEntry_8028238(placement->ChipSelectCursorPos);

    /* Move the screen into its exit phase and play the confirm sound. */
    screen->unk_07 = 2;
    call_customScreen_ExitSequence_8028E32_result_customScreen_confirmPlaceChip exitResult =
        call_customScreen_ExitSequence_8028E32_customScreen_confirmPlaceChip(placement);
    call_PlaySoundEffect_customScreen_confirmPlaceChip(SOUND_MENU_SELECT, exitResult.r2);
    placement->PulsePhase = 1;

    /* If the chip check reports a nonzero result, record the placement result. */
    if (call_sub_802A00C(*screen->unk_08) != 0) {
        placement->JumpOffset01 = 0x44;
        placement->StateHandledAndCustMenuStep = 0;
    }
    return 0;
}

/* customScreen_confirmPlaceChip(r2, r4, r5) -> r0 */
Next customScreen_confirmPlaceChip(void) {
    R0 = confirm_place_chip(R2, G(Rec_confirm_place_chip_screen, R4), G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── custMenuPressOK_8028D3A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4; S20364C0 *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_custMenu_confirmAndProcessSelectedChips_8029110_result;
/* register form: generated wrapper: custMenu_confirmAndProcessSelectedChips_8029110 has no typed C interface yet */
static inline call_custMenu_confirmAndProcessSelectedChips_8029110_result call_custMenu_confirmAndProcessSelectedChips_8029110(u32 r5) {
    R5 = r5;
    GUEST_CALL(custMenu_confirmAndProcessSelectedChips_8029110);
    return (call_custMenu_confirmAndProcessSelectedChips_8029110_result){ R1, R2, R3, R4, G(S20364C0, R5), R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r2, r3, r4, r6, r7; } call_custom_resetSelectedChipState_80293F8_result;
/* register form: generated wrapper: custom_resetSelectedChipState_80293F8 has no typed C interface yet */
static inline call_custom_resetSelectedChipState_80293F8_result call_custom_resetSelectedChipState_80293F8(u32 r5) {
    R5 = r5;
    GUEST_CALL(custom_resetSelectedChipState_80293F8);
    return (call_custom_resetSelectedChipState_80293F8_result){ R1, R2, R3, R4, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4; S20364C0 *r5; u32 r6; } call_battle_queueEmotionSpriteRequestBit_802937A_result;
/* register form: generated wrapper: battle_queueEmotionSpriteRequestBit_802937A has no typed C interface yet */
static inline call_battle_queueEmotionSpriteRequestBit_802937A_result call_battle_queueEmotionSpriteRequestBit_802937A(S20364C0 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_queueEmotionSpriteRequestBit_802937A);
    return (call_battle_queueEmotionSpriteRequestBit_802937A_result){ R1, R2, R3, R4, G(S20364C0, R5), R6 };
}

typedef struct { u32 r1, r2, r3, r4; } call_sub_80293B0_result;
/* register form: generated wrapper: sub_80293B0 has no typed C interface yet */
static inline call_sub_80293B0_result call_sub_80293B0(u32 r3, u32 r5) {
    R3 = r3;
    R5 = r5;
    GUEST_CALL(sub_80293B0);
    return (call_sub_80293B0_result){ R1, R2, R3, R4 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_custMenuPressOK_8028D3A;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_custMenuPressOK_8028D3A call_PlaySoundEffect_custMenuPressOK_8028D3A(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_custMenuPressOK_8028D3A){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Menu-state fields and the jump offset that triggers scrollStrip_update_8026BF4. */
enum { JUMP_OFFSET_SCROLL_STRIP_UPDATE = 8 };

/* custMenuPressOK_8028D3A: after confirming the selected chips, run the pending
 * action or cursor-animation step, then queue the select sound.
 * The menu is a state pointer. The wrappers pass guest addresses as u32, so the
 * pointer is converted through uintptr_t at each call boundary. */
static void custMenu_pressOK(S20364C0 *menu) {
    /* Confirm and process the selected chips; the menu base may change. */
    call_custMenu_confirmAndProcessSelectedChips_8029110_result confirm =
        call_custMenu_confirmAndProcessSelectedChips_8029110((uintptr_t)menu);
    menu = (S20364C0 *)(uintptr_t)confirm.r5;

    /* Reset the selected-chip state; its sound argument and cursor phase carry on. */
    call_custom_resetSelectedChipState_80293F8_result reset =
        call_custom_resetSelectedChipState_80293F8((uintptr_t)menu);
    u32 soundArg = reset.r2;
    u32 cursorPhaseArg = reset.r3;

    if (menu->HasPendingAction != 0) {
        /* Queue the pending action's emotion sprite request. */
        call_battle_queueEmotionSpriteRequestBit_802937A_result pending =
            call_battle_queueEmotionSpriteRequestBit_802937A(menu);
        menu = (S20364C0 *)(uintptr_t)pending.r5;
    } else if (menu->CursorAnimPhase != 0) {
        /* Advance the cursor animation by requesting a transformation. */
        call_sub_80293B0(cursorPhaseArg, (uintptr_t)menu);
    }

    /* Trigger scrollStrip_update_8026BF4 via custMenuMainMaybe_8026A88. */
    menu->JumpOffset01 = JUMP_OFFSET_SCROLL_STRIP_UPDATE;
    /* The original clears StateHandled with a halfword store that also covers CustMenuStep. */
    menu->StateHandled = 0;
    menu->CustMenuStep = 0;

    /* The sound call's flags (c, v) are the last flag-setting result. */
    call_PlaySoundEffect_custMenuPressOK_8028D3A(SOUND_SELECT_82, soundArg);
}

Next custMenuPressOK_8028D3A(void) {
    /* register form: the original's push {lr} sets the stack depth of its callees, and a
     * handler reached from them receives a stack address in r7. */
    SP -= 4;
    custMenu_pressOK(G(S20364C0, R5));
    SP += 4;
    R0 = 0;
    RETURN_TO_CALLER();
}

/* ── customScreen_confirmChipSelect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; Rec_sub_802A034_result_customScreen_confirmChipSelect_r5 *r5; u32 r6; } call_sub_802A034_result_customScreen_confirmChipSelect;
/* register form: generated wrapper: sub_802A034 has no typed C interface yet */
static inline call_sub_802A034_result_customScreen_confirmChipSelect call_sub_802A034_customScreen_confirmChipSelect(void) {
    GUEST_CALL(sub_802A034);
    return (call_sub_802A034_result_customScreen_confirmChipSelect){ R0, G(Rec_sub_802A034_result_customScreen_confirmChipSelect_r5, R5), R6 };
}

typedef struct { u32 r4, r5, r6, r7; } call_sprite_CopyObjTilesToVramSlot_80281D4_result_customScreen_confirmChipSelect;
/* register form: generated wrapper: sprite_CopyObjTilesToVramSlot_80281D4 has no typed C interface yet */
static inline call_sprite_CopyObjTilesToVramSlot_80281D4_result_customScreen_confirmChipSelect call_sprite_CopyObjTilesToVramSlot_80281D4_customScreen_confirmChipSelect(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(sprite_CopyObjTilesToVramSlot_80281D4);
    return (call_sprite_CopyObjTilesToVramSlot_80281D4_result_customScreen_confirmChipSelect){ R4, R5, R6, R7 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_customScreen_redrawChipSlot_8029CD4_result;
/* register form: generated wrapper: customScreen_redrawChipSlot_8029CD4 has no typed C interface yet */
static inline call_customScreen_redrawChipSlot_8029CD4_result call_customScreen_redrawChipSlot_8029CD4(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(customScreen_redrawChipSlot_8029CD4);
    return (call_customScreen_redrawChipSlot_8029CD4_result){ R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4; S20364C0 *r5; u32 r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_customScreen_confirmChipSelect;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_customScreen_confirmChipSelect call_PlaySoundEffect_customScreen_confirmChipSelect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_customScreen_confirmChipSelect){ R1, R2, R3, R4, G(S20364C0, R5), R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* customScreen_confirmChipSelect at 0x08028D6C */

/* Confirm adding the chip under the cursor to the selection list.
 * Returns 0 on success (chip added), 1 on rejection (pending anim or 5 slots full). */
static u32 confirm_chip_select(u32 r2_in, Rec_confirm_chip_select_r4 *r4, S20364C0 *r5) {
    /* A chip-select animation is already in progress – refuse */
    if (r4->unk_07 != 0) {
        call_PlaySoundEffect_customScreen_confirmChipSelect(SOUND_CANT_JACK_IN, r2_in);
        return 1;
    }

    /* The selection list holds at most 5 chips */
    u32 count = r5->NumChipsSelected;
    if (count >= 5) {
        call_PlaySoundEffect_customScreen_confirmChipSelect(SOUND_CANT_JACK_IN, r2_in);
        return 1;
    }

    /* Append the cursor chip: store cursor pos into slot array at offset (count + 0x48) */
    r5->NumChipsSelected = count + 1;
    ST8((u32)(uintptr_t)r5 + count + 0x48, r5->ChipSelectCursorPos);

    /* Resolve the 16-bit chip ID from the toolkit pointer */
    u32 chip_id = *r4->unk_08;

    /* Process the selection (updates internal list, returns modified r5/r6) */
    call_sub_802A034_result_customScreen_confirmChipSelect a034 = call_sub_802A034_customScreen_confirmChipSelect();

    /* Copy the chip's tile pattern into its VRAM object slot */
    u32 slot1 = (u32)a034.r5->unk_08 - 1;
    call_sprite_CopyObjTilesToVramSlot_80281D4_result_customScreen_confirmChipSelect spr =
        call_sprite_CopyObjTilesToVramSlot_80281D4_customScreen_confirmChipSelect(a034.r0, slot1);

    /* Redraw the chip slot on screen */
    u32 slot2 = LD8(spr.r5 + 8) - 1;
    call_customScreen_redrawChipSlot_8029CD4_result red =
        call_customScreen_redrawChipSlot_8029CD4(slot2, 1, 0);

    /* Confirmation blip */
    call_PlaySoundEffect_result_customScreen_confirmChipSelect snd = call_PlaySoundEffect_customScreen_confirmChipSelect(SOUND_MENU_SELECT, red.r2);

    /* Arm the chip-select animation tick (offset 0x48 triggers handler) */
    snd.r5->JumpOffset01 = 0x48;
    snd.r5->StateHandledAndCustMenuStep = 0;

    return 0;
}

/* customScreen_confirmChipSelect(r2, r4, r5, r10) -> r0, r5, r6, r10 */
Next customScreen_confirmChipSelect(void) {
    R0 = confirm_chip_select(R2, G(Rec_confirm_chip_select_r4, R4), G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── custMenuConfirmMarkedEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_player_side(Toolkit *toolkit);
/* generated wrapper: battle_getStateByte0d_800A7E2 calls its typed function battle_player_side directly (C values, no guest registers) */
static inline u32 call_battle_getStateByte0d_800A7E2(void) {
    return battle_player_side(G(Toolkit, A_eToolkit));
}

Table32Entry table32_entry_address(u32 index);
/* generated wrapper: getTableEntryPtr32_802D064 calls its typed function table32_entry_address directly (C values, no guest registers) */
static inline u32 call_getTableEntryPtr32_802D064(u32 index) {
    return table32_entry_address(index).entry;
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_custMenuPressOK_8028D3A_result;
/* register form: generated wrapper: custMenuPressOK_8028D3A has no typed C interface yet */
static inline call_custMenuPressOK_8028D3A_result call_custMenuPressOK_8028D3A(u32 r5) {
    R5 = r5;
    GUEST_CALL(custMenuPressOK_8028D3A);
    return (call_custMenuPressOK_8028D3A_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Mark the Custom Menu entry for the current battle state as confirmed, raise the
 * confirm flag, then run the normal "OK" press. Always returns 0. */
static u32 confirm_marked_entry(u32 r5) {
    u32 state = call_battle_getStateByte0d_800A7E2();
    u32 entry = call_getTableEntryPtr32_802D064(state);

    ST8(entry + 8, 1);
    ST8(A_byte_20349A4, 1);

    call_custMenuPressOK_8028D3A(r5);
    return 0;
}

/* custMenuConfirmMarkedEntry(r5) -> r0 */
/* register form: a handler reached through custMenuPressOK is passed a stack address in r7,
 * so the original's 4-byte frame (push {lr}) must be kept for it to see the same value */
Next custMenuConfirmMarkedEntry(void) {
    SP -= 4;
    R0 = confirm_marked_entry(R5);
    SP += 4;
    RETURN_TO_CALLER();
}

/* ── custMenu_tryJackInSelectedChip_8028DD6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_sub_8028DD6;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_8028DD6 call_PlaySoundEffect_sub_8028DD6(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_8028DD6){ R1, R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define ENTRY_KIND_SHIFTED 5     /* an entry of this kind belongs to the record 0xC bytes before it */
#define ENTRY_SHIFT        0xC
#define ENTRY_BLOCKED      7     /* offset of the "can't jack in" byte */
#define CUST_JUMP_JACK_IN  0x28  /* menu state that goes on to run the jack-in */
#define SOUND_JACK_IN      0x182

/* Try to jack in from the menu. If allowed, switch the menu (at `menu`) to the
 * jack-in state and play its sound; otherwise just play the refusal sound.
 * *entry is stepped back to the owning record when needed, and *kind receives
 * the kind of the entry as it was first read.
 * Returns 0 if jacking in, 1 if it is not possible. */
static u32 try_jack_in_sub_8028DD6(u32 *entry, u32 *kind, S20364C0 *menu, u32 r2) {
    *kind = LD8(*entry);
    if (*kind == ENTRY_KIND_SHIFTED)
        *entry -= ENTRY_SHIFT;

    if (LD8(*entry + ENTRY_BLOCKED) != 0) {
        call_PlaySoundEffect_sub_8028DD6(SOUND_CANT_JACK_IN, r2);
        return 1;
    }

    menu->JumpOffset01 = CUST_JUMP_JACK_IN;
    menu->StateHandledAndCustMenuStep = 0;
    call_PlaySoundEffect_sub_8028DD6(SOUND_JACK_IN, r2);
    return 0;
}

/* custMenu_tryJackInSelectedChip_8028DD6(r2, r4 = entry, r5 = menu state)
 * -> r0 = refused, r1 = entry kind, r4 = record used; NZ from r0 */
Next custMenu_tryJackInSelectedChip_8028DD6(void) {
    u32 entry = R4;
    u32 kind;
    u32 refused = try_jack_in_sub_8028DD6(&entry, &kind, G(S20364C0, R5), R2);
    R1 = kind;
    R4 = entry;
    R0 = refused;
    SET_FLAGS_NZ(refused);
    RETURN_TO_CALLER();
}

/* ── ow_tryJackIn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r10; bool c, v; } call_PlaySoundEffect_result_ow_tryJackIn;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_ow_tryJackIn call_PlaySoundEffect_ow_tryJackIn(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_ow_tryJackIn){ R1, R2, R3, R4, R5, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    JACK_IN_RECORD_TYPE_9 = 9,      /* record type that defers to the record 12 bytes before it */
    JACK_IN_RECORD_STRIDE = 0xC,
    JACK_IN_BLOCKED_OFFSET = 7,     /* record byte: nonzero means jacking in is not allowed */
    JACK_IN_STATE_OFFSET = 1,       /* byte in the r5 state block */
    JACK_IN_STEP_OFFSET = 2,        /* halfword in the r5 state block */
    JACK_IN_STATE_START = 0x38
};

/* Try to jack in at the spot described by `record`.
 * On success, play the select sound, switch the state block to the jack-in state and return 0.
 * Otherwise play the "can't jack in" sound and return 1.
 * `sound_r2` is passed through to PlaySoundEffect. */
static u32 try_jack_in(u32 record, Rec_try_jack_in_state *state, u32 sound_r2) {
    if (LD8(record) == JACK_IN_RECORD_TYPE_9)
        record -= JACK_IN_RECORD_STRIDE;

    if (LD8(record + JACK_IN_BLOCKED_OFFSET) != 0) {
        call_PlaySoundEffect_ow_tryJackIn(SOUND_CANT_JACK_IN, sound_r2);
        return 1;
    }

    call_PlaySoundEffect_ow_tryJackIn(SOUND_MENU_SELECT, sound_r2);
    state->unk_01 = JACK_IN_STATE_START;
    state->unk_02 = 0;
    return 0;
}

/* ow_tryJackIn(r4 = jack-in record, r5 = state block, r2 = sound argument) -> r0 */
Next ow_tryJackIn(void) {
    R0 = try_jack_in(R4, G(Rec_try_jack_in_state, R5), R2);
    RETURN_TO_CALLER();
}

/* ── nullsub_59 ── */
/* nullsub_59 (08028E30): an empty stub. The original only does `mov pc, lr`,
 * so there is nothing to compute and no registers or flags change. */
static void nullsub_59_body(void) {
}

/* nullsub_59(void): no inputs, no outputs; returns straight to the caller. */
Next nullsub_59(void) {
    nullsub_59_body();
    RETURN_TO_CALLER();
}

/* ── customScreen_ExitSequence_8028E32 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py).
 * The out_N fields are results whose game meaning the symbol summaries do not give yet;
 * slot is the chip-list slot the callee hands back. */
typedef struct { u32 out_4, slot, out_6, out_7; } call_classifyActiveChipElements_8028E4C_result;
/* register form: generated wrapper: classifyActiveChipElements_8028E4C has no typed C interface yet */
static inline call_classifyActiveChipElements_8028E4C_result call_classifyActiveChipElements_8028E4C(S20364C0 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(classifyActiveChipElements_8028E4C);
    return (call_classifyActiveChipElements_8028E4C_result){ R4, R5, R6, R7 };
}

typedef struct { u32 out_3, out_4, slot, out_6, out_7; } call_updateCustomScreen_WhenUnselectingChip_8028EC8_result;
/* register form: generated wrapper: updateCustomScreen_WhenUnselectingChip_8028EC8 has no typed C interface yet */
static inline call_updateCustomScreen_WhenUnselectingChip_8028EC8_result call_updateCustomScreen_WhenUnselectingChip_8028EC8(u32 r5) {
    R5 = r5;
    GUEST_CALL(updateCustomScreen_WhenUnselectingChip_8028EC8);
    return (call_updateCustomScreen_WhenUnselectingChip_8028EC8_result){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 out_3, out_4, slot, out_6, out_7; } call_battle_updateActiveChipSlotB_state_8028F48_result;
/* register form: generated wrapper: battle_updateActiveChipSlotB_state_8028F48 has no typed C interface yet */
static inline call_battle_updateActiveChipSlotB_state_8028F48_result call_battle_updateActiveChipSlotB_state_8028F48(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_updateActiveChipSlotB_state_8028F48);
    return (call_battle_updateActiveChipSlotB_state_8028F48_result){ R3, R4, R5, R6, R7 };
}

void update_extra_slot_chip_keep_flag(u8 *battle_base);
/* generated wrapper: battle_updateExtraSlotChipKeepFlag_8028F84 calls its typed function update_extra_slot_chip_keep_flag directly (C values, no guest registers) */
static inline void call_battle_updateExtraSlotChipKeepFlag_8028F84(u8 *battle_base) {
    update_extra_slot_chip_keep_flag(battle_base);
}

typedef struct {
    u32 out_1, out_2, out_3, out_4; S20364C0 *slot; u32 out_6, out_7, out_8, out_9, out_10, out_11, out_12;
    bool carry, overflow;
} call_battle_customScreenReloadFromChipEntries_8028250_result;
/* register form: generated wrapper: battle_customScreenReloadFromChipEntries_8028250 has no typed C interface yet */
static inline call_battle_customScreenReloadFromChipEntries_8028250_result call_battle_customScreenReloadFromChipEntries_8028250(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_customScreenReloadFromChipEntries_8028250);
    return (call_battle_customScreenReloadFromChipEntries_8028250_result){ R1, R2, R3, R4, G(S20364C0, R5), R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Exit sequence of the custom screen: finish each chip-slot update in order, then
 * reload the chip entries in mode 0. Returns the slot the final reload leaves behind. */
S20364C0 *customScreen_exitSequence(S20364C0 *selectedSlot) {
    S20364C0 *slot = G(S20364C0, call_classifyActiveChipElements_8028E4C(selectedSlot).slot);
    slot = G(S20364C0, call_updateCustomScreen_WhenUnselectingChip_8028EC8((u32)(uintptr_t)slot).slot);
    slot = G(S20364C0, call_battle_updateActiveChipSlotB_state_8028F48((u32)(uintptr_t)slot).slot);
    call_battle_updateExtraSlotChipKeepFlag_8028F84((u8 *)slot);

    return call_battle_customScreenReloadFromChipEntries_8028250(0).slot;
}

/* Thin adapter: the selected slot comes in on R5; the final slot goes back out on R5. */
Next customScreen_ExitSequence_8028E32(void) {
    R5 = (u32)(uintptr_t)customScreen_exitSequence(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── classifyActiveChipElements_8028E4C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_classify_active_chip_elements_chipLoc *r0; } call_getLocOfActiveChips_8027E1C_result_classifyActiveChipElements_8028E4C;
/* register form: generated wrapper: getLocOfActiveChips_8027E1C has no typed C interface yet */
static inline call_getLocOfActiveChips_8027E1C_result_classifyActiveChipElements_8028E4C call_getLocOfActiveChips_8027E1C_classifyActiveChipElements_8028E4C(u32 r0) {
    R0 = r0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return (call_getLocOfActiveChips_8027E1C_result_classifyActiveChipElements_8028E4C){ G(Rec_classify_active_chip_elements_chipLoc, R0) };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7; } call_getChipID_802A54E_result;
/* register form: generated wrapper: getChipID_802A54E has no typed C interface yet */
static inline call_getChipID_802A54E_result call_getChipID_802A54E(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChipID_802A54E);
    return (call_getChipID_802A54E_result){ R0, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r3, r4, r5, r6, r7; } call_chipIDIs13f_8029FF4_result;
/* register form: generated wrapper: chipIDIs13f_8029FF4 has no typed C interface yet */
static inline call_chipIDIs13f_8029FF4_result call_chipIDIs13f_8029FF4(u32 r0) {
    R0 = r0;
    GUEST_CALL(chipIDIs13f_8029FF4);
    return (call_chipIDIs13f_8029FF4_result){ R0, R1, R3, R4, R5, R6, R7 };
}

/* Active-chip classification (bn6f 0x08028E4C).
 * Walks the chip slots of the battle object at base. Writes the element of a
 * special-element chip to base+0xA, and the collected chip ID and element to
 * base+0x20 and base+9. The original restores r4, r6 and r7 from the stack on
 * return, so the adapter writes no result registers. */

#define ACTIVE_CHIP_FIRST_SLOT  0x48         /* first chip slot offset */
#define ELEMENT_NONE            0x1A         /* no element collected yet */
#define ELEMENT_MIXED           0xFF         /* chips with different elements were seen */
#define ELEMENT_RANGE_LO        0x1B         /* these elements go straight to base+0xA */
#define ELEMENT_RANGE_HI        0x1C
#define CHIP_ID_NONE            0xFFFFFFFFu  /* no chip ID collected yet */
#define CHIP_ID_MIXED           0xFFFFFFFEu  /* chips with different IDs were seen */

static void classify_active_chip_elements(S20364C0 *base) {
    u32 chipId = CHIP_ID_NONE;
    u32 element = ELEMENT_NONE;
    u32 slot = ACTIVE_CHIP_FIRST_SLOT;
    u32 remaining;

    base->Unk_0a = 0;
    remaining = base->NumChipsSelected;

    while (remaining != 0) {
        Rec_classify_active_chip_elements_chipLoc *chipLoc = call_getLocOfActiveChips_8027E1C_classifyActiveChipElements_8028E4C(LD8((u32)(uintptr_t)base + slot)).r0;

        if (chipLoc->unk_00 == 0) {    /* skip chips whose flag byte is set */
            u32 chipInfo = call_getChipID_802A54E(LD16(chipLoc->unk_08)).r0;
            u32 chipIdLow = chipInfo & 0x1FF;   /* low 9 bits: chip ID */
            u32 chipElement = chipInfo >> 9;    /* high bits: element */

            if (call_chipIDIs13f_8029FF4(chipIdLow).r0 == 0) {
                if (chipElement >= ELEMENT_RANGE_LO && chipElement <= ELEMENT_RANGE_HI) {
                    base->Unk_0a = chipElement;
                } else {
                    if (chipElement != ELEMENT_NONE) {
                        if (element == ELEMENT_NONE)
                            element = chipElement;
                        else if (element != chipElement)
                            element = ELEMENT_MIXED;
                    }
                    if (chipId == CHIP_ID_NONE)
                        chipId = chipIdLow;
                    else if (chipId != chipIdLow)
                        chipId = CHIP_ID_MIXED;
                }
            }
        }

        remaining--;
        slot++;
    }

    base->Unk_20 = chipId;
    base->Unk_09 = element;
}

Next classifyActiveChipElements_8028E4C(void) {
    classify_active_chip_elements(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── updateCustomScreen_WhenUnselectingChip_8028EC8 ── */
/* register form: calls getLocOfActiveChips_8027E1C outside this file, which has no typed C interface yet */
static u32 get_loc_of_active_chips(u32 param) {
    u32 s2 = R2, s3 = R3, s4 = R4, s5 = R5, s6 = R6, s7 = R7;
    R0 = param;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    u32 res = R0;
    R2 = s2; R3 = s3; R4 = s4; R5 = s5; R6 = s6; R7 = s7;
    return res;
}

/* register form: calls getChipID_802A54E outside this file, which has no typed C interface yet */
static u32 get_chip_id(u16 raw_data) {
    u32 s1 = R1, s2 = R2, s3 = R3, s4 = R4, s5 = R5, s6 = R6, s7 = R7;
    R0 = (u32)raw_data;
    GUEST_CALL(getChipID_802A54E);
    u32 res = R0;
    R1 = s1; R2 = s2; R3 = s3; R4 = s4; R5 = s5; R6 = s6; R7 = s7;
    return res;
}

/* register form: calls chipIDIs13f_8029FF4 outside this file, which has no typed C interface yet */
static bool chip_id_is_13f(u32 id) {
    u32 s2 = R2, s3 = R3, s4 = R4, s5 = R5, s6 = R6, s7 = R7;
    R0 = id;
    GUEST_CALL(chipIDIs13f_8029FF4);
    bool res = R0 != 0;
    R2 = s2; R3 = s3; R4 = s4; R5 = s5; R6 = s6; R7 = s7;
    return res;
}

#define SLOT_SIZE 12
#define MAX_ACTIVE_SLOTS 10
#define STAR_CODE 0x1A
#define SPECIAL_CODE_LO 0x1B
#define SPECIAL_CODE_HI 0x1C
#define ACTIVE_CHIP_OFF 0x20
#define SELECTED_COUNT_OFF 8
#define MONOCODE_OFF 9
#define ACTIVE_CODE_OFF 0x0A
#define SELECTED_FLAG_OFF 7

/*
 * Mark each of the 10 active-chip slots as selectable (0) or unselectable (1).
 * state: custom-screen control block.
 * Returns the final scratch value that the loop leaves in r2 (used as output).
 */
static u32 update_chip_slot_selections(S20364C0 *state, u32 r2_scratch) {
    u32 slot = get_loc_of_active_chips(0);

    for (int i = 0; i < MAX_ACTIVE_SLOTS; i++) {
        /* Skip non-empty slots and slots already marked "selected" (2) */
        if (LD8(slot) != 0) { slot += SLOT_SIZE; continue; }
        if (LD8(slot + SELECTED_FLAG_OFF) == 2) { slot += SLOT_SIZE; continue; }

        /* If 5 or more chips already selected, no more can be added */
        if ((u32)state->NumChipsSelected >= 5) {
            ST8(slot + SELECTED_FLAG_OFF, 1);
            slot += SLOT_SIZE;
            continue;
        }

        /* Decode the chip's code and ID from its data pointer */
        u16 *data_ptr = G(u16, LD32(slot + 8));
        u32 chip_val = get_chip_id(*data_ptr);
        u32 code = chip_val >> 9;
        u32 id = chip_val & 0x1FF;
        u32 flag = 0;  /* assume selectable; set to 1 if a check rejects it */

        /* Chips with special ID 0x13f are always selectable */
        if (chip_id_is_13f(id)) {
            ST8(slot + SELECTED_FLAG_OFF, flag);
            slot += SLOT_SIZE;
            continue;
        }

        /* Codes 0x1B–0x1C: special active-code gating */
        if (code >= SPECIAL_CODE_LO && code <= SPECIAL_CODE_HI) {
            u32 active_code = state->Unk_0a;
            if (active_code == 0) {
                flag = 0;
            } else if (active_code == code) {
                flag = 0;
            } else {
                flag = 1;
            }
            ST8(slot + SELECTED_FLAG_OFF, flag);
            slot += SLOT_SIZE;
            continue;
        }

        /* Normal code path: check against active chip */
        {
            s32 active_chip = (s16)state->Unk_20;
            r2_scratch = active_chip;

            if (active_chip != -1 && id == active_chip) {
                ST8(slot + SELECTED_FLAG_OFF, flag);  /* selectable */
                slot += SLOT_SIZE;
                continue;
            }
        }

        /* Monocode path (active_chip == -1, or chip ID didn't match active) */
        {
            u32 mono = state->Unk_09;
            r2_scratch = mono;

            if (mono == 0xFF) {
                flag = 1;
                ST8(slot + SELECTED_FLAG_OFF, flag);
                slot += SLOT_SIZE;
                continue;
            }

            if (mono == STAR_CODE) {
                /* All selected chips are stars so far → always compatible */
                ST8(slot + SELECTED_FLAG_OFF, flag);
                slot += SLOT_SIZE;
                continue;
            }
        }

        /* Mixed codes: star wildcard or exact monocode match required */
        if (code == STAR_CODE) {
            /* Chip is a star → selectable regardless of monocode */
            flag = 0;
        } else if (code == r2_scratch) {
            /* Chip code matches the current monocode */
            flag = 0;
        } else {
            flag = 1;
        }
        ST8(slot + SELECTED_FLAG_OFF, flag);
        slot += SLOT_SIZE;
    }

    return r2_scratch;
}

/* updateCustomScreen_WhenUnselectingChip_8028EC8(r2,r4,r5,r6,r7,r10) -> r2,r3; r4,r5,r6,r7 preserved */
Next updateCustomScreen_WhenUnselectingChip_8028EC8(void) {
    R2 = update_chip_slot_selections(G(S20364C0, R5), R2);
    R3 = 0;
    RETURN_TO_CALLER();
}

/* ── battle_updateActiveChipSlotB_state_8028F48 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_update_chip_slot_b_state_slot *r0; } call_getLocOfActiveChips_8027E1C_result_battle_updateActiveChipSlotB_state_8028F48;
/* register form: generated wrapper: getLocOfActiveChips_8027E1C has no typed C interface yet */
static inline call_getLocOfActiveChips_8027E1C_result_battle_updateActiveChipSlotB_state_8028F48 call_getLocOfActiveChips_8027E1C_battle_updateActiveChipSlotB_state_8028F48(u32 r0) {
    R0 = r0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return (call_getLocOfActiveChips_8027E1C_result_battle_updateActiveChipSlotB_state_8028F48){ G(Rec_update_chip_slot_b_state_slot, R0) };
}

typedef struct { u32 r0, r3, r4; Rec_battle_checkEmotionAllowsAction_802A57E_result_r5 *r5; } call_battle_checkEmotionAllowsAction_802A57E_result;
/* register form: generated wrapper: battle_checkEmotionAllowsAction_802A57E has no typed C interface yet */
static inline call_battle_checkEmotionAllowsAction_802A57E_result call_battle_checkEmotionAllowsAction_802A57E(S20364C0 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_checkEmotionAllowsAction_802A57E);
    return (call_battle_checkEmotionAllowsAction_802A57E_result){ R0, R3, R4, G(Rec_battle_checkEmotionAllowsAction_802A57E_result_r5, R5) };
}

/* Chip slot B: when its chip is in state 2 (and not already marked 2), clear
 * the slot's flag to 0 if the battle object allows the action, else set it to 1. */
static void update_chip_slot_b_state(S20364C0 *battle) {
    Rec_update_chip_slot_b_state_slot *slot = call_getLocOfActiveChips_8027E1C_battle_updateActiveChipSlotB_state_8028F48(0xB).r0;
    u8 allowed = 0;
    call_battle_checkEmotionAllowsAction_802A57E_result emotion;

    /* Chip must be in state 2 and not already flagged as 2 (offset 7). */
    if (slot->unk_00 != 2 || slot->unk_07 == 2)
        return;

    /* Low emotion levels (< 5) are checked against the emotion rules. */
    if ((u32)battle->NumChipsSelected < 5) {
        emotion = call_battle_checkEmotionAllowsAction_802A57E(battle);
        /* Use the battle object pointer as the callee left it. */
        if (emotion.r0 != 0 && emotion.r5->unk_19 == 0)
            allowed = 1;
    }

    slot->unk_07 = allowed ? 0 : 1;
}

/* battle_updateActiveChipSlotB_state_8028F48: input r5 = battle object pointer. */
Next battle_updateActiveChipSlotB_state_8028F48(void) {
    update_chip_slot_b_state(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updateExtraSlotChipKeepFlag_8028F84 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_update_extra_slot_chip_keep_flag_slot *r0; } call_getLocOfActiveChips_8027E1C_result_battle_updateExtraSlotChipKeepFlag_8028F84;
/* register form: generated wrapper: getLocOfActiveChips_8027E1C has no typed C interface yet */
static inline call_getLocOfActiveChips_8027E1C_result_battle_updateExtraSlotChipKeepFlag_8028F84 call_getLocOfActiveChips_8027E1C_battle_updateExtraSlotChipKeepFlag_8028F84(u32 r0) {
    R0 = r0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return (call_getLocOfActiveChips_8027E1C_result_battle_updateExtraSlotChipKeepFlag_8028F84){ G(Rec_update_extra_slot_chip_keep_flag_slot, R0) };
}

/* Sets the keep flag (byte +7) of the active chip slot record to 1 or 0.
 * The record is found via getLocOfActiveChips(8). Its flag becomes 0 only when
 * the record is in state 8 and not already 2 or 3, the battle state's byte +8
 * is nonzero, and the chip it names has a zero first byte. Otherwise it becomes 1. */
void update_extra_slot_chip_keep_flag(u8 *battle_base) {
    Rec_update_extra_slot_chip_keep_flag_slot *slot = call_getLocOfActiveChips_8027E1C_battle_updateExtraSlotChipKeepFlag_8028F84(8).r0;
    if (slot->unk_00 != 8)
        return;
    u8 slot_state = slot->unk_07;
    if (slot_state == 2)
        return;

    u8 keep_flag = 1;
    if (slot_state != 3 && battle_base[8] != 0) {
        u32 chip_offset = battle_base[8] + 0x47;
        Rec_update_extra_slot_chip_keep_flag_slot *chip_record = call_getLocOfActiveChips_8027E1C_battle_updateExtraSlotChipKeepFlag_8028F84(battle_base[chip_offset]).r0;
        if (chip_record->unk_00 == 0)
            keep_flag = 0;
    }
    slot->unk_07 = keep_flag;
}

/* battle_updateExtraSlotChipKeepFlag_8028F84: r5 = battle state base; r4, r6, r7 are
 * restored by the original's pop, so they are left untouched. */
Next battle_updateExtraSlotChipKeepFlag_8028F84(void) {
    update_extra_slot_chip_keep_flag(G(u8, R5));
    RETURN_TO_CALLER();
}

/* ── sub_8028FC0 ── */
/*
 * sub_8028FC0: Proposed name: battle_refreshActiveChipStatusFlags_8028FC0. Updates per-chip status bytes in the
 * active chip entry based on whether a chip has a specific data flag set.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08028FC0-08029032 THUMB, bn6f asm03_0.s:6495). Contract: inputs r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8028FC0_typed) */
static Next L_sub_8028FC0(void) {
#define SAVE do { R0 = r0; R1 = r1; R4 = r4; R6 = r6; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 08028FC0: push {r4,r6,r7,lr} */
    { u32 a = SP - 16; SP = a;
      ST32(a, r4);
      ST32(a + 4, r6);
      ST32(a + 8, r7);
      ST32(a + 12, lr);
    }
    /* 08028FC2: mov r0, #8 */
    r0 = 8;
    /* 08028FC4: bl getLocOfActiveChips_8027E1C // (int a1) -> void* */
    { R0 = r0; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8028FC8 | 1u; CALL_LEAF(getLocOfActiveChips_8027E1C, 0x8028FC8); SYNC_CHECK(0x8028FC8, R4, R5, R6, R7); r0 = R0; lr = LR; RET_ASSERT(0x8028FC8); }
    /* 08028FC8: mov r4, r0 */
    r4 = r0;
    /* 08028FCA: ldrb r0, [r4] */
    r0 = LD8(r4);
    /* 08028FCC: cmp r0, #6 */
    if (r0 != 6) goto L_08029030;
    /* 08028FCE: bne locret_8029030 */
    /* 08028FD0: ldrb r0, [r5,#8] */
    r0 = LD8(r5 + 8);
    /* 08028FD2: cmp r0, #0 */
    if (r0 == 0) goto L_0802901C;
    /* 08028FD4: beq loc_802901C */
    /* 08028FD6: add r0, #0x47 */
    r0 = r0 + 0x47;
    /* 08028FD8: ldrb r0, [r5,r0] */
    r0 = LD8(r5 + r0);
    /* 08028FDA: mov r7, r0 */
    r7 = r0;
    /* 08028FDC: bl getLocOfActiveChips_8027E1C // (int a1) -> void* */
    { R0 = r0; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8028FE0 | 1u; CALL_LEAF(getLocOfActiveChips_8027E1C, 0x8028FE0); SYNC_CHECK(0x8028FE0, R4, R5, R6, R7); r0 = R0; lr = LR; RET_ASSERT(0x8028FE0); }
    /* 08028FE0: ldrb r1, [r0] */
    r1 = LD8(r0);
    /* 08028FE2: cmp r1, #0 */
    if (r1 != 0) goto L_0802901C;
    /* 08028FE4: bne loc_802901C */
    /* 08028FE6: ldrb r1, [r0,#5] */
    r1 = LD8(r0 + 5);
    /* 08028FE8: cmp r1, #0 */
    if (r1 != 0) goto L_0802901C;
    /* 08028FEA: bne loc_802901C */
    /* 08028FEC: ldr r0, [r0,#8] */
    r0 = LD32(r0 + 8);
    /* 08028FEE: ldrh r0, [r0] */
    r0 = LD16(r0);
    /* 08028FF0: bl getChipID_802A54E // (int a1) -> int */
    { R0 = r0; R1 = r1; R4 = r4; R7 = r7; SYNC_SNAP(R5, R6) LR = (u32)0x8028FF4 | 1u; CALL_LEAF(getChipID_802A54E, 0x8028FF4); SYNC_CHECK(0x8028FF4, R5, R6); r0 = R0; lr = LR; RET_ASSERT(0x8028FF4); }
    /* 08028FF4: lsl r0, r0, #0x17 */
    r0 = (r0 << 23);
    /* 08028FF6: lsr r0, r0, #0x17 */
    r0 = (r0 >> 23);
    /* 08028FF8: mov r6, r0 */
    r6 = r0;
    /* 08028FFA: bl getChip8021DA8 // (which_chip: i32) -> *const ChipData */
    { R0 = r0; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x8028FFE | 1u; CALL_LEAF(getChip8021DA8, 0x8028FFE); SYNC_CHECK(0x8028FFE, R4, R5, R6, R7); r0 = R0; lr = LR; RET_ASSERT(0x8028FFE); }
    /* 08028FFE: ldrb r0, [r0,#9] */
    r0 = LD8(r0 + 9);
    /* 08029000: mov r1, #2 */
    r1 = 2;
    /* 08029002: tst r0, r1 */
    if ((r0 & r1) == 0) goto L_0802901C;
    /* 08029004: beq loc_802901C */
    /* 08029006: ldrb r0, [r4,#7] */
    r0 = LD8(r4 + 7);
    /* 08029008: cmp r0, #2 */
    if (r0 == 2) goto L_08029010;
    /* 0802900A: beq loc_8029010 */
    /* 0802900C: mov r0, #0 */
    r0 = 0;
    /* 0802900E: strb r0, [r4,#7] */
    ST8(r4 + 7, r0);
L_08029010:;
    /* 08029010: ldrb r0, [r4,#0x13] */
    r0 = LD8(r4 + 0x13);
    /* 08029012: cmp r0, #2 */
    if (r0 == 2) goto L_08029030;
    /* 08029014: beq locret_8029030 */
    /* 08029016: mov r0, #0 */
    r0 = 0;
    /* 08029018: strb r0, [r4,#0x13] */
    ST8(r4 + 0x13, r0);
    /* 0802901A: b locret_8029030 */
    goto L_08029030;
L_0802901C:;
    /* 0802901C: ldrb r0, [r4,#7] */
    r0 = LD8(r4 + 7);
    /* 0802901E: cmp r0, #2 */
    if (r0 == 2) goto L_08029026;
    /* 08029020: beq loc_8029026 */
    /* 08029022: mov r0, #1 */
    r0 = 1;
    /* 08029024: strb r0, [r4,#7] */
    ST8(r4 + 7, r0);
L_08029026:;
    /* 08029026: ldrb r0, [r4,#0x13] */
    r0 = LD8(r4 + 0x13);
    /* 08029028: cmp r0, #2 */
    if (r0 == 2) goto L_08029030;
    /* 0802902A: beq locret_8029030 */
    /* 0802902C: mov r0, #1 */
    r0 = 1;
    /* 0802902E: strb r0, [r4,#0x13] */
    ST8(r4 + 0x13, r0);
L_08029030:;
    /* 08029030: pop {r4,r6,r7,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      r6 = LD32(a + 4);
      r7 = LD32(a + 8);
      u32 t = LD32(a + 12);
      SP = a + 16;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void sub_8028FC0_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sub_8028FC0);
    LR = return_address;
}

/*
 * sub_8028FC0(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_8028FC0(void) {
    sub_8028FC0_typed(R5);
    return DONE;
}

/* ── customScreen_ExitAction_8029032 ── */
#define TILE_VRAM_SLOT    0x1FF
#define SOUND_CONFIRM     0x1D2  /* 0xd3 + 0xff */
#define CHIP_ATTR_OFFSET  0x55   /* base offset for pending-jack-in attribute */

/* register form: calls PlaySoundEffect outside this file, which has no typed C interface yet */
static void play_sound_sub_8029032(u32 sound_id) {
    R0 = sound_id;
    GUEST_CALL(PlaySoundEffect);
}

/* register form: calls battle_ClearPendingEventFlag_802A0EC outside this file, which has no typed C interface yet */
static void clear_pending_event_flag(void) {
    GUEST_CALL(battle_ClearPendingEventFlag_802A0EC);
}

/* register form: calls getLocOfActiveChips_8027E1C outside this file, which has no typed C interface yet */
static Rec_custom_screen_exit_action_chip_ptr *get_active_chips_loc(u32 index) {
    R0 = index;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return G(Rec_custom_screen_exit_action_chip_ptr, R0);
}

/* register form: calls sprite_CopyObjTilesToVramSlot_80281D4 outside this file, which has no typed C interface yet */
static void copy_obj_tiles(u32 slot, u32 counter, u32 chip_ptr) {
    R0 = slot;
    R1 = counter;
    R4 = chip_ptr;
    GUEST_CALL(sprite_CopyObjTilesToVramSlot_80281D4);
}

/* register form: calls customScreen_redrawChipSlot_8029CD4 outside this file, which has no typed C interface yet */
static void update_chip_display(u32 count) {
    R0 = count; R1 = 0; R2 = 0;
    GUEST_CALL(customScreen_redrawChipSlot_8029CD4);
}

/* register form: calls customScreen_checkSpecialIdMatch_802A00C outside this file, which has no typed C interface yet */
static u32 check_chip_condition(u32 value, u32 chip_ptr) {
    R0 = value;
    R4 = chip_ptr;
    GUEST_CALL(customScreen_checkSpecialIdMatch_802A00C);
    return R0;
}

/* register form: calls customScreen_ExitSequence_8028E32 outside this file, which has no typed C interface yet */
static void exit_custom_screen(void) {
    GUEST_CALL(customScreen_ExitSequence_8028E32);
}

/* register form: calls battleObject_runCustomScreenChipPickerEffect_8028476 outside this file, which has no typed C interface yet */
static void post_exit_cleanup(void) {
    GUEST_CALL(battleObject_runCustomScreenChipPickerEffect_8028476);
}

/* Handle the confirm/exit action on the custom battle-screen chip submenu.
 * state_ptr points to screen state: byte at +8 = selection count,
 * +0x19 = jack-in pending flag, +0x1a/+0x1b/+0x55+idx = pending attribute slots. */
static void custom_screen_exit_action(u8 *state_ptr) {
    u8 selection = state_ptr[8];

    if (selection == 0) {
        if (state_ptr[25] == 0) {
            play_sound_sub_8029032(SOUND_CANT_JACK_IN);
            return;
        }
        u8 pending_idx = state_ptr[27];
        state_ptr[pending_idx + 85] = 0;
        state_ptr[26] = 0;
        state_ptr[25] = 0;
        play_sound_sub_8029032(SOUND_CONFIRM);
        clear_pending_event_flag();
    } else {
        Rec_custom_screen_exit_action_chip_ptr *chip_ptr = get_active_chips_loc(state_ptr[selection + 71]);

        if (chip_ptr->unk_00 == 2) {
            u8 new_sel = state_ptr[8] - 1;
            state_ptr[8] = new_sel;
            copy_obj_tiles(TILE_VRAM_SLOT, new_sel, (u32)(uintptr_t)chip_ptr);
            update_chip_display(new_sel);
            clear_pending_event_flag();
            play_sound_sub_8029032(SOUND_EXIT_SUBMENU);
            play_sound_sub_8029032(SOUND_CONFIRM);
            state_ptr[23] = 0;
        } else {
            u16 chip_data = LD16(chip_ptr->unk_08);
            if (check_chip_condition(chip_data, (u32)(uintptr_t)chip_ptr) != 0) {
                play_sound_sub_8029032(SOUND_EXIT_SUBMENU);
                play_sound_sub_8029032(SOUND_CONFIRM);
                clear_pending_event_flag();
            }
            u8 new_sel = state_ptr[8] - 1;
            state_ptr[8] = new_sel;
            copy_obj_tiles(TILE_VRAM_SLOT, new_sel, (u32)(uintptr_t)chip_ptr);
            update_chip_display(new_sel);

            if (chip_ptr->unk_05 != 0) {
                u8 extra = chip_ptr->unk_05;
                chip_ptr->unk_05 = 0;
                chip_ptr->unk_04 = chip_ptr->unk_04 & ~0x3E;
                Rec_custom_screen_exit_action_chip_ptr *extra_loc = get_active_chips_loc(extra);
                extra_loc->unk_07 = 0;
            }
        }
        chip_ptr->unk_07 = 0;
    }
    exit_custom_screen();
    post_exit_cleanup();
    play_sound_sub_8029032(SOUND_EXIT_SUBMENU);
}

/* customScreen_ExitAction_8029032(r5 = screen state ptr) -> outputs r2 r3 r5 r6 r7 r8 r9 r10 r11 r12; preserves r4 r7 */
Next customScreen_ExitAction_8029032(void) {
    u32 saved_r4 = R4;
    custom_screen_exit_action(G(u8, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── custMenu_confirmAndProcessSelectedChips_8029110 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

typedef struct { Rec_confirm_selected_chips_entry *r0; } call_getLocOfActiveChips_8027E1C_result_custMenu_confirmAndProcessSelectedChips_8029110;
/* register form: generated wrapper: getLocOfActiveChips_8027E1C has no typed C interface yet */
static inline call_getLocOfActiveChips_8027E1C_result_custMenu_confirmAndProcessSelectedChips_8029110 call_getLocOfActiveChips_8027E1C_custMenu_confirmAndProcessSelectedChips_8029110(u32 r0) {
    R0 = r0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return (call_getLocOfActiveChips_8027E1C_result_custMenu_confirmAndProcessSelectedChips_8029110){ G(Rec_confirm_selected_chips_entry, R0) };
}

typedef struct { u32 r3, r4, r5, r6; } call_battle_queueEmotionRequestSetPending_8029344_result;
/* register form: generated wrapper: battle_queueEmotionRequestSetPending_8029344 has no typed C interface yet */
static inline call_battle_queueEmotionRequestSetPending_8029344_result call_battle_queueEmotionRequestSetPending_8029344(S20364C0 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_queueEmotionRequestSetPending_8029344);
    return (call_battle_queueEmotionRequestSetPending_8029344_result){ R3, R4, R5, R6 };
}

typedef struct { u32 r0, r3, r4, r5, r6, r7; } call_getChipID_802A54E_result_custMenu_confirmAndProcessSelectedChips_8029110;
/* register form: generated wrapper: getChipID_802A54E has no typed C interface yet */
static inline call_getChipID_802A54E_result_custMenu_confirmAndProcessSelectedChips_8029110 call_getChipID_802A54E_custMenu_confirmAndProcessSelectedChips_8029110(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChipID_802A54E);
    return (call_getChipID_802A54E_result_custMenu_confirmAndProcessSelectedChips_8029110){ R0, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_chipEffectDispatcher_80109A4_result_custMenu_confirmAndProcessSelectedChips_8029110;
/* register form: generated wrapper: battle_chipEffectDispatcher_80109A4 has no typed C interface yet */
static inline call_battle_chipEffectDispatcher_80109A4_result_custMenu_confirmAndProcessSelectedChips_8029110 call_battle_chipEffectDispatcher_80109A4_custMenu_confirmAndProcessSelectedChips_8029110(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_chipEffectDispatcher_80109A4);
    return (call_battle_chipEffectDispatcher_80109A4_result_custMenu_confirmAndProcessSelectedChips_8029110){ R0, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_confirm_selected_chips_chip_data *call_getChip8021DA8_custMenu_confirmAndProcessSelectedChips_8029110(u32 which_chip) {
    return G(Rec_confirm_selected_chips_chip_data, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_custMenu_matchChipComboPattern_result;
/* register form: generated wrapper: custMenu_matchChipComboPattern has no typed C interface yet */
static inline call_custMenu_matchChipComboPattern_result call_custMenu_matchChipComboPattern(u32 r0, u32 r1, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(custMenu_matchChipComboPattern);
    return (call_custMenu_matchChipComboPattern_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 count_used_list_entries(u32 record_offset, u32 length);
typedef struct { u32 result; u32 value; } call_custMenu_countUsedChipQueueEntries_8029328_result;
/* generated wrapper: custMenu_countUsedChipQueueEntries_8029328 calls its typed function count_used_list_entries directly (C values, no guest registers) */
static inline call_custMenu_countUsedChipQueueEntries_8029328_result call_custMenu_countUsedChipQueueEntries_8029328(u32 record_offset, u32 length) {
    u32 result = count_used_list_entries(record_offset, length);
    return (call_custMenu_countUsedChipQueueEntries_8029328_result){ result, 0xFE };
}

void form_program_advance(u32 chipId, u32 handOffset, u32 used, Toolkit *toolkit);
/* generated wrapper: custMenu_formProgramAdvance_80292CC calls its typed function form_program_advance directly (C values, no guest registers) */
static inline void call_custMenu_formProgramAdvance_80292CC(u32 chipId, u32 handOffset, u32 used) {
    form_program_advance(chipId, handOffset, used, &eToolkit);
}

typedef struct { u32 r3, r5; } call_submenu_storeHalfwordListRecord_result;
/* register form: generated wrapper: submenu_storeHalfwordListRecord has no typed C interface yet */
static inline call_submenu_storeHalfwordListRecord_result call_submenu_storeHalfwordListRecord(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(submenu_storeHalfwordListRecord);
    return (call_submenu_storeHalfwordListRecord_result){ R3, R5 };
}

void process_chip_command_queue(u32 target_obj);
/* generated wrapper: processChipCommandQueue_8029224 calls its typed function process_chip_command_queue directly (C values, no guest registers) */
static inline void call_processChipCommandQueue_8029224(u32 target_obj) {
    process_chip_command_queue(target_obj);
}

#define CHIP_BUFFER          A_dword_2033000  /* scratch table built from the selection */
#define SELECTED_OUTPUT      A_byte_20366C0   /* chip list handed on to the battle */
#define SELECTED_OUTPUT_TAGS byte_20366FE

enum {
    CHIP_SLOTS = 6,
    CONFIRM_STEP_FRAMES = 0x14,
    CHIP_BUFFER_SIZE = 0x48,

    /* offsets into CHIP_BUFFER (one halfword per slot) */
    BUF_CHIP_ID = 0x00,
    BUF_EFFECT = 0x0C,
    BUF_THIRD = 0x18,
    BUF_CHIP_DATA_BYTE = 0x24,
    BUF_CODE = 0x30,
    BUF_TYPE0_VALUE = 0x3C,

    MENU_SELECTED_SLOTS = 0x48,  /* cust menu: indices of the picked entries */
    OUTPUT_FULL_CHIPS = 0x32,    /* SELECTED_OUTPUT: id-and-code halfwords */

    HIGH_CHIP_ID_BASE = 0x190,

    SAVED_REGS_FRAME = 16        /* the original's push {r4,r6,r7,lr} */
};

/* Remember in a bitmask that a chip numbered HIGH_CHIP_ID_BASE or above was picked. */
static void mark_high_chip_used(u32 chip_id) {
    u32 bit = chip_id - HIGH_CHIP_ID_BASE + 1;
    u32 mask = bit < 32 ? 1u << bit : 0;

    word_20349AC = word_20349AC | mask;
}

/* register form: the combo matcher hands stack addresses to its handlers, so SP must be
 * as deep as in the original (below the saved registers) during the call */
static call_custMenu_matchChipComboPattern_result match_combo_in_frame(u32 chips, u32 arg1, u32 buffer_slot,
                                                                       u32 menu, u32 menu_offset, u32 remaining) {
    SP -= SAVED_REGS_FRAME;
    call_custMenu_matchChipComboPattern_result match =
        call_custMenu_matchChipComboPattern(chips, arg1, buffer_slot, menu, menu_offset, remaining);
    SP += SAVED_REGS_FRAME;
    return match;
}

/* Confirm the custom menu selection: gather the picked chips, check them for a
 * combo pattern, then copy the resulting list out for the battle.
 * Returns the buffer cursor the original leaves in r2. */
static u32 confirm_selected_chips(S20364C0 *menu, Toolkit *toolkit) {
    menu->CustMenuStepTimer = CONFIRM_STEP_FRAMES;

    call_ZeroFillByWord(CHIP_BUFFER, CHIP_BUFFER_SIZE);
    for (u32 i = 0; i < CHIP_SLOTS; i++) {
        dword_2033000[i] = 0xFFFF;
        ST16(SELECTED_OUTPUT + OUTPUT_FULL_CHIPS + 2 * i, 0xFFFF);
    }

    u32 selected = menu->NumChipsSelected;
    if (selected != 0) {
        u16 *buffer_slot = dword_2033000;
        u32 output_slot = SELECTED_OUTPUT;
        u32 menu_offset = MENU_SELECTED_SLOTS;
        u32 remaining = selected;

        do {
            Rec_confirm_selected_chips_entry *entry = call_getLocOfActiveChips_8027E1C_custMenu_confirmAndProcessSelectedChips_8029110(LD8((u32)(uintptr_t)menu + menu_offset)).r0;
            u32 entry_type = entry->unk_00;

            if (entry_type == 2) {
                /* handled separately; takes no chip slot */
                call_battle_queueEmotionRequestSetPending_8029344(menu);
            } else {
                if (entry_type == 0)
                    buffer_slot[30] = entry->unk_04;

                u32 chip = call_getChipID_802A54E_custMenu_confirmAndProcessSelectedChips_8029110(LD16(entry->unk_08)).r0;
                ST16(output_slot + OUTPUT_FULL_CHIPS, chip);

                u32 chip_id = chip & 0x1FF;
                *buffer_slot = chip_id;
                buffer_slot[24] = chip >> 9;
                if (chip_id >= HIGH_CHIP_ID_BASE)
                    mark_high_chip_used(chip_id);

                BattleState *battle_state = toolkit->BattleStatePtr;
                u32 effect = call_battle_chipEffectDispatcher_80109A4_custMenu_confirmAndProcessSelectedChips_8029110(chip_id, battle_state->PlayerSide).r0;
                buffer_slot[6] = effect;

                Rec_confirm_selected_chips_chip_data *chip_data = call_getChip8021DA8_custMenu_confirmAndProcessSelectedChips_8029110(chip_id);
                buffer_slot[18] = chip_data->unk_06;

                buffer_slot += 1;
                output_slot += 2;
            }
            menu_offset++;
        } while (--remaining != 0);

        call_custMenu_matchChipComboPattern_result match =
            match_combo_in_frame(SELECTED_OUTPUT + OUTPUT_FULL_CHIPS, 0,
                                 (u32)(uintptr_t)buffer_slot, (u32)(uintptr_t)menu, menu_offset, 0);
        u32 queue_arg = match.r3;

        if (match.r0 != 0) {
            call_custMenu_countUsedChipQueueEntries_8029328_result check =
                call_custMenu_countUsedChipQueueEntries_8029328(match.r1, match.r2);
            queue_arg = check.value;

            if (check.result == 0) {
                call_custMenu_formProgramAdvance_80292CC(match.r0, match.r1, match.r2);
                queue_arg = call_submenu_storeHalfwordListRecord(
                                match.r0, match.r1 >> 1, match.r2,
                                SELECTED_OUTPUT + OUTPUT_FULL_CHIPS,
                                (u32)(uintptr_t)buffer_slot, (u32)(uintptr_t)menu, menu_offset, 0).r3;
                menu->CustMenuStepTimer = 0x10;
            }
        }
        call_processChipCommandQueue_8029224(queue_arg);
    }

    /* first byte: 0xFF when nothing was picked */
    byte_20366C0 = menu->NumChipsSelected == 0 ? 0xFF : 0;

    u32 tag = toolkit->BattleStatePtr->BattlePhase - 1;
    u16 *source = dword_2033000;
    for (u32 i = 0; i < CHIP_SLOTS; i++) {
        u32 dest = SELECTED_OUTPUT + 2 * i;

        ST16(dest + 0x02, *source);
        ST16(dest + 0x0E, source[6]);
        ST16(dest + 0x1A, source[12]);
        ST16(dest + 0x26, 0);
        SELECTED_OUTPUT_TAGS[i] = tag;
        SELECTED_OUTPUT_TAGS[i + 6] = source[30];
        source += 1;
    }
    return (u32)(uintptr_t)source;
}

/* custMenu_confirmAndProcessSelectedChips_8029110(r5 = cust menu, r10 = toolkit)
 * r4, r6 and r7 are preserved across the call, as the original's push/pop does. */
Next custMenu_confirmAndProcessSelectedChips_8029110(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R2 = confirm_selected_chips(G(S20364C0, R5), G(Toolkit, R10));
    R1 = 0;
    R3 = 0;
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── processChipCommandQueue_8029224 ── */
/* Chip command queue base in work RAM. */
#define CHIP_QUEUE_BASE 0x2033000

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_process_chip_command_queue_chip *call_get_chip_data_sub_8029224(u32 chip_id) {
    return G(Rec_process_chip_command_queue_chip, chip_data_ptr_getChip8021DA8(chip_id).addr);
}

/* Walk the chip-use command queue at CHIP_QUEUE_BASE, processing opcode slots.
 *
 * Each slot holds a s16 opcode; the preceding u16 is the chip index.
 * Recognised opcodes (0xB8, 0xB9, 0xC0, 0xC1, 0xC3) are validated against the
 * chip's attribute byte (offset 9 of ChipData).  On success the side-effect is
 * applied, a status bit from the target object is merged, and the entry is
 * removed by shifting all following slots down until the 0xFFFF sentinel.
 * The scanner then re-reads the same slot to pick up the shifted-in entry.
 *
 * NOTE: r3 (the target object for the merge) is clobbered by the shift loop,
 * exactly as in the original — subsequent iterations use the stale pointer.  */
void process_chip_command_queue(u32 target_obj) {
    u32 r3 = target_obj;
    u32 pos = CHIP_QUEUE_BASE + 2;

    for (;;) {
        s16 code = LDS16(pos);
        if (code == -1)
            break;

        /* ---- dispatch: required / forbidden attribute masks ---- */
        u32 need_mask, forbid_mask;
        switch (code) {
        case 0xC0: case 0xC3: case 0xB8:
            need_mask = 2;  forbid_mask = 0; break;
        case 0xC1:
            need_mask = 4;  forbid_mask = 0; break;
        case 0xB9:
            need_mask = 2;  forbid_mask = 1; break;
        default:
            pos += 2;
            continue;
        }

        /* ---- look up chip data for the index stored just before the opcode ---- */
        Rec_process_chip_command_queue_chip_base *chip_base = G(Rec_process_chip_command_queue_chip_base, pos - 2);
        Rec_process_chip_command_queue_chip *chip = call_get_chip_data_sub_8029224(chip_base->unk_00);
        u8 attr = chip->unk_09;

        if ((attr & need_mask) == 0 || (attr & forbid_mask) != 0) {
            pos += 2;
            continue;
        }

        /* ---- per-command side effect on the queue entry ---- */
        code = LDS16(pos);  /* reload; original does a second ldrsh here */
        if (code == 0xB8) {
            chip_base->unk_3C = chip_base->unk_3C | 2;
        } else if (code == 0xB9) {
            chip_base->unk_3C = chip_base->unk_3C | 4;
        } else {
            /* 0xC0 / 0xC1 / 0xC3: accumulate field +0xC into +0x16 */
            ST16(pos + 0x16, LD16(pos + 0x16) + LD16(pos + 0xC));
        }

        /* ---- merge bit 0 of r3+0x3C into r3+0x3A ---- */
        u16 bit0 = LD16(r3 + 0x3C) & 1;
        ST16(r3 + 0x3A, LD16(r3 + 0x3A) | bit0);

        /* ---- shift every following slot down by 2 bytes until sentinel ---- */
        u32 dst = pos;
        r3 = pos + 2;  /* src — this overwrites the caller's r3 (clobbered) */

        for (;;) {
            ST16(dst + 0x3C, LD16(r3 + 0x3C));
            ST16(dst + 0x0C, LD16(r3 + 0x0C));
            ST16(dst + 0x24, LD16(r3 + 0x24));
            s16 moved = LDS16(r3);
            ST16(dst, moved);
            r3 += 2;
            dst += 2;
            if (moved == -1)
                break;
        }

        pos -= 2;  /* back up so the +2 below keeps us on the same slot */
        pos += 2;  /* net no-op: re-examine the slot that now holds the shifted-in entry */
    }
}

/* processChipCommandQueue_8029224(r3 = target object) — no outputs, clobbers r0–r3, flags, lr */
Next processChipCommandQueue_8029224(void) {
    process_chip_command_queue(R3);
    RETURN_TO_CALLER();
}

/* ── custMenu_formProgramAdvance_80292CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_chipEffectDispatcher_80109A4_result_sub_80292CC;
/* register form: generated wrapper: battle_chipEffectDispatcher_80109A4 has no typed C interface yet */
static inline call_battle_chipEffectDispatcher_80109A4_result_sub_80292CC call_battle_chipEffectDispatcher_80109A4_sub_80292CC(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_chipEffectDispatcher_80109A4);
    return (call_battle_chipEffectDispatcher_80109A4_result_sub_80292CC){ R0, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_getChip8021DA8_sub_80292CC_result *call_getChip8021DA8_sub_80292CC(u32 which_chip) {
    return G(Rec_getChip8021DA8_sub_80292CC_result, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

/* The hand is a set of parallel halfword arrays; these are their offsets from the chip ids. */
#define HAND_DAMAGE  0x0C  /* value computed by the chip effect dispatcher */
#define HAND_EXTRA   0x24  /* byte 6 of the chip's data */
#define HAND_FLAGS   0x3C
#define HAND_END     (-1)  /* chip id that terminates the hand */

/* Program Advance: the `used` chips at the start of a run are replaced by the single chip
 * `chipId`, and the rest of the hand moves up behind it. */
void form_program_advance(u32 chipId, u32 handOffset, u32 used, Toolkit *toolkit) {
    u32 first = A_dword_2033000 + handOffset;
    u32 src = first + used * 2;
    u32 dst;
    u32 remaining = used - 1;
    u32 offset = HAND_FLAGS + 2;
    BattleState *battleState;
    s32 movedId;

    /* the new chip takes the first slot */
    ST16(first, chipId);
    battleState = toolkit->BattleStatePtr;
    ST16(first + HAND_DAMAGE,
         call_battle_chipEffectDispatcher_80109A4_sub_80292CC(chipId, battleState->PlayerSide).r0);
    ST16(first + HAND_EXTRA, call_getChip8021DA8_sub_80292CC(chipId)->unk_06);

    /* it inherits bit 0 of the flags of every other chip used */
    do {
        u32 bit = LD16(first + offset) & 1;
        ST16(first + HAND_FLAGS, LD16(first + HAND_FLAGS) | bit);
        offset += 2;
    } while (--remaining != 0);

    /* move the chips after the used ones up, including the terminator */
    dst = first + 2;
    do {
        ST16(dst + HAND_FLAGS, LD16(src + HAND_FLAGS));
        ST16(dst + HAND_DAMAGE, LD16(src + HAND_DAMAGE));
        ST16(dst + HAND_EXTRA, LD16(src + HAND_EXTRA));
        movedId = LDS16(src);
        ST16(dst, movedId);
        src += 2;
        dst += 2;
    } while (movedId != HAND_END);
}

/* custMenu_formProgramAdvance_80292CC(r0 = new chip id, r1 = hand offset, r2 = number of chips used) */
Next custMenu_formProgramAdvance_80292CC(void) {
    u32 savedR6 = R6;  /* the original preserves r6 across its calls */
    form_program_advance(R0, R1, R2, G(Toolkit, R10));
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── custMenu_countUsedChipQueueEntries_8029328 ── */
/* Bits of a list entry that make it count (bit 0 and the high byte are ignored). */
#define LIST_ENTRY_MASK 0xFE
/* Offset of the halfword list within a record. */
#define LIST_OFFSET_sub_8029328 0x3C

/* Count the entries with any of bits 1-7 set, among the first `length` halfwords
 * of the list in the record at `record_offset` into dword_2033000.
 * `length` must be nonzero: it is only tested after each entry. */
u32 count_used_list_entries(u32 record_offset, u32 length) {
    u32 entry_addr = A_dword_2033000 + record_offset + LIST_OFFSET_sub_8029328;
    u32 used = 0;

    do {
        if (LD16(entry_addr) & LIST_ENTRY_MASK)
            used++;
        entry_addr += 2;
    } while (--length != 0);

    return used;
}

/* custMenu_countUsedChipQueueEntries_8029328(r1 = record offset, r2 = list length) -> r0 = count, r3 = entry mask */
Next custMenu_countUsedChipQueueEntries_8029328(void) {
    R0 = count_used_list_entries(R1, R2);
    R3 = LIST_ENTRY_MASK;   /* the original leaves its mask in r3 */
    RETURN_TO_CALLER();
}

/* ── battle_queueEmotionRequestSetPending_8029344 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 navi_stat_with_bonus_saturated(u32 stat_slot, Toolkit *toolkit);
/* generated wrapper: battle_getNaviStatWithBonusSaturated calls its typed function navi_stat_with_bonus_saturated directly (C values, no guest registers) */
static inline u32 call_battle_getNaviStatWithBonusSaturated(u32 stat_slot) {
    return navi_stat_with_bonus_saturated(stat_slot, G(Toolkit, A_eToolkit));
}

typedef struct { u32 emotion_id, emotion_param, spare_a, actor, spare_b; } call_battle_getActorEmotion_802A564_result;
/* register form: generated wrapper: battle_getActorEmotion_802A564 has no typed C interface yet */
static inline call_battle_getActorEmotion_802A564_result call_battle_getActorEmotion_802A564(S20364C0 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_getActorEmotion_802A564);
    return (call_battle_getActorEmotion_802A564_result){ R0, R1, R3, R5, R6 };
}

void store_request_bytes(u32 value0, u32 value1, u32 value2);
/* generated wrapper: storeRequestBytes_8015952 calls its typed function store_request_bytes directly (C values, no guest registers) */
static inline void call_storeRequestBytes_8015952(u32 value0, u32 value1, u32 value2) {
    store_request_bytes(value0, value1, value2);
}

/* Request codes sent to the request store. These are IDs with no existing name. */
enum {
    REQUEST_CODE_EMOTION_ONE = 0x18,   /* ID: request when the emotion id is 1 */
    REQUEST_CODE_NO_PARAM = 0x0C,      /* ID: request when the emotion parameter is 0 */
    REQUEST_CODE_PARAM_BASE = 0x12,    /* ID: base code for the other parameters */
    EMOTION_PARAM_OFFSET = 6           /* subtracted from the parameter before adding the base */
};

/* Entry and exit register values for battle_queueEmotionRequestSetPending_8029344. The original's pop restores
 * the registers it saves to their entry values, and the actor keeps the value the
 * emotion lookup leaves in it. */
typedef struct {
    u32 saved_a, saved_b, saved_c, saved_d, saved_e, actor, saved_g;
} Sub8029344Regs;

/* Look up the navi stat and the actor's emotion, pick a request code from the
 * emotion (REQUEST_CODE_EMOTION_ONE for emotion id 1, REQUEST_CODE_NO_PARAM when
 * the emotion parameter is 0, otherwise the base plus (parameter - offset)),
 * store the request with the navi stat, and set the request-pending byte.
 * The saved values are passed in and returned unchanged. */
static Sub8029344Regs request_emotion_store(u32 saved_a, u32 saved_b, u32 saved_c,
                                            u32 saved_d, u32 saved_e, S20364C0 *actor,
                                            u32 saved_g) {
    u32 navi_stat = call_battle_getNaviStatWithBonusSaturated(0);
    call_battle_getActorEmotion_802A564_result emotion =
        call_battle_getActorEmotion_802A564(actor);

    u32 request_code;
    if (emotion.emotion_id == 1) {
        request_code = REQUEST_CODE_EMOTION_ONE;
    } else if (emotion.emotion_param == 0) {
        request_code = REQUEST_CODE_NO_PARAM;
    } else {
        request_code = REQUEST_CODE_PARAM_BASE + (emotion.emotion_param - EMOTION_PARAM_OFFSET);
    }

    call_storeRequestBytes_8015952(request_code, 0, navi_stat);
    byte_20349B0 = 1;

    Sub8029344Regs out = { saved_a, saved_b, saved_c, saved_d, saved_e, emotion.actor, saved_g };
    return out;
}

/* battle_queueEmotionRequestSetPending_8029344: r5 = actor in, r5 out; every other register it touches is
 * restored to its entry value, as the original's pop does. */
Next battle_queueEmotionRequestSetPending_8029344(void) {
    Sub8029344Regs out = request_emotion_store(R0, R1, R2, R3, R4, G(S20364C0, R5), R6);
    R0 = out.saved_a, R1 = out.saved_b, R2 = out.saved_c, R3 = out.saved_d;
    R4 = out.saved_e, R5 = out.actor, R6 = out.saved_g;
    RETURN_TO_CALLER();
}

/* ── battle_queueEmotionSpriteRequestBit_802937A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 emotion, scratch_a, scratch_b, scratch_c, actor_addr, scratch_d; } call_battle_getActorEmotion_802A564_result_sub_802937A;
/* register form: generated wrapper: battle_getActorEmotion_802A564 has no typed C interface yet */
static inline call_battle_getActorEmotion_802A564_result_sub_802937A call_battle_getActorEmotion_802A564_sub_802937A(S20364C0 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battle_getActorEmotion_802A564);
    return (call_battle_getActorEmotion_802A564_result_sub_802937A){ R1, R2, R3, R4, R5, R6 };
}

u32 navi_stat_with_bonus_saturated(u32 stat_slot, Toolkit *toolkit_addr);
/* generated wrapper: battle_getNaviStatWithBonusSaturated calls its typed function navi_stat_with_bonus_saturated directly (C values, no guest registers) */
static inline u32 call_battle_getNaviStatWithBonusSaturated_sub_802937A(u32 stat_slot) {
    return navi_stat_with_bonus_saturated(stat_slot, G(Toolkit, A_eToolkit));
}

void store_request_bytes(u32 value0, u32 value1, u32 value2);
/* generated wrapper: storeRequestBytes_8015952 calls its typed function store_request_bytes directly (C values, no guest registers) */
static inline void call_storeRequestBytes_8015952_sub_802937A(u32 value0, u32 value1, u32 value2) {
    store_request_bytes(value0, value1, value2);
}

/* battle_queueEmotionSpriteRequestBit_802937A: emotion sprite request.
 * Reads the actor's emotion. The sprite base is 6, or 0x12 when the emotion
 * value (signed) is 11 or more. Requests the sprite with the navi stat as the
 * extra argument, then sets bit (variant + 5) in the emotion request bitmask.
 *
 * The caller's values are all left as they were on entry, so they are passed
 * in and returned unchanged. */

#define EMOTION_THRESHOLD       11
#define EMOTION_BASE_LOW        6u      /* base when emotion < threshold */
#define EMOTION_BASE_HIGH       0x12u   /* base when emotion >= threshold */
#define FIRST_EMOTION_BIT       5u      /* request bit used by sprite variant 0 */
#define NAVI_STAT_SELECTOR      1u      /* argument passed to the navi stat lookup */
#define BITMASK_BITS            32u     /* width of the request bitmask */

/* Values the caller gets back exactly as it passed them. */
typedef struct {
    u32 first, second, third, fourth, fifth;
    S20364C0 *actor_addr;
} caller_values;

static caller_values queue_emotion_sprite(caller_values kept, S20364C0 *actor) {
    /* Emotion decides which sprite bank is used. */
    call_battle_getActorEmotion_802A564_result_sub_802937A mood =
        call_battle_getActorEmotion_802A564_sub_802937A(kept.actor_addr);
    u32 base;
    if ((s32)mood.emotion < EMOTION_THRESHOLD)
        base = EMOTION_BASE_LOW;
    else
        base = EMOTION_BASE_HIGH;

    /* The navi stat is the extra argument for the sprite request. */
    u32 navi_stat = call_battle_getNaviStatWithBonusSaturated_sub_802937A(NAVI_STAT_SELECTOR);

    u32 variant = actor->EmotionSpriteVariant;
    call_storeRequestBytes_8015952_sub_802937A(variant + base, 0, navi_stat);

    /* Set the bit for this variant. Only the low byte of the index counts, and
     * an index past the end of the mask sets nothing. */
    u32 shift = (variant + FIRST_EMOTION_BIT) & 0xFF;
    u32 bit;
    if (shift < BITMASK_BITS)
        bit = 1u << shift;
    else
        bit = 0;
    dword_20349A0 |= bit;

    return kept;
}

/* battle_queueEmotionSpriteRequestBit_802937A(r5 = actor; r0-r5 end as on entry) */
Next battle_queueEmotionSpriteRequestBit_802937A(void) {
    caller_values kept = queue_emotion_sprite(
        (caller_values){ R0, R1, R2, R3, R4, G(S20364C0, R5) }, G(S20364C0, R5));
    R0 = kept.first;
    R1 = kept.second;
    R2 = kept.third;
    R3 = kept.fourth;
    R4 = kept.fifth;
    R5 = (u32)(uintptr_t)kept.actor_addr;
    RETURN_TO_CALLER();
}

/* ── sub_80293B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void store_request_bytes(u32 value0, u32 value1, u32 value2);
/* generated wrapper: storeRequestBytes_8015952 calls its typed function store_request_bytes directly (C values, no guest registers) */
static inline void call_storeRequestBytes_8015952_sub_80293B0(u32 value0, u32 value1, u32 value2) {
    store_request_bytes(value0, value1, value2);
}

/* Cursor-animation request: queue a storeRequestBytes for the cursor frame
 * (animation phase - 1 + 0xD, with arguments 0 and 3), then bump the
 * counter byte at offset 5 of the state object. */
static void advance_cursor_anim(Rec_advance_cursor_anim_anim *anim, Rec_advance_cursor_anim_state *state) {
    u32 phase = anim->CursorAnimPhase;
    call_storeRequestBytes_8015952_sub_80293B0((u32)(phase - 1 + 0xD), 0, 3);
    state->unk_05 = (u32)state->unk_05 + 1;
}

/* sub_80293B0(r3 = state object, r5 = animation object). The original's
 * push/pop restores r0-r4 to their entry values, so the call's argument
 * registers r0-r2 are saved here and written back before returning. */
Next sub_80293B0(void) {
    u32 saved_r0 = R0, saved_r1 = R1, saved_r2 = R2;
    advance_cursor_anim(G(Rec_advance_cursor_anim_anim, R5), G(Rec_advance_cursor_anim_state, R3));
    R0 = saved_r0;
    R1 = saved_r1;
    R2 = saved_r2;
    RETURN_TO_CALLER();
}

/* ── custom_resetSelectedChipState_80293F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_walk_selected_chips_chip_ptr *r0; } call_getLocOfActiveChips_8027E1C_result;
/* register form: generated wrapper: getLocOfActiveChips_8027E1C has no typed C interface yet */
static inline call_getLocOfActiveChips_8027E1C_result call_getLocOfActiveChips_8027E1C(u32 r0) {
    R0 = r0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return (call_getLocOfActiveChips_8027E1C_result){ G(Rec_walk_selected_chips_chip_ptr, R0) };
}

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_sub_80293F8(void) {
    return get_battle_mode();
}

/* Walk the selected-chip list in the chip-select HUD. For each entry resolve
 * its chip record; if the chip is ID 2 (linked) and battle mode is active,
 * follow the link to the underlying record. When the final chip record has
 * kind 0 (an active chip): clear its in-flight firing flag (if set), write
 * -1 to its hit counter, and decrement the battle-state active-chip count.
 * r1/r2/r3 are left at whatever the last loop iteration set them to. */
typedef struct {
    u32 r1, r2, r3;
} ChipWalkResult;

static ChipWalkResult walk_selected_chips(S20364C0 *chips_base, Toolkit *toolkit,
                                           u32 in_r1, u32 in_r2, u32 in_r3) {
    u32 r1 = in_r1; BattleState *r2 = G(BattleState, in_r2); u32 r3 = in_r3;
    u32 count = chips_base->NumChipsSelected;
    u32 idx = 0x48;
    /* r7 = 0 - 1 in the original; stored as halfword -1 to hit counters */
    u16 const hit_sentinel = 0 - 1;

    while (count != 0) {
        u32 chip_id = LD8((u32)(uintptr_t)chips_base + idx);
        Rec_walk_selected_chips_chip_ptr *chip_ptr = call_getLocOfActiveChips_8027E1C(chip_id).r0;
        r1 = chip_ptr->unk_00;

        if (r1 == 2) {
            /* Linked chip: only follow through in standard battle mode */
            u32 mode = call_GetBattleMode_sub_80293F8();
            if (mode != 1) {
                /* r1 stays 2; skip rest of body */
                idx = idx + 1;
                count = count - 1;
                continue;
            }
            chip_ptr = call_getLocOfActiveChips_8027E1C(chip_ptr->unk_04).r0;
            r1 = chip_ptr->unk_00;
        }

        if (r1 == 0) {
            /* Active chip found – reset its state */
            r1 = chip_ptr->unk_04;  /* bit-0 = in-flight firing flag */
            if (r1 & 1) {
                r2 = toolkit->BattleStatePtr;
                r2->BeastOutFlag = 0;
            }

            ST16(chip_ptr->unk_08, hit_sentinel);

            r2 = toolkit->BattleStatePtr;
            r1 = 0x44;
            r3 = LD8((u32)(uintptr_t)r2 + r1);
            if (r3) {
                r1 = 0x45;
                r3 = LD8((u32)(uintptr_t)r2 + r1);
                r3 = r3 - 1;
                ST8((u32)(uintptr_t)r2 + r1, r3);
            }
        }

        idx = idx + 1;
        count = count - 1;
    }

    ChipWalkResult result = { r1, (u32)(uintptr_t)r2, r3 };
    return result;
}

Next custom_resetSelectedChipState_80293F8(void) {
    ChipWalkResult res = walk_selected_chips(G(S20364C0, R5), G(Toolkit, R10), R1, R2, R3);
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    /* r4, r6, r7 preserved by the original's push/pop – left unchanged */
    RETURN_TO_CALLER();
}

/* ── battle_compactFolderChipList_802945A ── */
/* Folder chip list: 30 halfword slots, empty slots hold 0xFFFF (reads back as -1).
 * Note: bn6f_data.h declares eBattleFolder with 28 entries, but this list walks
 * all 30 slots, as the original does. Check the declared size against the RAM layout. */
#define FOLDER_SLOT_COUNT 30
#define FOLDER_EMPTY_SLOT 0xFFFF

/* Pack the filled chip slots of the folder list to the front, keeping their
 * order, then fill the freed slots at the end with the empty marker. */
void compact_folder_chip_list(void) {
    u32 write_index = 0;

    /* Walk every slot; keep the ones that are not empty. */
    for (u32 read_index = 0; read_index < FOLDER_SLOT_COUNT; read_index++) {
        u16 chip = eBattleFolder[read_index];
        if (chip != FOLDER_EMPTY_SLOT) {
            eBattleFolder[write_index] = chip;
            write_index++;
        }
    }

    /* Mark the remaining slots as empty. */
    for (; write_index < FOLDER_SLOT_COUNT; write_index++)
        eBattleFolder[write_index] = FOLDER_EMPTY_SLOT;
}

/* battle_compactFolderChipList_802945A: no register inputs beyond lr; returns to caller. */
Next battle_compactFolderChipList_802945A(void) {
    compact_folder_chip_list();
    RETURN_TO_CALLER();
}

/* ── sub_8029488 ── */
/*
 * sub_8029488: Proposed name: battle_folderRotateTripleStep_8029488. Steps through a list of battle folder
 * entries by rotating a three-entry window, and stops when the list ends or an empty slot is reached.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08029488-080294E0
 * THUMB, bn6f asm03_0.s:7197). Contract: inputs r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8029488_typed) */
static Next L_sub_8029488(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R6 = r6; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; r10 = R10; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r10 = R10, lr = LR;
    /* 08029488: push {r4,r6,r7,lr} */
    { u32 a = SP - 16; SP = a;
      ST32(a, r4);
      ST32(a + 4, r6);
      ST32(a + 8, r7);
      ST32(a + 12, lr);
    }
    /* 0802948A: mov r4, r10 */
    r4 = r10;
    /* 0802948C: ldr r4, [r4,#oToolkit_BattleStatePtr] */
    r4 = LD32(r4 + oToolkit_BattleStatePtr);
    /* 0802948E: mov r0, #0x44 */
    r0 = 0x44;
    /* 08029490: ldrb r0, [r4,r0] */
    r0 = LD8(r4 + r0);
    /* 08029492: tst r0, r0 */
    if ((r0 & r0) == 0) goto L_080294DE;
    /* 08029494: beq locret_80294DE */
    /* 08029496: mov r0, #0x45 */
    r0 = 0x45;
    /* 08029498: ldrb r6, [r4,r0] */
    r6 = LD8(r4 + r0);
    /* 0802949A: ldrb r1, [r5,#6] */
    r1 = LD8(r5 + 6);
    /* 0802949C: sub r2, r1, #1 */
    r2 = r1 - 1;
    /* 0802949E: cmp r6, r2 */
    if (r6 == r2) goto L_080294A8;
    /* 080294A0: beq loc_80294A8 */
    /* 080294A2: cmp r6, r2 */
    if ((s32)r6 < (s32)r2) goto L_080294D8;
    /* 080294A4: blt loc_80294D8 */
    /* 080294A6: b locret_80294DE */
    goto L_080294DE;
L_080294A8:;
    /* 080294A8: ldr r3, off_8029510 // =eBattleFolder */
    r3 = A_eBattleFolder;
    /* 080294AA: lsl r6, r6, #1 */
    r6 = (r6 << 1);
    /* 080294AC: add r3, r3, r6 */
    r3 = r3 + r6;
    /* 080294AE: mov r7, #4 */
    r7 = 4;
    /* 080294B0: ldrsh r0, [r3,r7] */
    r0 = LDS16(r3 + r7);
    /* 080294B2: mov r1, #0 */
    r1 = 0;
    /* 080294B4: sub r1, #1 */
    r1 = r1 - 1;
    /* 080294B6: cmp r0, r1 */
    if (r0 == r1) goto L_080294D8;
    /* 080294B8: beq loc_80294D8 */
    /* 080294BA: mov r7, #0 */
    r7 = 0;
    /* 080294BC: ldrsh r1, [r3,r7] */
    r1 = LDS16(r3 + r7);
    /* 080294BE: mov r7, #2 */
    r7 = 2;
    /* 080294C0: ldrsh r2, [r3,r7] */
    r2 = LDS16(r3 + r7);
    /* 080294C2: mov r7, #0 */
    r7 = 0;
    /* 080294C4: strh r0, [r3,r7] */
    ST16(r3 + r7, r0);
    /* 080294C6: mov r7, #2 */
    r7 = 2;
    /* 080294C8: strh r1, [r3,r7] */
    ST16(r3 + r7, r1);
    /* 080294CA: mov r7, #4 */
    r7 = 4;
    /* 080294CC: strh r2, [r3,r7] */
    ST16(r3 + r7, r2);
    /* 080294CE: mov r0, #0x45 */
    r0 = 0x45;
    /* 080294D0: ldrb r1, [r4,r0] */
    r1 = LD8(r4 + r0);
    /* 080294D2: add r1, #1 */
    r1 = r1 + 1;
    /* 080294D4: strb r1, [r4,r0] */
    ST8(r4 + r0, r1);
    /* 080294D6: b locret_80294DE */
    goto L_080294DE;
L_080294D8:;
    /* 080294D8: mov r0, #0x44 */
    r0 = 0x44;
    /* 080294DA: mov r1, #0 */
    r1 = 0;
    /* 080294DC: strb r1, [r4,r0] */
    ST8(r4 + r0, r1);
L_080294DE:;
    /* 080294DE: pop {r4,r6,r7,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      r6 = LD32(a + 4);
      r7 = LD32(a + 8);
      u32 t = LD32(a + 12);
      SP = a + 16;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_8029488_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sub_8029488);
    LR = return_address;
}

/*
 * sub_8029488(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_8029488(void) {
    sub_8029488_typed(R5);
    return DONE;
}

/* ── battle_refillFolderFromDiscardPile ── */
#define FOLDER_SLOTS          30
#define EMPTY_FOLDER_SLOT     (-1)
#define DISCARD_COUNT_OFFSET  0x5F   /* u8: number of cards in the discard pile */
#define DISCARD_PILE_OFFSET   0x60   /* u16[]: the discarded cards */

/* Move cards from the discard pile back into the empty slots of the battle folder,
 * newest discard first. The pile and its count are left as they are.
 * The first pass runs even when the count is 0 (it then reads the halfword just
 * before the pile), as in the original. */
static void refill_folder_from_discard_pile(S20364C0 *owner) {
    s32 remaining = owner->DiscardCount;

    do {
        /* put this discarded card in the first empty folder slot, if there is one */
        for (s32 slot = 0; slot < FOLDER_SLOTS; slot++) {
            u16 *slot_addr = &eBattleFolder[slot];

            if ((s16)*slot_addr == EMPTY_FOLDER_SLOT) {
                u16 *card_addr = G(u16, (u32)(uintptr_t)owner + DISCARD_PILE_OFFSET + (remaining - 1) * 2);
                *slot_addr = *card_addr;
                break;
            }
        }
        remaining--;
    } while (remaining > 0);
}

/* battle_refillFolderFromDiscardPile(r5 = struct holding the discard pile) */
Next battle_refillFolderFromDiscardPile(void) {
    refill_folder_from_discard_pile(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── sub_8029514 ── */
/* register form: this is one entry into a larger routine. It builds that routine's
 * stack frame (saved r4-r7/lr plus 0x20 bytes of locals, addressed through r7) and
 * continues at loc_802952A, which releases the frame. A C local cannot stand in for it.
 *
 * NOT VERIFIED: the original branches (b) to loc_802952A, but the only way to express
 * that here is GUEST_CALL. The listing of loc_802952A was not provided, so this assumes
 * that its final pop of the saved lr returns correctly to this GUEST_CALL. */
static void enter_shared_body_with_flag_set(u32 r0, u32 r1, u32 r4, u32 r5,
                                            u32 r6, u32 r7, u32 return_address) {
    SP -= 20;
    ST32(SP, r4);
    ST32(SP + 4, r5);
    ST32(SP + 8, r6);
    ST32(SP + 12, r7);
    ST32(SP + 16, return_address);
    SP -= 0x20;

    R0 = r0;
    R1 = r1;
    R2 = 1;
    R7 = SP;                    /* frame pointer for the shared body */
    ST32(SP + 0x1C, 1);         /* local flag: 1 for this entry point */
    GUEST_CALL(loc_802952A);
}

/* sub_8029514(r0, r1): run the shared routine with its local flag set to 1 */
Next sub_8029514(void) {
    enter_shared_body_with_flag_set(R0, R1, R4, R5, R6, R7, LR);
    RETURN_TO_CALLER();
}

/* ── custMenu_matchChipComboPattern ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4; } call_custMenu_markIdSeenIfNew_8029652_result;
/* register form: generated wrapper: custMenu_markIdSeenIfNew_8029652 has no typed C interface yet */
static inline call_custMenu_markIdSeenIfNew_8029652_result call_custMenu_markIdSeenIfNew_8029652(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(custMenu_markIdSeenIfNew_8029652);
    return (call_custMenu_markIdSeenIfNew_8029652_result){ R0, R4 };
}

typedef struct { u32 r0, r1, r2, r3; } call_encryption_applyPackAndSetEventFlag_802963C_result;
/* register form: generated wrapper: encryption_applyPackAndSetEventFlag_802963C has no typed C interface yet */
static inline call_encryption_applyPackAndSetEventFlag_802963C_result call_encryption_applyPackAndSetEventFlag_802963C(u32 r0) {
    R0 = r0;
    GUEST_CALL(encryption_applyPackAndSetEventFlag_802963C);
    return (call_encryption_applyPackAndSetEventFlag_802963C_result){ R0, R1, R2, R3 };
}

enum {
    COMBO_FRAME_SIZE  = 0x20,   /* locals of the function */
    COMBO_SAVED_SIZE  = 20,     /* the original's push {r4-r7,lr} */
    FRAME_IDS         = 0x00,   /* u16[5]: chip ids */
    FRAME_CODES       = 0x0A,   /* u16[5]: chip codes */
    FRAME_SEEN_ARG    = 0x18,   /* second argument, handed to the "mark seen" call */
    FRAME_ALT_TABLE   = 0x1C,   /* nonzero: use the alternate pattern table */
    COMBO_MAX_CHIPS   = 5,
    COMBO_MIN_CHIPS   = 3
};

typedef struct {
    u32 result;
    u32 r1, r2, r3;             /* scratch registers as the original leaves them */
} ComboMatch;

/* register form: the matcher is called through a table and reads the chip buffer (r7),
 * the chip count (r5) and the pattern (r3) straight from the registers */
static u32 run_combo_matcher(u32 matcher, u32 length, u32 pattern, u32 list, u32 count,
                             u32 dropped, u32 frame, u32 *out_r1, u32 *out_r2, u32 *out_r3) {
    R0 = matcher;
    R1 = A_off_80295C0;
    R2 = length;
    R3 = pattern;
    R4 = list;
    R5 = count;
    R6 = dropped;
    R7 = frame;
    GUEST_CALL_ADDR(matcher);
    *out_r1 = R1;
    *out_r2 = R2;
    *out_r3 = R3;
    return R0;
}

/* register form: puts back the matcher's r1-r3 (the original's pop) before a call that
 * saves them on the guest stack */
static void restore_scratch(u32 r1, u32 r2, u32 r3) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
}

/* Find the first chip combo that matches the selected chips and apply it.
 * `frame` is the guest stack buffer, `chips` a -1 terminated list of up to 5 chips. */
static ComboMatch match_chip_combo(u32 frame, u32 chips, u32 seen_arg, u32 r2, u32 r3) {
    ComboMatch match;
    u32 offset = 0;
    u32 count;
    u32 dropped = 0;

    match.result = 0;
    match.r1 = 0;
    match.r2 = r2;
    match.r3 = r3;

    ST32(frame + FRAME_SEEN_ARG, seen_arg);

    /* split each chip into id (low 9 bits) and code */
    do {
        s32 chip = LDS16(chips + offset);
        match.r1 = chip;
        if (chip == -1)
            break;
        match.r2 = (u32)chip >> 9;
        match.r1 = chip & 0x1FF;
        ST16(frame + FRAME_IDS + offset, match.r1);
        ST16(frame + FRAME_CODES + offset, match.r2);
        offset += 2;
    } while (offset != COMBO_MAX_CHIPS * 2);

    count = offset >> 1;
    if (count < COMBO_MIN_CHIPS)
        return match;

    /* try every pattern, then again with one chip fewer */
    do {
        u32 list = A_off_802BCB0;
        if (LD32(frame + FRAME_ALT_TABLE) != 0)
            list = A_off_802BC60;

        for (;;) {
            u32 pattern = LD32(list);
            u32 length;

            match.r3 = pattern;
            if (pattern == 0)
                break;

            length = LD8(pattern);
            match.r2 = length;
            if ((s32)count >= (s32)length) {
                u32 matcher = off_80295C0[(LD8(pattern + 1)) / sizeof(*off_80295C0)];
                u32 found = run_combo_matcher(matcher, length, pattern, list, count, dropped,
                                              frame, &match.r1, &match.r2, &match.r3);
                if (found != 0) {
                    call_custMenu_markIdSeenIfNew_8029652_result seen =
                        call_custMenu_markIdSeenIfNew_8029652(found, LD32(frame + FRAME_SEEN_ARG));
                    list = seen.r4;
                    if (seen.r0 != 0) {
                        /* the alternate table with a nonzero argument only reports the match */
                        if (LD32(frame + FRAME_ALT_TABLE) != 0 &&
                            LD32(frame + FRAME_SEEN_ARG) != 0) {
                            match.result = seen.r0;
                        } else {
                            /* r1-r3 survive this call, so match keeps the matcher's values */
                            restore_scratch(match.r1, match.r2, match.r3);
                            match.result =
                                call_encryption_applyPackAndSetEventFlag_802963C(seen.r0).r0;
                        }
                        return match;
                    }
                }
            }
            list += 4;
        }

        dropped += 2;
        count--;
    } while (count >= COMBO_MIN_CHIPS);

    return match;
}

/* register form: the chip buffer lives on the guest stack and its address is used by the
 * matchers; r4-r7 are loaded for them, so they are saved and restored here */
static ComboMatch match_chip_combo_default(u32 chips, u32 seen_arg, u32 r3) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    ComboMatch match;

    SP -= COMBO_SAVED_SIZE + COMBO_FRAME_SIZE;
    ST32(SP + FRAME_ALT_TABLE, 0);
    match = match_chip_combo(SP, chips, seen_arg, 0, r3);
    SP += COMBO_SAVED_SIZE + COMBO_FRAME_SIZE;

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    return match;
}

/* custMenu_matchChipComboPattern(r0 = chip list, r1 = seen argument) -> r0 (r1-r3 scratch) */
Next custMenu_matchChipComboPattern(void) {
    ComboMatch match = match_chip_combo_default(R0, R1, R3);
    R0 = match.result;
    R1 = match.r1;
    R2 = match.r2;
    R3 = match.r3;
    RETURN_TO_CALLER();
}

/* Entry with the frame already built (r7) and the table choice already stored in it. */
/* register form: releases the locals of the guest frame before popping r4-r7 and lr */
Next loc_802952A(void) {
    ComboMatch match = match_chip_combo(R7, R0, R1, R2, R3);
    R0 = match.result;
    R1 = match.r1;
    R2 = match.r2;
    R3 = match.r3;
    SP += COMBO_FRAME_SIZE;
    RETURN_POP_FRAME(0xF0);
}

/* ── battle_scanChipSeq_80295C8 ── */
/* Checks whether the chips at a position in the battle buffer complete a recipe:
 * `count` chip IDs in a row must all equal the recipe's first chip, and their codes
 * (a later list in the same buffer), read from last to first, must step down by one
 * each. At most one '*' code may stand in, and the run must not go below code 0.
 * Returns the recipe's resulting chip and the start position, or 0 on failure. */

enum {
    RECIPE_RESULT_CHIP = 1,   /* recipe entry: chip produced by the combination */
    RECIPE_FIRST_CHIP = 2,    /* recipe entry: chip ID every slot must match */
    CODE_GAP_SLOTS = 4,       /* entries from the end of the matched IDs to the last code */
    CODE_GAP_BYTES = CODE_GAP_SLOTS * sizeof(u16),
    CHIP_CODE_ASTERISK = 26,  /* wildcard chip code */
    PREV_CODE_TO_EXPECTED = 2 /* from the preceding code to one above the wildcard's value */
};

typedef struct {
    u32 result_chip; /* resulting chip on success, 0 on failure */
    u32 scan_value;  /* on success: start offset; on failure: last value checked against */
    u32 flag_a;      /* left operand of the final compare, for flags */
    u32 flag_b;      /* right operand of the final compare, for flags */
    u32 nz_val;      /* value that sets the final N/Z flags */
} SeqScanResult;

static SeqScanResult scan_chip_sequence(u32 count, const u16 *recipe, const u16 *chip_ids, u32 offset) {
    u32 target = recipe[RECIPE_FIRST_CHIP];
    const u16 *cursor = chip_ids;

    /* First pass: all `count` chip IDs must be the target chip */
    u32 remaining = count;
    do {
        u32 chip_id = *cursor;
        if (chip_id != target)
            return (SeqScanResult){0, target, chip_id, target, 0};
        cursor++;
    } while (--remaining != 0);

    /* Move to the last chip code; `expected` is one above the code due next */
    cursor += CODE_GAP_SLOTS;
    u32 expected = *cursor + 1;
    u32 wildcard_count = 0;

    /* Second pass: walk the codes backwards, checking that they descend */
    u32 iterations = count;
    do {
        u32 code = *cursor;
        if (code == CHIP_CODE_ASTERISK) {
            /* A wildcard in the last slot: take the expected value from the code before it */
            if (wildcard_count == 0 && expected == CHIP_CODE_ASTERISK + 1)
                expected = cursor[-1] + PREV_CODE_TO_EXPECTED;
            code = expected - 1;
            wildcard_count++;
        }
        expected--;
        if (expected != code)
            return (SeqScanResult){0, code, expected, code, 0};
        cursor--;
    } while (--iterations != 0);

    /* At most one wildcard, and the codes must not go below 0 */
    u32 last_code = *chip_ids; /* placeholder-free: see below */
    (void)last_code;
    if ((s32)wildcard_count > 1)
        return (SeqScanResult){0, expected, wildcard_count, 1, 0};
    if ((s32)expected < 0)
        return (SeqScanResult){0, expected, expected, 0, 0};

    /* Success: return the resulting chip and the start position */
    u32 result_chip = recipe[RECIPE_RESULT_CHIP];
    return (SeqScanResult){result_chip, offset, offset + CODE_GAP_BYTES, CODE_GAP_BYTES, offset};
}

/* battle_scanChipSeq_80295C8(r2 = count, r3 = data_ptr, r6 = buffer_offset, r7 = buffer_base) -> r0 r1 nzcv */
Next battle_scanChipSeq_80295C8(void) {
    SeqScanResult res = scan_chip_sequence(R2, G(u16, R3), G(u16, R7 + R6), R6);
    R0 = res.result_chip;
    R1 = res.scan_value;
    SET_FLAGS_CMP(res.flag_a, res.flag_b);
    SET_FLAGS_NZ(res.nz_val);
    RETURN_TO_CALLER();
}

/* ── matchHalfwordPatternEntry_802961A ── */
/* Positions, in halfwords, within a pattern record. */
enum {
    RECORD_VALUE_INDEX = 1,   /* the value the record yields on a full match */
    RECORD_PATTERN_INDEX = 2  /* first halfword of the pattern to compare */
};

/* Outcome of comparing a buffer run against a pattern record. */
typedef struct {
    u32 value;   /* the record's value on a full match, else 0 */
    u32 detail;  /* the run's offset on a full match, else the record halfword that differed */
} HalfwordMatchResult;

/* Compares `count` halfwords of the buffer run (found `run_offset` bytes into
 * the buffer) against the record's pattern. */
static HalfwordMatchResult match_halfword_pattern_entry(u32 count, const u16 *record,
                                                        const u16 *run,
                                                        u32 run_offset) {
    HalfwordMatchResult result;
    const u16 *expected = &record[RECORD_PATTERN_INDEX];
    u32 remaining = count;

    /* The loop runs at least once and wraps on a zero count,
     * so it tests the decremented count. */
    do {
        u32 actual_halfword = *run;
        u32 expected_halfword = *expected;

        if (actual_halfword != expected_halfword) {
            result.value = 0;
            result.detail = expected_halfword;
            return result;
        }

        expected++;
        run++;
        remaining--;
    } while (remaining != 0);

    result.value = record[RECORD_VALUE_INDEX];
    result.detail = run_offset;
    return result;
}

/* matchHalfwordPatternEntry_802961A(r2 = count, r3 = record, r6 = run offset,
 * r7 = buffer base) -> r0, r1. r2, r4 and r7 are restored on return. */
Next matchHalfwordPatternEntry_802961A(void) {
    HalfwordMatchResult match =
        match_halfword_pattern_entry(R2, G(u16, R3), G(u16, R7 + R6), R6);
    R0 = match.value;
    R1 = match.detail;
    RETURN_TO_CALLER();
}

/* ── encryption_applyPackAndSetEventFlag_802963C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void encryption_apply_pack_byte(u32 index);
/* generated wrapper: encryption_applyPack_8006e70 calls its typed function encryption_apply_pack_byte directly (C values, no guest registers) */
static inline void call_encryption_applyPack_8006e70(u32 index) {
    encryption_apply_pack_byte(index);
}

EventFlagByte story_flag_set(u32 flag);
/* generated wrapper: SetEventFlag calls its typed function story_flag_set directly (C values, no guest registers) */
static inline void call_SetEventFlag(u32 flag) {
    story_flag_set(flag);
}

/* Event flag number = index - 0x140 + 0x1F60 */
#define PACK_INDEX_BASE 0x140
#define PACK_FLAG_BASE  0x1F60

/* Apply the encryption pack for this index and set its matching event flag. */
static void apply_pack_and_set_flag(u32 packIndex) {
    call_encryption_applyPack_8006e70(packIndex);
    call_SetEventFlag(packIndex - PACK_INDEX_BASE + PACK_FLAG_BASE);
}

/* encryption_applyPackAndSetEventFlag_802963C(r0 = pack index); r0-r3 are returned unchanged */
Next encryption_applyPackAndSetEventFlag_802963C(void) {
    u32 packIndex = R0, savedR1 = R1, savedR2 = R2, savedR3 = R3;
    apply_pack_and_set_flag(packIndex);
    R0 = packIndex;
    R1 = savedR1;
    R2 = savedR2;
    R3 = savedR3;
    RETURN_TO_CALLER();
}

/* ── custMenu_markIdSeenIfNew_8029652 ── */
/* IDs tracked by this bitfield are numbered from here. */
#define FIRST_TRACKED_ID 0x140

enum { SEEN_FLAGS_PER_BYTE = 8 };

/* Mark `id` as seen in the bitfield that starts at word `wordIndex` of dword_203CA48.
 * Returns `id` if it was newly marked, or 0 if its bit was already set. */
static u32 mark_id_if_new(u32 id, u32 wordIndex) {
    u8 *seenBytes = (u8 *)&dword_203CA48;
    u32 bitNumber = id - FIRST_TRACKED_ID;
    u32 byteIndex = (wordIndex << 2) + (bitNumber >> 3);
    u32 mask = 1u << (bitNumber & (SEEN_FLAGS_PER_BYTE - 1));
    u32 bits = seenBytes[byteIndex];

    if (bits & mask)
        return 0;

    seenBytes[byteIndex] = bits | mask;
    return id;
}

/* custMenu_markIdSeenIfNew_8029652(r0 = id, r1 = bitfield word index) -> r0 */
Next custMenu_markIdSeenIfNew_8029652(void) {
    R0 = mark_id_if_new(R0, R1);
    RETURN_TO_CALLER();
}

/* ── customScreen_shuffleBattleFolderStep_8029688 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_active_slot_is_shuffled_chip *r0; } call_getLocOfActiveChips_8027E1C_result_sub_8029688;
/* register form: generated wrapper: getLocOfActiveChips_8027E1C has no typed C interface yet */
static inline call_getLocOfActiveChips_8027E1C_result_sub_8029688 call_getLocOfActiveChips_8027E1C_sub_8029688(u32 r0) {
    R0 = r0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return (call_getLocOfActiveChips_8027E1C_result_sub_8029688){ G(Rec_active_slot_is_shuffled_chip, R0) };
}

u32 shuffle_hword_list(u16 *list, u32 count, u32 divisor);
/* generated wrapper: ShuffleHwordList_SecondaryRNG calls its typed function shuffle_hword_list directly (C values, no guest registers) */
static inline void call_ShuffleHwordList_SecondaryRNG(u16 *list, u32 divisor, u32 count) {
    shuffle_hword_list(list, count, divisor);
}

#define SHUFFLE_LIST A_dword_2033000 /* scratch list of the chip ids being shuffled */

/* An active-chip slot takes part in the shuffle unless its byte 7 is 2 or bit 0 of byte 4 is set. */
static bool active_slot_is_shuffled(Rec_active_slot_is_shuffled_chip *chip) {
    return chip->unk_07 != 2 && !(chip->unk_04 & 1);
}

/* Walk the first `active` chip locations. Each one whose first byte is 0 takes up a folder slot;
 * the shufflable ones are copied folder -> list (gathering) or list -> folder (writing back).
 * Returns how many chips were copied. */
static u32 copy_active_slots(u32 *folder, u32 list, u32 active, bool gathering) {
    u32 copied = 0;

    for (u32 i = 0; i < active; i++) {
        u32 chip = (u32)(uintptr_t)call_getLocOfActiveChips_8027E1C_sub_8029688(i).r0;

        if (LD8(chip) != 0)
            continue;
        if (active_slot_is_shuffled(G(Rec_active_slot_is_shuffled_chip, chip))) {
            if (gathering)
                ST16(list, LD16(*folder));
            else
                ST16(*folder, LD16(list));
            list += 2;
            copied++;
        }
        *folder += 2;
    }
    return copied;
}

/* Same copy for the rest of the folder. The tag chip slot (if any) and the one after it
 * stay where they are. Returns how many chips were copied. */
static u32 copy_remaining_slots(u32 *folder, u32 list, s32 remaining, u32 tag_slot, bool gathering) {
    u32 copied = 0;

    if (remaining <= 0)
        return 0;
    do {
        if (tag_slot != 0 && A_eBattleFolder + tag_slot * 2 == *folder) {
            *folder += 4;
            remaining -= 2;
        } else {
            if (gathering)
                ST16(list, LD16(*folder));
            else
                ST16(*folder, LD16(list));
            *folder += 2;
            list += 2;
            copied++;
            remaining--;
        }
    } while (remaining != 0);
    return copied;
}

/* Shuffle the battle folder, using the secondary RNG.
 * `hand` holds the folder size (+5) and the number of active chips (+6).
 * `count` is only used as the starting list length when there are no active chips. */
static void shuffle_battle_folder(u32 count, S20364C0 *hand, Toolkit *toolkit) {
    BattleState *battle_state = toolkit->BattleStatePtr;
    u32 tag_slot = 0;
    if (battle_state->Unk_44 != 0)
        tag_slot = battle_state->Unk_45;

    /* Gather the shufflable chips into the scratch list. */
    u32 folder = A_eBattleFolder;
    u32 list = SHUFFLE_LIST;
    u32 active = hand->Unk_06;
    if (active != 0) {
        count = copy_active_slots(&folder, list, active, true);
        list += count * 2;
    }
    s32 remaining = hand->Unk_05 - hand->Unk_06;
    count += copy_remaining_slots(&folder, list, remaining, tag_slot, true);

    if (count == 0)
        return;
    call_ShuffleHwordList_SecondaryRNG(dword_2033000, count, count);

    /* Write the shuffled chips back into the same folder slots. */
    list = SHUFFLE_LIST;
    active = hand->Unk_06;
    if (active != 0) {
        folder = A_eBattleFolder;
        list += copy_active_slots(&folder, list, active, false) * 2;
    }
    remaining = hand->Unk_05 - hand->Unk_06;
    copy_remaining_slots(&folder, list, remaining, tag_slot, false);
}

/* customScreen_shuffleBattleFolderStep_8029688(r2 = list length if no active chips, r5 = hand data, r10 = toolkit) */
Next customScreen_shuffleBattleFolderStep_8029688(void) {
    shuffle_battle_folder(R2, G(S20364C0, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── customScreen_buildShuffledChipList_8029788 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_rebuild_and_shuffle_chip_list_entry *r0; } call_getLocOfActiveChips_8027E1C_result_sub_8029788;
/* register form: generated wrapper: getLocOfActiveChips_8027E1C has no typed C interface yet */
static inline call_getLocOfActiveChips_8027E1C_result_sub_8029788 call_getLocOfActiveChips_8027E1C_sub_8029788(u32 r0) {
    R0 = r0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return (call_getLocOfActiveChips_8027E1C_result_sub_8029788){ G(Rec_rebuild_and_shuffle_chip_list_entry, R0) };
}

u32 shuffle_hword_list(u16 *list, u32 count, u32 divisor);
/* generated wrapper: ShuffleHwordList_SecondaryRNG calls its typed function shuffle_hword_list directly (C values, no guest registers) */
static inline void call_ShuffleHwordList_SecondaryRNG_sub_8029788(u16 *list, u32 divisor, u32 count) {
    shuffle_hword_list(list, count, divisor);
}

#define BATTLE_STATE_HAS_EXCLUDED_SLOT 0x44  /* u8: non-zero if one folder slot is excluded */
#define BATTLE_STATE_EXCLUDED_SLOT     0x45  /* u8: index of that folder slot */
#define DECK_FOLDER_SIZE               5     /* u8: number of chips in the folder */
#define DECK_ACTIVE_COUNT              6     /* u8: number of active chip entries */

/* Rebuild the list of folder chips at word_2036660 and shuffle it.
 * First come the chips of the active entries that can go back into the deck, then
 * the chips that are not active at all. */
void rebuild_and_shuffle_chip_list(S20364C0 *deck, Toolkit *toolkit) {
    BattleState *battle_state = toolkit->BattleStatePtr;

    /* Folder slot to leave out of the untouched chips (0 = none). */
    u32 excluded_slot = 0;
    if (battle_state->Unk_44 != 0)
        excluded_slot = battle_state->Unk_45;

    u16 *folder_cursor = eBattleFolder;
    u32 list_cursor = A_word_2036660;
    u32 count = 0;

    /* Keep the chips of active entries that are still available. */
    u32 active_count = deck->Unk_06;
    u32 returned_count = 0;
    if (active_count != 0) {
        u32 index = 0;
        u32 remaining = active_count;
        do {
            Rec_rebuild_and_shuffle_chip_list_entry *entry = call_getLocOfActiveChips_8027E1C_sub_8029788(index).r0;
            /* Entries with a non-zero first byte do not advance the folder cursor. */
            if (entry->unk_00 == 0) {
                if (entry->unk_07 != 2 && (entry->unk_04 & 1) == 0) {
                    ST16(list_cursor, *folder_cursor);
                    list_cursor += 2;
                    count++;
                }
                folder_cursor += 1;
            }
            index++;
            remaining--;
        } while (remaining != 0);
        returned_count = count;
    }

    /* Append the rest of the folder. */
    s32 left = (u32)deck->Unk_05 - (u32)deck->Unk_06;
    if (left > 0) {
        do {
            if (excluded_slot != 0 && A_eBattleFolder + excluded_slot * 2 == (u32)(uintptr_t)folder_cursor) {
                /* Reaching the excluded slot skips two folder entries. */
                folder_cursor += 2;
                left -= 2;
            } else {
                ST16(list_cursor, *folder_cursor);
                folder_cursor += 1;
                list_cursor += 2;
                count++;
                left--;
            }
        } while (left != 0);
    }

    if (count == 0)
        return;

    /* The table gives how many leading chips form their own group: shuffle the
     * returned chips among themselves, then shuffle everything after that group. */
    u32 front_size = byte_80298C8[returned_count];
    if (front_size != 0)
        call_ShuffleHwordList_SecondaryRNG_sub_8029788(G(u16, A_word_2036660), returned_count, returned_count);

    u32 rest_count = count - front_size;
    call_ShuffleHwordList_SecondaryRNG_sub_8029788(G(u16, A_word_2036660 + front_size * 2), rest_count, rest_count);
}

/* customScreen_buildShuffledChipList_8029788(r5 = deck state, r10 = toolkit); r4-r7 are left unchanged */
Next customScreen_buildShuffledChipList_8029788(void) {
    rebuild_and_shuffle_chip_list(G(S20364C0, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── customScreen_refillFolderFromShuffle_802983C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_refill_battle_folder_chip *r0; } call_getLocOfActiveChips_8027E1C_result_sub_802983C;
/* register form: generated wrapper: getLocOfActiveChips_8027E1C has no typed C interface yet */
static inline call_getLocOfActiveChips_8027E1C_result_sub_802983C call_getLocOfActiveChips_8027E1C_sub_802983C(u32 r0) {
    R0 = r0;
    GUEST_CALL(getLocOfActiveChips_8027E1C);
    return (call_getLocOfActiveChips_8027E1C_result_sub_802983C){ G(Rec_refill_battle_folder_chip, R0) };
}

/* Rebuilds the front of the battle folder (eBattleFolder, one halfword per chip) after a turn:
 * first it refills the places of the active chips, then it fills the rest of the open places,
 * both from the chip queue at word_2036660. */

enum {
    BATTLE_STATE_HAS_RESERVED_PAIR = 0x44,
    BATTLE_STATE_RESERVED_INDEX    = 0x45,  /* folder index of the two places to leave alone */

    HAND_TOTAL_COUNT  = 5,                  /* number of folder places to handle */
    HAND_ACTIVE_COUNT = 6,                  /* how many of those belong to active chips */

    CHIP_IN_USE = 0,                        /* nonzero: no folder place for this entry */
    CHIP_FLAGS  = 4,                        /* bit 0: keep the chip in its place */
    CHIP_KIND   = 7                         /* kind 2: keep the chip in its place */
};

/* Returns the count of places left over: 0, or negative if there were more active chips
 * than places. */
static s32 refill_battle_folder(Toolkit *toolkit, Rec_refill_battle_folder_hand *hand) {
    BattleState *battle_state = toolkit->BattleStatePtr;
    u32 reserved_index = 0;                 /* 0 means nothing is reserved */
    if (battle_state->Unk_44 != 0)
        reserved_index = battle_state->Unk_45;

    u32 next_chip = A_word_2036660;
    u16 *folder_slot = eBattleFolder;

    u32 active_count = hand->unk_06;
    for (u32 i = 0; i < active_count; i++) {
        Rec_refill_battle_folder_chip *chip = call_getLocOfActiveChips_8027E1C_sub_802983C(i).r0;
        if (chip->unk_00 != 0)
            continue;
        if (chip->unk_07 != 2 && !(chip->unk_04 & 1)) {
            *folder_slot = LD16(next_chip);
            next_chip += 2;
        }
        folder_slot += 1;
    }

    s32 remaining = (u32)hand->unk_05 - (u32)hand->unk_06;
    if (remaining <= 0)
        return remaining;

    do {
        if (reserved_index != 0 && A_eBattleFolder + reserved_index * 2 == (u32)(uintptr_t)folder_slot) {
            /* step over the reserved pair */
            folder_slot += 2;
            remaining -= 2;
        } else {
            *folder_slot = LD16(next_chip);
            folder_slot += 1;
            next_chip += 2;
            remaining -= 1;
        }
    } while (remaining != 0);

    return remaining;
}

/* customScreen_refillFolderFromShuffle_802983C(r5 = hand data, r10 = toolkit) -> r3 = places left over */
Next customScreen_refillFolderFromShuffle_802983C(void) {
    R3 = (u32)refill_battle_folder(G(Toolkit, R10), G(Rec_refill_battle_folder_hand, R5));
    RETURN_TO_CALLER();
}

/* ── sub_80298D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r6, r7; bool z, n, c, v; } call_fifo_pushRecord16_8009FF8_result;
/* register form: generated wrapper: fifo_pushRecord16_8009FF8 has no typed C interface yet */
static inline call_fifo_pushRecord16_8009FF8_result call_fifo_pushRecord16_8009FF8_sub_80298D8(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(fifo_pushRecord16_8009FF8);
    return (call_fifo_pushRecord16_8009FF8_result){ R4, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Push one 16-bit record for the object whose base address is `object`.
 * The record address is 0x40600000 + object->field at +0x44, and the record
 * tag is 0xD796 (the original passes it as r1). */
#define RECORD_FIFO_REGION 0x40600000u
#define RECORD_TAG_D796    0xD796u

void push_object_record(S20364C0 *object) {
    u32 record_address = RECORD_FIFO_REGION + object->StepTimer2;
    /* The callee leaves r4, r6, r7 and the flags set; the caller relies on them. */
    call_fifo_pushRecord16_8009FF8_sub_80298D8(record_address, RECORD_TAG_D796, 1, 0);
}

/* sub_80298D8(r5 = object) -> r2 r3 r4 r6 r7 lr (the callee's results) */
Next sub_80298D8(void) {
    push_object_record(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── custMenu_80298F4 ── */
/* First battle tutorial custMenu handler.
 *
 * The menu struct's state byte at +0x0C selects one of six tutorial checks.
 * Each check returns the text script index to show, or 0 when there is
 * nothing to show this frame. When a script is produced it is played through
 * the chatbox (TextScriptFirstBattleTutorials is a table of text archives,
 * one entry per tutorial state), then the menu is parked while the text
 * plays: the old value of the timer byte at +0x01 is saved to +0x0D, the
 * timer is restarted at 0x34 and the halfword counter at +0x02 is cleared.
 *
 * Returns 1 if a script was started, 0 otherwise (state 0xFF, states with no
 * check, or a check that returned nothing).
 *
 * Only the menu pointer (r5) is actually used; r4/r6/r7/r10 pass through
 * untouched, and r2/r3 are left exactly as the called game routines leave
 * them, matching the original.
 */

/* register form: calls battleTutorialCheckCustomScreen outside this file, which has no typed C interface yet */
static u32 tutorial_script_0(u32 state) {
    R0 = state;
    GUEST_CALL(battleTutorialCheckCustomScreen);
    return R0;
}

/* register form: calls battle_getPrepStatus_80299B6 outside this file, which has no typed C interface yet */
static u32 tutorial_script_1(u32 state) {
    R0 = state;
    GUEST_CALL(battle_getPrepStatus_80299B6);
    return R0;
}

/* register form: calls battleTutorial_getMessageId outside this file, which has no typed C interface yet */
static u32 tutorial_script_3(u32 state) {
    R0 = state;
    GUEST_CALL(battleTutorial_getMessageId);
    return R0;
}

/* register form: calls battle_tutorialCheckEmotionMsg outside this file, which has no typed C interface yet */
static u32 tutorial_script_4(u32 state) { /* tutorial states 4 and 5 share this check */
    R0 = state;
    GUEST_CALL(battle_tutorialCheckEmotionMsg);
    return R0;
}

/* register form: calls t1_checkCustomChipMsg outside this file, which has no typed C interface yet */
static u32 tutorial_script_6(u32 state) {
    R0 = state;
    GUEST_CALL(t1_checkCustomChipMsg);
    return R0;
}

/* register form: calls chatbox_runScript outside this file, which has no typed C interface yet */
static void run_chatbox_script(u32 archive, u32 script_idx) {
    R0 = archive;
    R1 = script_idx;
    GUEST_CALL(chatbox_runScript);
}

static u32 first_battle_tutorial_menu(S20364C0 *menu) {
    u32 state = menu->FirstBattleTutorialStep;

    u32 script;
    switch (state) {
    case 0:  script = tutorial_script_0(state); break;
    case 1:  script = tutorial_script_1(state); break;
    case 3:  script = tutorial_script_3(state); break;
    case 4:
    case 5:  script = tutorial_script_4(state); break;
    case 6:  script = tutorial_script_6(state); break;
    default: return 0; /* 0xFF: no tutorial active; state 2 and others have no check */
    }

    if (script == 0)
        return 0; /* the check found nothing to say this frame */

    /* Pick the text archive for this tutorial state and start the script. */
    u32 archive = TextScriptFirstBattleTutorials[state];
    run_chatbox_script(archive, script);

    /* Park the menu while the text is on screen. */
    menu->Unk_0d = menu->JumpOffset01; /* remember the previous timer value */
    menu->JumpOffset01 = 0x34;            /* restart the timer at 0x34 ticks */
    menu->StateHandledAndCustMenuStep = 0;              /* clear the halfword counter */
    return 1;
}

/* custMenu_80298F4(r5 = custMenu) -> r0; r2/r3 reflect the callees, r4-r7/r10 untouched */
Next custMenu_80298F4(void) {
    R0 = first_battle_tutorial_menu(G(S20364C0, R5));
    RETURN_TO_CALLER();
}

/* ── battleTutorialCheckCustomScreen ── */
/* Result of the tutorial custom-screen check: r0 = screen code, r2 = r2 as the original leaves it. */
typedef struct {
    u32 r0;
    u32 r2;
} TutorialScreenResult;

static TutorialScreenResult screen_result(u32 r0, u32 r2) {
    TutorialScreenResult res = { r0, r2 };
    return res;
}

/* Shared tail (loc_80299B2): no tutorial screen; r0 = 0, r2 passed through. */
static TutorialScreenResult tutorial_screen_none(u32 r2) {
    return screen_result(0, r2);
}

/* Picks the tutorial screen code from the battle object's tutorial bytes. */
static TutorialScreenResult tutorial_check_custom_screen(Rec_tutorial_check_custom_screen_battle_obj *battle_obj, u32 r2) {
    u32 state, flag8, first, second, low, high, r2_out;

    /* Only applies when the tutorial state byte is 0x0A. */
    state = battle_obj->unk_07;
    if (state != 0xA)
        return tutorial_screen_none(r2);

    flag8 = battle_obj->unk_08;
    if (flag8 == 0)
        return screen_result(0xC, r2);

    if (flag8 == 1) {
        /* Single-entry case: byte at +0x48 must be 0 or 2 to show screen 0xB. */
        u32 mode = battle_obj->unk_48;
        if (mode == 0 || mode == 2)
            return screen_result(0xB, r2);
        return screen_result(0x17, r2);
    }

    /* Two-entry case: sort the bytes at +0x48 and +0x49 so low <= high.
     * The original also stores the first byte into r2 on this path. */
    first = battle_obj->unk_48;
    second = battle_obj->unk_49;
    r2_out = r2;
    if (first >= second) {
        r2_out = first;
        low = second;
        high = first;
    } else {
        low = first;
        high = second;
    }

    /* Screen is ready only when the pair is exactly (0, 2). */
    if (low == 0 && high == 2)
        return tutorial_screen_none(r2_out);
    return screen_result(0x17, r2_out);
}

/* battleTutorialCheckCustomScreen(r5 = battle object) -> r0, r2 */
Next battleTutorialCheckCustomScreen(void) {
    TutorialScreenResult res = tutorial_check_custom_screen(G(Rec_tutorial_check_custom_screen_battle_obj, R5), R2);
    R0 = res.r0;
    R2 = res.r2;
    RETURN_TO_CALLER();
}

/* Entry at loc_80299B2: the caller already pushed lr, so pop the frame on return. */
Next loc_80299B2(void) {
    TutorialScreenResult res = tutorial_screen_none(R2);
    R0 = res.r0;
    R2 = res.r2;
    RETURN_POP_FRAME(0);
}
