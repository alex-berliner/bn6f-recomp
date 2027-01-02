/*
 * battle/enemies/fighter_plane_ai.c
 * The AI of the virus FgtrPlne.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── aiAttack_dispatchHitElementHandler_8113330 ── */
u32 start_slide_aiAttack_beginSlideMove_8113350(BattleObject *object, AIState *aiState, AIAttackVars *attackVars);
u32 advance_move_step_battleObject_advanceMoveStep_811339A(BattleObject *battle_obj, AIState *ai_state,
                                                           AIAttackVars *attack_vars);
ExitDelayOutcome count_down_then_exit_attack(BattleObject *object, u32 useAltExit, AIAttackVars *attackVars,
                                             u32 incomingExitData, u32 incomingAiData);

/* AttackStep values (byte offsets into the handler table) */
enum { SLIDE_MOVE_START = 0, SLIDE_MOVE_ADVANCE = 4, SLIDE_MOVE_EXIT = 8 };

/* Runs the current step of an attack that slides and then strikes. Returns what the step leaves, which some
 * callers hand on. */
u32 dispatch_slide_move_step(BattleObject *object, AIState *state, AIAttackVars *vars) {
    u32 left_value = off_8113344[vars->AttackStep / sizeof(*off_8113344)];

    switch (vars->AttackStep) {
    case SLIDE_MOVE_START:
        left_value = start_slide_aiAttack_beginSlideMove_8113350(object, state, vars);
        break;
    case SLIDE_MOVE_ADVANCE:
        left_value = advance_move_step_battleObject_advanceMoveStep_811339A(object, state, vars);
        break;
    case SLIDE_MOVE_EXIT:
        left_value = count_down_then_exit_attack(object, true, vars, left_value, 0).exitData;
        break;
    default: /* past the handler table */
        break;
    }
    return left_value;
}

/* aiAttack_dispatchHitElementHandler_8113330(r5 = battle object) -> r1 */
Next aiAttack_dispatchHitElementHandler_8113330(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R1 = dispatch_slide_move_step(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_beginSlideMove_8113350 ── */
bool object_can_move(BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
FrontDirection front_direction_of(BattleObject *obj);
u32 advance_move_step_battleObject_advanceMoveStep_811339A(BattleObject *battle_obj, AIState *ai_state,
                                                           AIAttackVars *attack_vars);
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);

/* Sound effect played when a slide reserves its destination panel (0xAA + 0xFF in the original). */
#define SFX_SLIDE_PANEL_RESERVED 0x1A9

/* Numerator of the slide step-timer division (BIOS Div). */
#define SLIDE_TIME_NUMERATOR 0x280000

/* Reserve the panel the object is sliding onto and play the reservation sound. */
static void reserve_destination_panel(BattleObject *object) {
    u32 panelX = object->PanelX;
    object->FuturePanelX = panelX;
    u32 panelY = object->PanelY;
    object->FuturePanelY = panelY;

    reserve_panel_result reserved = reserve_panel(panelX, panelY, (ObjectHeader *)object);
    /* The sound takes what the reservation left as its parameter. */
    play_sound_effect(SFX_SLIDE_PANEL_RESERVED, reserved.panel_flags_or_reserver);
}

/* Set the object's slide velocity from its facing and set up the step timers. */
static void set_slide_velocity(BattleObject *object, AIAttackVars *attackVars) {
    u32 facing = front_direction_of(object).facing_multiplier;
    u32 slideSpeed = attackVars->ScratchVarWord;
    object->XVelocity = facing * slideSpeed;

    u32 stepTime = bios_divide(SLIDE_TIME_NUMERATOR, slideSpeed).quotient;
    attackVars->StepTimer = stepTime;
    attackVars->ChargeCycles = stepTime;
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_START;
}

/* Start a slide for the object. If it cannot move, leave the attack state instead.
 * Returns the value the last step (leaving the attack, or the first movement step) hands back to the caller. */
u32 start_slide_aiAttack_beginSlideMove_8113350(BattleObject *object, AIState *aiState, AIAttackVars *attackVars) {
    if (!object_can_move(object)) {
        return exit_attack_state_object_exitAttackState_801171C(object).ai_or_collision_data;
    }

    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
    if (aiState->TurnCounter == 1) {
        reserve_destination_panel(object);
    }

    set_slide_velocity(object, attackVars);
    return advance_move_step_battleObject_advanceMoveStep_811339A(object, aiState, attackVars);
}

/* aiAttack_beginSlideMove_8113350(r5 = object, r6 = AI state, r7 = attack vars) -> r1 */
Next aiAttack_beginSlideMove_8113350(void) {
    u32 saved_r4 = R4;
    u32 return_addr = LR;
    R1 = start_slide_aiAttack_beginSlideMove_8113350(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    R4 = saved_r4;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battleObject_advanceMoveStep_811339A ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
u32 set_panels_from_object(BattleObject *obj);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
FrontDirection front_direction_of(BattleObject *obj);
void set_coordinates_from_panels(BattleObject *battleObject);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
u32 set_collision_panels_to_current(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);

enum {
    REGION_RESET_COLLISION_FLAGS = 0xC000000, /* collision results that drop the object out of its region */
    MOVE_COLLISION_REGION = 1,
    RIGHT_BORDER_COLUMN = 7,         /* the left border column is 0 */
    WRAP_AROUND_COLUMNS = 6,         /* shift from an invalid column back onto the field */
    IMPACT_EFFECT_HEIGHT = 0x100000, /* added to the object's Z for the impact effect */
    IMPACT_EFFECT_PARAMS = 0x14,
    MOVE_END_CLEARED_FLAGS = 0x40 /* object flags dropped when the move is committed */
};

/* Advance one movement step for an AI-controlled battle object during an attack sequence.
 * Manages collision region updates, arena-boundary effects, panel validation,
 * and the final commit of movement once the step timer expires.
 * Returns the value left by the last relevant collision, coordinate or exit call. */
u32 advance_move_step_battleObject_advanceMoveStep_811339A(BattleObject *battle_obj, AIState *ai_state,
                                                           AIAttackVars *attack_vars) {
    /* If the move's collision flags demand a region reset, save the panel
     * coordinate and clear the collision region */
    CollisionData *col_data = battle_obj->CollisionDataPtr;
    u32 col_flags = col_data->FlagsFromCollision;
    if (col_flags & REGION_RESET_COLLISION_FLAGS) {
        attack_vars->ScratchPointerOrPanel = battle_obj->PanelXY;
        clear_collision_region_object_clearCollisionRegion(battle_obj);
    }

    /* Restore collision region when the object shifted to a new panel */
    if (battle_obj->PanelXY != attack_vars->ScratchPointerOrPanel) {
        set_collision_region_object_setCollisionRegion(battle_obj, MOVE_COLLISION_REGION);
    }

    /* Advance X position by horizontal velocity */
    battle_obj->XCoord += battle_obj->XVelocity;
    set_panels_from_object(battle_obj);

    /* Check arena boundary: if panelX is at a border column or the panel
     * parameters allow the move, the normal update path applies;
     * otherwise spawn a boundary-hit effect */
    u8 panel_x = battle_obj->PanelX;
    bool boundary_hit = false;

    if (panel_x != 0 && panel_x != RIGHT_BORDER_COLUMN) {
        u32 check = check_panel_flags(panel_x, battle_obj->PanelY, attack_vars->AiAttackParamWord,
                                      attack_vars->PanelParamFlags2)
                        .result;

        if (check == 0) {
            /* Object walked into an obstacle: spawn impact effect */
            spawn_effect_object_0(battle_obj->XCoord, battle_obj->YCoord, battle_obj->ZCoord + IMPACT_EFFECT_HEIGHT,
                                  IMPACT_EFFECT_PARAMS);
            attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_LONG;
            ai_state->TurnCounter = 0;
            attack_vars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
            boundary_hit = true;
        }
    }

    if (!boundary_hit) {
        /* Refresh collision panels for the new position */
        u32 delta_y = update_collision_panels_object_updateCollisionPanels(battle_obj).delta_y;

        /* Tick step timer; if still counting, this step is not done yet */
        s32 remaining = attack_vars->StepTimer - 1;
        attack_vars->StepTimer = remaining;
        if (remaining > 0) {
            return delta_y;
        }

        /* Timer expired: validate the landing panel */
        if (check_current_panel(battle_obj).resultX == 0) {
            /* Invalid panel: adjust panelX by facing-direction offset */
            u32 direction = front_direction_of(battle_obj).facing_multiplier;
            battle_obj->PanelX -= direction * WRAP_AROUND_COLUMNS;

            /* Pick panel Y: use target's row mid-turn if AI-data supports it,
             * otherwise fall back to the reserved future row */
            if (ai_state->TurnCounter == 1) {
                BattleObject *target = attack_vars->TargetObjectPtr;
                AIData *ai_data = battle_obj->AIDataPtr;
                if (target != NULL && ai_data->Version_16 != 0) {
                    battle_obj->PanelY = target->PanelY;
                } else {
                    battle_obj->PanelY = battle_obj->FuturePanelY;
                }
            } else {
                battle_obj->PanelY = battle_obj->FuturePanelY;
            }
        }

        /* If future X still differs, snap to coordinates and reload charge timer */
        if (battle_obj->FuturePanelX != battle_obj->PanelX) {
            set_coordinates_from_panels(battle_obj);
            u32 snapped_y = battle_obj->YCoord;
            attack_vars->StepTimer = attack_vars->ChargeCycles;
            return snapped_y;
        }
    }

    /* Commit future panels to current unless mid-turn (turnCounter == 1 waits) */
    if (ai_state->TurnCounter != 1) {
        u8 future_x = battle_obj->FuturePanelX;
        battle_obj->PanelX = future_x;
        u8 future_y = battle_obj->FuturePanelY;
        battle_obj->PanelY = future_y;
        remove_panel_reserve(future_x, future_y, (uintptr_t)battle_obj);
    }

    /* Finalize position, collision, and movement flags */
    set_coordinates_from_panels(battle_obj);
    set_collision_panels_to_current(battle_obj);
    clear_object_flags(MOVE_END_CLEARED_FLAGS, battle_obj);
    object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, battle_obj);
    u32 last_value = set_collision_region_object_setCollisionRegion(battle_obj, MOVE_COLLISION_REGION);

    /* Exit attack state unless attack step is already finalised */
    if (attack_vars->AttackStep != AI_ATTACK_STEP_NEXT_STEP) {
        last_value = exit_attack_state_object_exitAttackState_801171C(battle_obj).ai_or_collision_data;
    }

    return last_value;
}

/* battleObject_advanceMoveStep_811339A(r5 = battle object, r6 = AI state, r7 = attack vars) -> r1 */
Next battleObject_advanceMoveStep_811339A(void) {
    R1 = advance_move_step_battleObject_advanceMoveStep_811339A(G(BattleObject, R5), G(AIState, R6),
                                                                G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_dispatchAttackStateHandler_811348E ── */
/* Jump table for the AI attack-state step, indexed by the AttackStep byte:
 *   0: battle_beastAiChargeShotStep_81134B0
 *   1: ai_stepTargetPanelRepeatAttack
 *   2: ai_restartAttackAnimOnLoop
 *   3: genericAI_exitAttackStateAffterDelay_81097B4
 * (A_off_81134A0 points at the first entry.) */

/* the handlers of off_81134A0 (typed functions, called directly) */
u32 ai_charge_step_battle_beastAiChargeShotStep_81134B0(BattleObject *battle_obj, AIAttackVars *ai_vars,
                                                        u32 carried_value);
TargetPanelRepeatResult step_target_panel_repeat_attack(BattleObject *attacker, AIAttackVars *attack,
                                                        u32 incoming_value, u32 incoming_extra);
ObjectSprite *restart_attack_anim_on_loop(BattleObject *obj, AIAttackVars *aiVars);
void exit_attack_state_after_delay(AIAttackVars *attack, bool keep_animation, BattleObject *object);

/* Selectors of off_81134A0 (a byte offset; the ROM words, in order: 0x081134b1, 0x08113511, 0x081135a5, 0x081097b5). */
enum {
    RUN_BATTLE_BEAST_AI_CHARGE_SHOT_STEP_81134B0 = 0,
    RUN_AI_STEP_TARGET_PANEL_REPEAT_ATTACK = 4,
    RUN_AI_RESTART_ATTACK_ANIM_ON_LOOP = 8,
    RUN_GENERIC_AI_EXIT_ATTACK_STATE_AFFTER_DELAY_81097B4_811348E = 12,
};

enum {
    STEP_ANIMATION_LOOP_END = 0x80
}; /* frame attribute bit the restart step tests last; it leaves it for the caller */

/* Run one step of the current AI attack state: read the AttackStep byte from the AI attack
 * vars block, pick the matching handler from the jump table and call it. r5/r6/r10 are not
 * touched here; the handler receives and preserves them as its own context. */
static void run_attack_state_step(AIAttackVars *ai_vars, BattleObject *object, u32 incoming_extra, u32 *last_value) {
    u32 element = ai_vars->AttackStep;
    *last_value =
        off_81134A0[element / sizeof(*off_81134A0)]; /* the original enters the handler with this in the register */
    switch (element) {
    case RUN_BATTLE_BEAST_AI_CHARGE_SHOT_STEP_81134B0:
        *last_value = ai_charge_step_battle_beastAiChargeShotStep_81134B0(object, ai_vars, *last_value);
        break;
    case RUN_AI_STEP_TARGET_PANEL_REPEAT_ATTACK: {
        TargetPanelRepeatResult result = step_target_panel_repeat_attack(object, ai_vars, *last_value, incoming_extra);
        *last_value = result.last_value;
        break;
    }
    case RUN_AI_RESTART_ATTACK_ANIM_ON_LOOP:
        restart_attack_anim_on_loop(object, ai_vars);
        *last_value = STEP_ANIMATION_LOOP_END;
        break;
    case RUN_GENERIC_AI_EXIT_ATTACK_STATE_AFFTER_DELAY_81097B4_811348E:
        exit_attack_state_after_delay(ai_vars, true, object);
        break;
    default: /* out of domain: byte offset 16 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b550) */
        break;
    }
}

/* ai_dispatchAttackStateHandler_811348E: dispatch the AI attack-state handler selected by AttackStep (r7).
 * r1/r5/r8-r12 arrive at the caller straight from the handler itself. */
Next ai_dispatchAttackStateHandler_811348E(void) {
    run_attack_state_step(G(AIAttackVars, R7), G(BattleObject, R5), R3, &R1);
    RETURN_TO_CALLER();
}

/* ── battle_beastAiChargeShotStep_81134B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_81134B0(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

OtherAlliancePanels count_column_panels_of_other_alliance(u32 panel_x, u32 alliance);
/* generated wrapper: battle_countAdjacentPanelsOfOtherAlliance_800D5F0 calls its typed function count_column_panels_of_other_alliance directly (C values, no guest registers) */
static inline u32 call_battle_countAdjacentPanelsOfOtherAlliance_800D5F0(u32 panel_x, u32 alliance) {
    return count_column_panels_of_other_alliance(panel_x, alliance).count;
}

CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
/* generated wrapper: object_setCounterTime calls its typed function set_counter_time directly (C values, no guest registers) */
static inline void call_object_setCounterTime(u32 value, BattleObject *obj) {
    set_counter_time(value, obj, 0);
}

SpawnOwnedResult spawn_owned_object54(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, BattleObject *owner);
typedef struct {
    u32 object;
    u32 leftover;
} call_battle_spawnOwnedObject54_result_sub_81134B0;
/* generated wrapper: battle_spawnOwnedObject54 calls its typed function spawn_owned_object54 directly (C values, no guest registers) */
static inline call_battle_spawnOwnedObject54_result_sub_81134B0 call_battle_spawnOwnedObject54_sub_81134B0(
    u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, BattleObject *owner) {
    SpawnOwnedResult result = spawn_owned_object54(arg0, arg1, arg2, arg3, arg4, owner);
    return (call_battle_spawnOwnedObject54_result_sub_81134B0){(u32)(uintptr_t)result.object, result.first_param};
}

enum {
    CHARGE_SHOT_CYCLES = 9,
    PANELS_PER_COLUMN = 3, /* all three adjacent panels belong to the other side */
    CHARGE_SHOT_COUNTER_FRAMES = 0x1E,
    CHARGE_SHOT_SPAWN_PARAM = 0x12810 /* fifth spawn parameter of the charge shot */
};

/* AI charge-attack step for the beast-type enemy.
 *
 * Runs every frame while the enemy winds up its charged shot:
 *  - On the first frame it picks a default attack element, switches to the
 *    wind-up animation and starts the step timer.
 *  - While that timer still has time it just counts it down and returns.
 *  - When it expires the enemy plays the charge animation, picks its target
 *    panel by walking forward along its facing direction until the candidate
 *    panel borders all three rows of the opposing alliance, re-arms the
 *    counter timer, spawns the charge shot and records the attack step.
 *
 * Returns the value passed in while still charging, and the spawn helper's
 * second result once the shot has been created. */
u32 ai_charge_step_battle_beastAiChargeShotStep_81134B0(BattleObject *battle_obj, AIAttackVars *ai_vars,
                                                        u32 carried_value) {
    /* First frame: default element, wind-up animation, wind-up timer. */
    if (ai_vars->StepInitialized == 0) {
        ai_vars->StepInitialized = 1;
        battle_obj->CurAnim = 1;
        ai_vars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
    }

    /* Count the wind-up down one frame; keep charging while time is left. */
    s32 timer = ai_vars->StepTimer - 1;
    ai_vars->StepTimer = timer;
    if (timer > 0) {
        return carried_value;
    }

    /* Wind-up over: charge animation, new charge cycle, target row 1. */
    battle_obj->CurAnim = CUR_ANIM_SETTLE;
    ai_vars->ChargeCycles = CHARGE_SHOT_CYCLES;
    ai_vars->TargetPanelY = 1;

    /* Scan forward from our panel along the facing direction until the
     * candidate panel borders all three rows of the opposing alliance. */
    s32 dir = call_object_getFrontDirection_sub_81134B0(battle_obj);
    u32 target_x = battle_obj->PanelX + dir;

    while (call_battle_countAdjacentPanelsOfOtherAlliance_800D5F0(target_x, battle_obj->Alliance) !=
           PANELS_PER_COLUMN) {
        target_x += dir;
    }

    ai_vars->TargetPanelX = target_x;

    /* Arm the shot's counter timer. */
    call_object_setCounterTime(CHARGE_SHOT_COUNTER_FRAMES, battle_obj);

    /* Spawn the charge shot owned by this object. */
    call_battle_spawnOwnedObject54_result_sub_81134B0 shot =
        call_battle_spawnOwnedObject54_sub_81134B0(0, 0, 1, 0, CHARGE_SHOT_SPAWN_PARAM, battle_obj);
    battle_obj->ExtraWord68 = shot.object;
    ai_vars->StepAndInitFlag = AI_ATTACK_STEP_START;

    return shot.leftover;
}

/* battle_beastAiChargeShotStep_81134B0(r5 = battle object, r7 = AI attack vars, r1 = pass-through) -> r1.
 * The original brackets the whole body with push {r4,r6} / pop {r4,r6}; the
 * callees on the firing path leave their own values in r4 and r6, so the
 * adapter restores both exactly as the original's pop does. */
Next battle_beastAiChargeShotStep_81134B0(void) {
    u32 keep_r4 = R4, keep_r6 = R6;
    R1 = ai_charge_step_battle_beastAiChargeShotStep_81134B0(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    R4 = keep_r4;
    R6 = keep_r6;
    RETURN_TO_CALLER();
}

/* ── ai_stepTargetPanelRepeatAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpawnTypeD3Result spawn_typeD3_object(u32 panelX, u32 panelY, u32 element, u32 z, u32 spawnParams,
                                      BattleObject *sourceObj, u32 damage);
typedef struct {
    u32 panelX;
    u32 value;
} call_battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84_result_ai_stepTargetPanelRepeatAttack;
/* generated wrapper: battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84 calls its typed function spawn_typeD3_object directly (C values, no guest registers) */
static inline call_battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84_result_ai_stepTargetPanelRepeatAttack
call_battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84_ai_stepTargetPanelRepeatAttack(
    u32 panelX, u32 panelY, u32 element, u32 z, u32 spawnParams, BattleObject *sourceObj, u32 damage) {
    SpawnTypeD3Result result = spawn_typeD3_object(panelX, panelY, element, z, spawnParams, sourceObj, damage);
    return (call_battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84_result_ai_stepTargetPanelRepeatAttack){
        result.panelX, result.r3};
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_stepTargetPanelRepeatAttack(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

u32 set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(BattleObject *object, u32 previous_value);

enum {
    REPEAT_PATTERN_CYCLES = 8, /* charge cycles covered by the panel pattern */
    REPEAT_FIRST_COLUMN = 1,
    REPEAT_LAST_COLUMN = 6,
};

TargetPanelRepeatResult step_target_panel_repeat_attack(BattleObject *attacker, AIAttackVars *attack,
                                                        u32 incoming_value, u32 incoming_extra) {
    /* Both values pass through unchanged unless a step below replaces them. */
    u32 leftover_value = incoming_value;
    u32 leftover_extra = incoming_extra;

    /* Spawn one attack per target panel and start its delay. */
    if (attack->StepInitialized == 0) {
        attack->StepInitialized = 1;

        u32 x = attack->TargetPanelX;
        u32 y = attack->TargetPanelY;
        u32 boost = attack->AttackBoost2;
        u32 damage = attack->DamageAndExtraDamage;

        call_battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84_result_ai_stepTargetPanelRepeatAttack spawn =
            call_battle_spawnTypeD3ObjectWithPanelElementAndDamage_80DFF84_ai_stepTargetPanelRepeatAttack(
                x, y, 0, 0, boost << 8, attacker, damage);
        leftover_value = spawn.panelX;
        leftover_extra = spawn.value;

        attack->StepTimer = attack->AttackBoost2;
    }

    s32 timer = attack->StepTimer - 1;
    attack->StepTimer = timer;
    if (timer > 0) {
        return (TargetPanelRepeatResult){leftover_value, leftover_extra};
    }

    u32 remaining = attack->ChargeCycles - 1u;
    attack->ChargeCycles = remaining;

    if (remaining != 0) {
        /* Follow the panel pattern, mirrored for the attacker's facing. */
        u32 direction = call_object_getFrontDirection_ai_stepTargetPanelRepeatAttack(attacker);
        remaining = attack->ChargeCycles;
        const Rec_byte_8113594 *offset = &byte_8113594[(REPEAT_PATTERN_CYCLES - remaining)];
        u32 dx = direction * offset->unk_00;
        s32 dy = offset->unk_01;

        leftover_value = dy;
        leftover_extra = 1;

        s32 y = attack->TargetPanelY + dy;
        attack->TargetPanelY = y;

        s32 x = attack->TargetPanelX + dx;
        attack->TargetPanelX = x;

        /* Check the full coordinate before byte truncation. */
        if (x >= REPEAT_FIRST_COLUMN && x <= REPEAT_LAST_COLUMN) {
            attack->StepInitialized = 0;
            return (TargetPanelRepeatResult){leftover_value, leftover_extra};
        }
    }

    /* Finish when the pattern ends or leaves the battlefield. */
    attacker->CurAnim = CUR_ANIM_ANIM_WAIT;
    BattleObject *linked_object = attacker->ExtraObject68;
    leftover_value = set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(linked_object, leftover_value);
    attacker->ExtraWord68 = 0;
    attack->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;

    return (TargetPanelRepeatResult){leftover_value, leftover_extra};
}

Next ai_stepTargetPanelRepeatAttack(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    TargetPanelRepeatResult result = step_target_panel_repeat_attack(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    R1 = result.last_value;
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── ai_restartAttackAnimOnLoop ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

enum {
    FRAME_ATTR_LOOP_END = 0x80 /* frame attribute bit: the animation has reached its loop end */
};

/* Restart an AI enemy's attack animation once its current animation frame
 * reports the "loop end" bit in its frame parameters:
 * - reset the object's current animation to 0 (restart from the first frame),
 * - reload the step timer with the attack's full duration,
 * - set the attack step back to 0xC.
 * Returns the object's sprite, as looked up while reading the frame parameters. */
ObjectSprite *restart_attack_anim_on_loop(BattleObject *obj, AIAttackVars *aiVars) {
    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)obj);

    if (frame.attr_flags & FRAME_ATTR_LOOP_END) {
        obj->CurAnim = 0;
        aiVars->StepTimer = aiVars->AttackDuration;
        aiVars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
    }
    return frame.sprite;
}

Next ai_restartAttackAnimOnLoop(void) {
    ObjectSprite *sprite = restart_attack_anim_on_loop(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = FRAME_ATTR_LOOP_END;
    RETURN_TO_CALLER();
}

/* ── battle_spawnAndStoreLinkedObj3_8113626 ── */
LinkedSpawnResult_battle_spawnLinkedType1Obj3 spawn_linked_type1_obj3(u32 x, u32 y, u32 extraVars, u32 params,
                                                                      BattleObject *parent);

enum {
    CHILD_EXTRA_VARS = 0,          /* extra var handed to the spawned child */
    PARENT_Z_AFTER_SPAWN = 8 << 16 /* Z position given to the spawning object (16.16 fixed point) */
};

/* Spawn a linked Type 1 Obj3 child, record its pointer in the spawning object's
 * extra vars, and set the spawning object's Z position.
 * Returns the extra var value that was handed to the child. */
static u32 spawn_and_store(u32 x, u32 y, u32 params, BattleObject *parent) {
    LinkedSpawnResult_battle_spawnLinkedType1Obj3 spawn =
        spawn_linked_type1_obj3(x, y, CHILD_EXTRA_VARS, params, parent);

    parent->ExtraWord60 = (uintptr_t)spawn.obj; /* 0 if the spawn failed */
    parent->ZCoord = PARENT_Z_AFTER_SPAWN;
    parent->ExtraWord68 = 0;
    return CHILD_EXTRA_VARS;
}

/* battle_spawnAndStoreLinkedObj3_8113626(r1 r2 r4 r5 lr) -> r3, r5 */
Next battle_spawnAndStoreLinkedObj3_8113626(void) {
    u32 object = R5;
    R3 = spawn_and_store(R1, R2, R4, G(BattleObject, R5));
    R5 = object; /* the spawning object stays current for the caller */
    RETURN_TO_CALLER();
}

/* ── battle_objectTickExtraVarsThenDispatch_811363C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void reset_battle_object_phase_sub_80B8A0A(BattleObject *object);
/* generated wrapper: battle_setObjectPhase8_80B8A0A calls its typed function reset_battle_object_phase_sub_80B8A0A directly (C values, no guest registers) */
static inline void call_sub_80B8A0A(BattleObject *object) {
    reset_battle_object_phase_sub_80B8A0A(object);
}

u32 set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(BattleObject *object, u32 previous_value);
void update_object_dispatch_phase(BattleObject *object, u32 r2, u32 r3);

/* Per-frame tick for one battle object.
 *
 * While the object is still in phase 0 and has a linked object in its extra
 * variables, set that object to phase 8 and rewind the timer of the second
 * linked object to 8. Then hand the object to the shared phase dispatcher,
 * which performs the per-phase update. The values after the object are only
 * passed through to the dispatcher. */
static void object_phase_tick(BattleObject *object, u32 dispatch_value, u32 battle_state) {
    /* Phase 0 only: fire the linked action once and rewind its timer. */
    if (object->CurPhase == 0) {
        BattleObject *linked = object->ExtraObject60;
        if (linked != NULL) {
            call_sub_80B8A0A(linked);

            set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(object->ExtraObject68, 0);
        }
    }

    update_object_dispatch_phase(object, dispatch_value, battle_state);
}

Next battle_objectTickExtraVarsThenDispatch_811363C(void) {
    u32 saved_r5 = R5;
    object_phase_tick(G(BattleObject, R5), R2, R3);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── ai_dispatchScriptStateHandler_811365A ── */
u32 set_version_timer_start_attack9(AIData *ai_data, BattleObject *object, AIState *ai_state,
                                    AIAttackVars *attack_vars);
void pick_turn_attack(BattleObject *obj, AIState *aiState, AIAttackVars *attackVars, AIData *aiData);

/* Script ids of the handler table; each is the byte offset of its table entry. */
enum { AI_SCRIPT_START_ATTACK9 = 0, AI_SCRIPT_PICK_TURN_ATTACK = 4 };

/* Runs the AI state handler chosen by the state's script id. The table holds words but is
 * indexed by the raw byte id, so the id is a byte offset. handler_value receives the handler's
 * address, then whatever value the handler hands back in its place. */
static void run_ai_script_handler_ai_dispatchScriptStateHandler_811365A(AIData *ai_data, u32 object,
                                                                        BattleObject *battle_object, AIState *ai_state,
                                                                        AIAttackVars *attack_vars, u32 *handler_value) {
    u32 script_id = ai_state->ScriptId;
    *handler_value = off_811366C[script_id / sizeof(*off_811366C)];

    switch (script_id) {
    case AI_SCRIPT_START_ATTACK9:
        *handler_value = set_version_timer_start_attack9(ai_data, battle_object, ai_state, attack_vars);
        break;
    case AI_SCRIPT_PICK_TURN_ATTACK:
        pick_turn_attack(battle_object, ai_state, attack_vars, ai_data);
        break;
    default: /* past the two-entry table: out of domain */
        break;
    }
}

/* ai_dispatchScriptStateHandler_811365A(r4 = AI data, r5 = battle object, r6 = AI state, r7 = attack variables).
 * The original's pop restores r4, r6 and the return address after the handler returns, so they are saved
 * before the call and restored after it. */
Next ai_dispatchScriptStateHandler_811365A(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_lr = LR;
    run_ai_script_handler_ai_dispatchScriptStateHandler_811365A(G(AIData, R4), R5, G(BattleObject, R5), G(AIState, R6),
                                                                G(AIAttackVars, R7), &R1);
    R4 = saved_r4;
    R6 = saved_r6;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── ai_setVersionTimerStartAttack9 ── */
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    VERSION_START_ATTACK = 9 /* action this handler puts the object into */
};

/* ai_setVersionTimerStartAttack9 (0x08113674):
 * Loads the step timer for this AI's version from the table at byte_8113620,
 * starts attack 9 on the object, then moves the AI to script 4.
 * Returns the attack slot value of the started attack, which is 0. */
u32 set_version_timer_start_attack9(AIData *ai_data, BattleObject *object, AIState *ai_state,
                                    AIAttackVars *attack_vars) {
    u32 version = ai_data->Version_16;
    u32 step_timer = byte_8113620[version];
    attack_vars->StepTimer = step_timer;

    set_attack_zero(VERSION_START_ATTACK, object);
    ai_state->ScriptId = AI_SCRIPT_WAIT;
    return 0;
}

/* ai_setVersionTimerStartAttack9(r4 = ai_data, r5 = object, r6 = ai_state, r7 = attack_vars) -> r1 */
Next ai_setVersionTimerStartAttack9(void) {
    R1 = set_version_timer_start_attack9(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_pickTurnAttack ── */
u32 object_read_flags(BattleObject *object);
u32 set_attack_zero(u32 attack, BattleObject *object);
NonzeroParamSum find_nonzero_params(u32 offset, u32 min_name_id, u32 max_name_id, const BattleObject *object);
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
u32 dispatch_slide_move_step(BattleObject *object, AIState *state, AIAttackVars *vars);

enum {
    TURNS_BEFORE_SPECIAL = 2,

    FLAG_ALWAYS_NORMAL_ATTACK = 0x8000,
    FLAG_SKIP_SPECIAL = 0x2000,

    ATTACK_WAIT = 9,
    ATTACK_NORMAL = 0xA,
    ATTACK_SPECIAL = 0xB,

    NORMAL_ATTACK_PANEL_FLAGS = 0x3800000,

    /* The word of a battle object that is set while it uses its special attack. */
    SPECIAL_IN_USE_OFFSET = 0x64,
    /* Starting values this search for special attack users is given. */
    SPECIAL_SEARCH_SUM_SEED = 0x8B,
    SPECIAL_SEARCH_EXTRA_ARG = 0x90
};

/* Count this turn, set up the regular attack against the closest enemy
 * and hand over to the element-specific handler. */
static void start_normal_attack(BattleObject *obj, AIState *aiState, AIAttackVars *attackVars, AIData *aiData,
                                u32 turn) {
    aiState->TurnCounter = turn + 1;

    attackVars->AiAttackParamWord = 0;
    attackVars->PanelParamFlags2 = NORMAL_ATTACK_PANEL_FLAGS;

    u32 version = aiData->Version_16;
    attackVars->ScratchVarWord = byte_81135FC[version];

    u32 enemyAlliance = obj->Alliance ^ 1;
    ClosestEnemy closest = find_closest_enemy(enemyAlliance, obj);
    attackVars->TargetObjectPtr = closest.object;

    set_attack_zero(ATTACK_NORMAL, obj);
    dispatch_slide_move_step(obj, aiState, attackVars);
}

/* Choose the enemy's action for this turn: normally the regular attack, and
 * after two of those a special attack (or a pause, if it can't be used). */
void pick_turn_attack(BattleObject *obj, AIState *aiState, AIAttackVars *attackVars, AIData *aiData) {
    obj->ExtraWord64 = 0;

    u32 turn = aiState->TurnCounter;
    if (turn < TURNS_BEFORE_SPECIAL) {
        start_normal_attack(obj, aiState, attackVars, aiData, turn);
        return;
    }
    aiState->TurnCounter = 0;

    if (object_read_flags(obj) & FLAG_ALWAYS_NORMAL_ATTACK) {
        turn = aiState->TurnCounter;
        start_normal_attack(obj, aiState, attackVars, aiData, turn);
        return;
    }

    if (object_read_flags(obj) & FLAG_SKIP_SPECIAL) {
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_LONG;
        set_attack_zero(ATTACK_WAIT, obj);
        return;
    }

    NonzeroParamSum specialUsers =
        find_nonzero_params(SPECIAL_IN_USE_OFFSET, SPECIAL_SEARCH_SUM_SEED, SPECIAL_SEARCH_EXTRA_ARG, obj);

    if (specialUsers.count == 0) {
        /* No matching actors: use the special attack, with per-version stats. */
        obj->ExtraWord64 = 1;

        u32 version = aiData->Version_16;
        attackVars->AttackBoost2 = byte_811361A[version];
        attackVars->AttackDuration = byte_8113620[version];
        attackVars->Damage = byte_8113614[version];
        attackVars->ExtraDamage = AI_EXTRA_DAMAGE_SMALL_BONUS;
        set_attack_zero(ATTACK_SPECIAL, obj);
    } else {
        /* Some are still around: wait for a version-dependent time instead. */
        u32 version = aiData->Version_16;
        attackVars->StepTimer = byte_8113620[version];
        set_attack_zero(ATTACK_WAIT, obj);
    }
}

/* ai_pickTurnAttack(r4 = AI data, r5 = battle object, r6 = AI state, r7 = attack vars).
 * The output registers are all left behind by the callees. */
Next ai_pickTurnAttack(void) {
    pick_turn_attack(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), G(AIData, R4));
    RETURN_TO_CALLER();
}
