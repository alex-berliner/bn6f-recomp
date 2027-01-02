/*
 * battle/objects/chip_starts_strikes.c
 * The ElementMan thunder cloud, and starts of BlzrdBal, BurnSqr, Magnum, LifeSync, Invisibl, CircGun and Otenko.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t4_0x57_80E6E44 ── */
/* the handlers of off_80E6E58 (typed functions, called directly) */
void set_state_entry_params(BattleObject *object);
void run_object_action_battle_runObjectAction(BattleObject *object);
void free_battle_object_object_freeMemoryWrapper_8016C9C(BattleObject *object);
/* Per-frame update of object type 4, #0x57: run the handler for its current state.
 * The table at off_80E6E58 holds: set up state entry params, run the object's
 * action, and free the object. CurState is already a byte offset into the table. */
static void update_object_by_state_t4_0x57_80E6E44(BattleObject *object) {
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        set_state_entry_params(object);
        break;
    case CUR_STATE_UPDATE:
        run_object_action_battle_runObjectAction(object);
        break;
    case CUR_STATE_DESTROY:
        free_battle_object_object_freeMemoryWrapper_8016C9C(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2000b500) */
        break;
    }
}

/* t4_0x57_80E6E44(r5 = battle object) */
Next t4_0x57_80E6E44(void) {
    update_object_by_state_t4_0x57_80E6E44(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_setStateEntryParams ── */
/* Set a battle object's entry parameters and put it into the update state.
 * The word store also resets the action, phase and phase-initialized bytes. */
void set_state_entry_params(BattleObject *object) {
    object->Param2 = 0;
    object->Param3 = 1;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battle_setStateEntryParams(battle object pointer) */
Next battle_setStateEntryParams(void) {
    set_state_entry_params(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_runObjectAction ── */
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
void object_thundercloud_strike_update(BattleObject *obj, u32 spawn_arg3);

enum {
    ACTION_THUNDERCLOUD_STRIKE = 0 /* byte offset of the only entry in the action table */
};

/* Runs the current action of a battle object. A nonzero result of the
 * battle-over check destroys the object instead. While time is stopped, the
 * action does not run. */
void run_object_action_battle_runObjectAction(BattleObject *object) {
    BattleOverResult battle = check_battle_over();
    if (battle.result != 0) {
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    if (battle_time_stop_flag() != 0) {
        return;
    }

    /* CurAction is a byte offset into the action table, not a scaled index */
    switch (object->CurAction) {
    case ACTION_THUNDERCLOUD_STRIKE:
        /* the handler's second argument is the battle state address left by the battle-over check */
        object_thundercloud_strike_update(object, (uintptr_t)battle.battleState);
        break;
    default: /* past the end of the table: out of domain */
        break;
    }
}

/* battle_runObjectAction: object is in r5. Outputs are unchanged. */
Next battle_runObjectAction(void) {
    u32 object = R5;
    run_object_action_battle_runObjectAction(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_thundercloudStrikeUpdate ── */
PanelPos_object_thundercloudNextPanelStep thundercloud_next_panel_step(BattleObject *obj);
highlight_result highlight_panel(u32 panel, u32 arg1);
thunderbolt_spawn_result spawn_thunderbolt_object(u32 panel_x, u32 panel_y, u32 element, u32 spawn_arg3, u32 spawn_arg4,
                                                  BattleObject *source, BattleObject *source_address, u32 damage);

enum {
    WINDUP_EXTRA_FRAMES = 0x1E,  /* added to the object's delay to form the countdown */
    STRIKE_FRAMES_LEFT = 0x1E,   /* countdown value at which the Thunderbolt is spawned */
    PANEL_BLINK_FRAME_BIT = 0x4, /* the panel is highlighted while this frame counter bit is clear */
    MAX_STRIKES = 6,             /* the cloud is destroyed after this many strikes */
    HIGHLIGHT_SPAWN_ARG3 = 1     /* what the panel highlight leaves for the spawn's fourth argument */
};

/* Arm the strike on the first frame: start the wind-up timer, reset the frame
 * counter, and pick the next target panel when the second parameter (the
 * strike count) is not zero. */
static void thundercloud_arm_strike(BattleObject *obj) {
    obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
    obj->Timer = obj->Param1 + WINDUP_EXTRA_FRAMES;
    obj->Timer2 = 0;

    if (obj->Param2 == 0) {
        return;
    }

    PanelPos_object_thundercloudNextPanelStep next = thundercloud_next_panel_step(obj);
    obj->PanelX = next.panel_x;
    obj->PanelY = next.panel_y;
}

/* Fire the Thunderbolt at the current target panel. */
static void thundercloud_spawn_strike(BattleObject *obj, u32 spawn_arg3) {
    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;
    u32 element = obj->Element;
    u32 damage = obj->DamageAndStaminaDamageCounterDisabler;

    spawn_thunderbolt_object(panel_x, panel_y, element, spawn_arg3, 0, obj, obj, damage);
}

/* Per-frame update of a Thundercloud strike object.
 * The first phase arms the strike. Later frames blink the target panel, count
 * the wind-up down, and spawn the Thunderbolt when the countdown reaches its
 * strike frame. When the countdown runs out, the strike moves on, and after the
 * last strike the object is destroyed.
 * spawn_arg3 is a value left by the caller that is passed on to the spawn,
 * unless the panel highlight replaces it first. */
void object_thundercloud_strike_update(BattleObject *obj, u32 spawn_arg3) {
    if (obj->CurPhase == 0) {
        thundercloud_arm_strike(obj);
        return;
    }

    /* Frame counter; the target panel blinks with it */
    u32 frames = obj->Timer2 + 1;
    obj->Timer2 = frames;
    if ((frames & PANEL_BLINK_FRAME_BIT) == 0) {
        u32 panel_x = obj->PanelX;
        u32 panel_y = obj->PanelY;
        highlight_panel(panel_x, panel_y);
        spawn_arg3 = HIGHLIGHT_SPAWN_ARG3;
    }

    /* Countdown; reloaded here because the highlight call may have run */
    s32 countdown = obj->Timer - 1;
    obj->Timer = countdown;

    if (countdown == STRIKE_FRAMES_LEFT) {
        thundercloud_spawn_strike(obj, spawn_arg3);
        return;
    }

    if (countdown >= 0) {
        return;
    }

    /* Countdown finished: go to the next strike, or destroy after the last */
    u32 strikes = obj->Param2 + 1;
    obj->Param2 = strikes;
    if (strikes >= MAX_STRIKES) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    } else {
        obj->CurPhase = 0;
    }
}

/* object_thundercloudStrikeUpdate: r5 = object, r3 = passed on to the spawn -> r5 (unchanged).
 * The original keeps r4, r5 and r6 across its calls, so they are saved here and
 * restored on return. */
Next object_thundercloudStrikeUpdate(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    object_thundercloud_strike_update(G(BattleObject, R5), R3);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObjectWithCopiedProps ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

#define SPAWNED_OBJECT_TYPE4_ID 0x57

/* Spawn type-4 object 0x57 and copy the caller's properties into it: panel, element,
 * parent object, damage word, extra vars, and the parent's alliance/direction flip.
 * Returns the copied alliance/flip halfword, or panel_x if no object could be spawned. */
u32 spawn_object_with_copied_props(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                   BattleObject *parent, u32 damage, u32 extra_vars) {
    /* the panel Y, element and the two extra spawn values go to the spawn routine as they are */
    SpawnedBattleObject spawned = spawn_type4(SPAWNED_OBJECT_TYPE4_ID, panel_y, element, spawn_z, spawn_params);
    BattleObject *object = spawned.object;
    u32 alliance_and_flip;

    if (object == NULL) {
        return panel_x;
    }

    object->PanelX = panel_x;
    object->PanelY = panel_y;
    object->Element = element;
    object->RelatedObject1Ptr = parent;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->ExtraWord60 = extra_vars;

    alliance_and_flip = parent->AllianceAndDirectionFlip;
    object->AllianceAndDirectionFlip = alliance_and_flip;
    return alliance_and_flip;
}

Next battle_spawnObjectWithCopiedProps(void) {
    u32 element = R2;
    u32 parent = R5;
    spawn_object_with_copied_props(R0, R1, element, R3, R4, G(BattleObject, parent), R6, R7);
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── object_thundercloudNextPanelStep ── */
/* Thundercloud: step one panel toward its target, alternating axes.
 * Param3 records the axis moved last; a nonzero value makes the search
 * start on the X axis, else on the Y axis. Two axis checks at most. */

enum {
    LAST_STEP_X = 0, /* Param3: the last step was along the panel column */
    LAST_STEP_Y = 1, /* Param3: the last step was along the panel row */
    AXIS_COUNT = 2
};

/* One panel toward target: +1 if the target is higher, else -1. */
static u32 step_toward(u32 from, u32 target) {
    s32 direction;
    if (target > from) {
        direction = 1;
    } else {
        direction = -1;
    }
    return from + direction;
}

PanelPos_object_thundercloudNextPanelStep thundercloud_next_panel_step(BattleObject *obj) {
    PanelPos_object_thundercloudNextPanelStep next;
    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;
    BattleObject *target = obj->ExtraObject60;
    bool move_x_first = obj->Param3 != LAST_STEP_X;

    for (int attempt = 0; attempt < AXIS_COUNT; attempt++) {
        if (move_x_first) {
            u32 target_x = target->PanelX;
            if (target_x != panel_x) {
                obj->Param3 = LAST_STEP_X;
                next.panel_x = step_toward(panel_x, target_x);
                next.panel_y = panel_y;
                return next;
            }
            move_x_first = false;
        } else {
            u32 target_y = target->PanelY;
            if (target_y != panel_y) {
                obj->Param3 = LAST_STEP_Y;
                next.panel_x = panel_x;
                next.panel_y = step_toward(panel_y, target_y);
                return next;
            }
            move_x_first = true;
        }
    }

    /* Already on target in both axes: stay put. */
    next.panel_x = panel_x;
    next.panel_y = panel_y;
    return next;
}

/* object_thundercloudNextPanelStep: r5 = battle object -> r0 = PanelX, r1 = PanelY */
Next object_thundercloudNextPanelStep(void) {
    PanelPos_object_thundercloudNextPanelStep next = thundercloud_next_panel_step(G(BattleObject, R5));
    R0 = next.panel_x;
    R1 = next.panel_y;
    RETURN_TO_CALLER();
}

/* ── t4_0x58_80E6F88 ── */
/* the handlers of off_80E6F9C (typed functions, called directly) */
void object_timefreeze_begin(BattleObject *obj);
void run_current_action_handler_battleObject_dispatchDimScreenAction_80E6FA8(BattleObject *battle_object);
u32 end_time_freeze(BattleObject *obj);
/* Run the current step of the time freeze for this battle object:
 * object_timefreezeBegin, battleObject_dispatchDimScreenAction_80E6FA8 or object_timefreezeEnd.
 * CurState is already a byte offset into the handler table (0, 4, 8). */
static void update_time_freeze_t4_0x58_80E6F88(BattleObject *obj) {
    u32 state = obj->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        object_timefreeze_begin(obj);
        break;
    case CUR_STATE_UPDATE:
        run_current_action_handler_battleObject_dispatchDimScreenAction_80E6FA8(obj);
        break;
    case CUR_STATE_DESTROY:
        end_time_freeze(obj);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x4903b500) */
        break;
    }
}

/* t4_0x58_80E6F88(r5 = battle object); outputs are whatever the state handler leaves */
Next t4_0x58_80E6F88(void) {
    update_time_freeze_t4_0x58_80E6F88(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchDimScreenAction_80E6FA8 ── */
void update_dim_screen(BattleObject *obj);
void chip_name_dispatch(BattleObject *obj);
void tick_battle_object_phase_sub_80E6FCC(BattleObject *object, u32 spawnParams);
u32 undim_battle_object(BattleObject *object);

/* Steps of the dim-screen sequence, as byte offsets into the handler table (the values CurAction takes). */
enum {
    ACTION_DIM_SCREEN_battleObject_dispatchDimScreenAction_80E6FA8 = 0x0,
    ACTION_DRAW_CHIP_NAME_battleObject_dispatchDimScreenAction_80E6FA8 = 0x4,
    ACTION_SPAWN_TIMED_CHILD = 0x8,
    ACTION_UNDIM_SCREEN_battleObject_dispatchDimScreenAction_80E6FA8 = 0xC,
};

/* Runs the handler for the battle object's current action.
 * Returns the object's address, or what the undim step leaves in its place. */
static u32 dispatch_dim_screen_action(BattleObject *battle_object, u32 object_address, u32 spawn_params) {
    u32 object_after = object_address;

    switch (battle_object->CurAction) {
    case ACTION_DIM_SCREEN_battleObject_dispatchDimScreenAction_80E6FA8:
        update_dim_screen(battle_object);
        break;
    case ACTION_DRAW_CHIP_NAME_battleObject_dispatchDimScreenAction_80E6FA8:
        chip_name_dispatch(battle_object);
        break;
    case ACTION_SPAWN_TIMED_CHILD:
        tick_battle_object_phase_sub_80E6FCC(battle_object, spawn_params);
        break;
    case ACTION_UNDIM_SCREEN_battleObject_dispatchDimScreenAction_80E6FA8:
        object_after = undim_battle_object(battle_object);
        break;
    default:
        /* outside the handler table: not a valid action */
        break;
    }
    return object_after;
}

/* Runs the handler for the battle object's current action.
 * This form has no spawn parameters to hand to the timed child step, so it passes 0;
 * a caller that has them needs the full dispatch. */
void run_current_action_handler_battleObject_dispatchDimScreenAction_80E6FA8(BattleObject *battle_object) {
    dispatch_dim_screen_action(battle_object, 0, 0);
}

/* battleObject_dispatchDimScreenAction_80E6FA8(r5 = battle object, r4 = spawn parameters): runs the current
 * action's handler and returns to the caller with LR as it was on entry. */
Next battleObject_dispatchDimScreenAction_80E6FA8(void) {
    u32 caller_lr = LR;
    R5 = dispatch_dim_screen_action(G(BattleObject, R5), R5, R4);
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnTimedChild_80E6FCC ── */
void spawn_panel_object_battleObject_spawnChildAtPanel_80B8BA0(u32 panel_x, u32 panel_y, u32 element, u32 z, u32 params,
                                                               BattleObject *parent, u32 damage, u8 *alive_flag);

/* The damage word handed on to the spawned child: the object's damage word plus its saved Z. */
static u32 child_damage_word_sub_80E6FCC(const BattleObject *object) {
    return object->DamageAndStaminaDamageCounterDisabler + object->Z16Save;
}

/* One tick of a battle object's phase. On the first tick of a phase it starts the
 * 120-frame timer and spawns the child at the object's panel; every tick it counts
 * the timer down, and when it runs out it moves the object to action 0xC and clears
 * its phase. */
void tick_battle_object_phase_sub_80E6FCC(BattleObject *object, u32 spawnParams) {
    /* First tick of this phase: start the timer and spawn the child at the panel. */
    if (object->PhaseInitialized == 0) {
        object->Timer = BATTLE_OBJECT_TIMER_TWO_SECOND_WAIT;

        spawn_panel_object_battleObject_spawnChildAtPanel_80B8BA0(
            object->PanelX, object->PanelY, object->Element, object->Z16Save, spawnParams, object->RelatedObject1Ptr,
            child_damage_word_sub_80E6FCC(object), &object->Param2);

        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Count the timer down; once it has expired, go to action 0xC and clear the phase. */
    if (object->Timer-- == 0) {
        object->CurAction = CUR_ACTION_WAIT_TIMER;
        object->CurPhaseAndPhaseInitialized = 0;
    }
}

Next battleObject_spawnTimedChild_80E6FCC(void) {
    u32 r5 = R5, r6 = R6, r7 = R7;
    tick_battle_object_phase_sub_80E6FCC(G(BattleObject, R5), R4);
    R5 = r5, R6 = r6, R7 = r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnType4LinkedCopy_80E7008 ── */
/* Type 4 object kind spawned by this routine. */
enum { LINKED_COPY_TYPE4_INDEX = 0x58 };

SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Spawn type 4 object #0x58 on a panel, linked to `parent` and sharing its alliance,
 * with the given element, damage word and chip ID. */
LinkedCopySpawn spawn_linked_copy_battle_spawnType4LinkedCopy_80E7008(u32 panelX, u32 panelY, u32 element, u32 spawnZ,
                                                                      u32 spawnParams, BattleObject *parent, u32 damage,
                                                                      u32 chipId) {
    LinkedCopySpawn result;
    /* the spawn routine receives the panel Y and element in its first two coordinate arguments */
    SpawnedBattleObject spawned = spawn_type4(LINKED_COPY_TYPE4_INDEX, panelY, element, spawnZ, spawnParams);
    BattleObject *object = spawned.object;

    result.object = (uintptr_t)object;
    result.element = element;
    result.parent = (uintptr_t)parent;

    if (object != NULL) {
        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->RelatedObject1Ptr = parent;

        object->Alliance = parent->Alliance;

        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->ChipIDAndZ16Save = chipId;
    }
    return result;
}

/* battle_spawnType4LinkedCopy_80E7008(r0 = panel X, r1 = panel Y, r2 = element, r5 = parent object,
 *             r6 = damage word, r7 = chip ID) -> r0 = new object or 0 */
Next battle_spawnType4LinkedCopy_80E7008(void) {
    LinkedCopySpawn result =
        spawn_linked_copy_battle_spawnType4LinkedCopy_80E7008(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, R7);
    R0 = result.object;
    R3 = result.element;
    R5 = result.parent;
    RETURN_TO_CALLER();
}

/* ── t4_0x59_80E702C ── */
void object_timefreeze_begin(BattleObject *obj);
u32 exec_cur_action_state(BattleObject *object, u32 spawnParams);
u32 end_time_freeze(BattleObject *obj);

/* Time-freeze object update: run the handler for the object's current state
 * (begin the time freeze, execute the current action state, or end the time freeze).
 * Returns the object value the handler leaves behind; beginning the freeze keeps the one passed in. */
static u32 update_time_freeze_object_t4_0x59_80E702C(BattleObject *object, u32 objectValue, u32 spawnParams) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE: /* state begin time freeze */
        object_timefreeze_begin(object);
        break;
    case CUR_STATE_UPDATE:
        objectValue = exec_cur_action_state(object, spawnParams);
        break;
    case CUR_STATE_DESTROY:
        objectValue = end_time_freeze(object);
        break;
    default: /* past the end of the table: out of domain */
        break;
    }
    return objectValue;
}

/* t4_0x59_80E702C(r5 = battle object) -> r5 as the state's handler leaves it */
Next t4_0x59_80E702C(void) {
    R5 = update_time_freeze_object_t4_0x59_80E702C(G(BattleObject, R5), R5, R4);
    RETURN_TO_CALLER();
}

/* ── object_execCurActionState ── */
/* the handlers of off_80E7060 (typed functions, called directly) */
void update_dim_screen(BattleObject *obj);
void chip_name_dispatch(BattleObject *obj);
void spawn_linked_copy_if_ready(BattleObject *obj, u32 spawnParams);
u32 undim_battle_object(BattleObject *object);
/* Selectors of off_80E7060 (a byte offset; the ROM words, in order: 0x0800b94d, 0x0800b9b1, 0x080e7071, 0x0800bc89). */
enum {
    RUN_OBJECT_DIM_SCREEN_object_execCurActionState = 0,
    RUN_OBJECT_DRAW_CHIP_NAME_object_execCurActionState = 4,
    RUN_BATTLE_OBJECT_SPAWN_LINKED_COPY_ONCE_80E7070 = 8,
    RUN_OBJECT_UNDIM_SCREEN_object_execCurActionState = 12,
};

/* Run this frame's step of the object's current action: dim the screen, draw the
 * chip name, run the middle step, or undim the screen. CurAction is stored as a byte
 * offset into the handler table (0, 4, 8, 12). */
u32 exec_cur_action_state(BattleObject *object, u32 spawnParams) {
    u32 actionOffset = object->CurAction;
    /* ROM table of action handler addresses, indexed by the action's byte offset */

    switch (actionOffset) {
    case RUN_OBJECT_DIM_SCREEN_object_execCurActionState:
        update_dim_screen(object);
        return (uintptr_t)object;
    case RUN_OBJECT_DRAW_CHIP_NAME_object_execCurActionState:
        chip_name_dispatch(object);
        return (uintptr_t)object;
    case RUN_BATTLE_OBJECT_SPAWN_LINKED_COPY_ONCE_80E7070:
        spawn_linked_copy_if_ready(object, spawnParams);
        return (uintptr_t)object;
    case RUN_OBJECT_UNDIM_SCREEN_object_execCurActionState:
        return undim_battle_object(object);
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b5d0) */
        return (uintptr_t)object;
    }
}

/* object_execCurActionState(the battle object in R5); registers and flags are left as
 * the action handler returns them. */
Next object_execCurActionState(void) {
    R5 = exec_cur_action_state(G(BattleObject, R5), R4);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnLinkedCopyOnce_80E7070 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
LinkedCopyRegs spawn_linked_copy_battle_spawnType13LinkedCopy(u32 panelX, u32 panelY, u32 element, u32 spawnZ,
                                                              u32 spawnParams, BattleObject *parent, u32 damage,
                                                              u8 *copyAlivePtr);
/* generated wrapper: battle_spawnType13LinkedCopy calls its typed function spawn_linked_copy_battle_spawnType13LinkedCopy directly (C values, no guest registers) */
static inline void call_battle_spawnType13LinkedCopy(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                                     BattleObject *parent, u32 damage, u8 *copyAlivePtr) {
    spawn_linked_copy_battle_spawnType13LinkedCopy(panelX, panelY, element, spawnZ, spawnParams, parent, damage,
                                                   copyAlivePtr);
}

/* Spawn the linked copy of a battle object once (while its PhaseInitialized is 0), then, if its Param2
 * is 0, reset its action and phase. */
void spawn_linked_copy_if_ready(BattleObject *obj, u32 spawnParams) {
    if (obj->PhaseInitialized == 0) {
        /* The spawn arguments are all read from the object before the call. */
        u32 z16 = obj->Z16Save;

        call_battle_spawnType13LinkedCopy(obj->PanelX, obj->PanelY, obj->Element, z16, spawnParams,
                                          obj->RelatedObject1Ptr, obj->DamageAndStaminaDamageCounterDisabler + z16,
                                          &obj->Param2);

        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    if (obj->Param2 == 0) {
        /* Param2 is 0: reset the action and the phase. */
        obj->CurAction = CUR_ACTION_WAIT_TIMER;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

/* The spawn call's arguments overlap values this function must preserve, so they are saved on
 * entry and written back before returning. */
Next battleObject_spawnLinkedCopyOnce_80E7070(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    spawn_linked_copy_if_ready(G(BattleObject, R5), R4);
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject59 ── */

SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    CHILD_OBJECT_TYPE4_INDEX = 0x59 /* which type 4 object this function spawns */
};

/* Spawn type 4 object #0x59 on a panel, linked to the object that created it. The new object inherits
 * the parent's alliance and is given its damage and chip ID words. */
SpawnObject59Result spawn_object59(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                   BattleObject *parent, u32 damage, u32 chipId) {
    SpawnedBattleObject spawned = spawn_type4(CHILD_OBJECT_TYPE4_INDEX, panelY, element, spawnZ, spawnParams);
    SpawnObject59Result result = {(uintptr_t)spawned.object, element, (uintptr_t)parent};

    if (spawned.object != NULL) {

        BattleObject *object = spawned.object;

        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->RelatedObject1Ptr = parent;

        object->Alliance = parent->Alliance;

        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->ChipIDAndZ16Save = chipId;
    }
    return result;
}

/* battle_spawnObject59(r0 = panel X, r1 = panel Y, r2 = element, r3/r4 = spawn arguments, r5 = parent,
 * r6 = damage, r7 = chip ID) -> r0 = object, 0 if none. */
Next battle_spawnObject59(void) {
    SpawnObject59Result result = spawn_object59(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, R7);
    R0 = result.object;
    R3 = result.element;
    R5 = result.parent;
    RETURN_TO_CALLER();
}

/* ── t4_0x5a_80E70C8 ── */
u32 battle_restore_base_sprite(BattleObject *obj);
void sub_80E7142_step(BattleObject *self);
UnscalableResult release_battle_object_memory(BattleObject *obj);
void update_paused_object_sprite(BattleObject *obj);
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);

/* Run the object's current-state handler. */
static void run_object_state_t4_0x5a_80E70C8(BattleObject *obj) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        battle_restore_base_sprite(obj);
        break;
    case CUR_STATE_UPDATE: /* state mirror related and flinch */
        sub_80E7142_step(obj);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(obj);
        break;
    default:
        break; /* no such state in the table */
    }
}

/* Run the state handler before checking whether time stop affects the sprite. */
static void battle_object_step_t4_0x5a_80E70C8(BattleObject *obj) {
    run_object_state_t4_0x5a_80E70C8(obj);

    if (obj->Param1 == 0) {
        update_paused_object_sprite(obj);
    } else {
        update_sprite_timestop_object_updateSpriteTimestop((ObjectHeader *)obj, (const ObjectHeader *)obj, obj);
    }
}

/* t4_0x5a_80E70C8(r5 = object) -> r5 (r8-r12 left by the state handler) */
Next t4_0x5a_80E70C8(void) {
    u32 object = R5;
    battle_object_step_t4_0x5a_80E70C8(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_restoreBaseSprite ── */
enum { BASE_SPRITE_LOAD_FLAGS = 0x80, BASE_SPRITE_CATEGORY = 8, BASE_SPRITE_INDEX = 0xF, BASE_SPRITE_ANIMATION = 8 };
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline void call_sprite_load_battle_restoreBaseSprite(u32 flags2, u32 category, u32 index,
                                                             ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_battle_restoreBaseSprite(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battle_restoreBaseSprite(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battle_restoreBaseSprite(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battle_restoreBaseSprite(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battle_restoreBaseSprite(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_battle_restoreBaseSprite(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

/*
 * battle_restoreBaseSprite (0x080e70f8)
 *
 * Put a battle object back onto its base (idle) sprite: take over the position
 * of the related object, reload the base graphics/animation, reapply palette
 * and flip, and switch the object's state machine back to the normal update
 * state.
 *
 * Returns the object it was given.
 */
u32 battle_restore_base_sprite(BattleObject *obj) {
    /* Copy the related object's coordinates onto this object. All three are
     * read before any is written, in case the two objects overlap. */
    BattleObject *related = obj->RelatedObject1Ptr;
    u32 x = related->XCoord;
    u32 y = related->YCoord;
    u32 z = related->ZCoord;
    obj->XCoord = x;
    obj->YCoord = y;
    obj->ZCoord = z;

    /* Reload the base sprite graphics and its frames. */
    call_sprite_load_battle_restoreBaseSprite(BASE_SPRITE_LOAD_FLAGS, BASE_SPRITE_CATEGORY, BASE_SPRITE_INDEX,
                                              (ObjectHeader *)obj);
    call_sprite_loadAnimationData_battle_restoreBaseSprite((ObjectHeader *)obj);
    call_sprite_noShadow_battle_restoreBaseSprite((ObjectHeader *)obj);

    /* Show the object again. */
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* Restart the base animation and load its frame data. */
    obj->CurAnim = CUR_ANIM_READY;
    obj->CurAnimCopy = BATTLE_OBJ_ANIM_BASE_SPRITE;
    call_sprite_setAnimation_battle_restoreBaseSprite(BASE_SPRITE_ANIMATION, (ObjectHeader *)obj);
    call_sprite_loadAnimationData_battle_restoreBaseSprite((ObjectHeader *)obj);

    /* Back to palette 0, then reapply whatever flip the object currently has. */
    call_sprite_setPalette_battle_restoreBaseSprite(0, (ObjectHeader *)obj);
    call_sprite_setFlip_battle_restoreBaseSprite(call_object_getFlip_battle_restoreBaseSprite(obj), (uintptr_t)obj);

    /* Hand control back to the normal per-frame update state. */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    return (uintptr_t)obj;
}

Next battle_restoreBaseSprite(void) {
    R5 = battle_restore_base_sprite(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectMirrorRelatedAndFlinchStep_80E7142 ── */

BattleOverResult check_battle_over(void);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline u32 call_battle_isBattleOver(void) {
    return check_battle_over().result;
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

void flinch_step(BattleObject *obj);
/* generated wrapper: battle_objectFlinchStep calls its typed function flinch_step directly (C values, no guest registers) */
static inline void call_battle_objectFlinchStep(BattleObject *obj) {
    flinch_step(obj);
}

/* Battle object per-tick step: when the battle is over the object is switched to
 * the destroy state; otherwise it mirrors three words from its related object
 * and then performs a flinch step, unless the related object's current action
 * says otherwise and time is stopped. */

/* r5 = object pointer, r10 = battle context (used by the callees). */
void sub_80E7142_step(BattleObject *self) {
    if (call_battle_isBattleOver() == 0) {
        BattleObject *related = self->RelatedObject1Ptr;

        /* Copy the related object's fields at +0x34..+0x3F onto this object. */
        u32 w0 = related->XCoord;
        u32 w1 = related->YCoord;
        u32 w2 = related->ZCoord;
        self->XCoord = w0;
        self->YCoord = w1;
        self->ZCoord = w2;

        /* A nonzero Param1 means the object must flinch this tick. */
        if (self->Param1 == 0) {
            u32 action = related->CurAction;
            if (action == CUR_ACTION_STEP_TOWARD) {
                /* Action 0xA only flinches when time is not stopped;
                 * battle_isTimeStop leaves Z set when time is stopped. */
                if (!call_battle_isTimeStop()) {
                    return;
                }
            } else {
                /* Any other related action destroys this object. */
                self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
                return;
            }
        }

        call_battle_objectFlinchStep(self);
        return;
    }

    /* Battle already over: destroy this object. */
    self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battle_objectMirrorRelatedAndFlinchStep_80E7142(r5 = object, r10 = battle context) -> no outputs */
Next battle_objectMirrorRelatedAndFlinchStep_80E7142(void) {
    sub_80E7142_step(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectFlinchStep ── */
/* Advance a battle object's flinch state machine:
 *  - if it is already finishing the flinch (action 8), do nothing;
 *  - if it is not yet flinching (action != 4), start the flinch pose
 *    (action 4) with a 15-frame timer;
 *  - count the timer down each frame, and once it reaches zero switch to
 *    the recovery animation (anim 9) and end the flinch (action 8). */
void flinch_step(BattleObject *obj) {
    u32 action = obj->CurAction;

    if (action == CUR_ACTION_DELAY_WAIT) {
        return; /* flinch already finished */
    }

    if (action != CUR_ACTION_WAIT_ANIM) {
        /* Enter the flinch pose and start its timer. */
        obj->CurAction = CUR_ACTION_WAIT_ANIM;
        obj->Timer = BATTLE_OBJECT_TIMER_FIFTEEN_FRAME_WAIT;
    }

    /* Tick the timer; keep flinching while it is still positive. */
    if (--obj->Timer == 0) {
        /* Timer expired: play the recovery animation and end the flinch. */
        obj->CurAnim = CUR_ANIM_WINDUP;
        obj->CurAction = CUR_ACTION_DELAY_WAIT;
    }
}

/* battle_objectFlinchStep(r5 = battle object) -> nothing */
Next battle_objectFlinchStep(void) {
    flinch_step(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnRelatedType4Object ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Spawn a type-4 object (type id 0x5A) and link it to the related object. On success, the new object's
 * RelatedObject1Ptr points at `related`, and its AllianceAndDirectionFlip copies the related object's
 * value. */
#define SPAWN_TYPE_RELATED_TYPE4 0x5A

SpawnedBattleObject spawn_and_link_battle_spawnRelatedType4Object(u32 x, u32 y, u32 z, u32 params,
                                                                  BattleObject *related) {
    SpawnedBattleObject spawned = spawn_type4(SPAWN_TYPE_RELATED_TYPE4, x, y, z, params);

    /* Only link when the spawn actually produced an object. */
    if (spawned.object != NULL) {
        spawned.object->RelatedObject1Ptr = related;
        spawned.object->AllianceAndDirectionFlip = related->AllianceAndDirectionFlip;
    }
    return spawned;
}

spawn_related_regs spawn_related_type4_object(u32 x, u32 y, u32 z, u32 params, BattleObject *related) {
    BattleObject *object = spawn_and_link_battle_spawnRelatedType4Object(x, y, z, params, related).object;

    return (spawn_related_regs){.object = (uintptr_t)object, .related = related};
}

Next battle_spawnRelatedType4Object(void) {
    BattleObject *related = G(BattleObject, R5);
    SpawnedBattleObject spawned = spawn_and_link_battle_spawnRelatedType4Object(R1, R2, R3, R4, related);
    R0 = (u32)(uintptr_t)spawned.object;
    R5 = (u32)(uintptr_t)related;
    RETURN_TO_CALLER();
}

/* ── battle_markObjectDead_80E71B8 ── */
/* Flag a battle object as destroyed by putting it in the destroy state.
 * A NULL object is left alone, and the caller's unchanged value is returned;
 * otherwise the state that was stored is returned. */
u32 mark_object_destroyed_battle_markObjectDead_80E71B8(BattleObject *object, u32 unchanged_value) {
    if (object == NULL) {
        return unchanged_value; /* NULL pointer: nothing to write */
    }
    /* one word store: sets the current state and clears the three state bytes after it */
    *(u32 *)&object->CurState = CUR_STATE_DESTROY;
    return CUR_STATE_DESTROY;
}

Next battle_markObjectDead_80E71B8(void) {
    mark_object_destroyed_battle_markObjectDead_80E71B8(G(BattleObject, R0), R1);
    RETURN_TO_CALLER();
}

/* ── t4_0x5b_80E71C4 ── */
void object_timefreeze_begin(BattleObject *obj);
u32 run_dim_screen_action_sub_80E71E4(BattleObject *object, u32 spawnParams);
u32 end_time_freeze(BattleObject *obj);

/* Run the current step of this time-freeze attack object:
 * begin the time freeze, perform the attack, then end the time freeze.
 * Returns the object address left by the step's handler. */
static u32 update_timefreeze_attack(BattleObject *object, u32 object_address, u32 spawn_params) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE: /* state begin time freeze */
        object_timefreeze_begin(object);
        break;
    case CUR_STATE_UPDATE:
        object_address = run_dim_screen_action_sub_80E71E4(object, spawn_params);
        break;
    case CUR_STATE_DESTROY:
        object_address = end_time_freeze(object);
        break;
    default: /* no handler: outside the state table */
        break;
    }
    return object_address;
}

/* t4_0x5b_80E71C4(r5 = battle object, r4 = spawn parameters) -> r5 */
Next t4_0x5b_80E71C4(void) {
    R5 = update_timefreeze_attack(G(BattleObject, R5), R5, R4);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchFreezeStateAction_80E71E4 ── */
/* the handlers of off_80E71F8 (typed functions, called directly) */
void update_dim_screen(BattleObject *obj);
void chip_name_dispatch(BattleObject *obj);
void update_spawn_linked_type14(BattleObject *object, u32 spawnParams);
u32 undim_battle_object(BattleObject *object);
/* Selectors of off_80E71F8 (a byte offset; the ROM words, in order: 0x0800b94d, 0x0800b9b1, 0x080e7209, 0x0800bc89). */
enum {
    RUN_OBJECT_DIM_SCREEN_80E71E4 = 0,
    RUN_OBJECT_DRAW_CHIP_NAME_80E71E4 = 4,
    RUN_BATTLE_UPDATE_SPAWN_LINKED_TYPE14 = 8,
    RUN_OBJECT_UNDIM_SCREEN_80E71E4 = 12,
};

/* Run the current step of the screen-dimming chip sequence for this object:
 * dim the screen, draw the chip name, update the spawned linked object, then undim.
 * CurAction is a byte offset into the handler table. */
u32 run_dim_screen_action_sub_80E71E4(BattleObject *object, u32 spawnParams) {
    u32 action = object->CurAction;
    /* ROM word table of step handler addresses, indexed by the action offset */

    switch (action) {
    case RUN_OBJECT_DIM_SCREEN_80E71E4:
        update_dim_screen(object);
        return (uintptr_t)object;
    case RUN_OBJECT_DRAW_CHIP_NAME_80E71E4:
        chip_name_dispatch(object);
        return (uintptr_t)object;
    case RUN_BATTLE_UPDATE_SPAWN_LINKED_TYPE14:
        update_spawn_linked_type14(object, spawnParams);
        return (uintptr_t)object;
    case RUN_OBJECT_UNDIM_SCREEN_80E71E4:
        return undim_battle_object(object);
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b5d0) */
        return (uintptr_t)object;
    }
}

/* battleObject_dispatchFreezeStateAction_80E71E4(r5 = battle object) */
Next battleObject_dispatchFreezeStateAction_80E71E4(void) {
    R5 = run_dim_screen_action_sub_80E71E4(G(BattleObject, R5), R4);
    RETURN_TO_CALLER();
}

/* ── battle_updateSpawnLinkedType14 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpawnLinkedType14Result spawn_linked_type14(u32 panelX, u32 panelY, u32 element, u32 z, u32 params,
                                            BattleObject *parent, u32 damage, u8 *extraVars);
/* generated wrapper: battle_spawnLinkedType14 calls its typed function spawn_linked_type14 directly (C values, no guest registers) */
static inline void call_battle_spawnLinkedType14(u32 panelX, u32 panelY, u32 element, u32 z, u32 params,
                                                 BattleObject *parent, u32 damage, u8 *extraVars) {
    spawn_linked_type14(panelX, panelY, element, z, params, parent, damage, extraVars);
}

enum {
    SPAWNER_FINISHED_ACTION = 0x0C /* action set once Param2 has reached 0 */
};

/* On the first frame, spawn the linked type 14 object on this object's panel. After that, wait for
 * Param2 to reach 0, then move on to the finishing action. spawnParams is only handed through to
 * the spawn routine. */
void update_spawn_linked_type14(BattleObject *object, u32 spawnParams) {
    if (object->PhaseInitialized == 0) {
        u32 panelX = object->PanelX;
        u32 panelY = object->PanelY;
        u32 element = object->Element;
        u32 damage = object->DamageAndStaminaDamageCounterDisabler;
        u32 z16Save = object->Z16Save;
        u8 *linkByte = &object->Param2;
        BattleObject *relatedObject = object->RelatedObject1Ptr;

        /* The value saved in Z16Save is added on top of the damage word. */
        call_battle_spawnLinkedType14(panelX, panelY, element, z16Save, spawnParams, relatedObject, damage + z16Save,
                                      linkByte);

        /* PhaseInitialized once the linked object has been spawned */
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    u32 param2 = object->Param2;
    if (param2 == 0) {
        object->CurAction = SPAWNER_FINISHED_ACTION;
        /* Clears both CurPhase and PhaseInitialized. */
        object->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battle_updateSpawnLinkedType14(r4 = passed to the spawn, r5 = this object) */
Next battle_updateSpawnLinkedType14(void) {
    u32 object = R5, savedR6 = R6, savedR7 = R7;
    update_spawn_linked_type14(G(BattleObject, object), R4);
    /* The spawn call takes arguments in r5-r7; the original restores all three. */
    R5 = object;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObj5bWithChipFields ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

#define OBJ5B_SPAWN_ID 0x5B

/* Spawn type-4 object 0x5B for a battle chip and fill in its panel, element,
 * owner, damage and chip ID. The object inherits its owner's alliance.
 * z and params are passed through to the spawner untouched. */
SpawnObj5bResult spawn_obj5b_with_chip_fields(u32 panelX, u32 panelY, u32 element, u32 z, u32 params,
                                              BattleObject *owner, u32 damage, u32 chipId) {
    SpawnedBattleObject spawned = spawn_type4(OBJ5B_SPAWN_ID, panelY, element, z, params);
    SpawnObj5bResult result;

    result.object = (uintptr_t)spawned.object;
    result.element = element;
    result.owner = owner;

    if (spawned.object != NULL) {
        BattleObject *object = spawned.object;

        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->RelatedObject1Ptr = owner;
        object->Alliance = owner->Alliance;
        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->ChipIDAndZ16Save = chipId;
    }
    return result;
}

Next battle_spawnObj5bWithChipFields(void) {
    SpawnObj5bResult result = spawn_obj5b_with_chip_fields(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, R7);
    R0 = result.object;
    R3 = result.element;
    R5 = (u32)(uintptr_t)result.owner;
    RETURN_TO_CALLER();
}

/* ── t4_0x5c_80E7260 ── */
void object_timefreeze_begin(BattleObject *obj);
void run_freeze_step(BattleObject *object);
u32 end_time_freeze(BattleObject *obj);

/* Run the time freeze step of the object's state: begin the freeze, run its effect, or end it.
 * `object_address` holds the object's address; ending the freeze stores the address it hands back there. */
static void run_timefreeze_state_t4_0x5c_80E7260(BattleObject *obj, u32 *object_address) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        object_timefreeze_begin(obj);
        break;
    case CUR_STATE_UPDATE:
        run_freeze_step(obj);
        break;
    case CUR_STATE_DESTROY:
        *object_address = end_time_freeze(obj);
        break;
    default:
        /* the game has no handler for any other state */
        break;
    }
}

/* t4_0x5c_80E7260(r5 = battle object) */
Next t4_0x5c_80E7260(void) {
    run_timefreeze_state_t4_0x5c_80E7260(G(BattleObject, R5), &R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchFreezeStateVariant_80E7280 ── */
void update_dim_screen(BattleObject *obj);
void chip_name_dispatch(BattleObject *obj);
void run_hp_sync_phase(BattleObject *obj);
u32 undim_battle_object(BattleObject *object);

/* Run the handler of the object's action during its time freeze: dim the screen, draw the chip name, act, undim. */
void run_freeze_step(BattleObject *object) {
    switch (object->CurAction) {
    case FREEZE_ACTION_DIM_SCREEN:
        update_dim_screen(object);
        break;
    case FREEZE_ACTION_DRAW_CHIP_NAME:
        chip_name_dispatch(object);
        break;
    case FREEZE_ACTION_SYNC_HP:
        run_hp_sync_phase(object);
        break;
    case FREEZE_ACTION_UNDIM_SCREEN:
        undim_battle_object(object);
        break;
    default:
        /* the game has no handler for any other action */
        break;
    }
}

/* battleObject_dispatchFreezeStateVariant_80E7280(r5 = battle object) */
Next battleObject_dispatchFreezeStateVariant_80E7280(void) {
    run_freeze_step(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchPhase_80E72A4 ── */
void start_hp_sync(BattleObject *controller);
void tick_hp_sync_wait(BattleObject *obj);
void update_tracked_hp_gauges(BattleObject *controller);
void tick_hp_sync_end(BattleObject *object);

/* Give the opponents the HP of the one that is hit: find it, wait, show the gauges and copy the HP, wait again. */
void run_hp_sync_phase(BattleObject *obj) {
    switch (obj->CurPhase) {
    case HP_SYNC_PHASE_FIND_TARGET:
        start_hp_sync(obj);
        break;
    case HP_SYNC_PHASE_WAIT:
        tick_hp_sync_wait(obj);
        break;
    case HP_SYNC_PHASE_SHOW_GAUGES:
        update_tracked_hp_gauges(obj);
        break;
    case HP_SYNC_PHASE_END:
        tick_hp_sync_end(obj);
        break;
    default:
        /* the game has no handler for any other phase */
        break;
    }
}

/* battleObject_dispatchPhase_80E72A4(r5 = battle object) */
Next battleObject_dispatchPhase_80E72A4(void) {
    run_hp_sync_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_targetActorTwoColumnsAhead_80E72C8 ── */
u32 get_battle_effects_GetBattleEffects(void);
FrontDirection front_direction_of(BattleObject *obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
SpawnedBattleObject spawn_type4_object_60(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
PanelActorSearch find_actor_with_collision_on_panel(u32 panel_x, u32 panel_y, u32 alliance);
ArmPositionValues lookup_arm_position(u32 arm_id, u32 unchanged_unk_04);
IndexedBytePair get_indexed_signed_byte_pair(u32 tableOffset, u32 rowIndex, u32 index, u32 preservedValue);
void tick_hp_gauges(BattleObject *controller);

enum {
    HP_SYNC_BLOCKING_EFFECTS = 9, /* battle effects in which the chip does nothing */
    HP_SYNC_COLUMNS_AHEAD = 2,
    HP_SYNC_MARKER_PARAMS = 0x50,
    SOUND_HP_SYNC_START = 0xBD,
    FIRST_SHARED_HP_NAME = 0x49, /* navis with these name IDs are left out */
    LAST_SHARED_HP_NAME = 0x4E,
    HP_SYNC_MARKER_POSITION = 0x1B, /* index of the marker's offset in the target's table of positions */
    HP_SYNC_MARKER_DELAY = 20,
    FIXED_POINT_SHIFT_80E72C8 = 16,
};

static bool can_share_hp(const BattleObject *actor) {
    return actor->NameID < FIRST_SHARED_HP_NAME || actor->NameID > LAST_SHARED_HP_NAME;
}

/* Put the marker on the target. */
static void move_marker_to_target(BattleObject *controller, BattleObject *marker, const BattleObject *target) {
    if (marker == NULL) {
        return; /* no object slot was free; the original writes to address 0x34 then */
    }
    ArmPositionValues arm = lookup_arm_position(target->NameID, 0);
    IndexedBytePair offset = get_indexed_signed_byte_pair(arm.x, arm.y, HP_SYNC_MARKER_POSITION, 0);

    marker->XCoord =
        target->XCoord - (offset.first << FIXED_POINT_SHIFT_80E72C8) * front_direction_of(controller).facing_multiplier;
    marker->YCoord = target->YCoord;
    marker->ZCoord = target->ZCoord + (offset.second << FIXED_POINT_SHIFT_80E72C8);
}

/* Note the other opponents that are alive, and return how many there are. */
static u32 track_other_opponents(BattleObject *controller, const BattleObject *target) {
    BattleObject **tracked = &controller->ExtraObject64;
    BattleObject **opponents = (BattleObject **)eToolkit.BattleStatePtr->AliveOpponentActors;
    u32 count = 0;

    for (u32 i = 0; i < TRACKED_OPPONENTS; i++) {
        tracked[i] = NULL;
    }
    for (u32 i = 0; i < TRACKED_OPPONENTS; i++) {
        BattleObject *actor = opponents[i];
        if (actor != NULL && can_share_hp(actor) && actor != target) {
            tracked[count] = actor;
            count++;
        }
    }
    return count;
}

/* Put a marker two columns ahead. With a target there, note it and the opponents that will get its HP, and go on.
 * Without one, look again on the next frame, until the object's timer ends the action. */
void start_hp_sync(BattleObject *controller) {
    if (get_battle_effects_GetBattleEffects() & HP_SYNC_BLOCKING_EFFECTS) {
        tick_hp_gauges(controller);
        return;
    }

    u32 panel_x = front_direction_of(controller).facing_multiplier * HP_SYNC_COLUMNS_AHEAD + controller->PanelX;
    u32 panel_y = controller->PanelY;
    PanelPos_object_getCoordinatesForPanels position = panel_to_screen_coords(panel_x, panel_y);
    BattleObject *marker = spawn_type4_object_60(position.x, position.y, 0, HP_SYNC_MARKER_PARAMS).object;
    controller->ExtraObject74 = marker;
    play_sound_effect(SOUND_HP_SYNC_START, 0);

    BattleObject *target = find_actor_with_collision_on_panel(panel_x, panel_y, controller->Alliance).actor;
    if (target != NULL && can_share_hp(target)) {
        controller->ExtraObject60 = target;
        move_marker_to_target(controller, marker, target);
        if (track_other_opponents(controller, target) != 0) {
            controller->Timer = HP_SYNC_MARKER_DELAY;
            controller->CurPhaseAndPhaseInitialized = HP_SYNC_PHASE_WAIT;
            return;
        }
    }
    /* The original jumps into battle_updateTrackedHpGauges here and returns with a frame that is not its own. */
    tick_hp_gauges(controller);
}

/* battle_targetActorTwoColumnsAhead_80E72C8(r5 = battle object) */
Next battle_targetActorTwoColumnsAhead_80E72C8(void) {
    start_hp_sync(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_waitTimerThenAdvancePhase_80E7394 ── */
/* Count down the object's timer; when it runs out, show the gauges. */
void tick_hp_sync_wait(BattleObject *obj) {
    s32 time_left = obj->Timer - 1;

    obj->Timer = time_left;
    if (time_left < 0) {
        obj->CurPhaseAndPhaseInitialized = HP_SYNC_PHASE_SHOW_GAUGES;
    }
}

/* battleObject_waitTimerThenAdvancePhase_80E7394(r5 = battle object) */
Next battleObject_waitTimerThenAdvancePhase_80E7394(void) {
    tick_hp_sync_wait(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updateTrackedHpGauges ── */
GfxQueueResult_QueueEightWordAlignedGFXTransfer queue_eight_word_transfer(u32 src, u32 dest, u32 size);
ScreenProjection project_object_to_screen(Rec_draw_and_refresh_hp_gauges_position *object);
HpGaugeQueueValues queue_hp_gauge(u32 x, u32 y);

#define HP_GAUGE_TILES   ((const GfxTransferRequest *)(uintptr_t)A_byte_80E7438)
#define HP_GAUGE_PALETTE ((const GfxTransferRequest *)(uintptr_t)A_byte_80E7444)

enum {
    HP_GAUGE_TIME = 60,
    HP_SYNC_END_DELAY = 30,
    SOUND_HP_RAISED = 0x119,
    SOUND_HP_LOWERED = 0x11A,
};

/* Queue an HP gauge at the panel of each tracked opponent. */
static void draw_hp_gauges(BattleObject *controller) {
    BattleObject **tracked = &controller->ExtraObject64;

    for (u32 i = 0; i < TRACKED_OPPONENTS; i++) {
        BattleObject *actor = tracked[i];
        if (actor != NULL) {
            CollisionData *collision = actor->CollisionDataPtr;
            PanelPos_object_getCoordinatesForPanels panel =
                panel_to_screen_coords(collision->PanelX, collision->PanelY);
            Rec_draw_and_refresh_hp_gauges_position position = {
                .unk_00 = panel.x, .unk_04 = panel.y, .unk_08 = actor->ZCoord};
            ScreenProjection screen = project_object_to_screen(&position);
            queue_hp_gauge(screen.x, screen.y);
        }
    }
}

/* Give each tracked opponent the HP of the target, with a sound for up or down. */
static void copy_target_hp(BattleObject *controller) {
    BattleObject **tracked = &controller->ExtraObject64;

    for (u32 i = 0; i < TRACKED_OPPONENTS; i++) {
        BattleObject *actor = tracked[i];
        if (actor != NULL) {
            u32 new_hp = controller->ExtraObject60->HP;
            play_sound_effect(actor->HP < new_hp ? SOUND_HP_RAISED : SOUND_HP_LOWERED, actor->HP);
            actor->HP = new_hp;
        }
    }
}

/* Show the gauges for one frame. When the timer runs out, copy the HP and end the action after another wait. */
void tick_hp_gauges(BattleObject *controller) {
    draw_hp_gauges(controller);

    s32 time_left = controller->Timer - 1;
    controller->Timer = time_left;
    if (time_left < 0) {
        copy_target_hp(controller);
        controller->Timer = HP_SYNC_END_DELAY;
        controller->CurPhaseAndPhaseInitialized = HP_SYNC_PHASE_END;
    }
}

/* Queue the gauge's tiles and palette on the first frame, then show the gauges until the timer runs out. */
void update_tracked_hp_gauges(BattleObject *controller) {
    if (controller->PhaseInitialized == 0) {
        queue_eight_word_transfer(HP_GAUGE_TILES->source, HP_GAUGE_TILES->dest,
                                  (uintptr_t)HP_GAUGE_TILES->buffer_or_size);
        queue_eight_word_transfer(HP_GAUGE_PALETTE->source, HP_GAUGE_PALETTE->dest,
                                  (uintptr_t)HP_GAUGE_PALETTE->buffer_or_size);
        controller->Timer = HP_GAUGE_TIME;
        controller->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }
    tick_hp_gauges(controller);
}

/* battle_updateTrackedHpGauges(r5 = battle object) */
Next battle_updateTrackedHpGauges(void) {
    update_tracked_hp_gauges(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* The part after the first frame, entered with battle_updateTrackedHpGauges's frame: 12 bytes and {r4, r6, r7, lr}. */
#define HP_GAUGE_FRAME_LOCALS 12

Next loc_80E73C4(void) {
    tick_hp_gauges(G(BattleObject, R5));
    SP += HP_GAUGE_FRAME_LOCALS;
    RETURN_POP_FRAME((1 << 4) | (1 << 6) | (1 << 7));
}

/* ── battleObject_waitTimerThenSetAction_80E7450 ── */
/* Count down the object's timer; when it runs out, light the screen up again. */
void tick_hp_sync_end(BattleObject *object) {
    s32 time_left = object->Timer - 1;

    object->Timer = time_left;
    if (time_left < 0) {
        object->CurAction = FREEZE_ACTION_UNDIM_SCREEN;
        object->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battleObject_waitTimerThenSetAction_80E7450(r5 = battle object) */
Next battleObject_waitTimerThenSetAction_80E7450(void) {
    tick_hp_sync_end(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnPanelLinkedEffect_80E7464 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    PANEL_LINKED_EFFECT_OBJECT_INDEX = 0x5C /* type 4 object spawned by this function */
};

/* Spawn the panel-linked effect object on a panel as a child of `parent`. It takes the parent's
 * alliance and facing, and carries the given damage word and chip ID.
 * spawnZ and spawnParams are only forwarded to the spawner.
 * Returns the new object, or 0 if none could be spawned. */
BattleObject *spawn_panel_linked_effect(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                        BattleObject *parent, u32 damage, u32 chipId) {
    SpawnedBattleObject spawned = spawn_type4(PANEL_LINKED_EFFECT_OBJECT_INDEX, panelY, element, spawnZ, spawnParams);

    if (spawned.object != NULL) {
        BattleObject *object = spawned.object;

        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->RelatedObject1Ptr = parent;
        object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->ChipIDAndZ16Save = chipId;
    }
    return spawned.object;
}

/* battleObject_spawnPanelLinkedEffect_80E7464(r0 = panel X, r1 = panel Y, r2 = element, r5 = parent object,
 *             r6 = damage word, r7 = chip ID) -> r0 = new object, or 0 if none */
Next battleObject_spawnPanelLinkedEffect_80E7464(void) {
    u32 element = R2;
    u32 parent = R5;
    R0 = (u32)(uintptr_t)spawn_panel_linked_effect(R0, R1, element, R3, R4, G(BattleObject, parent), R6, R7);
    R3 = element;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── ifPanelFlagSetFindBattleActorWithCollisionOnPanelXY_80E7486 ── */
PanelQuery query_panel(u32 panelX, u32 panelY);
enum { PANEL_ACTOR_SLOTS = 8 /* room for the alive actors of both sides */ };

/* Find the alive battle actor whose collision is on panel (panel_x, panel_y), but only if the panel's flag for
 * ALLIANCE is set. */
PanelActorSearch find_actor_with_collision_on_panel(u32 panel_x, u32 panel_y, u32 alliance) {
    u32 wanted_panel = (panel_y << 8) + panel_x;
    u32 occupied_flag = byte_80E74C4[alliance];
    PanelQuery panel = query_panel(panel_x, panel_y);
    PanelActorSearch search = {NULL, occupied_flag, panel.checkedIndex};
    if ((panel.lookup.flags & occupied_flag) == 0) {
        return search;
    }
    BattleObject *const *slot = (BattleObject *const *)eToolkit.BattleStatePtr->AlivePlayerActors;
    for (u32 i = 0; i < PANEL_ACTOR_SLOTS; i++, slot++) {
        BattleObject *actor = *slot;
        if (actor == NULL) {
            continue;
        }
        const CollisionData *collision = actor->CollisionDataPtr;
        search.last_checked_value = (uintptr_t)collision;
        if (collision == NULL) {
            continue;
        }
        search.last_checked_value = collision->PanelXY;
        if (collision->PanelXY == wanted_panel) {
            search.actor = actor;
            break;
        }
    }
    search.slot = (uintptr_t)slot;
    return search;
}

/* ifPanelFlagSetFindBattleActorWithCollisionOnPanelXY_80E7486(r0 = panel X, r1 = panel Y, r2 = alliance)
 * -> r0 = actor or 0, r1, r2, r3 */
Next ifPanelFlagSetFindBattleActorWithCollisionOnPanelXY_80E7486(void) {
    PanelActorSearch search = find_actor_with_collision_on_panel(R0, R1, R2);
    R0 = (uintptr_t)search.actor;
    R1 = search.last_checked_value;
    R2 = A__object_getPanelDataOffset + 1; /* what the panel lookup leaves there */
    R3 = search.slot;
    RETURN_TO_CALLER();
}

/* ── t4_0x5d_80E74D4 ── */
/* the handlers of off_80E74E8 (typed functions, called directly) */
void object_timefreeze_begin(BattleObject *obj);
u32 dispatch_overlay(BattleObject *battleObject);
u32 end_time_freeze(BattleObject *obj);
static u32 update_t4_0x5d_80E74D4(BattleObject *object) {
    u32 state = object->CurState;
    switch (state) {
    case CUR_STATE_INITIALIZE:
        object_timefreeze_begin(object);
        return (uintptr_t)object;
    case CUR_STATE_UPDATE:
        return dispatch_overlay(object);
    case CUR_STATE_DESTROY:
        return end_time_freeze(object);
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x4903b500) */
        return (uintptr_t)object;
    }
}

/* t4_0x5d_80E74D4(r5 = object) -> handler's results (r5 r8 r9 r10 r11 r12 come from the handler) */
Next t4_0x5d_80E74D4(void) {
    R5 = update_t4_0x5d_80E74D4(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchScreenOverlay ── */
/* the handlers of off_80E7508 (typed functions, called directly) */
void update_dim_screen(BattleObject *obj);
void chip_name_dispatch(BattleObject *obj);
u32 hide_related_object_phase(BattleObject *obj);
u32 undim_battle_object(BattleObject *object);
/* battle_dispatchScreenOverlay: calls the screen-overlay handler selected by the
 * battle object's current action. The table is indexed by the raw action byte,
 * not a scaled index, so the lookup is kept exactly as the original does it.
 *
 * Input: the battle object. Returns nothing; the handler's own outputs remain. */

/* Selectors of off_80E7508 (a byte offset; the ROM words, in order: 0x0800b94d, 0x0800b9b1, 0x080e7519, 0x0800bc89). */
enum {
    RUN_OBJECT_DIM_SCREEN_battle_dispatchScreenOverlay = 0,
    RUN_OBJECT_DRAW_CHIP_NAME_battle_dispatchScreenOverlay = 4,
    RUN_BATTLE_HIDE_RELATED_OBJECT_PHASE = 8,
    RUN_OBJECT_UNDIM_SCREEN_battle_dispatchScreenOverlay = 12,
};

u32 dispatch_overlay(BattleObject *battleObject) {
    u32 curAction = battleObject->CurAction;
    /* Overlay handler table, indexed by the raw action byte (the header has no member for it) */
    switch (curAction) {
    case RUN_OBJECT_DIM_SCREEN_battle_dispatchScreenOverlay:
        update_dim_screen(battleObject);
        return (uintptr_t)battleObject;
    case RUN_OBJECT_DRAW_CHIP_NAME_battle_dispatchScreenOverlay:
        chip_name_dispatch(battleObject);
        return (uintptr_t)battleObject;
    case RUN_BATTLE_HIDE_RELATED_OBJECT_PHASE:
        return hide_related_object_phase(battleObject);
    case RUN_OBJECT_UNDIM_SCREEN_battle_dispatchScreenOverlay:
        return undim_battle_object(battleObject);
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b5d0) */
        return (uintptr_t)battleObject;
    }
}

Next battle_dispatchScreenOverlay(void) {
    R5 = dispatch_overlay(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_hideRelatedObjectPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void start_object_invisible(u32 timer, BattleObject *object_addr);
/* generated wrapper: battle_startObjectInvisible calls its typed function start_object_invisible directly (C values, no guest registers) */
static inline void call_battle_startObjectInvisible(u32 timer, BattleObject *object_addr) {
    start_object_invisible(timer, object_addr);
}

/* Hide the related object, then count down before ending this action.
 * First frame of the phase: hide the related object and start the half-second
 * countdown. Every frame: tick the countdown; once it runs out, move the
 * object to its wait-timer action and clear its phase word.
 * Returns obj unchanged. */
u32 hide_related_object_phase(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        /* one halfword read starting at Param1: how long the related object stays invisible */
        u16 invisible_frames = *(u16 *)&obj->Param1;
        BattleObject *related = obj->RelatedObject1Ptr;
        call_battle_startObjectInvisible(invisible_frames, related);
        obj->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Tick the countdown. The original tests the signed result of the
     * decrement, so the countdown has finished once it was already 0. */
    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer < 0) {
        obj->CurAction = CUR_ACTION_WAIT_TIMER;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
    return (uintptr_t)obj;
}

/* battle_hideRelatedObjectPhase: r5 = object -> r5 (unchanged).
 * The callee's wrapper overwrites r4, so restore it as the original's
 * push/pop does. */
Next battle_hideRelatedObjectPhase(void) {
    u32 entry_r4 = R4;
    R5 = hide_related_object_phase(G(BattleObject, R5));
    R4 = entry_r4;
    RETURN_TO_CALLER();
}

/* ── battle_spawnChipAttackObjectKind5D ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    CHIP_ATTACK_OBJECT_INDEX = 0x5D /* type-4 battle object spawned here */
};

/* battle_spawnChipAttackObjectKind5D (0x080E7546) */

/* Spawn a chip-attack object. If it was created, fill in its panel position,
 * element, related object, alliance, damage word and chip ID word. */
SpawnChipResult spawn_chip_attack_object_battle_spawnChipAttackObjectKind5D(u32 panelX, u32 panelY, u32 element,
                                                                            u32 spawnZ, u32 spawnParams,
                                                                            BattleObject *relatedObj,
                                                                            u32 damageAndCounterDisabler,
                                                                            u32 chipIdAndZ16Save) {
    SpawnedBattleObject spawned = spawn_type4(CHIP_ATTACK_OBJECT_INDEX, panelY, element, spawnZ, spawnParams);
    SpawnChipResult result = {(uintptr_t)spawned.object, element};

    if (spawned.object != NULL) {

        BattleObject *obj = spawned.object;

        obj->PanelX = panelX;
        obj->PanelY = panelY;
        obj->Element = element;
        obj->RelatedObject1Ptr = relatedObj;
        obj->Alliance = relatedObj->Alliance;
        obj->DamageAndStaminaDamageCounterDisabler = damageAndCounterDisabler;
        obj->ChipIDAndZ16Save = chipIdAndZ16Save;
    }
    return result;
}

/* battle_spawnChipAttackObjectKind5D: r0 = panel X, r1 = panel Y, r2 = element, r3 and r4 go to the spawn,
 * r5 = related object, r6 = damage word, r7 = chip ID word. Outputs r0, r3, r5. */
Next battle_spawnChipAttackObjectKind5D(void) {
    u32 relatedAddr = R5;
    SpawnChipResult res = spawn_chip_attack_object_battle_spawnChipAttackObjectKind5D(
        R0, R1, R2, R3, R4, G(BattleObject, relatedAddr), R6, R7);
    R0 = res.object;
    R3 = res.element;
    R5 = relatedAddr;
    RETURN_TO_CALLER();
}

/* ── t4_0x5e_80E7568 ── */
void object_timefreeze_begin(BattleObject *obj);
u32 run_dim_screen_action_sub_80E7588(BattleObject *object);
u32 end_time_freeze(BattleObject *obj);

/* Time-freeze attack object: run the handler for its current state
 * (begin the time freeze, perform the action, end the time freeze).
 * Returns the object value the handler leaves behind; beginning the freeze keeps the one passed in. */
static u32 run_timefreeze_object_state(BattleObject *object, u32 object_value) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        object_timefreeze_begin(object);
        break;
    case CUR_STATE_UPDATE:
        object_value = run_dim_screen_action_sub_80E7588(object);
        break;
    case CUR_STATE_DESTROY:
        object_value = end_time_freeze(object);
        break;
    default: /* no handler: outside the state table */
        break;
    }
    return object_value;
}

/* t4_0x5e_80E7568(r5 = battle object) -> r5 as the state handler leaves it */
Next t4_0x5e_80E7568(void) {
    R5 = run_timefreeze_object_state(G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchDimChipNamePanelAttackUndim_80E7588 ── */
/* the handlers of off_80E759C (typed functions, called directly) */
void update_dim_screen(BattleObject *obj);
void chip_name_dispatch(BattleObject *obj);
PanelPhaseResult run_phase_keeping_regs(BattleObject *obj, u32 r4, u32 r6, u32 r7);
u32 undim_battle_object(BattleObject *object);
/* Selectors of off_80E759C (a byte offset; the ROM words, in order: 0x0800b94d, 0x0800b9b1, 0x080e75ad, 0x0800bc89). */
enum {
    RUN_OBJECT_DIM_SCREEN_80E7588 = 0,
    RUN_OBJECT_DRAW_CHIP_NAME_80E7588 = 4,
    RUN_BATTLE_RUN_PHASE_PANEL_ATTACK_IF_FOE_ADJACENT = 8,
    RUN_OBJECT_UNDIM_SCREEN_80E7588 = 12,
};

/* Run the current step of the screen-dimming sequence: dim the screen, draw the
 * chip name, run the panel-attack phase, then undim. CurAction is a byte offset
 * into the handler table. Registers and flags are left as the handler sets them. */
u32 run_dim_screen_action_sub_80E7588(BattleObject *object) {
    u8 action = object->CurAction;
    /* ROM table of step handler addresses, indexed by the action byte offset */

    switch (action) {
    case RUN_OBJECT_DIM_SCREEN_80E7588:
        update_dim_screen(object);
        return (uintptr_t)object;
    case RUN_OBJECT_DRAW_CHIP_NAME_80E7588:
        chip_name_dispatch(object);
        return (uintptr_t)object;
    case RUN_BATTLE_RUN_PHASE_PANEL_ATTACK_IF_FOE_ADJACENT:
        run_phase_keeping_regs(object, 0, 0, 0);
        return (uintptr_t)object;
    case RUN_OBJECT_UNDIM_SCREEN_80E7588:
        return undim_battle_object(object);
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b5d0) */
        return (uintptr_t)object;
    }
}

/* battle_dispatchDimChipNamePanelAttackUndim_80E7588(r5 = battle object) */
Next battle_dispatchDimChipNamePanelAttackUndim_80E7588(void) {
    R5 = run_dim_screen_action_sub_80E7588(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_runPhasePanelAttackIfFoeAdjacent ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
OtherAlliancePanels count_column_panels_of_other_alliance(u32 panel_x, u32 alliance);
/* generated wrapper: battle_countAdjacentPanelsOfOtherAlliance_800D5F0 calls its typed function count_column_panels_of_other_alliance directly (C values, no guest registers) */
static inline u32 call_battle_countAdjacentPanelsOfOtherAlliance_800D5F0_battle_runPhasePanelAttackIfFoeAdjacent(
    u32 panel_x, u32 alliance) {
    return count_column_panels_of_other_alliance(panel_x, alliance).count;
}

void spawn_type3_object_89(u32 panelX, u32 panelY, u32 element, u32 spawnX, u32 spawnY, u32 spawnZ, u32 spawnParams,
                           u32 damage, BattleObject *parent, BattleObject *activeFlag);
/* generated wrapper: battle_spawnType3Object89AtPanelAndSetByte_80D67A6 calls its typed function spawn_type3_object_89 directly (C values, no guest registers) */
static inline void call_sub_80D67A6(u32 panelX, u32 r1, u32 r2, u32 spawnZ, u32 spawnParams, BattleObject *parent,
                                    u32 damage, BattleObject *activeFlag) {
    spawn_type3_object_89(panelX, r1, r2, r1, r2, spawnZ, spawnParams, damage, parent, activeFlag);
}

/* Ends the phase: the object goes to the wait-timer action and its phase is reset. */
static void end_phase(BattleObject *obj) {
    obj->CurAction = CUR_ACTION_WAIT_TIMER;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* Returns the panel-attack table entry for this object's alliance and facing. */
static const Rec_start_panel_attack_entry *panel_attack_entry(BattleObject *obj) {
    u32 alliance = obj->Alliance;
    u32 directionFlip = obj->DirectionFlip;
    return &panel_attack_entries[alliance ^ directionFlip];
}

/* Starts the panel attack against the adjacent foe. The spawned object is given
 * the address of this object's DirectionAngle byte as its active flag. */
static void start_panel_attack(BattleObject *obj, const Rec_start_panel_attack_entry *entry) {
    u32 damageBase = obj->DamageAndStaminaDamageCounterDisabler + obj->Z16Save;
    call_sub_80D67A6(entry->unk_00, entry->unk_01, obj->Element, 0, obj->Params, obj, damageBase,
                     (BattleObject *)&obj->DirectionAngle);
}

/* Runs the panel-attack phase for one battle object. */
static u32 run_phase_panel_attack_if_foe_adjacent(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        const Rec_start_panel_attack_entry *entry = panel_attack_entry(obj);
        u32 alliance = obj->Alliance;

        /* No foe adjacent: end the phase. */
        if (call_battle_countAdjacentPanelsOfOtherAlliance_800D5F0_battle_runPhasePanelAttackIfFoeAdjacent(
                entry->unk_00, alliance) == 0) {
            end_phase(obj);
            return 0;
        }

        start_panel_attack(obj, entry);
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    {
        u32 directionAngle = obj->DirectionAngle;
        if (directionAngle == 0) {
            end_phase(obj);
            return 0;
        }
        return directionAngle;
    }
}

/* Runs the phase and hands back the caller's three saved values unchanged, as the
 * original preserves them. */
PanelPhaseResult run_phase_keeping_regs(BattleObject *obj, u32 saved_first, u32 saved_second, u32 saved_third) {
    run_phase_panel_attack_if_foe_adjacent(obj);
    return (PanelPhaseResult){saved_first, saved_second, saved_third};
}

Next battle_runPhasePanelAttackIfFoeAdjacent(void) {
    PanelPhaseResult res = run_phase_keeping_regs(G(BattleObject, R5), R4, R6, R7);
    R4 = res.r4;
    R6 = res.r6;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnChildAttack_80E7600 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    CHILD_ATTACK_OBJECT_INDEX = 0x5E, /* type-4 battle object spawned as the child attack */
};

/* Spawn the child attack object (type 4) as a child of `parent` and place it on a panel. The child
 * copies the parent's alliance and facing, and takes the given element, damage word and chip ID.
 * Returns the new object, or 0 if none could be spawned. */
BattleObject *spawn_child_attack_object(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *parent,
                                        u32 damage, u32 chipId) {
    SpawnedBattleObject spawned = spawn_type4(CHILD_ATTACK_OBJECT_INDEX, panelY, element, z, params);

    if (spawned.object != NULL) {
        /* pointer result object is still u32 */
        BattleObject *child = spawned.object;

        child->PanelX = panelX;
        child->PanelY = panelY;
        child->Element = element;
        child->RelatedObject1Ptr = parent;
        child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        child->DamageAndStaminaDamageCounterDisabler = damage;
        child->ChipIDAndZ16Save = chipId;
    }
    return spawned.object;
}

/* battleObject_spawnChildAttack_80E7600(r0 = panel X, r1 = panel Y, r2 = element, r3/r4 = spawn args, r5 = parent,
 *             r6 = damage word, r7 = chip ID) -> r0 = new object or 0, r3 = element, r5 = parent */
Next battleObject_spawnChildAttack_80E7600(void) {
    u32 element = R2, parent = R5;
    R0 = (u32)(uintptr_t)spawn_child_attack_object(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, R7);
    R3 = element;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── t4_0x5f_80E7624 ── */
void object_timefreeze_begin(BattleObject *obj);
u32 chip_name_screen_step(BattleObject *object);
u32 end_time_freeze(BattleObject *obj);

/* Run the current step of a time freeze chip object:
 * time freeze begin -> chip name screen -> time freeze end.
 * Returns the object value the step leaves behind; the begin step keeps the one passed in. */
static u32 update_timefreeze_chip(BattleObject *obj, u32 object_value) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        object_timefreeze_begin(obj);
        break;
    case CUR_STATE_UPDATE:
        return chip_name_screen_step(obj);
    case CUR_STATE_DESTROY:
        return end_time_freeze(obj);
    default:
        /* states past the handler table do not occur */
        break;
    }
    return object_value;
}

/* t4_0x5f_80E7624(r5 = battle object) -> r5; other registers are left as the state handler sets them */
Next t4_0x5f_80E7624(void) {
    R5 = update_timefreeze_chip(G(BattleObject, R5), R5);
    RETURN_TO_CALLER();
}

/* ── object_chipNameScreenStep ── */
/* the handlers of off_80E7658 (typed functions, called directly) */
void update_dim_screen(BattleObject *obj);
void chip_name_dispatch(BattleObject *obj);
void front_panel_phase(BattleObject *obj);
u32 undim_battle_object(BattleObject *object);
/* Selectors of off_80E7658 (a byte offset; the ROM words, in order: 0x0800b94d, 0x0800b9b1, 0x080e7669, 0x0800bc89). */
enum {
    RUN_OBJECT_DIM_SCREEN_object_chipNameScreenStep = 0,
    RUN_OBJECT_DRAW_CHIP_NAME_object_chipNameScreenStep = 4,
    RUN_OBJECT_FRONT_PANEL_PHASE = 8,
    RUN_OBJECT_UNDIM_SCREEN_object_chipNameScreenStep = 12,
};

/* Run one frame of the chip name screen. The object's current action selects the phase:
 * dim the screen, draw the chip name, front panel phase, then undim the screen.
 * CurAction is already a byte offset into the handler table (0, 4, 8, 12). */
u32 chip_name_screen_step(BattleObject *object) {
    u32 action = object->CurAction;
    /* Chip name screen phase handler table (code addresses) */

    switch (action) {
    case RUN_OBJECT_DIM_SCREEN_object_chipNameScreenStep:
        update_dim_screen(object);
        return (uintptr_t)object;
    case RUN_OBJECT_DRAW_CHIP_NAME_object_chipNameScreenStep:
        chip_name_dispatch(object);
        return (uintptr_t)object;
    case RUN_OBJECT_FRONT_PANEL_PHASE:
        front_panel_phase(object);
        return (uintptr_t)object;
    case RUN_OBJECT_UNDIM_SCREEN_object_chipNameScreenStep:
        return undim_battle_object(object);
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7ae8b5d0) */
        return (uintptr_t)object;
    }
}

/* Per-frame step of the chip name screen object (the battle object is passed in the fifth argument register);
 * outputs are whatever the phase handler leaves */
Next object_chipNameScreenStep(void) {
    R5 = chip_name_screen_step(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_frontPanelPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_object_frontPanelPhase(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_object_frontPanelPhase(u32 object, u32 aux, u32 wanted_set,
                                                                          u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

void register_field_object(u32 panelX, u32 panelY, u32 arg2, u32 arg3, u32 arg4, BattleObject *parent, u32 damage);
/* generated wrapper: battle_registerFieldObject calls its typed function register_field_object directly (C values, no guest registers) */
static inline void call_battle_registerFieldObject(u32 panelX, u32 panelY, u32 arg2, u32 arg3, u32 arg4,
                                                   BattleObject *parent, u32 damage) {
    register_field_object(panelX, panelY, arg2, arg3, arg4, parent, damage);
}

/* Register a field object on the panel ahead if its flags match the alliance's requirements. */
static void register_front_panel(BattleObject *obj) {
    u32 frontDir = call_object_getFrontDirection_object_frontPanelPhase(obj);
    const Rec_byte_80E76C4 *requirements = &byte_80E76C4[obj->Alliance];
    u32 wantedSet = requirements->unk_00;
    u32 wantedClear = requirements->unk_04;
    u32 panelX = frontDir + obj->PanelX;
    u32 panelY = obj->PanelY;

    if (call_object_checkPanelParameters_object_frontPanelPhase(panelX, panelY, wantedSet, wantedClear) == 0) {
        return;
    }

    call_battle_registerFieldObject(panelX, panelY, obj->Element, 0, obj->Params, obj->RelatedObject1Ptr,
                                    obj->DamageAndStaminaDamageCounterDisabler);
}

/* Try the front panel once, then wait one second before advancing the action. */
void front_panel_phase(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        register_front_panel(obj);
        obj->Timer = BATTLE_OBJECT_TIMER_ONE_SECOND_WAIT;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Test the full subtraction result, including underflow, before advancing. */
    u32 remaining = obj->Timer - 1;
    obj->Timer = remaining;

    if ((s32)remaining <= 0) {
        obj->CurAction = CUR_ACTION_WAIT_TIMER;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

/* object_frontPanelPhase(r5 = battle object) */
Next object_frontPanelPhase(void) {
    front_panel_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnType5FObject ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    TYPE4_INDEX_SPAWNED_HERE = 0x5F, /* type-4 object index this function spawns */
};

/* Spawn the type-4 object of index 0x5F. If a slot was free, give it the panel
 * position, element and related object, copy the related object's alliance and
 * direction flip, and store the damage and chip ID words. Returns the new
 * object, or 0. */
BattleObject *spawn_type5f_object(u32 panel_x, u32 panel_y, u32 element, u32 z, u32 params, BattleObject *related,
                                  u32 damage_and_disabler, u32 chip_id_and_z_save) {
    SpawnedBattleObject spawned = spawn_type4(TYPE4_INDEX_SPAWNED_HERE, panel_y, element, z, params);
    BattleObject *object;

    if (spawned.object == NULL) {
        return spawned.object;
    }

    object = spawned.object;
    object->PanelX = panel_x;
    object->PanelY = panel_y;
    object->Element = element;
    object->RelatedObject1Ptr = related;
    object->AllianceAndDirectionFlip = related->AllianceAndDirectionFlip;
    object->DamageAndStaminaDamageCounterDisabler = damage_and_disabler;
    object->ChipIDAndZ16Save = chip_id_and_z_save;
    return spawned.object;
}

/* battle_spawnType5FObject(r0 = panel X, r1 = panel Y, r2 = element, r3, r4 = passed to
 * object_spawnType4, r5 = related object, r6 = damage word, r7 = chip ID word)
 * -> r0 = new object or 0, r3 = element, r5 = related object. */
Next battle_spawnType5FObject(void) {
    u32 element = R2;
    u32 related = R5;

    R0 = (u32)(uintptr_t)spawn_type5f_object(R0, R1, element, R3, R4, G(BattleObject, related), R6, R7);
    R3 = element;
    R5 = related;
    RETURN_TO_CALLER();
}

/* ── t4_0x60_80E76F8 ── */
/* the handlers of off_80E770C (typed functions, called directly) */
void load_sprite_and_set_anim(BattleObject *obj, BattleObject *obj_addr);
WaitTimerResult_object_waitTimerThenFree wait_timer_then_free(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* Selectors of off_80E770C (a byte offset; the ROM words, in order: 0x080e7719, 0x080e7757, 0x08003459). */
/* Per-frame update of the object: run the handler for its current state
 * (0: battleObject_loadSpriteAndSetAnim_80E7718, 4: object_waitTimerThenFree, 8: object_freeMemory).
 * CurState is already a byte offset into the table of word pointers.
 * Registers and flags are left as the handler leaves them. */
static void update_object_by_state_t4_0x60_80E76F8(BattleObject *object) {
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        load_sprite_and_set_anim(object, object);
        break;
    case CUR_STATE_UPDATE:
        wait_timer_then_free(object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2080b580) */
        break;
    }
}

/* t4_0x60_80E76F8(r5 = battle object) */
Next t4_0x60_80E76F8(void) {
    update_object_by_state_t4_0x60_80E76F8(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_loadSpriteAndSetAnim_80E7718 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);

SpriteUpdateResult sprite_update_frame(ObjectHeader *header);

u32 set_sprite_palette(u32 palette, ObjectHeader *header);

WaitTimerResult_object_waitTimerThenFree wait_timer_then_free(BattleObject *object);
/* generated wrapper: object_waitTimerThenFree calls its typed function wait_timer_then_free directly (C values, no guest registers) */
static inline void call_object_waitTimerThenFree(BattleObject *r5) {
    wait_timer_then_free(r5);
}

enum { SPRITE_LOAD_MODE = 0x80, SPRITE_CATEGORY = 0x14, SPRITE_INDEX = 5, SPRITE_ANIM = 0xB, SPRITE_PALETTE = 2 };

/* First-frame setup of a battle object: load its sprite without a shadow, start its
 * animation and palette, move it to the update state, then run the first timer tick.
 * The sprite calls take the object through its header. */
void load_sprite_and_set_anim(BattleObject *obj, BattleObject *obj_addr) {
    ObjectHeader *header = (ObjectHeader *)obj_addr;

    load_object_sprite_sprite_load(SPRITE_LOAD_MODE, SPRITE_CATEGORY, SPRITE_INDEX, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);

    obj->CurAnim = SPRITE_ANIM;
    obj->CurAnimCopy = SPRITE_ANIM;
    set_sprite_animation_sprite_setAnimation(header, SPRITE_ANIM);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);

    obj->Flags |= OBJECT_FLAG_VISIBLE;
    set_sprite_palette(SPRITE_PALETTE, header);

    /* Also clears the action, phase and phase-initialized bytes. */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    call_object_waitTimerThenFree(obj_addr);
}

/* battleObject_loadSpriteAndSetAnim_80E7718(r5 = battle object) */
Next battleObject_loadSpriteAndSetAnim_80E7718(void) {
    load_sprite_and_set_anim(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_waitTimerThenFree ── */
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* First addend of the flag-setting add while still waiting: adding 1 to it carries out with no signed overflow. */
#define CARRY_ONLY_ADDEND 0xFFFFFFFF

/* Count down the object's timer (loaded from Param1 on the first frame) and
 * free the object once the timer runs out.
 * cv_lhs + cv_rhs is the addition that gives the final C and V flags; nz_value gives N and Z. */
WaitTimerResult_object_waitTimerThenFree wait_timer_then_free(BattleObject *object) {
    WaitTimerResult_object_waitTimerThenFree result;
    u32 timer;

    if (object->PhaseInitialized == 0) {
        object->Timer = object->Param1;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    timer = object->Timer;
    object->Timer = timer - 1;

    if (timer != 0) {
        /* Still waiting. */
        result.return_value = timer - 1;
        result.cv_lhs = CARRY_ONLY_ADDEND;
        result.cv_rhs = 1;
        result.nz_value = timer - 1;
    } else {
        /* Time's up: pass on what releasing the object returned, flags included. */
        UnscalableResult freed = release_battle_object_memory(object);

        result.return_value = freed.value;
        result.cv_lhs = freed.flags_a;
        result.cv_rhs = freed.flags_b;
        result.nz_value = freed.flags_a + freed.flags_b;
    }
    return result;
}

Next object_waitTimerThenFree(void) {
    wait_timer_then_free(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnType4Object0x60_80E7774 ── */
SpawnedBattleObject spawn_type4(u32 index, u32 x, u32 y, u32 z, u32 params);

enum { SPAWNED_OBJECT_INDEX_battle_spawnType4Object0x60_80E7774 = 0x60 };

/* Spawn type-4 battle object 0x60 at the given position with the given spawn parameters.
 * Returns the spawner's result, which holds the new object (or 0). */
SpawnedBattleObject spawn_type4_object_60(u32 x, u32 y, u32 z, u32 params) {
    return spawn_type4(SPAWNED_OBJECT_INDEX_battle_spawnType4Object0x60_80E7774, x, y, z, params);
}

/* battle_spawnType4Object0x60_80E7774(r1-r4 = spawn arguments) -> r0 = new object, r2 as the spawner left it, r5 unchanged */
Next battle_spawnType4Object0x60_80E7774(void) {
    u32 caller_r5 = R5;
    SpawnedBattleObject spawned = spawn_type4_object_60(R1, R2, R3, R4);
    R0 = (u32)(uintptr_t)spawned.object;
    R2 = spawned.neighbor_or_slot_mask;
    R5 = caller_r5;
    RETURN_TO_CALLER();
}
