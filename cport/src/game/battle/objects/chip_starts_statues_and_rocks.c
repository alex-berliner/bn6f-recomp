/*
 * battle/objects/chip_starts_statues_and_rocks.c
 * Time-freeze starts of Anubis, Meteors, RockCube, BugFix, and one that drains the other hand.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t4_0x33_80E40EC ── */
void object_timefreeze_begin(BattleObject *obj);
u32 run_dim_screen_phase(BattleObject *object, u32 phase_arg_a, u32 phase_arg_b);
u32 end_time_freeze(BattleObject *obj);

/* Time-freeze attack object update: run the handler for the object's current state
 * (begin the time freeze, perform the attack, end the time freeze).
 * Returns the object address as the handler leaves it; starting the freeze keeps it. */
static u32 update_time_freeze_object_t4_0x33_80E40EC(BattleObject *object, u32 object_address, u32 phase_arg_a,
                                                     u32 phase_arg_b) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE: /* state begin time freeze */
        object_timefreeze_begin(object);
        break;
    case CUR_STATE_UPDATE:
        object_address = run_dim_screen_phase(object, phase_arg_a, phase_arg_b);
        break;
    case CUR_STATE_DESTROY:
        object_address = end_time_freeze(object);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
    return object_address;
}

/* t4_0x33_80E40EC(r5 = battle object) */
Next t4_0x33_80E40EC(void) {
    R5 = update_time_freeze_object_t4_0x33_80E40EC(G(BattleObject, R5), R5, R2, R3);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchTimeFreezePhase_80E410C ── */
/* the handlers of off_80E4120 (typed functions, called directly) */
void update_dim_screen(BattleObject *obj);
void chip_name_dispatch(BattleObject *obj);
FrontPanelWaitResult_object_frontPanelWaitPhase frontPanelWaitStep(BattleObject *object, BattleObject *object_addr,
                                                                   u32 phase_arg_a, u32 phase_arg_b, u32 caller_saved_a,
                                                                   u32 caller_saved_b);
u32 undim_battle_object(BattleObject *object);
/* Selectors of off_80E4120 (a byte offset; the ROM words, in order: 0x0800b94d, 0x0800b9b1, 0x080e4131, 0x0800bc89). */
enum {
    RUN_OBJECT_DIM_SCREEN_80E410C = 0,
    RUN_OBJECT_DRAW_CHIP_NAME_80E410C = 4,
    RUN_OBJECT_FRONT_PANEL_WAIT_PHASE = 8,
    RUN_OBJECT_UNDIM_SCREEN_80E410C = 12,
};

/* Run the current phase of the screen-dim sequence: dim the screen, draw the
 * chip name, wait on the front panel, then undim. CurAction is the byte offset
 * of the phase's entry in the handler table. */
u32 run_dim_screen_phase(BattleObject *object, u32 phase_arg_a, u32 phase_arg_b) {
    u32 action = object->CurAction;

    switch (action) {
    case RUN_OBJECT_DIM_SCREEN_80E410C:
        update_dim_screen(object);
        return (uintptr_t)object;
    case RUN_OBJECT_DRAW_CHIP_NAME_80E410C:
        chip_name_dispatch(object);
        return (uintptr_t)object;
    case RUN_OBJECT_FRONT_PANEL_WAIT_PHASE:
        frontPanelWaitStep(object, object, phase_arg_a, phase_arg_b, 0, 0);
        return (uintptr_t)object;
    case RUN_OBJECT_UNDIM_SCREEN_80E410C:
        return undim_battle_object(object);
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b5d0) */
        return (uintptr_t)object;
    }
}

/* battleObject_dispatchTimeFreezePhase_80E410C(battle object in R5); results are whatever the phase handler leaves */
Next battleObject_dispatchTimeFreezePhase_80E410C(void) {
    R5 = run_dim_screen_phase(G(BattleObject, R5), R2, R3);
    RETURN_TO_CALLER();
}

/* ── object_frontPanelWaitPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_object_frontPanelWaitPhase(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

u32 spawn_field_object_55(u32 panelX, u32 panelY, u32 spawnY, u32 spawnZ, u32 spawnParams, BattleObject *spawner,
                          u32 damage);
/* generated wrapper: spawnFieldBattleObject55 calls its typed function spawn_field_object_55 directly (C values, no guest registers) */
static inline void call_spawnFieldBattleObject55(u32 panelX, u32 panelY, u32 spawnY, u32 spawnZ, u32 spawnParams,
                                                 BattleObject *spawner, u32 damage) {
    spawn_field_object_55(panelX, panelY, spawnY, spawnZ, spawnParams, spawner, damage);
}

/* Front-panel wait phase: on the first call, spawn the front-panel effect and
 * start a 0x78-frame countdown. Each call, count the timer down; when it runs
 * out, switch the object to action 0x0C and clear its phase.
 *
 * The spawn call can change the caller's saved values, so they are passed in
 * and returned unchanged for the adapter to write back. */

FrontPanelWaitResult_object_frontPanelWaitPhase frontPanelWaitStep(BattleObject *object, BattleObject *object_addr,
                                                                   u32 phase_arg_a, u32 phase_arg_b, u32 caller_saved_a,
                                                                   u32 caller_saved_b) {
    /* First call: spawn the effect and start the countdown. */
    if (object->PhaseInitialized == 0) {
        u32 direction_multiplier = call_object_getFrontDirection_object_frontPanelWaitPhase(object_addr);
        u32 panel_x = object->PanelX;
        u32 panel_y = object->PanelY;
        u32 params = object->Params;
        u32 damage_disabler = object->DamageAndStaminaDamageCounterDisabler;

        call_spawnFieldBattleObject55(direction_multiplier + panel_x, panel_y, phase_arg_a, phase_arg_b, params,
                                      object_addr, damage_disabler);

        object->Timer = BATTLE_OBJECT_TIMER_TWO_SECOND_WAIT;        /* wait 120 frames */
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED; /* mark initialised */
    }

    /* Every call: count the wait down. */
    u32 timer_before = object->Timer;
    u32 remaining = timer_before - 1;
    object->Timer = remaining;

    if ((s32)remaining > 0) {
        return (FrontPanelWaitResult_object_frontPanelWaitPhase){caller_saved_a, caller_saved_b};
    }

    /* Countdown finished: hand over to action 0x0C and clear the phase. */
    object->CurAction = CUR_ACTION_WAIT_TIMER;
    object->CurPhaseAndPhaseInitialized = 0;
    return (FrontPanelWaitResult_object_frontPanelWaitPhase){caller_saved_a, caller_saved_b};
}

/* object_frontPanelWaitPhase(r2, r3, r4, r5 = object, r6) */
Next object_frontPanelWaitPhase(void) {
    FrontPanelWaitResult_object_frontPanelWaitPhase result =
        frontPanelWaitStep(G(BattleObject, R5), G(BattleObject, R5), R2, R3, R4, R6);
    R4 = result.caller_saved_a; /* restore: the spawn call clobbers r4 */
    R6 = result.caller_saved_b; /* restore: the spawn call clobbers r6 */
    RETURN_TO_CALLER();
}

/* ── battle_spawnType4Object33FromParent_80E4164 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    CHILD_OBJECT_TYPE4_INDEX_battle_spawnType4Object33FromParent_80E4164 =
        0x33 /* which type 4 object is spawned for the parent */
};

/* Spawn type 4 object 0x33 at (panelX, panelY) as a child of `parent`. The child
 * copies the parent's alliance and facing, and takes the given damage word and
 * chip ID. Returns the child, or NULL if none could be spawned. */
BattleObject *spawn_child_object_33(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                    BattleObject *parent, u32 damage, u32 chipId) {
    BattleObject *child = spawn_type4(CHILD_OBJECT_TYPE4_INDEX_battle_spawnType4Object33FromParent_80E4164, panelY,
                                      element, spawnZ, spawnParams)
                              .object;

    if (child != NULL) {
        child->PanelX = panelX;
        child->PanelY = panelY;
        child->Element = element;
        child->RelatedObject1Ptr = parent;

        child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;

        child->DamageAndStaminaDamageCounterDisabler = damage;
        child->ChipIDAndZ16Save = chipId;
    }
    return child;
}

/* battle_spawnType4Object33FromParent_80E4164(r0 = panel X, r1 = panel Y, r2 = element, r3, r4, r5 = parent object,
 *             r6 = damage, r7 = chip ID) -> r0 = object or 0, r3 = element, r5 = parent object */
Next battle_spawnType4Object33FromParent_80E4164(void) {
    u32 element = R2;
    BattleObject *parent = G(BattleObject, R5);
    BattleObject *child = spawn_child_object_33(R0, R1, element, R3, R4, parent, R6, R7);
    R0 = (u32)(uintptr_t)child;
    R3 = element;
    R5 = (u32)(uintptr_t)parent;
    RETURN_TO_CALLER();
}

/* ── t4_0x34_80E4188 ── */
void object_timefreeze_begin(BattleObject *obj);
u32 dispatch_time_freeze_action(BattleObject *obj);
u32 end_time_freeze(BattleObject *obj);

/* Per-frame update of a time-freeze battle object: run the handler for its
 * current state (begin the time freeze, act, end the time freeze).
 * Returns the object value the handler leaves behind; beginning the time
 * freeze keeps the one passed in. */
static u32 update_timefreeze_object_t4_0x34_80E4188(BattleObject *obj, u32 object_value) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        object_timefreeze_begin(obj);
        break;
    case CUR_STATE_UPDATE:
        return dispatch_time_freeze_action(obj);
    case CUR_STATE_DESTROY:
        return end_time_freeze(obj);
    default: /* not a state of this object */
        break;
    }
    return object_value;
}

/* t4_0x34_80E4188(r5 = battle object) -> r5 as the state handler leaves it */
Next t4_0x34_80E4188(void) {
    R5 = update_timefreeze_object_t4_0x34_80E4188(G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchTimeFreezeAction_80E41A8 ── */
/* the handlers of off_80E41BC (typed functions, called directly) */
void update_dim_screen(BattleObject *obj);
void chip_name_dispatch(BattleObject *obj);
void run_current_phase_battle_dispatchObjectPhase_80E41CC(u32 spawn_passthrough_first, BattleObject *object,
                                                          u32 spawn_passthrough_second);
u32 undim_battle_object(BattleObject *object);
/* Selectors of off_80E41BC (a byte offset; the ROM words, in order: 0x0800b94d, 0x0800b9b1, 0x080e41cd, 0x0800bc89). */
enum {
    RUN_OBJECT_DIM_SCREEN_80E41A8 = 0,
    RUN_OBJECT_DRAW_CHIP_NAME_80E41A8 = 4,
    RUN_BATTLE_DISPATCH_OBJECT_PHASE_80E41CC = 8,
    RUN_OBJECT_UNDIM_SCREEN_80E41A8 = 12,
};

/* Looks up the handler for the object's current action and runs it.
 * The table is indexed by the raw action byte, not by action * 4, as in the original. */
u32 dispatch_time_freeze_action(BattleObject *obj) {
    u8 action = obj->CurAction;
    switch (action) {
    case RUN_OBJECT_DIM_SCREEN_80E41A8:
        update_dim_screen(obj);
        return (uintptr_t)obj;
    case RUN_OBJECT_DRAW_CHIP_NAME_80E41A8:
        chip_name_dispatch(obj);
        return (uintptr_t)obj;
    case RUN_BATTLE_DISPATCH_OBJECT_PHASE_80E41CC:
        run_current_phase_battle_dispatchObjectPhase_80E41CC(0, obj, 0);
        return (uintptr_t)obj;
    case RUN_OBJECT_UNDIM_SCREEN_80E41A8:
        return undim_battle_object(obj);
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x4903b500) */
        return (uintptr_t)obj;
    }
}

/* battleObject_dispatchTimeFreezeAction_80E41A8 (0x080E41A8):
 * R5 = battle object. The handler's results and flags are left as the handler set them. */
Next battleObject_dispatchTimeFreezeAction_80E41A8(void) {
    u32 caller_lr = LR; /* the original saves the return address on entry and pops it on exit */
    R5 = dispatch_time_freeze_action(G(BattleObject, R5));
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchObjectPhase_80E41CC ── */
void scan_targets_and_begin_charge(BattleObject *battleObj);
TimerStep timer_step_sub_80E4220(u32 entry_r4, BattleObject *object, u32 entry_r6);
void update_dim_screen(BattleObject *obj);
Wait90Result object_phase_wait90(BattleObject *object);

/* CurPhase values: byte offsets into the original's handler table. */
enum { PHASE_SCAN_AND_BEGIN_CHARGE = 0, PHASE_TIMED_SPAWN = 4, PHASE_DIM_SCREEN = 8, PHASE_WAIT = 12 };

/* Run the current phase of this object's action: scan for targets and begin charging,
 * spawn from the byte list on a timer, dim the screen, then wait 90 frames.
 * The two passthrough values are only handed on to the timed spawn step. */
void run_current_phase_battle_dispatchObjectPhase_80E41CC(u32 spawn_passthrough_first, BattleObject *object,
                                                          u32 spawn_passthrough_second) {
    switch (object->CurPhase) {
    case PHASE_SCAN_AND_BEGIN_CHARGE:
        scan_targets_and_begin_charge(object);
        break;
    case PHASE_TIMED_SPAWN:
        timer_step_sub_80E4220(spawn_passthrough_first, object, spawn_passthrough_second);
        break;
    case PHASE_DIM_SCREEN:
        update_dim_screen(object);
        break;
    case PHASE_WAIT:
        object_phase_wait90(object);
        break;
    default:
        break; /* past the handler table: never happens */
    }
}

/* battle_dispatchObjectPhase_80E41CC(r5 = battle object) */
Next battle_dispatchObjectPhase_80E41CC(void) {
    run_current_phase_battle_dispatchObjectPhase_80E41CC(R4, G(BattleObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── ai_scanTargetsAndBeginChargePhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ColumnScanResult_battle_scanForwardColumnTargets scan_forward_column_targets(u8 *list, u32 alliance, u32 flip,
                                                                             BattleObject *object);
/* generated wrapper: battle_scanForwardColumnTargets calls its typed function scan_forward_column_targets directly (C values, no guest registers) */
static inline u32 call_battle_scanForwardColumnTargets(u8 *list, u32 alliance, u32 flip, BattleObject *object) {
    return scan_forward_column_targets(list, alliance, flip, object).count;
}

enum {
    CHARGE_TIMER2_FRAMES = 30 /* second timer of the charge phase */
};

/* ai_scanTargetsAndBeginChargePhase (080E41F0): scan the forward column for targets. If a target is
 * found, start the charge phase (timers set, phase 4). If not, set the current action to 0xC and reset
 * the phase. */
void scan_targets_and_begin_charge(BattleObject *battleObj) {
    u32 scanResult = call_battle_scanForwardColumnTargets(&battleObj->ExtraByte60, battleObj->Alliance,
                                                          battleObj->DirectionFlip, battleObj);

    battleObj->ExtraWord74 = scanResult;

    if (scanResult == 0) {
        /* Nothing in the column: switch the action and reset the phase. */
        battleObj->CurAction = CUR_ACTION_WAIT_TIMER;
        battleObj->CurPhaseAndPhaseInitialized = 0;
        return;
    }

    /* Target found: start the charge phase with its timers. */
    battleObj->Timer = BATTLE_OBJECT_TIMER_BRIEF_WAIT;
    battleObj->Timer2 = CHARGE_TIMER2_FRAMES;
    battleObj->ExtraWord78 = 0;
    battleObj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
}

/* ai_scanTargetsAndBeginChargePhase: entry point for the current battle object. */
Next ai_scanTargetsAndBeginChargePhase(void) {
    scan_targets_and_begin_charge(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnFromByteListEvery10Ticks_80E4220 ── */
/* battleObject_spawnFromByteListEvery10Ticks_80E4220: frame timer for a battle object that spawns from a looping byte list.
 * Counts Timer down. On expiry it reloads Timer and counts Timer2 down.
 * When Timer2 runs out, the object moves to its action phase. Otherwise it takes the
 * next byte of the list in ExtraVars and spawns a flagged type 0x56 object from it. */

void spawn_flagged_type86(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, BattleObject *arg5, u32 arg6);

enum {
    SPAWN_INTERVAL_FRAMES = 10,
    ENTRY_LOW_MASK = 7,  /* low 3 bits of a list byte */
    ENTRY_HIGH_SHIFT = 4 /* upper 4 bits of a list byte */
};

TimerStep timer_step_sub_80E4220(u32 passthrough_first, BattleObject *object, u32 passthrough_second) {
    /* Both passthrough values are handed back unchanged on every path. */
    TimerStep out = {passthrough_first, passthrough_second};

    if (--object->Timer != 0) {
        return out;
    }

    /* Frame timer expired: reload it and count the second timer down. */
    object->Timer = SPAWN_INTERVAL_FRAMES;
    u32 spawns_left = object->Timer2 - 1;
    object->Timer2 = spawns_left;

    if ((s32)spawns_left < 0) {
        object->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_ACTION;
        return out;
    }

    /* Advance the list position, wrapping to 0 at the list length.
     * The byte spawned is the one at the old position. */
    u32 position = object->ExtraWord78;
    u32 next_position = position + 1;
    u32 length = object->ExtraWord74;
    if ((s32)next_position >= (s32)length) {
        next_position = 0;
    }
    object->ExtraWord78 = next_position;

    u32 entry = object->ExtraVars[position];
    u32 entry_high = entry >> ENTRY_HIGH_SHIFT;
    u32 entry_low = entry & ENTRY_LOW_MASK;
    u32 element = object->Element;
    u32 z = object->Z16Save;
    u32 damage_plus_z = object->DamageAndStaminaDamageCounterDisabler + z;

    spawn_flagged_type86(entry_low, entry_high, element, z, 1, object, damage_plus_z);
    return out;
}

Next battleObject_spawnFromByteListEvery10Ticks_80E4220(void) {
    TimerStep step = timer_step_sub_80E4220(R4, G(BattleObject, R5), R6);
    R4 = step.r4;
    R6 = step.r6;
    RETURN_TO_CALLER();
}

/* ── battle_objectPhaseWait90 ── */
enum { WAIT90_FRAMES = 0x5A, WAIT90_NEXT_ACTION = 0xC };

/* Battle object phase: wait while the timer counts down from 90, then switch
 * to the next action and reset the phase state. */
Wait90Result object_phase_wait90(BattleObject *object) {
    Wait90Result result;

    if (object->PhaseInitialized == 0) {
        object->Timer = WAIT90_FRAMES;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    result.oldTimer = object->Timer;
    result.newTimer = result.oldTimer - 1;
    object->Timer = result.newTimer;

    if ((s32)result.newTimer < 0) {
        object->CurAction = WAIT90_NEXT_ACTION;
        object->CurPhaseAndPhaseInitialized = 0;
        result.newTimer = 0;
    }
    return result;
}

Next battle_objectPhaseWait90(void) {
    Wait90Result result = object_phase_wait90(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnType4Id34_80E4288 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

#define SPAWN_OBJECT_ID 0x34

/* Spawn type-4 object 0x34 at the given panel, owned by `parent` and facing the same way, carrying the
 * attack's element, damage word and chip ID. Returns the new object, or NULL if none could be spawned. */
BattleObject *spawn_attack_object(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                  BattleObject *parent, u32 damage, u32 chipId) {
    /* The spawn position arguments receive the panel Y and the element, as in the original. */
    BattleObject *object = spawn_type4(SPAWN_OBJECT_ID, panelY, element, spawnZ, spawnParams).object;

    if (object != NULL) {
        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->RelatedObject1Ptr = parent;
        object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->ChipIDAndZ16Save = chipId;
    }
    return object;
}

/* battleObject_spawnType4Id34_80E4288(r0 = panel X, r1 = panel Y, r2 = element, r5 = parent object,
 *             r6 = damage, r7 = chip ID) -> r0 = new object (0 if none) */
Next battleObject_spawnType4Id34_80E4288(void) {
    u32 element = R2;
    u32 parent = R5;
    R0 = (u32)(uintptr_t)spawn_attack_object(R0, R1, element, R3, R4, G(BattleObject, parent), R6, R7);
    R3 = element;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battle_scanForwardColumnTargets ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_scanForwardColumnTargets(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

OtherAlliancePanels count_column_panels_of_other_alliance(u32 panel_x, u32 alliance);
/* generated wrapper: battle_countAdjacentPanelsOfOtherAlliance_800D5F0 calls its typed function count_column_panels_of_other_alliance directly (C values, no guest registers) */
static inline u32 call_battle_countAdjacentPanelsOfOtherAlliance_800D5F0(u32 panel_x, u32 alliance) {
    return count_column_panels_of_other_alliance(panel_x, alliance).count;
}

typedef struct {
    PanelData *panel;
    u32 unk_r2, unk_r3;
} call_object_getPanelDataOffset_result_battle_scanForwardColumnTargets;
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
/* generated wrapper: object_getPanelDataOffset calls its typed function panel_data_lookup directly (C values, no guest registers) */
static inline call_object_getPanelDataOffset_result_battle_scanForwardColumnTargets
call_object_getPanelDataOffset_battle_scanForwardColumnTargets(u32 column, u32 row) {
    PanelDataLookup result = panel_data_lookup(column, row);
    return (call_object_getPanelDataOffset_result_battle_scanForwardColumnTargets){
        G(PanelData, ((u32)(uintptr_t)result.panelData)), (A__object_getPanelDataOffset + 1), result.checkedIndex};
}

#define BOARD_FIRST_COLUMN 1
#define BOARD_LAST_COLUMN  6
#define BOARD_COLUMN_SPAN  (BOARD_LAST_COLUMN - BOARD_FIRST_COLUMN)
#define BOARD_FIRST_ROW    1
#define BOARD_LAST_ROW     3

static bool column_is_on_board(u32 column) {
    return column - BOARD_FIRST_COLUMN <= BOARD_COLUMN_SPAN;
}

/* Scan the board column by column, starting at the far edge and moving against the
 * user's front direction, for panels that do not belong to `alliance`.
 * The first column where the panel count is nonzero starts a run of target columns.
 * Each target panel is appended to `list` as a byte, (row << 4) | column.
 * The run ends at a column with no such panels, or at the edge of the board. */
ColumnScanResult_battle_scanForwardColumnTargets scan_forward_column_targets(u8 *list, u32 alliance, u32 flip,
                                                                             BattleObject *object) {
    ColumnScanResult_battle_scanForwardColumnTargets result;
    u32 step = 0 - call_object_getFrontDirection_battle_scanForwardColumnTargets(object);
    /* the last column if (alliance ^ flip) is 0, the first column if it is 1 */
    u32 column = (alliance ^ flip) * -BOARD_COLUMN_SPAN + BOARD_LAST_COLUMN;

    result.count = 0;

    /* find the first column that has panels of the other alliance */
    while (call_battle_countAdjacentPanelsOfOtherAlliance_800D5F0(column, alliance) == 0) {
        column += step;
        if (!column_is_on_board(column)) {
            result.leftover = step;
            return result;
        }
    }

    /* collect targets from that column onwards */
    for (;;) {
        u32 found_in_column = 0;
        s32 row;

        for (row = BOARD_FIRST_ROW; row <= BOARD_LAST_ROW; row++) {
            PanelData *panel = call_object_getPanelDataOffset_battle_scanForwardColumnTargets(column, row).panel;

            if (panel->Alliance != alliance) {
                list[result.count] = column | (row << 4);
                result.count++;
                found_in_column++;
            }
        }

        if (found_in_column == 0) {
            result.leftover = alliance;
            return result;
        }

        column += step;
        if (!column_is_on_board(column)) {
            result.leftover = step;
            return result;
        }
    }
}

/* battle_scanForwardColumnTargets(r0 = list, r1 = alliance, r2 = flip, r5 = object)
 *   -> r0 = target count */
Next battle_scanForwardColumnTargets(void) {
    ColumnScanResult_battle_scanForwardColumnTargets result =
        scan_forward_column_targets(G(u8, R0), R1, R2, G(BattleObject, R5));
    R0 = result.count;
    RETURN_TO_CALLER();
}

/* ── t4_0x35_80E4344 ── */
/* the handlers of off_80E4358 (typed functions, called directly) */
void object_init_with_param_table(BattleObject *object);
void tick_battle_object_sub_80E43A8(BattleObject *obj);
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* Selectors of off_80E4358 (a byte offset; the ROM words, in order: 0x080e4365, 0x080e43a9, 0x08003459). */
/* Main routine of type-4 object 0x35: run the handler for its current state.
 * CurState is a byte offset into the table of word pointers:
 *   0 = object_initWithParamTable, 4 = battle_tickRepeatingPanelHighlight_80E43A8 (update), 8 = object_freeMemory */
static void run_t4_0x35_state(BattleObject *obj) {
    u32 state = obj->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        object_init_with_param_table(obj);
        break;
    case CUR_STATE_UPDATE:
        tick_battle_object_sub_80E43A8(obj);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(obj);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x6b68b500) */
        break;
    }
}

/* t4_0x35_80E4344(the battle object); results are those of the state handler */
Next t4_0x35_80E4344(void) {
    run_t4_0x35_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_initWithParamTable ── */
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
void tick_battle_object_sub_80E43A8(BattleObject *obj);
/* Start a repeating panel highlight: take the panel from the coordinates and the timing from the table entry that
 * Param1 selects. Without a valid panel the object is freed. */
void object_init_with_param_table(BattleObject *object) {
    object->PanelX = object->XCoord;
    object->PanelY = object->YCoord;
    if (check_current_panel(object).resultX == 0) {
        release_battle_object_memory(object);
        return;
    }

    const PanelHighlightTiming *timing = &panel_highlight_timings[object->Param1];
    object->ExtraWord60 = (uintptr_t)timing;
    object->ExtraWord64 = object->Param2; /* shape of the highlighted region */
    object->Timer = timing->StartDelay;
    object->Param2 = timing->SecondParam;
    object->Param3 = timing->ThirdParam;
    object->Param4 = timing->FourthParam;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    tick_battle_object_sub_80E43A8(object);
}

/* object_initWithParamTable(r5 = battle object) */
Next object_initWithParamTable(void) {
    object_init_with_param_table(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_tickRepeatingPanelHighlight_80E43A8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_time_stop_flag(void);
typedef struct {
    u32 result;
    u32 value;
} call_battle_isTimeStop_result_sub_80E43A8;
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline call_battle_isTimeStop_result_sub_80E43A8 call_battle_isTimeStop_sub_80E43A8(void) {
    u32 result = battle_time_stop_flag();
    return (call_battle_isTimeStop_result_sub_80E43A8){result, 4};
}

BattleOverResult check_battle_over(void);
typedef struct {
    u32 result;
    u32 lastByte;
} call_battle_isBattleOver_result_sub_80E43A8;
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline call_battle_isBattleOver_result_sub_80E43A8 call_battle_isBattleOver_sub_80E43A8(void) {
    BattleOverResult result = check_battle_over();
    return (call_battle_isBattleOver_result_sub_80E43A8){result.result, result.lastByte};
}

HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);
/* generated wrapper: object_highlightPanelRegion calls its typed function highlight_panel_region directly (C values, no guest registers) */
static inline void call_object_highlightPanelRegion(u32 panelX, u32 panelY, u32 shape, u32 flipArgs) {
    highlight_panel_region(panelX, panelY, shape, flipArgs);
}

/* Per-tick update of a repeating panel highlight object. The object is set to
 * destroy when its life timer runs out, or at once if time is not stopped and
 * battle_isBattleOver answers nonzero. Its panel shape is highlighted while the
 * highlight countdown runs, and each time the phase countdown ends, both
 * countdowns are reloaded from the phase data. */
void tick_battle_object_sub_80E43A8(BattleObject *obj) {
    bool destroy_now = false;

    if (call_battle_isTimeStop_sub_80E43A8().result == 0) {
        destroy_now = call_battle_isBattleOver_sub_80E43A8().result != 0;
    }

    /* The life timer only ticks when the object is not being destroyed already. */
    if (destroy_now || --obj->Timer == 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }

    /* Param3: highlight countdown. */
    if (obj->Param3 != 0) {
        obj->Param3--;
        call_object_highlightPanelRegion(obj->PanelX, obj->PanelY, obj->ExtraWord64, obj->Alliance);
    }

    /* Param2: phase countdown. Param4 is taken off each new phase length and then doubles. */
    if (--obj->Param2 == 0) {
        Rec_tick_battle_object_extra *extra = obj->PanelHighlightParams;
        obj->Param3 = extra->unk_02;
        obj->Param2 = extra->unk_01 - obj->Param4;
        obj->Param4 <<= 1;
    }
}

Next battle_tickRepeatingPanelHighlight_80E43A8(void) {
    tick_battle_object_sub_80E43A8(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnTypeAndCopyAlliance_80E43F6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: object_spawnType4 calls its typed function spawn_type4 directly (C values, no guest registers) */
static inline call_object_spawnType4_result_sub_80E43F6 call_object_spawnType4_sub_80E43F6(u32 r0, u32 r1, u32 r2,
                                                                                           u32 r3, u32 r4) {
    SpawnedBattleObject spawn = spawn_type4(r0, r1, r2, r3, r4);
    return (call_object_spawnType4_result_sub_80E43F6){spawn.list_head_or_slot_map, spawn.neighbor_or_slot_mask,
                                                       spawn.z_or_pool_end, spawn.object};
}

/* Type-4 object spawned by this routine */
#define SPAWNED_OBJECT_ID_sub_80E43F6 0x35

/* Spawn type-4 object 0x35 and put it on the parent's side of the battle.
 * Returns what the spawn left, with the parent's alliance as the second value
 * once the new object has copied it. */
call_object_spawnType4_result_sub_80E43F6 spawn_object_for_parent(BattleObject *parent, u32 spawn_arg1, u32 spawn_arg2,
                                                                  u32 spawn_arg3, u32 spawn_arg4) {
    call_object_spawnType4_result_sub_80E43F6 spawn = call_object_spawnType4_sub_80E43F6(
        SPAWNED_OBJECT_ID_sub_80E43F6, spawn_arg1, spawn_arg2, spawn_arg3, spawn_arg4);
    BattleObject *child = spawn.object;

    if (child == NULL) { /* no free object slot */
        return spawn;
    }

    u32 alliance = parent->Alliance;
    child->Alliance = alliance;
    spawn.second = alliance;
    return spawn;
}

/* battleObject_spawnTypeAndCopyAlliance_80E43F6(spawn arguments, parent object) */
Next battleObject_spawnTypeAndCopyAlliance_80E43F6(void) {
    u32 parent_addr = R5;
    call_object_spawnType4_result_sub_80E43F6 spawn =
        spawn_object_for_parent(G(BattleObject, parent_addr), R1, R2, R3, R4);
    R1 = spawn.second, R2 = spawn.third, R3 = spawn.fourth;
    R5 = parent_addr;    /* the spawn overwrote the parent address: restore it */
    SET_FLAGS_ADD(0, 0); /* carry and overflow end up clear */
    RETURN_TO_CALLER();
}

/* ── t4_0x36_80E440C ── */
/*
 * t4_0x36_80E440C: Runs one step of a time freeze for the battle object, picking the handler from its current
 * state: begin the freeze, run a middle handler, or end the freeze.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E440C-080E442C THUMB, bn6f asm31.s:103868). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is t4_0x36_80E440C_typed) */
static Next L_t4_0x36_80E440C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_080E440C:;
    /* 080E440C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E440E: ldr r1, off_80E441C // =off_80E4420 */
    r1 = A_off_80E4420;
    /* 080E4410: ldrb r0, [r5,#oBattleObject_CurState] */
    r0 = LD8(r5 + oBattleObject_CurState);
    /* 080E4412: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080E4414: mov lr, pc */
    lr = 0x80E4418;
    /* 080E4416: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r5 = R5;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x80E4418, 0)) {
            RET_MISMATCH(0x80E4418);
        }
    }
    /* 080E4418: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 t4_0x36_80E440C_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
                                 u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_t4_0x36_80E440C);
    LR = return_address;
    return R0;
}

/*
 * t4_0x36_80E440C(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next t4_0x36_80E440C(void) {
    R0 = t4_0x36_80E440C_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── battleObject_dispatchFreezeActionStep_80E442C ── */
/*
 * battleObject_dispatchFreezeActionStep_80E442C: Proposed name: battleObject_dispatchFreezeActionStep_80E442C.
 * Runs one step of a battle object's freeze action by indexing a handler table with its CurAction byte. The
 * handlers are dim the screen, draw the chip name, run the freeze wait phase (battleObject_dispatchPhase_80E4450), or undim the
 * screen.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E442C-080E4450 THUMB, bn6f asm31.s:103888). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_dispatchFreezeActionStep_80E442C_typed) */
static Next L_battleObject_dispatchFreezeActionStep_80E442C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_080E442C:;
    /* 080E442C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E442E: ldr r1, off_80E443C // =off_80E4440 */
    r1 = A_off_80E4440;
    /* 080E4430: ldrb r0, [r5,#oBattleObject_CurAction] */
    r0 = LD8(r5 + oBattleObject_CurAction);
    /* 080E4432: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080E4434: mov lr, pc */
    lr = 0x80E4438;
    /* 080E4436: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r5 = R5;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x80E4438, 0)) {
            RET_MISMATCH(0x80E4438);
        }
    }
    /* 080E4438: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 battleObject_dispatchFreezeActionStep_80E442C_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8,
                                                               u32 a9, u32 a11, u32 a12, u32 flag_nz, u32 flag_c,
                                                               u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_battleObject_dispatchFreezeActionStep_80E442C);
    LR = return_address;
    return R0;
}

/*
 * battleObject_dispatchFreezeActionStep_80E442C(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8,
 * r9 = a9, r11 = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results
 * its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the
 * lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battleObject_dispatchFreezeActionStep_80E442C(void) {
    R0 = battleObject_dispatchFreezeActionStep_80E442C_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c,
                                                             cpu.v);
    return DONE;
}

/* ── battleObject_dispatchPhase_80E4450 ── */
/*
 * battleObject_dispatchPhase_80E4450: Proposed name: battleObject_dispatchFreezeWaitPhase_80E4450. Runs the current phase of a battle
 * object's freeze wait, choosing the handler from its phase value.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E4450-080E4470 THUMB, bn6f asm31.s:103909). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E4450_typed) */
static Next L_battleObject_dispatchPhase_80E4450(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_080E4450:;
    /* 080E4450: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E4452: ldr r1, off_80E4460 // =off_80E4464 */
    r1 = A_off_80E4464;
    /* 080E4454: ldrb r0, [r5,#oBattleObject_CurPhase] */
    r0 = LD8(r5 + oBattleObject_CurPhase);
    /* 080E4456: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080E4458: mov lr, pc */
    lr = 0x80E445C;
    /* 080E445A: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r5 = R5;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x80E445C, 0)) {
            RET_MISMATCH(0x80E445C);
        }
    }
    /* 080E445C: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 sub_80E4450_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
                             u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_battleObject_dispatchPhase_80E4450);
    LR = return_address;
    return R0;
}

/*
 * battleObject_dispatchPhase_80E4450(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battleObject_dispatchPhase_80E4450(void) {
    R0 = sub_80E4450_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── sub_80E4470 ── */
/*
 * sub_80E4470: Proposed name: battle_initGaugeGfxAndWaitForHand_80E4470. Queues two GFX uploads for the gauge,
 * then either starts a short timer or idles, depending on whether the opposing side has hand data ready.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E4470-080E44BC THUMB, bn6f asm31.s:103929). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E4470_typed) */
static Next L_sub_80E4470(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, lr = LR, nz = cpu.nz;
L_080E4470:;
    /* 080E4470: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E4472: ldr r3, off_80E449C // =off_80E44A4 */
    r3 = A_off_80E44A4;
    /* 080E4474: ldmia r3!, {r0-r2} */
    {
        u32 a = r3;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        r2 = LD32(a + 8);
        r3 = a + 12;
    }
    /* 080E4476: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R5) LR = (u32)0x80E447A | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x80E447A);
        SYNC_CHECK(0x80E447A, R5);
        lr = LR;
        RET_ASSERT(0x80E447A);
    }
    /* 080E447A: ldr r3, off_80E44A0 // =off_80E44B0 */
    r3 = A_off_80E44B0;
    /* 080E447C: ldmia r3!, {r0-r2} */
    {
        u32 a = r3;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        r2 = LD32(a + 8);
        r3 = a + 12;
    }
    /* 080E447E: bl QueueEightWordAlignedGFXTransfer // (queued_src: *const (), mut_queued_dest: *mut (), queued_size: u32) -> () */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R5) LR = (u32)0x80E4482 | 1u;
        CALL_LEAF(QueueEightWordAlignedGFXTransfer, 0x80E4482);
        SYNC_CHECK(0x80E4482, R5);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80E4482);
    }
    /* 080E4482: bl battle_getMaxOpposingHandEntryCount */
    {
        SYNC_SNAP(R5) LR = (u32)0x80E4486 | 1u;
        CALL_LEAF(battle_getMaxOpposingHandEntryCount, 0x80E4486);
        SYNC_CHECK(0x80E4486, R5);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80E4486);
    }
    /* 080E4486: str r0, [r5,#oBattleObject_ExtraVars] */
    ST32(r5 + oBattleObject_ExtraVars, r0);
    /* 080E4488: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080E4496;
    }
    /* 080E448A: beq loc_80E4496 */
    /* 080E448C: mov r0, #1 */
    r0 = 1;
    /* 080E448E: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E4490: mov r0, #4 */
    r0 = 4;
    nz = r0;
    /* 080E4492: strh r0, [r5,#oBattleObject_CurPhaseAndPhaseInitialized] */
    ST16(r5 + oBattleObject_CurPhaseAndPhaseInitialized, r0);
    /* 080E4494: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
L_080E4496:;
    /* 080E4496: mov r0, #8 */
    r0 = 8;
    nz = r0;
    /* 080E4498: strh r0, [r5,#oBattleObject_CurPhaseAndPhaseInitialized] */
    ST16(r5 + oBattleObject_CurPhaseAndPhaseInitialized, r0);
    /* 080E449A: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80E4470_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_sub_80E4470);
    LR = return_address;
    return R0;
}

/*
 * sub_80E4470(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the
 * guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_80E4470(void) {
    R0 = sub_80E4470_typed(R5);
    return DONE;
}

/* ── battle_updateTimeredWaitAndPoll ── */
/*
 * battle_updateTimeredWaitAndPoll: Battle-object update step: counts down a timer, polls battle_spawnDimmingOnMatchingPanels_80E459C on each
 * expiry while decrementing a repeat counter, then advances the object to phase 8.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E44BC-080E44E0 THUMB, bn6f asm31.s:103970). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_updateTimeredWaitAndPoll_typed) */
static Next L_battle_updateTimeredWaitAndPoll(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080E44BC:;
    /* 080E44BC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E44BE: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080E44C0: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080E44C2: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E44C4: bne locret_80E44DE */
    if (COND_NE) {
        goto L_080E44DE;
    }
    /* 080E44C6: mov r0, #0xa */
    r0 = 0xA;
    /* 080E44C8: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E44CA: bl battle_spawnDimmingOnMatchingPanels_80E459C */
    {
        SYNC_SNAP(R5) LR = (u32)0x80E44CE | 1u;
        CALL_LEAF(battle_spawnDimmingOnMatchingPanels_80E459C, 0x80E44CE);
        SYNC_CHECK(0x80E44CE, R5);
        r0 = R0;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E44CE);
    }
    /* 080E44CE: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080E44DA;
    }
    /* 080E44D0: beq loc_80E44DA */
    /* 080E44D2: ldr r0, [r5,#oBattleObject_ExtraVars] */
    r0 = LD32(r5 + oBattleObject_ExtraVars);
    /* 080E44D4: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080E44D6: str r0, [r5,#oBattleObject_ExtraVars] */
    ST32(r5 + oBattleObject_ExtraVars, r0);
    /* 080E44D8: bne locret_80E44DE */
    if (COND_NE) {
        goto L_080E44DE;
    }
L_080E44DA:;
    /* 080E44DA: mov r0, #8 */
    r0 = 8;
    nz = r0;
    /* 080E44DC: strh r0, [r5,#oBattleObject_CurPhaseAndPhaseInitialized] */
    ST16(r5 + oBattleObject_CurPhaseAndPhaseInitialized, r0);
L_080E44DE:;
    /* 080E44DE: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_updateTimeredWaitAndPoll_typed(u32 object_pointer) {
    R5 = object_pointer;
    u32 return_address = LR;
    run(L_battle_updateTimeredWaitAndPoll);
    LR = return_address;
    return R0;
}

/*
 * battle_updateTimeredWaitAndPoll(r5 = object_pointer) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_updateTimeredWaitAndPoll(void) {
    R0 = battle_updateTimeredWaitAndPoll_typed(R5);
    return DONE;
}

/* ── battle_runDigiBeastHpGaugePhase_80E44E0 ── */
/*
 * battle_runDigiBeastHpGaugePhase_80E44E0: Proposed name: battle_runDigiBeastHpGaugeTimer_80E44E0. Counts down a timer while the digi-beast
 * HP gauge is shown, then closes it and moves the object to its next action.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E44E0-080E4510 THUMB, bn6f asm31.s:103995). Contract: inputs r5 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5
 * r6 r7 r10 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E44E0_typed) */
static Next L_battle_runDigiBeastHpGaugePhase_80E44E0(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080E44E0:;
    /* 080E44E0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E44E2: ldrb r0, [r5,#oBattleObject_PhaseInitialized] */
    r0 = LD8(r5 + oBattleObject_PhaseInitialized);
    /* 080E44E4: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080E44F0;
    }
    /* 080E44E6: bne loc_80E44F0 */
    /* 080E44E8: mov r0, #0x5a */
    r0 = 0x5A;
    /* 080E44EA: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E44EC: mov r0, #4 */
    r0 = 4;
    /* 080E44EE: strb r0, [r5,#oBattleObject_PhaseInitialized] */
    ST8(r5 + oBattleObject_PhaseInitialized, r0);
L_080E44F0:;
    /* 080E44F0: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080E44F2: cmp r0, #0x14 */
    nz = SUBS(r0, 0x14);
    /* 080E44F4: blt loc_80E44FA */
    if (COND_LT) {
        goto L_080E44FA;
    }
    /* 080E44F6: bl battle_drawDigiBeastHpGauge */
    {
        SYNC_SNAP(R5) LR = (u32)0x80E44FA | 1u;
        CALL_LEAF(battle_drawDigiBeastHpGauge, 0x80E44FA);
        SYNC_CHECK(0x80E44FA, R5);
        lr = LR;
        RET_ASSERT(0x80E44FA);
    }
L_080E44FA:;
    /* 080E44FA: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080E44FC: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080E44FE: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E4500: bge locret_80E450E */
    if (COND_GE) {
        goto L_080E450E;
    }
    /* 080E4502: bl battle_drainOpponentCounterIfFlag40_80E45F8 */
    {
        SYNC_SNAP(R5) LR = (u32)0x80E4506 | 1u;
        CALL_LEAF(battle_drainOpponentCounterIfFlag40_80E45F8, 0x80E4506);
        SYNC_CHECK(0x80E4506, R5);
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E4506);
    }
    /* 080E4506: mov r0, #0xc */
    r0 = 0xC;
    /* 080E4508: strb r0, [r5,#oBattleObject_CurAction] */
    ST8(r5 + oBattleObject_CurAction, r0);
    /* 080E450A: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 080E450C: strh r0, [r5,#oBattleObject_CurPhaseAndPhaseInitialized] */
    ST16(r5 + oBattleObject_CurPhaseAndPhaseInitialized, r0);
L_080E450E:;
    /* 080E450E: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80E44E0_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_runDigiBeastHpGaugePhase_80E44E0);
    LR = return_address;
    return R0;
}

/*
 * battle_runDigiBeastHpGaugePhase_80E44E0(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r10 lr) stay in
 * the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next battle_runDigiBeastHpGaugePhase_80E44E0(void) {
    R0 = sub_80E44E0_typed(R5);
    return DONE;
}

/* ── battleObject_spawnType4Id36_80E4510 ── */
/*
 * battleObject_spawnType4Id36_80E4510: Proposed name: battleObject_spawnType36WithParams_80E4510. Spawns a type 0x36 battle object and
 * copies caller-supplied bytes, words and a link pointer into its fields.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E4510-080E4532 THUMB, bn6f asm31.s:104026). Contract: inputs r0 r1 r2 r3 r4 r5 r6 r7 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E4510_typed) */
static Next L_battleObject_spawnType4Id36_80E4510(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080E4510: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E4512: push {r0-r2,r5} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, r2);
        ST32(a + 12, r5);
    }
    /* 080E4514: mov r0, #0x36 */
    r0 = 0x36;
    /* 080E4516: bl object_spawnType4 */
    {
        R0 = r0;
        SYNC_SNAP(R6, R7) LR = (u32)0x80E451A | 1u;
        CALL_LEAF(object_spawnType4, 0x80E451A);
        SYNC_CHECK(0x80E451A, R6, R7);
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80E451A);
    }
    /* 080E451A: mov r0, r5 */
    r0 = r5;
    nz = r0;
    /* 080E451C: pop {r1-r3,r5} */
    {
        u32 a = SP;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r5 = LD32(a + 12);
        SP = a + 16;
    }
    /* 080E451E: beq locret_80E4530 */
    if (COND_EQ) {
        goto L_080E4530;
    }
    /* 080E4520: strb r1, [r0,#0x12] */
    ST8(r0 + 0x12, r1);
    /* 080E4522: strb r2, [r0,#0x13] */
    ST8(r0 + 0x13, r2);
    /* 080E4524: strb r3, [r0,#0xe] */
    ST8(r0 + 0xE, r3);
    /* 080E4526: str r5, [r0,#0x4c] */
    ST32(r0 + 0x4C, r5);
    /* 080E4528: ldrb r1, [r5,#0x16] */
    r1 = LD8(r5 + 0x16);
    /* 080E452A: strb r1, [r0,#0x16] */
    ST8(r0 + 0x16, r1);
    /* 080E452C: str r6, [r0,#0x2c] */
    ST32(r0 + 0x2C, r6);
    /* 080E452E: str r7, [r0,#0x30] */
    ST32(r0 + 0x30, r7);
L_080E4530:;
    /* 080E4530: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r2, r3, r4, r5, r6, r7, and LR is kept as GUEST_CALL keeps it
 */
static void sub_80E4510_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    u32 return_address = LR;
    run(L_battleObject_spawnType4Id36_80E4510);
    LR = return_address;
}

/*
 * battleObject_spawnType4Id36_80E4510(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7) -> nothing. The lifted
 * body has set cpu.ret, so the adapter returns DONE.
 */
Next battleObject_spawnType4Id36_80E4510(void) {
    sub_80E4510_typed(R0, R1, R2, R3, R4, R5, R6, R7);
    return DONE;
}

/* ── battle_getMaxOpposingHandEntryCount ── */
/*
 * battle_getMaxOpposingHandEntryCount: Returns the largest hand-entry count among the four battle actors of the
 * opposite alliance, used to decide whether to wait for the enemy's hand/custom-screen data.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E4532-080E4566 THUMB, bn6f asm31.s:104051). Contract: inputs r5 r10 lr; outputs c v r0 r1 r2 r3 r4 r6 r7
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_getMaxOpposingHandEntryCount_typed) */
static Next L_battle_getMaxOpposingHandEntryCount(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        r10 = R10;                                                                                                     \
        lr = LR;                                                                                                       \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r10 = R10, lr = LR, c = cpu.c, v = cpu.v;
    /* 080E4532: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 080E4534: mov r7, r10 */
    r7 = r10;
    /* 080E4536: ldr r7, [r7,#oToolkit_BattleStatePtr] */
    r7 = LD32(r7 + oToolkit_BattleStatePtr);
    /* 080E4538: ldrb r0, [r5,#oBattleObject_Alliance] */
    r0 = LD8(r5 + oBattleObject_Alliance);
    /* 080E453A: mov r1, #1 */
    r1 = 1;
    /* 080E453C: eor r0, r1 */
    r0 = r0 ^ r1;
    /* 080E453E: mov r1, #0x10 */
    r1 = 0x10;
    /* 080E4540: mul r0, r1 */
    r0 = r0 * r1;
    /* 080E4542: add r7, #oBattleState_AliveBattleActors */
    r7 = r7 + oBattleState_AliveBattleActors;
    /* 080E4544: add r7, r7, r0 */
    r7 = r7 + r0;
    /* 080E4546: mov r6, #0 */
    r6 = 0;
    /* 080E4548: mov r4, #0 */
    r4 = 0;
L_080E454A:;
    /* 080E454A: ldr r0, [r7] */
    r0 = LD32(r7);
    /* 080E454C: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080E455A;
    }
    /* 080E454E: beq loc_80E455A */
    /* 080E4550: bl battle_countHandEntryData */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R6, R7, R10) LR = (u32)0x80E4554 | 1u;
        CALL_LEAF(battle_countHandEntryData, 0x80E4554);
        SYNC_CHECK(0x80E4554, R4, R5, R6, R7, R10);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80E4554);
    }
    /* 080E4554: cmp r0, r4 */
    if ((s32)r0 < (s32)r4) {
        goto L_080E455A;
    }
    /* 080E4556: blt loc_80E455A */
    /* 080E4558: mov r4, r0 */
    r4 = r0;
L_080E455A:;
    /* 080E455A: add r7, #4 */
    r7 = r7 + 4;
    /* 080E455C: add r6, #1 */
    r6 = r6 + 1;
    /* 080E455E: cmp r6, #4 */
    if ((s32)r6 < (s32)4) {
        goto L_080E454A;
    }
    /* 080E4560: blt loc_80E454A */
    /* 080E4562: mov r0, r4 */
    r0 = ADDS(r4, 0);
    /* 080E4564: pop {r4,r6,r7,pc} */
    {
        u32 a = SP;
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
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_getMaxOpposingHandEntryCount_typed(u32 battle_object) {
    R5 = battle_object;
    u32 return_address = LR;
    run(L_battle_getMaxOpposingHandEntryCount);
    LR = return_address;
    return R0;
}

/*
 * battle_getMaxOpposingHandEntryCount(r5 = battle_object) -> r0. The other results its contract lists (c v r1
 * r2 r3 r4 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_getMaxOpposingHandEntryCount(void) {
    R0 = battle_getMaxOpposingHandEntryCount_typed(R5);
    return DONE;
}

/* ── battle_countHandEntryData ── */
/*
 * battle_countHandEntryData: Returns a count derived from a battle hand slot: for a mode-2 selection it scans
 * halfwords in the hand entry until the 0xFFFF terminator, otherwise returns a cached byte from the object.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E4566-080E459C THUMB, bn6f asm31.s:104087). Contract: inputs r0 lr; outputs r0 r1 r2 r3 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_countHandEntryData_typed) */
static Next L_battle_countHandEntryData(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, lr = LR;
    /* 080E4566: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E4568: ldr r1, [r0,#0x58] */
    r1 = LD32(r0 + 0x58);
    /* 080E456A: tst r1, r1 */
    if ((r1 & r1) == 0) {
        goto L_080E4598;
    }
    /* 080E456C: beq loc_80E4598 */
    /* 080E456E: ldrb r2, [r1] */
    r2 = LD8(r1);
    /* 080E4570: cmp r2, #2 */
    if (r2 != 2) {
        goto L_080E4594;
    }
    /* 080E4572: bne loc_80E4594 */
    /* 080E4574: ldrb r0, [r0,#0x16] */
    r0 = LD8(r0 + 0x16);
    /* 080E4576: bl getBattleHandAddr_8010018 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3) LR = (u32)0x80E457A | 1u;
        CALL_LEAF(getBattleHandAddr_8010018, 0x80E457A);
        SYNC_CHECK(0x80E457A, R2, R3);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80E457A);
    }
    /* 080E457A: ldrb r1, [r0] */
    r1 = LD8(r0);
    /* 080E457C: add r1, r1, r1 */
    r1 = r1 + r1;
    /* 080E457E: add r1, #2 */
    r1 = r1 + 2;
    /* 080E4580: add r1, r1, r0 */
    r1 = r1 + r0;
    /* 080E4582: mov r0, #0 */
    r0 = 0;
    /* 080E4584: ldr r2, dword_80E4630 // =0xffff */
    r2 = 0xFFFF;
L_080E4586:;
    /* 080E4586: ldrh r3, [r1] */
    r3 = LD16(r1);
    /* 080E4588: cmp r3, r2 */
    if (r3 == r2) {
        goto L_080E4592;
    }
    /* 080E458A: beq locret_80E4592 */
    /* 080E458C: add r0, #1 */
    r0 = r0 + 1;
    /* 080E458E: add r1, #2 */
    r1 = r1 + 2;
    /* 080E4590: b loc_80E4586 */
    goto L_080E4586;
L_080E4592:;
    /* 080E4592: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
L_080E4594:;
    /* 080E4594: ldrb r0, [r0,#0x1a] */
    r0 = LD8(r0 + 0x1A);
    /* 080E4596: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
L_080E4598:;
    /* 080E4598: mov r0, #0 */
    r0 = 0;
    /* 080E459A: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_countHandEntryData_typed(u32 battle_object) {
    R0 = battle_object;
    u32 return_address = LR;
    run(L_battle_countHandEntryData);
    LR = return_address;
    return R0;
}

/*
 * battle_countHandEntryData(r0 = battle_object) -> r0. The other results its contract lists (r1 r2 r3 lr) stay
 * in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_countHandEntryData(void) {
    R0 = battle_countHandEntryData_typed(R0);
    return DONE;
}

/* ── battle_spawnDimmingOnMatchingPanels_80E459C ── */
/*
 * battle_spawnDimmingOnMatchingPanels_80E459C: Proposed name: battle_spawnDimmingOnMatchingPanels_80E459C.
 * Loops over a 6 by 3 panel grid, tests each panel with object_checkPanelParameters against the mask pair
 * chosen by the object's alliance, spawns a dimming collision region at each match, and returns the number of
 * spawned regions.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E459C-080E45F8 THUMB, bn6f asm31.s:104123). Contract: inputs r5 lr; outputs c v r0 r1 r2 r3 r4 r5 r6 r7
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_spawnDimmingOnMatchingPanels_80E459C_typed) */
static Next L_battle_spawnDimmingOnMatchingPanels_80E459C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c,
        v = cpu.v;
    /* 080E459C: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 080E459E: ldrb r1, [r5,#oBattleObject_Alliance] */
    r1 = LD8(r5 + oBattleObject_Alliance);
    /* 080E45A0: lsl r1, r1, #3 */
    r1 = (r1 << 3);
    /* 080E45A2: ldr r7, off_80E45E0 // =byte_80E45E8 */
    r7 = A_byte_80E45E8;
    /* 080E45A4: add r7, r7, r1 */
    r7 = r7 + r1;
    /* 080E45A6: ldr r2, [r7] */
    r2 = LD32(r7);
    /* 080E45A8: ldr r3, [r7,#4] */
    r3 = LD32(r7 + 4);
    /* 080E45AA: mov r4, #0 */
    r4 = 0;
    /* 080E45AC: mov r0, #6 */
    r0 = 6;
L_080E45AE:;
    /* 080E45AE: mov r1, #3 */
    r1 = 3;
L_080E45B0:;
    /* 080E45B0: push {r0-r4} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, r2);
        ST32(a + 12, r3);
        ST32(a + 16, r4);
    }
    /* 080E45B2: bl object_checkPanelParameters */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x80E45B6 | 1u;
        CALL_LEAF(object_checkPanelParameters, 0x80E45B6);
        SYNC_CHECK(0x80E45B6, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80E45B6);
    }
    /* 080E45B6: tst r0, r0 */
    nz = r0 & r0;
    /* 080E45B8: pop {r0-r4} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        r2 = LD32(a + 8);
        r3 = LD32(a + 12);
        r4 = LD32(a + 16);
        SP = a + 20;
    }
    /* 080E45BA: beq loc_80E45D4 */
    if (COND_EQ) {
        goto L_080E45D4;
    }
    /* 080E45BC: push {r0-r4} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, r2);
        ST32(a + 12, r3);
        ST32(a + 16, r4);
    }
    /* 080E45BE: ldrb r2, [r5,#oBattleObject_Element] */
    r2 = LD8(r5 + oBattleObject_Element);
    /* 080E45C0: ldr r4, dword_80E45E4 // =0x1a050601 */
    r4 = 0x1A050601;
    /* 080E45C2: ldr r6, [r5,#oBattleObject_DamageAndStaminaDamageCounterDisabler] */
    r6 = LD32(r5 + oBattleObject_DamageAndStaminaDamageCounterDisabler);
    /* 080E45C4: ldrh r3, [r5,#oBattleObject_Z16Save] */
    r3 = LD16(r5 + oBattleObject_Z16Save);
    /* 080E45C6: add r6, r6, r3 */
    r6 = r6 + r3;
    /* 080E45C8: mov r3, #0 */
    r3 = 0;
    /* 080E45CA: mov r7, #3 */
    r7 = 3;
    /* 080E45CC: bl object_spawnDimmingCollisionRegion */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R5) LR = (u32)0x80E45D0 | 1u;
        CALL_LEAF(object_spawnDimmingCollisionRegion, 0x80E45D0);
        SYNC_CHECK(0x80E45D0, R5);
        lr = LR;
        RET_ASSERT(0x80E45D0);
    }
    /* 080E45D0: pop {r0-r4} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        r2 = LD32(a + 8);
        r3 = LD32(a + 12);
        r4 = LD32(a + 16);
        SP = a + 20;
    }
    /* 080E45D2: add r4, #1 */
    r4 = r4 + 1;
L_080E45D4:;
    /* 080E45D4: sub r1, #1 */
    {
        u32 a = r1, b = 1;
        r1 = a - b;
        if (a != b) {
            goto L_080E45B0;
        }
    }
    /* 080E45D6: bne loc_80E45B0 */
    /* 080E45D8: sub r0, #1 */
    {
        u32 a = r0, b = 1;
        r0 = a - b;
        if (a != b) {
            goto L_080E45AE;
        }
    }
    /* 080E45DA: bne loc_80E45AE */
    /* 080E45DC: mov r0, r4 */
    r0 = ADDS(r4, 0);
    /* 080E45DE: pop {r4,r6,r7,pc} */
    {
        u32 a = SP;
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
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_spawnDimmingOnMatchingPanels_80E459C_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_spawnDimmingOnMatchingPanels_80E459C);
    LR = return_address;
    return R0;
}

/*
 * battle_spawnDimmingOnMatchingPanels_80E459C(r5 = a5) -> r0. The other results its contract lists (c v r1 r2
 * r3 r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_spawnDimmingOnMatchingPanels_80E459C(void) {
    R0 = battle_spawnDimmingOnMatchingPanels_80E459C_typed(R5);
    return DONE;
}

/* ── battle_drainOpponentCounterIfFlag40_80E45F8 ── */
/*
 * battle_drainOpponentCounterIfFlag40_80E45F8: Proposed name: battle_drainOpponentCounterIfFlag40_80E45F8. If
 * battle flag 0x40 is set, it flips the object's alliance to the opposing side and subtracts a fixed amount
 * (0x4000, scaled by the callee) from that side's counter, clamping at zero.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E45F8-080E4612 THUMB, bn6f asm31.s:104172). Contract: inputs r5 r10 lr; outputs c v r1 r2 r4 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_drainOpponentCounterIfFlag40_80E45F8_typed) */
static Next L_battle_drainOpponentCounterIfFlag40_80E45F8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
    /* 080E45F8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E45FA: bl battle_testFlag0x40_800A8F8 */
    {
        SYNC_SNAP(R5) LR = (u32)0x80E45FE | 1u;
        CALL_LEAF(battle_testFlag0x40_800A8F8, 0x80E45FE);
        SYNC_CHECK(0x80E45FE, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80E45FE);
    }
    /* 080E45FE: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080E4610;
    }
    /* 080E4600: beq locret_80E4610 */
    /* 080E4602: ldrb r0, [r5,#oBattleObject_Alliance] */
    r0 = LD8(r5 + oBattleObject_Alliance);
    /* 080E4604: mov r1, #1 */
    r1 = 1;
    /* 080E4606: eor r0, r1 */
    r0 = r0 ^ r1;
    /* 080E4608: mov r1, #0x80 */
    r1 = 0x80;
    /* 080E460A: lsl r1, r1, #7 */
    r1 = (r1 << 7);
    /* 080E460C: bl battle_subCappedCounter */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5) LR = (u32)0x80E4610 | 1u;
        CALL_LEAF(battle_subCappedCounter, 0x80E4610);
        SYNC_CHECK(0x80E4610, R5);
        lr = LR;
        RET_ASSERT(0x80E4610);
    }
L_080E4610:;
    /* 080E4610: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void battle_drainOpponentCounterIfFlag40_80E45F8_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_drainOpponentCounterIfFlag40_80E45F8);
    LR = return_address;
}

/*
 * battle_drainOpponentCounterIfFlag40_80E45F8(r5 = a5) -> nothing. The other results its contract lists (c v r1
 * r2 r4 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_drainOpponentCounterIfFlag40_80E45F8(void) {
    battle_drainOpponentCounterIfFlag40_80E45F8_typed(R5);
    return DONE;
}

/* ── battle_drawDigiBeastHpGauge ── */
/*
 * battle_drawDigiBeastHpGauge: Each tick, while the parent's HP-gauge display phase is active, draw the
 * controlled digi-beast's HP gauge over its owner so the viewer sees the partner's HP at a glance.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E4612-080E4634 THUMB, bn6f asm31.s:104191). Contract: inputs r5 r10 lr; outputs r1 r2 r3 r4 r5 r6 r7 r10
 * lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_drawDigiBeastHpGauge_typed) */
static Next L_battle_drawDigiBeastHpGauge(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
    /* 080E4612: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E4614: bl battle_testFlag0x40_800A8F8 */
    {
        SYNC_SNAP(R5) LR = (u32)0x80E4618 | 1u;
        CALL_LEAF(battle_testFlag0x40_800A8F8, 0x80E4618);
        SYNC_CHECK(0x80E4618, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80E4618);
    }
    /* 080E4618: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080E462E;
    }
    /* 080E461A: beq locret_80E462E */
    /* 080E461C: ldrb r0, [r5,#oBattleObject_Alliance] */
    r0 = LD8(r5 + oBattleObject_Alliance);
    /* 080E461E: bl battle_networkInvert */
    {
        R0 = r0;
        SYNC_SNAP(R5) LR = (u32)0x80E4622 | 1u;
        CALL_LEAF(battle_networkInvert, 0x80E4622);
        SYNC_CHECK(0x80E4622, R5);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80E4622);
    }
    /* 080E4622: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080E462E;
    }
    /* 080E4624: beq locret_80E462E */
    /* 080E4626: mov r0, #0x78 */
    r0 = 0x78;
    /* 080E4628: mov r1, #0xc */
    r1 = 0xC;
    /* 080E462A: bl sprite_queueHpGaugeEntry */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5) LR = (u32)0x80E462E | 1u;
        CALL_LEAF(sprite_queueHpGaugeEntry, 0x80E462E);
        SYNC_CHECK(0x80E462E, R5);
        lr = LR;
        RET_ASSERT(0x80E462E);
    }
L_080E462E:;
    /* 080E462E: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * and LR is kept as GUEST_CALL keeps it
 */
static void battle_drawDigiBeastHpGauge_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_drawDigiBeastHpGauge);
    LR = return_address;
}

/*
 * battle_drawDigiBeastHpGauge(r5 = a5) -> nothing. The other results its contract lists (r1 r2 r3 r4 r5 r6 r7
 * r10 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next battle_drawDigiBeastHpGauge(void) {
    battle_drawDigiBeastHpGauge_typed(R5);
    return DONE;
}

/* ── t4_0x37_80E4634 ── */
/* t4_0x37_80E4634: object time-freeze state dispatcher (080E4634-080E4654 THUMB).
 * Runs one step of a time freeze for the battle object: begin the freeze, run
 * the dim-screen / chip name sequence, or end the freeze. */

void object_timefreeze_begin(BattleObject *obj);
u32 run_dim_screen_action_sub_80E4654(BattleObject *object, u32 object_address, u32 spawn_z);
u32 end_time_freeze(BattleObject *obj);

/* Runs the handler for the object's CurState and returns the object address
 * that the handler leaves behind. spawn_z is only used by the dim-screen step. */
static u32 dispatch_time_freeze_state_t4_0x37_80E4634(BattleObject *obj, u32 object_address, u32 spawn_z) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE: /* time freeze state begin */
        object_timefreeze_begin(obj);
        break;
    case CUR_STATE_UPDATE:
        return run_dim_screen_action_sub_80E4654(obj, object_address, spawn_z);
    case CUR_STATE_DESTROY:
        return end_time_freeze(obj);
    default:
        break; /* past the end of the handler table: out of domain */
    }
    return object_address;
}

/* t4_0x37_80E4634(r5 = object, r3 = spawn Z for the dim-screen step) -> r5 */
Next t4_0x37_80E4634(void) {
    R5 = dispatch_time_freeze_state_t4_0x37_80E4634(G(BattleObject, R5), R5, R3);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchDimChipNameSpawnUndim_80E4654 ── */
void update_dim_screen(BattleObject *obj);
void chip_name_dispatch(BattleObject *obj);
void tick_panel_object(BattleObject *obj, u32 spawn_z);
u32 undim_battle_object(BattleObject *object);

/* Steps of the screen-dim sequence; CurAction holds the step as a byte offset. */
enum {
    STEP_DIM_SCREEN_battle_dispatchDimChipNameSpawnUndim_80E4654 = 0,
    STEP_DRAW_CHIP_NAME_battle_dispatchDimChipNameSpawnUndim_80E4654 = 4,
    STEP_SPAWN_PANEL_OBJECT = 8,
    STEP_UNDIM_SCREEN_battle_dispatchDimChipNameSpawnUndim_80E4654 = 0xC
};

/* Run the object's current step: dim the screen, draw the chip name, spawn the panel object
 * ahead and wait, then undim the screen. Returns the object's address, as handed back by the
 * undim step on that step. */
u32 run_dim_screen_action_sub_80E4654(BattleObject *object, u32 object_address, u32 spawn_z) {
    switch (object->CurAction) {
    case STEP_DIM_SCREEN_battle_dispatchDimChipNameSpawnUndim_80E4654:
        update_dim_screen(object);
        break;
    case STEP_DRAW_CHIP_NAME_battle_dispatchDimChipNameSpawnUndim_80E4654:
        chip_name_dispatch(object);
        break;
    case STEP_SPAWN_PANEL_OBJECT:
        tick_panel_object(object, spawn_z);
        break;
    case STEP_UNDIM_SCREEN_battle_dispatchDimChipNameSpawnUndim_80E4654:
        object_address = undim_battle_object(object);
        break;
    default: /* past the end of the step table: never happens */
        break;
    }
    return object_address;
}

/* battle_dispatchDimChipNameSpawnUndim_80E4654(r5 = battle object, r3 = spawn height for the panel object step) */
Next battle_dispatchDimChipNameSpawnUndim_80E4654(void) {
    R5 = run_dim_screen_action_sub_80E4654(G(BattleObject, R5), R5, R3);
    RETURN_TO_CALLER();
}

/* ── battle_spawnPanelObjectAheadAndWait_80E4678 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80E4678(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

FieldPanelSpawnResult spawn_field_panel_object(u32 panelX, u32 panelY, u32 alliance, u32 spawnZ, u32 spawnParams,
                                               u32 damage);
/* generated wrapper: battle_spawnFieldPanelObject calls its typed function spawn_field_panel_object directly (C values, no guest registers) */
static inline u32 call_battle_spawnFieldPanelObject(u32 panelX, u32 panelY, u32 alliance, u32 spawnZ, u32 spawnParams,
                                                    u32 damage) {
    return spawn_field_panel_object(panelX, panelY, alliance, spawnZ, spawnParams, damage).r2;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80E4678(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    PANEL_SPAWN_SOUND = 0x112,
    /* Action the object switches to once the countdown is over. */
    ACTION_AFTER_COUNTDOWN = 0x0C
};

/* Panel-spawn object tick: on its first tick, spawn the field-panel effect one panel
 * ahead and start a 60-frame countdown. Every tick, count down, and end the action
 * when it runs out. */
void tick_panel_object(BattleObject *obj, u32 spawn_z) {
    s32 remaining;

    if (obj->PhaseInitialized == 0) {
        u32 front = call_object_getFrontDirection_sub_80E4678(obj);
        u32 panel_x = obj->PanelX;
        u32 panel_y = obj->PanelY;
        u32 alliance = obj->Alliance;
        u32 params = obj->Params;
        u32 damage = obj->DamageAndStaminaDamageCounterDisabler;
        u32 sound_param =
            call_battle_spawnFieldPanelObject(front + panel_x, panel_y, alliance, spawn_z, params, damage);

        call_PlaySoundEffect_sub_80E4678(PANEL_SPAWN_SOUND, sound_param);
        obj->Timer = BATTLE_OBJECT_TIMER_ONE_SECOND_WAIT;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Count down. The action ends when the timer is no longer positive. */
    remaining = obj->Timer - 1;
    obj->Timer = remaining;
    if (remaining <= 0) {
        obj->CurAction = ACTION_AFTER_COUNTDOWN;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battle_spawnPanelObjectAheadAndWait_80E4678: the panel-spawn object's per-tick handler. */
Next battle_spawnPanelObjectAheadAndWait_80E4678(void) {
    tick_panel_object(G(BattleObject, R5), R3);
    RETURN_TO_CALLER();
}

/* ── battle_spawnType4_0x37Object_80E46B6 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    PANEL_OBJECT_TYPE4_INDEX_battle_spawnType4_0x37Object_80E46B6 =
        0x37 /* which type-4 battle object this spawner creates */
};

/* Spawns type-4 battle object 0x37. If the spawn succeeds, the object is placed
 * on the panel (panelX, panelY) with the given element, linked to the related object,
 * and given that object's alliance and facing, plus the damage and chip ID words.
 * Returns the spawned object, or NULL if the spawn failed. */
BattleObject *spawn_panel_object_sub_80E46B6(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                             BattleObject *related, u32 damage, u32 chipId) {
    BattleObject *object =
        spawn_type4(PANEL_OBJECT_TYPE4_INDEX_battle_spawnType4_0x37Object_80E46B6, panelY, element, spawnZ, spawnParams)
            .object;

    /* Nothing to place if the spawn failed. */
    if (object == NULL) {
        return NULL;
    }

    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    object->RelatedObject1Ptr = related;
    object->AllianceAndDirectionFlip = related->AllianceAndDirectionFlip;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->ChipIDAndZ16Save = chipId;
    return object;
}

/* battle_spawnType4_0x37Object_80E46B6(r0 = panelX, r1 = panelY, r2 = element, r3, r4 = spawn args,
 * r5 = related object, r6 = damage word, r7 = chip ID word)
 * Returns r0 = spawned object (0 if none) and r3 = element; r5 stays the related object. */
Next battle_spawnType4_0x37Object_80E46B6(void) {
    u32 element = R2;
    BattleObject *related = G(BattleObject, R5);
    R0 = (u32)(uintptr_t)spawn_panel_object_sub_80E46B6(R0, R1, element, R3, R4, related, R6, R7);
    R3 = element;
    R5 = (u32)(uintptr_t)related;
    RETURN_TO_CALLER();
}

/* ── t4_0x38_80E46D8 ── */
/* Direct calls of the state handlers. */
u32 init_battle_object_sub_80E46F8(BattleObject *obj);
u32 fall_to_ground_and_free_self(BattleObject *object);
call_object_freeMemory_result_object_spawnEffect0AndFreeSelf spawn_effect_and_free(T4BattleObject *object);

/* Runs the handler for the falling sprite's current state. */
static void run_battle_object_state_t4_0x38_80E46D8(BattleObject *battleObject) {
    switch (battleObject->CurState) {
    case CUR_STATE_INITIALIZE: /* state random launch init */
        init_battle_object_sub_80E46F8(battleObject);
        break;
    case CUR_STATE_UPDATE:
        fall_to_ground_and_free_self(battleObject);
        break;
    case CUR_STATE_DESTROY:
        spawn_effect_and_free((T4BattleObject *)battleObject);
        break;
    default:
        /* past the handler table: out of domain */
        break;
    }
}

/* t4_0x38_80E46D8: r5 = battle object. Dispatches to its current state handler. */
Next t4_0x38_80E46D8(void) {
    u32 object = R5;
    run_battle_object_state_t4_0x38_80E46D8(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_initRandomLaunchFallingSprite_80E46F8 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
RngStep advance_rng_GetRNG(void);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
u32 fall_to_ground_and_free_self(BattleObject *object);

enum {
    LAUNCH_SPRITE_LOAD_FLAGS = 0x80,
    LAUNCH_SPRITE_CATEGORY = 0x10,
    LAUNCH_SPRITE_INDEX = 1,
    LAUNCH_ANIMATION_MASK = 1,  /* random animation 0 or 1 */
    VELOCITY_RANDOM_MASK = 0xF, /* 4 random bits per axis */
    VELOCITY_RANDOM_BITS = 4,
    HORIZONTAL_VELOCITY_CENTER = 7, /* X and Y range: -7..+8 */
    VERTICAL_VELOCITY_MIN = 0xC,    /* Z range: +12..+27 */
    VELOCITY_SHIFT = 15             /* one velocity step is half a unit in 16.16 */
};

/* battle_initRandomLaunchFallingSprite_80E46F8: init a battle object. Sets the visible flag, loads its sprite,
 * picks a random animation, palette and starting velocity, then switches
 * it to the update state and runs the first fall-to-ground step. Returns the
 * object pointer as that step leaves it. */
u32 init_battle_object_sub_80E46F8(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    header->Flags |= OBJECT_FLAG_VISIBLE;

    load_object_sprite_sprite_load(LAUNCH_SPRITE_LOAD_FLAGS, LAUNCH_SPRITE_CATEGORY, LAUNCH_SPRITE_INDEX, header);

    /* Random animation. */
    u32 rng = advance_rng_GetRNG().result;
    set_sprite_animation_sprite_setAnimation(header, rng & LAUNCH_ANIMATION_MASK);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);
    set_sprite_no_shadow(header);
    set_sprite_palette(obj->Param1, header);

    /* Random starting velocity. X and Y are centred near zero, Z is biased
     * upward. Each is in 16.16 fixed point. */
    rng = advance_rng_GetRNG().result;
    obj->XVelocity = ((rng & VELOCITY_RANDOM_MASK) - HORIZONTAL_VELOCITY_CENTER) << VELOCITY_SHIFT;
    rng >>= VELOCITY_RANDOM_BITS;
    obj->YVelocity = ((rng & VELOCITY_RANDOM_MASK) - HORIZONTAL_VELOCITY_CENTER) << VELOCITY_SHIFT;
    rng >>= VELOCITY_RANDOM_BITS;
    obj->ZVelocity = ((rng & VELOCITY_RANDOM_MASK) + VERTICAL_VELOCITY_MIN) << VELOCITY_SHIFT;

    obj->CurState = CUR_STATE_UPDATE;
    return fall_to_ground_and_free_self(obj);
}

/* battle_initRandomLaunchFallingSprite_80E46F8(r5 = object) -> r5 (the object, as on entry) */
Next battle_initRandomLaunchFallingSprite_80E46F8(void) {
    u32 object = R5;
    init_battle_object_sub_80E46F8(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_fallToGroundAndFreeSelf ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
call_object_freeMemory_result_object_spawnEffect0AndFreeSelf spawn_effect_and_free(T4BattleObject *object);
/* generated wrapper: object_spawnEffect0AndFreeSelf calls its typed function spawn_effect_and_free directly (C values, no guest registers) */
static inline u32 call_object_spawnEffect0AndFreeSelf(T4BattleObject *object) {
    return spawn_effect_and_free(object).r5;
}

/* Z acceleration added to the Z velocity every frame (-0x14000 in 16.16 fixed point). */
#define FALL_GRAVITY_Z 0xFFFEC000u

/* One frame of falling for the object at `object`.
 * Position block: x, y, z at +0x34, +0x38, +0x3C.
 * Velocity block: x, y, z at +0x40, +0x44, +0x48.
 * Z is clamped at 0, the Z velocity gets gravity applied, and if the object has
 * landed (Z == 0) it is handed to object_spawnEffect0AndFreeSelf.
 * Returns the object pointer as the original leaves r5: unchanged, or whatever the
 * spawn call left in r5. */
u32 fall_to_ground_and_free_self(BattleObject *object) {
    u32 vel_x = object->XVelocity;
    u32 vel_y = object->YVelocity;
    u32 vel_z = object->ZVelocity;

    u32 pos_x = object->XCoord + vel_x;
    u32 pos_y = object->YCoord + vel_y;
    u32 pos_z = object->ZCoord + vel_z;
    if ((s32)pos_z < 0) { /* don't sink below the ground */
        pos_z = 0;
    }

    object->XCoord = pos_x;
    object->YCoord = pos_y;
    object->ZCoord = pos_z;
    object->ZVelocity = vel_z + FALL_GRAVITY_Z;

    if (object->ZCoord != 0) { /* still in the air */
        return (uintptr_t)object;
    }

    return call_object_spawnEffect0AndFreeSelf((T4BattleObject *)object);
}

Next object_fallToGroundAndFreeSelf(void) {
    R5 = fall_to_ground_and_free_self(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_spawnEffect0AndFreeSelf ── */
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Spawn effect type 0 at the object's position, then free the object's slot.
 * Returns what the release leaves behind, together with the freed object's address. */
call_object_freeMemory_result_object_spawnEffect0AndFreeSelf spawn_effect_and_free(T4BattleObject *object) {
    /* parameter object is still u32: other files call this function with a number,
     * so the G() conversion has to stay until the parameter is typed T4BattleObject * */
    T4BattleObject *self = object;
    /* three position words, starting at the X coordinate */
    const Rec_spawn_effect_and_free_params *position = (const Rec_spawn_effect_and_free_params *)&self->XCoord;

    spawn_effect_object_0(position->unk_00, position->unk_04, position->unk_08, 1);
    UnscalableResult released = release_battle_object_memory((BattleObject *)self);

    /* condition flags of the addition that ends the release */
    u32 sum = released.flags_a + released.flags_b;
    bool zero = sum == 0;
    bool negative = (s32)sum < 0;
    bool carry = sum < released.flags_a;
    bool overflow = ((~(released.flags_a ^ released.flags_b) & (released.flags_a ^ sum)) >> 31) != 0;

    return (call_object_freeMemory_result_object_spawnEffect0AndFreeSelf){released.value,
                                                                          released.mask_or_addr,
                                                                          released.flag_word,
                                                                          released.offset_or_mask,
                                                                          (uintptr_t)object,
                                                                          zero,
                                                                          negative,
                                                                          carry,
                                                                          overflow};
}

Next object_spawnEffect0AndFreeSelf(void) {
    call_object_freeMemory_result_object_spawnEffect0AndFreeSelf freed = spawn_effect_and_free(G(T4BattleObject, R5));
    R5 = freed.r5;
    RETURN_TO_CALLER();
}

/* ── battle_spawnType4Object38 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: object_spawnType4 calls its typed function spawn_type4 directly (C values, no guest registers) */
static inline u32 call_object_spawnType4_battle_spawnType4Object38(u32 index, u32 x, u32 y, u32 z, u32 params) {
    return (u32)(uintptr_t)spawn_type4(index, x, y, z, params).object;
}

/* battle_spawnType4Object38: 080E47A4-080E47B4 THUMB, bn6f asm31.s:104433.
 * Spawns a type-4 object with id 0x38 (the callee's r0 argument). Returns the
 * callee's r5 as the new r7. The caller's r5 is kept as it was on entry. */
#define TYPE4_OBJECT_ID 0x38

u32 spawn_type4_object38(u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    /* The callee's r5 is what the original copies into r7. */
    return call_object_spawnType4_battle_spawnType4Object38(TYPE4_OBJECT_ID, arg1, arg2, arg3, arg4);
}

/* battle_spawnType4Object38(r1..r4) -> r7; r5 unchanged. */
Next battle_spawnType4Object38(void) {
    /* The original saves r5 and the return address on the stack and restores
     * them after the call. The call clobbers both registers, so save them here. */
    u32 caller_r5 = R5;
    u32 return_addr = LR;

    R7 = spawn_type4_object38(R1, R2, R3, R4);

    R5 = caller_r5;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── t4_0x39_80E47B4 ── */
/*
 * t4_0x39_80E47B4: Per-state dispatcher for a battle object. It runs the time-freeze start handler, the custom
 * screen action, or the time-freeze end handler, based on the object's current state.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E47B4-080E47D4 THUMB, bn6f asm31.s:104446). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is t4_0x39_80E47B4_typed) */
static Next L_t4_0x39_80E47B4(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_080E47B4:;
    /* 080E47B4: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E47B6: ldr r1, off_80E47C4 // =off_80E47C8 */
    r1 = A_off_80E47C8;
    /* 080E47B8: ldrb r0, [r5,#oBattleObject_CurState] */
    r0 = LD8(r5 + oBattleObject_CurState);
    /* 080E47BA: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080E47BC: mov lr, pc */
    lr = 0x80E47C0;
    /* 080E47BE: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r5 = R5;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x80E47C0, 0)) {
            RET_MISMATCH(0x80E47C0);
        }
    }
    /* 080E47C0: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 t4_0x39_80E47B4_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
                                 u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_t4_0x39_80E47B4);
    LR = return_address;
    return R0;
}

/*
 * t4_0x39_80E47B4(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next t4_0x39_80E47B4(void) {
    R0 = t4_0x39_80E47B4_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── object_customScreenRunAction ── */
/*
 * object_customScreenRunAction: Per-frame action dispatcher for the battle object that dims/undims the screen
 * and draws the chip name during the custom screen sequence.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E47D4-080E47F8 THUMB, bn6f asm31.s:104468). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_customScreenRunAction_typed) */
static Next L_object_customScreenRunAction(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_080E47D4:;
    /* 080E47D4: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E47D6: ldr r1, off_80E47E4 // =off_80E47E8 */
    r1 = A_off_80E47E8;
    /* 080E47D8: ldrb r0, [r5,#oBattleObject_CurAction] */
    r0 = LD8(r5 + oBattleObject_CurAction);
    /* 080E47DA: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080E47DC: mov lr, pc */
    lr = 0x80E47E0;
    /* 080E47DE: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r5 = R5;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x80E47E0, 0)) {
            RET_MISMATCH(0x80E47E0);
        }
    }
    /* 080E47E0: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 object_customScreenRunAction_typed(u32 a2, u32 a3, u32 a4, u32 battle_object, u32 a6, u32 a7, u32 a8, u32 a9,
                                              u32 a11, u32 a12, u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = battle_object;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_object_customScreenRunAction);
    LR = return_address;
    return R0;
}

/*
 * object_customScreenRunAction(r2 = a2, r3 = a3, r4 = a4, r5 = battle_object, r6 = a6, r7 = a7, r8 = a8, r9 =
 * a9, r11 = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted
 * body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next object_customScreenRunAction(void) {
    R0 = object_customScreenRunAction_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── object_customScreenSpawnAndWaitParam2Clear_80E47F8 ── */
/*
 * object_customScreenSpawnAndWaitParam2Clear_80E47F8: Proposed name: object_customScreenChipHoldTick_80E47F8. Runs one frame of the custom screen chip
 * display: on first entry it starts a 60 frame hold timer, then ends the action once the param flag clears.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E47F8-080E4824 THUMB, bn6f asm31.s:104489). Contract: inputs r1 r2 r3 r4 r5 lr; outputs nz c v r0 r1 r2
 * r3 r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E47F8_typed) */
static Next L_object_customScreenSpawnAndWaitParam2Clear_80E47F8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080E47F8:;
    /* 080E47F8: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 080E47FA: ldrb r0, [r5,#oBattleObject_PhaseInitialized] */
    r0 = LD8(r5 + oBattleObject_PhaseInitialized);
    /* 080E47FC: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080E4814;
    }
    /* 080E47FE: bne loc_80E4814 */
    /* 080E4800: mov r7, #5 */
    r7 = 5;
    /* 080E4802: add r7, r7, r5 */
    r7 = r7 + r5;
    /* 080E4804: bl object_spawnType3Index5A_80CFCD6 */
    {
        R7 = r7;
        SYNC_SNAP(R4, R5, R6) LR = (u32)0x80E4808 | 1u;
        CALL_LEAF(object_spawnType3Index5A_80CFCD6, 0x80E4808);
        SYNC_CHECK(0x80E4808, R4, R5, R6);
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80E4808);
    }
    /* 080E4808: mov r0, #1 */
    r0 = 1;
    /* 080E480A: strb r0, [r7] */
    ST8(r7, r0);
    /* 080E480C: mov r0, #0x3c */
    r0 = 0x3C;
    /* 080E480E: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E4810: mov r0, #4 */
    r0 = 4;
    /* 080E4812: strb r0, [r5,#oBattleObject_PhaseInitialized] */
    ST8(r5 + oBattleObject_PhaseInitialized, r0);
L_080E4814:;
    /* 080E4814: ldrb r0, [r5,#oBattleObject_Param2] */
    r0 = LD8(r5 + oBattleObject_Param2);
    /* 080E4816: tst r0, r0 */
    nz = r0 & r0;
    /* 080E4818: bne locret_80E4822 */
    if (COND_NE) {
        goto L_080E4822;
    }
    /* 080E481A: mov r0, #0xc */
    r0 = 0xC;
    /* 080E481C: strb r0, [r5,#oBattleObject_CurAction] */
    ST8(r5 + oBattleObject_CurAction, r0);
    /* 080E481E: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 080E4820: strh r0, [r5,#oBattleObject_CurPhaseAndPhaseInitialized] */
    ST16(r5 + oBattleObject_CurPhaseAndPhaseInitialized, r0);
L_080E4822:;
    /* 080E4822: pop {r4,r6,r7,pc} */
    {
        u32 a = SP;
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r1,
 * r2, r3, r4, r5, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80E47F8_typed(u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    u32 return_address = LR;
    run(L_object_customScreenSpawnAndWaitParam2Clear_80E47F8);
    LR = return_address;
    return R0;
}

/*
 * object_customScreenSpawnAndWaitParam2Clear_80E47F8(r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5) -> r0. The other results its contract lists (nz c v
 * r1 r2 r3 r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next object_customScreenSpawnAndWaitParam2Clear_80E47F8(void) {
    R0 = sub_80E47F8_typed(R1, R2, R3, R4, R5);
    return DONE;
}

/* ── battle_spawnType4Index39LinkedToCaller_80E4824 ── */
/*
 * battle_spawnType4Index39LinkedToCaller_80E4824: Proposed name: battleObject_spawnLinkedType4Child_80E4824. Spawns a type 4 child battle object
 * and copies the caller's parameters, parent link and two state values into it.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080E4824-080E4848
 * THUMB, bn6f asm31.s:104518). Contract: inputs r0 r1 r2 r3 r4 r5 r6 r7 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E4824_typed) */
static Next L_battle_spawnType4Index39LinkedToCaller_80E4824(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r3 = R3;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080E4824: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E4826: push {r0-r2,r5} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, r2);
        ST32(a + 12, r5);
    }
    /* 080E4828: mov r0, #0x39 */
    r0 = 0x39;
    /* 080E482A: bl object_spawnType4 */
    {
        R0 = r0;
        SYNC_SNAP(R6, R7) LR = (u32)0x80E482E | 1u;
        CALL_LEAF(object_spawnType4, 0x80E482E);
        SYNC_CHECK(0x80E482E, R6, R7);
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80E482E);
    }
    /* 080E482E: mov r0, r5 */
    r0 = r5;
    nz = r0;
    /* 080E4830: pop {r1-r3,r5} */
    {
        u32 a = SP;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r5 = LD32(a + 12);
        SP = a + 16;
    }
    /* 080E4832: beq locret_80E4844 */
    if (COND_EQ) {
        goto L_080E4844;
    }
    /* 080E4834: strb r1, [r0,#0x12] */
    ST8(r0 + 0x12, r1);
    /* 080E4836: strb r2, [r0,#0x13] */
    ST8(r0 + 0x13, r2);
    /* 080E4838: strb r3, [r0,#0xe] */
    ST8(r0 + 0xE, r3);
    /* 080E483A: str r5, [r0,#0x4c] */
    ST32(r0 + 0x4C, r5);
    /* 080E483C: ldrh r1, [r5,#0x16] */
    r1 = LD16(r5 + 0x16);
    /* 080E483E: strh r1, [r0,#0x16] */
    ST16(r0 + 0x16, r1);
    /* 080E4840: str r6, [r0,#0x2c] */
    ST32(r0 + 0x2C, r6);
    /* 080E4842: str r7, [r0,#0x30] */
    ST32(r0 + 0x30, r7);
L_080E4844:;
    /* 080E4844: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, r3, r4, r5, r6, r7, and LR is kept as GUEST_CALL keeps it
 */
static void sub_80E4824_typed(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_spawnType4Index39LinkedToCaller_80E4824);
    LR = return_address;
}

/*
 * battle_spawnType4Index39LinkedToCaller_80E4824(r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7) -> nothing. The lifted
 * body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_spawnType4Index39LinkedToCaller_80E4824(void) {
    sub_80E4824_typed(R0, R1, R2, R3, R4, R5, R6, R7);
    return DONE;
}

/* ── t4_0x3a_80E4848 ── */
/*
 * t4_0x3a_80E4848: Per-state dispatcher for a battle object that moves in an arc and is then freed: an unnamed
 * start handler, then the arc fall update, then the free wrapper.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E4848-080E4868 THUMB, bn6f asm31.s:104542). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is t4_0x3a_80E4848_typed) */
static Next L_t4_0x3a_80E4848(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        LR = lr;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR;
L_080E4848:;
    /* 080E4848: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E484A: ldr r1, off_80E4858 // =off_80E485C */
    r1 = A_off_80E485C;
    /* 080E484C: ldrb r0, [r5,#oBattleObject_CurState] */
    r0 = LD8(r5 + oBattleObject_CurState);
    /* 080E484E: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080E4850: mov lr, pc */
    lr = 0x80E4854;
    /* 080E4852: bx r1 */
    {
        u32 x_ = r1;
        R0 = r0;
        R1 = r1;
        LR = lr;
        GuestFn f_ = dispatch_fast(x_);
        if (f_) {
            CALL_DIRECT(f_);
        } else {
            dispatch(x_);
        }
        r0 = R0;
        r1 = R1;
        r5 = R5;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x80E4854, 0)) {
            RET_MISMATCH(0x80E4854);
        }
    }
    /* 080E4854: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 t4_0x3a_80E4848_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
                                 u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_t4_0x3a_80E4848);
    LR = return_address;
    return R0;
}

/*
 * t4_0x3a_80E4848(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next t4_0x3a_80E4848(void) {
    R0 = t4_0x3a_80E4848_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── battleObject_initArcSpriteAndLaunch_80E4868 ── */
/*
 * battleObject_initArcSpriteAndLaunch_80E4868: Proposed name: battleObject_initArcSpriteAndLaunch_80E4868. Sets
 * the object's flag bit 2, loads sprite 0x80 with no shadow, clears the animation, loads the animation data and
 * palette from Param1, applies flip from object_getFlip, sets X velocity to 0x100000 times the facing direction
 * and Z velocity to 0xFFF98000, sets the timer to 0x1E, switches to the update state and runs one arc fall
 * update.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E4868-080E48C0 THUMB, bn6f asm31.s:104562). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battleObject_initArcSpriteAndLaunch_80E4868_typed) */
static Next L_battleObject_initArcSpriteAndLaunch_80E4868(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, lr = LR;
L_080E4868:;
    /* 080E4868: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E486A: ldrb r0, [r5,#oObjectHeader_Flags] */
    r0 = LD8(r5);
    /* 080E486C: mov r1, #2 */
    r1 = 2;
    /* 080E486E: orr r0, r1 */
    r0 = r0 | r1;
    /* 080E4870: strb r0, [r5,#oObjectHeader_Flags] */
    ST8(r5, r0);
    /* 080E4872: mov r0, #0x80 */
    r0 = 0x80;
    /* 080E4874: mov r1, #0xc */
    r1 = 0xC;
    /* 080E4876: mov r2, #0 */
    r2 = 0;
    /* 080E4878: bl sprite_load // (int a1, int a2, int a3) -> */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R5) LR = (u32)0x80E487C | 1u;
        CALL_LEAF(sprite_load, 0x80E487C);
        SYNC_CHECK(0x80E487C, R5);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80E487C);
    }
    /* 080E487C: bl sprite_noShadow // () -> void */
    {
        SYNC_SNAP(R2, R5) LR = (u32)0x80E4880 | 1u;
        CALL_LEAF(sprite_noShadow, 0x80E4880);
        SYNC_CHECK(0x80E4880, R2, R5);
        lr = LR;
        RET_ASSERT(0x80E4880);
    }
    /* 080E4880: mov r0, #0 */
    r0 = 0;
    /* 080E4882: strb r0, [r5,#oBattleObject_CurAnim] */
    ST8(r5 + oBattleObject_CurAnim, r0);
    /* 080E4884: strb r0, [r5,#oBattleObject_CurAnimCopy] */
    ST8(r5 + oBattleObject_CurAnimCopy, r0);
    /* 080E4886: bl sprite_setAnimation // (u8 a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R5) LR = (u32)0x80E488A | 1u;
        CALL_LEAF(sprite_setAnimation, 0x80E488A);
        SYNC_CHECK(0x80E488A, R1, R2, R5);
        lr = LR;
        RET_ASSERT(0x80E488A);
    }
    /* 080E488A: bl sprite_loadAnimationData // () -> void */
    {
        SYNC_SNAP(R5) LR = (u32)0x80E488E | 1u;
        CALL_LEAF(sprite_loadAnimationData, 0x80E488E);
        SYNC_CHECK(0x80E488E, R5);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80E488E);
    }
    /* 080E488E: ldrb r0, [r5,#oBattleObject_Param1] */
    r0 = LD8(r5 + oBattleObject_Param1);
    /* 080E4890: bl sprite_setPalette // (int pallete) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R1, R2, R5) LR = (u32)0x80E4894 | 1u;
        CALL_LEAF(sprite_setPalette, 0x80E4894);
        SYNC_CHECK(0x80E4894, R1, R2, R5);
        lr = LR;
        RET_ASSERT(0x80E4894);
    }
    /* 080E4894: bl object_getFlip // () -> int */
    {
        SYNC_SNAP(R2, R5) LR = (u32)0x80E4898 | 1u;
        CALL_LEAF(object_getFlip, 0x80E4898);
        SYNC_CHECK(0x80E4898, R2, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80E4898);
    }
    /* 080E4898: bl sprite_setFlip */
    {
        SYNC_SNAP(R5) LR = (u32)0x80E489C | 1u;
        CALL_LEAF(sprite_setFlip, 0x80E489C);
        SYNC_CHECK(0x80E489C, R5);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80E489C);
    }
    /* 080E489C: bl object_getFrontDirection // () -> int */
    {
        SYNC_SNAP(R2, R5) LR = (u32)0x80E48A0 | 1u;
        CALL_DIRECT(object_getFrontDirection);
        SYNC_CHECK(0x80E48A0, R2, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80E48A0);
    }
    /* 080E48A0: ldr r1, dword_80E48B8 // =0x100000 */
    r1 = 0x100000;
    /* 080E48A2: mul r1, r0 */
    r1 = r1 * r0;
    /* 080E48A4: str r1, [r5,#oBattleObject_XVelocity] */
    ST32(r5 + oBattleObject_XVelocity, r1);
    /* 080E48A6: ldr r1, dword_80E48BC // =0xfff98000 */
    r1 = 0xFFF98000;
    /* 080E48A8: str r1, [r5,#oBattleObject_ZVelocity] */
    ST32(r5 + oBattleObject_ZVelocity, r1);
    /* 080E48AA: mov r0, #0x1e */
    r0 = 0x1E;
    /* 080E48AC: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E48AE: mov r0, #CUR_STATE_UPDATE */
    r0 = CUR_STATE_UPDATE;
    /* 080E48B0: strb r0, [r5,#oBattleObject_CurState] */
    ST8(r5 + oBattleObject_CurState, r0);
    /* 080E48B2: bl battle_objectArcFallUpdate */
    {
        SYNC_SNAP(R5) LR = (u32)0x80E48B6 | 1u;
        CALL_LEAF(battle_objectArcFallUpdate, 0x80E48B6);
        SYNC_CHECK(0x80E48B6, R5);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80E48B6);
    }
    /* 080E48B6: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battleObject_initArcSpriteAndLaunch_80E4868_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_battleObject_initArcSpriteAndLaunch_80E4868);
    LR = return_address;
    return R0;
}

/*
 * battleObject_initArcSpriteAndLaunch_80E4868(r5 = a5) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battleObject_initArcSpriteAndLaunch_80E4868(void) {
    R0 = battleObject_initArcSpriteAndLaunch_80E4868_typed(R5);
    return DONE;
}

/* ── battle_objectArcFallUpdate ── */
/*
 * battle_objectArcFallUpdate: Per-frame update for a battle object moving in an arc: advances X/Z by their
 * velocities, applies constant downward Z-acceleration, and destroys the object when its timer expires.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E48C0-080E48F0 THUMB, bn6f asm31.s:104606). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r4 r5 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_objectArcFallUpdate_typed) */
static Next L_battle_objectArcFallUpdate(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080E48C0:;
    /* 080E48C0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E48C2: bl sprite_update */
    {
        SYNC_SNAP(R5) LR = (u32)0x80E48C6 | 1u;
        CALL_LEAF(sprite_update, 0x80E48C6);
        SYNC_CHECK(0x80E48C6, R5);
        lr = LR;
        RET_ASSERT(0x80E48C6);
    }
    /* 080E48C6: ldr r0, [r5,#oBattleObject_X] */
    r0 = LD32(r5 + oBattleObject_X);
    /* 080E48C8: ldr r1, [r5,#oBattleObject_XVelocity] */
    r1 = LD32(r5 + oBattleObject_XVelocity);
    /* 080E48CA: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080E48CC: str r0, [r5,#oBattleObject_X] */
    ST32(r5 + oBattleObject_X, r0);
    /* 080E48CE: ldr r0, [r5,#oBattleObject_Z] */
    r0 = LD32(r5 + oBattleObject_Z);
    /* 080E48D0: ldr r1, [r5,#oBattleObject_ZVelocity] */
    r1 = LD32(r5 + oBattleObject_ZVelocity);
    /* 080E48D2: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080E48D4: str r0, [r5,#oBattleObject_Z] */
    ST32(r5 + oBattleObject_Z, r0);
    /* 080E48D6: ldr r0, dword_80E48EC // =0x3c00 */
    r0 = 0x3C00;
    /* 080E48D8: add r1, r1, r0 */
    r1 = r1 + r0;
    /* 080E48DA: str r1, [r5,#oBattleObject_ZVelocity] */
    ST32(r5 + oBattleObject_ZVelocity, r1);
    /* 080E48DC: ldrh r0, [r5,#oBattleObject_Timer] */
    r0 = LD16(r5 + oBattleObject_Timer);
    /* 080E48DE: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080E48E0: strh r0, [r5,#oBattleObject_Timer] */
    ST16(r5 + oBattleObject_Timer, r0);
    /* 080E48E2: bne locret_80E48E8 */
    if (COND_NE) {
        goto L_080E48E8;
    }
    /* 080E48E4: mov r0, #CUR_STATE_DESTROY */
    r0 = CUR_STATE_DESTROY;
    nz = r0;
    /* 080E48E6: str r0, [r5,#oBattleObject_CurStateActionPhaseAndPhaseInitialized] */
    ST32(r5 + oBattleObject_CurStateActionPhaseAndPhaseInitialized, r0);
L_080E48E8:;
    /* 080E48E8: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_objectArcFallUpdate_typed(u32 battle_object_struct) {
    R5 = battle_object_struct;
    u32 return_address = LR;
    run(L_battle_objectArcFallUpdate);
    LR = return_address;
    return R0;
}

/*
 * battle_objectArcFallUpdate(r5 = battle_object_struct) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next battle_objectArcFallUpdate(void) {
    R0 = battle_objectArcFallUpdate_typed(R5);
    return DONE;
}

/* ── object_freeWrapper ── */
/*
 * object_freeWrapper: Thin wrapper that just calls object_freeMemory, likely used as a function pointer to free
 * a battle object.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E48F0-080E48F8 THUMB, bn6f asm31.s:104637). Contract: inputs r5 lr; outputs nz c v r0 r1 r2 r3 r5 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_freeWrapper_typed) */
static Next L_object_freeWrapper(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_080E48F0:;
    /* 080E48F0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E48F2: bl object_freeMemory */
    {
        LR = (u32)0x80E48F6 | 1u;
        CALL_LEAF(object_freeMemory, 0x80E48F6);
        lr = LR;
        RET_ASSERT(0x80E48F6);
    }
    /* 080E48F6: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 object_freeWrapper_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_object_freeWrapper);
    LR = return_address;
    return R0;
}

/*
 * object_freeWrapper(r5 = a5) -> r0. The other results its contract lists (nz c v r1 r2 r3 r5 lr) stay in the
 * guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next object_freeWrapper(void) {
    R0 = object_freeWrapper_typed(R5);
    return DONE;
}

/* ── battle_spawnType4Obj3ACopyAllianceFlip_80E48F8 ── */
/*
 * battle_spawnType4Obj3ACopyAllianceFlip_80E48F8: Proposed name: battleObject_spawnChildInheritAlliance_80E48F8. Spawns a type 0x3A child battle
 * object and copies the parent's alliance and direction flip onto it.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080E48F8-080E4910 THUMB, bn6f asm31.s:104646). Contract: inputs r1 r2 r3 r4 r5 lr; outputs r1 r4 r5 r6 r7.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80E48F8_typed) */
static Next L_battle_spawnType4Obj3ACopyAllianceFlip_80E48F8(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R5 = r5;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080E48F8: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080E48FA: push {r5} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r5);
    }
    /* 080E48FC: mov r0, #0x3a */
    r0 = 0x3A;
    /* 080E48FE: bl object_spawnType4 */
    {
        R0 = r0;
        LR = (u32)0x80E4902 | 1u;
        CALL_LEAF(object_spawnType4, 0x80E4902);
        r1 = R1;
        r5 = R5;
        lr = LR;
        RET_ASSERT(0x80E4902);
    }
    /* 080E4902: mov r0, r5 */
    r0 = r5;
    nz = r0;
    /* 080E4904: pop {r5} */
    {
        u32 a = SP;
        r5 = LD32(a);
        SP = a + 4;
    }
    /* 080E4906: beq locret_80E490C */
    if (COND_EQ) {
        goto L_080E490C;
    }
    /* 080E4908: ldrh r1, [r5,#oBattleObject_AllianceAndDirectionFlip] */
    r1 = LD16(r5 + oBattleObject_AllianceAndDirectionFlip);
    /* 080E490A: strh r1, [r0,#oBattleObject_AllianceAndDirectionFlip] */
    ST16(r0 + oBattleObject_AllianceAndDirectionFlip, r1);
L_080E490C:;
    /* 080E490C: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r1,
 * r2, r3, r4, r5, and LR is kept as GUEST_CALL keeps it
 */
static void sub_80E48F8_typed(u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    u32 return_address = LR;
    run(L_battle_spawnType4Obj3ACopyAllianceFlip_80E48F8);
    LR = return_address;
}

/*
 * battle_spawnType4Obj3ACopyAllianceFlip_80E48F8(r1 = a1, r2 = a2, r3 = a3, r4 = a4, r5 = a5) -> nothing. The other results its contract lists (r1
 * r4 r5 r6 r7) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so
 * the adapter returns DONE.
 */
Next battle_spawnType4Obj3ACopyAllianceFlip_80E48F8(void) {
    sub_80E48F8_typed(R1, R2, R3, R4, R5);
    return DONE;
}

/* ── t4_0x3b_80E4910 ── */
void object_timefreeze_begin(BattleObject *obj);
u32 run_dim_attack_phase(BattleObject *obj, u32 object_value, u32 navi_arg_y, u32 navi_arg_z);
u32 end_time_freeze(BattleObject *obj);

/* Run the handler for the object's current state:
 * time freeze begin, the active phase, or time freeze end.
 * object_value is the object's address as a number; navi_arg_y and navi_arg_z
 * are passed on to the active phase.
 * Returns the value the handler leaves as the current object. */
static u32 run_timefreeze_state_t4_0x3b_80E4910(BattleObject *obj, u32 object_value, u32 navi_arg_y, u32 navi_arg_z) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        object_timefreeze_begin(obj);
        break;
    case CUR_STATE_UPDATE:
        return run_dim_attack_phase(obj, object_value, navi_arg_y, navi_arg_z);
    case CUR_STATE_DESTROY:
        return end_time_freeze(obj);
    default:
        break; /* past the handler table: does not occur */
    }
    return object_value;
}

/* t4_0x3b_80E4910(r5 = battle object) */
Next t4_0x3b_80E4910(void) {
    u32 object = R5;
    R5 = run_timefreeze_state_t4_0x3b_80E4910(G(BattleObject, object), object, R2, R3);
    RETURN_TO_CALLER();
}

/* ── battleObject_runTimeFreezeStep_80E4930 ── */
void update_dim_screen(BattleObject *obj);
void chip_name_dispatch(BattleObject *obj);
void init_related_navi_and_check_param2(BattleObject *obj, u32 x, u32 y, u32 z);
u32 undim_battle_object(BattleObject *object);

/* CurAction values: byte offsets of the phases in the screen-dim sequence */
enum {
    PHASE_DIM_SCREEN_battleObject_runTimeFreezeStep_80E4930 = 0,
    PHASE_DRAW_CHIP_NAME = 4,
    PHASE_WAIT_RELATED_NAVI = 8,
    PHASE_UNDIM_SCREEN = 12
};

/* Run the current phase of a screen-dimming attack object:
 * dim the screen, show the chip name, wait on the related navi, then undim.
 * Returns the object value, which the undim phase may replace. */
u32 run_dim_attack_phase(BattleObject *obj, u32 object_value, u32 navi_arg_y, u32 navi_arg_z) {
    switch (obj->CurAction) {
    case PHASE_DIM_SCREEN_battleObject_runTimeFreezeStep_80E4930:
        update_dim_screen(obj);
        break;
    case PHASE_DRAW_CHIP_NAME:
        chip_name_dispatch(obj);
        break;
    case PHASE_WAIT_RELATED_NAVI:
        /* The X of the linked object is this handler's own address, which the table dispatch leaves in r1. */
        init_related_navi_and_check_param2(obj, off_80E4944[PHASE_WAIT_RELATED_NAVI / sizeof(*off_80E4944)], navi_arg_y,
                                           navi_arg_z);
        break;
    case PHASE_UNDIM_SCREEN:
        return undim_battle_object(obj);
    default:
        break; /* past the phase table: out of domain */
    }
    return object_value;
}

/* battleObject_runTimeFreezeStep_80E4930(r5 = battle object); outputs are whatever the phase handler leaves */
Next battleObject_runTimeFreezeStep_80E4930(void) {
    u32 object = R5;
    R5 = run_dim_attack_phase(G(BattleObject, object), object, R2, R3);
    RETURN_TO_CALLER();
}

/* ── battle_phaseInitRelatedNaviAndWaitParam2 ── */
BattleObject *spawn_allied_linked_object(u8 *activeFlagPtr_addr, u32 x, u32 y, u32 z, u32 params, BattleObject *parent);
void clear_battle_navi_stats(BattleObject *battle_object);
void clear_battle_hud_flag(void);
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
u32 clear_counter_hit_chain(BattleObject *battle_object);
u32 ai_clear_counter_hit_chain_flag(BattleObject *battle_object);

enum {
    NEXT_ACTION = 0x0C,               /* action the object switches to once Param2 is zero */
    INIT_WAIT_FRAMES = 0x3C,          /* wait timer started on the first frame */
    NAVI_STAT_CHAIN_CLEAR_MODE = 0x21 /* navi stat that selects how the counter-hit chain is cleared */
};

/* First frame of the phase: spawn the allied linked object, reset its navi state and start the wait
 * timer. Every frame: if Param2 is zero, move on to the next action. */
void init_related_navi_and_check_param2(BattleObject *obj, u32 x, u32 y, u32 z) {
    u32 param2;

    if (obj->PhaseInitialized == 0) {
        BattleObject *navi;

        obj = spawn_allied_linked_object(&obj->Param2, x, y, z, 0, obj);
        clear_battle_navi_stats(obj->RelatedObject1Ptr);
        clear_battle_hud_flag();

        /* Clear the related navi's counter-hit chain, in the way its navi stat selects. */
        navi = obj->RelatedObject1Ptr;
        if (get_alliance_navi_stats_byte(navi, NAVI_STAT_CHAIN_CLEAR_MODE) != 0) {
            clear_counter_hit_chain(navi);
        } else {
            ai_clear_counter_hit_chain_flag(navi);
        }

        obj->Timer = INIT_WAIT_FRAMES;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    param2 = obj->Param2;
    if (param2 == 0) {
        obj->CurAction = NEXT_ACTION;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battle_phaseInitRelatedNaviAndWaitParam2(r5 = battle object */
Next battle_phaseInitRelatedNaviAndWaitParam2(void) {
    u32 obj = R5, saved_r4 = R4, saved_r6 = R6;
    init_related_navi_and_check_param2(G(BattleObject, obj), R1, R2, R3);
    R4 = saved_r4;
    R5 = obj;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_spawnType4Obj3BAtPanel_80E49A2 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum { SPAWNED_OBJECT_ID_sub_80E49A2 = 0x3B };

/* Spawn a type-4 object belonging to `parent` at the given panel, giving it the
 * parent's alliance and facing plus the element, damage word and chip ID.
 * Returns the new object, or NULL if the spawn failed. */
BattleObject *spawn_attached_object_sub_80E49A2(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                                BattleObject *parent, u32 damage, u32 chipId) {
    BattleObject *object = spawn_type4(SPAWNED_OBJECT_ID_sub_80E49A2, panelY, element, spawnZ, spawnParams).object;
    if (object != NULL) {
        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->RelatedObject1Ptr = parent;

        object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;

        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->ChipIDAndZ16Save = chipId;
    }
    return object;
}

/* battle_spawnType4Obj3BAtPanel_80E49A2(r0 = panel X, r1 = panel Y, r2 = element, r3/r4 = spawner args,
 *             r5 = parent, r6 = damage, r7 = chip ID) -> r0 = object */
Next battle_spawnType4Obj3BAtPanel_80E49A2(void) {
    u32 element = R2;
    u32 parent = R5;
    R0 = (u32)(uintptr_t)spawn_attached_object_sub_80E49A2(R0, R1, element, R3, R4, G(BattleObject, parent), R6, R7);
    R3 = element;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battle_naviStatsClearOnObject_80E49C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_navi_stats_byte_for_object(BattleObject *battle_object, u32 offset, u8 value);
/* generated wrapper: SetBattleNaviStatsByte_AllianceFromBattleObject calls its typed function set_navi_stats_byte_for_object directly (C values, no guest registers) */
static inline void call_SetBattleNaviStatsByte_AllianceFromBattleObject(u32 offset, u32 value,
                                                                        BattleObject *battle_object) {
    set_navi_stats_byte_for_object(battle_object, offset, (u8)value);
}

void set_navi_stats_hword_for_object(BattleObject *battle_object, u32 stat_offset, u16 value);
/* generated wrapper: SetBattleNaviStatsHword_AllianceFromBattleObject calls its typed function set_navi_stats_hword_for_object directly (C values, no guest registers) */
static inline void call_SetBattleNaviStatsHword_AllianceFromBattleObject(u32 stat_offset, u32 value,
                                                                         BattleObject *battle_object) {
    set_navi_stats_hword_for_object(battle_object, stat_offset, (u16)value);
}

/* NaviStats fields in reset order. Individual stat meanings are unidentified. */
enum {
    NAVI_RESET_FIRST_BYTE = 0x31,
    NAVI_RESET_SECOND_BYTE = 0x13,
    NAVI_RESET_THIRD_BYTE = 0x14,
    NAVI_RESET_FOURTH_BYTE = 0x16,
    NAVI_RESET_HALFWORD = 0x54,
    NAVI_RESET_FIFTH_BYTE = 0x24,
    NAVI_RESET_SIXTH_BYTE = 0x19,
    NAVI_RESET_SEVENTH_BYTE = 0x18,
    NAVI_RESET_EIGHTH_BYTE = 0x1A,
    NAVI_RESET_NINTH_BYTE = 0x63
};

/* Clear the selected stats for the battle object's Navi or its ghost copy. */
void clear_battle_navi_stats(BattleObject *battle_object) {
    call_SetBattleNaviStatsByte_AllianceFromBattleObject(NAVI_RESET_FIRST_BYTE, 0, battle_object);
    call_SetBattleNaviStatsByte_AllianceFromBattleObject(NAVI_RESET_SECOND_BYTE, 0, battle_object);
    call_SetBattleNaviStatsByte_AllianceFromBattleObject(NAVI_RESET_THIRD_BYTE, 0, battle_object);
    call_SetBattleNaviStatsByte_AllianceFromBattleObject(NAVI_RESET_FOURTH_BYTE, 0, battle_object);
    call_SetBattleNaviStatsHword_AllianceFromBattleObject(NAVI_RESET_HALFWORD, 0, battle_object);
    call_SetBattleNaviStatsByte_AllianceFromBattleObject(NAVI_RESET_FIFTH_BYTE, 0, battle_object);
    call_SetBattleNaviStatsByte_AllianceFromBattleObject(NAVI_RESET_SIXTH_BYTE, 0, battle_object);
    call_SetBattleNaviStatsByte_AllianceFromBattleObject(NAVI_RESET_SEVENTH_BYTE, 0, battle_object);
    call_SetBattleNaviStatsByte_AllianceFromBattleObject(NAVI_RESET_EIGHTH_BYTE, 0, battle_object);
    call_SetBattleNaviStatsByte_AllianceFromBattleObject(NAVI_RESET_NINTH_BYTE, 0, battle_object);
}

/* battle_naviStatsClearOnObject_80E49C4(r0 = battle object), preserving r5. */
Next battle_naviStatsClearOnObject_80E49C4(void) {
    BattleObject *saved_r5 = G(BattleObject, R5);
    clear_battle_navi_stats(G(BattleObject, R0));
    R5 = (u32)(uintptr_t)saved_r5;
    RETURN_TO_CALLER();
}
