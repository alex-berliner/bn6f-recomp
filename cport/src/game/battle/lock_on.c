/*
 * battle/lock_on.c
 * Tests offset lists in front of an object for a target to lock on to.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_findTargetablePanelInOffsets_8026450 ── */
FrontDirection front_direction_of(BattleObject *obj);
u32 check_enemy_or_ally_panel_object_checkEnemyOrAllyPanel_800E680(u32 x, u32 y, BattleObject *obj);

enum {
    END_OF_OFFSETS = 0x7F, /* dx value that ends the offset table */
    GRID_COLUMN_MAX = 6,   /* valid columns after the facing mirror: 0..6 */
    GRID_ROW_MAX = 3       /* valid rows: 0..3 */
};

/* One candidate panel relative to the origin; layout as this function uses it. */

/* The panel found. When none matches, column is 0 and row holds the last value
 * the search worked out, which the original also hands back. */

/* Scans the offset table for a panel that passes the enemy/ally check.
 * The x offsets are mirrored by the unit's facing; the column must stay on the grid
 * and must not lie past the limit column in the facing direction, and the row must
 * stay on the grid. */
TargetablePanel find_targetable_panel(u32 origin_column, u32 origin_row,
                                      const PanelOffset_battle_findTargetablePanelInOffsets_8026450 *offset,
                                      BattleObject *unit, u32 limit_column) {
    TargetablePanel result;
    FrontDirection front = front_direction_of(unit);
    s32 facing = front.facing_multiplier;
    u32 flip_column_or_row = front.direction_flip;

    for (; offset->dx != END_OF_OFFSETS; offset++) {
        s32 column = offset->dx * facing + origin_column;
        if (column < 0 || column > GRID_COLUMN_MAX) {
            continue;
        }

        s32 facing_column = column * facing;
        s32 facing_limit = limit_column * facing;
        flip_column_or_row = facing_column;
        if (facing_column > facing_limit) {
            continue;
        }

        s32 row = offset->dy + origin_row;
        flip_column_or_row = row;
        if (row < 0 || row > GRID_ROW_MAX) {
            continue;
        }

        if (check_enemy_or_ally_panel_object_checkEnemyOrAllyPanel_800E680(column, row, unit) != 0) {
            result.column = column;
            result.row = row;
            return result;
        }
    }

    result.column = 0;
    result.row = flip_column_or_row;
    return result;
}

Next battle_findTargetablePanelInOffsets_8026450(void) {
    TargetablePanel panel = find_targetable_panel(
        R0, R1, G(PanelOffset_battle_findTargetablePanelInOffsets_8026450, R2), G(BattleObject, R5), R6);
    R0 = panel.column;
    R1 = panel.row;
    RETURN_TO_CALLER();
}

/* ── battle_scanPanelOffsetPattern ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
typedef struct {
    u32 facing_multiplier;
    u32 direction_flip;
} call_object_getFrontDirection_result_battle_scanPanelOffsetPattern;
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline call_object_getFrontDirection_result_battle_scanPanelOffsetPattern
call_object_getFrontDirection_battle_scanPanelOffsetPattern(BattleObject *obj) {
    FrontDirection result = front_direction_of(obj);
    return (call_object_getFrontDirection_result_battle_scanPanelOffsetPattern){result.facing_multiplier,
                                                                                result.direction_flip};
}

u32 check_enemy_or_ally_panel_object_checkEnemyOrAllyPanel_800E680(u32 x, u32 y, BattleObject *obj);
/* generated wrapper: object_checkEnemyOrAllyPanel_800E680 calls its typed function check_enemy_or_ally_panel_object_checkEnemyOrAllyPanel_800E680 directly (C values, no guest registers) */
static inline u32 call_object_checkEnemyOrAllyPanel_800E680_battle_scanPanelOffsetPattern(u32 x, u32 y,
                                                                                          BattleObject *obj) {
    return check_enemy_or_ally_panel_object_checkEnemyOrAllyPanel_800E680(x, y, obj);
}

bool all_panels_ahead_pass(u32 x, u32 y, u32 end_x, BattleObject *object);

/* One entry of a panel pattern table, as this function uses it: a panel offset from the start panel. */

enum {
    PATTERN_END = 0x7F,    /* dx value that terminates a pattern */
    FIELD_LAST_COLUMN = 6, /* the field is 7 panels wide */
    FIELD_LAST_ROW = 3     /* and 4 panels high */
};

/* Result of battle_scanPanelOffsetPattern: the matched panel column and row.
 * x is 0 when nothing matched. On a miss, y holds the last intermediate value (see below). */

/* Walk a pattern of (dx, dy) pairs, relative to the start panel and mirrored by the
 * object's facing direction, until the terminator. Return the first panel that is inside
 * the field and passes both the enemy/ally panel check and the panel span check. */
PanelScanResult_battle_scanPanelOffsetPattern scan_panel_offset_pattern(u32 start_x, u32 start_y,
                                                                        ScanPanelOffset *pattern, u32 saved_r6,
                                                                        BattleObject *object) {
    call_object_getFrontDirection_result_battle_scanPanelOffsetPattern front =
        call_object_getFrontDirection_battle_scanPanelOffsetPattern(object);
    u32 dir = front.facing_multiplier; /* +1 or -1 depending on facing */
    /* The y result of a miss: starts as what the direction query left behind. */
    u32 leftover_y = front.direction_flip;
    u32 limit = saved_r6 * dir; /* upper bound for column * dir */

    for (ScanPanelOffset *offset = pattern; offset->dx != PATTERN_END; offset++) {
        /* Column: must be on the field. */
        u32 col = offset->dx * dir + start_x;
        if (col < 0 || col > FIELD_LAST_COLUMN) {
            continue;
        }

        /* Column scaled by facing must not pass the caller's bound. */
        leftover_y = col * dir;
        if ((s32)leftover_y > (s32)limit) {
            continue;
        }

        /* Row: must be on the field. */
        u32 row = offset->dy + start_y;
        leftover_y = row;
        if (row < 0 || row > FIELD_LAST_ROW) {
            continue;
        }

        /* The panel must be an enemy or ally panel, and every panel of the span must pass too. */
        if (call_object_checkEnemyOrAllyPanel_800E680_battle_scanPanelOffsetPattern(col, row, object) == 0) {
            continue;
        }
        if (all_panels_ahead_pass(col, row, saved_r6, object)) {
            PanelScanResult_battle_scanPanelOffsetPattern hit = {col, row};
            return hit;
        }
    }

    /* No match: x = 0, and y keeps the last value computed above. */
    PanelScanResult_battle_scanPanelOffsetPattern miss = {0, leftover_y};
    return miss;
}

/* battle_scanPanelOffsetPattern (0x080264A8): r0 = start x, r1 = start y, r2 = pattern,
 * r5 = object, r6/r7 = caller values passed through. Returns r0 = x, r1 = y. */
Next battle_scanPanelOffsetPattern(void) {
    PanelScanResult_battle_scanPanelOffsetPattern hit =
        scan_panel_offset_pattern(R0, R1, G(ScanPanelOffset, R2), R6, G(BattleObject, R5));
    R0 = hit.x;
    R1 = hit.y;
    RETURN_TO_CALLER();
}

/* ── battle_checkPanelSpanAllPass_8026510 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_8026510(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
typedef struct {
    u32 param;
    u32 args;
} call_GetAllianceDependentPanelParamArgs_result;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result call_GetAllianceDependentPanelParamArgs(
    u32 table, BattleObject *object) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(G(u32, table), object);
    return (call_GetAllianceDependentPanelParamArgs_result){result.param, result.args};
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

/* Walk the row from (x, y) in the direction the object faces, up to but not
 * including end_x, testing each panel against the object's alliance-dependent
 * panel parameters (byte_8026544).
 * Returns false at the first panel that fails, true if every panel passes. */
bool all_panels_ahead_pass(u32 x, u32 y, u32 end_x, BattleObject *object) {
    u32 step = call_object_getFrontDirection_sub_8026510(object);

    do {
        call_GetAllianceDependentPanelParamArgs_result params =
            call_GetAllianceDependentPanelParamArgs(A_byte_8026544, object);

        if (call_object_checkPanelParameters(x, y, params.param, params.args) == 0) {
            return false;
        }

        x += step;
    } while (x != end_x);

    return true;
}

/* battle_checkPanelSpanAllPass_8026510(r0 = panel x, r1 = panel y, r2 = end panel x, r5 = battle object) -> r0
 * r1 (panel y) is returned unchanged. */
Next battle_checkPanelSpanAllPass_8026510(void) {
    u32 panel_y = R1;
    R0 = all_panels_ahead_pass(R0, panel_y, R2, G(BattleObject, R5));
    R1 = panel_y; /* the panel check overwrites r1; the original restores it */
    RETURN_TO_CALLER();
}

/* ── battle_beastJumpLockOn_8026554 ── */
/*
 * Beast Out jump lock-on dispatch (0x08026554).
 *
 * The caller supplies a panel coordinate and a check id. If the coordinate is
 * inside the 6x3 playfield, the check id selects which lock-on check runs for
 * it. Otherwise check 0 (the object's own panel) runs.
 */

PanelXY get_object_panel_xy(BattleObject *object);
TargetablePanel probe_panel_chain(BattleObject *object, u32 limit_column, u32 row);
facing_offsets_result check_facing_offsets_8026753(BattleObject *object, u32 base, u32 dir);
PanelCheckResult_battle_validateFacingPanelAlliance_80265FE run_facing_offset_check(BattleObject *obj,
                                                                                    BattleObject *objectAddress,
                                                                                    u32 basePosition,
                                                                                    u32 frontDirection);
facing_offsets_result check_facing_offsets_8026761(BattleObject *obj, u32 base, u32 dir);
facing_offsets_result check_facing_offsets_table(BattleObject *obj, u32 base, u32 direction);
PanelCheckResult_battle_validateFacingPanelAlliance_80265FE check_facing_panel_alliance(BattleObject *object,
                                                                                        BattleObject *objectAddress,
                                                                                        u32 base, u32 dir);
facing_offsets_result check_facing_offsets_table_b(BattleObject *obj, u32 base, u32 direction);
facing_offsets_result run_fixed_facing_offset_check(BattleObject *obj, u32 base, u32 dir);
PanelCheckResult_battle_validateFacingPanelAlliance_80265FE check_facing_offsets_and_alliance(BattleObject *object,
                                                                                              u32 base_position,
                                                                                              u32 facing_scale);
ScanPanelResult scan_object_panel_pattern(u32 panel_x, u32 panel_y, BattleObject *caller_r5);
facing_offsets_result checkFacingTileMatch(BattleObject *object, u32 panel_x, u32 panel_y);
facing_offsets_result check_facing_default_table(BattleObject *obj, u32 base, u32 dir);
facing_offsets_result check_beast_jump_facing_offsets(BattleObject *obj, u32 base, u32 direction);
PanelCheckResult_battle_validateFacingPanelAlliance_80265FE find_jump_lock_on_target(
    BattleObject *unit, u32 origin_column, u32 origin_row,
    const PanelOffset_battle_findTargetablePanelInOffsets_8026450 *offsets);
facing_offsets_result beast_jump_lockon_facing_check(BattleObject *obj, u32 base, u32 front_direction);
PanelCheckResult_battle_validateFacingPanelAlliance_80265FE check_facing_offsets_and_apply_sub_802670E(
    BattleObject *object, BattleObject *object_address, u32 base_position, u32 front_direction);
facing_offsets_result run_facing_tile_check(BattleObject *obj, u32 base, u32 dir);
facing_offsets_result check_any_adjacent_tile(BattleObject *obj, u32 origin, u32 direction);

enum { PLAYFIELD_COLUMNS = 6, PLAYFIELD_ROWS = 3 };

/* Lock-on check ids, in the order of the game's handler table. */
enum {
    LOCKON_CHECK_OWN_PANEL = 0,
    LOCKON_CHECK_PANEL_CHAIN = 1,
    LOCKON_CHECK_FACING_TABLE_A = 2,
    LOCKON_CHECK_FACING_ALLIANCE_A = 3,
    LOCKON_CHECK_FACING_TABLE_C = 4,
    LOCKON_CHECK_FACING_TABLE_D = 5,
    LOCKON_CHECK_FACING_ALLIANCE_B = 6,
    LOCKON_CHECK_FACING_TABLE_B = 7,
    LOCKON_CHECK_FIXED_FACING = 8,
    LOCKON_CHECK_FACING_ALLIANCE_C = 9,
    LOCKON_CHECK_PANEL_PATTERN = 10,
    LOCKON_CHECK_FACING_TILE_MATCH = 11,
    LOCKON_CHECK_DEFAULT_TABLE = 12,
    LOCKON_CHECK_BEAST_JUMP_OFFSETS = 13,
    LOCKON_CHECK_FIND_TARGET = 14,
    LOCKON_CHECK_BEAST_JUMP_FACING = 15,
    LOCKON_CHECK_FACING_ALLIANCE_D = 16,
    LOCKON_CHECK_FACING_TILE = 17,
    LOCKON_CHECK_ANY_ADJACENT = 18
};

/* The two values a lock-on check yields, and the object it was run for. */
typedef struct {
    u32 first_value;
    u32 second_value;
    BattleObject *object;
} LockOnDispatch;

/* Run the lock-on check selected by `mode` for panel (x, y).
 * A panel outside the playfield uses the "own panel" lookup. */
static LockOnDispatch dispatch_lockon_check(u32 x, u32 y, u32 mode, BattleObject *object) {
    LockOnDispatch result = {0, 0, object};

    if (x == 0 || x > PLAYFIELD_COLUMNS || y == 0 || y > PLAYFIELD_ROWS) {
        mode = LOCKON_CHECK_OWN_PANEL;
    }

    switch (mode) {
    case LOCKON_CHECK_OWN_PANEL: {
        PanelXY panel = get_object_panel_xy(object);
        result.first_value = panel.x;
        result.second_value = panel.y;
        break;
    }
    case LOCKON_CHECK_PANEL_CHAIN: {
        TargetablePanel panel = probe_panel_chain(object, x, y);
        result.first_value = panel.column;
        result.second_value = panel.row;
        break;
    }
    case LOCKON_CHECK_FACING_TABLE_A: {
        facing_offsets_result check = check_facing_offsets_8026753(object, x, y);
        result.first_value = check.found;
        result.second_value = check.offset;
        break;
    }
    case LOCKON_CHECK_FACING_ALLIANCE_A: {
        PanelCheckResult_battle_validateFacingPanelAlliance_80265FE check =
            run_facing_offset_check(object, object, x, y);
        result.first_value = check.facing_panel;
        result.second_value = check.second_value;
        break;
    }
    case LOCKON_CHECK_FACING_TABLE_C: {
        facing_offsets_result check = check_facing_offsets_8026761(object, x, y);
        result.first_value = check.found;
        result.second_value = check.offset;
        break;
    }
    case LOCKON_CHECK_FACING_TABLE_D: {
        facing_offsets_result check = check_facing_offsets_table(object, x, y);
        result.first_value = check.found;
        result.second_value = check.offset;
        break;
    }
    case LOCKON_CHECK_FACING_ALLIANCE_B: {
        PanelCheckResult_battle_validateFacingPanelAlliance_80265FE check =
            check_facing_panel_alliance(object, object, x, y);
        result.first_value = check.facing_panel;
        result.second_value = check.second_value;
        break;
    }
    case LOCKON_CHECK_FACING_TABLE_B: {
        facing_offsets_result check = check_facing_offsets_table_b(object, x, y);
        result.first_value = check.found;
        result.second_value = check.offset;
        break;
    }
    case LOCKON_CHECK_FIXED_FACING: {
        facing_offsets_result check = run_fixed_facing_offset_check(object, x, y);
        result.first_value = check.found;
        result.second_value = check.offset;
        break;
    }
    case LOCKON_CHECK_FACING_ALLIANCE_C: {
        PanelCheckResult_battle_validateFacingPanelAlliance_80265FE check =
            check_facing_offsets_and_alliance(object, x, y);
        result.first_value = check.facing_panel;
        result.second_value = check.second_value;
        break;
    }
    case LOCKON_CHECK_PANEL_PATTERN: {
        ScanPanelResult panel = scan_object_panel_pattern(x, y, object);
        result.first_value = panel.column;
        result.second_value = panel.row;
        break;
    }
    case LOCKON_CHECK_FACING_TILE_MATCH: {
        facing_offsets_result check = checkFacingTileMatch(object, x, y);
        result.first_value = check.found;
        result.second_value = check.offset;
        break;
    }
    case LOCKON_CHECK_DEFAULT_TABLE: {
        facing_offsets_result check = check_facing_default_table(object, x, y);
        result.first_value = check.found;
        result.second_value = check.offset;
        break;
    }
    case LOCKON_CHECK_BEAST_JUMP_OFFSETS: {
        facing_offsets_result check = check_beast_jump_facing_offsets(object, x, y);
        result.first_value = check.found;
        result.second_value = check.offset;
        break;
    }
    case LOCKON_CHECK_FIND_TARGET: {
        /* The offset table is in ROM and is taken by its address. */
        PanelCheckResult_battle_validateFacingPanelAlliance_80265FE check =
            find_jump_lock_on_target(object, x, y, byte_802679B);
        result.first_value = check.facing_panel;
        result.second_value = check.second_value;
        break;
    }
    case LOCKON_CHECK_BEAST_JUMP_FACING: {
        facing_offsets_result check = beast_jump_lockon_facing_check(object, x, y);
        result.first_value = check.found;
        result.second_value = check.offset;
        break;
    }
    case LOCKON_CHECK_FACING_ALLIANCE_D: {
        PanelCheckResult_battle_validateFacingPanelAlliance_80265FE check =
            check_facing_offsets_and_apply_sub_802670E(object, object, x, y);
        result.first_value = check.facing_panel;
        result.second_value = check.second_value;
        break;
    }
    case LOCKON_CHECK_FACING_TILE: {
        facing_offsets_result check = run_facing_tile_check(object, x, y);
        result.first_value = check.found;
        result.second_value = check.offset;
        break;
    }
    case LOCKON_CHECK_ANY_ADJACENT: {
        facing_offsets_result check = check_any_adjacent_tile(object, x, y);
        result.first_value = check.found;
        result.second_value = check.offset;
        break;
    }
    default:
        break; /* no such check id in the game's table */
    }

    return result;
}

LockOnResult run_lockon_check(u32 x, u32 y, u32 mode, u32 check_id_copy, BattleObject *object) {
    LockOnDispatch result = dispatch_lockon_check(x, y, mode, object);
    return (LockOnResult){result.first_value, result.second_value};
}

/* battle_beastJumpLockOn_8026554(panel x, panel y, check id). */
Next battle_beastJumpLockOn_8026554(void) {
    LockOnDispatch result = dispatch_lockon_check(R0, R1, R2, G(BattleObject, R5));
    R0 = result.first_value;
    R1 = result.second_value;
    R5 = (u32)(uintptr_t)result.object;
    RETURN_TO_CALLER();
}

/* ── battle_checkFacingOffsets ── */
enum {
    FACING_OFFSET_LIST_END = 0x7F, /* terminator of the column offset table */
};

TargetablePanel find_targetable_panel(u32 origin_column, u32 origin_row,
                                      const PanelOffset_battle_findTargetablePanelInOffsets_8026450 *offset,
                                      BattleObject *unit, u32 limit_column);
FrontDirection front_direction_of(BattleObject *obj);

/* Look for a targetable panel from a series of origin columns: first the given column, then that column
 * shifted by each entry of byte_8026735, mirrored to the unit's facing direction. Every origin is
 * searched with the same panel offset list. Returns the first panel found (column, row); when the
 * column table ends, returns column 0 with the terminator in place of the row. */
facing_offsets_result scan_facing_offsets(PanelOffset_battle_findTargetablePanelInOffsets_8026450 *offset_list,
                                          BattleObject *unit, u32 base_column, u32 row) {
    facing_offsets_result result;
    u32 origin_column = base_column;
    const s8 *column_offset = byte_8026735;

    for (;;) {
        TargetablePanel panel = find_targetable_panel(origin_column, row, offset_list, unit, base_column);
        if (panel.column != 0) {
            result.found = panel.column;
            result.offset = panel.row;
            return result;
        }

        u32 facing = front_direction_of(unit).facing_multiplier;
        s32 shift = *column_offset;
        if (shift == FACING_OFFSET_LIST_END) {
            result.found = 0;
            result.offset = shift;
            return result;
        }
        column_offset++;
        origin_column = facing * shift + base_column;
    }
}

Next battle_checkFacingOffsets(void) {
    facing_offsets_result r = scan_facing_offsets(G(PanelOffset_battle_findTargetablePanelInOffsets_8026450, R0),
                                                  G(BattleObject, R5), R6, R7);
    R0 = r.found;
    R1 = r.offset;
    RETURN_TO_CALLER();
}

/* ── battle_validateFacingPanelAlliance_80265FE ── */
/* battle_validateFacingPanelAlliance_80265FE: checks whether the panel in the facing column on the
 * middle row is valid for the battle object. If it is, the target row becomes the middle row;
 * otherwise the column and row are returned unchanged. */

enum {
    MIDDLE_PANEL_ROW = 2, /* the row that is checked, and picked when the check passes */
};

u32 check_enemy_or_ally_panel_object_checkEnemyOrAllyPanel_800E680(u32 x, u32 y, BattleObject *obj);

PanelCheckResult_battle_validateFacingPanelAlliance_80265FE check_enemy_or_ally_panel(u32 facing_panel,
                                                                                      u32 second_value,
                                                                                      BattleObject *battle_object) {
    /* the shared interface of this function passes the battle object as a u32 address */
    BattleObject *obj = battle_object;
    PanelCheckResult_battle_validateFacingPanelAlliance_80265FE out;

    out.facing_panel = facing_panel;
    if (check_enemy_or_ally_panel_object_checkEnemyOrAllyPanel_800E680(facing_panel, MIDDLE_PANEL_ROW, obj) != 0) {
        out.second_value = MIDDLE_PANEL_ROW;
    } else {
        out.second_value = second_value;
    }
    return out;
}

/* battle_validateFacingPanelAlliance_80265FE: thin adapter; the typed function does the work. */
Next battle_validateFacingPanelAlliance_80265FE(void) {
    PanelCheckResult_battle_validateFacingPanelAlliance_80265FE res =
        check_enemy_or_ally_panel(R0, R1, G(BattleObject, R5));
    R0 = res.facing_panel;
    R1 = res.second_value;
    RETURN_TO_CALLER();
}

/* ── battle_getObjectPanelXY ── */

/* Get the battle grid panel (column, row) that a battle object occupies. */
PanelXY get_object_panel_xy(BattleObject *object) {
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
TargetablePanel find_targetable_panel(u32 origin_column, u32 origin_row,
                                      const PanelOffset_battle_findTargetablePanelInOffsets_8026450 *offset,
                                      BattleObject *unit, u32 limit_column);

enum {
    ROW_OFFSET_LIST_END = 0x7F, /* terminator of the row offset list at byte_8026730 */
    /* where the two panel offset tables lie, counted from the start of the row offset list */
    OWN_ROW_PANEL_OFFSETS_START = A_byte_802673A - A_byte_8026730,
    OTHER_ROW_PANEL_OFFSETS_START = A_byte_802673C - A_byte_8026730
};

/*
 * Look for a targetable panel along a chain of rows. The first probe starts
 * from the object's panel column on row `row`, using offset table byte_802673A
 * when the object already stands on that row and byte_802673C otherwise. Each
 * entry of byte_8026730 then gives a row offset from `row`, probed with
 * byte_802673C. Stop at the first panel found (nonzero column), or at the end
 * of the list, which yields column 0 and the terminator as the row.
 */
TargetablePanel probe_panel_chain(BattleObject *object, u32 limit_column, u32 row) {
    s32 table_start = (object->PanelY == row) ? OWN_ROW_PANEL_OFFSETS_START : OTHER_ROW_PANEL_OFFSETS_START;
    const PanelOffset_battle_findTargetablePanelInOffsets_8026450 *offsets =
        (const PanelOffset_battle_findTargetablePanelInOffsets_8026450 *)(byte_8026730 + table_start);
    u32 probe_row = row;
    const s8 *row_offset_entry = byte_8026730;

    for (;;) {
        TargetablePanel panel = find_targetable_panel(object->PanelX, probe_row, offsets, object, limit_column);
        if (panel.column != 0) {
            return panel;
        }

        s32 row_offset = *row_offset_entry;
        if (row_offset == ROW_OFFSET_LIST_END) {
            return (TargetablePanel){0, ROW_OFFSET_LIST_END};
        }

        row_offset_entry++;
        probe_row = row_offset + row;
        offsets = (const PanelOffset_battle_findTargetablePanelInOffsets_8026450 *)(byte_8026730 +
                                                                                    OTHER_ROW_PANEL_OFFSETS_START);
    }
}

/* battle_probePanelChainRows_8026622(r5 = object, r6 = limit column, r7 = row) -> r0 r1 (r5 unchanged) */
Next battle_probePanelChainRows_8026622(void) {
    u32 object = R5;
    TargetablePanel panel = probe_panel_chain(G(BattleObject, object), R6, R7);
    R0 = panel.column;
    R1 = panel.row;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_beastJumpCheckFacingTableA_8026650 ── */
facing_offsets_result scan_facing_offsets(PanelOffset_battle_findTargetablePanelInOffsets_8026450 *target,
                                          BattleObject *objPtr, u32 base, u32 dir);

/* Run the facing-relative panel check for a Beast Out jump lock-on using the
 * offset table at byte_8026753, and pass the scan's results back to the caller. */
facing_offsets_result check_facing_offsets_8026753(BattleObject *object, u32 base, u32 dir) {
    return scan_facing_offsets(byte_8026753, object, base, dir);
}

/* battle_beastJumpCheckFacingTableA_8026650(object, base, dir) -> the two results of the facing scan */
Next battle_beastJumpCheckFacingTableA_8026650(void) {
    facing_offsets_result r = check_facing_offsets_8026753(G(BattleObject, R5), R6, R7);
    R0 = r.found;
    R1 = r.offset;
    RETURN_TO_CALLER();
}

/* ── battle_runFacingOffsetCheck_802665A ── */
facing_offsets_result scan_facing_offsets(PanelOffset_battle_findTargetablePanelInOffsets_8026450 *target,
                                          BattleObject *objPtr, u32 base, u32 dir);
PanelCheckResult_battle_validateFacingPanelAlliance_80265FE check_enemy_or_ally_panel(u32 facing_panel,
                                                                                      u32 second_value,
                                                                                      BattleObject *battle_object);

/* battle_runFacingOffsetCheck_802665A: scan the facing-offset table at byte_802675A for the current
 * battle object, then run the enemy/ally panel check on the scan's result. */
PanelCheckResult_battle_validateFacingPanelAlliance_80265FE run_facing_offset_check(BattleObject *obj,
                                                                                    BattleObject *objectAddress,
                                                                                    u32 basePosition,
                                                                                    u32 frontDirection) {
    facing_offsets_result record = scan_facing_offsets(byte_802675A, obj, basePosition, frontDirection);

    return check_enemy_or_ally_panel(record.found, record.offset, objectAddress);
}

/* battle_runFacingOffsetCheck_802665A() -> facing panel and the panel check's second value */
Next battle_runFacingOffsetCheck_802665A(void) {
    PanelCheckResult_battle_validateFacingPanelAlliance_80265FE result =
        run_facing_offset_check(G(BattleObject, R5), G(BattleObject, R5), R6, R7);
    R0 = result.facing_panel;
    R1 = result.second_value;
    RETURN_TO_CALLER();
}

/* ── battle_runFacingOffsetCheck_8026668 ── */
facing_offsets_result scan_facing_offsets(PanelOffset_battle_findTargetablePanelInOffsets_8026450 *target,
                                          BattleObject *objPtr, u32 base, u32 dir);

/* Run the facing-direction offset check for the battle object, using this routine's
 * own offset list (byte_8026761). */
facing_offsets_result check_facing_offsets_8026761(BattleObject *obj, u32 base, u32 dir) {
    return scan_facing_offsets(byte_8026761, obj, base, dir);
}

/* battle_runFacingOffsetCheck_8026668(r5 = battle object, r6 = base, r7 = direction) -> r0, r1; r5 unchanged */
Next battle_runFacingOffsetCheck_8026668(void) {
    facing_offsets_result r = check_facing_offsets_8026761(G(BattleObject, R5), R6, R7);
    R0 = r.found;
    R1 = r.offset;
    RETURN_TO_CALLER();
}

/* ── battle_checkFacingOffsets_table_8026672 ── */
facing_offsets_result scan_facing_offsets(PanelOffset_battle_findTargetablePanelInOffsets_8026450 *target,
                                          BattleObject *objPtr, u32 base, u32 dir);

/* battle_checkFacingOffsets_table_8026672: run battle_checkFacingOffsets for the battle object
 * against the facing-offset table baked into the code at byte_802676E, passing the base and
 * direction straight through. The scan's two results are this function's results. */
facing_offsets_result check_facing_offsets_table(BattleObject *obj, u32 base, u32 direction) {
    return scan_facing_offsets(byte_802676E, obj, base, direction);
}

Next battle_checkFacingOffsets_table_8026672(void) {
    facing_offsets_result res = check_facing_offsets_table(G(BattleObject, R5), R6, R7);
    R0 = res.found;
    R1 = res.offset;
    RETURN_TO_CALLER();
}

/* ── battle_checkFacingPanelAlliance_802667C ── */
PanelCheckResult_battle_validateFacingPanelAlliance_80265FE check_enemy_or_ally_panel(u32 facing_panel,
                                                                                      u32 second_value,
                                                                                      BattleObject *battle_object);
facing_offsets_result scan_facing_offsets(PanelOffset_battle_findTargetablePanelInOffsets_8026450 *target,
                                          BattleObject *objPtr, u32 base, u32 dir);

/* Scan the facing-relative offsets listed at byte_8026781 for a panel, then check the
 * panel found against the battle object's alliance. Returns what the alliance check
 * returns: the panel position and the second check value. */
PanelCheckResult_battle_validateFacingPanelAlliance_80265FE check_facing_panel_alliance(BattleObject *object,
                                                                                        BattleObject *objectAddress,
                                                                                        u32 base, u32 dir) {
    /* the scan hands back the same two words that the alliance check takes */
    facing_offsets_result found;

    found = scan_facing_offsets(byte_8026781, object, base, dir);

    return check_enemy_or_ally_panel(found.found, found.offset, objectAddress);
}

/* battle_checkFacingPanelAlliance_802667C(battle object, base, dir) ->
 * panel position and second value of the alliance check */
Next battle_checkFacingPanelAlliance_802667C(void) {
    PanelCheckResult_battle_validateFacingPanelAlliance_80265FE result =
        check_facing_panel_alliance(G(BattleObject, R5), G(BattleObject, R5), R6, R7);
    R0 = result.facing_panel;
    R1 = result.second_value;
    RETURN_TO_CALLER();
}

/* ── battle_beastJumpCheckFacingTableB_802668A ── */
facing_offsets_result scan_facing_offsets(PanelOffset_battle_findTargetablePanelInOffsets_8026450 *target,
                                          BattleObject *objPtr, u32 base, u32 dir);

/* Run the facing-relative panel check for a Beast Out jump lock-on, using the
 * offset table at byte_802678E (table B), and pass back the scan's results. */
facing_offsets_result check_facing_offsets_table_b(BattleObject *obj, u32 base, u32 direction) {
    return scan_facing_offsets(byte_802678E, obj, base, direction);
}

/* battle_beastJumpCheckFacingTableB_802668A(r5 = object, r6 = base, r7 = direction) -> r0, r1 (r5 unchanged) */
Next battle_beastJumpCheckFacingTableB_802668A(void) {
    facing_offsets_result result = check_facing_offsets_table_b(G(BattleObject, R5), R6, R7);
    R0 = result.found;
    R1 = result.offset;
    RETURN_TO_CALLER();
}

/* ── battle_runFixedFacingOffsetCheck_8026694 ── */
facing_offsets_result scan_facing_offsets(PanelOffset_battle_findTargetablePanelInOffsets_8026450 *target,
                                          BattleObject *objPtr, u32 base, u32 dir);

/* battle_runFixedFacingOffsetCheck_8026694: scan the fixed facing-offset table
 * byte_8026791 for the given battle object, returning the scan's result.
 */
facing_offsets_result run_fixed_facing_offset_check(BattleObject *obj, u32 base, u32 dir) {
    return scan_facing_offsets(byte_8026791, obj, base, dir);
}

Next battle_runFixedFacingOffsetCheck_8026694(void) {
    facing_offsets_result r = run_fixed_facing_offset_check(G(BattleObject, R5), R6, R7);
    R0 = r.found;
    R1 = r.offset;
    RETURN_TO_CALLER();
}

/* ── battle_checkFacingOffsets8026794AndAlliance_802669E ── */
facing_offsets_result scan_facing_offsets(PanelOffset_battle_findTargetablePanelInOffsets_8026450 *target,
                                          BattleObject *objPtr, u32 base, u32 dir);
PanelCheckResult_battle_validateFacingPanelAlliance_80265FE check_enemy_or_ally_panel(u32 facing_panel,
                                                                                      u32 second_value,
                                                                                      BattleObject *battle_object);

/* Scan the table of offsets at byte_8026794, relative to the way the object faces,
 * then check the alliance of the panel that the scan reports.
 * The result is that of the panel check. */
PanelCheckResult_battle_validateFacingPanelAlliance_80265FE check_facing_offsets_and_alliance(BattleObject *object,
                                                                                              u32 base_position,
                                                                                              u32 facing_scale) {
    facing_offsets_result found = scan_facing_offsets(byte_8026794, object, base_position, facing_scale);
    return check_enemy_or_ally_panel(found.found, found.offset, object);
}

/* battle_checkFacingOffsets8026794AndAlliance_802669E(r5 = battle object, r6, r7) -> r0, r1 from the panel check */
Next battle_checkFacingOffsets8026794AndAlliance_802669E(void) {
    PanelCheckResult_battle_validateFacingPanelAlliance_80265FE result =
        check_facing_offsets_and_alliance(G(BattleObject, R5), R6, R7);
    R0 = result.facing_panel;
    R1 = result.second_value;
    RETURN_TO_CALLER();
}

/* ── battle_scanObjectPanelPattern ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelScanResult_battle_scanPanelOffsetPattern scan_panel_offset_pattern(u32 start_x, u32 start_y,
                                                                        ScanPanelOffset *pattern, u32 saved_r6,
                                                                        BattleObject *object);
typedef struct {
    u32 x;
    u32 y;
} call_battle_scanPanelOffsetPattern_result;
/* generated wrapper: battle_scanPanelOffsetPattern calls its typed function scan_panel_offset_pattern directly (C values, no guest registers) */
static inline call_battle_scanPanelOffsetPattern_result call_battle_scanPanelOffsetPattern(u32 start_x, u32 start_y,
                                                                                           u32 pattern,
                                                                                           BattleObject *object,
                                                                                           u32 saved_r6) {
    PanelScanResult_battle_scanPanelOffsetPattern result =
        scan_panel_offset_pattern(start_x, start_y, G(ScanPanelOffset, pattern), saved_r6, object);
    return (call_battle_scanPanelOffsetPattern_result){result.x, result.y};
}

/* battle_scanObjectPanelPattern: 080266AC-080266BA THUMB, bn6f asm03_0.s:398.
 * Forwards the panel coordinates in r6/r7 to battle_scanPanelOffsetPattern with
 * the byte_802679B pattern table. The callee's flags are left as they are.
 * Returns the callee's r0 and r1. */

ScanPanelResult scan_object_panel_pattern(u32 panel_x, u32 panel_y, BattleObject *caller_r5) {
    /* r5 is passed through unchanged; r6/r7 are copied into r0/r1 and also kept in r6/r7. */
    call_battle_scanPanelOffsetPattern_result scan =
        call_battle_scanPanelOffsetPattern(panel_x, panel_y, A_byte_802679B, caller_r5, panel_x);
    ScanPanelResult out = {scan.x, scan.y};
    return out;
}

/* battle_scanObjectPanelPattern(r5, r6, r7) -> r0, r1 (flags from the callee) */
Next battle_scanObjectPanelPattern(void) {
    ScanPanelResult result = scan_object_panel_pattern(R6, R7, G(BattleObject, R5));
    R0 = result.column;
    R1 = result.row;
    RETURN_TO_CALLER();
}

/* ── battle_checkFacingTileMatch ── */
facing_offsets_result scan_facing_offsets(PanelOffset_battle_findTargetablePanelInOffsets_8026450 *target,
                                          BattleObject *objPtr, u32 base, u32 dir);

enum {
    FIRST_PANEL_COLUMN = 1,      /* leftmost column of the battlefield */
    PANEL_COLUMN_SPAN = 5,       /* distance from the leftmost to the rightmost column */
    EDGE_COLUMN_TABLE_OFFSET = 2 /* start of the offset list used on the far edge column */
};

/* battle_checkFacingTileMatch: 080266BA-080266DE THUMB, bn6f asm03_0.s:412.
 * Finds the edge column the object faces (from its alliance and direction flip).
 * If panel_x is that column, the offset table is scanned from its second entry
 * point, else from its start. */
facing_offsets_result checkFacingTileMatch(BattleObject *object, u32 panel_x, u32 panel_y) {
    u32 far_column = (object->Alliance ^ object->DirectionFlip ^ 1) * PANEL_COLUMN_SPAN + FIRST_PANEL_COLUMN;

    u32 table_offset = 0;
    if (far_column == panel_x) {
        table_offset = EDGE_COLUMN_TABLE_OFFSET;
    }

    return scan_facing_offsets(byte_80267A6 + table_offset / sizeof(*byte_80267A6), object, panel_x, panel_y);
}

/* battle_checkFacingTileMatch(r5 = object, r6 = panel x, r7 = panel y) -> r0, r1 */
Next battle_checkFacingTileMatch(void) {
    facing_offsets_result res = checkFacingTileMatch(G(BattleObject, R5), R6, R7);
    R0 = res.found;
    R1 = res.offset;
    RETURN_TO_CALLER();
}

/* ── battle_checkFacingOffsetsDefaultTable_80266DE ── */
facing_offsets_result scan_facing_offsets(PanelOffset_battle_findTargetablePanelInOffsets_8026450 *target,
                                          BattleObject *objPtr, u32 base, u32 dir);

/* Run the facing-offset scan for the object against the fixed default offset table
 * (byte_80267AB), passing the base position and front direction straight through. */
facing_offsets_result check_facing_default_table(BattleObject *obj, u32 base, u32 dir) {
    return scan_facing_offsets(byte_80267AB, obj, base, dir);
}

/* battle_checkFacingOffsetsDefaultTable_80266DE(r5 = object, r6 = base, r7 = direction) -> r0, r1 */
Next battle_checkFacingOffsetsDefaultTable_80266DE(void) {
    facing_offsets_result r = check_facing_default_table(G(BattleObject, R5), R6, R7);
    R0 = r.found;
    R1 = r.offset;
    RETURN_TO_CALLER();
}

/* ── battle_beastJumpCheckFacingOffsets_80266E8 ── */
facing_offsets_result scan_facing_offsets(PanelOffset_battle_findTargetablePanelInOffsets_8026450 *target,
                                          BattleObject *objPtr, u32 base, u32 dir);

/* Run the facing-offset check for the Beast Out jump: scan the fixed offset
 * table at byte_80267AE from the given base, mirrored by the facing direction. */
facing_offsets_result check_beast_jump_facing_offsets(BattleObject *obj, u32 base, u32 direction) {
    return scan_facing_offsets(byte_80267AE, obj, base, direction);
}

/* battle_beastJumpCheckFacingOffsets_80266E8(r5 = battle object, r6 = base, r7 = direction) -> r0, r1 */
Next battle_beastJumpCheckFacingOffsets_80266E8(void) {
    facing_offsets_result r = check_beast_jump_facing_offsets(G(BattleObject, R5), R6, R7);
    R0 = r.found;
    R1 = r.offset;
    RETURN_TO_CALLER();
}

/* ── battle_findJumpLockOnTarget_80266F2 ── */
TargetablePanel find_targetable_panel(u32 origin_column, u32 origin_row,
                                      const PanelOffset_battle_findTargetablePanelInOffsets_8026450 *offset,
                                      BattleObject *unit, u32 limit_column);
PanelCheckResult_battle_validateFacingPanelAlliance_80265FE check_enemy_or_ally_panel(u32 facing_panel,
                                                                                      u32 second_value,
                                                                                      BattleObject *battle_object);

/* Finds the panel a Beast Out jump lock-on targets: searches the offset table from the
 * origin panel for a targetable one, then runs the facing/alliance check on it. */
PanelCheckResult_battle_validateFacingPanelAlliance_80265FE find_jump_lock_on_target(
    BattleObject *unit, u32 origin_column, u32 origin_row,
    const PanelOffset_battle_findTargetablePanelInOffsets_8026450 *offsets) {
    /* The origin column is also the search's column limit. */
    TargetablePanel found = find_targetable_panel(origin_column, origin_row, offsets, unit, origin_column);

    return check_enemy_or_ally_panel(found.column, found.row, unit);
}

/* battle_findJumpLockOnTarget_80266F2(r5, r6, r7) -> r0, r1 */
Next battle_findJumpLockOnTarget_80266F2(void) {
    PanelCheckResult_battle_validateFacingPanelAlliance_80265FE result = find_jump_lock_on_target(
        G(BattleObject, R5), R6, R7, G(PanelOffset_battle_findTargetablePanelInOffsets_8026450, A_byte_802679B));
    R0 = result.facing_panel;
    R1 = result.second_value;
    RETURN_TO_CALLER();
}

/* ── battle_beastJumpLockOnFacingCheck_8026704 ── */
facing_offsets_result scan_facing_offsets(PanelOffset_battle_findTargetablePanelInOffsets_8026450 *target,
                                          BattleObject *objPtr, u32 base, u32 dir);

/* Runs the facing-offset target check for a Beast Out jump lock-on, using the
 * lock-on offset table, and hands back the scan's result. */
facing_offsets_result beast_jump_lockon_facing_check(BattleObject *obj, u32 base, u32 front_direction) {
    return scan_facing_offsets(byte_80267B9, obj, base, front_direction);
}

Next battle_beastJumpLockOnFacingCheck_8026704(void) {
    facing_offsets_result res = beast_jump_lockon_facing_check(G(BattleObject, R5), R6, R7);
    R0 = res.found;
    R1 = res.offset;
    RETURN_TO_CALLER();
}

/* ── battle_beastJumpCheckFacingAndValidate_802670E ── */
facing_offsets_result scan_facing_offsets(PanelOffset_battle_findTargetablePanelInOffsets_8026450 *target,
                                          BattleObject *objPtr, u32 base, u32 dir);
PanelCheckResult_battle_validateFacingPanelAlliance_80265FE check_enemy_or_ally_panel(u32 facing_panel,
                                                                                      u32 second_value,
                                                                                      BattleObject *battle_object);

/* Run the facing-relative offset check over the offset table at byte_8026791 for the battle object,
 * then validate that the panel it finds is on the right side for that same object. */
PanelCheckResult_battle_validateFacingPanelAlliance_80265FE check_facing_offsets_and_apply_sub_802670E(
    BattleObject *object, BattleObject *object_address, u32 base_position, u32 front_direction) {
    facing_offsets_result result;

    result = scan_facing_offsets(byte_8026791, object, base_position, front_direction);

    return check_enemy_or_ally_panel(result.found, result.offset, object_address);
}

Next battle_beastJumpCheckFacingAndValidate_802670E(void) {
    PanelCheckResult_battle_validateFacingPanelAlliance_80265FE result =
        check_facing_offsets_and_apply_sub_802670E(G(BattleObject, R5), G(BattleObject, R5), R6, R7);
    R0 = result.facing_panel;
    R1 = result.second_value;
    RETURN_TO_CALLER();
}

/* ── battle_runFacingTileCheck ── */
facing_offsets_result scan_facing_offsets(PanelOffset_battle_findTargetablePanelInOffsets_8026450 *target,
                                          BattleObject *objPtr, u32 base, u32 dir);

/* battle_runFacingTileCheck: 0802671C-08026726 THUMB, bn6f asm03_0.s:494.
 * Runs the facing-offset scan for the battle object with the hardcoded offset
 * table at byte_80267CC, from the given base position and facing direction. */
facing_offsets_result run_facing_tile_check(BattleObject *obj, u32 base, u32 dir) {
    return scan_facing_offsets(byte_80267CC, obj, base, dir);
}

/* battle_runFacingTileCheck(r5 = object, r6 = base, r7 = direction) -> r0, r1 */
Next battle_runFacingTileCheck(void) {
    facing_offsets_result r = run_facing_tile_check(G(BattleObject, R5), R6, R7);
    R0 = r.found;
    R1 = r.offset;
    RETURN_TO_CALLER();
}

/* ── battle_checkAnyAdjacentTile ── */
facing_offsets_result scan_facing_offsets(PanelOffset_battle_findTargetablePanelInOffsets_8026450 *target,
                                          BattleObject *objPtr, u32 base, u32 dir);

/* Run the facing-relative offset check over the eight tiles that surround the
 * origin tile. byte_80267D5 is a 0x7F-terminated list of signed offset pairs:
 * every neighbour, including the diagonals.
 * The object, origin and direction are handed through unchanged, and the
 * result is the one the scan gives back. */
facing_offsets_result check_any_adjacent_tile(BattleObject *obj, u32 origin, u32 direction) {
    return scan_facing_offsets(byte_80267D5, obj, origin, direction);
}

/* Adapter: passes the check parameters through and returns the scan's results. */
Next battle_checkAnyAdjacentTile(void) {
    facing_offsets_result result = check_any_adjacent_tile(G(BattleObject, R5), R6, R7);
    R0 = result.found;
    R1 = result.offset;
    RETURN_TO_CALLER();
}
