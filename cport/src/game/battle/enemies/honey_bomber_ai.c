/*
 * battle/enemies/honey_bomber_ai.c
 * The AI of the virus HonyBmbr, and at its end an attack that spawns object 0x54 and may belong to another
 * enemy.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_dispatchHitElement_81127C8 ── */
u32 start_panel_move_aiAttack_selectPanelAndStartMove_81127E8(BattleObject *object, AIAttackVars *attack);
void ai_teleport_step(BattleObject *battleObj, AIAttackVars *aiVars, u32 *lastValue);
ExitAttackResult ai_attackStepWaitEnd_body(BattleObject *battleObject, AIAttackVars *attackVars, u32 exitData);

/* The attack step byte is a byte offset into the handler table. */
enum { STEP_SELECT_PANEL = 0, STEP_TELEPORT = 4, STEP_WAIT_END = 8 };

/* AI attack dispatch: run the step handler chosen by the attack step of the
 * attacker's AI attack vars. Returns the value the handler leaves behind; the
 * handlers that take one start with their own table entry. */
static u32 dispatch_hit_element(BattleObject *object, AIAttackVars *attackVars) {
    u32 element = attackVars->AttackStep;
    u32 value = off_81127DC[element / sizeof(*off_81127DC)];

    switch (element) {
    case STEP_SELECT_PANEL:
        value = start_panel_move_aiAttack_selectPanelAndStartMove_81127E8(object, attackVars);
        break;
    case STEP_TELEPORT:
        ai_teleport_step(object, attackVars, &value);
        break;
    case STEP_WAIT_END:
        value = ai_attackStepWaitEnd_body(object, attackVars, value).ai_or_collision_data;
        break;
    default: /* past the table: out of domain */
        break;
    }
    return value;
}

/* ai_dispatchHitElement_81127C8(r4, r5 = battle object, r6, r7 = &AI attack vars, lr)
 *   -> r1 (left behind by the dispatched handler), r5 kept. */
Next ai_dispatchHitElement_81127C8(void) {
    u32 object = R5, saved_r4 = R4;
    R1 = dispatch_hit_element(G(BattleObject, R5), G(AIAttackVars, R7));
    R5 = object;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── aiAttack_selectPanelAndStartMove_81127E8 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Reserve the panel that the attack's panel chooser picks and start moving there; without one, the attack ends.
 * Returns the word that object_presentCollisionData later stores as the object's accumulated collision flags: it stores whatever
 * the attack step left in r1. */
u32 start_panel_move_aiAttack_selectPanelAndStartMove_81127E8(BattleObject *object, AIAttackVars *attack) {
    if (object_can_move(object)) {
        AiPanelPosition panel = choose_ai_target_panel(0, attack->PanelChooseCallback, 0, 0, object, attack);
        if (panel.x != 0) {
            object->FuturePanelX = panel.x;
            object->FuturePanelY = panel.y;
            reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
            CollisionData *collision = object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object).collisionData;
            object->CurAnim = 1;
            attack->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
            attack->StepAndInitFlag = AI_ATTACK_STEP_START;
            return (uintptr_t)collision;
        }
    }
    /* The object cannot move or no panel fits: leave the attack state. */
    attack->AttackSucceeded = 0;
    return exit_attack_state_object_exitAttackState(object).ai_or_collision_data;
}

Next aiAttack_selectPanelAndStartMove_81127E8(void) {
    R1 = start_panel_move_aiAttack_selectPanelAndStartMove_81127E8(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_teleportToPanelStep ── */
highlight_result highlight_panel(u32 panel, u32 arg1);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ArmRefreshResult refresh_ai_sprite(BattleObject *battleObject);

/* ai_teleportToPanelStep: 08112820-0811288C
 *
 * Runs one frame of the 3-step teleport animation for a battle object.
 *   timer > 3:  blink the highlight on the reserved panel.
 *   timer == 3: spawn the teleport-out sparkle at the target panel.
 *   timer < 3:  no visual for this step.
 * The timer is then decremented. When it reaches zero: spawn the teleport-in
 * sparkle at the current position, commit the reserved panel, release the
 * reservation, update coordinates and collision, refresh the sprite and
 * restart the cycle.
 */

enum {
    TELEPORT_HIGHLIGHT_BLINK_BIT = 4,   /* the panel is highlighted while this timer bit is clear */
    TELEPORT_OUT_SPARKLE_PARAMS = 0x15, /* effect parameters of the departure sparkle */
    TELEPORT_IN_SPARKLE_PARAMS = 0x14   /* effect parameters of the arrival sparkle */
};

/* Z-axis offset applied for sparkle placement. */
#define TELEPORT_Z_OFFSET 0x00100000u

/* lastValue is the second value handed back to the caller; it is only written
 * where this step produces one, so otherwise it keeps what it already holds. */
void ai_teleport_step(BattleObject *battleObj, AIAttackVars *aiVars, u32 *lastValue) {
    u32 timer = aiVars->StepTimer;

    if (timer > AI_ATTACK_STEP_TIMER_BRIEF_PAUSE) {
        if (timer & TELEPORT_HIGHLIGHT_BLINK_BIT) {
            *lastValue = TELEPORT_HIGHLIGHT_BLINK_BIT;
        } else {
            /* Highlight the reserved future panel. */
            u32 column = battleObj->FuturePanelX;
            u32 row = battleObj->FuturePanelY;
            *lastValue = highlight_panel(column, row).highlighted;
        }
    } else if (timer == AI_ATTACK_STEP_TIMER_BRIEF_PAUSE) {
        /* Spawn the teleport-out sparkle at the target panel. */
        u32 column = battleObj->FuturePanelX;
        u32 row = battleObj->FuturePanelY;
        PanelPos_object_getCoordinatesForPanels coords = panel_to_screen_coords(column, row);
        *lastValue = spawn_effect_object_0_report(coords.x, coords.y, TELEPORT_Z_OFFSET, TELEPORT_OUT_SPARKLE_PARAMS)
                         .list_head_or_slot_map;
    }

    /* Advance the step timer by one frame. */
    if (--aiVars->StepTimer != 0) {
        return;
    }

    /* Timer expired: spawn the teleport-in sparkle above the object's position. */
    const Rec_ai_teleport_step_pos *position = (const Rec_ai_teleport_step_pos *)&battleObj->X;
    u32 x = position->unk_00;
    u32 y = position->unk_04;
    u32 z = position->unk_08 + TELEPORT_Z_OFFSET;
    *lastValue = x;
    spawn_effect_object_0(x, y, z, TELEPORT_IN_SPARKLE_PARAMS);

    /* Commit the reserved panel as the object's actual position. */
    u32 futureColumn = battleObj->FuturePanelX;
    battleObj->PanelX = futureColumn;
    u32 futureRow = battleObj->FuturePanelY;
    battleObj->PanelY = futureRow;

    /* Release the panel reservation, recompute coordinates, update collision. */
    remove_panel_reserve(futureColumn, futureRow, (uintptr_t)battleObj);
    set_coordinates_from_panels(battleObj);
    update_collision_panels_object_updateCollisionPanels(battleObj);

    *lastValue = refresh_ai_sprite(battleObj).arm_y;

    /* Restart the teleport cycle. */
    aiVars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    aiVars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
}

/* ai_teleportToPanelStep(r5 = battleObj, r7 = aiAttackVars, lr) -> r1; r4 and r5
 * come back as they were */
Next ai_teleportToPanelStep(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    ai_teleport_step(G(BattleObject, R5), G(AIAttackVars, R7), &R1);
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepWaitEnd ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

#define WORD_ALL_ONES 0xFFFFFFFF /* a word with every bit set */

/* ObjectFlags1 bit that the attack step wait clears when it ends */
enum { ATTACK_STEP_WAIT_FLAG = 0x40 };

/* ai_attackStepWaitEnd (0811288C): count down the attack step timer. While it is still
 * running, do nothing. When it reaches zero, end the wait: clear the attack step wait flag,
 * start moving, stop the animation, mark the attack as succeeded, and leave the attack state.
 * While waiting, the result hands the caller's exit data back and keeps its other value;
 * otherwise it is what leaving the attack state returns. */
ExitAttackResult ai_attackStepWaitEnd_body(BattleObject *battleObject, AIAttackVars *attackVars, u32 exitData) {
    /* count the step timer down; keep waiting while it is still running */
    if (--attackVars->StepTimer != 0) {
        /* exit data, no carry, keep everything, no object flags, no AI data */
        return (ExitAttackResult){exitData, 0, WORD_ALL_ONES, 0, 0};
    }

    clear_object_flags(ATTACK_STEP_WAIT_FLAG, battleObject);
    object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, battleObject);
    battleObject->CurAnim = 0;
    attackVars->AttackSucceeded = 1;

    return exit_attack_state_object_exitAttackState(battleObject);
}

Next ai_attackStepWaitEnd(void) {
    ExitAttackResult result = ai_attackStepWaitEnd_body(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    R1 = result.ai_or_collision_data;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackStepDispatch_81128B2 ── */
void ai_attack_step_tick(u32 attackStarted, BattleObject *obj, AIAttackVars *vars_addr);
u32 update_attack_hit_step(BattleObject *object, AIAttackVars *attackVars);
void advance_attack_substep(BattleObject *attacker, AIAttackVars *attackVars, const u32 *soundParam, u32 *stepLimit);
ExitDelayOutcome count_down_then_exit_attack(BattleObject *object, u32 useAltExit, AIAttackVars *attackVars,
                                             u32 incomingExitData, u32 incomingAiData);

/* AttackStep values (byte offsets into the handler table) */
enum { ANIM_ATTACK_START = 0, ANIM_ATTACK_HIT = 4, ANIM_ATTACK_SUBSTEP = 8, ANIM_ATTACK_EXIT = 0xC };

/* The handlers of the original (Thumb addresses): a step that returns early leaves its own behind */
#define ANIM_ATTACK_HANDLERS ((const u32 *)(uintptr_t)A_off_81128C4)

/* Runs the current step of an attack that follows its animation. Returns what the step leaves, which some
 * callers hand on. */
static u32 dispatch_anim_attack_step(BattleObject *object, AIAttackVars *vars) {
    u32 left_value = ANIM_ATTACK_HANDLERS[vars->AttackStep / sizeof(*ANIM_ATTACK_HANDLERS)];

    switch (vars->AttackStep) {
    case ANIM_ATTACK_START:
        ai_attack_step_tick(vars->AttackStep, object, vars);
        break;
    case ANIM_ATTACK_HIT:
        left_value = update_attack_hit_step(object, vars);
        break;
    case ANIM_ATTACK_SUBSTEP: {
        u32 sound_param = 0;
        advance_attack_substep(object, vars, &sound_param, &left_value);
        break;
    }
    case ANIM_ATTACK_EXIT:
        left_value = count_down_then_exit_attack(object, false, vars, left_value, 0).exitData;
        break;
    default: /* past the handler table */
        break;
    }
    return left_value;
}

/* battle_aiAttackStepDispatch_81128B2(r5 = battle object) -> r1 */
Next battle_aiAttackStepDispatch_81128B2(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R1 = dispatch_anim_attack_step(G(BattleObject, R5), G(AIAttackVars, R7));
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepTick ── */
/* Tick the attack step and switch to the hit pose when it expires. */
void ai_attack_step_tick(u32 attackStarted, BattleObject *obj, AIAttackVars *vars_addr) {
    AIAttackVars *vars = (AIAttackVars *)(uintptr_t)vars_addr;

    if (attackStarted == 0) {
        vars->StepInitialized = 1;
        obj->CurAnim = 1;
    }

    if (--vars->StepTimer == 0) {
        obj->CurAnim = CUR_ANIM_SETTLE;
        vars->StepAndInitFlag = AI_ATTACK_STEP_START;
    }
}

Next ai_attackStepTick(void) {
    ai_attack_step_tick(R0, G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_attackAnimHitStep ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
u32 object_read_flags(BattleObject *object_addr);

enum {
    ANIM_FRAME_FLAG_ATTACK_DONE = 0x80, /* frame attribute bit that ends the wait */
    FOLLOW_UP_OBJECT_FLAG = 0x2000,     /* object flag that picks the next attack step */
    ATTACK_STEP_FLAG_SET = 1,
    ATTACK_STEP_FLAG_CLEAR = 3
};

/* Wait for the hit animation to finish, then select the next attack step.
 * Return the last mask tested and the object's sprite. */
u32 update_attack_hit_step(BattleObject *object, AIAttackVars *attackVars) {
    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)object);
    u32 result = ANIM_FRAME_FLAG_ATTACK_DONE;

    if (!(frame.attr_flags & ANIM_FRAME_FLAG_ATTACK_DONE)) {
        return result;
    }

    object->CurAnim = CUR_ANIM_ANIM_WAIT;
    attackVars->SubStepIndex = 0;

    u32 flags = object_read_flags(object);
    attackVars->AttackStepIndex = (flags & FOLLOW_UP_OBJECT_FLAG) ? ATTACK_STEP_FLAG_SET : ATTACK_STEP_FLAG_CLEAR;
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;

    result = FOLLOW_UP_OBJECT_FLAG;
    return result;
}

Next ai_attackAnimHitStep(void) {
    u32 result = update_attack_hit_step(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = result;
    RETURN_TO_CALLER();
}

/* ── ai_attackPhaseSubStep ── */
SpawnBattleObjectResult spawn_attack_at_front_panel(BattleObject *attacker, AIAttackVars *attackVars);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum { SOUND_ATTACK_CHARGE = 0x1A8 };

/* Per-frame substep driver of an AI attack.
 * soundParam is read only after the attack has been queued.
 * stepLimit is written only on the frame the substep timer runs out. */
void advance_attack_substep(BattleObject *attacker, AIAttackVars *attackVars, const u32 *soundParam, u32 *stepLimit) {
    /* Queue the attack once at the start of each substep. */
    if (attackVars->StepInitialized == 0) {
        attackVars->StepInitialized = 1;
        *stepLimit = spawn_attack_at_front_panel(attacker, attackVars).out_r1;
        play_sound_effect(SOUND_ATTACK_CHARGE, *soundParam);
        attackVars->StepTimer = attackVars->ChargeCycles;
    }

    if (--attackVars->StepTimer != 0) {
        return;
    }

    /* Compare the full incremented index before byte truncation. */
    u32 nextSubStep = attackVars->SubStepIndex + 1u;
    attackVars->SubStepIndex = nextSubStep;
    u32 subStepCount = attackVars->AttackStepIndex;

    if (nextSubStep < subStepCount) {
        /* Allow the next substep to queue its attack. */
        attackVars->StepInitialized = 0;
    } else {
        /* All substeps complete. Start the attack duration timer. */
        attackVars->StepTimer = attackVars->AttackDuration;
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
    }

    *stepLimit = subStepCount;
}

Next ai_attackPhaseSubStep(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    advance_attack_substep(G(BattleObject, R5), G(AIAttackVars, R7), &R2, &R1);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── ai_queueAttackFromFrontPanel ── */
FrontDirection front_direction_of(BattleObject *obj);
SpawnBattleObjectResult spawn_battle_object_battle_spawnInitializedObject6c_80D1EB8(u32 panelX, u32 panelY,
                                                                                    u32 extraWord68, u32 extraWord6c,
                                                                                    u32 spawnParams,
                                                                                    BattleObject *sourceObj, u32 damage,
                                                                                    BattleObject *relatedObj);

enum {
    ATTACK_SLOT_STRIDE = 4, /* bytes between the slots of successive sub-steps */
};

/* Spawn the attack object on the panel one step in front of the attacker. */
SpawnBattleObjectResult spawn_attack_at_front_panel(BattleObject *attacker, AIAttackVars *attackVars) {
    u32 direction = front_direction_of(attacker).facing_multiplier;
    u32 panelX = attacker->PanelX + direction;
    u32 panelY = attacker->PanelY;

    u32 baseSlot = (uintptr_t)attacker + attackVars->TimerOrCycles;
    u32 subStep = attackVars->SubStepIndex;
    u32 attackSlot = baseSlot + subStep * ATTACK_SLOT_STRIDE;
    u32 firstSlot = subStep != 0 ? baseSlot : 0;

    /* Pack the difficulty tier and sub-step into the spawn parameters. */
    u32 params = attackVars->AttackVariant | (subStep << 8);
    u32 damage = attackVars->DamageAndExtraDamage;
    BattleObject *boostObj = (BattleObject *)((u8 *)attacker + attackVars->AttackBoost2);

    return spawn_battle_object_battle_spawnInitializedObject6c_80D1EB8(panelX, panelY, attackSlot, firstSlot, params,
                                                                       attacker, damage, boostObj);
}

void queue_attack_from_front_panel(BattleObject *attacker, AIAttackVars *attackVars) {
    spawn_attack_at_front_panel(attacker, attackVars);
}

Next ai_queueAttackFromFrontPanel(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    SpawnBattleObjectResult spawned = spawn_attack_at_front_panel(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = spawned.out_r1;
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_checkAnyHitFlag ── */
/* Check whether any hit flag in the object's collision data is set and, if so,
 * raise the object's "was hit" marker in ExtraVars.
 *
 * Returns the summed hit flags. If the object's current action is 0x0B the check
 * is skipped entirely and passThroughValue is returned unchanged. */
u32 battle_checkAnyHitFlag_impl(BattleObject *self, u32 passThroughValue) {
    /* Custom actions (0x0B) never run the hit-flag check. */
    if (self->CurAction == CUR_ACTION_FOLLOW_OWNER) {
        return passThroughValue;
    }

    CollisionData *collision = self->CollisionDataPtr;

    /* Sum the five hit-flag halfwords: any nonzero bit means a hit. */
    u32 hitFlags = collision->PanelDamage1 + (u32)collision->PanelDamage2 + collision->PanelDamage3 +
                   collision->PanelDamage4 + collision->PanelDamage5;

    if (hitFlags != 0) {
        self->ExtraWord60 = 1;
    }

    return hitFlags;
}

/* battle_checkAnyHitFlag(object, pass-through value) -> hit flag sum */
Next battle_checkAnyHitFlag(void) {
    R1 = battle_checkAnyHitFlag_impl(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_objectCleanupExtraAllocsAndDispatch ── */
void reset_hp_gauge_state(BattleObject *obj);
void update_object_dispatch_phase(BattleObject *object, u32 r2, u32 r3);

/* Battle object cleanup: when the object is in phase 0, release its three optional
 * extra objects that are non-null, then always run the phase dispatcher. */

/* Releases one extra object, skipping null pointers. */
static void free_extra_alloc_if_set(BattleObject *extra) {
    if (extra != NULL) {
        reset_hp_gauge_state(extra);
    }
}

/* Cleanup runs only in phase 0. */
static void battle_objectCleanupExtraAllocs(BattleObject *object) {
    if (object->CurPhase != 0) {
        return;
    }
    free_extra_alloc_if_set(object->ExtraObject68);
    free_extra_alloc_if_set(object->ExtraObject6c);
    free_extra_alloc_if_set(object->ExtraObject70);
}

/* Cleans up the extra objects, then hands the object and the two handler values
 * to the per-frame phase dispatcher. */
static void battle_objectCleanupAndDispatch(u32 phase_data, u32 phase_context, BattleObject *object) {
    battle_objectCleanupExtraAllocs(object);
    update_object_dispatch_phase(object, phase_data, phase_context);
}

/* battle_objectCleanupExtraAllocsAndDispatch at 0x08112A1E.
 * Outputs are whatever the dispatcher leaves in the guest registers. */
Next battle_objectCleanupExtraAllocsAndDispatch(void) {
    u32 saved_r5 = R5;
    battle_objectCleanupAndDispatch(R2, R3, G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── snakearm_dispatchScriptStep ── */
void snake_arm_init_stage4(AIData *data, BattleObject *object, AIState *state, AIAttackVars *attack_vars,
                           u32 *last_value);
void snake_arm_tick(AIData *ai_data, BattleObject *obj, AIState *ai_state, AIAttackVars *attack_vars, u32 *last_value);

/* ScriptId values (byte offsets into the handler table) */
enum { SNAKE_ARM_INIT = 0, SNAKE_ARM_TICK = 4 };

/* The handlers of the original (Thumb addresses): a step that returns early leaves its own behind */
#define SNAKE_ARM_HANDLERS ((const u32 *)(uintptr_t)A_off_8112A5C)

/* Runs the script of a snake arm (ScriptId). Returns what the step leaves, which some
 * callers hand on. */
static u32 dispatch_snake_arm_script(AIData *ai_data, BattleObject *object, AIState *state, AIAttackVars *vars) {
    u32 left_value = SNAKE_ARM_HANDLERS[state->ScriptId / sizeof(*SNAKE_ARM_HANDLERS)];

    switch (state->ScriptId) {
    case SNAKE_ARM_INIT:
        snake_arm_init_stage4(ai_data, object, state, vars, &left_value);
        break;
    case SNAKE_ARM_TICK:
        snake_arm_tick(ai_data, object, state, vars, &left_value);
        break;
    default: /* past the handler table */
        break;
    }
    return left_value;
}

/* snakearm_dispatchScriptStep(r5 = battle object) -> r1 */
Next snakearm_dispatchScriptStep(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R1 = dispatch_snake_arm_script(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_aiSnakeArmStepInitStage4 ── */
void snake_arm_tick(AIData *ai_data, BattleObject *obj, AIState *ai_state, AIAttackVars *attack_vars, u32 *last_value);

enum { SNAKE_ARM_SCRIPT_TICK = 4 };

/* Stage-4 step initializer for the snake-arm AI: load the step timer for the AI's version
 * and go on with the tick step at once. last_value receives what the tick leaves. */
void snake_arm_init_stage4(AIData *data, BattleObject *object, AIState *state, AIAttackVars *attack_vars,
                           u32 *last_value) {
    const u8 *frames_of_version = byte_81129D6;

    state->Timer = frames_of_version[data->Version_16];
    state->ScriptId = SNAKE_ARM_SCRIPT_TICK;
    *last_value = (uintptr_t)frames_of_version;
    snake_arm_tick(data, object, state, attack_vars, last_value);
}

/* battle_aiSnakeArmStepInitStage4(r4 = AI data, r5 = object, r6 = AI state, r7 = attack vars) -> r1 */
Next battle_aiSnakeArmStepInitStage4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    snake_arm_init_stage4(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), &R1);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_aiSnakeArmTickStep_8112A78 ── */
u32 set_attack_zero(u32 attack, BattleObject *object);
NonzeroParamSum find_nonzero_params(u32 offset, u32 min_name_id, u32 max_name_id, const BattleObject *object);
u32 object_read_flags(BattleObject *object_addr);

enum {
    SNAKE_ARM_TIMER_DISABLED = 0xFF,
    SNAKE_ARM_ACTION_PANEL_CHOICE = 0xA,
    SNAKE_ARM_ACTION_DASH = 0xB,
    SNAKE_ARM_SCAN_TRIGGERED_OFFSET = 0x74, /* offset of ExtraWord74, the "trigger fired" flag */
    SNAKE_ARM_SCAN_WORD64_OFFSET = 0x64,    /* offset of ExtraWord64 */
    SNAKE_ARM_SCAN_SUM_SEED = 0x7F,
    SNAKE_ARM_SCAN_AUX = 0x84,
    SNAKE_ARM_BLOCKING_FLAG = 0x8000, /* object flag that prevents the dash */
    SNAKE_ARM_DASH_ATTACK_BOOST = 0x64,
    SNAKE_ARM_DASH_TIMER_OR_CYCLES = 0x68
};

/* battle_aiSnakeArmTickStep_8112A78: Snake Arm AI per-frame tick.
 * Decrements the attack countdown, triggers the dash when ready,
 * and configures per-difficulty attack parameters.
 * last_value receives the last scan sum or the blocking flag; when an attack is
 * started it keeps what the attack setup leaves there, and otherwise it is unchanged. */
void snake_arm_tick(AIData *ai_data, BattleObject *obj, AIState *ai_state, AIAttackVars *attack_vars, u32 *last_value) {
    /* Always clear the "trigger fired" flag at the start of each tick */
    obj->ExtraWord74 = 0;

    /* Advance the countdown; when it expires, start the panel choice */
    if (ai_state->Timer != SNAKE_ARM_TIMER_DISABLED && --ai_state->Timer == 0) {
        attack_vars->PanelChooseCallback = A_ai_pickRandomPanelExcludingSelf + 1;
        set_attack_zero(SNAKE_ARM_ACTION_PANEL_CHOICE, obj);
        ai_state->ScriptId = 0;
        return;
    }

    /* Timer is disabled or still counting: check whether the attack should fire */
    if (obj->ExtraWord60 == 0) {
        return;
    }

    /* Disarm the trigger so it won't fire again next frame */
    obj->ExtraWord60 = 0;

    /* Reject if any scanned actor already has its "trigger fired" flag set */
    NonzeroParamSum triggered =
        find_nonzero_params(SNAKE_ARM_SCAN_TRIGGERED_OFFSET, SNAKE_ARM_SCAN_SUM_SEED, SNAKE_ARM_SCAN_AUX, obj);
    if (triggered.count != 0) {
        *last_value = triggered.sum;
        return;
    }

    /* Reject if any scanned actor has a nonzero ExtraWord64 */
    NonzeroParamSum busy =
        find_nonzero_params(SNAKE_ARM_SCAN_WORD64_OFFSET, SNAKE_ARM_SCAN_SUM_SEED, SNAKE_ARM_SCAN_AUX, obj);
    if (busy.count != 0) {
        *last_value = busy.sum;
        return;
    }

    /* Reject if the blocking object flag is set */
    if (object_read_flags(obj) & SNAKE_ARM_BLOCKING_FLAG) {
        *last_value = SNAKE_ARM_BLOCKING_FLAG;
        return;
    }

    /* All checks passed: mark triggered and load difficulty-scaled parameters */
    obj->ExtraWord74 = 1;

    u32 tier = ai_data->Version_16;
    attack_vars->AttackVariant = tier;

    attack_vars->StepTimer = byte_81129DC[tier];
    attack_vars->ChargeCycles = byte_81129E2[tier];
    attack_vars->AttackDuration = byte_81129E8[tier];
    attack_vars->Damage = byte_81129D0[tier];

    attack_vars->ExtraDamage = AI_EXTRA_DAMAGE_SMALL_BONUS;
    attack_vars->AttackBoost2 = SNAKE_ARM_DASH_ATTACK_BOOST;
    attack_vars->TimerOrCycles = SNAKE_ARM_DASH_TIMER_OR_CYCLES;

    /* Reset sub-state fields for the dash */
    obj->ExtraWord68 = 0;
    obj->ExtraWord6c = 0;
    obj->ExtraWord70 = 0;

    /* Start the Snake Arm dash */
    *last_value = tier;
    set_attack_zero(SNAKE_ARM_ACTION_DASH, obj);
}

/* battle_aiSnakeArmTickStep_8112A78(r4=ai_data, r5=obj, r6=ai_state, r7=attack_vars,
 *   r10, lr) -> r1 */
Next battle_aiSnakeArmTickStep_8112A78(void) {
    u32 ai_data = R4, saved_r5 = R5, ai_state = R6, attack_vars = R7;
    snake_arm_tick(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), &R1);
    R4 = ai_data, R6 = ai_state, R7 = attack_vars, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── ai_pickRandomPanelExcludingSelf ── */
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
u32 collect_distant_panels(u32 required_flags, u32 excluded_flags, const BattleObject *object, u8 *panel_list);
u32 get_panels_filtered_object_getPanelsFiltered(u32 required, u32 excluded, u8 *list);
PositiveRngResult step_positive_rng(void);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);

enum { OTHER_PANEL_LIST_SIZE = 0x18 };
/* A listed panel: y in the high four bits, x in the low three */
enum { OTHER_PANEL_Y_SHIFT = 4, OTHER_PANEL_X_MASK = 7 };

/* Pick a random free panel other than the object's own: near it if there is one, or else anywhere. x is 0 when there is
 * none. The own panel is reserved while the panels are listed. */
static AiPanelPosition pick_random_panel_excluding_self(BattleObject *object) {
    u8 panels[OTHER_PANEL_LIST_SIZE];
    AiPanelPosition picked = {0, 0};
    reserve_panel(object->PanelX, object->PanelY, (ObjectHeader *)object);
    PanelParamPair flags = get_alliance_dependent_panel_param_args(other_panel_filters, object);
    u32 count = collect_distant_panels(flags.param, flags.args, object, panels);
    if (count == 0) {
        count = get_panels_filtered_object_getPanelsFiltered(flags.param, flags.args, panels);
    }
    if (count != 0) {
        u32 panel = panels[step_positive_rng().value % count];
        picked = (AiPanelPosition){panel & OTHER_PANEL_X_MASK, panel >> OTHER_PANEL_Y_SHIFT};
    }
    remove_panel_reserve(object->PanelX, object->PanelY, (uintptr_t)object);
    return picked;
}

/* ai_pickRandomPanelExcludingSelf(r5 = battle object) -> r0 = x, r1 = y */
Next ai_pickRandomPanelExcludingSelf(void) {
    AiPanelPosition panel = pick_random_panel_excluding_self(G(BattleObject, R5));
    R0 = panel.x;
    R1 = panel.y;
    RETURN_TO_CALLER();
}

/* ── ai_dispatchQueuedAttackState_8112C80 ── */
/*
 * ai_dispatchQueuedAttackState_8112C80: Proposed name: ai_dispatchQueuedAttackState_8112C80. Dispatches an attack-related state byte to
 * one of four handlers, including the queued attack repeat tick and the countdown that spawns object 0x54.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08112C80-08112CA4
 * THUMB, bn6f asm32.s:10592). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8112C80_typed) */
static Next L_ai_dispatchQueuedAttackState_8112C80(void) {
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
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR;
    /* 08112C80: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08112C82: ldr r1, off_8112C90 // =off_8112C94 */
    r1 = A_off_8112C94;
    /* 08112C84: ldrb r0, [r7] */
    r0 = LD8(r7);
    /* 08112C86: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 08112C88: mov lr, pc */
    lr = 0x8112C8C;
    /* 08112C8A: bx r1 */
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
        r7 = R7;
        lr = LR;
        if (__builtin_expect(cpu.ret != (u32)0x8112C8C, 0)) {
            RET_MISMATCH(0x8112C8C);
        }
    }
    /* 08112C8C: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r2, r3,
 * r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, and LR is kept as GUEST_CALL keeps it
 */
static void sub_8112C80_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a11, u32 a12,
                              u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    R8 = a8;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_ai_dispatchQueuedAttackState_8112C80);
    LR = return_address;
}

/*
 * ai_dispatchQueuedAttackState_8112C80(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 = a9, r11 = a11, r12 = a12,
 * flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> nothing. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next ai_dispatchQueuedAttackState_8112C80(void) {
    sub_8112C80_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── aiAttack_delayThenSpawnPanelEffect_8112CA4 ── */
/*
 * aiAttack_delayThenSpawnPanelEffect_8112CA4: Proposed name: battleObject_spawnPanelEffectAfterDelay_8112CA4. Counts down a delay, then spawns
 * an effect object on a battle panel and plays a sound effect.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08112CA4-08112CF4 THUMB, bn6f asm32.s:10613). Contract: inputs r5 r7 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * r7 r10 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8112CA4_typed) */
static Next L_aiAttack_delayThenSpawnPanelEffect_8112CA4(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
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
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08112CA4:;
    /* 08112CA4: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 08112CA6: ldrb r0, [r7,#1] */
    r0 = LD8(r7 + 1);
    /* 08112CA8: cmp r0, #0 */
    if (r0 != 0) {
        goto L_08112CBC;
    }
    /* 08112CAA: bne loc_8112CBC */
    /* 08112CAC: mov r0, #1 */
    r0 = 1;
    /* 08112CAE: strb r0, [r7,#1] */
    ST8(r7 + 1, r0);
    /* 08112CB0: mov r0, #0 */
    r0 = 0;
    /* 08112CB2: str r0, [r7,#0x28] */
    ST32(r7 + 0x28, r0);
    /* 08112CB4: ldrb r0, [r7,#0xc] */
    r0 = LD8(r7 + 0xC);
    /* 08112CB6: strh r0, [r7,#0x10] */
    ST16(r7 + 0x10, r0);
    /* 08112CB8: mov r0, #1 */
    r0 = 1;
    /* 08112CBA: strb r0, [r5,#0x10] */
    ST8(r5 + 0x10, r0);
L_08112CBC:;
    /* 08112CBC: ldrh r0, [r7,#0x10] */
    r0 = LD16(r7 + 0x10);
    /* 08112CBE: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 08112CC0: strh r0, [r7,#0x10] */
    ST16(r7 + 0x10, r0);
    /* 08112CC2: bgt locret_8112CF2 */
    if (COND_GT) {
        goto L_08112CF2;
    }
    /* 08112CC4: ldrb r0, [r7,#0x16] */
    r0 = LD8(r7 + 0x16);
    /* 08112CC6: ldrb r1, [r7,#0x17] */
    r1 = LD8(r7 + 0x17);
    /* 08112CC8: bl object_getCoordinatesForPanels // (int a1, int a2) -> (int n1, int n2) */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R3, R4, R5, R7) LR = (u32)0x8112CCC | 1u;
        CALL_LEAF(object_getCoordinatesForPanels, 0x8112CCC);
        SYNC_CHECK(0x8112CCC, R3, R4, R5, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x8112CCC);
    }
    /* 08112CCC: mov r2, r1 */
    r2 = r1;
    /* 08112CCE: mov r1, r0 */
    r1 = r0;
    /* 08112CD0: mov r3, #0xc */
    r3 = 0xC;
    /* 08112CD2: lsl r3, r3, #0x10 */
    r3 = (r3 << 16);
    /* 08112CD4: mov r4, #0x58 */
    r4 = 0x58;
    /* 08112CD6: bl spawn_t1_0x0_EffectObject */
    {
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5, R7) LR = (u32)0x8112CDA | 1u;
        CALL_LEAF(spawn_t1_0x0_EffectObject, 0x8112CDA);
        SYNC_CHECK(0x8112CDA, R5, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x8112CDA);
    }
    /* 08112CDA: cmp r0, #0 */
    if (r0 == 0) {
        goto L_08112CE2;
    }
    /* 08112CDC: beq loc_8112CE2 */
    /* 08112CDE: ldrb r1, [r7,#0xd] */
    r1 = LD8(r7 + 0xD);
    /* 08112CE0: strh r1, [r0,#0x20] */
    ST16(r0 + 0x20, r1);
L_08112CE2:;
    /* 08112CE2: str r0, [r7,#0x28] */
    ST32(r7 + 0x28, r0);
    /* 08112CE4: ldrb r0, [r7,#0xd] */
    r0 = LD8(r7 + 0xD);
    /* 08112CE6: strh r0, [r7,#0x10] */
    ST16(r7 + 0x10, r0);
    /* 08112CE8: mov r0, #0xbd */
    r0 = 0xBD;
    /* 08112CEA: bl PlaySoundEffect */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2, R3, R4, R5, R7) LR = (u32)0x8112CEE | 1u;
        CALL_LEAF(PlaySoundEffect, 0x8112CEE);
        SYNC_CHECK(0x8112CEE, R2, R3, R4, R5, R7);
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x8112CEE);
    }
    /* 08112CEE: mov r0, #4 */
    r0 = 4;
    nz = r0;
    /* 08112CF0: strh r0, [r7] */
    ST16(r7, r0);
L_08112CF2:;
    /* 08112CF2: pop {r4,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8112CA4_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_delayThenSpawnPanelEffect_8112CA4);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_delayThenSpawnPanelEffect_8112CA4(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r10
 * lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next aiAttack_delayThenSpawnPanelEffect_8112CA4(void) {
    R0 = sub_8112CA4_typed(R5, R7);
    return DONE;
}

/* ── battle_spawnObject54OnCountdownEnd ── */
/*
 * battle_spawnObject54OnCountdownEnd: Counts down a timer on a battle object; when it reaches zero, spawns
 * tethered object 0x54, programs its lifetime from the owner's byte field, and switches the owner to state 8.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08112CF4-08112D2A THUMB, bn6f asm32.s:10661). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_spawnObject54OnCountdownEnd_typed) */
static Next L_battle_spawnObject54OnCountdownEnd(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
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
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08112CF4:;
    /* 08112CF4: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 08112CF6: ldrh r0, [r7,#0x10] */
    r0 = LD16(r7 + 0x10);
    /* 08112CF8: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 08112CFA: strh r0, [r7,#0x10] */
    ST16(r7 + 0x10, r0);
    /* 08112CFC: bgt locret_8112D28 */
    if (COND_GT) {
        goto L_08112D28;
    }
    /* 08112CFE: mov r0, #2 */
    r0 = 2;
    /* 08112D00: strb r0, [r5,#0x10] */
    ST8(r5 + 0x10, r0);
    /* 08112D02: mov r0, #0 */
    r0 = 0;
    /* 08112D04: mov r1, #0 */
    r1 = 0;
    /* 08112D06: mov r2, #0 */
    r2 = 0;
    /* 08112D08: mov r3, #0 */
    r3 = 0;
    /* 08112D0A: ldr r4, dword_8113070 // =0x2810 */
    r4 = 0x2810;
    /* 08112D0C: bl battle_spawnOwnedObject54 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        SYNC_SNAP(R5, R7) LR = (u32)0x8112D10 | 1u;
        CALL_LEAF(battle_spawnOwnedObject54, 0x8112D10);
        SYNC_CHECK(0x8112D10, R5, R7);
        r0 = R0;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x8112D10);
    }
    /* 08112D10: str r0, [r7,#0x30] */
    ST32(r7 + 0x30, r0);
    /* 08112D12: bl battle_SetObjectExtraFlag14_80C4086 */
    {
        SYNC_SNAP(R0, R2, R3, R4, R5, R7) LR = (u32)0x8112D16 | 1u;
        CALL_LEAF(battle_SetObjectExtraFlag14_80C4086, 0x8112D16);
        SYNC_CHECK(0x8112D16, R0, R2, R3, R4, R5, R7);
        lr = LR;
        RET_ASSERT(0x8112D16);
    }
    /* 08112D16: ldrb r1, [r7,#0xe] */
    r1 = LD8(r7 + 0xE);
    /* 08112D18: mov r2, #0xa */
    r2 = 0xA;
    /* 08112D1A: mul r1, r2 */
    r1 = r1 * r2;
    /* 08112D1C: strh r1, [r0,#0x20] */
    ST16(r0 + 0x20, r1);
    /* 08112D1E: mov r0, #0x1e */
    r0 = 0x1E;
    /* 08112D20: bl object_setCounterTime */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x8112D24 | 1u;
        CALL_LEAF(object_setCounterTime, 0x8112D24);
        SYNC_CHECK(0x8112D24, R4, R5, R7);
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x8112D24);
    }
    /* 08112D24: mov r0, #8 */
    r0 = 8;
    nz = r0;
    /* 08112D26: strh r0, [r7] */
    ST16(r7, r0);
L_08112D28:;
    /* 08112D28: pop {r4,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_spawnObject54OnCountdownEnd_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_battle_spawnObject54OnCountdownEnd);
    LR = return_address;
    return R0;
}

/*
 * battle_spawnObject54OnCountdownEnd(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1
 * r2 r3 r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_spawnObject54OnCountdownEnd(void) {
    R0 = battle_spawnObject54OnCountdownEnd_typed(R5, R7);
    return DONE;
}

/* ── ai_repeatQueuedAttackState ── */
/*
 * ai_repeatQueuedAttackState: AI state tick that deals the queued attack's damage, waits 10 frames per hit, and
 * repeats until the hit count at +0xE runs out, then switches the object to state 0xC.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08112D2A-08112D60 THUMB, bn6f asm32.s:10694). Contract: inputs r5 r7 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_repeatQueuedAttackState_typed) */
static Next L_ai_repeatQueuedAttackState(void) {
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
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08112D2A:;
    /* 08112D2A: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08112D2C: ldrb r0, [r7,#1] */
    r0 = LD8(r7 + 1);
    /* 08112D2E: cmp r0, #0 */
    if (r0 != 0) {
        goto L_08112D3E;
    }
    /* 08112D30: bne loc_8112D3E */
    /* 08112D32: mov r0, #1 */
    r0 = 1;
    /* 08112D34: strb r0, [r7,#1] */
    ST8(r7 + 1, r0);
    /* 08112D36: bl ai_DealQueuedAttackDamage_8112F34 */
    {
        SYNC_SNAP(R7) LR = (u32)0x8112D3A | 1u;
        CALL_LEAF(ai_DealQueuedAttackDamage_8112F34, 0x8112D3A);
        SYNC_CHECK(0x8112D3A, R7);
        lr = LR;
        RET_ASSERT(0x8112D3A);
    }
    /* 08112D3A: mov r0, #0xa */
    r0 = 0xA;
    /* 08112D3C: strh r0, [r7,#0x10] */
    ST16(r7 + 0x10, r0);
L_08112D3E:;
    /* 08112D3E: ldrh r0, [r7,#0x10] */
    r0 = LD16(r7 + 0x10);
    /* 08112D40: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 08112D42: strh r0, [r7,#0x10] */
    ST16(r7 + 0x10, r0);
    /* 08112D44: bgt locret_8112D5E */
    if (COND_GT) {
        goto L_08112D5E;
    }
    /* 08112D46: ldrb r0, [r7,#0xe] */
    r0 = LD8(r7 + 0xE);
    /* 08112D48: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 08112D4A: strb r0, [r7,#0xe] */
    ST8(r7 + 0xE, r0);
    /* 08112D4C: beq loc_8112D54 */
    if (COND_EQ) {
        goto L_08112D54;
    }
    /* 08112D4E: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 08112D50: strb r0, [r7,#1] */
    ST8(r7 + 1, r0);
    /* 08112D52: b locret_8112D5E */
    goto L_08112D5E;
L_08112D54:;
    /* 08112D54: ldr r0, [r7,#0x30] */
    r0 = LD32(r7 + 0x30);
    /* 08112D56: bl battle_ResetObjectTimerTo8_80C4072 */
    {
        R0 = r0;
        SYNC_SNAP(R7) LR = (u32)0x8112D5A | 1u;
        CALL_LEAF(battle_ResetObjectTimerTo8_80C4072, 0x8112D5A);
        SYNC_CHECK(0x8112D5A, R7);
        lr = LR;
        RET_ASSERT(0x8112D5A);
    }
    /* 08112D5A: mov r0, #0xc */
    r0 = 0xC;
    nz = r0;
    /* 08112D5C: strh r0, [r7] */
    ST16(r7, r0);
L_08112D5E:;
    /* 08112D5E: pop {pc} */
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
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_repeatQueuedAttackState_typed(u32 a5, u32 battle_object_pointer) {
    R5 = a5;
    R7 = battle_object_pointer;
    u32 return_address = LR;
    run(L_ai_repeatQueuedAttackState);
    LR = return_address;
    return R0;
}

/*
 * ai_repeatQueuedAttackState(r5 = a5, r7 = battle_object_pointer) -> r0. The other results its contract lists
 * (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body
 * has set cpu.ret, so the adapter returns DONE.
 */
Next ai_repeatQueuedAttackState(void) {
    R0 = ai_repeatQueuedAttackState_typed(R5, R7);
    return DONE;
}

/* ── aiAttack_playAnim3ThenExit_8112D60 ── */
/*
 * aiAttack_playAnim3ThenExit_8112D60: Proposed name: battleObject_waitAnimEndThenExitAttack_8112D60. Waits until the current animation
 * reaches its end marker, then ends the object's attack state.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (08112D60-08112D84 THUMB, bn6f asm32.s:10728). Contract: inputs r5 r6 r7 lr; outputs nz c v r0 r1 r2 r3 r4 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8112D60_typed) */
static Next L_aiAttack_playAnim3ThenExit_8112D60(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_08112D60:;
    /* 08112D60: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 08112D62: ldrb r0, [r7,#1] */
    r0 = LD8(r7 + 1);
    /* 08112D64: cmp r0, #0 */
    if (r0 != 0) {
        goto L_08112D70;
    }
    /* 08112D66: bne loc_8112D70 */
    /* 08112D68: mov r0, #1 */
    r0 = 1;
    /* 08112D6A: strb r0, [r7,#1] */
    ST8(r7 + 1, r0);
    /* 08112D6C: mov r0, #3 */
    r0 = 3;
    /* 08112D6E: strb r0, [r5,#0x10] */
    ST8(r5 + 0x10, r0);
L_08112D70:;
    /* 08112D70: bl sprite_getFrameParameters */
    {
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x8112D74 | 1u;
        CALL_LEAF(sprite_getFrameParameters, 0x8112D74);
        SYNC_CHECK(0x8112D74, R4, R5, R7);
        r0 = R0;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x8112D74);
    }
    /* 08112D74: mov r1, #0x80 */
    r1 = 0x80;
    /* 08112D76: tst r0, r1 */
    nz = r0 & r1;
    /* 08112D78: beq locret_8112D82 */
    if (COND_EQ) {
        goto L_08112D82;
    }
    /* 08112D7A: mov r0, #0 */
    r0 = 0;
    /* 08112D7C: strb r0, [r5,#0x10] */
    ST8(r5 + 0x10, r0);
    /* 08112D7E: bl object_exitAttackState */
    {
        R0 = r0;
        R1 = r1;
        cpu.nz = nz;
        SYNC_SNAP(R4, R5) LR = (u32)0x8112D82 | 1u;
        CALL_DIRECT(object_exitAttackState);
        SYNC_CHECK(0x8112D82, R4, R5);
        r0 = R0;
        r1 = R1;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x8112D82, 0)) {
            R4 = r4;
            RET_MISMATCH(0x8112D82);
        }
    }
L_08112D82:;
    /* 08112D82: pop {r4,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r5,
 * r6, r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_8112D60_typed(u32 a5, u32 a6, u32 a7) {
    R5 = a5;
    R6 = a6;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_playAnim3ThenExit_8112D60);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_playAnim3ThenExit_8112D60(r5 = a5, r6 = a6, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r6 r7
 * lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next aiAttack_playAnim3ThenExit_8112D60(void) {
    R0 = sub_8112D60_typed(R5, R6, R7);
    return DONE;
}

/* ── object_blinkPanelHighlight ── */
/*
 * object_blinkPanelHighlight: Blinking panel highlight: increments a halfword counter at object+0x12 and, when
 * bit 2 is clear, calls object_highlightPanel with the panel coordinates stored at object+0x16 (x) and
 * object+0x17 (y).
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08112D84-08112D9C
 * THUMB, bn6f asm32.s:10754). Contract: inputs r7 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_blinkPanelHighlight_typed) */
static Next L_object_blinkPanelHighlight(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR;
    /* 08112D84: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 08112D86: ldrh r0, [r7,#0x12] */
    r0 = LD16(r7 + 0x12);
    /* 08112D88: add r0, #1 */
    r0 = r0 + 1;
    /* 08112D8A: strh r0, [r7,#0x12] */
    ST16(r7 + 0x12, r0);
    /* 08112D8C: mov r1, #4 */
    r1 = 4;
    /* 08112D8E: tst r0, r1 */
    if ((r0 & r1) != 0) {
        goto L_08112D9A;
    }
    /* 08112D90: bne locret_8112D9A */
    /* 08112D92: ldrb r0, [r7,#0x16] */
    r0 = LD8(r7 + 0x16);
    /* 08112D94: ldrb r1, [r7,#0x17] */
    r1 = LD8(r7 + 0x17);
    /* 08112D96: bl object_highlightPanel */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R7) LR = (u32)0x8112D9A | 1u;
        CALL_LEAF(object_highlightPanel, 0x8112D9A);
        SYNC_CHECK(0x8112D9A, R7);
        lr = LR;
        RET_ASSERT(0x8112D9A);
    }
L_08112D9A:;
    /* 08112D9A: pop {pc} */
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
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r7, and
 * LR is kept as GUEST_CALL keeps it
 */
static void object_blinkPanelHighlight_typed(u32 object_pointer) {
    R7 = object_pointer;
    u32 return_address = LR;
    run(L_object_blinkPanelHighlight);
    LR = return_address;
}

/*
 * object_blinkPanelHighlight(r7 = object_pointer) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next object_blinkPanelHighlight(void) {
    object_blinkPanelHighlight_typed(R7);
    return DONE;
}
