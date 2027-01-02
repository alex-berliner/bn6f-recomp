/*
 * battle/enemies/pulse_bulb_ai.c
 * The AI of the virus PulsBulb.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_dispatchAttackHandlerByElement ── */
/* Element-specific attack dispatch for the battle AI (08110714). Picks the attack handler from the
 * element of the hit the AI is reacting to (the element is a byte offset into the handler table)
 * and runs it on the AI's battle object, state and attack variables. */

enum { ELEMENT_HANDLER_AIM_ROW_TARGET = 0 };

AimRowTargetResult aim_row_target_start_attack_in_frame(BattleObject *battleObject, AIState *aiState,
                                                        AIAttackVars *aiAttackVars);

/* Look up and run the attack handler for the element the AI is reacting to. */
static AimRowTargetResult ai_dispatch_attack_handler(BattleObject *battleObject, AIState *aiState,
                                                     AIAttackVars *aiVars) {
    AimRowTargetResult result = {0};

    switch (aiVars->AttackStep) {
    case ELEMENT_HANDLER_AIM_ROW_TARGET:
        result = aim_row_target_start_attack_in_frame(battleObject, aiState, aiVars);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }

    return result;
}

/* inputs:  r5 r6 r7 r10 lr
 * outputs: r1 r5 r8 r9 r10 r11 r12
 * clobbers: nz c v r0 r2 r4 r6 r7 lr r3 */
Next ai_dispatchAttackHandlerByElement(void) {
    AimRowTargetResult result = ai_dispatch_attack_handler(G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    R1 = result.r1;
    R3 = result.r3;
    RETURN_TO_CALLER();
}

/* ── ai_aimRowTargetStartAttack ── */
FrontDirection front_direction_of(BattleObject *obj);
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
NonzeroParamSum find_nonzero_params(u32 offset, u32 min_name_id, u32 max_name_id, const BattleObject *object);
void update_object_arm_position(BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    AIM_FAILED_ATTACK = 9,         /* action switched to when aiming gives up */
    LOCK_ON_FLAG_OFFSET = 0x6C,    /* battle object word that is nonzero while it is locked on */
    LOCK_ON_SUM_START = 0x67,      /* starting sum handed to the actor scan */
    EXTRA_VAR_TARGET_PANEL_X = 32, /* extra variable: the target's panel column */
    EXTRA_VAR_TARGET_PANEL_Y = 33  /* extra variable: the target's panel row */
};

/* ai_aimRowTargetStartAttack (0x0811072C)
 * AI routine: try to lock on to the closest enemy standing on the same row and
 * directly in front of us, then start the attack script.  If any check fails,
 * rewind the step timer and fall back to attack 0 instead. */

/* Give up on aiming this turn: reset the step timer to the attack duration and
 * switch to attack 0 with the give-up action.  The first result value is the zero
 * that the attack switch leaves behind; the second is the one given. */
static AimRowTargetResult aim_row_target_give_up(BattleObject *battleObject, AIAttackVars *aiAttackVars,
                                                 u32 targetColumn) {
    aiAttackVars->StepTimer = aiAttackVars->AttackDuration;
    set_attack_zero(AIM_FAILED_ATTACK, battleObject);
    return (AimRowTargetResult){0, targetColumn};
}

static AimRowTargetResult aim_row_target_start_attack(BattleObject *battleObject, AIState *aiState,
                                                      AIAttackVars *aiAttackVars) {
    /* Find the closest object on the opposite alliance. */
    u32 enemyAlliance = battleObject->Alliance ^ 1;
    BattleObject *enemy = find_closest_enemy(enemyAlliance, battleObject).object;
    if (enemy == NULL) {
        return aim_row_target_give_up(battleObject, aiAttackVars, 0);
    }

    /* The target must still be alive... */
    if (enemy->HP == 0) {
        return aim_row_target_give_up(battleObject, aiAttackVars, 0);
    }

    /* ...and stand on the same row as us. */
    if (enemy->PanelY != battleObject->PanelY) {
        return aim_row_target_give_up(battleObject, aiAttackVars, 0);
    }

    /* The target must lie in front of us: facing * (targetX - ourX) > 0,
     * compared as a signed 32-bit product. */
    u32 facing = front_direction_of(battleObject).facing_multiplier;
    u32 targetX = enemy->PanelX;
    u32 xDiff = targetX - battleObject->PanelX;
    if ((s32)(facing * xDiff) <= 0) {
        return aim_row_target_give_up(battleObject, aiAttackVars, targetX);
    }

    /* Valid target: lock it in as this AI's target object. */
    aiAttackVars->TargetObjectPtr = enemy;

    /* ...but abort if any enemy actor is already locked on. */
    NonzeroParamSum lockedOn =
        find_nonzero_params(LOCK_ON_FLAG_OFFSET, LOCK_ON_SUM_START, LOCK_ON_FLAG_OFFSET, battleObject);
    if (lockedOn.count != 0) {
        return aim_row_target_give_up(battleObject, aiAttackVars, 0);
    }

    /* Mark the battle object as locked on and move it to its arm anchor. */
    battleObject->ExtraWord6c = 1;
    update_object_arm_position(battleObject);

    /* Remember the panel the target stands on. */
    BattleObject *target = aiAttackVars->TargetObjectPtr;
    battleObject->ExtraVars[EXTRA_VAR_TARGET_PANEL_X] = target->PanelX;
    battleObject->ExtraVars[EXTRA_VAR_TARGET_PANEL_Y] = target->PanelY;

    /* Switch the AI to the attack script and end the current attack state. */
    aiState->ScriptId = AI_SCRIPT_ATTACK;
    *(u16 *)&aiState->SubState = 0; /* one halfword: the sub-state and the attack decision flag */
    ExitAttackResult exitState = exit_attack_state_object_exitAttackState_801171C(battleObject);
    return (AimRowTargetResult){exitState.ai_or_collision_data, exitState.ai_data};
}

AimRowTargetResult aim_row_target_start_attack_in_frame(BattleObject *battleObject, AIState *aiState,
                                                        AIAttackVars *aiAttackVars) {
    return aim_row_target_start_attack(battleObject, aiState, aiAttackVars);
}

/* ai_aimRowTargetStartAttack(r5 = battle object, r6 = AI state, r7 = AI attack vars)
 * -> r1; r4 to r7 unchanged. */
Next ai_aimRowTargetStartAttack(void) {
    u32 actorData = R4, state = R6, attackVars = R7;
    AimRowTargetResult result =
        aim_row_target_start_attack_in_frame(G(BattleObject, R5), G(AIState, state), G(AIAttackVars, attackVars));
    R1 = result.r1;
    R3 = result.r3;
    R4 = actorData;
    R6 = state;
    R7 = attackVars;
    RETURN_TO_CALLER();
}

/* ── ai_dispatchAttackStep_81107A0 ── */
u32 start_dash_attack(BattleObject *object, AIAttackVars *attack);
CollisionPanelsResult attack_dash_move_step(BattleObject *obj, AIAttackVars *attack, u32 *cycleOrRow);

/* AttackStep values (byte offsets into the handler table) */
enum { DASH_STEP_START = 0, DASH_STEP_MOVE = 4 };

/* Runs the current step of a dash. Returns what the step leaves, which some
 * callers hand on. */
u32 dispatch_dash_step(BattleObject *object, AIAttackVars *vars) {
    u32 left_value = 0;

    switch (vars->AttackStep) {
    case DASH_STEP_START:
        left_value = start_dash_attack(object, vars);
        break;
    case DASH_STEP_MOVE: {
        CollisionPanelsResult panels = attack_dash_move_step(object, vars, &left_value);
        left_value = (left_value & ~panels.done_mask) | panels.delta_y;
        break;
    }
    default: /* past the handler table */
        break;
    }
    return left_value;
}

/* ai_dispatchAttackStep_81107A0(r5 = battle object) -> r1 */
Next ai_dispatchAttackStep_81107A0(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R1 = dispatch_dash_step(G(BattleObject, R5), G(AIAttackVars, R7));
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackDashStart ── */
void ai_attack_set_velocity(BattleObject *battle_obj, AIAttackVars *ai_vars);
/* generated wrapper: ai_attackAimAtTargetPanel_8110840 calls its typed function ai_attack_set_velocity directly (C values, no guest registers) */
static inline void call_ai_attackAimAtTargetPanel_8110840(BattleObject *battle_obj, AIAttackVars *ai_vars) {
    ai_attack_set_velocity(battle_obj, ai_vars);
}

PanelTest test_panel(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
CollisionPanelsResult attack_dash_move_step(BattleObject *obj, AIAttackVars *attack, u32 *cycleOrRow);
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);

/* Set up a dash attack: reserve the target panel, aim at it and take the first step, or leave
 * the attack state if the panel is unavailable. Returns the value the last step or the exit leaves. */
u32 start_dash_attack(BattleObject *object, AIAttackVars *attack) {
    u8 targetX = attack->TargetPanelX;
    u8 targetY = attack->TargetPanelY;
    u32 attackParam = attack->AiAttackParamWord;
    u32 panelFlags = attack->PanelParamFlags2;

    /* Cancel the dash if the target panel is unavailable. */
    if (!test_panel(targetX, targetY, attackParam, panelFlags).check.result) {
        attack->AttackSucceeded = 0;
        return exit_attack_state_object_exitAttackState_801171C(object).ai_or_collision_data;
    }

    /* Reserve the destination before starting the dash. */
    targetX = attack->TargetPanelX;
    object->FuturePanelX = targetX;
    targetY = attack->TargetPanelY;
    object->FuturePanelY = targetY;
    u32 cycleOrRow = reserve_panel(targetX, targetY, (ObjectHeader *)object).object_flags;

    attack->StepAndInitFlag = AI_ATTACK_STEP_START;
    call_ai_attackAimAtTargetPanel_8110840(object, attack);

    CollisionPanelsResult panels = attack_dash_move_step(object, attack, &cycleOrRow);
    return (cycleOrRow & ~panels.done_mask) | panels.delta_y;
}

Next ai_attackDashStart(void) {
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    R1 = start_dash_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_attackDashMoveStep ── */
ObjectPanelUpdate update_object_panels(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
u32 set_collision_panels_to_current(BattleObject *object);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    ACTION_AFTER_DASH = 9, /* action the object enters once the dash step has landed */
};

/* Advance a dash-move attack by one frame.
 * Moves the object by its velocity. Panels are refreshed while the step timer equals
 * the charge cycle count. When the step timer runs out, the object snaps onto its
 * future panel, releases the panel reservation, and starts the follow-up action with
 * the attack duration reloaded.
 * cycleOrRow receives the panel row on a refresh frame, or the charge cycle count on
 * any other frame where the step is still running. On the landing frame this function
 * does not write it itself. */
CollisionPanelsResult attack_dash_move_step(BattleObject *obj, AIAttackVars *attack, u32 *cycleOrRow) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    /* Integrate position by velocity. */
    obj->XCoord += obj->XVelocity;
    obj->YCoord += obj->YVelocity;

    u32 chargeCycles = attack->ChargeCycles;
    bool refreshPanels = attack->StepTimer == chargeCycles;
    if (refreshPanels) {
        /* Refresh the occupied panels. */
        *cycleOrRow = update_object_panels(obj).panel.row;
        panels = update_collision_panels_object_updateCollisionPanels(obj);
    }

    /* Count down the step timer. Keep going only while it was nonzero. */
    if (attack->StepTimer-- != 0) {
        if (!refreshPanels) {
            *cycleOrRow = chargeCycles;
        }
        return panels;
    }

    /* Timer expired: land on the future panel. */
    u8 futurePanelX = obj->FuturePanelX;
    obj->PanelX = futurePanelX;
    u8 futurePanelY = obj->FuturePanelY;
    obj->PanelY = futurePanelY;
    remove_panel_reserve(futurePanelX, futurePanelY, (uintptr_t)obj);
    set_coordinates_from_panels(obj);
    set_collision_panels_to_current(obj);

    /* Mark the move as done, reload the attack duration, and start the follow-up action. */
    attack->AttackSucceeded = 1;
    attack->StepTimer = attack->AttackDuration;
    set_attack_zero(ACTION_AFTER_DASH, obj);

    return panels;
}

/* ai_attackDashMoveStep: r5 = battle object, r7 = AI attack vars.
 * Writes r1; r3, r5 and r6 are left as the original leaves them. */
Next ai_attackDashMoveStep(void) {
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    CollisionPanelsResult panels = attack_dash_move_step(G(BattleObject, R5), G(AIAttackVars, R7), &R1);
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R1 = (R1 & ~panels.done_mask) | panels.delta_y, R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_attackAimAtTargetPanel_8110840 ── */
enum { PANEL_WIDTH_PIXELS = 40, PANEL_HEIGHT_PIXELS = 24 };

/* GBA BIOS Div (SWI 6): signed division of r0 by r1, quotient in r0.
 */
static u32 bios_div(u32 numerator, u32 denominator) {
    return bios_divide(numerator, denominator).quotient;
}

/* Aim an AI-controlled object at its target panel and start its attack:
 * set the velocity toward the target, then derive the step timer and
 * charge cycles from the step distance via the BIOS divide.
 *
 * battle_obj - guest address of the BattleObject
 * ai_vars    - guest address of the AIAttackVars state block          */
void ai_attack_set_velocity(BattleObject *battle_obj, AIAttackVars *ai_vars) {
    u32 scratch = ai_vars->ScratchVarWord;

    /* Vertical distance to the target, scaled by the scratch value.
     * A nonzero result means the attack travels along Y. */
    u32 y_dist = ai_vars->TargetPanelY - battle_obj->PanelY;
    u32 y_vel = scratch * y_dist;

    u32 step_base;

    if (y_vel != 0) {
        /* Move along Y: full speed vertically, none horizontally. */
        battle_obj->YVelocity = y_vel;
        battle_obj->XVelocity = 0;
        step_base = PANEL_HEIGHT_PIXELS << 16; /* 0x00180000 */
    } else {
        /* No vertical movement: try the X axis instead. */
        u32 x_dist = ai_vars->TargetPanelX - battle_obj->PanelX;
        u32 x_vel = scratch * x_dist;

        if (x_vel == 0) {
            /* Already on the target panel: halt and restart the attack. */
            battle_obj->XVelocity = 0;
            battle_obj->YVelocity = 0;
            ai_vars->StepTimer = 1;
            ai_vars->ChargeCycles = 1;
            return;
        }

        /* Move along X: full speed horizontally, none vertically. */
        battle_obj->XVelocity = x_vel;
        battle_obj->YVelocity = 0;
        step_base = PANEL_WIDTH_PIXELS << 16; /* 0x00280000 */
    }

    /* Step timer = step_base / scratch, charge cycles = half of it. */
    u32 step_timer = bios_div(step_base, scratch);
    ai_vars->StepTimer = step_timer;
    ai_vars->ChargeCycles = step_timer >> 1;
}

/* ai_attackAimAtTargetPanel_8110840(r5 = BattleObject ptr, r7 = AIAttackVars ptr) */
Next ai_attackAimAtTargetPanel_8110840(void) {
    ai_attack_set_velocity(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_runElementAttackUpdate ── */
/* the handlers of off_81108B4 (typed functions, called directly) */
void ai_panelChargeStep_body(AIData *ai_data, BattleObject *ai_obj, AIAttackVars *vars);
void ai_sweepAttackStep_logic(BattleObject *obj, AIAttackVars *aiVars);
u32 ai_updateDiveAttack_impl(BattleObject *obj, AIAttackVars *aiVars);
void ai_attackTelegraphFrontPanel_body(BattleObject *battleObj, AIAttackVars *attackVars);
u32 ai_attack_front_panel(BattleObject *self, AIAttackVars *vars);
u32 ai_attack_timer_tick(AIAttackVars *attackVars, u32 passthrough_value);
void step_timer_countdown(BattleObject *obj, AIAttackVars *attack_vars);
void check_guard_frame(BattleObject *object, AIAttackVars *attack_vars);
void lunge_attack_update(AIData *ai_data, BattleObject *object, AIAttackVars *vars, u32 caller_value);
void hover_flight_update(BattleObject *object, AIAttackVars *attack_vars);
void exit_attack_state_after_delay(AIAttackVars *attack, bool keep_animation, BattleObject *object);
/* collision region upkeep */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 refresh_collision_region(BattleObject *object, u32 *oldPanelY);

/* Selectors of off_81108B4 (a byte offset; the ROM words, in order: 0x081108e5, 0x0811095f, 0x081109f7, 0x08110a8f, 0x08110ae5, 0x08110b17, 0x08110b39, 0x08110b51, 0x08110b71, 0x08110c27, 0x081097b5). */
enum {
    RUN_AI_PANEL_CHARGE_STEP = 0,
    RUN_AI_SWEEP_ATTACK_STEP = 4,
    RUN_AI_UPDATE_DIVE_ATTACK = 8,
    RUN_AI_ATTACK_TELEGRAPH_FRONT_PANEL = 12,
    RUN_AI_ATTACK_FRONT_PANEL = 16,
    RUN_AI_ATTACK_VARS_TICK_ELEMENT_TIMER_8110B16 = 20,
    RUN_AI_STEP_TIMER_COUNTDOWN = 24,
    RUN_AI_CHECK_GUARD_FRAME = 28,
    RUN_AI_LUNGE_ATTACK_UPDATE = 32,
    RUN_AI_HOVER_FLIGHT_UPDATE = 36,
    RUN_GENERIC_AI_EXIT_ATTACK_STATE_AFFTER_DELAY_81097B4 = 40,
};

enum {
    /* collision flags that make the attacker drop its collision region */
    COLLISION_FLAGS_DROP_REGION = 0xC000000,
};

/* Per-frame update for an elemental attack: drop the collision region if the
 * object was hit by a flagged collision, run the handler for the current hit
 * element, then refresh the collision region for the panel it now stands on. */
static u32 run_element_attack_update(BattleObject *object, AIAttackVars *attackVars, AIData *ai_data,
                                     u32 caller_value) {
    CollisionData *collisionData = object->CollisionDataPtr;
    u32 collisionFlags = collisionData->FlagsFromCollision;

    if (collisionFlags != 0 && (collisionFlags & COLLISION_FLAGS_DROP_REGION) != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
    }

    u32 element = attackVars->AttackStep;
    switch (element) {
    case RUN_AI_PANEL_CHARGE_STEP:
        ai_panelChargeStep_body(ai_data, object, attackVars);
        break;
    case RUN_AI_SWEEP_ATTACK_STEP:
        ai_sweepAttackStep_logic(object, attackVars);
        break;
    case RUN_AI_UPDATE_DIVE_ATTACK:
        ai_updateDiveAttack_impl(object, attackVars);
        break;
    case RUN_AI_ATTACK_TELEGRAPH_FRONT_PANEL:
        ai_attackTelegraphFrontPanel_body(object, attackVars);
        break;
    case RUN_AI_ATTACK_FRONT_PANEL:
        ai_attack_front_panel(object, attackVars);
        break;
    case RUN_AI_ATTACK_VARS_TICK_ELEMENT_TIMER_8110B16:
        ai_attack_timer_tick(attackVars, (uintptr_t)object);
        break;
    case RUN_AI_STEP_TIMER_COUNTDOWN:
        step_timer_countdown(object, attackVars);
        break;
    case RUN_AI_CHECK_GUARD_FRAME:
        check_guard_frame(object, attackVars);
        break;
    case RUN_AI_LUNGE_ATTACK_UPDATE:
        lunge_attack_update(ai_data, object, attackVars, caller_value);
        break;
    case RUN_AI_HOVER_FLIGHT_UPDATE:
        hover_flight_update(object, attackVars);
        break;
    case RUN_GENERIC_AI_EXIT_ATTACK_STATE_AFFTER_DELAY_81097B4:
        exit_attack_state_after_delay(attackVars, true, object);
        break;
    default: /* out of domain: byte offset 44 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x0c000000) */
        break;
    }

    u32 oldPanelY;
    return refresh_collision_region(object, &oldPanelY);
}

Next ai_runElementAttackUpdate(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 result = run_element_attack_update(G(BattleObject, R5), G(AIAttackVars, R7), G(AIData, R4), R6);
    R1 = result;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_panelChargeStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_panelChargeStep(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

void ai_lunge_attack_init(AIData *ai_data, BattleObject *battle_obj);

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_ai_panelChargeStep(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

/* Indices into the battle object's ExtraVars used by this step */
enum {
    HOME_PANEL_X = 32, /* panel to lunge toward when the target's side is off the grid */
    HOME_PANEL_Y = 33,
    CHARGE_PANEL_X = 34, /* panel the object stood on when the charge began */
    CHARGE_PANEL_Y = 35
};

/* ai_panelChargeStep: charge-then-lunge AI step.
 * While the charge timer counts down, returns immediately.
 * Once it reaches zero, picks a destination panel (the one in front of the target if it
 * is on the grid, otherwise the one in front of the home panel), initialises the
 * lunge, applies the guard flag, and clears the charge state. */
void ai_panelChargeStep_body(AIData *ai_data, BattleObject *ai_obj, AIAttackVars *vars) {
    /* First invocation: latch the current panel position and start the charge timer */
    if (vars->StepInitialized == 0) {
        vars->StepTimer = vars->AiAttackParam;
        ai_obj->ExtraVars[CHARGE_PANEL_X] = ai_obj->PanelX;
        ai_obj->ExtraVars[CHARGE_PANEL_Y] = ai_obj->PanelY;
        vars->StepInitialized = 1;
    }

    /* Decrement timer; while charge is still in progress, return */
    if (--vars->StepTimer != 0) {
        return;
    }

    /* Timer expired: choose destination panel */
    u32 dir = call_object_getFrontDirection_ai_panelChargeStep(ai_obj);
    BattleObject *target = vars->TargetObjectPtr;
    u32 front_x = target->PanelX - dir;
    u32 front_y = target->PanelY;

    u32 dest_x, dest_y;
    if (call_object_isValidPanel(front_x, front_y) != 0) {
        /* The panel by the target is on the grid: lunge onto it */
        dir = call_object_getFrontDirection_ai_panelChargeStep(ai_obj);
        dest_x = target->PanelX - dir;
        dest_y = target->PanelY;
    } else {
        /* Off the grid: lunge toward the home panel instead */
        dir = call_object_getFrontDirection_ai_panelChargeStep(ai_obj);
        dest_x = ai_obj->ExtraVars[HOME_PANEL_X] - dir;
        dest_y = ai_obj->ExtraVars[HOME_PANEL_Y];
    }
    ai_obj->ExtraByte7a = dest_x;
    ai_obj->ExtraByte7b = dest_y;

    /* Initialise the lunge attack */
    ai_lunge_attack_init(ai_data, ai_obj);

    ai_obj->CurAnim = 0;
    call_object_setFlag1_ai_panelChargeStep(OBJECT_FLAGS_GUARD, ai_obj);
    vars->StepAndInitFlag = AI_ATTACK_STEP_START;
    vars->StepInitialized = 0;
}

/* ai_panelChargeStep(r4 = ai_data, r5 = ai_obj, r7 = vars, lr) -> r5 (unchanged) */
Next ai_panelChargeStep(void) {
    ai_panelChargeStep_body(G(AIData, R4), G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_sweepAttackStep ── */
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
u32 object_hasNextXPanelProperty_impl(BattleObject *object);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
void spawn_effect_at_panel(u32 panelColumn, u32 panelRow, BattleObject *actor);
void spawn_panel_effect_ai_spawnPanelEffect(u32 panelX, u32 panelY, BattleObject *obj);

enum {
    SWEEP_COLLISION_REGION = 1 /* collision region used after jumping to the next column */
};

/* Sweep attack per-frame step: counts the step timer down, and when it expires
 * snaps the object to the stored destination column. While the timer is running,
 * it either jumps to the next column (sweep) or drifts linearly by X velocity. */
void ai_sweepAttackStep_logic(BattleObject *obj, AIAttackVars *aiVars) {
    /* the countdown is the low halfword of this extra word */
    u16 *sweepTimer = (u16 *)&obj->ExtraWord7c;
    s32 timeLeft = *sweepTimer - 1;
    *sweepTimer = timeLeft;

    if (timeLeft < 0) {
        /* Timer expired: snap to the destination column on the current row. */
        u8 destX = obj->ExtraByte7a;
        u8 destY = obj->PanelY;
        aiVars->TargetPanelX = destX;
        obj->PanelX = destX;
        aiVars->TargetPanelY = destY;
        obj->PanelY = destY;
        set_coordinates_from_panels(obj);
        update_collision_panels_object_updateCollisionPanels(obj);
        aiVars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
        aiVars->StepInitialized = 0;
    } else if (object_hasNextXPanelProperty_impl(obj) != 0) {
        /* Jump to the next column of the sweep pattern. */
        obj->Flags &= ~OBJECT_FLAG_VISIBLE;

        /* Spawn a visual effect at the old panel. */
        spawn_effect_at_panel(obj->PanelX, obj->PanelY, obj);

        /* Reset the step timer from the configured duration. */
        aiVars->StepTimer = aiVars->Unk_32;

        /* Move to the next panel stored in the object's extra bytes. */
        u8 nextX = obj->ExtraByte78;
        u8 nextY = obj->ExtraByte79;
        aiVars->TargetPanelX = nextX;
        obj->PanelX = nextX;
        aiVars->TargetPanelY = nextY;
        obj->PanelY = nextY;
        set_coordinates_from_panels(obj);
        update_collision_panels_object_updateCollisionPanels(obj);

        /* Spawn the arrival effect at the new panel, then release its reservation. */
        spawn_panel_effect_ai_spawnPanelEffect(obj->PanelX, obj->PanelY, obj);
        remove_panel_reserve(obj->PanelX, obj->PanelY, (uintptr_t)obj);

        obj->ExtraWord6c = 0;
        set_collision_region_object_setCollisionRegion(obj, SWEEP_COLLISION_REGION);

        aiVars->StepAndInitFlag = AI_ATTACK_STEP_MOTION;
        aiVars->StepInitialized = 0;
        return;
    } else {
        /* No next panel to jump to: drift linearly by X velocity. */
        obj->XCoord += obj->XVelocity;
    }

    /* Resync the panel position from the world coordinates. */
    update_object_panels(obj);
    update_collision_panels_object_updateCollisionPanels(obj);
}

/* ai_sweepAttackStep(r5 = object, r7 = AI attack vars) -> r5 */
Next ai_sweepAttackStep(void) {
    u32 savedR4 = R4;
    u32 object = R5;
    ai_sweepAttackStep_logic(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedR4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ai_updateDiveAttack ── */
CheckNextPanelResult check_next_panel(BattleObject *obj, u32 saved_r6);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 set_panels_from_object(BattleObject *obj_addr);
void spawn_effect_at_panel(u32 panelColumn, u32 panelRow, BattleObject *actor);
void spawn_panel_effect_ai_spawnPanelEffect(u32 panelX, u32 panelY, BattleObject *obj);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);

/* Battle object layout as this function uses it: only the dive countdown is named. */
typedef struct {
    u8 pad_00[0x7E];
    u16 DiveTimer;
} DiveAttackObject;

/*
 * Dive-attack AI state update for a battle object.
 *
 * Each frame this counts down the dive timer. While the timer runs the object
 * moves along Y. When the timer expires the object snaps to the panel in its
 * current column and stored row, and recomputes collision.
 * If the next panel is blocked while diving, the object is made invisible, an
 * effect is spawned at the old panel, the object teleports to its reserve
 * panel, a new panel effect is spawned and the panel reserve is released.
 */
u32 ai_updateDiveAttack_impl(BattleObject *obj, AIAttackVars *aiVars) {
    DiveAttackObject *dive = (DiveAttackObject *)obj;
    s32 timeLeft = dive->DiveTimer - 1;
    dive->DiveTimer = timeLeft;

    if (timeLeft < 0) {
        /* Timer expired: snap to the target panel. */
        u8 column = obj->PanelX;
        u8 row = obj->ExtraByte7b;
        aiVars->TargetPanelX = column;
        obj->PanelX = column;
        aiVars->TargetPanelY = row;
        obj->PanelY = row;

        set_coordinates_from_panels(obj);
        update_collision_panels_object_updateCollisionPanels(obj);

        aiVars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
        aiVars->StepInitialized = 0;
    } else if (check_next_panel(obj, 0).blocked == 0) {
        /* Still diving: integrate Y velocity. */
        obj->YCoord += obj->YVelocity;
    } else {
        /* The next panel is blocked: end the dive and hide the object. */
        obj->Flags &= ~OBJECT_FLAG_VISIBLE;

        /* Spawn the impact effect at the current panel. */
        spawn_effect_at_panel(obj->PanelX, obj->PanelY, obj);

        /* Copy the sub-attack step timer. */
        aiVars->StepTimer = aiVars->Unk_32;

        /* Teleport to the reserve panel. */
        u8 reserveColumn = obj->ExtraByte78;
        u8 reserveRow = obj->ExtraByte79;
        aiVars->TargetPanelX = reserveColumn;
        obj->PanelX = reserveColumn;
        aiVars->TargetPanelY = reserveRow;
        obj->PanelY = reserveRow;

        set_coordinates_from_panels(obj);
        update_collision_panels_object_updateCollisionPanels(obj);

        /* Spawn the landing effect on the new panel. */
        spawn_panel_effect_ai_spawnPanelEffect(obj->PanelX, obj->PanelY, obj);

        /* Release the panel reserve held during the dive. */
        remove_panel_reserve(obj->PanelX, obj->PanelY, (uintptr_t)obj);

        /* Clear the dive's extra variable and set the landing collision region. */
        obj->ExtraWord6c = 0;
        set_collision_region_object_setCollisionRegion(obj, 1);

        aiVars->StepAndInitFlag = AI_ATTACK_STEP_MOTION;
        aiVars->StepInitialized = 0;
        /* This path skips the panel rebuild below. */
        return (uintptr_t)obj;
    }

    /* Rebuild panels from coordinates and refresh collision. */
    set_panels_from_object(obj);
    update_collision_panels_object_updateCollisionPanels(obj);

    return (uintptr_t)obj;
}

/* ai_updateDiveAttack(r5 = battle object, r7 = AI attack vars, lr) -> r5 */
Next ai_updateDiveAttack(void) {
    u32 return_addr = LR;
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    R5 = ai_updateDiveAttack_impl(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedR4;
    R6 = savedR6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_attackTelegraphFrontPanel ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_ai_attackTelegraphFrontPanel(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_attackTelegraphFrontPanel(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelListRegs highlight_panels_in_list(u32 baseCol, u32 baseRow, u32 listIndex, u32 direction);
/* generated wrapper: highlightPanelIfSomeCondition_8109660 calls its typed function highlight_panels_in_list directly (C values, no guest registers) */
static inline void call_highlightPanelIfSomeCondition_8109660_ai_attackTelegraphFrontPanel(u32 baseCol, u32 baseRow,
                                                                                           u32 listIndex,
                                                                                           u32 direction) {
    highlight_panels_in_list(baseCol, baseRow, listIndex, direction);
}

CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

enum {
    COMMIT_COUNTER_TIME = 0x10, /* counter time set when the telegraph ends */
    TELEGRAPH_BLINK_BIT = 4,    /* timer bit that blanks the panel highlight */
    TELEGRAPH_PANEL_LIST = 0x15 /* panel-offset list highlighted by the telegraph */
};

/* Telegraph phase of the front-panel attack: decrement the step timer each frame.
 * When the timer reaches 0 the attack advances to its next animation step;
 * otherwise the target panel is highlighted on ticks where the blink bit is clear. */
void ai_attackTelegraphFrontPanel_body(BattleObject *battleObj, AIAttackVars *attackVars) {
    /* First frame of this step: load the initial timer and mark the element active */
    if (attackVars->StepInitialized == 0) {
        attackVars->StepTimer = attackVars->Unk_36;
        attackVars->StepInitialized = 1;
    }

    if (--attackVars->StepTimer == 0) {
        /* Step expired: commit the animation and advance to the next sub-step.
         * The collision address the counter-time call hands back is not used here. */
        set_counter_time(COMMIT_COUNTER_TIME, battleObj, 0);
        battleObj->CurAnim = CUR_ANIM_DESPAWN;
        call_object_clearFlag_ai_attackTelegraphFrontPanel(1, battleObj);

        /* the next step's timer is the halfword starting at SubStepIndex */
        attackVars->StepTimer = *(u16 *)&attackVars->SubStepIndex;
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_MOVE;
        attackVars->StepInitialized = 0;
    } else if (!(attackVars->StepTimer & TELEGRAPH_BLINK_BIT)) {
        /* Timer still counting: flash the highlight on the front panel */
        u32 column = call_object_getFrontDirection_ai_attackTelegraphFrontPanel(battleObj) + battleObj->PanelX;
        u32 row = battleObj->PanelY;
        u32 side = battleObj->Alliance ^ battleObj->DirectionFlip;

        call_highlightPanelIfSomeCondition_8109660_ai_attackTelegraphFrontPanel(column, row, TELEGRAPH_PANEL_LIST,
                                                                                side);
    }
}

/* ai_attackTelegraphFrontPanel(r5 = battleObj, r7 = attackVars) -> r5 unchanged */
Next ai_attackTelegraphFrontPanel(void) {
    ai_attackTelegraphFrontPanel_body(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackFrontPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_ai_attackFrontPanel(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_attackFrontPanel(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

/* spawnedObject is the first result; the other three are not used by this part */
LinkedType3Spawn spawn_linked_type3_object(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                           u32 damage, BattleObject *linked, u32 *object_slot);
/* generated wrapper: battle_spawnLinkedType3Object calls its typed function spawn_linked_type3_object directly (C values, no guest registers) */
static inline void call_battle_spawnLinkedType3Object(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z,
                                                      u32 spawn_params, BattleObject *linked, u32 damage,
                                                      u32 object_slot) {
    spawn_linked_type3_object(panel_x, panel_y, element, spawn_z, spawn_params, damage, linked, G(u32, object_slot));
}

/* Attack routine for AI enemies that strike the panel square directly in
 * front of them. Runs each frame while the enemy's attack animation plays:
 * once the current animation frame reaches the "hit" frame (bit 0x80 of the
 * frame parameters), it switches the enemy to the attack pose, writes the
 * hit/attack element into its AI state, and spawns the panel-attack object
 * on the neighbouring panel in front of the enemy. */

/* Frame parameter bit that marks the animation frame where the hit lands. */
enum { FRAME_PARAM_HIT_BIT = 0x80 };

/* Link selector passed as the third argument of battle_spawnLinkedType3Object
 * for the panel attack. The callee's name says "type 3"; the exact meaning
 * of this argument is not yet identified. */
enum { SPAWN_LINK_SELECTOR = 3 };

/* self = enemy battle object, vars = AI attack state block.
 * Returns the object pointer unchanged. */
u32 ai_attack_front_panel(BattleObject *self, AIAttackVars *vars) {
    /* Wait until the animation reaches the frame where the hit lands. */
    u32 frameParams = call_sprite_getFrameParameters_ai_attackFrontPanel((ObjectHeader *)self);
    if ((frameParams & FRAME_PARAM_HIT_BIT) == 0) {
        return (uintptr_t)self;
    }

    /* Switch into the attack animation. */
    self->CurAnim = CUR_ANIM_ATTACK_START;

    /* The original stores the countdown as one 16-bit value over AttackStep and
     * StepInitialized, then clears StepInitialized. Keep the same byte writes. */
    vars->AttackStep = AI_ATTACK_STEP_COUNTDOWN & 0xFF;
    vars->StepInitialized = AI_ATTACK_STEP_COUNTDOWN >> 8;
    vars->StepInitialized = 0;

    /* Target the panel in front of the enemy. */
    u32 directionMultiplier = call_object_getFrontDirection_ai_attackFrontPanel(self);
    u32 targetX = directionMultiplier + self->PanelX;
    u32 targetY = self->PanelY;

    /* The original reads the attack boost as four bytes starting at AttackBoost2. */
    u32 attackBoost =
        vars->AttackBoost2 | (vars->TimerOrCycles << 8) | (vars->SubStepIndex << 16) | (vars->AttackStepIndex << 24);
    /* The original reads damage as one 32-bit value: Damage in the low half, ExtraDamage above it. */
    u32 damage = vars->Damage | (vars->ExtraDamage << 16);
    /* Read the callback last: the original reads it after the other operands. */
    u32 panelChooseCallback = vars->PanelChooseCallback;

    call_battle_spawnLinkedType3Object(targetX, targetY, SPAWN_LINK_SELECTOR, 0, attackBoost, self, damage,
                                       panelChooseCallback);
    return (uintptr_t)self;
}

/* ai_attackFrontPanel(enemy object, AI attack vars) -> enemy object pointer. The
 * registers the spawn wrapper overwrites are saved and restored, as the original does. */
Next ai_attackFrontPanel(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R5 = ai_attack_front_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackVarsTickElementTimer_8110B16 ── */
/* Advance the AI attack-element timer by one step.
 *
 * The attack element is forced to a nonzero value (1) if it was cleared, then
 * the step timer counts down. When it reaches zero it is reloaded from the
 * scratch variable, the attack step is set to AI_ATTACK_STEP_HIT, and the
 * attack element is cleared again.
 *
 * Returns passthrough_value unchanged (the original only pushes/pops it).
 */
u32 ai_attack_timer_tick(AIAttackVars *attackVars, u32 passthrough_value) {
    /* Make sure an attack is actually active before ticking the timer. */
    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = 1;
    }

    if (--attackVars->StepTimer == 0) {
        /* Timer expired: restart it and wind the attack down. The original's
         * 16-bit hit store also zeroed StepInitialized, which is cleared below. */
        attackVars->StepTimer = attackVars->ScratchVar;
        attackVars->AttackStep = AI_ATTACK_STEP_HIT;
        attackVars->StepInitialized = 0;
    }

    return passthrough_value;
}

Next ai_attackVarsTickElementTimer_8110B16(void) {
    R5 = ai_attack_timer_tick(G(AIAttackVars, R7), R5);
    RETURN_TO_CALLER();
}

/* ── ai_stepTimerCountdown ── */
/* Count down the attack's step timer. When it runs out, switch the object to
 * animation 6 and set up the attack step for the next step. */
void step_timer_countdown(BattleObject *obj, AIAttackVars *attack_vars) {
    /* Kept 32-bit: a timer that was already 0 wraps and does not count as expired. */
    u32 remaining = attack_vars->StepTimer - 1;

    attack_vars->StepTimer = remaining;
    if (remaining != 0) {
        return;
    }

    obj->CurAnim = CUR_ANIM_ATTACK_STEP_WAIT;
    /* The original stores the step as one 16-bit write over AttackStep and
     * StepInitialized (little-endian, so the low byte goes to AttackStep). The
     * struct has no 16-bit member here, so the two bytes are written separately. */
    attack_vars->AttackStep = AI_ATTACK_STEP_PANEL_MOVE & 0xFF;
    attack_vars->StepInitialized = AI_ATTACK_STEP_PANEL_MOVE >> 8;
    attack_vars->StepInitialized = 0;
}

/* ai_stepTimerCountdown(battle object, AI attack vars); the object pointer is left unchanged */
Next ai_stepTimerCountdown(void) {
    step_timer_countdown(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_checkGuardFrame ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_ai_checkGuardFrame(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_ai_checkGuardFrame(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

enum {
    FRAME_FLAG_GUARD_START = 0x80, /* bit in the sprite frame parameters */
    GUARD_ATTACK_STEP = 0x20,
};

/* When the attacker's animation reaches its guard frame, switch to animation 0,
 * raise the object's guard flag and set up the attack's element fields.
 * The original stored AttackStep and StepInitialized with one 16-bit write and then
 * cleared StepInitialized again; the two byte stores below leave the same bytes. */
void check_guard_frame(BattleObject *object, AIAttackVars *attack_vars) {
    u32 frame_params = call_sprite_getFrameParameters_ai_checkGuardFrame((ObjectHeader *)object);

    if (!(frame_params & FRAME_FLAG_GUARD_START)) {
        return;
    }

    object->CurAnim = 0;
    call_object_setFlag1_ai_checkGuardFrame(OBJECT_FLAGS_GUARD, object);
    attack_vars->AttackStep = GUARD_ATTACK_STEP;
    attack_vars->StepInitialized = 0;
}

/* ai_checkGuardFrame: battle object in the object register, AI attack vars in R7;
 * the object register is left unchanged */
Next ai_checkGuardFrame(void) {
    check_guard_frame(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_lungeAttackUpdate ── */
void ai_lunge_attack_init(AIData *ai_data, BattleObject *battle_obj);
CheckNextPanelResult check_next_panel(BattleObject *obj, u32 saved_r6);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
void spawn_effect_at_panel(u32 panelColumn, u32 panelRow, BattleObject *actor);
void spawn_panel_effect_ai_spawnPanelEffect(u32 panelX, u32 panelY, BattleObject *obj);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);

/* ai_lungeAttackUpdate (08110B70-08110C26, bn6f).
 * Per-frame lunge: on the first frame, set up the lunge. Then count the timer
 * down. When it runs out, snap back to the saved row and end the attack. While
 * it runs, either land on the target panel when the panel check says so, or keep
 * moving the object by its Y velocity. */

enum {
    LUNGE_STEP_AFTER_TIMEOUT = 0x24, /* next attack step when the timer runs out */
    LUNGE_STEP_AFTER_LANDING = 0x28  /* next attack step when the lunge lands */
};

/* layout as this function uses it: the lunge's frame countdown inside the battle object */
typedef struct {
    u8 pad_00[0x7E];
    u16 FramesLeft;
} LungeObjectView;

/* Put the object on a panel, mirror the panel into the attack vars, and refresh its position. */
static void lunge_move_to_panel(BattleObject *object, AIAttackVars *vars, u32 panel_x, u32 panel_y) {
    vars->TargetPanelX = panel_x;
    object->PanelX = panel_x;
    vars->TargetPanelY = panel_y;
    object->PanelY = panel_y;
    set_coordinates_from_panels(object);
    update_collision_panels_object_updateCollisionPanels(object);
}

void lunge_attack_update(AIData *ai_data, BattleObject *object, AIAttackVars *vars, u32 caller_value) {
    /* First frame of the attack: clear the bounce counter, save the target
     * panel, run the lunge setup, and start the step timer. */
    if (vars->StepInitialized == 0) {
        object->ExtraWord6c = 0;
        object->ExtraByte7a = object->ExtraByte78; /* saved target column */
        object->ExtraByte7b = object->ExtraByte79; /* saved target row */

        ai_lunge_attack_init(ai_data, object);

        vars->StepTimer = vars->Unk_32;
        vars->StepInitialized = 1;
    }

    /* Count the lunge down by one frame. A negative result means it has run out. */
    LungeObjectView *lunge = (LungeObjectView *)object;
    s32 frames_left = lunge->FramesLeft - 1;
    lunge->FramesLeft = frames_left;

    if (frames_left < 0) {
        /* Timer ran out: snap to the saved row and end the attack. */
        lunge_move_to_panel(object, vars, object->PanelX, object->ExtraByte7b);
        vars->StepAndInitFlag = LUNGE_STEP_AFTER_TIMEOUT;
        vars->StepInitialized = 0;
    } else {
        CheckNextPanelResult check = check_next_panel(object, caller_value);

        if (check.blocked != 0) {
            /* The panel check says the lunge has landed. */
            object->Flags &= ~OBJECT_FLAG_VISIBLE;

            spawn_effect_at_panel(object->PanelX, object->PanelY, object);

            lunge_move_to_panel(object, vars, object->ExtraByte78, object->ExtraByte79);

            spawn_panel_effect_ai_spawnPanelEffect(object->PanelX, object->PanelY, object);
            remove_panel_reserve(object->PanelX, object->PanelY, (uintptr_t)object);
            set_collision_region_object_setCollisionRegion(object, 1);

            vars->StepAndInitFlag = LUNGE_STEP_AFTER_LANDING;
            vars->StepInitialized = 0;
            return;
        }

        /* Still in the air: move the object by its Y velocity. */
        object->YCoord += object->YVelocity;
    }

    /* Common tail: rebuild the panel position from the coordinates and refresh collision. */
    update_object_panels(object);
    update_collision_panels_object_updateCollisionPanels(object);
}

Next ai_lungeAttackUpdate(void) {
    u32 ai_data = R4;
    u32 object = R5;
    u32 caller_value = R6;
    lunge_attack_update(G(AIData, R4), G(BattleObject, R5), G(AIAttackVars, R7), R6);
    R4 = ai_data;
    R5 = object;
    R6 = caller_value;
    RETURN_TO_CALLER();
}

/* ── ai_hoverFlightUpdate ── */
/* A stored landing panel, two bytes in the object's extra data (layout as this function uses it). */
typedef struct {
    u8 X;
    u8 Y;
} PanelTarget;

u32 object_hasNextXPanelProperty_impl(BattleObject *object);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
void spawn_effect_at_panel(u32 panelColumn, u32 panelRow, BattleObject *actor);
void spawn_panel_effect_ai_spawnPanelEffect(u32 panelX, u32 panelY, BattleObject *obj);

/* Copy a stored target panel into the object's current panel and the attack's target panel. */
static void adopt_target_panel(BattleObject *object, AIAttackVars *attack_vars, const PanelTarget *target) {
    u8 panelX = target->X;
    u8 panelY = target->Y;
    attack_vars->TargetPanelX = panelX;
    object->PanelX = panelX;
    attack_vars->TargetPanelY = panelY;
    object->PanelY = panelY;
}

/* Rebuild the panel grid position from the object's coordinates and refresh collision. */
static void sync_panels_and_collision(BattleObject *object) {
    update_object_panels(object);
    update_collision_panels_object_updateCollisionPanels(object);
}

/* Give up the object's panel reservation, set collision region 1 and set the
 * attack's attack step (0x28) with no attack element. */
static void release_hover_panel(BattleObject *object, AIAttackVars *attack_vars) {
    remove_panel_reserve(object->PanelX, object->PanelY, (uintptr_t)object);
    set_collision_region_object_setCollisionRegion(object, 1);
    attack_vars->StepAndInitFlag = AI_ATTACK_STEP_MOTION;
    attack_vars->StepInitialized = 0;
}

/* One frame of the hover flight. */
void hover_flight_update(BattleObject *object, AIAttackVars *attack_vars) {
    /* The hover timer is the low halfword of this extra word. */
    u16 *hoverTimer = (u16 *)&object->ExtraWord7c;

    /* Count down; the hover is over when the timer goes below zero. */
    if ((*hoverTimer)-- == 0) {
        /* Land on the stored panel and release it. */
        adopt_target_panel(object, attack_vars, (const PanelTarget *)&object->ExtraByte7a);
        set_coordinates_from_panels(object);
        update_collision_panels_object_updateCollisionPanels(object);
        release_hover_panel(object, attack_vars);
        sync_panels_and_collision(object);
    } else if (object_hasNextXPanelProperty_impl(object) != 0) {
        /* The panel ahead has a blocking property: hide the object, spawn the effects, land and release. */
        object->Flags &= ~OBJECT_FLAG_VISIBLE;
        spawn_effect_at_panel(object->PanelX, object->PanelY, object);

        adopt_target_panel(object, attack_vars, (const PanelTarget *)&object->ExtraByte78);
        set_coordinates_from_panels(object);
        update_collision_panels_object_updateCollisionPanels(object);

        spawn_panel_effect_ai_spawnPanelEffect(object->PanelX, object->PanelY, object);
        release_hover_panel(object, attack_vars);
    } else {
        /* The way is clear: drift by the X velocity, then resync. */
        object->XCoord += object->XVelocity;
        sync_panels_and_collision(object);
    }
}

Next ai_hoverFlightUpdate(void) {
    u32 savedR4 = R4;
    u32 object = R5;
    hover_flight_update(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedR4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ai_lungeAttackInit ── */
/* The two halfwords of the object's extra word at 0x7C: per-frame lunge steps. */
enum {
    LUNGE_STEP_X = 0,
    LUNGE_STEP_Y = 1,
};

/* Fixed-point panel dimensions, divided by the lunge speed to get the steps. */
#define LUNGE_PANEL_WIDTH_FIXED  0x280000
#define LUNGE_PANEL_HEIGHT_FIXED 0x180000

/* Initialise a lunge attack: set velocity from the AI-version speed table,
 * orient it toward the target panel, and compute per-frame sub-pixel steps
 * via BIOS signed division. */
void ai_lunge_attack_init(AIData *ai_data, BattleObject *battle_obj) {
    s16 *step = (s16 *)&battle_obj->ExtraWord7c;

    /* Clear both per-frame steps. */
    step[LUNGE_STEP_X] = 0;
    step[LUNGE_STEP_Y] = 0;

    /* Lunge speed for this AI version, used on both axes. */
    u32 speed = byte_8110E0C[ai_data->Version_16];
    battle_obj->XVelocity = speed;
    battle_obj->YVelocity = speed;

    /* X axis: the target panel column is in ExtraByte7a. */
    u8 panel_x = battle_obj->PanelX;
    u8 target_x = battle_obj->ExtraByte7a;
    s32 distance_x = target_x - panel_x;

    s32 velocity_x = battle_obj->XVelocity;
    if (distance_x < 0) {
        velocity_x = -velocity_x;
    }
    battle_obj->XVelocity = velocity_x;

    step[LUNGE_STEP_X] = bios_divide(distance_x * LUNGE_PANEL_WIDTH_FIXED, velocity_x).quotient;

    /* Y axis: the target panel row is in ExtraByte7b. */
    u8 panel_y = battle_obj->PanelY;
    u8 target_y = battle_obj->ExtraByte7b;
    s32 distance_y = target_y - panel_y;

    s32 velocity_y = battle_obj->YVelocity;
    if (distance_y < 0) {
        velocity_y = -velocity_y;
    }
    battle_obj->YVelocity = velocity_y;

    step[LUNGE_STEP_Y] = bios_divide(distance_y * LUNGE_PANEL_HEIGHT_FIXED, velocity_y).quotient;
}

/* ai_lungeAttackInit(r4 = ai_data, r5 = battle_obj) → preserved r4-r7, clobbers r0-r3, nzcv. */
Next ai_lungeAttackInit(void) {
    ai_lunge_attack_init(G(AIData, R4), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_setObjectToArmAnchorPos_8110D18 ── */
ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b);
BattleObject *spawn_object_and_link_related(u32 a1, u32 a2, u32 a3, u32 a4, BattleObject *related);

/* Arm part of a battle object whose position is used as the anchor. */
enum { ARM_PART_SLOT = 5 };

/* Spawn a type 0x6B battle object, linked to this one, at this object's arm
 * anchor position. The anchor depends on the object's name ID, alliance and
 * facing; its coordinates are passed on as 16.16 fixed point. */
void update_object_arm_position(BattleObject *object) {
    ArmPosition_getBattleArmPositionMaybe_8018810 anchor =
        get_battle_arm_position(object->NameID, ARM_PART_SLOT, object->Alliance, object->DirectionFlip);

    spawn_object_and_link_related(anchor.x << 16, 0, anchor.y << 16, 0, object);
}

/* battle_setObjectToArmAnchorPos_8110D18(battle object): the object and the caller's saved values are unchanged */
Next battle_setObjectToArmAnchorPos_8110D18(void) {
    u32 object_addr = R5, saved_c = R4, saved_a = R6, saved_b = R7;
    update_object_arm_position(G(BattleObject, object_addr));
    R4 = saved_c;
    R5 = object_addr;
    R6 = saved_a;
    R7 = saved_b;
    RETURN_TO_CALLER();
}

/* ── object_hasNextXPanelProperty ── */
/* Mask of the panel property bits: wall, hazard, special panel flag. */
#define PANEL_PROPERTY_MASK 0x3800000u

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPosition_convertXYToPanelXY_800E258 position_to_panel(s32 x, s32 y);
typedef struct {
    u32 panel_col;
    u32 panel_row;
} call_convertXYToPanelXY_800E258_result_object_hasNextXPanelProperty;
/* generated wrapper: convertXYToPanelXY_800E258 calls its typed function position_to_panel directly (C values, no guest registers) */
static inline call_convertXYToPanelXY_800E258_result_object_hasNextXPanelProperty
call_convertXYToPanelXY_800E258_object_hasNextXPanelProperty(u32 r0, u32 r1) {
    PanelPosition_convertXYToPanelXY_800E258 result = position_to_panel((s32)r0, (s32)r1);
    return (call_convertXYToPanelXY_800E258_result_object_hasNextXPanelProperty){result.column, result.row};
}

/* get_panel_parameters: returns the panel status flags word at (panel_col, panel_row), 0 if off the field. */
u32 get_panel_parameters(u32 object, u32 extra);

/* Check whether the panel one X-velocity-step ahead of the battle object
 * has any property flagged by PANEL_PROPERTY_MASK.
 * Returns 1 if any masked bits are set, 0 otherwise. */
u32 object_hasNextXPanelProperty_impl(BattleObject *object) {
    /* The original reads X and Y as 32-bit words at the object's X and Y
     * fields. The header types both as u16, so each read takes 4 bytes from
     * the member's own address, which keeps the original width. Caveat: if the
     * header gains u32 members for these fields, use them instead, and check
     * that the object is 4-byte aligned, since a word read at an unaligned
     * address rotates on the GBA. */
    u32 object_x_word = *(const u32 *)&object->X;
    u32 object_y_word = *(const u32 *)&object->YFraction;

    /* World-space X = position + velocity (the "next" panel along X) */
    u32 target_x = object_x_word + object->XVelocity;
    u32 target_y = object_y_word;

    /* Convert world coordinates to a panel (column, row) */
    call_convertXYToPanelXY_800E258_result_object_hasNextXPanelProperty panel =
        call_convertXYToPanelXY_800E258_object_hasNextXPanelProperty(target_x, target_y);

    /* Fetch that panel's status flags word */
    u32 panel_params = get_panel_parameters(panel.panel_col, panel.panel_row);

    /* Test the property bits for any set bit */
    return (panel_params & PANEL_PROPERTY_MASK) ? 1u : 0u;
}

/* object_hasNextXPanelProperty(r5 = battle object ptr) -> r0 = 0 or 1 */
Next object_hasNextXPanelProperty(void) {
    R0 = object_hasNextXPanelProperty_impl(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_checkNextPanelFlags ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPosition_convertXYToPanelXY_800E258 position_to_panel(s32 x, s32 y);
typedef struct {
    u32 panel_x;
    u32 panel_y;
} call_convertXYToPanelXY_800E258_result;
/* generated wrapper: convertXYToPanelXY_800E258 calls its typed function position_to_panel directly (C values, no guest registers) */
static inline call_convertXYToPanelXY_800E258_result call_convertXYToPanelXY_800E258(u32 r0, u32 r1) {
    PanelPosition_convertXYToPanelXY_800E258 result = position_to_panel((s32)r0, (s32)r1);
    return (call_convertXYToPanelXY_800E258_result){result.column, result.row};
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_ai_checkNextPanelFlags(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

/* Bits of the panel-parameter word that mark a panel as occupied
 * (literal pool word read at 0x8110DB0). */
#define PANEL_FLAG_MASK 0x03800000u

/* Result of the check. The object and the saved r6 are returned so the adapter
 * can put them back in their registers: the coordinate conversion clobbers them. */

/* Look at the panel an object is about to move onto (current X, Y plus Y
 * velocity) and report whether its parameters have any of PANEL_FLAG_MASK set.
 * X, Y and the velocity are 32-bit words in the object. */
CheckNextPanelResult check_next_panel(BattleObject *obj, u32 saved_r6) {
    u32 x = obj->XCoord;
    u32 y = obj->YCoord + obj->YVelocity;

    call_convertXYToPanelXY_800E258_result panel = call_convertXYToPanelXY_800E258(x, y);
    u32 params = call_object_getPanelParameters_ai_checkNextPanelFlags(panel.panel_x, panel.panel_y);

    CheckNextPanelResult out;
    out.blocked = (params & PANEL_FLAG_MASK) != 0 ? 1u : 0u;
    out.obj = obj;
    out.saved_r6 = saved_r6;
    return out;
}

/* ai_checkNextPanelFlags(r5 = battle object) -> r0 = 1 if the next panel is
 * blocked, else 0. The object register and r6 are restored to their entry values. */
Next ai_checkNextPanelFlags(void) {
    CheckNextPanelResult res = check_next_panel(G(BattleObject, R5), R6);
    R0 = res.blocked;
    R5 = (u32)(uintptr_t)res.obj;
    R6 = res.saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_refreshCollisionRegionOnPanelChange ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_setCollisionRegion_battle_refreshCollisionRegionOnPanelChange(u32 region,
                                                                                            BattleObject *object) {
    return set_collision_region_object_setCollisionRegion(object, (u8)region);
}

/* ExtraVars indices for the panel the collision region was last built on. */
enum { COLLISION_PREV_PANEL_X = 34, COLLISION_PREV_PANEL_Y = 35 };

/* Rebuild the collision region only when the object changes panels.
 * Return the collision data pointer after a rebuild, otherwise the current panel Y. */
u32 refresh_collision_region(BattleObject *object, u32 *oldPanelY) {
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    u32 prevX = object->ExtraVars[COLLISION_PREV_PANEL_X];
    u32 prevY = object->ExtraVars[COLLISION_PREV_PANEL_Y];

    *oldPanelY = prevY;

    if (panelX == prevX && panelY == prevY) {
        return panelY;
    }

    object->ExtraVars[COLLISION_PREV_PANEL_X] = panelX;
    object->ExtraVars[COLLISION_PREV_PANEL_Y] = panelY;
    return call_object_setCollisionRegion_battle_refreshCollisionRegionOnPanelChange(1, object);
}

Next battle_refreshCollisionRegionOnPanelChange(void) {
    u32 oldPanelY;
    R1 = refresh_collision_region(G(BattleObject, R5), &oldPanelY);
    RETURN_TO_CALLER();
}

/* ── battle_applyGuardStatus ── */
/* Guard reaction on a battle object:
 * - set the "guarding" and "cannot slide" status flags on it,
 * - roll a random number, keep the low two bits, and store that in the
 *   object's extra-var slot 2 (its guard-related state).
 * Returns the RNG step's result with its value replaced by the stored roll;
 * the other fields are what the RNG step leaves behind. */

enum {
    GUARD_ROLL_MASK = 3 /* the guard roll is 0..3 */
};

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
PositiveRngResult step_positive_rng(void);

static PositiveRngResult apply_guard_status(BattleObject *object) {
    object_set_flag1(OBJECT_FLAGS_GUARD, object);
    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);

    PositiveRngResult rng = step_positive_rng();
    rng.value &= GUARD_ROLL_MASK;
    object->ExtraWord68 = rng.value;
    return rng;
}

Next battle_applyGuardStatus(void) {
    PositiveRngResult res = apply_guard_status(G(BattleObject, R5));

    R3 = res.seed_sign;
    RETURN_TO_CALLER();
}

/* ── ai_scriptDispatch ── */
u32 object_read_flags(BattleObject *object);
void start_guard_ai(BattleObject *object, AIState *ai_state);
void ai_attack_guard_strike(AIData *ai_data, BattleObject *battle_obj, AIState *ai_state, AIAttackVars *attack_vars,
                            u32 *sum_out);
void init_panel_reserve_attack(AIData *ai_data, BattleObject *battle_object, AIState *ai_state,
                               AIAttackVars *attack_vars);

#define AI_GATE_MASK 0xA000u /* object flags that stop the AI script from running */

/* AI scripts: byte offsets into off_8110EAC. */
enum { GUARD_SCRIPT_GUARD = 0, GUARD_SCRIPT_STRIKE = 4, GUARD_SCRIPT_RESERVE_ATTACK = 8 };

/* Run the AI script that the AI state names, unless a gate flag of the object is set.
 * *strike_sum receives the sum that the strike script computes. */
static void run_ai_script(BattleObject *object, AIState *ai, AIData *ai_data, AIAttackVars *attack_vars,
                          u32 *strike_sum) {
    switch (ai->ScriptId) {
    case GUARD_SCRIPT_GUARD:
        start_guard_ai(object, ai);
        break;
    case GUARD_SCRIPT_STRIKE:
        ai_attack_guard_strike(ai_data, object, ai, attack_vars, strike_sum);
        break;
    case GUARD_SCRIPT_RESERVE_ATTACK:
        init_panel_reserve_attack(ai_data, object, ai, attack_vars);
        break;
    default:
        break; /* no such script */
    }
}

/* Run the script of the AI state unless the object's flags hold the AI back. *last_value receives
 * the flag mask, or the code address of the last handler called unless the script replaces it. */
static void run_ai_script_if_free(BattleObject *object, AIState *state, AIData *ai_data, AIAttackVars *vars,
                                  u32 *last_value) {
    *last_value = AI_GATE_MASK;
    if ((object_read_flags(object) & AI_GATE_MASK) == 0) {
        u32 script = state->ScriptId;
        *last_value = script == GUARD_SCRIPT_GUARD ? *off_8110ED4 : off_8110EAC[script / sizeof(*off_8110EAC)];
        run_ai_script(object, state, ai_data, vars, last_value);
    }
}

/* ai_scriptDispatch(r4 = AI data, r5 = object, r6 = AI state, r7 = attack vars) -> r1 */
Next ai_scriptDispatch(void) {
    u32 kept_r4 = R4, kept_r6 = R6;
    run_ai_script_if_free(G(BattleObject, R5), G(AIState, R6), G(AIData, R4), G(AIAttackVars, R7), &R1);
    R4 = kept_r4, R6 = kept_r6;
    RETURN_TO_CALLER();
}

/* ── ai_guardStateDispatchSubState_8110EB8 ── */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
void choose_special_or_attack9(BattleObject *r5);

/* byte offsets into the guard state's handler table */
enum { GUARD_SUB_STATE_CHOOSE_ATTACK = 0 };

/* Reset the guard counter, set the guard flag on the object, then run the
 * AI handler selected by the AI state's sub-state. */
void start_guard_ai(BattleObject *object, AIState *ai_state) {
    object->ExtraWord6c = 0;
    object_set_flag1(OBJECT_FLAGS_GUARD, object);

    switch (ai_state->SubState) {
    case GUARD_SUB_STATE_CHOOSE_ATTACK:
        choose_special_or_attack9(object);
        break;
    default: /* past the end of the handler table */
        break;
    }
}

/* ai_guardStateDispatchSubState_8110EB8(r5 = battle object, r6 = AI state) */
Next ai_guardStateDispatchSubState_8110EB8(void) {
    /* the handler's code address stays in r1 unless the handler replaces it */
    R1 = off_8110ED4[GUARD_SUB_STATE_CHOOSE_ATTACK];
    start_guard_ai(G(BattleObject, R5), G(AIState, R6));
    RETURN_TO_CALLER();
}

/* ── ai_chooseSpecialOrAttack9 ── */
PanelActionResult ai_tryActionElsePickAdjacentPanel_body(BattleObject *object, u32 kept_a, u32 kept_b,
                                                         AIAttackVars *kept_c);
void setup_attack_target_and_dispatch(u32 targetX, u32 targetY, AIData *aiData, BattleObject *battleObj,
                                      u32 dispatchParam, AIAttackVars *attackVars);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    AI_DATA_BYTES_BEFORE_STATE = 0x80,
    AI_DATA_STATE_BYTES = 0x20,
    FALLBACK_ATTACK_STEP_FRAMES = 0x50,
    FALLBACK_ATTACK = 9,
};

/* The parts of an object's AI data that this function uses: the AI script state and the attack vars. */
typedef struct {
    u8 pad_00[AI_DATA_BYTES_BEFORE_STATE];
    u8 State[AI_DATA_STATE_BYTES];
    AIAttackVars AttackVars;
} AIDataSections;

/* ai_chooseSpecialOrAttack9: 08110ED8-08110EF8 THUMB, bn6f asm32.s:6664
 * If the adjacent-panel step finds a panel, run the follow-up and set the AI
 * script to 4. Otherwise set the attack step timer to 0x50 and start attack 9. */
void choose_special_or_attack9(BattleObject *object) {
    AIData *aiData = object->AIDataPtr;
    AIDataSections *sections = (AIDataSections *)aiData;
    AIState *state = (AIState *)sections->State;
    PanelActionResult pick =
        ai_tryActionElsePickAdjacentPanel_body(object, (uintptr_t)aiData, (uintptr_t)state, &sections->AttackVars);

    if (pick.result != 0) {
        /* the panel step's results are the target panel X and Y */
        setup_attack_target_and_dispatch(pick.result, pick.detail, aiData, object, (uintptr_t)state,
                                         &sections->AttackVars);
        state->ScriptId = AI_SCRIPT_WAIT;
        return;
    }

    sections->AttackVars.StepTimer = FALLBACK_ATTACK_STEP_FRAMES;
    set_attack_zero(FALLBACK_ATTACK, object);
}

/* ai_chooseSpecialOrAttack9(r5 = caller's r5) -> returns to caller */
Next ai_chooseSpecialOrAttack9(void) {
    choose_special_or_attack9(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_attackGuardStrike ── */
/* callees */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
NonzeroParamSum find_nonzero_params(u32 offset, u32 min_name_id, u32 max_name_id, const BattleObject *object);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    /* the per-object value that shows a guard strike is already lined up */
    STRIKE_MARK_OFFSET = offsetof(BattleObject, ExtraWord6c),
    /* starting sum handed to the actor scan */
    STRIKE_SCAN_SUM_SEED = 0x67,
    /* action state the object enters to perform the strike */
    GUARD_STRIKE_ACTION = 0xA
};

/* AI action: the opponent has guarded, so prepare a guard-strike counter.
 * The AIData version byte selects the timing tables.
 *
 * sum_out receives the sum from the actor scan. When the strike is armed,
 * object_setAttack0 runs afterwards and what it leaves there stands. */
void ai_attack_guard_strike(AIData *ai_data, BattleObject *battle_obj, AIState *ai_state, AIAttackVars *attack_vars,
                            u32 *sum_out) {
    /* Clear the object's strike mark and raise its guard flag. */
    battle_obj->ExtraWord6c = 0;
    object_set_flag1(OBJECT_FLAGS_GUARD, battle_obj);

    /* Count the enemy actors that carry a strike mark. */
    NonzeroParamSum marked =
        find_nonzero_params(STRIKE_MARK_OFFSET, STRIKE_SCAN_SUM_SEED, STRIKE_MARK_OFFSET, battle_obj);
    *sum_out = marked.sum;

    if (marked.count == 0) {
        /* No target yet: arm the strike with this version's timings. */
        u32 version = ai_data->Version_16;

        attack_vars->StepTimer = byte_8110E40[version];
        attack_vars->AttackDuration = byte_8110E48[version];
        /* the target pointer refers to the object's own link field */
        attack_vars->TargetObjectPtr = (BattleObject *)&battle_obj->ExtraWord74;

        set_attack_zero(GUARD_STRIKE_ACTION, battle_obj);
    }

    /* Reset the AI state: script 0, sub-state 0. */
    ai_state->ScriptId = 0;
    /* one halfword store: clears SubState and AttackDecisionFlag together */
    *(u16 *)&ai_state->SubState = 0;
}

/* ai_attackGuardStrike(r4 = AIData, r5 = battle object, r6 = AI state,
 *                      r7 = AI attack vars, r10 passthrough)
 *   -> r1 (scan sum, or as object_setAttack0 left it); r4, r6, r7 kept. */
Next ai_attackGuardStrike(void) {
    u32 ai_data = R4, ai_state = R6, attack_vars = R7, saved_r5 = R5;
    ai_attack_guard_strike(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), &R1);
    R4 = ai_data;
    R6 = ai_state;
    R7 = attack_vars;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── ai_initPanelReserveAttack ── */
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    RESERVE_ATTACK_ACTION = 0xB /* action state the object enters for this attack */
};

/* ai_initPanelReserveAttack (08110F36): reserve the panel under the battle object,
 * then load the AI attack parameters for this AI version. */
void init_panel_reserve_attack(AIData *ai_data, BattleObject *battle_object, AIState *ai_state,
                               AIAttackVars *attack_vars) {
    u32 panel_x = battle_object->PanelX;
    u32 panel_y = battle_object->PanelY;

    /* Save the panel position in the object's scratch bytes. */
    battle_object->ExtraByte78 = panel_x;
    battle_object->ExtraByte79 = panel_y;

    reserve_panel(panel_x, panel_y, (ObjectHeader *)battle_object);

    /* Per-version attack parameters. The tables are indexed by the AI version byte. */
    u32 version = ai_data->Version_16;

    /* This store is a halfword, wider than the header's member. */
    *(u16 *)&attack_vars->SubStepIndex = byte_8110E60[version];
    attack_vars->ScratchVar = byte_8110E68[version];
    attack_vars->Unk_32 = byte_8110E70[version];
    attack_vars->AiAttackParam = byte_8110E50[version];
    attack_vars->Unk_36 = byte_8110E58[version];
    attack_vars->Damage = byte_8110E30[version];
    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_SMALL_BONUS;

    /* The boost is also stored as a halfword. */
    *(u16 *)&attack_vars->AttackBoost2 = byte_8110E24[version];

    /* Callback that the panel chooser calls: the address of the object's extra word. */
    attack_vars->PanelChooseCallback = (uintptr_t)&battle_object->ExtraWord70;

    set_attack_zero(RESERVE_ATTACK_ACTION, battle_object);

    /* Clear the AI script id. */
    ai_state->ScriptId = 0;
}

/* sub_08110F36(r4 = AI data, r5 = battle object, r6 = AI state, r7 = attack vars) */
Next ai_initPanelReserveAttack(void) {
    init_panel_reserve_attack(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_tryActionElsePickAdjacentPanel_8110F8C ── */
/* prototypes of the typed callees */
PanelFlagResult panel_flags_for_object(BattleObject *obj);
PanelFlagResult_panelFlagCheck_8015D80 check_adjacent_neighbor_panels(BattleObject *obj, const u32 *paramTable,
                                                                      const s8 *neighborOffsets, u32 *second_value);

/* ai_tryActionElsePickAdjacentPanel_8110F8C — update step that tries two behaviours in turn.
 *
 * The object's panel flag check runs first; if it allows the action (nonzero) we stop there.
 * Otherwise a random adjacent panel is picked for the same object as a fallback.
 * The result/detail pair carries the outcome of whichever step ran last, and the caller's
 * kept values are handed back unchanged. */
PanelActionResult ai_tryActionElsePickAdjacentPanel_body(BattleObject *object, u32 kept_a, u32 kept_b,
                                                         AIAttackVars *kept_c) {
    PanelActionResult out;
    PanelFlagResult flags;
    u32 checked_value;

    flags = panel_flags_for_object(object);
    if (flags.allowed != 0) {
        /* The flag check handled the object; report its result. */
        out.result = flags.allowed;
        out.detail = flags.flag_check_value;
    } else {
        /* The flag check did nothing; fall back to picking a neighbouring panel.
         * The parameter and offset tables are ROM data known only by their addresses. */
        PanelFlagResult_panelFlagCheck_8015D80 neighbor =
            check_adjacent_neighbor_panels(object, byte_8111020, byte_8111014, &checked_value);
        out.result = neighbor.resultBits;
        /* Where the pick yields no new detail, the flag check's detail remains. */
        out.detail = (neighbor.pickedY & neighbor.keepMask) | (flags.flag_check_value & ~neighbor.keepMask);
    }

    out.object = (uintptr_t)object;
    out.kept_a = kept_a;
    out.kept_b = kept_b;
    out.kept_c = kept_c;
    return out;
}

/* ai_tryActionElsePickAdjacentPanel_8110F8C(object) -> result, detail (last step's), kept values preserved */
Next ai_tryActionElsePickAdjacentPanel_8110F8C(void) {
    PanelActionResult res = ai_tryActionElsePickAdjacentPanel_body(G(BattleObject, R5), R4, R6, G(AIAttackVars, R7));
    R0 = res.result;
    R1 = res.detail;
    R4 = res.kept_a;
    R5 = res.object;
    R6 = res.kept_b;
    R7 = (u32)(uintptr_t)res.kept_c;
    RETURN_TO_CALLER();
}

/* ── battle_checkPanelFlagsByState_8110FA2 ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelFlagResult_panelFlagCheck_8015D80 panel_flag_check(u32 panel_x, u32 panel_y, u32 arg2, u32 arg3, const s8 *table,
                                                        BattleObject *enemy_object);

/* Check the panels around the object that the list for its state names, with the panel flags that
 * its alliance needs. */
PanelFlagResult panel_flags_for_object(BattleObject *obj) {
    const s8 *const *lists = (const s8 *const *)(uintptr_t)A_off_8110FC4;
    PanelParamPair flags = get_alliance_dependent_panel_param_args(byte_8111020, obj);
    PanelFlagResult_panelFlagCheck_8015D80 check =
        panel_flag_check(obj->PanelX, obj->PanelY, flags.param, flags.args, lists[obj->ExtraWord68], obj);

    return (PanelFlagResult){
        .allowed = check.resultBits,
        .flag_check_value = (check.pickedY & check.keepMask) | (obj->PanelY & ~check.keepMask),
    };
}

/* battle_checkPanelFlagsByState_8110FA2(r5 = battle object) -> r0 r1 */
Next battle_checkPanelFlagsByState_8110FA2(void) {
    PanelFlagResult result = panel_flags_for_object(G(BattleObject, R5));
    R0 = result.allowed;
    R1 = result.flag_check_value;
    RETURN_TO_CALLER();
}

/* ── ai_pickAdjacentNeighborPanel ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelDraw draw_flagged_panel_with_seed_sign(u32 panel_x, u32 panel_y, u32 arg2, u32 arg3, const s8 *table,
                                            BattleObject *enemy_object, u32 *seed_sign);

/* ai_pickAdjacentNeighborPanel: looks up the panel under the AI object,
 * fetches the alliance-dependent parameter entry, then picks among the
 * neighbouring panels that pass the entry's filter.
 * second_value is set from the last panel_flag_check call; it stays as it is when there is none. */
PanelFlagResult_panelFlagCheck_8015D80 check_adjacent_neighbor_panels(BattleObject *obj, const u32 *paramTable,
                                                                      const s8 *neighborOffsets, u32 *second_value) {
    u32 panelX = obj->PanelX;
    u32 panelY = obj->PanelY;

    /* Parameter entry for this object's alliance. */
    PanelParamPair entry = get_alliance_dependent_panel_param_args(paramTable, obj);

    u32 seed_sign = 0;
    PanelDraw panel_draw =
        draw_flagged_panel_with_seed_sign(panelX, panelY, entry.param, entry.args, neighborOffsets, obj, &seed_sign);
    *second_value = (panel_draw.second_value & panel_draw.second_mask) | (panelY & ~panel_draw.second_mask);
    return panel_draw.panel;
}

Next ai_pickAdjacentNeighborPanel(void) {
    u32 savedR4 = R4;
    PanelFlagResult_panelFlagCheck_8015D80 check =
        check_adjacent_neighbor_panels(G(BattleObject, R5), G(u32, A_byte_8111020), G(s8, A_byte_8111014), &R1);
    R4 = savedR4;
    R0 = check.resultBits;
    R1 = (check.pickedY & check.keepMask) | (R1 & ~check.keepMask);
    RETURN_TO_CALLER();
}

/* ── aiAttack_aimAtTargetPanel_8111030 ── */
/* Attack-target setup. Stores the target panel and per-AI-version defaults into
 * the attack vars, points the target object slot into the attacker's extra vars,
 * works out which way the target panel lies, then starts the attack and hands
 * off to the attack-step dispatcher. */

FrontDirection front_direction_of(BattleObject *obj);
u32 set_attack_zero(u32 attack, BattleObject *object);
u32 dispatch_dash_step(BattleObject *object, AIAttackVars *vars);

#define AI_PANEL_PARAM_FLAGS2_DEFAULT 0x0F880080u

/* Direction codes of the attack step */
enum {
    TARGET_ROW_NOT_BELOW = 0,
    TARGET_ROW_BELOW = 1,
    TARGET_COLUMN_BEHIND = 2,
    TARGET_COLUMN_AHEAD = 3,
};

enum {
    AIM_AT_PANEL_ATTACK = 0xC,
};

/* Direction code for the attack step. The column offset is checked first,
 * scaled by the object's facing; if the columns match, the row offset decides. */
static u32 attack_direction(BattleObject *battleObj, u32 targetX, u32 targetY, u32 facing) {
    u32 panelX = battleObj->PanelX;
    if (panelX != targetX) {
        s32 dx = targetX - panelX;
        s32 scaled = dx * facing;
        return scaled > 0 ? TARGET_COLUMN_AHEAD : TARGET_COLUMN_BEHIND;
    }
    u32 panelY = battleObj->PanelY;
    if (panelY == targetY) {
        return TARGET_ROW_NOT_BELOW;
    }
    s32 dy = targetY - panelY;
    return dy > 0 ? TARGET_ROW_BELOW : TARGET_ROW_NOT_BELOW;
}

void setup_attack_target_and_dispatch(u32 targetX, u32 targetY, AIData *aiData, BattleObject *battleObj,
                                      u32 dispatchParam, AIAttackVars *attackVars) {
    attackVars->TargetPanelX = targetX;
    attackVars->TargetPanelY = targetY;
    attackVars->AttackVariant = 1;

    /* Per-AI-version tables */
    u32 versionIndex = aiData->Version_16;
    attackVars->ScratchVarWord = byte_8110DF4[versionIndex];
    attackVars->AttackDuration = byte_8110E38[versionIndex];

    attackVars->AiAttackParamWord = 0;
    attackVars->PanelParamFlags2 = AI_PANEL_PARAM_FLAGS2_DEFAULT;
    /* The target object slot lives in the attacker's extra vars */
    attackVars->TargetObjectPtr = (BattleObject *)&battleObj->ExtraWord74;

    u32 facing = front_direction_of(battleObj).facing_multiplier;
    /* Compare against the stored (byte-sized) target panel, not the raw arguments */
    u32 direction = attack_direction(battleObj, attackVars->TargetPanelX, attackVars->TargetPanelY, facing);
    battleObj->ExtraWord68 = direction;

    set_attack_zero(AIM_AT_PANEL_ATTACK, battleObj);
    dispatch_dash_step(battleObj, attackVars);
}

/* aiAttack_aimAtTargetPanel_8111030(r0 = target X, r1 = target Y, r4 = AI data, r5 = object,
 *             r6 = dispatch param, r7 = attack vars) */
Next aiAttack_aimAtTargetPanel_8111030(void) {
    setup_attack_target_and_dispatch(R0, R1, G(AIData, R4), G(BattleObject, R5), R6, G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_spawnPanelEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_ai_spawnPanelEffect;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_ai_spawnPanelEffect
call_object_getCoordinatesForPanels_ai_spawnPanelEffect(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_ai_spawnPanelEffect){result.x, result.y};
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

/* Low byte of the effect parameter: which t1 effect to spawn. */
#define PANEL_EFFECT_ID 0x15

/* Spawn effect 0x15 at the centre of panel (panelX, panelY), mirrored to match
 * the facing of the AI's battle object. */
void spawn_panel_effect_ai_spawnPanelEffect(u32 panelX, u32 panelY, BattleObject *obj) {
    /* The effect is flipped when exactly one of alliance / direction flip is set.
     * This goes in the second byte of the effect parameter. */
    u32 flip = (obj->Alliance ^ obj->DirectionFlip) << 8;

    call_object_getCoordinatesForPanels_result_ai_spawnPanelEffect pos =
        call_object_getCoordinatesForPanels_ai_spawnPanelEffect(panelX, panelY);

    /* x, y from the panel, z = 0 */
    spawn_effect_object_0(pos.x, pos.y, 0, PANEL_EFFECT_ID | flip);
}

/* ai_spawnPanelEffect(r0 = panel x, r1 = panel y, r5 = battle object) */
Next ai_spawnPanelEffect(void) {
    /* The caller expects both back; the spawn code can change them. */
    u32 savedR4 = R4;
    u32 object = R5;
    spawn_panel_effect_ai_spawnPanelEffect(R0, R1, G(BattleObject, R5));
    R4 = savedR4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── spawn_effectAtPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_spawn_effectAtPanel;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_spawn_effectAtPanel
call_object_getCoordinatesForPanels_spawn_effectAtPanel(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_spawn_effectAtPanel){result.x, result.y};
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

/* Spawn an effect object at the screen position of a battle panel.
 * Bits 8+ of the spawn parameters carry the acting object's alliance XOR direction flip. */
#define EFFECT_SPAWN_BASE_FLAGS_spawn_effectAtPanel 0x14

void spawn_effect_at_panel(u32 panelColumn, u32 panelRow, BattleObject *actor) {
    /* Read the flip bits before the coordinate call, as the original does. */
    u32 alliance = actor->Alliance;
    u32 directionFlip = actor->DirectionFlip;
    u32 flipBits = (alliance ^ directionFlip) << 8;

    call_object_getCoordinatesForPanels_result_spawn_effectAtPanel coords =
        call_object_getCoordinatesForPanels_spawn_effectAtPanel(panelColumn, panelRow);

    spawn_effect_object_0(coords.x, coords.y, 0, EFFECT_SPAWN_BASE_FLAGS_spawn_effectAtPanel | flipBits);
}

/* spawn_effectAtPanel: r0 = panel column, r1 = panel row, r5 = acting battle object.
 * The spawn call runs register code, so r4 and r5 are held and put back. */
Next spawn_effectAtPanel(void) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    spawn_effect_at_panel(R0, R1, G(BattleObject, R5));
    R4 = savedR4;
    R5 = savedR5;
    RETURN_TO_CALLER();
}
