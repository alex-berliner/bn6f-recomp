/*
 * battle/enemies/snake_arm_ai.c
 * The AI of the virus SnakeArm.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── snakearmAI_attack0xa_81144B4 ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
PanelListRegs snakearm_attack_step(AIAttackVars *vars, BattleObject *obj, AIData *aiData, const u32 *heldListValue);
u32 snakearm_attack_step_snakearmAI_attack0xa_0x4_811456A(BattleObject *obj, AIAttackVars *attr, u32 spawn_param);
CollisionPanelsResult snakearm_finish_attack(BattleObject *obj, AIAttackVars *ai_vars, u32 *timerOrPanelRow,
                                             u32 *slotsRemaining);
void snakearm_hide_and_wait(ObjectHeader *obj, u32 aiData, AIAttackVars *attackVars, u32 *exit_data);

enum {
    /* collision flags that make the arm leave its collision region */
    SNAKEARM_CLEAR_REGION_FLAGS = 0x0C000000,

    /* attack steps, as byte offsets into the handler table */
    STEP_OPEN = 0x0,
    STEP_EXTEND = 0x4,
    STEP_WITHDRAW = 0x8,
    STEP_HIDE = 0xC,
};

/* If the object's collision flags include one of the clearing bits, clear its collision region.
 * Then run the attack-state handler selected by the attack's AttackStep.
 * Returns the value the step leaves behind (the handler's table word if no step runs). */
static u32 snakearm_attack_0xa_ai(BattleObject *battleObject, AIAttackVars *attackVars, AIData *aiData, u32 exitAiData,
                                  u32 slotsRemaining) {
    CollisionData *collisionData = battleObject->CollisionDataPtr;
    u32 flagsFromCollision = collisionData->FlagsFromCollision;

    if (flagsFromCollision & SNAKEARM_CLEAR_REGION_FLAGS) {
        clear_collision_region_object_clearCollisionRegion(battleObject);
    }

    /* The table is indexed by the raw AttackStep value as a byte offset, as in the original. */
    u32 attackStep = attackVars->AttackStep;
    u32 stepValue = off_81144D8[attackStep / sizeof(*off_81144D8)];

    switch (attackStep) {
    case STEP_OPEN: {
        PanelListRegs opening = snakearm_attack_step(attackVars, battleObject, aiData, &slotsRemaining);
        stepValue = opening.panel_row;
        break;
    }
    case STEP_EXTEND:
        stepValue = snakearm_attack_step_snakearmAI_attack0xa_0x4_811456A(battleObject, attackVars, (uintptr_t)aiData);
        break;
    case STEP_WITHDRAW: {
        CollisionPanelsResult panels = snakearm_finish_attack(battleObject, attackVars, &stepValue, &slotsRemaining);
        stepValue = (stepValue & ~panels.done_mask) | panels.delta_y;
        break;
    }
    case STEP_HIDE:
        stepValue = OBJECT_FLAG_VISIBLE;
        snakearm_hide_and_wait((ObjectHeader *)battleObject, exitAiData, attackVars, &stepValue);
        break;
    default:
        break; /* past the end of the table: out of domain */
    }

    return stepValue;
}

/* snakearmAI_attack0xa_81144B4: r5 = battle object, r7 = attack vars */
Next snakearmAI_attack0xa_81144B4(void) {
    u32 object = R5;
    R1 = snakearm_attack_0xa_ai(G(BattleObject, R5), G(AIAttackVars, R7), G(AIData, R4), R6, R3);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── snakearmAI_attack0xa_0x0_81144E8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_snakearmAI_attack0xa_0x0_81144E8(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_snakearmAI_attack0xa_0x0_81144E8(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_snakearmAI_attack0xa_0x0_81144E8(void) {
    return get_battle_mode();
}

CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
void spawn_snakearm_pattern(u32 spawnArg, u32 pattern, AIData *aiData, BattleObject *owner);
u32 spawn_snakearm_object(u32 panel_x, u32 panel_y, u32 extra_vars, u32 spawn_param, BattleObject *parent,
                          u32 *alliance_and_flip);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
PanelListRegs highlight_snakearm_panels(BattleObject *object);

/* snakearmAI_attack0xa_0x0_81144E8 (081144E8-0811456A):
 * Attack step for the snakearm AI. On the first tick it claims the attack
 * element and sets the collision region. While the step timer runs it
 * highlights the target panels in alternating 4-tick spans. When the timer
 * expires it spawns the snakearm's hit object and plays the attack sound. */

enum {
    PANEL_FLAG_KEEPS_OBJECT_VISIBLE = 0x10,
    HIGHLIGHT_OFF_TIMER_BIT = 4,
    NO_COUNTER_BATTLE_MODE = 6,
    COUNTER_TIME_FRAMES_snakearmAI_attack0xa_0x0_81144E8 = 30,
    SNAKEARM_PATTERN_SPAWN_ARG = 0x160000,
    SNAKEARM_ATTACK_SOUND = 0xE1
};

/* The result is the panel highlight triple; its first and third values are
 * what the step hands back to its caller. heldListValue is the current third
 * value, which the calls made here may change, so it is read only when used. */
PanelListRegs snakearm_attack_step(AIAttackVars *vars, BattleObject *obj, AIData *aiData, const u32 *heldListValue) {
    /* First tick: claim the attack element and set the collision region */
    if (vars->StepInitialized == 0) {
        vars->StepInitialized = 1;
        call_object_setCollisionRegion_snakearmAI_attack0xa_0x0_81144E8(1, obj);
    }

    /* Hide the object unless its panel has the flag that keeps it visible */
    u32 panelFlags = call_object_getPanelParameters_snakearmAI_attack0xa_0x0_81144E8(obj->PanelX, obj->PanelY);
    if ((panelFlags & PANEL_FLAG_KEEPS_OBJECT_VISIBLE) == 0) {
        obj->Flags &= ~OBJECT_FLAG_VISIBLE;
    }

    /* Count the step timer down; while it runs, blink the panel highlight */
    if (--vars->StepTimer != 0) {
        if ((vars->StepTimer & HIGHLIGHT_OFF_TIMER_BIT) == 0) {
            return highlight_snakearm_panels(obj);
        }
        return (PanelListRegs){HIGHLIGHT_OFF_TIMER_BIT, 0, *heldListValue};
    }

    /* Timer expired: fire the attack */
    obj->ExtraHalf72 = 0;

    if (call_GetBattleMode_snakearmAI_attack0xa_0x0_81144E8() != NO_COUNTER_BATTLE_MODE) {
        set_counter_time(COUNTER_TIME_FRAMES_snakearmAI_attack0xa_0x0_81144E8, obj, *heldListValue);
    }

    spawn_snakearm_pattern(SNAKEARM_PATTERN_SPAWN_ARG, 1, aiData, obj);
    vars->StepTimer = 0;

    /* Spawn the hit object at the object's panel and keep its handle */
    u32 spawnColumn = obj->PanelX;
    u32 spawnRow = obj->PanelY;
    u32 allianceAndFlip = spawnColumn;
    obj->ExtraWord7c =
        spawn_snakearm_object(spawnColumn, spawnRow, (uintptr_t)obj, (uintptr_t)aiData, obj, &allianceAndFlip);

    play_sound_effect(SNAKEARM_ATTACK_SOUND, spawnRow);

    /* Record the panel the attack was fired from and move to the next step */
    u32 column = obj->PanelX;
    u32 row = obj->PanelY;
    obj->ExtraByte78 = column;
    obj->ExtraByte79 = row;
    vars->StepAndInitFlag = AI_ATTACK_STEP_START;

    /* the caller gets the panel row and the object */
    return (PanelListRegs){row, 0, (uintptr_t)obj};
}

/* Thin adapter */
Next snakearmAI_attack0xa_0x0_81144E8(void) {
    u32 aiData = R4, object = R5, saved6 = R6, vars = R7;
    PanelListRegs res = snakearm_attack_step(G(AIAttackVars, vars), G(BattleObject, object), G(AIData, aiData), &R3);
    R1 = res.panel_row;
    R4 = aiData, R5 = object, R6 = saved6, R7 = vars;
    RETURN_TO_CALLER();
}

/* ── snakearmAI_attack0xa_0x4_811456A ── */
SnakeArmActionResult snake_arm_start_action_8(BattleObject *object, u32 passthrough_value, bool carry, bool overflow);
u32 quarter_index(u32 value, u32 total);
u32 spawn_snakearm_object(u32 panel_x, u32 panel_y, u32 extra_vars, u32 spawn_param, BattleObject *parent,
                          u32 *alliance_and_flip);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
void snakearm_update_collision_region(BattleObject *object);
u32 spawn_collision_region_if_panel_test(BattleObject *object, AIAttackVars *r7);

/* snakearmAI_attack0xa_0x4_811456A: 0811456A-08114612 THUMB, bn6f asm32.s:13775.
 * Per-frame update of a snakearm during its attack: counts down the pending
 * action, moves and arcs the object, advances the step counter, and on the
 * final step spawns the strike object and sets the attack timers. */

enum {
    ARC_HEIGHT = 22, /* scale of the sine arc */
    STRIKE_SOUND_EFFECT = 0x1BE
};

/* ExtraVars of the snakearm object, layout as this function uses it. */
typedef struct {
    u8 pad_00[4];
    u16 StepCounter; /* frames moved so far */
    u16 StepLimit;   /* step count that triggers the strike */
    u8 AnimMirror;   /* last animation index written */
    u8 pad_09[3];
    u16 ArcPhaseStep; /* added to the phase each frame */
    u16 ArcPhase;     /* high byte indexes math_sinTable */
    u8 pad_10[12];
    BattleObject *PendingActionObject; /* started on action 8 when the delay expires */
    u32 StrikeObject;                  /* spawned at the strike */
    u16 ActionDelay;                   /* countdown before the pending action fires */
} SnakearmAttackExtraVars;

/* spawn_param is handed on to the strike object's spawn.
 * Returns the value left by the look-ahead collision test. */
u32 snakearm_attack_step_snakearmAI_attack0xa_0x4_811456A(BattleObject *obj, AIAttackVars *attr, u32 spawn_param) {
    SnakearmAttackExtraVars *vars = (SnakearmAttackExtraVars *)obj->ExtraVars;

    /* Count down; when it runs out, run the pending action once. */
    s32 delay = vars->ActionDelay - 1;
    if (delay > 0) {
        vars->ActionDelay = delay;
    } else {
        vars->ActionDelay = 0;
        snake_arm_start_action_8(vars->PendingActionObject, 0, true, false);
        vars->PendingActionObject = NULL;
    }

    /* Move horizontally by the X velocity. */
    obj->XCoord += obj->XVelocity;

    /* Arc height: sine of the current phase, scaled and shifted up 8 bits. */
    u32 sine = math_sinTable[vars->ArcPhase >> 8];
    obj->ZCoord = (sine * ARC_HEIGHT) << 8;

    /* Animation index follows the step progress. */
    u32 anim = quarter_index(vars->StepCounter, vars->StepLimit) + 1;
    if (anim != vars->AnimMirror) {
        obj->CurAnim = anim;
        vars->AnimMirror = anim;
    }

    /* Advance the phase for the next frame. */
    vars->ArcPhase += vars->ArcPhaseStep;

    /* Step counter; on reaching the limit, strike. */
    u32 counter = vars->StepCounter + 1;
    vars->StepCounter = counter;
    if (counter == vars->StepLimit) {
        u32 panel_x = obj->PanelX;
        u32 panel_y = obj->PanelY;
        u32 alliance_and_flip = panel_x;
        vars->StrikeObject =
            spawn_snakearm_object(panel_x, panel_y, (uintptr_t)obj, spawn_param, obj, &alliance_and_flip);
        play_sound_effect(STRIKE_SOUND_EFFECT, panel_y);

        obj->CurAnim = 0;
        obj->ZCoord = 0;
        attr->StepTimer = attr->AttackDuration;
        attr->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
    }

    /* Refresh panel and collision state for the object's position. */
    update_object_panels(obj);
    update_collision_panels_object_updateCollisionPanels(obj);
    snakearm_update_collision_region(obj);
    return spawn_collision_region_if_panel_test(obj, attr);
}

Next snakearmAI_attack0xa_0x4_811456A(void) {
    R1 = snakearm_attack_step_snakearmAI_attack0xa_0x4_811456A(G(BattleObject, R5), G(AIAttackVars, R7), R4);
    RETURN_TO_CALLER();
}

/* ── snakearmAI_attack0xa_0x8_8114612 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SnakeArmActionResult snake_arm_start_action_8(BattleObject *object, u32 passthrough_value, bool carry, bool overflow);
/* generated wrapper: snakearmRelated_setAnim2CurAction8IfCurActionNot8_80BC9BE calls its typed function snake_arm_start_action_8 directly (C values, no guest registers) */
static inline void call_snakearmRelated_setAnim2CurAction8IfCurActionNot8_80BC9BE_snakearmAI_attack0xa_0x8_8114612(
    u32 object) {
    snake_arm_start_action_8(G(BattleObject, object), 0, false, false);
}

RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
/* generated wrapper: object_removePanelReserve calls its typed function remove_panel_reserve directly (C values, no guest registers) */
static inline void call_object_removePanelReserve_snakearmAI_attack0xa_0x8_8114612(u32 gridX, u32 gridY, u32 reserver) {
    remove_panel_reserve(gridX, gridY, reserver);
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_snakearmAI_attack0xa_0x8_8114612(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

u32 release_matching_slot(u32 target, u32 *slot_out, u32 *remaining_out);

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_snakearmAI_attack0xa_0x8_8114612(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

ObjectPanelUpdate update_object_panels(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

enum {
    ATTACK_END_WAIT_FRAMES = 30, /* wait before the next step */
    STEP_AFTER_ATTACK = 0x0C     /* AI step that follows this attack */
};

/* The two countdowns held in ExtraWord84, layout as this function uses it. */
typedef struct {
    u16 armReleaseTimer;
    u16 attackEndTimer;
} SnakeArmTimers;

/* Tick the two snakearm countdowns and, when the second expires, end the attack
 * and place the object on its saved target panel.
 * timerOrPanelRow receives the frames left while waiting, else the row of the panel
 * the object is over. slotsRemaining is only written by the status list release.
 * Returns what the collision update left, or PANELS_NOT_UPDATED while waiting. */
CollisionPanelsResult snakearm_finish_attack(BattleObject *obj, AIAttackVars *ai_vars, u32 *timerOrPanelRow,
                                             u32 *slotsRemaining) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    SnakeArmTimers *timers = (SnakeArmTimers *)&obj->ExtraWord84;

    /* First countdown: when it runs out, send the first stored arm object to action 8. */
    s32 releaseFrames = timers->armReleaseTimer - 1;
    timers->armReleaseTimer = releaseFrames;
    if (releaseFrames <= 0) {
        timers->armReleaseTimer = 0;
        call_snakearmRelated_setAnim2CurAction8IfCurActionNot8_80BC9BE_snakearmAI_attack0xa_0x8_8114612(
            obj->ExtraWord7c);
        obj->ExtraWord7c = 0;
    }

    /* Second countdown: keep waiting while it is still positive. */
    s32 endFrames = timers->attackEndTimer - 1;
    timers->attackEndTimer = endFrames;
    if (endFrames > 0) {
        *timerOrPanelRow = endFrames;
        return panels;
    }

    /* Attack finished: send the other arm object to action 8, then re-seat the object. */
    timers->attackEndTimer = 0;
    call_snakearmRelated_setAnim2CurAction8IfCurActionNot8_80BC9BE_snakearmAI_attack0xa_0x8_8114612(obj->ExtraWord80);
    obj->ExtraWord80 = 0;
    obj->ExtraWord74 = 0;

    call_object_removePanelReserve_snakearmAI_attack0xa_0x8_8114612(obj->ExtraByte6a, obj->ExtraByte6b, (uintptr_t)obj);
    obj->PanelX = obj->ExtraByte6a;
    obj->PanelY = obj->ExtraByte6b;
    call_object_setCoordinatesFromPanels_snakearmAI_attack0xa_0x8_8114612(obj);
    u32 releasedSlot;
    release_matching_slot((uintptr_t)obj, &releasedSlot, slotsRemaining);

    obj->Flags &= ~OBJECT_FLAG_VISIBLE;
    obj->ExtraByte61 = 1;
    call_object_clearCollisionRegion_snakearmAI_attack0xa_0x8_8114612(obj);

    ai_vars->StepTimer = ATTACK_END_WAIT_FRAMES;
    ai_vars->StepAndInitFlag = STEP_AFTER_ATTACK;

    *timerOrPanelRow = update_object_panels(obj).panel.row;
    return update_collision_panels_object_updateCollisionPanels(obj);
}

Next snakearmAI_attack0xa_0x8_8114612(void) {
    u32 caller_r4 = R4, caller_r6 = R6;
    CollisionPanelsResult panels = snakearm_finish_attack(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3);
    R1 = (R1 & ~panels.done_mask) | panels.delta_y;
    R4 = caller_r4;
    R6 = caller_r6;
    RETURN_TO_CALLER();
}

/* ── snakearmAI_highlightPanelIfSomeCondition_8114694 ── */
enum {
    /* Number of panels the snake arm highlights in a row, starting at its own panel. */
    SNAKEARM_HIGHLIGHT_PANELS = 3,
    /* Panel-offset list highlighted at each of those panels. */
    SNAKEARM_HIGHLIGHT_LIST = 1
};

FrontDirection front_direction_of(BattleObject *obj);
PanelListRegs highlight_panels_in_list(u32 baseCol, u32 baseRow, u32 listIndex, u32 direction);

/* Highlight the snake arm's panel and the panels in a row ahead of it, stepping by the
 * object's facing direction. Each panel's X is offset by the direction times the step index,
 * and the side passed to the highlight routine combines the object's alliance with its
 * direction flip. Returns what the last highlight call leaves behind. */
PanelListRegs highlight_snakearm_panels(BattleObject *object) {
    u32 frontDirection = front_direction_of(object).facing_multiplier;
    PanelListRegs lastHighlight = {0};

    for (u32 step = 0; step < SNAKEARM_HIGHLIGHT_PANELS; step++) {
        u32 column = object->PanelX + frontDirection * step;
        u32 row = object->PanelY;
        u32 side = object->Alliance ^ object->DirectionFlip;
        lastHighlight = highlight_panels_in_list(column, row, SNAKEARM_HIGHLIGHT_LIST, side);
    }
    return lastHighlight;
}

Next snakearmAI_highlightPanelIfSomeCondition_8114694(void) {
    PanelListRegs regs = highlight_snakearm_panels(G(BattleObject, R5));
    R1 = regs.panel_row;
    RETURN_TO_CALLER();
}

/* ── snakearmAI_attack0xa_0xc_81146BC ── */
ExitDelayOutcome count_down_then_exit_attack(BattleObject *object, u32 useAltExit, AIAttackVars *attackVars,
                                             u32 incomingExitData, u32 incomingAiData);

/* Object header flag bit that makes the object get drawn. */
#define SNAKEARM_FLAG_VISIBLE 0x02

/* Snake Arm attack states 0xa and 0xc: hide the object, then wait out the
 * attack's delay and leave the attack state. The delay routine takes the
 * object's guest address, so it is passed alongside the typed object pointer.
 * exit_data is set from the last exit_attack_state_after_delay_genericAI_exitAttackStateAfterDelay_81097BA call; it stays as it is when there is none. */
void snakearm_hide_and_wait(ObjectHeader *obj, u32 aiData, AIAttackVars *attackVars, u32 *exit_data) {
    obj->Flags &= ~OBJECT_FLAG_VISIBLE;
    *exit_data = count_down_then_exit_attack((BattleObject *)obj, 0, attackVars, *exit_data, 0).exitData;
}

/* snakearmAI_attack0xa_0xc_81146BC(object, attack data, attack vars) */
Next snakearmAI_attack0xa_0xc_81146BC(void) {
    u32 attack_vars_addr = R7;
    /* The original leaves the flag mask in r1 going into the delay routine,
     * so it is still the r1 result if that routine does not change r1. */
    R1 = SNAKEARM_FLAG_VISIBLE;
    snakearm_hide_and_wait(G(ObjectHeader, R5), R6, G(AIAttackVars, R7), &R1);
    /* the delay routine may change r7, which the original keeps */
    R7 = attack_vars_addr;
    RETURN_TO_CALLER();
}

/* ── snakearmAI_setCollisionRegionIfSomePanelXYComparison_81146CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_snakearmAI_setCollisionRegionIfSomePanelXYComparison_81146CC(
    u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

/* Refresh SnakeArm's collision region when it moves to a different panel. */
void snakearm_update_collision_region(BattleObject *object) {
    u8 panelX = object->PanelX;
    u8 panelY = object->PanelY;
    u8 lastPanelX = object->ExtraByte78;
    u8 lastPanelY = object->ExtraByte79;

    if (panelX == lastPanelX && panelY == lastPanelY) {
        return;
    }

    object->ExtraByte78 = panelX;
    object->ExtraByte79 = panelY;
    call_object_setCollisionRegion_snakearmAI_setCollisionRegionIfSomePanelXYComparison_81146CC(1, object);
}

Next snakearmAI_setCollisionRegionIfSomePanelXYComparison_81146CC(void) {
    snakearm_update_collision_region(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── snakearmAI_main_update_81147F4 ── */
u32 snakearm_choose_script(AIData *ai, BattleObject *actor, AIState *aiState, AIAttackVars *attackVars,
                           const u8 *flipTable, u32 *rngSeedSign);
SnakearmRestoreResult snakearm_ai_update(AIData *ai_data, BattleObject *object, AIState *ai_state,
                                         AIAttackVars *attack_vars, u32 *list_scan_value);
SnakearmRestoreResult snakearm_update_snakearmAI_update_0x8_8114910(AIData *ai_data, BattleObject *obj,
                                                                    AIState *ai_state, AIAttackVars *attack,
                                                                    u32 list_scan_value, const s8 *back_edge_offsets,
                                                                    const s8 *normal_offsets,
                                                                    const u32 *panel_param_table);

/* AI states, as byte offsets into the handler table. */
enum { SNAKEARM_STATE_IDLE = 0, SNAKEARM_STATE_LAUNCH_ATTACK = 4, SNAKEARM_STATE_PANEL_ATTACK = 8 };

/* Hide the snakearm if its extra byte is set, then run the current AI state.
 * The value the state handler leaves for the caller ends up in *handlerValue,
 * which is the slot for it inside *restored. */
static void update_snakearm_ai(AIData *ai, BattleObject *object, AIState *aiState, AIAttackVars *attackVars,
                               u32 *listScanValue, const u8 *flipTable, const s8 *backEdgeOffsets,
                               const s8 *normalOffsets, const u32 *panelParamTable, SnakearmRestoreResult *restored,
                               u32 *handlerValue) {
    if (object->ExtraByte61 != 0) {
        object->Flags &= ~OBJECT_FLAG_VISIBLE;
    }

    switch (aiState->ScriptId) {
    case SNAKEARM_STATE_IDLE:
        *handlerValue = snakearm_choose_script(ai, object, aiState, attackVars, flipTable, listScanValue);
        break;
    case SNAKEARM_STATE_LAUNCH_ATTACK:
        *restored = snakearm_ai_update(ai, object, aiState, attackVars, listScanValue);
        break;
    case SNAKEARM_STATE_PANEL_ATTACK:
        *restored = snakearm_update_snakearmAI_update_0x8_8114910(ai, object, aiState, attackVars, *listScanValue,
                                                                  backEdgeOffsets, normalOffsets, panelParamTable);
        break;
    default:
        break; /* no such state in the handler table */
    }
}

Next snakearmAI_main_update_81147F4(void) {
    u32 aiAddress = R4, objectAddress = R5, stateAddress = R6, attackVarsAddress = R7;
    SnakearmRestoreResult restored = {0};
    update_snakearm_ai(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), &R3,
                       G(u8, A_byte_8114D64), G(s8, A_byte_8114BD4), G(s8, A_byte_8114BE4), G(u32, A_byte_8114C70),
                       &restored, &restored.blind.r1);
    R1 = restored.blind.r1;
    R4 = aiAddress, R5 = objectAddress, R6 = stateAddress, R7 = attackVarsAddress;
    RETURN_TO_CALLER();
}

/* ── snakearmAI_update_0x0_8114824 ── */
enum {
    /* Enemy ID range handed to the actor search (the SnakeArm versions). */
    SNAKEARM_ENEMY_ID_FIRST = 0x97,
    SNAKEARM_ENEMY_ID_LAST = 0x9C,
};

/* The SnakeArm's use of the battle object's extra variables; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x14];
    u32 IsAttacking; /* set while this SnakeArm runs its attack script */
} SnakeArmExtraVars;

SnakeArmAIResult snakearm_update_ai(AIData *ai, BattleObject *object, const u8 *flip_table, u32 rng_seed_sign);
NonzeroParamSum find_nonzero_params(u32 offset, u32 min_name_id, u32 max_name_id, const BattleObject *object);

/* SnakeArm idle state: attack if the AI wants to and no other SnakeArm is attacking, else wait.
 * The seed sign word is updated by the AI check, before the actor search runs.
 * Returns the AI routine's second value, or the search's sum when a search ran. */
u32 snakearm_choose_script(AIData *ai, BattleObject *actor, AIState *aiState, AIAttackVars *attackVars,
                           const u8 *flipTable, u32 *rngSeedSign) {
    actor->ExtraWord7c = 0;
    actor->ExtraWord80 = 0;

    SnakeArmAIResult decision = snakearm_update_ai(ai, actor, flipTable, *rngSeedSign);
    *rngSeedSign = decision.rng_seed_sign;
    u32 detail = decision.detail;

    if (decision.decision != 0) {
        /* Attack only if no SnakeArm has its attacking flag set. */
        NonzeroParamSum attackers =
            find_nonzero_params(offsetof(BattleObject, ExtraVars) + offsetof(SnakeArmExtraVars, IsAttacking),
                                SNAKEARM_ENEMY_ID_FIRST, SNAKEARM_ENEMY_ID_LAST, actor);
        detail = attackers.sum;

        if (attackers.count == 0) {
            ((SnakeArmExtraVars *)actor->ExtraVars)->IsAttacking = 1;
            aiState->ScriptId = AI_SCRIPT_ATTACK;
            return detail;
        }
    }

    aiState->ScriptId = AI_SCRIPT_WAIT;
    return detail;
}

Next snakearmAI_update_0x0_8114824(void) {
    u32 aiAddress = R4, stateAddress = R6, attackVarsAddress = R7, saved_r5 = R5;
    R1 = snakearm_choose_script(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7),
                                G(u8, A_byte_8114D64), &R3);
    R4 = aiAddress;
    R6 = stateAddress;
    R7 = attackVarsAddress;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── snakearmAI_update_0x4_8114856 ── */
u32 snakearm_choose_panels(u32 spawnParam, BattleObject *object);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleCoordStep calculate_battle_coord_step(const u32 *origin, s32 target_x, s32 target_y, s32 target_z, s32 steps);
void spawn_snakearm_pattern(u32 spawnArg, u32 pattern, AIData *aiData, BattleObject *owner);
u32 set_attack_zero(u32 attack, BattleObject *object);
u32 spawn_collision_region_if_panel_test(BattleObject *object, AIAttackVars *r7);
void refresh_sprite_and_arm(BattleObject *object);
SnakearmRestoreResult snakearm_restore_visibility(BattleObject *snakearm, u32 list_scan_value);

/* The snake arm's use of the battle object's extra variables (layout as this function uses it). */
typedef struct {
    u8 pad_00[2];
    u8 TargetColumn;
    u8 TargetRow;
    u8 pad_04[4];
    u8 unk_08;
    u8 pad_09[27];
    u16 unk_24;
    u16 unk_26;
} SnakearmLaunchVars;

enum { SNAKEARM_LAUNCH_SPAWN_ARG = 0x160000, SNAKEARM_ATTACK_ACTION = 0xC };

/* Launch state of the snake arm: pick a panel, load this version's values, aim at the panel and
 * start the attack, then refresh the sprite and restore visibility if that is pending.
 * The scan value is the status list claim's starting value, read after the sprite refresh.
 * Returns the results of the visibility restore. */
SnakearmRestoreResult snakearm_ai_update(AIData *ai_data, BattleObject *object, AIState *ai_state,
                                         AIAttackVars *attack_vars, u32 *list_scan_value) {
    object->DirectionFlip = 0;

    if (snakearm_choose_panels((uintptr_t)ai_data, object) != 0) {
        /* Start an attack: load this AI version's timing and damage values. */
        SnakearmLaunchVars *vars = (SnakearmLaunchVars *)object->ExtraVars;
        u32 version = ai_data->Version_16;
        const Rec_byte_81147C4 *timing = &byte_81147C4[version];
        vars->unk_24 = timing->unk_00;
        vars->unk_26 = timing->unk_02;
        attack_vars->Damage = byte_8114750[version];
        object->ExtraHalf70 = byte_8114744[version];

        /* Turn the target panel into coordinates and set the velocity towards it. */
        PanelPos_object_getCoordinatesForPanels target = panel_to_screen_coords(vars->TargetColumn, vars->TargetRow);
        BattleCoordStep step =
            calculate_battle_coord_step((const u32 *)&object->X, target.x, target.y, 0, object->ExtraHalf70);
        *list_scan_value = step.scale;
        object->XVelocity = step.dx;
        object->YVelocity = step.dy;
        object->ZVelocity = step.dz;
        object->ExtraHalf6c = step.scale;

        object->ExtraHalf64 = 0;
        object->ExtraHalf66 = object->ExtraHalf70;
        object->ExtraHalf6e = 0;
        object->CurAnim = 1;
        vars->unk_08 = 1;

        spawn_snakearm_pattern(SNAKEARM_LAUNCH_SPAWN_ARG, 0, ai_data, object);
        set_attack_zero(SNAKEARM_ATTACK_ACTION, object);
        ai_state->ScriptId = 0;
        spawn_collision_region_if_panel_test(object, attack_vars);
    } else {
        ai_state->ScriptId = 0;
    }

    /* Refresh the sprite and arm, then run the snake-arm post-update. */
    refresh_sprite_and_arm(object);
    return snakearm_restore_visibility(object, *list_scan_value);
}

Next snakearmAI_update_0x4_8114856(void) {
    u32 ai_data = R4, object = R5, ai_state = R6, attack_vars = R7;
    SnakearmRestoreResult restored = snakearm_ai_update(G(AIData, ai_data), G(BattleObject, object),
                                                        G(AIState, ai_state), G(AIAttackVars, attack_vars), &R3);
    R1 = restored.blind.r1;
    R4 = ai_data, R5 = object;
    R6 = ai_state, R7 = attack_vars;
    RETURN_TO_CALLER();
}

/* ── snakearmAI_update_0x8_8114910 ── */
u32 snakearm_choose_attack_panels(BattleObject *object, AIAttackVars *attackVars, const s8 *backEdgeOffsets,
                                  const s8 *normalOffsets, const u32 *panelParamTable);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleCoordStep calculate_battle_coord_step(const u32 *origin, s32 target_x, s32 target_y, s32 target_z, s32 steps);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 set_attack_zero(u32 attack, BattleObject *object);
u32 spawn_collision_region_if_panel_test(BattleObject *object, AIAttackVars *r7);
void refresh_sprite_and_arm(BattleObject *object);
SnakearmRestoreResult snakearm_restore_visibility(BattleObject *snakearm, u32 list_scan_value);

enum {
    SNAKEARM_ATTACK_DURATION = 0x5A,                          /* attack duration set when the attack starts */
    SNAKEARM_ATTACK_ACTION_snakearmAI_update_0x8_8114910 = 10 /* action state the snake arm enters to attack */
};

/* Loads the per-version setup: a 4-byte entry at byte_81147DC (two halfwords)
 * and a halfword at byte_8114760 (2 bytes per version). */
static void load_version_setup(BattleObject *obj, u32 version) {
    const Rec_byte_81147DC *entry = &byte_81147DC[version];
    u16 *setup_halves = (u16 *)&obj->ExtraWord84; /* the word holds two halfword settings */

    setup_halves[0] = entry->unk_00;
    setup_halves[1] = entry->unk_02;
    obj->ExtraHalf70 = byte_8114760[version]; /* step count of the movement toward the panel */
}

/* Sets the snakearm attack parameters for this version. */
static void set_attack_vars(AIAttackVars *attack, u32 version) {
    attack->AttackDuration = SNAKEARM_ATTACK_DURATION;
    attack->Damage = byte_8114750[version];
    attack->ExtraDamage = byte_8114758[version];
    attack->StepTimer = AI_ATTACK_STEP_TIMER_TIMEOUT;
    attack->ChargeCycles = 0;
}

/* Starts a snakearm attack if the movement check passes. Otherwise it clears
 * the AI script. Either way it refreshes the sprite and restores visibility if pending. */
SnakearmRestoreResult snakearm_update_snakearmAI_update_0x8_8114910(AIData *ai_data, BattleObject *obj,
                                                                    AIState *ai_state, AIAttackVars *attack,
                                                                    u32 list_scan_value, const s8 *back_edge_offsets,
                                                                    const s8 *normal_offsets,
                                                                    const u32 *panel_param_table) {
    obj->DirectionFlip = 0;

    if (snakearm_choose_attack_panels(obj, attack, back_edge_offsets, normal_offsets, panel_param_table) == 0) {
        ai_state->ScriptId = 0;
    } else {
        load_version_setup(obj, ai_data->Version_16);

        PanelPos_object_getCoordinatesForPanels panel = panel_to_screen_coords(obj->ExtraByte62, obj->ExtraByte63);

        /* Velocity that takes the object from its position to the panel. */
        BattleCoordStep step = calculate_battle_coord_step(&obj->XCoord, panel.x, panel.y, 0, obj->ExtraHalf70);

        obj->XVelocity = step.dx;
        obj->YVelocity = step.dy;
        obj->ZVelocity = step.dz;
        obj->ExtraHalf6c = step.scale;
        list_scan_value = step.scale;

        obj->ExtraHalf64 = 0;
        obj->ExtraHalf66 = obj->ExtraHalf70;
        obj->ExtraHalf6e = 0;
        obj->CurAnim = 0;
        obj->ExtraByte68 = 0;

        set_attack_vars(attack, ai_data->Version_16);

        clear_collision_region_object_clearCollisionRegion(obj);
        set_attack_zero(SNAKEARM_ATTACK_ACTION_snakearmAI_update_0x8_8114910, obj);

        ai_state->ScriptId = 0;
        spawn_collision_region_if_panel_test(obj, attack);
    }

    refresh_sprite_and_arm(obj);

    return snakearm_restore_visibility(obj, list_scan_value);
}

/* The original pushes r4-r7 on entry and pops them on return, so any changes
 * the callees make to r4-r7 are undone here, after the typed function returns. */
Next snakearmAI_update_0x8_8114910(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    SnakearmRestoreResult result = snakearm_update_snakearmAI_update_0x8_8114910(
        G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), R3, G(s8, A_byte_8114BD4),
        G(s8, A_byte_8114BE4), G(u32, A_byte_8114C70));
    R1 = result.blind.r1;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── snakearmAI_81149E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 spawn_snakearm_object(u32 panel_x, u32 panel_y, u32 extra_vars, u32 spawn_param, BattleObject *parent,
                          u32 *alliance_and_flip);

enum {
    SNAKE_ARM_APPEAR_SOUND = 0xE1, /* played when the arm's helper object is spawned */
};

call_sub_8114C90_result snake_arm_get_panel(BattleObject *object);
typedef struct {
    u32 column;
    u32 row;
} call_snakearm_getPanelParamAndNext_result;
/* generated wrapper: snakearm_getPanelParamAndNext calls its typed function snake_arm_get_panel directly (C values, no guest registers) */
static inline call_snakearm_getPanelParamAndNext_result call_snakearm_getPanelParamAndNext(BattleObject *object) {
    call_sub_8114C90_result result = snake_arm_get_panel(object);
    return (call_snakearm_getPanelParamAndNext_result){result.column, result.row};
}

PanelPick_snakearm_pickAllianceRandomPanel pick_alliance_random_panel(BattleObject *r5);
typedef struct {
    u32 column;
    u32 row;
} call_snakearm_pickAllianceRandomPanel_result;
/* generated wrapper: snakearm_pickAllianceRandomPanel calls its typed function pick_alliance_random_panel directly (C values, no guest registers) */
static inline call_snakearm_pickAllianceRandomPanel_result call_snakearm_pickAllianceRandomPanel(BattleObject *r5) {
    PanelPick_snakearm_pickAllianceRandomPanel result = pick_alliance_random_panel(r5);
    return (call_snakearm_pickAllianceRandomPanel_result){result.r0, result.r1};
}

PanelPick_sub_8015C94 pick_random_panel_from_table_a(BattleObject *obj);
typedef struct {
    u32 panel_x;
    u32 panel_y;
} call_ai_pickRandomPanelFromTableA_8114A84_result;
/* generated wrapper: ai_pickRandomPanelFromTableA_8114A84 calls its typed function pick_random_panel_from_table_a directly (C values, no guest registers) */
static inline call_ai_pickRandomPanelFromTableA_8114A84_result call_ai_pickRandomPanelFromTableA_8114A84(
    BattleObject *obj) {
    PanelPick_sub_8015C94 result = pick_random_panel_from_table_a(obj);
    return (call_ai_pickRandomPanelFromTableA_8114A84_result){result.panel_x, result.panel_y};
}

panel_pick_result_ai_pickRandomPanelFromTableB_8114AA4 pick_random_panel_from_table_b(BattleObject *r5);
typedef struct {
    u32 column;
    u32 row;
} call_ai_pickRandomPanelFromTableB_8114AA4_result;
/* generated wrapper: ai_pickRandomPanelFromTableB_8114AA4 calls its typed function pick_random_panel_from_table_b directly (C values, no guest registers) */
static inline call_ai_pickRandomPanelFromTableB_8114AA4_result call_ai_pickRandomPanelFromTableB_8114AA4(
    BattleObject *r5) {
    panel_pick_result_ai_pickRandomPanelFromTableB_8114AA4 result = pick_random_panel_from_table_b(r5);
    return (call_ai_pickRandomPanelFromTableB_8114AA4_result){result.r0, result.r1};
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_snakearmAI_81149E0(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

SnakeArmPanelPick snakearm_pick_adjacent_panel(BattleObject *snake_arm, const u32 *param_table,
                                               const s8 *adjacent_offsets);
typedef struct {
    u32 column;
    u32 row;
} call_snakearm_pickAdjacentPanel_result;
/* generated wrapper: snakearm_pickAdjacentPanel calls its typed function snakearm_pick_adjacent_panel directly (C values, no guest registers) */
static inline call_snakearm_pickAdjacentPanel_result call_snakearm_pickAdjacentPanel(BattleObject *snake_arm) {
    SnakeArmPanelPick result = snakearm_pick_adjacent_panel(snake_arm, G(u32, A_byte_8114C60), G(s8, A_byte_8114AE8));
    return (call_snakearm_pickAdjacentPanel_result){result.result_bits, result.picked_y};
}

reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
/* generated wrapper: object_reservePanel calls its typed function reserve_panel directly (C values, no guest registers) */
static inline void call_object_reservePanel_snakearmAI_81149E0(u32 panel_x, u32 panel_y, ObjectHeader *object) {
    reserve_panel(panel_x, panel_y, object);
}

void update_direction_flip_snakearmAI_updateDirectionFlip(BattleObject *object);
/* generated wrapper: snakearmAI_updateDirectionFlip calls its typed function update_direction_flip_snakearmAI_updateDirectionFlip directly (C values, no guest registers) */
static inline void call_snakearmAI_updateDirectionFlip(BattleObject *object) {
    update_direction_flip_snakearmAI_updateDirectionFlip(object);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_snakearmAI_81149E0(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* Place SnakeArm and choose the adjacent panel it will move toward.
 * Returns the destination column, or zero if either panel search fails. */
u32 snakearm_choose_panels(u32 spawnParam, BattleObject *object) {
    call_snakearm_getPanelParamAndNext_result panel = call_snakearm_getPanelParamAndNext(object);
    u32 x = panel.column;
    u32 y = panel.row;

    /* Try the alliance panels, then each fallback table in order. */
    if (!x) {
        call_snakearm_pickAllianceRandomPanel_result alliance = call_snakearm_pickAllianceRandomPanel(object);
        x = alliance.column;
        y = alliance.row;
    }
    if (!x) {
        call_ai_pickRandomPanelFromTableA_8114A84_result tableA = call_ai_pickRandomPanelFromTableA_8114A84(object);
        x = tableA.panel_x;
        y = tableA.panel_y;
    }
    if (!x) {
        call_ai_pickRandomPanelFromTableB_8114AA4_result tableB = call_ai_pickRandomPanelFromTableB_8114AA4(object);
        x = tableB.column;
        y = tableB.row;
    }
    if (!x) {
        return 0;
    }

    object->PanelX = x;
    object->PanelY = y;
    call_object_setCoordinatesFromPanels_snakearmAI_81149E0(object);

    call_snakearm_pickAdjacentPanel_result target = call_snakearm_pickAdjacentPanel(object);
    if (!target.column) {
        return 0;
    }

    /* Save and reserve the starting panel. */
    u32 startX = object->PanelX;
    u32 startY = object->PanelY;
    object->ExtraByte6a = startX;
    object->ExtraByte6b = startY;
    call_object_reservePanel_snakearmAI_81149E0(startX, startY, (ObjectHeader *)object);

    /* Face the adjacent destination before spawning the related object. */
    object->ExtraByte62 = target.column;
    object->ExtraByte63 = target.row;
    call_snakearmAI_updateDirectionFlip(object);

    u32 spawnX = object->PanelX;
    u32 spawnY = object->PanelY;
    u32 allianceAndFlip = spawnX;
    object->ExtraWord7c =
        spawn_snakearm_object(spawnX, spawnY, (uintptr_t)object, spawnParam, object, &allianceAndFlip);
    /* The sound parameter is the spawn row, as the spawn routine leaves it. */
    call_PlaySoundEffect_snakearmAI_81149E0(SNAKE_ARM_APPEAR_SOUND, spawnY);

    return target.column;
}

Next snakearmAI_81149E0(void) {
    u32 object = R5;
    R0 = snakearm_choose_panels(R4, G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── snakearm_getPanelParamAndNext ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
typedef struct {
    u32 param_word;
    u32 args_ptr;
} call_GetAllianceDependentPanelParamArgs_result_snakearm_getPanelParamAndNext;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result_snakearm_getPanelParamAndNext
call_GetAllianceDependentPanelParamArgs_snakearm_getPanelParamAndNext(u32 *table, BattleObject *object) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(table, object);
    return (call_GetAllianceDependentPanelParamArgs_result_snakearm_getPanelParamAndNext){result.param, result.args};
}

SnakeArmPanel_snakearm_pickRandomMatchingPanel_8114C90 pick_random_matching_panel(u32 required_flags,
                                                                                  u32 forbidden_flags,
                                                                                  BattleObject *object);

/* Snake Arm: look up the panel parameters for the attacker's alliance and pick a
 * random panel that matches them. Returns that panel's column and row. */
call_sub_8114C90_result snake_arm_get_panel(BattleObject *object) {
    call_GetAllianceDependentPanelParamArgs_result_snakearm_getPanelParamAndNext params =
        call_GetAllianceDependentPanelParamArgs_snakearm_getPanelParamAndNext(byte_8114C30, object);
    /* the exported interface passes the attacker's object as its address */
    SnakeArmPanel_snakearm_pickRandomMatchingPanel_8114C90 panel =
        pick_random_matching_panel(params.param_word, params.args_ptr, object);

    return (call_sub_8114C90_result){panel.x, panel.y};
}

/* snakearm_getPanelParamAndNext: the attacker's battle object arrives in R5;
 * the picked panel's column and row go back in R0 and R1. */
Next snakearm_getPanelParamAndNext(void) {
    call_sub_8114C90_result panel = snake_arm_get_panel(G(BattleObject, R5));
    R0 = panel.column;
    R1 = panel.row;
    RETURN_TO_CALLER();
}

/* ── snakearm_pickAllianceRandomPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
typedef struct {
    u32 param;
    u32 args;
} call_GetAllianceDependentPanelParamArgs_result_snakearm_pickAllianceRandomPanel;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result_snakearm_pickAllianceRandomPanel
call_GetAllianceDependentPanelParamArgs_snakearm_pickAllianceRandomPanel(u32 table, BattleObject *object) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(G(u32, table), object);
    return (call_GetAllianceDependentPanelParamArgs_result_snakearm_pickAllianceRandomPanel){result.param, result.args};
}

PanelPick_sub_8015C94 pick_random_other_panel_sub_8015C94(u32 required, u32 forbidden, BattleObject *obj);
typedef struct {
    u32 panel_x;
    u32 panel_y;
} call_sub_8015C94_result_snakearm_pickAllianceRandomPanel;
/* generated wrapper: sub_8015C94 calls its typed function pick_random_other_panel_sub_8015C94 directly (C values, no guest registers) */
static inline call_sub_8015C94_result_snakearm_pickAllianceRandomPanel
call_sub_8015C94_snakearm_pickAllianceRandomPanel(u32 required, u32 forbidden, BattleObject *obj) {
    PanelPick_sub_8015C94 result = pick_random_other_panel_sub_8015C94(required, forbidden, obj);
    return (call_sub_8015C94_result_snakearm_pickAllianceRandomPanel){result.panel_x, result.panel_y};
}

/* snakearm_pickAllianceRandomPanel: 08114A64-08114A84 THUMB
 * Looks up SnakeArm's panel parameters for the object's alliance, then picks
 * a random panel with them and returns that panel's coordinates. */

PanelPick_snakearm_pickAllianceRandomPanel pick_alliance_random_panel(BattleObject *object) {
    call_GetAllianceDependentPanelParamArgs_result_snakearm_pickAllianceRandomPanel params =
        call_GetAllianceDependentPanelParamArgs_snakearm_pickAllianceRandomPanel(A_byte_8114C30, object);
    call_sub_8015C94_result_snakearm_pickAllianceRandomPanel pick =
        call_sub_8015C94_snakearm_pickAllianceRandomPanel(params.param, params.args, object);
    PanelPick_snakearm_pickAllianceRandomPanel result = {pick.panel_x, pick.panel_y};
    return result;
}

/* Entry point: r5 in, r0 r1 out. */
Next snakearm_pickAllianceRandomPanel(void) {
    PanelPick_snakearm_pickAllianceRandomPanel result = pick_alliance_random_panel(G(BattleObject, R5));
    R0 = result.r0;
    R1 = result.r1;
    RETURN_TO_CALLER();
}

/* ── ai_pickRandomPanelFromTableA_8114A84 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelPick_sub_8015C94 pick_random_other_panel_sub_8015C94(u32 required, u32 forbidden, BattleObject *obj);
typedef struct {
    u32 param;
    u32 args;
} call_GetAllianceDependentPanelParamArgs_result_ai_pickRandomPanelFromTableA_8114A84;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result_ai_pickRandomPanelFromTableA_8114A84
call_GetAllianceDependentPanelParamArgs_ai_pickRandomPanelFromTableA_8114A84(u32 table, BattleObject *object) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(G(u32, table), object);
    return (call_GetAllianceDependentPanelParamArgs_result_ai_pickRandomPanelFromTableA_8114A84){result.param,
                                                                                                 result.args};
}

/* Look up the alliance-dependent panel parameters for table A, then pick a
 * random panel other than the object's current one that matches them. */
PanelPick_sub_8015C94 pick_random_panel_from_table_a(BattleObject *obj) {
    call_GetAllianceDependentPanelParamArgs_result_ai_pickRandomPanelFromTableA_8114A84 params =
        call_GetAllianceDependentPanelParamArgs_ai_pickRandomPanelFromTableA_8114A84(A_byte_8114C40, obj);
    return pick_random_other_panel_sub_8015C94(params.param, params.args, obj);
}

/* ai_pickRandomPanelFromTableA_8114A84 (08114A84): r5 in, r0/r1 out: the picked panel's x and y. */
Next ai_pickRandomPanelFromTableA_8114A84(void) {
    PanelPick_sub_8015C94 pick = pick_random_panel_from_table_a(G(BattleObject, R5));
    R0 = pick.panel_x;
    R1 = pick.panel_y;
    RETURN_TO_CALLER();
}

/* ── ai_pickRandomPanelFromTableB_8114AA4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
typedef struct {
    u32 param;
    u32 args;
} call_GetAllianceDependentPanelParamArgs_result_ai_pickRandomPanelFromTableB_8114AA4;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result_ai_pickRandomPanelFromTableB_8114AA4
call_GetAllianceDependentPanelParamArgs_ai_pickRandomPanelFromTableB_8114AA4(u32 table, BattleObject *object) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(G(u32, table), object);
    return (call_GetAllianceDependentPanelParamArgs_result_ai_pickRandomPanelFromTableB_8114AA4){result.param,
                                                                                                 result.args};
}

PanelPick_sub_8015C94 pick_random_other_panel_sub_8015C94(u32 required, u32 forbidden, BattleObject *obj);
typedef struct {
    u32 panel_x;
    u32 panel_y;
} call_sub_8015C94_result_ai_pickRandomPanelFromTableB_8114AA4;
/* generated wrapper: sub_8015C94 calls its typed function pick_random_other_panel_sub_8015C94 directly (C values, no guest registers) */
static inline call_sub_8015C94_result_ai_pickRandomPanelFromTableB_8114AA4
call_sub_8015C94_ai_pickRandomPanelFromTableB_8114AA4(u32 required, u32 forbidden, BattleObject *obj) {
    PanelPick_sub_8015C94 result = pick_random_other_panel_sub_8015C94(required, forbidden, obj);
    return (call_sub_8015C94_result_ai_pickRandomPanelFromTableB_8114AA4){result.panel_x, result.panel_y};
}

/* Pick a random panel for the battle object: fetch the alliance-dependent
 * panel parameters from table B, then pass them to the random panel picker.
 * Returns the chosen panel's X and Y, followed by the object, unchanged. */
panel_pick_result_ai_pickRandomPanelFromTableB_8114AA4 pick_random_panel_from_table_b(BattleObject *object) {
    call_GetAllianceDependentPanelParamArgs_result_ai_pickRandomPanelFromTableB_8114AA4 params =
        call_GetAllianceDependentPanelParamArgs_ai_pickRandomPanelFromTableB_8114AA4(A_byte_8114C50, object);
    call_sub_8015C94_result_ai_pickRandomPanelFromTableB_8114AA4 picked =
        call_sub_8015C94_ai_pickRandomPanelFromTableB_8114AA4(params.param, params.args, object);

    return (panel_pick_result_ai_pickRandomPanelFromTableB_8114AA4){picked.panel_x, picked.panel_y, (uintptr_t)object};
}

/* ai_pickRandomPanelFromTableB_8114AA4: r5 -> r0, r1, r5
 * r4 is restored by the original's pop and is never touched here. */
Next ai_pickRandomPanelFromTableB_8114AA4(void) {
    panel_pick_result_ai_pickRandomPanelFromTableB_8114AA4 pick = pick_random_panel_from_table_b(G(BattleObject, R5));
    R0 = pick.r0;
    R1 = pick.r1;
    R5 = pick.r5;
    RETURN_TO_CALLER();
}

/* ── snakearm_pickAdjacentPanel ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelFlagResult_panelFlagCheck_8015D80 panel_flag_check(u32 panel_x, u32 panel_y, u32 arg2, u32 arg3, const s8 *table,
                                                        BattleObject *enemy_object);

/* Check the panels to the right and left using the SnakeArm's alliance rules.
 * Returns the picker's result and the picked y; the y stays the SnakeArm's own when the picker leaves it alone. */
SnakeArmPanelPick snakearm_pick_adjacent_panel(BattleObject *snake_arm, const u32 *param_table,
                                               const s8 *adjacent_offsets) {
    u32 panel_x = snake_arm->PanelX;
    u32 panel_y = snake_arm->PanelY;
    PanelParamPair params = get_alliance_dependent_panel_param_args(param_table, snake_arm);
    PanelFlagResult_panelFlagCheck_8015D80 check =
        panel_flag_check(panel_x, panel_y, params.param, params.args, adjacent_offsets, snake_arm);

    SnakeArmPanelPick pick;
    pick.result_bits = check.resultBits;
    pick.picked_y = (check.pickedY & check.keepMask) | (panel_y & ~check.keepMask);
    return pick;
}

Next snakearm_pickAdjacentPanel(void) {
    u32 saved_r4 = R4;
    SnakeArmPanelPick pick =
        snakearm_pick_adjacent_panel(G(BattleObject, R5), G(u32, A_byte_8114C60), G(s8, A_byte_8114AE8));
    R0 = pick.result_bits;
    R1 = pick.picked_y;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── snakearmAI_moveToAttackPanel_8114AF0 ── */
u32 object_read_flags(BattleObject *object_addr);
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
PanelFlagResult_panelFlagCheck_8015D80 snakearm_test_panels(u32 panelX, u32 panelY, u32 alliance,
                                                            BattleObject *snakearm, const s8 *backEdgeOffsets,
                                                            const s8 *normalOffsets, const u32 *panelParamTable);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
SnakeArmPanel snakearm_panel_toward_target(BattleObject *self, AIAttackVars *attack_vars);
void snakearm_set_direction_flip(BattleObject *snakearm);
PanelPick_sub_8015C94 pick_random_panel_by_alliance_param(BattleObject *object);
PanelPickResult_ai_pickPanelTwoTilesHorizontal pick_panel_two_tiles_horizontal(u32 panel_x, u32 panel_y,
                                                                               BattleObject *object);

enum {
    /* own object flag: don't aim at the closest enemy, move to a random panel */
    OWN_FLAG_NO_ENEMY_TARGETING = 0x2000
};

/* Reserve SnakeArm's current panel and remember where it started. */
static void snakearm_reserve_start_panel(BattleObject *object) {
    reserve_panel(object->PanelX, object->PanelY, (ObjectHeader *)object);

    u32 startX = object->PanelX;
    u32 startY = object->PanelY;
    object->ExtraByte6a = startX;
    object->ExtraByte6b = startY;
}

/* Move SnakeArm to the chosen panel and update its collision area. */
static void snakearm_move_to_panel(BattleObject *object, u32 x, u32 y) {
    object->PanelX = x;
    object->PanelY = y;
    set_coordinates_from_panels(object);
    update_collision_panels_object_updateCollisionPanels(object);
}

/* Reposition SnakeArm for its attack: next to the closest enemy if possible, else on a random panel.
 * Returns the second panel's column (enemy path), the new own column (random path) or 0 if it did not move. */
u32 snakearm_choose_attack_panels(BattleObject *object, AIAttackVars *attackVars, const s8 *backEdgeOffsets,
                                  const s8 *normalOffsets, const u32 *panelParamTable) {
    if (!(object_read_flags(object) & OWN_FLAG_NO_ENEMY_TARGETING)) {
        u32 enemyAlliance = object->Alliance ^ 1;
        BattleObject *enemy = find_closest_enemy(enemyAlliance, object).object;
        if (!enemy) {
            return 0;
        }

        attackVars->TargetObjectPtr = enemy;

        PanelFlagResult_panelFlagCheck_8015D80 test = snakearm_test_panels(
            enemy->PanelX, enemy->PanelY, enemy->Alliance, object, backEdgeOffsets, normalOffsets, panelParamTable);

        if (test.resultBits) {
            snakearm_reserve_start_panel(object);
            snakearm_move_to_panel(object, test.resultBits, test.pickedY);

            SnakeArmPanel target = snakearm_panel_toward_target(object, attackVars);
            object->ExtraVars[SNAKEARM_EV_2] = target.x;
            object->ExtraVars[SNAKEARM_EV_3] = target.y;

            snakearm_set_direction_flip(object);
            return target.x;
        }
    }

    /* Fall back to a random panel with another panel two tiles away. */
    PanelPick_sub_8015C94 own = pick_random_panel_by_alliance_param(object);
    if (!own.panel_x) {
        return 0;
    }

    PanelPickResult_ai_pickPanelTwoTilesHorizontal second =
        pick_panel_two_tiles_horizontal(own.panel_x, own.panel_y, object);
    if (!second.resultBits) {
        return 0;
    }

    snakearm_reserve_start_panel(object);
    object->ExtraByte62 = second.resultBits;
    object->ExtraByte63 = second.panel_y;

    snakearm_move_to_panel(object, own.panel_x, own.panel_y);
    snakearm_set_direction_flip(object);
    return own.panel_x;
}

Next snakearmAI_moveToAttackPanel_8114AF0(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    R0 = snakearm_choose_attack_panels(G(BattleObject, R5), G(AIAttackVars, R7), G(s8, A_byte_8114BD4),
                                       G(s8, A_byte_8114BE4), G(u32, A_byte_8114C70));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── snakearmAI_panelTest_8114BB4 ── */
/* Back edge of the arena for each alliance: column 1 for alliance 0, and each further alliance is 5 columns on. */
enum {
    BACK_COLUMN_BASE = 1,
    BACK_COLUMN_STEP = 5,
};

PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelFlagResult_panelFlagCheck_8015D80 panel_flag_check(u32 panel_x, u32 panel_y, u32 arg2, u32 arg3, const s8 *table,
                                                        BattleObject *enemy_object);

PanelFlagResult_panelFlagCheck_8015D80 snakearm_test_panels(u32 panelX, u32 panelY, u32 alliance,
                                                            BattleObject *snakearm, const s8 *backEdgeOffsets,
                                                            const s8 *normalOffsets, const u32 *panelParamTable) {
    /* Check two panels away at the back edge, otherwise one panel away. */
    u32 backColumn = BACK_COLUMN_BASE + BACK_COLUMN_STEP * alliance;
    const s8 *offsets = panelX == backColumn ? backEdgeOffsets : normalOffsets;

    PanelParamPair params = get_alliance_dependent_panel_param_args(panelParamTable, snakearm);

    return panel_flag_check(panelX, panelY, params.param, params.args, offsets, snakearm);
}

Next snakearmAI_panelTest_8114BB4(void) {
    u32 savedR4 = R4;
    PanelFlagResult_panelFlagCheck_8015D80 result = snakearm_test_panels(
        R0, R1, R2, G(BattleObject, R5), G(s8, A_byte_8114BD4), G(s8, A_byte_8114BE4), G(u32, A_byte_8114C70));
    R0 = result.resultBits;
    R1 = (result.pickedY & result.keepMask) | (R1 & ~result.keepMask);
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomPanelByAllianceParam ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
typedef struct {
    u32 param;
    u32 args;
} call_GetAllianceDependentPanelParamArgs_result_battle_pickRandomPanelByAllianceParam;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result_battle_pickRandomPanelByAllianceParam
call_GetAllianceDependentPanelParamArgs_battle_pickRandomPanelByAllianceParam(u32 table, BattleObject *object) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(G(u32, table), object);
    return (call_GetAllianceDependentPanelParamArgs_result_battle_pickRandomPanelByAllianceParam){result.param,
                                                                                                  result.args};
}

PanelPick_sub_8015C94 pick_random_other_panel_sub_8015C94(u32 required, u32 forbidden, BattleObject *obj);

/* battle_pickRandomPanelByAllianceParam: 08114BF0-08114C04 THUMB
 * Looks up the panel filter entry for the object's alliance (table at byte_8114C70),
 * then picks a random panel other than the current one that passes that filter. */
PanelPick_sub_8015C94 pick_random_panel_by_alliance_param(BattleObject *object) {
    call_GetAllianceDependentPanelParamArgs_result_battle_pickRandomPanelByAllianceParam filter =
        call_GetAllianceDependentPanelParamArgs_battle_pickRandomPanelByAllianceParam(A_byte_8114C70, object);

    /* the entry's two words are the picker's required and forbidden panel masks */
    return pick_random_other_panel_sub_8015C94(filter.param, filter.args, object);
}

/* battle_pickRandomPanelByAllianceParam: r5 -> r0, r1 */
Next battle_pickRandomPanelByAllianceParam(void) {
    PanelPick_sub_8015C94 pick = pick_random_panel_by_alliance_param(G(BattleObject, R5));
    R0 = pick.panel_x;
    R1 = pick.panel_y;
    RETURN_TO_CALLER();
}

/* ── ai_pickPanelTwoTilesHorizontal ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
typedef struct {
    u32 param;
    u32 args;
} call_GetAllianceDependentPanelParamArgs_result_ai_pickPanelTwoTilesHorizontal;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result_ai_pickPanelTwoTilesHorizontal
call_GetAllianceDependentPanelParamArgs_ai_pickPanelTwoTilesHorizontal(u32 table, BattleObject *object) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(G(u32, table), object);
    return (call_GetAllianceDependentPanelParamArgs_result_ai_pickPanelTwoTilesHorizontal){result.param, result.args};
}

PanelFlagResult_panelFlagCheck_8015D80 panel_flag_check(u32 panel_x, u32 panel_y, u32 arg2, u32 arg3, const s8 *table,
                                                        BattleObject *enemy_object);
typedef struct {
    u32 resultBits;
    u32 value;
} call_panelFlagCheck_8015D80_result_ai_pickPanelTwoTilesHorizontal;
/* generated wrapper: panelFlagCheck_8015D80 calls its typed function panel_flag_check directly (C values, no guest registers) */
static inline call_panelFlagCheck_8015D80_result_ai_pickPanelTwoTilesHorizontal
call_panelFlagCheck_8015D80_ai_pickPanelTwoTilesHorizontal(u32 panel_x, u32 panel_y, u32 arg2, u32 arg3, s8 *table,
                                                           BattleObject *enemy_object) {
    PanelFlagResult_panelFlagCheck_8015D80 result = panel_flag_check(panel_x, panel_y, arg2, arg3, table, enemy_object);
    return (call_panelFlagCheck_8015D80_result_ai_pickPanelTwoTilesHorizontal){
        result.resultBits, (result.pickedY & result.keepMask) | (panel_y & ~result.keepMask)};
}

/* ai_pickPanelTwoTilesHorizontal (0x08114C04): picks a panel pair for a two-tile horizontal
 * AI move. Gets the alliance-dependent panel parameters for the table at byte_8114C80,
 * then runs the panel flag check with that parameter pair and the flag table at byte_8114C28.
 * Returns the flag check's result bits and its second value (the picked panel row, merged
 * with the incoming one). */

PanelPickResult_ai_pickPanelTwoTilesHorizontal pick_panel_two_tiles_horizontal(u32 panel_x, u32 panel_y,
                                                                               BattleObject *object) {
    /* The alliance's parameter pair feeds the flag check. */
    call_GetAllianceDependentPanelParamArgs_result_ai_pickPanelTwoTilesHorizontal params =
        call_GetAllianceDependentPanelParamArgs_ai_pickPanelTwoTilesHorizontal(A_byte_8114C80, object);

    call_panelFlagCheck_8015D80_result_ai_pickPanelTwoTilesHorizontal check =
        call_panelFlagCheck_8015D80_ai_pickPanelTwoTilesHorizontal(panel_x, panel_y, params.param, params.args,
                                                                   byte_8114C28, object);

    PanelPickResult_ai_pickPanelTwoTilesHorizontal result;
    result.resultBits = check.resultBits;
    result.panel_y = check.value;
    return result;
}

/* ai_pickPanelTwoTilesHorizontal: r0 r1 r5 in, r0 r1 r5 out (r5 unchanged). Flags are not part of the output. */
Next ai_pickPanelTwoTilesHorizontal(void) {
    /* register form: the panelFlagCheck wrapper overwrites r4 with a table address;
     * save it here and restore it, as the original's pop {r4-r7,pc} does. */
    u32 saved_r4 = R4;
    PanelPickResult_ai_pickPanelTwoTilesHorizontal result =
        pick_panel_two_tiles_horizontal(R0, R1, G(BattleObject, R5));
    R0 = result.resultBits;
    R1 = result.panel_y;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── snakearm_pickRandomMatchingPanel_8114C90 ── */
u32 collect_matching_panels_battle_collectMatchingPanels(u32 requiredFlags, u32 forbiddenFlags, BattleObject *object,
                                                         u8 *panelList);
PositiveRngResult step_positive_rng(void);

enum {
    PANEL_LIST_SIZE = 0x18,
    MATCHED_PANEL_ROW_SHIFT = 4, /* a listed panel holds its row in the high nibble */
    MATCHED_PANEL_COLUMN_MASK = 7
};

/* Pick a random panel that has all of the required flags and none of the forbidden ones.
 * If no panel matches, return the battle object's own panel. */
SnakeArmPanel_snakearm_pickRandomMatchingPanel_8114C90 pick_random_matching_panel(u32 required_flags,
                                                                                  u32 forbidden_flags,
                                                                                  BattleObject *object) {
    u8 panel_list[PANEL_LIST_SIZE];
    s32 count =
        collect_matching_panels_battle_collectMatchingPanels(required_flags, forbidden_flags, object, panel_list);

    if (count == 0) {
        return (SnakeArmPanel_snakearm_pickRandomMatchingPanel_8114C90){object->PanelX, object->PanelY};
    }

    u32 packed = panel_list[(s32)step_positive_rng().value % count];
    return (SnakeArmPanel_snakearm_pickRandomMatchingPanel_8114C90){packed & MATCHED_PANEL_COLUMN_MASK,
                                                                    packed >> MATCHED_PANEL_ROW_SHIFT};
}

/* snakearm_pickRandomMatchingPanel_8114C90(r2, r3 = panel filters, r5 = battle object) -> r0 = X, r1 = Y */
Next snakearm_pickRandomMatchingPanel_8114C90(void) {
    SnakeArmPanel_snakearm_pickRandomMatchingPanel_8114C90 panel =
        pick_random_matching_panel(R2, R3, G(BattleObject, R5));
    R0 = panel.x;
    R1 = panel.y;
    RETURN_TO_CALLER();
}

/* ── battle_collectMatchingPanels ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

/* Battle field size: 3 rows and 6 columns of panels. */
enum {
    PANEL_ROW_COUNT = 3,
    PANEL_COLUMN_COUNT = 6,
};

/* Collect matching panels outside the object's row, scanning from bottom right
 * to top left. Each byte stores the row in the high nibble and column in the low. */
u32 collect_matching_panels_battle_collectMatchingPanels(u32 requiredFlags, u32 forbiddenFlags, BattleObject *object,
                                                         u8 *panelList) {
    u32 count = 0;

    for (u32 row = PANEL_ROW_COUNT; row != 0; --row) {
        for (u32 column = PANEL_COLUMN_COUNT; column != 0; --column) {
            u32 flags = call_object_getPanelParameters(column, row);

            if (flags & forbiddenFlags) {
                continue;
            }
            if ((flags & requiredFlags) != requiredFlags) {
                continue;
            }
            if (row == object->PanelY) {
                continue;
            }

            panelList[count] = (row << 4) | column;
            ++count;
        }
    }

    return count;
}

Next battle_collectMatchingPanels(void) {
    u32 requiredFlags = R2;
    u32 forbiddenFlags = R3;

    R0 = collect_matching_panels_battle_collectMatchingPanels(requiredFlags, forbiddenFlags, G(BattleObject, R5),
                                                              G(u8, R7));
    R2 = requiredFlags;
    R3 = forbiddenFlags;
    RETURN_TO_CALLER();
}

/* ── snakearmAI_8114CF2 ── */
u32 object_read_flags(BattleObject *object);
CycleStep step_cycle_counter(Rec_step_cycle_counter_object *object);
SnakeArmFlipRoll snakearm_roll_random_flip_bit(const u8 *flip_table);

enum {
    SNAKE_ARM_AI_DISABLED_FLAG = 0x8000, /* object flag that suspends the snake arm AI */

    /* AI versions: they alternate between the cycle counter and the random flip roll */
    VERSION_COUNTER_A = 0,
    VERSION_RANDOM_A = 1,
    VERSION_COUNTER_B = 2,
    VERSION_RANDOM_B = 3,
    VERSION_COUNTER_C = 4,
    VERSION_RANDOM_C = 5
};

/* Run the snake arm's version-specific decision unless its object flag suspends the AI. */
SnakeArmAIResult snakearm_update_ai(AIData *ai, BattleObject *object, const u8 *flip_table, u32 rng_seed_sign) {
    SnakeArmAIResult result = {0, SNAKE_ARM_AI_DISABLED_FLAG, rng_seed_sign};

    if (object_read_flags(object) & SNAKE_ARM_AI_DISABLED_FLAG) {
        return result;
    }

    switch (ai->Version_16) {
    case VERSION_COUNTER_A:
    case VERSION_COUNTER_B:
    case VERSION_COUNTER_C: {
        CycleStep step = step_cycle_counter((Rec_step_cycle_counter_object *)object);
        result.decision = step.wrapped;
        result.detail = step.count;
        break;
    }
    case VERSION_RANDOM_A:
    case VERSION_RANDOM_B:
    case VERSION_RANDOM_C: {
        SnakeArmFlipRoll roll = snakearm_roll_random_flip_bit(flip_table);
        result.decision = roll.flip_bit;
        result.detail = A_byte_8114D64; /* the roll leaves its table's address */
        result.rng_seed_sign = roll.rng_seed_sign;
        break;
    }
    default:
        break; /* no handler exists past the six versions */
    }
    return result;
}

Next snakearmAI_8114CF2(void) {
    SnakeArmAIResult result = snakearm_update_ai(G(AIData, R4), G(BattleObject, R5), G(u8, A_byte_8114D64), R3);
    R0 = result.decision;
    R1 = result.detail;
    RETURN_TO_CALLER();
}

/* ── battle_stepCycleCounter3 ── */
#define CYCLE_COUNTER_MAX 3

/* Advance the object's 4-step cycle counter (0..3), restarting at 0 after 3. */
CycleStep step_cycle_counter(Rec_step_cycle_counter_object *object) {
    CycleStep step;

    step.wrapped = 0;
    step.count = (u32)object->unk_69 + 1;
    object->unk_69 = step.count;

    if (step.count > CYCLE_COUNTER_MAX) {
        step.count = 0;
        object->unk_69 = step.count;
        step.wrapped = 1;
    }
    return step;
}

/* battle_stepCycleCounter3(r5 = object) -> r0 = wrapped, r1 = count */
Next battle_stepCycleCounter3(void) {
    CycleStep step = step_cycle_counter(G(Rec_step_cycle_counter_object, R5));
    R0 = step.wrapped;
    R1 = step.count;
    RETURN_TO_CALLER();
}

/* ── snakearmAI_rollRandomFlipBit_8114D44 ── */
PositiveRngResult step_positive_rng(void);

enum { SNAKEARM_FLIP_INDEX_MASK = 0xF };

/* Pick SnakeArm's flip bit from the 16-entry random table. */
SnakeArmFlipRoll snakearm_roll_random_flip_bit(const u8 *flip_table) {
    PositiveRngResult rng = step_positive_rng();
    SnakeArmFlipRoll roll;

    roll.flip_bit = flip_table[rng.value & SNAKEARM_FLIP_INDEX_MASK];
    roll.rng_seed_sign = rng.seed_sign;
    return roll;
}

Next snakearmAI_rollRandomFlipBit_8114D44(void) {
    SnakeArmFlipRoll roll = snakearm_roll_random_flip_bit(G(u8, A_byte_8114D64));
    R0 = roll.flip_bit;
    R1 = A_byte_8114D64;
    RETURN_TO_CALLER();
}

/* ── snakearmAI_updateDirectionFlip ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_snakearmAI_updateDirectionFlip(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

/* Flip the snake arm's sprite direction unless the column offset from its panel to the
 * facing column equals its normal front direction. */
void update_direction_flip_snakearmAI_updateDirectionFlip(BattleObject *object) {
    u32 frontDirection = call_object_getFrontDirection_snakearmAI_updateDirectionFlip(object);
    u32 panelX = object->PanelX;
    u32 facingX = object->ExtraByte62;
    u32 columnOffset = facingX - panelX;
    bool flip = frontDirection != columnOffset;

    object->DirectionFlip = flip;
}

/* snakearmAI_updateDirectionFlip(r5 = battle object) */
Next snakearmAI_updateDirectionFlip(void) {
    update_direction_flip_snakearmAI_updateDirectionFlip(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── snakearmAI_getPanelXYBasedOnEnemyActorPanelX_8114D8E ── */
enum { SNAKE_ARM_REACH_COLUMNS = 2 };

/* Pick a panel toward the target in the user's row.
 * If both occupy the same column, Snake Arm reaches to the right. */
SnakeArmPanel snakearm_panel_toward_target(BattleObject *self, AIAttackVars *attack_vars) {
    s32 self_x = self->PanelX;
    BattleObject *target = attack_vars->TargetObjectPtr;
    s32 target_x = target->PanelX;
    SnakeArmPanel panel;

    if (target_x >= self_x) {
        panel.x = self_x + SNAKE_ARM_REACH_COLUMNS;
    } else {
        panel.x = self_x - SNAKE_ARM_REACH_COLUMNS;
    }
    panel.y = self->PanelY;
    return panel;
}

/* snakearmAI_getPanelXYBasedOnEnemyActorPanelX_8114D8E(r5 = self, r7 = attack vars)
 *   -> r0 = panel X, r1 = panel Y */
Next snakearmAI_getPanelXYBasedOnEnemyActorPanelX_8114D8E(void) {
    SnakeArmPanel panel = snakearm_panel_toward_target(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = panel.x;
    R1 = panel.y;
    RETURN_TO_CALLER();
}

/* ── snakearmAI_setDirectionFlipBasedOffEnemyPanelX_8114DAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_snakearmAI_setDirectionFlipBasedOffEnemyPanelX_8114DAC(
    BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

void snakearm_set_direction_flip(BattleObject *snakearm) {
    /* Check the default facing direction before deciding whether to flip. */
    snakearm->DirectionFlip = 0;
    s32 frontDirection = call_object_getFrontDirection_snakearmAI_setDirectionFlipBasedOffEnemyPanelX_8114DAC(snakearm);
    s32 panelX = snakearm->PanelX;
    s32 enemyPanelX = snakearm->ExtraByte62;
    s32 halfDistance = (enemyPanelX - panelX) >> 1;

    snakearm->DirectionFlip = frontDirection != halfDistance;
}

Next snakearmAI_setDirectionFlipBasedOffEnemyPanelX_8114DAC(void) {
    snakearm_set_direction_flip(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_resetObjectFieldsAndCollision_8114DF2 ── */
CollisionRefresh refresh_collision_data(BattleObject *obj, u32 hit_modifier_base, u32 self_table_arg,
                                        u32 target_table_arg);

enum {
    HIT_MODIFIER_BASE = 3,     /* collision refresh: base of the hit modifier */
    SELF_COLLISION_ARG = 0x3A, /* collision refresh: the object's own type table argument */
    TARGET_COLLISION_ARG = 2   /* collision refresh: the target type table argument */
};

typedef struct {
    u32 value;
    u32 firstOffset;
    u32 secondOffset;
} BattleObjectResetResult;

/* Clear the object's extra state, refresh its collision record and remember its panel.
 * Returns the cleared value and the offsets of the last two words cleared, which the
 * original leaves behind for its caller.
 * collision_addr is set from the last update_collision_data call. */
static BattleObjectResetResult reset_battle_object_state(BattleObject *object, u32 *collision_addr) {
    /* The extra word at this spot is cleared as two halfwords. */
    u16 *extraHalves = (u16 *)&object->ExtraWord84;
    extraHalves[0] = 0;
    extraHalves[1] = 0;
    object->ExtraWord74 = 0;
    object->ExtraByte69 = 0;

    *collision_addr = refresh_collision_data(object, HIT_MODIFIER_BASE, SELF_COLLISION_ARG, TARGET_COLLISION_ARG)
                          .self_damage.collision_addr;

    /* Remember the object's current panel. */
    u8 panelX = object->PanelX;
    u8 panelY = object->PanelY;
    object->ExtraByte6a = panelX;
    object->ExtraByte6b = panelY;

    object->ExtraWord7c = 0;
    object->ExtraWord80 = 0;

    return (BattleObjectResetResult){0, __builtin_offsetof(BattleObject, ExtraWord7c),
                                     __builtin_offsetof(BattleObject, ExtraWord80)};
}

Next battle_resetObjectFieldsAndCollision_8114DF2(void) {
    /* The collision refresh is entered with the hit modifier base in place; it stays there
     * unless the refresh itself replaces it. */
    R3 = HIT_MODIFIER_BASE;
    BattleObjectResetResult result = reset_battle_object_state(G(BattleObject, R5), &R3);
    R0 = result.value;
    R1 = result.firstOffset;
    R2 = result.secondOffset;
    SET_FLAGS_NZ(R2);
    RETURN_TO_CALLER();
}

/* ── battle_setStaminaDamageDisablerFromAiVersion ── */
/* Look up the stamina damage counter disabler for the object's AI version and store it on the battle
 * object. */
static void set_stamina_damage_disabler(BattleObject *object) {
    AIData *ai_data = object->AIDataPtr;
    u32 version = ai_data->Version_16;
    u32 disabler = byte_8114758[version];

    object->StaminaDamageCounterDisabler = disabler;
}

Next battle_setStaminaDamageDisablerFromAiVersion(void) {
    set_stamina_damage_disabler(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── snakearmAI_attack0xc_8114E44 ── */
SnakeArmActionResult snake_arm_start_action_8(BattleObject *object, u32 passthrough_value, bool carry, bool overflow);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
u32 quarter_index(u32 value, u32 total);
u32 spawn_snakearm_object(u32 panel_x, u32 panel_y, u32 extra_vars, u32 spawn_param, BattleObject *parent,
                          u32 *alliance_and_flip);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 set_attack_zero(u32 attack, BattleObject *object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 spawn_collision_region_if_panel_test(BattleObject *object, AIAttackVars *r7);

enum {
    JUMP_COLLISION_REGION = 1,
    JUMP_HEIGHT_PIXELS = 22,
    LANDING_SOUND = 0x1BE,
    LANDED_STEP_FRAMES = 0x17,
    ATTACK_AFTER_LANDING = 9
};

/* The snakearm's extra variables, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x1C];
    BattleObject *HelperObject;
    u32 LandingObject;
    u16 HelperTimer;
} SnakearmJumpVars;

/* One frame of the snakearm's jump; on the last frame it lands and hands over to the next attack. */
static u32 snakearm_update_jump(u32 spawnContext, BattleObject *snakearm, AIAttackVars *attackVars) {
    SnakearmJumpVars *jumpVars = (SnakearmJumpVars *)snakearm->ExtraVars;

    /* Retire the helper object when its timer expires. */
    s32 timer = jumpVars->HelperTimer - 1;
    jumpVars->HelperTimer = timer;
    if (timer <= 0) {
        jumpVars->HelperTimer = 0;
        snake_arm_start_action_8(jumpVars->HelperObject, 0, true, false);
        jumpVars->HelperObject = NULL;
    }

    set_collision_region_object_setCollisionRegion(snakearm, JUMP_COLLISION_REGION);

    /* Move horizontally and follow a sine arc. */
    snakearm->XCoord += snakearm->XVelocity;

    u32 angle = snakearm->ExtraHalf6e >> 8;
    u32 sine = math_sinTable[angle];
    snakearm->ZCoord = (sine * JUMP_HEIGHT_PIXELS) << 8;

    /* Select the animation for the current quarter of the jump. */
    u32 anim = quarter_index(snakearm->ExtraHalf64, snakearm->ExtraHalf66) + 1;
    if (anim != snakearm->ExtraByte68) {
        snakearm->CurAnim = anim;
        snakearm->ExtraByte68 = anim;
    }

    snakearm->ExtraHalf6e += snakearm->ExtraHalf6c;

    u32 frame = snakearm->ExtraHalf64 + 1;
    snakearm->ExtraHalf64 = frame;
    if (frame == snakearm->ExtraHalf66) {
        /* Land, spawn the new object, and release the reserved panel. */
        u32 panelX = snakearm->PanelX;
        u32 panelY = snakearm->PanelY;
        u32 allianceAndFlip = panelX;
        jumpVars->LandingObject =
            spawn_snakearm_object(panelX, panelY, (uintptr_t)snakearm, spawnContext, snakearm, &allianceAndFlip);
        play_sound_effect(LANDING_SOUND, panelY);

        snakearm->CurAnim = 0;
        snakearm->ZCoord = 0;
        attackVars->StepTimer = LANDED_STEP_FRAMES;
        set_attack_zero(ATTACK_AFTER_LANDING, snakearm);

        remove_panel_reserve(snakearm->ExtraByte6a, snakearm->ExtraByte6b, (uintptr_t)snakearm);
    }

    set_panels_from_object(snakearm);
    update_collision_panels_object_updateCollisionPanels(snakearm);
    return spawn_collision_region_if_panel_test(snakearm, attackVars);
}

Next snakearmAI_attack0xc_8114E44(void) {
    u32 spawnContext = R4;
    u32 object = R5;
    u32 callerValue = R6;
    R1 = snakearm_update_jump(spawnContext, G(BattleObject, object), G(AIAttackVars, R7));
    R4 = spawnContext;
    R5 = object;
    R6 = callerValue;
    RETURN_TO_CALLER();
}

/* ── snakearmAI_attack0x9_8114EFC ── */
SnakeArmActionResult snake_arm_start_action_8(BattleObject *object, u32 passthrough_value, bool carry, bool overflow);
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
void exit_attack_state_after_delay(AIAttackVars *attack, bool keep_animation, BattleObject *object);

enum {
    PANEL_FLAG_SHOWS_SNAKEARM = 0x10, /* SnakeArm is hidden on a panel without this flag */
    SECOND_ARM_LINK_OFFSET = 0x80     /* offset of the second arm link within the SnakeArm object */
};

/* The SnakeArm object's extra variables, layout as this function uses it: two linked arms and their countdowns. */
typedef struct {
    u8 pad_00[28];
    BattleObject *FirstArm;
    BattleObject *SecondArm;
    u16 FirstArmTimer;
    u16 SecondArmTimer;
} SnakeArmAttack9Vars;

/* End each linked SnakeArm action when its timer expires.
 * Returns the second countdown while it runs, else the offset of the second arm link. */
static u32 update_snakearm_attack9(BattleObject *snakearm, AIAttackVars *attack_vars, u32 snakearm_address) {
    SnakeArmAttack9Vars *vars = (SnakeArmAttack9Vars *)snakearm->ExtraVars;

    s32 first_timer = vars->FirstArmTimer - 1;
    vars->FirstArmTimer = first_timer;
    if (first_timer <= 0) {
        vars->FirstArmTimer = 0;
        snake_arm_start_action_8(vars->FirstArm, 0, false, false);
        vars->FirstArm = NULL;
    }

    /* Hide SnakeArm if its panel no longer has the required flag. */
    u32 panel_x = snakearm->PanelX;
    u32 panel_y = snakearm->PanelY;
    u32 panel_flags = find_panel_parameters(panel_x, panel_y).flags;
    if (!(panel_flags & PANEL_FLAG_SHOWS_SNAKEARM)) {
        snakearm->Flags &= ~OBJECT_FLAG_VISIBLE;
    }

    s32 second_timer = vars->SecondArmTimer - 1;
    vars->SecondArmTimer = second_timer;
    if (second_timer > 0) {
        return second_timer;
    }

    vars->SecondArmTimer = 0;
    snake_arm_start_action_8(vars->SecondArm, 0, false, false);
    vars->SecondArm = NULL;

    exit_attack_state_after_delay(attack_vars, true, (BattleObject *)(uintptr_t)snakearm_address);
    return SECOND_ARM_LINK_OFFSET;
}

Next snakearmAI_attack0x9_8114EFC(void) {
    u32 ai_state = R6;
    u32 attack_state = R7;
    R1 = update_snakearm_attack9(G(BattleObject, R5), G(AIAttackVars, R7), R5);
    R6 = ai_state;
    R7 = attack_state;
    RETURN_TO_CALLER();
}

/* ── snakearmRelated_divideR0By4_StoreIntoR1_SetR0To3If4_8114F52 ── */
/* Number of equal parts the range is split into. */
#define QUARTER_COUNT 4

/* BIOS Div (svc 6): signed quotient of numerator / denominator. */
static u32 bios_div_snakearmRelated_divideR0By4_StoreIntoR1_SetR0To3If4_8114F52(u32 numerator, u32 denominator) {
    return bios_divide(numerator, denominator).quotient;
}

/* Which quarter of `total` the value falls in: value / (total / 4), both signed.
 * A result of exactly 4 (value at the top of the range) is capped to 3. */
u32 quarter_index(u32 value, u32 total) {
    u32 quarter_size = bios_div_snakearmRelated_divideR0By4_StoreIntoR1_SetR0To3If4_8114F52(total, QUARTER_COUNT);
    u32 index = bios_div_snakearmRelated_divideR0By4_StoreIntoR1_SetR0To3If4_8114F52(value, quarter_size);

    if (index == QUARTER_COUNT) {
        return QUARTER_COUNT - 1;
    }
    return index;
}

/* snakearmRelated_..._8114F52(r0 = value, r1 = total) -> r0 = quarter index */
Next snakearmRelated_divideR0By4_StoreIntoR1_SetR0To3If4_8114F52(void) {
    R0 = quarter_index(R0, R1);
    RETURN_TO_CALLER();
}

/* ── battleCoordCalc_8114F6A ── */

static s32 bios_divide_coord(s32 numerator, s32 denominator) {
    return bios_divide(numerator, denominator).quotient;
}

enum { BATTLE_COORD_X, BATTLE_COORD_Y, BATTLE_COORD_Z, BATTLE_COORD_FULL_SCALE = 0x8000 };

/* Calculate the snake arm's movement and interpolation increment per step. */
BattleCoordStep calculate_battle_coord_step(const u32 *origin, s32 target_x, s32 target_y, s32 target_z, s32 steps) {
    s32 dx = target_x - origin[BATTLE_COORD_X];
    s32 dy = target_y - origin[BATTLE_COORD_Y];
    s32 dz = target_z - origin[BATTLE_COORD_Z];
    BattleCoordStep step;

    step.dx = bios_divide_coord(dx, steps);
    step.dy = bios_divide_coord(dy, steps);
    step.dz = bios_divide_coord(dz, steps);
    step.scale = bios_divide_coord(BATTLE_COORD_FULL_SCALE, steps);
    return step;
}

Next battleCoordCalc_8114F6A(void) {
    BattleCoordStep step = calculate_battle_coord_step(G(u32, R0), (s32)R1, (s32)R2, (s32)R3, (s32)R4);
    R0 = (u32)step.dx;
    R1 = (u32)step.dy;
    R2 = (u32)step.dz;
    R3 = (u32)step.scale;
    RETURN_TO_CALLER();
}

/* ── snakearmAI_setMovingThenCall_sub_80165B8_8114FAA ── */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
u32 reset_object_action_state_battle_ResetObjectActionState_80165B8(BattleObject *object);

/* Snake arm AI: mark the arm as unable to be slid (it is on the move), then
 * reset the object's action state. Returns the object's collision data, whose
 * flags were updated. */
static CollisionData *snake_arm_set_moving(BattleObject *object) {
    SetFlagResult flagResult = object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
    reset_object_action_state_battle_ResetObjectActionState_80165B8(object);
    return flagResult.collisionData;
}

/* snakearmAI_setMovingThenCall_sub_80165B8_8114FAA(r5 = battle object) -> r1 = its collision data
 * r5 is unchanged. */
Next snakearmAI_setMovingThenCall_sub_80165B8_8114FAA(void) {
    CollisionData *collisionData = snake_arm_set_moving(G(BattleObject, R5));
    R1 = (u32)(uintptr_t)collisionData;
    RETURN_TO_CALLER();
}

/* ── snakearmAI_8114FB8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 spawn_snakearm_object_spawnSnakearmRelatedObject_t1_0x22_80BE6D8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 params,
                                                                     BattleObject *parent_addr, u32 extraWord);
/* generated wrapper: spawnSnakearmRelatedObject_t1_0x22_80BE6D8 calls its typed function spawn_snakearm_object_spawnSnakearmRelatedObject_t1_0x22_80BE6D8 directly (C values, no guest registers) */
static inline void call_spawnSnakearmRelatedObject_t1_0x22_80BE6D8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 params,
                                                                   BattleObject *parent_addr, u32 extraWord) {
    spawn_snakearm_object_spawnSnakearmRelatedObject_t1_0x22_80BE6D8(arg0, arg1, arg2, arg3, params, parent_addr,
                                                                     extraWord);
}

/* Spawn the active objects in SnakeArm's seven-slot attack pattern. */
void spawn_snakearm_pattern(u32 spawnArg, u32 pattern, AIData *aiData, BattleObject *owner) {
    enum { SLOT_COUNT = 7, SLOT_EMPTY = 0xFF };
    u8 version = aiData->Version_16;
    u8 *slotTypes = off_8115010[pattern];

    for (u32 slot = 0; slot < SLOT_COUNT; ++slot) {
        u8 type = slotTypes[slot];
        if (type == SLOT_EMPTY) {
            continue;
        }

        /* one row of slot parameters per AI version */
        u8 *parameters = off_8115004[pattern];
        u8 parameter = parameters[version * SLOT_COUNT + slot];
        u8 x = owner->ExtraByte62;
        u8 y = owner->ExtraByte63;

        call_spawnSnakearmRelatedObject_t1_0x22_80BE6D8(x, y, version, parameter, type, owner, spawnArg);
    }
}

Next snakearmAI_8114FB8(void) {
    u32 pattern = R1, aiData = R4, owner = R5, saved6 = R6, saved7 = R7;
    spawn_snakearm_pattern(R0, pattern, G(AIData, aiData), G(BattleObject, owner));
    R1 = pattern;
    R4 = aiData;
    R5 = owner;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── snakearmAI_spawnCollisionRegionIfPanelTest_8115028 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPosition_convertXYToPanelXY_800E258 position_to_panel(s32 x, s32 y);
typedef struct {
    u32 column;
    u32 row;
} call_convertXYToPanelXY_800E258_result_snakearmAI_spawnCollisionRegionIfPanelTest_8115028;
/* generated wrapper: convertXYToPanelXY_800E258 calls its typed function position_to_panel directly (C values, no guest registers) */
static inline call_convertXYToPanelXY_800E258_result_snakearmAI_spawnCollisionRegionIfPanelTest_8115028
call_convertXYToPanelXY_800E258_snakearmAI_spawnCollisionRegionIfPanelTest_8115028(u32 r0, u32 r1) {
    PanelPosition_convertXYToPanelXY_800E258 result = position_to_panel((s32)r0, (s32)r1);
    return (call_convertXYToPanelXY_800E258_result_snakearmAI_spawnCollisionRegionIfPanelTest_8115028){result.column,
                                                                                                       result.row};
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_snakearmAI_spawnCollisionRegionIfPanelTest_8115028(u32 object,
                                                                                                    u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

u32 snakearm_spawn_collision_region(u32 panelX, u32 panelY, const AIAttackVars *attackVars,
                                    BattleObject *templateObject);

/* Panel parameter flag that must be set for the collision region to spawn. */
#define SNAKEARM_PANEL_TEST_MASK 0x800000

/* Looks up the panel the snake arm is moving onto (its X plus X velocity, and its Y)
 * and spawns a collision region there if that panel has the tested flag.
 * Returns the panel row, or whatever the spawn routine returns. */
u32 spawn_collision_region_if_panel_test(BattleObject *object, AIAttackVars *attack_vars_address) {
    u32 next_x = object->XCoord + object->XVelocity;
    u32 y = object->YCoord;
    call_convertXYToPanelXY_800E258_result_snakearmAI_spawnCollisionRegionIfPanelTest_8115028 panel =
        call_convertXYToPanelXY_800E258_snakearmAI_spawnCollisionRegionIfPanelTest_8115028(next_x, y);

    u32 panel_flags =
        call_object_getPanelParameters_snakearmAI_spawnCollisionRegionIfPanelTest_8115028(panel.column, panel.row);
    if (!(panel_flags & SNAKEARM_PANEL_TEST_MASK)) {
        return panel.row;
    }

    return snakearm_spawn_collision_region(panel.column, panel.row, attack_vars_address, object);
}

/* snakearmAI_spawnCollisionRegionIfPanelTest_8115028(r5 = snake arm object, r7 = attack variables) -> r1
 * r5 is unchanged. */
Next snakearmAI_spawnCollisionRegionIfPanelTest_8115028(void) {
    R1 = spawn_collision_region_if_panel_test(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── snakearmAI_spawnCollisionRegion_811504C ── */
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

/* Packed color bytes that object_spawnCollisionRegion stores in the region's extra vars. */
static const u32 COLLISION_REGION_COLOR_BYTES = 0x0605FF01;

/* The attack's base damage (low half) and extra damage (high half) in one word. */
static u32 snakearm_pack_damage(const AIAttackVars *attackVars) {
    u32 damage = attackVars->Damage;
    u32 extraDamage = attackVars->ExtraDamage;

    return damage | (extraDamage << 16);
}

/* Spawn SnakeArm's collision region on the given panel, using the attack's init flag as its element. */
/* Returns the region's panel column. */
u32 snakearm_spawn_collision_region(u32 panelX, u32 panelY, const AIAttackVars *attackVars,
                                    BattleObject *templateObject) {
    return spawn_collision_region_impl(panelX, panelY, attackVars->HitElementFlags, 0, COLLISION_REGION_COLOR_BYTES,
                                       templateObject, snakearm_pack_damage(attackVars), 0)
        .panel_x;
}

/* snakearmAI_spawnCollisionRegion_811504C(r0 = panel x, r1 = panel y, r5 = object, r7 = attack vars) -> r1 */
Next snakearmAI_spawnCollisionRegion_811504C(void) {
    R1 = snakearm_spawn_collision_region(R0, R1, G(AIAttackVars, R7), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── snakearmAI_8115074 ── */
AddStatusResult status_list_add(u32 param0, u32 param1, BattleObject *object);
void blind_visual_handled_here(BattleObject *obj);

/* Restore SnakeArm's visibility once the pending flag is set. */
SnakearmRestoreResult snakearm_restore_visibility(BattleObject *snakearm, u32 list_scan_value) {
    SnakearmRestoreResult result = {
        {0, 0, list_scan_value, 0, 0},
        {snakearm, 0, &eToolkit},
    };

    if (snakearm->ExtraVars[SNAKEARM_EV_1] == 0) {
        return result;
    }

    snakearm->ExtraVars[SNAKEARM_EV_1] = 0;
    result.claim = status_list_add(0, 0, snakearm);
    snakearm->Flags |= OBJECT_FLAG_VISIBLE;
    blind_visual_handled_here(snakearm);
    return result;
}

Next snakearmAI_8115074(void) {
    u32 saved4 = R4, saved6 = R6, saved7 = R7;
    SnakearmRestoreResult result = snakearm_restore_visibility(G(BattleObject, R5), R3);
    R1 = result.blind.r1;
    R4 = saved4;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── nullsub_8115098 ── */
/* Empty callback. The original returns immediately. */
void noop_8115098(void) {
}

Next nullsub_8115098(void) {
    noop_8115098();
    RETURN_TO_CALLER();
}
