/*
 * battle/ai/attack_steps_buster.c
 * Attack steps for a panel move and for the buster shot.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── aiAttack_stepStateMachine_80EB04C ── */
MoveStepOutcome ai_attack_step_move_toward_target(BattleObject *object, u32 ai_state_address, AIAttackVars *vars,
                                                  u32 data_word);
void battle_aiAttack_applyPanelMove(BattleObject *battle_object, AIAttackVars *attack_vars, u32 *ai_value,
                                    u32 *lookup_value);
TimerTickResult ai_attack_timer_tick_end(BattleObject *object, AIAttackVars *attackVars, u32 testMaskOrNameId,
                                         u32 aiDataAddress);
AttackStepResultLeft_aiAttack_stepStateMachine_80EB04C ai_attack_step_run_decrement(
    AIData *ai_data, BattleObject *battle_object, BattleObject *object_address, AIAttackVars *attack_vars,
    u32 entry_mask, u32 rng_shifted, u32 sign_or_ai_data);
ArrivalStepResult_80EB1F8 advance_attack_step(BattleObject *object, AIAttackVars *attack_vars, u32 mask_or_name_id,
                                              u32 ai_data_address);
DirectionInput check_direction_buttons(BattleObject *object, u32 previous_key_mask, u32 object_address);

/* AttackStep values (byte offsets into the handler table) */
enum { LUNGE_MOVE = 0, LUNGE_APPLY_MOVE = 4, LUNGE_TIMER_END = 8, LUNGE_DECREMENT = 0xC, LUNGE_ARRIVE = 0x10 };

/* Runs the current step of an attack that moves. Returns what the step leaves, and changes
 * left_word as it does; the callers hand both on. */
static u32 run_attack_step(BattleObject *object, AIAttackVars *vars, AIData *ai_data, u32 ai_state, u32 *left_word) {
    u32 left_value = off_80EB074[vars->AttackStep / sizeof(*off_80EB074)];

    switch (vars->AttackStep) {
    case LUNGE_MOVE: {
        MoveStepOutcome move = ai_attack_step_move_toward_target(object, ai_state, vars, *left_word);
        *left_word = move.data_word;
        return move.mask_word;
    }
    case LUNGE_APPLY_MOVE:
        battle_aiAttack_applyPanelMove(object, vars, &left_value, left_word);
        return left_value;
    case LUNGE_TIMER_END: {
        TimerTickResult tick = ai_attack_timer_tick_end(object, vars, left_value, *left_word);
        *left_word = tick.aiDataAddress;
        return tick.testMaskOrNameId;
    }
    case LUNGE_DECREMENT: {
        AttackStepResultLeft_aiAttack_stepStateMachine_80EB04C step =
            ai_attack_step_run_decrement(ai_data, object, object, vars, left_value, 0, *left_word);
        *left_word = (step.sign_or_ai_data & step.exit.keep_mask) | step.exit.ai_data;
        return step.exit.ai_or_collision_data;
    }
    case LUNGE_ARRIVE: {
        ArrivalStepResult_80EB1F8 arrival = advance_attack_step(object, vars, left_value, *left_word);
        *left_word = arrival.ai_data_address;
        return arrival.mask_or_name_id;
    }
    default: /* past the handler table */
        return left_value;
    }
}

/* One frame of the attack: run its current step, then note (in the word at ScratchVar) that the player holds
 * another direction than the one stored in AttackBoost2. */
AttackStepResult_aiAttack_stepStateMachine_80EB04C step_attack_state_machine(BattleObject *object, AIAttackVars *vars,
                                                                             AIData *ai_data, u32 ai_state,
                                                                             u32 left_word) {
    u32 left_value = run_attack_step(object, vars, ai_data, ai_state, &left_word);
    u32 *direction_changed = (u32 *)&vars->ScratchVar;
    AttackStepResult_aiAttack_stepStateMachine_80EB04C result = {*direction_changed, left_value, *direction_changed,
                                                                 left_word};

    if (*direction_changed == 0) {
        u32 direction = check_direction_buttons(object, 0, (uintptr_t)object).direction;
        bool changed = direction != vars->AttackBoost2;
        result.status = changed ? true : direction;
        result.detail = vars->AttackBoost2;
        result.flag_value = changed;
        if (changed) {
            *direction_changed = true;
        }
    }
    return result;
}

/* aiAttack_stepStateMachine_80EB04C(r4 = AI data, r5 = battle object, r6 = AI state, r7 = AI attack vars) -> r0, r1, r3,
 * flags */
Next aiAttack_stepStateMachine_80EB04C(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    AttackStepResult_aiAttack_stepStateMachine_80EB04C result =
        step_attack_state_machine(G(BattleObject, R5), G(AIAttackVars, R7), G(AIData, R4), R6, R3);
    R4 = saved_r4, R6 = saved_r6;
    R0 = result.status, R1 = result.detail, R3 = result.left_word;
    SET_FLAGS_NZ(result.flag_value);
    RETURN_TO_CALLER();
}

/* ── battleObject_aiAttackStepMoveTowardTarget_80EB088 ── */
PanelStepResult_battleObject_tryGetNextPanelInFacingDirection_800F964 try_get_next_panel_in_facing_direction(
    u32 facing, BattleObject *object, BattleObject *object_addr, u32 caller_saved_a, AIAttackVars *caller_saved_b);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
bool object_can_move(BattleObject *object);
PanelSearchResult_sub_800F998 find_reachable_panel(u32 x, u32 y, u32 pattern_index, BattleObject *object);
PanelSearchResult_battle_findPanelInAllianceDir find_panel_in_alliance_dir(u32 direction, BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
u32 calc8DirBitmaskTowardsPoint(s32 fromX, s32 fromY, s32 toX, s32 toY);
AIDataFlagsResult set_ai_data_flag_bits(u32 flag_bits, BattleObject *battle_object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
TableAddResult add_saturated_table_byte(u32 row, u32 column, u32 addend);
MysteryCheckResult check_mystery_data(BattleObject *battle_object, AIAttackVars *attack_vars, u32 entry_mask,
                                      u32 *ai_data_address);
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);

enum {
    /* AI difficulty tiers: how the step target is chosen */
    TARGET_FACING_STEP = 0,
    TARGET_TOWARD_ENEMY = 1,
    TARGET_STORED_PANEL = 2,
    TARGET_ALLIANCE_DIRECTION = 3,

    MOVE_BLOCKING_FLAG_SHIFT = 22,
    ALLIANCE_TABLE_MOVE_COLUMN = 4,
    MOVE_STEP_ANIMATION = 4
};

/* Panel chosen as the step target. x == 0 means no usable target. */
typedef struct {
    u32 x;
    u32 y;
    u32 data_word; /* search leftover handed on to the caller */
} MoveTarget;

/* Pick the step target by AI difficulty tier:
 *   0: next panel in the facing direction
 *   1: panel toward the target
 *   2: the stored target panel
 *   3: panel in the alliance direction
 * Any other tier yields no target. */
static MoveTarget choose_move_target(BattleObject *object, u32 ai_state_address, AIAttackVars *vars, u32 data_word) {
    MoveTarget choice;
    u32 boost = vars->AttackBoost2;
    u32 tier = vars->AttackVariant;

    choice.x = 0;
    choice.y = 0;
    choice.data_word = data_word;

    switch (tier) {
    case TARGET_FACING_STEP: {
        PanelStepResult_battleObject_tryGetNextPanelInFacingDirection_800F964 next =
            try_get_next_panel_in_facing_direction(boost, object, object, ai_state_address, vars);
        choice.x = next.panel_x;
        choice.y = next.y_or_blocked_word;
        break;
    }
    case TARGET_TOWARD_ENEMY: {
        PanelSearchResult_sub_800F998 toward = find_reachable_panel(object->PanelX, object->PanelY, boost, object);
        choice.x = toward.panel_x;
        choice.y = toward.panel_y_or_skip_flag;
        choice.data_word = toward.table_or_check_value;
        break;
    }
    case TARGET_STORED_PANEL:
        choice.x = vars->TargetPanelX;
        choice.y = vars->TargetPanelY;
        break;
    case TARGET_ALLIANCE_DIRECTION: {
        PanelSearchResult_battle_findPanelInAllianceDir alliance = find_panel_in_alliance_dir(boost, object);
        choice.x = alliance.column;
        choice.y = alliance.row;
        choice.data_word = alliance.forbiddenFlags;
        break;
    }
    default:
        /* no target for other tiers */
        break;
    }
    return choice;
}

/* Failure path: the step ends the attack through one of the two exit routines,
 * chosen by the mystery check. */
static MoveStepOutcome finish_failed_step(BattleObject *object, AIAttackVars *vars, u32 data_word) {
    MoveStepOutcome left;
    ExitAttackResult exit_result;
    /* No incoming mask: whenever the check's mask is handed back below, the check has set its own. */
    MysteryCheckResult check = check_mystery_data(object, vars, 0, &data_word);

    if (check.verdict) {
        exit_result = exit_attack_state_object_exitAttackState(object);
        left.mask_word = exit_result.ai_or_collision_data;
    } else {
        exit_result = exit_attack_state_object_exitAttackState_801171C(object);
        left.mask_word = exit_result.goes_on ? check.test_mask : exit_result.ai_or_collision_data;
    }
    left.data_word = (data_word & exit_result.keep_mask) | exit_result.ai_data;
    return left;
}

/* Step the object toward its AI target panel, or end the attack if it cannot. */
MoveStepOutcome ai_attack_step_move_toward_target(BattleObject *object, u32 ai_state_address, AIAttackVars *vars,
                                                  u32 data_word) {
    MoveTarget target;
    MoveStepOutcome left;
    MysteryCheckResult check;
    TableAddResult move_count;
    u32 direction;

    clear_object_flags(1u << MOVE_BLOCKING_FLAG_SHIFT, object);

    if (!object_can_move(object)) {
        return finish_failed_step(object, vars, data_word);
    }

    vars->ScratchVar = 0;
    vars->Unk_32 = 0;

    target = choose_move_target(object, ai_state_address, vars, data_word);
    if (target.x == 0) {
        return finish_failed_step(object, vars, target.data_word);
    }

    /* Store the target as both the attack's target and the object's future panel. */
    vars->TargetPanelX = target.x;
    object->FuturePanelX = target.x;
    vars->TargetPanelY = target.y;
    object->FuturePanelY = target.y;
    reserve_panel(target.x, target.y, (ObjectHeader *)object);

    /* Work out the direction from the current panel to the target. */
    direction = calc8DirBitmaskTowardsPoint(vars->TargetPanelX, vars->TargetPanelY, object->PanelX, object->PanelY);
    set_ai_data_flag_bits(direction, object);

    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
    move_count = add_saturated_table_byte(object->Alliance, ALLIANCE_TABLE_MOVE_COLUMN, 1);

    left.data_word = move_count.row_base;
    /* The table column is still the check's incoming mask. */
    check = check_mystery_data(object, vars, ALLIANCE_TABLE_MOVE_COLUMN, &left.data_word);
    left.mask_word = check.test_mask;
    if (check.verdict) {
        left.mask_word = set_object_animation_object_setAnimation(object, MOVE_STEP_ANIMATION).nameId;
    }

    vars->StepTimer = AI_ATTACK_STEP_TIMER_BRIEF_PAUSE;
    /* The original stores a halfword at AttackStep: AttackStep = 4, StepInitialized = 0. */
    vars->AttackStep = AI_ATTACK_STEP_START;
    vars->StepInitialized = 0;
    return left;
}

Next battleObject_aiAttackStepMoveTowardTarget_80EB088(void) {
    u32 object = R5;
    MoveStepOutcome left = ai_attack_step_move_toward_target(G(BattleObject, R5), R6, G(AIAttackVars, R7), R3);
    R1 = left.mask_word;
    R3 = left.data_word;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttack_applyPanelMove_80EB128 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_aiAttack_applyPanelMove_80EB128(
    BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

u32 get_battle_panel_column_pattern(void);
/* generated wrapper: GetBattlePanelColumnPattern calls its typed function get_battle_panel_column_pattern directly (C values, no guest registers) */
static inline u32 call_GetBattlePanelColumnPattern(void) {
    return get_battle_panel_column_pattern();
}

void turn_to_target_with_flip_and_arm_value(BattleObject *targetObj, BattleObject *obj, u32 *sameColumnDelta,
                                            u32 *sameColumn, u32 *flip_and_arm_value);
/* generated wrapper: battleObject_faceTargetObject_800F2FC calls its typed function face_target directly (C values, no guest registers) */
static inline void call_sub_800F2FC(BattleObject *targetObj, BattleObject *obj_addr, u32 *flip_and_arm_value) {
    u32 columnDelta = 0;
    u32 column = 0;
    turn_to_target_with_flip_and_arm_value(targetObj, obj_addr, &columnDelta, &column, flip_and_arm_value);
}

ClearAIFlagResult clear_ai_data_flags_ClearAIDataUnk0x48Flag(u32 clear_mask, BattleObject *battle_object);
void try_change_navi_panel(u32 x, u32 y, BattleObject *battleObject);
RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
MysteryCheckResult check_mystery_data(BattleObject *battle_object, AIAttackVars *attack_vars, u32 entry_mask,
                                      u32 *ai_data_address);
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);

enum {
    AI_FLAG_CLEAR_MASK_battle_aiAttack_applyPanelMove_80EB128 =
        0xF, /* AI flag bits cleared on every tick of this step */

    /* panel column patterns that make the attack turn toward its target */
    COLUMN_PATTERN_REACTION_A = 0x31,
    COLUMN_PATTERN_REACTION_B = 0x23,
    COLUMN_PATTERN_REACTION_C = 0x33,

    ANIM_PANEL_MOVE_FOLLOWUP = 3 /* animation set after the panel move */
};

/* Count down the AI attack step. When the step ends, move the battle object to its
 * future panel, refresh its collision and position, and set the next animation
 * and attack step.
 * ai_value gets the AI flags, replaced after a move by the mystery-data test mask
 * or the animation's name ID. lookup_value gets the AI data address, replaced after
 * a move by what the collision update, target turn and mystery-data check produce. */
void battle_aiAttack_applyPanelMove(BattleObject *battle_object, AIAttackVars *attack_vars, u32 *ai_value,
                                    u32 *lookup_value) {
    ClearAIFlagResult cleared;
    CollisionPanelsResult collision;
    MysteryCheckResult mystery;
    u8 panel_x, panel_y, future_x, future_y;
    u32 column_pattern;
    u32 check_address;

    cleared = clear_ai_data_flags_ClearAIDataUnk0x48Flag(AI_FLAG_CLEAR_MASK_battle_aiAttack_applyPanelMove_80EB128,
                                                         battle_object);

    if (--attack_vars->StepTimer != 0) {
        *ai_value = cleared.flags;
        *lookup_value = (uintptr_t)cleared.ai_data;
        return;
    }

    /* Step finished: leave the current panel and land on the future one. */
    panel_x = battle_object->PanelX;
    panel_y = battle_object->PanelY;
    try_change_navi_panel(panel_x, panel_y, battle_object);

    future_x = battle_object->FuturePanelX;
    battle_object->PanelX = future_x;
    future_y = battle_object->FuturePanelY;
    battle_object->PanelY = future_y;

    release_panel_reservation(future_x, future_y, (uintptr_t)battle_object);
    call_object_setCoordinatesFromPanels_battle_aiAttack_applyPanelMove_80EB128(battle_object);
    collision = update_collision_panels_object_updateCollisionPanels(battle_object);
    check_address = collision.old_y;

    /* If a target object is set and the column pattern qualifies, turn toward
     * the target. The target pointer is read again after the column query. */
    if (attack_vars->TargetObjectPtr != NULL) {
        column_pattern = call_GetBattlePanelColumnPattern();
        if (column_pattern == COLUMN_PATTERN_REACTION_A || column_pattern == COLUMN_PATTERN_REACTION_B ||
            column_pattern == COLUMN_PATTERN_REACTION_C) {
            call_sub_800F2FC(attack_vars->TargetObjectPtr, battle_object, &check_address);
        }
    }

    mystery = check_mystery_data(battle_object, attack_vars, collision.delta_y, &check_address);
    *ai_value = mystery.test_mask;
    if (mystery.verdict != 0) {
        *ai_value = set_object_animation_object_setAnimation(battle_object, ANIM_PANEL_MOVE_FOLLOWUP).nameId;
    }
    *lookup_value = check_address;

    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_SETTLE_DELAY;
    /* The next-step value is one halfword: the low byte goes to AttackStep and
     * the high byte to StepInitialized. */
    attack_vars->AttackStep = AI_ATTACK_STEP_NEXT_STEP;
    attack_vars->StepInitialized = AI_ATTACK_STEP_NEXT_STEP >> 8;
}

Next battle_aiAttack_applyPanelMove_80EB128(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, attack_vars = R7;
    battle_aiAttack_applyPanelMove(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3);
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    R7 = attack_vars;
    RETURN_TO_CALLER();
}

/* ── aiAttack_TimerTickEnd_80EB194 ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
MysteryCheckResult check_mystery_data(BattleObject *battle_object, AIAttackVars *attack_vars, u32 entry_mask,
                                      u32 *ai_data_address);
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);

/* aiAttack_TimerTickEnd_80EB194 (0x080EB194): counts the attack step timer down.
 * While the timer is still running, nothing else happens. When it expires, one
 * object flag is cleared and the moving flag is set, the timer reloads from the
 * attack duration, the object plays its animation 0 if the mystery-data check
 * passes, and the attack state is set to the intro step.
 *
 * Carry and overflow: a running timer leaves those of subtracting 1 from the old
 * timer. An expired timer leaves both clear, as the mystery-data check does. */

/* Object flag that is cleared when the attack step timer expires. */
#define ATTACK_END_CLEARED_FLAG 0x40u

TimerTickResult ai_attack_timer_tick_end(BattleObject *object, AIAttackVars *attackVars, u32 testMaskOrNameId,
                                         u32 aiDataAddress) {
    TimerTickResult result = {testMaskOrNameId, aiDataAddress, false, false};
    u32 oldTimer = attackVars->StepTimer;
    attackVars->StepTimer = oldTimer - 1;

    if (oldTimer != 1) {
        /* Still running. A halfword minus 1 can borrow but never overflows. */
        result.carry = oldTimer != 0;
        return result;
    }

    /* Expired: set the moving flag and reload the timer. */
    clear_object_flags(ATTACK_END_CLEARED_FLAG, object);
    SetFlagResult moving = object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, object);
    attackVars->StepTimer = attackVars->AttackDuration;

    MysteryCheckResult check =
        check_mystery_data(object, attackVars, (uintptr_t)moving.collisionData, &result.aiDataAddress);
    result.testMaskOrNameId = check.test_mask;

    if (check.verdict != 0) {
        SetAnimationResult animation = set_object_animation_object_setAnimation(object, 0);
        result.testMaskOrNameId = animation.nameId;
    }

    /* One 16-bit store: the step goes in the first byte and clears the byte after it. */
    *(u16 *)&attackVars->AttackStep = AI_ATTACK_STEP_INTRO;
    return result;
}

/* aiAttack_TimerTickEnd_80EB194: r5 = object, r7 = attack vars (AI attack state) */
Next aiAttack_TimerTickEnd_80EB194(void) {
    TimerTickResult result = ai_attack_timer_tick_end(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    R1 = result.testMaskOrNameId;
    R3 = result.aiDataAddress;
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepRunDecrement_80EB1C4 ── */
NaviStatRoll navi_stat_chance_roll(BattleObject *battle_object, u32 rng_shifted, u32 rng_sign_bit);
MysteryCheckResult check_mystery_data(BattleObject *battle_object, AIAttackVars *attack_vars, u32 entry_mask,
                                      u32 *ai_data_address);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);
ExitAttackResult exit_attack_state_object_exitAttackState_801171C(BattleObject *object);

#define WORD_ALL_ONES 0xFFFFFFFF /* a word with every bit set */

enum {
    ATTACK_VARIANT_WITHOUT_BOOST_ROLL = 1, /* this variant never gets the attack boost */
};

/* Counts down the attack step timer. While it is still running, only the timer changes.
 * When it expires, the attack boost (or 0) is queued in the AI data, then the attack
 * state is exited through the routine that the mystery data check selects. */
AttackStepResultLeft_aiAttack_stepStateMachine_80EB04C ai_attack_step_run_decrement(
    AIData *ai_data, BattleObject *battle_object, BattleObject *object_address, AIAttackVars *attack_vars,
    u32 entry_mask, u32 rng_shifted, u32 sign_or_ai_data) {
    s32 timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;
    if (timer > 0) {
        /* Still counting down: carry set by the decrement, all other values kept. */
        return (AttackStepResultLeft_aiAttack_stepStateMachine_80EB04C){{entry_mask, 1, WORD_ALL_ONES, 0, 0},
                                                                        sign_or_ai_data};
    }

    u8 boost = 0;
    if (attack_vars->AttackVariant != ATTACK_VARIANT_WITHOUT_BOOST_ROLL) {
        NaviStatRoll roll = navi_stat_chance_roll(battle_object, rng_shifted, sign_or_ai_data);
        rng_shifted = roll.rng_shifted;
        sign_or_ai_data = roll.rng_sign_bit;
        if (roll.success != 0) {
            boost = attack_vars->AttackBoost2;
        }
    }
    ai_data->QueuedAttackBoost = boost;

    MysteryCheckResult mystery = check_mystery_data(object_address, attack_vars, entry_mask, &sign_or_ai_data);

    ExitAttackResult exit_result;
    if (mystery.verdict != 0) {
        exit_result = exit_attack_state_object_exitAttackState(battle_object);
    } else {
        exit_result = exit_attack_state_object_exitAttackState_801171C(battle_object);
    }

    return (AttackStepResultLeft_aiAttack_stepStateMachine_80EB04C){exit_result, sign_or_ai_data};
}

Next ai_attackStepRunDecrement_80EB1C4(void) {
    AttackStepResultLeft_aiAttack_stepStateMachine_80EB04C step = ai_attack_step_run_decrement(
        G(AIData, R4), G(BattleObject, R5), G(BattleObject, R5), G(AIAttackVars, R7), R1, R2, R3);
    R1 = step.exit.ai_or_collision_data;
    R3 = (step.sign_or_ai_data & step.exit.keep_mask) | step.exit.ai_data;
    RETURN_TO_CALLER();
}

/* ── aiAttack_arriveAtFuturePanelOnTimer_80EB1F8 ── */
void set_coordinates_from_panels(BattleObject *battleObject);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
MysteryCheckResult check_mystery_data(BattleObject *battle_object, AIAttackVars *attack_vars, u32 entry_mask,
                                      u32 *ai_data_address);
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);

enum {
    ARRIVAL_COLLISION_REGION = 1,
    ARRIVAL_ANIMATION = 3 /* animation started on arrival when the mystery-data check says yes */
};

/* The last three arguments are handed back unchanged while the step is still waiting. */
ArrivalStepResult_80EB1F8 advance_attack_step(BattleObject *object, AIAttackVars *attack_vars, u32 mask_or_name_id,
                                              u32 ai_data_address) {
    u16 timer = attack_vars->StepTimer;
    attack_vars->StepTimer = timer - 1;

    if (timer > 1) {
        return (ArrivalStepResult_80EB1F8){mask_or_name_id, ai_data_address, true, false};
    }

    /* Move the object onto its reserved panel. */
    set_collision_region_object_setCollisionRegion(object, ARRIVAL_COLLISION_REGION);
    u8 future_x = object->FuturePanelX;
    object->PanelX = future_x;
    u8 future_y = object->FuturePanelY;
    object->PanelY = future_y;
    remove_panel_reserve(future_x, future_y, (uintptr_t)object);
    set_coordinates_from_panels(object);
    CollisionPanelsResult panels = update_collision_panels_object_updateCollisionPanels(object);

    u32 data_address = panels.old_y;
    MysteryCheckResult mystery = check_mystery_data(object, attack_vars, panels.delta_y, &data_address);
    u32 mask_or_name = mystery.test_mask;
    if (mystery.verdict != 0) {
        mask_or_name = set_object_animation_object_setAnimation(object, ARRIVAL_ANIMATION).nameId;
    }

    /* Set the timer and the attack step; the step is stored as a halfword. */
    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_SETTLE_DELAY;
    *(u16 *)&attack_vars->AttackStep = AI_ATTACK_STEP_NEXT_STEP;

    /* The mystery-data check leaves carry and overflow clear. */
    return (ArrivalStepResult_80EB1F8){mask_or_name, data_address, false, false};
}

Next aiAttack_arriveAtFuturePanelOnTimer_80EB1F8(void) {
    ArrivalStepResult_80EB1F8 res = advance_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    R1 = res.mask_or_name_id;
    R3 = res.ai_data_address;
    cpu.c = res.carry;
    cpu.v = res.overflow;
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchDashAndDelayStep_80EB234 ── */
/*
 * aiAttack_dispatchDashAndDelayStep_80EB234: Proposed name: aiAttack_dispatchDashAndDelayStep_80EB234.
 * Jump-table dispatcher that runs the current step of a Navi dash attack: a setup step (aiAttack_setupDashToTargetPanel_80EB254), a dash to
 * the target panel (naviAi_dashToPanel), or a delay wait (ai_attackDelayStep), selected by the step byte at
 * offset 0 of the attack vars.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080EB234-080EB254 THUMB, bn6f asm31.s:120093). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12
 * lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_dispatchDashAndDelayStep_80EB234_typed) */
static Next L_aiAttack_dispatchDashAndDelayStep_80EB234(void) {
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
    /* 080EB234: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080EB236: ldr r1, off_80EB244 // =off_80EB248 */
    r1 = A_off_80EB248;
    /* 080EB238: ldrb r0, [r7] */
    r0 = LD8(r7);
    /* 080EB23A: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080EB23C: mov lr, pc */
    lr = 0x80EB240;
    /* 080EB23E: bx r1 */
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
        if (__builtin_expect(cpu.ret != (u32)0x80EB240, 0)) {
            RET_MISMATCH(0x80EB240);
        }
    }
    /* 080EB240: pop {pc} */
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
 * r3, r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, and LR is kept as GUEST_CALL keeps it
 */
static void aiAttack_dispatchDashAndDelayStep_80EB234_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8,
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
    run(L_aiAttack_dispatchDashAndDelayStep_80EB234);
    LR = return_address;
}

/*
 * aiAttack_dispatchDashAndDelayStep_80EB234(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 =
 * a9, r11 = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> nothing. The lifted body
 * has set cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_dispatchDashAndDelayStep_80EB234(void) {
    aiAttack_dispatchDashAndDelayStep_80EB234_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── aiAttack_setupDashToTargetPanel_80EB254 ── */
/*
 * aiAttack_setupDashToTargetPanel_80EB254: Proposed name: aiAttack_setupDashToTargetPanel_80EB254. Starts a dash attack by reserving the
 * target panel, setting the dash animation and velocity, then moving to the next dash step.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080EB254-080EB2DC THUMB, bn6f asm31.s:120113). Contract: inputs r5 r6 r7 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80EB254_typed) */
static Next L_aiAttack_setupDashToTargetPanel_80EB254(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
        cpu.v = v;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080EB254:;
    /* 080EB254: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080EB256: ldrb r0, [r7,#1] */
    r0 = LD8(r7 + 1);
    /* 080EB258: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080EB2BC;
    }
    /* 080EB25A: bne loc_80EB2BC */
    /* 080EB25C: mov r0, #1 */
    r0 = 1;
    /* 080EB25E: lsl r0, r0, #0x16 */
    {
        u32 t = (r0 << 22);
        c = ((r0 >> 10) & 1);
        r0 = t;
    }
    /* 080EB260: bl object_clearFlag // (int bitfield) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R5, R7) LR = (u32)0x80EB264 | 1u;
        CALL_LEAF(object_clearFlag, 0x80EB264);
        SYNC_CHECK(0x80EB264, R5, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80EB264);
    }
    /* 080EB264: bl object_canMove */
    {
        SYNC_SNAP(R2, R5, R7) LR = (u32)0x80EB268 | 1u;
        CALL_LEAF(object_canMove, 0x80EB268);
        SYNC_CHECK(0x80EB268, R2, R5, R7);
        lr = LR;
        nz = cpu.nz;
        RET_ASSERT(0x80EB268);
    }
    /* 080EB268: beq loc_80EB2CA */
    if (COND_EQ) {
        goto L_080EB2CA;
    }
    /* 080EB26A: ldrb r0, [r7,#0xc] */
    r0 = LD8(r7 + 0xC);
    /* 080EB26C: ldrb r1, [r7,#3] */
    r1 = LD8(r7 + 3);
    /* 080EB26E: bl battle_getTargetPanelByMode */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5, R7) LR = (u32)0x80EB272 | 1u;
        CALL_LEAF(battle_getTargetPanelByMode, 0x80EB272);
        SYNC_CHECK(0x80EB272, R5, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80EB272);
    }
    /* 080EB272: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080EB2CA;
    }
    /* 080EB274: beq loc_80EB2CA */
    /* 080EB276: strb r0, [r7,#0x16] */
    ST8(r7 + 0x16, r0);
    /* 080EB278: strb r0, [r5,#0x14] */
    ST8(r5 + 0x14, r0);
    /* 080EB27A: strb r1, [r7,#0x17] */
    ST8(r7 + 0x17, r1);
    /* 080EB27C: strb r1, [r5,#0x15] */
    ST8(r5 + 0x15, r1);
    /* 080EB27E: bl object_reservePanel */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x80EB282 | 1u;
        CALL_LEAF(object_reservePanel, 0x80EB282);
        SYNC_CHECK(0x80EB282, R5, R7);
        r2 = R2;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80EB282);
    }
    /* 080EB282: mov r0, #4 */
    r0 = 4;
    /* 080EB284: bl object_setAnimation */
    {
        R0 = r0;
        SYNC_SNAP(R2, R5, R7) LR = (u32)0x80EB288 | 1u;
        CALL_LEAF(object_setAnimation, 0x80EB288);
        SYNC_CHECK(0x80EB288, R2, R5, R7);
        lr = LR;
        RET_ASSERT(0x80EB288);
    }
    /* 080EB288: mov r0, #OBJECT_FLAGS_CANNOT_SLIDE */
    r0 = OBJECT_FLAGS_CANNOT_SLIDE;
    /* 080EB28A: bl object_setFlag1 // (int a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R5, R7) LR = (u32)0x80EB28E | 1u;
        CALL_LEAF(object_setFlag1, 0x80EB28E);
        SYNC_CHECK(0x80EB28E, R5, R7);
        lr = LR;
        RET_ASSERT(0x80EB28E);
    }
    /* 080EB28E: mov r0, #1 */
    r0 = 1;
    /* 080EB290: strb r0, [r7,#0x1a] */
    ST8(r7 + 0x1A, r0);
    /* 080EB292: ldrb r0, [r5,#0x14] */
    r0 = LD8(r5 + 0x14);
    /* 080EB294: ldrb r1, [r5,#0x12] */
    r1 = LD8(r5 + 0x12);
    /* 080EB296: sub r2, r0, r1 */
    r2 = r0 - r1;
    /* 080EB298: ldr r0, dword_80EB2D4 // =0x12492 */
    r0 = 0x12492;
    /* 080EB29A: mul r0, r2 */
    r0 = r0 * r2;
    /* 080EB29C: str r0, [r5,#0x40] */
    ST32(r5 + 0x40, r0);
    /* 080EB29E: ldrb r0, [r5,#0x15] */
    r0 = LD8(r5 + 0x15);
    /* 080EB2A0: ldrb r1, [r5,#0x13] */
    r1 = LD8(r5 + 0x13);
    /* 080EB2A2: sub r2, r0, r1 */
    r2 = SUBS(r0, r1);
    /* 080EB2A4: ldr r0, dword_80EB2D8 // =0xaf8a */
    r0 = 0xAF8A;
    /* 080EB2A6: mul r0, r2 */
    r0 = r0 * r2;
    /* 080EB2A8: str r0, [r5,#0x44] */
    ST32(r5 + 0x44, r0);
    /* 080EB2AA: ldrb r0, [r5,#0x12] */
    r0 = LD8(r5 + 0x12);
    /* 080EB2AC: strb r0, [r7,#0x16] */
    ST8(r7 + 0x16, r0);
    /* 080EB2AE: ldrb r1, [r5,#0x13] */
    r1 = LD8(r5 + 0x13);
    /* 080EB2B0: strb r1, [r7,#0x17] */
    ST8(r7 + 0x17, r1);
    /* 080EB2B2: mov r0, #6 */
    r0 = 6;
    /* 080EB2B4: strh r0, [r7,#0x10] */
    ST16(r7 + 0x10, r0);
    /* 080EB2B6: mov r0, #4 */
    r0 = 4;
    nz = r0;
    /* 080EB2B8: strb r0, [r7,#1] */
    ST8(r7 + 1, r0);
    /* 080EB2BA: b locret_80EB2D2 */
    goto L_080EB2D2;
L_080EB2BC:;
    /* 080EB2BC: ldrh r0, [r7,#0x10] */
    r0 = LD16(r7 + 0x10);
    /* 080EB2BE: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080EB2C0: strh r0, [r7,#0x10] */
    ST16(r7 + 0x10, r0);
    /* 080EB2C2: bgt locret_80EB2D2 */
    if (COND_GT) {
        goto L_080EB2D2;
    }
    /* 080EB2C4: mov r0, #4 */
    r0 = 4;
    nz = r0;
    /* 080EB2C6: strh r0, [r7] */
    ST16(r7, r0);
    /* 080EB2C8: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
L_080EB2CA:;
    /* 080EB2CA: mov r0, #0 */
    r0 = 0;
    /* 080EB2CC: strb r0, [r7,#0x1a] */
    ST8(r7 + 0x1A, r0);
    /* 080EB2CE: bl object_exitAttackState */
    {
        R0 = r0;
        R1 = r1;
        cpu.nz = nz;
        cpu.c = c;
        cpu.v = v;
        SYNC_SNAP(R5) LR = (u32)0x80EB2D2 | 1u;
        CALL_DIRECT(object_exitAttackState);
        SYNC_CHECK(0x80EB2D2, R5);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x80EB2D2, 0)) {
            RET_MISMATCH(0x80EB2D2);
        }
    }
L_080EB2D2:;
    /* 080EB2D2: pop {pc} */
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
 * r6, r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80EB254_typed(u32 a5, u32 a6, u32 a7) {
    R5 = a5;
    R6 = a6;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_setupDashToTargetPanel_80EB254);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_setupDashToTargetPanel_80EB254(r5 = a5, r6 = a6, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5 r6
 * r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next aiAttack_setupDashToTargetPanel_80EB254(void) {
    R0 = sub_80EB254_typed(R5, R6, R7);
    return DONE;
}

/* ── naviAi_dashToPanel ── */
/*
 * naviAi_dashToPanel: Navi-AI attack routine: dashes the Navi object toward a pre-set target panel with a
 * decelerating velocity, then on arrival changes the panel under it with a landing camera shake and SFX.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080EB2DC-080EB3DC THUMB, bn6f asm31.s:120186). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4
 * r5 r6 r7 r10 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is naviAi_dashToPanel_typed) */
static Next L_naviAi_dashToPanel(void) {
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
L_080EB2DC:;
    /* 080EB2DC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080EB2DE: ldrb r0, [r7,#1] */
    r0 = LD8(r7 + 1);
    /* 080EB2E0: cmp r0, #1 */
    if (r0 == 1) {
        goto L_080EB2F6;
    }
    /* 080EB2E2: beq loc_80EB2F6 */
    /* 080EB2E4: cmp r0, #2 */
    if (r0 != 2) {
        goto L_080EB2EA;
    }
    /* 080EB2E6: bne loc_80EB2EA */
    /* 080EB2E8: b loc_80EB3B2 */
    goto L_080EB3B2;
L_080EB2EA:;
    /* 080EB2EA: ldr r0, dword_80EB3D4 // =0x88000 */
    r0 = 0x88000;
    /* 080EB2EC: str r0, [r5,#0x48] */
    ST32(r5 + 0x48, r0);
    /* 080EB2EE: mov r0, #0x23 */
    r0 = 0x23;
    /* 080EB2F0: strh r0, [r7,#0x10] */
    ST16(r7 + 0x10, r0);
    /* 080EB2F2: mov r0, #1 */
    r0 = 1;
    /* 080EB2F4: strb r0, [r7,#1] */
    ST8(r7 + 1, r0);
L_080EB2F6:;
    /* 080EB2F6: ldr r0, [r5,#0x3c] */
    r0 = LD32(r5 + 0x3C);
    /* 080EB2F8: ldr r1, [r5,#0x48] */
    r1 = LD32(r5 + 0x48);
    /* 080EB2FA: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080EB2FC: str r0, [r5,#0x3c] */
    ST32(r5 + 0x3C, r0);
    /* 080EB2FE: ldr r0, dword_80EB3D0 // =0xffff8000 */
    r0 = 0xFFFF8000;
    /* 080EB300: add r1, r1, r0 */
    r1 = r1 + r0;
    /* 080EB302: str r1, [r5,#0x48] */
    ST32(r5 + 0x48, r1);
    /* 080EB304: ldr r0, [r5,#0x34] */
    r0 = LD32(r5 + 0x34);
    /* 080EB306: ldr r1, [r5,#0x40] */
    r1 = LD32(r5 + 0x40);
    /* 080EB308: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080EB30A: str r0, [r5,#0x34] */
    ST32(r5 + 0x34, r0);
    /* 080EB30C: ldr r0, [r5,#0x38] */
    r0 = LD32(r5 + 0x38);
    /* 080EB30E: ldr r1, [r5,#0x44] */
    r1 = LD32(r5 + 0x44);
    /* 080EB310: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080EB312: str r0, [r5,#0x38] */
    ST32(r5 + 0x38, r0);
    /* 080EB314: bl object_setPanelsFromCoordinates */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80EB318 | 1u;
        CALL_LEAF(object_setPanelsFromCoordinates, 0x80EB318);
        SYNC_CHECK(0x80EB318, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80EB318);
    }
    /* 080EB318: bl object_updateCollisionPanels */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80EB31C | 1u;
        CALL_LEAF(object_updateCollisionPanels, 0x80EB31C);
        SYNC_CHECK(0x80EB31C, R4, R5, R6, R7);
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80EB31C);
    }
    /* 080EB31C: ldr r0, [r5,#0x3c] */
    r0 = LD32(r5 + 0x3C);
    /* 080EB31E: cmp r0, #0 */
    nz = SUBS(r0, 0);
    /* 080EB320: bne loc_80EB332 */
    if (COND_NE) {
        goto L_080EB332;
    }
    /* 080EB322: ldrb r0, [r7,#0x16] */
    r0 = LD8(r7 + 0x16);
    /* 080EB324: ldrb r2, [r5,#0x12] */
    r2 = LD8(r5 + 0x12);
    /* 080EB326: cmp r0, r2 */
    nz = SUBS(r0, r2);
    /* 080EB328: bne loc_80EB332 */
    if (COND_NE) {
        goto L_080EB332;
    }
    /* 080EB32A: ldrb r1, [r7,#0x17] */
    r1 = LD8(r7 + 0x17);
    /* 080EB32C: ldrb r2, [r5,#0x13] */
    r2 = LD8(r5 + 0x13);
    /* 080EB32E: cmp r1, r2 */
    nz = SUBS(r1, r2);
    /* 080EB330: beq loc_80EB33C */
    if (COND_EQ) {
        goto L_080EB33C;
    }
L_080EB332:;
    /* 080EB332: bl object_clearCollisionRegion // () -> void */
    {
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x80EB336 | 1u;
        CALL_LEAF(object_clearCollisionRegion, 0x80EB336);
        SYNC_CHECK(0x80EB336, R2, R3, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80EB336);
    }
    /* 080EB336: mov r0, #0x20 */
    r0 = 0x20;
    /* 080EB338: bl object_setFlag1 // (int a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x80EB33C | 1u;
        CALL_LEAF(object_setFlag1, 0x80EB33C);
        SYNC_CHECK(0x80EB33C, R3, R4, R5, R6, R7);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80EB33C);
    }
L_080EB33C:;
    /* 080EB33C: ldrh r0, [r7,#0x10] */
    r0 = LD16(r7 + 0x10);
    /* 080EB33E: cmp r0, #5 */
    if (r0 != 5) {
        goto L_080EB358;
    }
    /* 080EB340: bne loc_80EB358 */
    /* 080EB342: ldrb r0, [r5,#0x14] */
    r0 = LD8(r5 + 0x14);
    /* 080EB344: ldrb r1, [r5,#0x15] */
    r1 = LD8(r5 + 0x15);
    /* 080EB346: mov r2, #0 */
    r2 = 0;
    /* 080EB348: mov r3, #0 */
    r3 = 0;
    /* 080EB34A: ldr r4, dword_80EB3D8 // =0x600ff01 */
    r4 = 0x600FF01;
    /* 080EB34C: mov r6, #0 */
    r6 = 0;
    /* 080EB34E: push {r7} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r7);
    }
    /* 080EB350: mov r7, #0 */
    r7 = 0;
    /* 080EB352: bl object_spawnCollisionRegion */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R5) LR = (u32)0x80EB356 | 1u;
        CALL_LEAF(object_spawnCollisionRegion, 0x80EB356);
        SYNC_CHECK(0x80EB356, R5);
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80EB356);
    }
    /* 080EB356: pop {r7} */
    {
        u32 a = SP;
        r7 = LD32(a);
        SP = a + 4;
    }
L_080EB358:;
    /* 080EB358: ldrh r0, [r7,#0x10] */
    r0 = LD16(r7 + 0x10);
    /* 080EB35A: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080EB35C: strh r0, [r7,#0x10] */
    ST16(r7 + 0x10, r0);
    /* 080EB35E: bne locret_80EB3CC */
    if (COND_NE) {
        goto L_080EB3CC;
    }
    /* 080EB360: ldrb r0, [r7,#3] */
    r0 = LD8(r7 + 3);
    /* 080EB362: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080EB370;
    }
    /* 080EB364: beq loc_80EB370 */
    /* 080EB366: ldrb r0, [r5,#0x12] */
    r0 = LD8(r5 + 0x12);
    /* 080EB368: ldrb r1, [r5,#0x13] */
    r1 = LD8(r5 + 0x13);
    /* 080EB36A: bl naviAi_changePanel_8013CC4 */
    {
        R0 = r0;
        R1 = r1;
        R7 = r7;
        SYNC_SNAP(R4, R5, R6) LR = (u32)0x80EB36E | 1u;
        CALL_LEAF(naviAi_changePanel_8013CC4, 0x80EB36E);
        SYNC_CHECK(0x80EB36E, R4, R5, R6);
        lr = LR;
        RET_ASSERT(0x80EB36E);
    }
    /* 080EB36E: b loc_80EB370 */
    goto L_080EB370;
L_080EB370:;
    /* 080EB370: ldrb r0, [r5,#0x14] */
    r0 = LD8(r5 + 0x14);
    /* 080EB372: strb r0, [r5,#0x12] */
    ST8(r5 + 0x12, r0);
    /* 080EB374: ldrb r1, [r5,#0x15] */
    r1 = LD8(r5 + 0x15);
    /* 080EB376: strb r1, [r5,#0x13] */
    ST8(r5 + 0x13, r1);
    /* 080EB378: bl object_removePanelReserve */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80EB37C | 1u;
        CALL_LEAF(object_removePanelReserve, 0x80EB37C);
        SYNC_CHECK(0x80EB37C, R4, R5, R6, R7);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80EB37C);
    }
    /* 080EB37C: bl object_setCoordinatesFromPanels // () -> void */
    {
        SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x80EB380 | 1u;
        CALL_LEAF(object_setCoordinatesFromPanels, 0x80EB380);
        SYNC_CHECK(0x80EB380, R3, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80EB380);
    }
    /* 080EB380: bl object_updateCollisionPanels */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80EB384 | 1u;
        CALL_LEAF(object_updateCollisionPanels, 0x80EB384);
        SYNC_CHECK(0x80EB384, R4, R5, R6, R7);
        r2 = R2;
        r3 = R3;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80EB384);
    }
    /* 080EB384: mov r0, #0 */
    r0 = 0;
    /* 080EB386: str r0, [r5,#0x3c] */
    ST32(r5 + 0x3C, r0);
    /* 080EB388: mov r0, #1 */
    r0 = 1;
    nz = r0;
    /* 080EB38A: bl object_setCollisionRegion */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x80EB38E | 1u;
        CALL_LEAF(object_setCollisionRegion, 0x80EB38E);
        SYNC_CHECK(0x80EB38E, R2, R3, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80EB38E);
    }
    /* 080EB38E: mov r0, #0x20 */
    r0 = 0x20;
    /* 080EB390: bl object_clearFlag // (int bitfield) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x80EB394 | 1u;
        CALL_LEAF(object_clearFlag, 0x80EB394);
        SYNC_CHECK(0x80EB394, R3, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80EB394);
    }
    /* 080EB394: mov r0, #2 */
    r0 = 2;
    /* 080EB396: mov r1, #0xf */
    r1 = 0xF;
    nz = r1;
    /* 080EB398: bl camera_initShakeEffect_80302a8 */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x80EB39C | 1u;
        CALL_LEAF(camera_initShakeEffect_80302a8, 0x80EB39C);
        SYNC_CHECK(0x80EB39C, R3, R4, R5, R6, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80EB39C);
    }
    /* 080EB39C: mov r0, #0xc0 */
    r0 = 0xC0;
    /* 080EB39E: bl PlaySoundEffect */
    {
        R0 = r0;
        R7 = r7;
        SYNC_SNAP(R1, R2, R3, R4, R5, R6) LR = (u32)0x80EB3A2 | 1u;
        CALL_LEAF(PlaySoundEffect, 0x80EB3A2);
        SYNC_CHECK(0x80EB3A2, R1, R2, R3, R4, R5, R6);
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80EB3A2);
    }
    /* 080EB3A2: mov r0, #3 */
    r0 = 3;
    /* 080EB3A4: bl object_setAnimation */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x80EB3A8 | 1u;
        CALL_LEAF(object_setAnimation, 0x80EB3A8);
        SYNC_CHECK(0x80EB3A8, R2, R3, R4, R5, R6, R7);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80EB3A8);
    }
    /* 080EB3A8: mov r0, #0 */
    r0 = 0;
    /* 080EB3AA: strh r0, [r7,#0x10] */
    ST16(r7 + 0x10, r0);
    /* 080EB3AC: mov r0, #2 */
    r0 = 2;
    nz = r0;
    /* 080EB3AE: strb r0, [r7,#1] */
    ST8(r7 + 1, r0);
    /* 080EB3B0: b locret_80EB3CC */
    goto L_080EB3CC;
L_080EB3B2:;
    /* 080EB3B2: ldrh r0, [r7,#0x10] */
    r0 = LD16(r7 + 0x10);
    /* 080EB3B4: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080EB3B6: strh r0, [r7,#0x10] */
    ST16(r7 + 0x10, r0);
    /* 080EB3B8: bgt locret_80EB3CC */
    if (COND_GT) {
        goto L_080EB3CC;
    }
    /* 080EB3BA: mov r0, #0x40 */
    r0 = 0x40;
    /* 080EB3BC: bl object_clearFlag // (int bitfield) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x80EB3C0 | 1u;
        CALL_LEAF(object_clearFlag, 0x80EB3C0);
        SYNC_CHECK(0x80EB3C0, R3, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80EB3C0);
    }
    /* 080EB3C0: mov r0, #1 */
    r0 = 1;
    /* 080EB3C2: lsl r0, r0, #OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT */
    {
        u32 t = (r0 << 19);
        c = ((r0 >> 13) & 1);
        r0 = t;
    }
    /* 080EB3C4: bl object_setFlag1 // (int a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x80EB3C8 | 1u;
        CALL_LEAF(object_setFlag1, 0x80EB3C8);
        SYNC_CHECK(0x80EB3C8, R3, R4, R5, R6, R7);
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80EB3C8);
    }
    /* 080EB3C8: mov r0, #8 */
    r0 = 8;
    nz = r0;
    /* 080EB3CA: strh r0, [r7] */
    ST16(r7, r0);
L_080EB3CC:;
    /* 080EB3CC: pop {pc} */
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
static u32 naviAi_dashToPanel_typed(u32 battle_object_struct, u32 ai_state_struct) {
    R5 = battle_object_struct;
    R7 = ai_state_struct;
    u32 return_address = LR;
    run(L_naviAi_dashToPanel);
    LR = return_address;
    return R0;
}

/*
 * naviAi_dashToPanel(r5 = battle_object_struct, r7 = ai_state_struct) -> r0. The other results its contract
 * lists (nz c v r1 r2 r3 r4 r5 r6 r7 r10 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next naviAi_dashToPanel(void) {
    R0 = naviAi_dashToPanel_typed(R5, R7);
    return DONE;
}

/* ── ai_attackDelayStep ── */
/*
 * ai_attackDelayStep: Attack step for a battle object: on first tick plays animation 0 and arms a frame delay,
 * then counts down and returns the object to its normal state.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080EB3DC-080EB402 THUMB, bn6f asm31.s:120314). Contract: inputs r5 r6 r7 lr; outputs nz c v r0 r1 r2 r3 r6
 * r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_attackDelayStep_typed) */
static Next L_ai_attackDelayStep(void) {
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
L_080EB3DC:;
    /* 080EB3DC: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080EB3DE: ldrb r0, [r7,#1] */
    r0 = LD8(r7 + 1);
    /* 080EB3E0: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080EB3F4;
    }
    /* 080EB3E2: bne loc_80EB3F4 */
    /* 080EB3E4: mov r0, #0 */
    r0 = 0;
    /* 080EB3E6: bl object_setAnimation */
    {
        R0 = r0;
        SYNC_SNAP(R7) LR = (u32)0x80EB3EA | 1u;
        CALL_LEAF(object_setAnimation, 0x80EB3EA);
        SYNC_CHECK(0x80EB3EA, R7);
        lr = LR;
        RET_ASSERT(0x80EB3EA);
    }
    /* 080EB3EA: ldrb r0, [r7,#0x18] */
    r0 = LD8(r7 + 0x18);
    /* 080EB3EC: strh r0, [r7,#0x10] */
    ST16(r7 + 0x10, r0);
    /* 080EB3EE: mov r0, #4 */
    r0 = 4;
    nz = r0;
    /* 080EB3F0: strb r0, [r7,#1] */
    ST8(r7 + 1, r0);
    /* 080EB3F2: b locret_80EB400 */
    goto L_080EB400;
L_080EB3F4:;
    /* 080EB3F4: ldrh r0, [r7,#0x10] */
    r0 = LD16(r7 + 0x10);
    /* 080EB3F6: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080EB3F8: strh r0, [r7,#0x10] */
    ST16(r7 + 0x10, r0);
    /* 080EB3FA: bgt locret_80EB400 */
    if (COND_GT) {
        goto L_080EB400;
    }
    /* 080EB3FC: bl object_exitAttackState */
    {
        R0 = r0;
        cpu.nz = nz;
        cpu.c = c;
        cpu.v = v;
        LR = (u32)0x80EB400 | 1u;
        CALL_DIRECT(object_exitAttackState);
        r0 = R0;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x80EB400, 0)) {
            RET_MISMATCH(0x80EB400);
        }
    }
L_080EB400:;
    /* 080EB400: pop {pc} */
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
 * r6, r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_attackDelayStep_typed(u32 a5, u32 a6, u32 a7) {
    R5 = a5;
    R6 = a6;
    R7 = a7;
    u32 return_address = LR;
    run(L_ai_attackDelayStep);
    LR = return_address;
    return R0;
}

/*
 * ai_attackDelayStep(r5 = a5, r6 = a6, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r6
 * r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next ai_attackDelayStep(void) {
    R0 = ai_attackDelayStep_typed(R5, R6, R7);
    return DONE;
}

/* ── battle_getTargetPanelByMode ── */
/*
 * battle_getTargetPanelByMode: Resolves the panel to target for a battle object according to a selector mode
 * (ahead, at own coords, at other object's coords, special).
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (080EB402-080EB436 THUMB, bn6f asm31.s:120341). Contract: inputs r0 r1 r5 r7 lr; outputs r0 r1 r2 r3 r4 r5 r6
 * r7.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_getTargetPanelByMode_typed) */
static Next L_battle_getTargetPanelByMode(void) {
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
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, r7 = R7, lr = LR;
    /* 080EB402: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080EB404: cmp r1, #0 */
    if (r1 != 0) {
        goto L_080EB40E;
    }
    /* 080EB406: bne loc_80EB40E */
    /* 080EB408: bl battleObject_tryGetNextPanelInFacingDirection_800F964 */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x80EB40C | 1u;
        CALL_LEAF(battleObject_tryGetNextPanelInFacingDirection_800F964, 0x80EB40C);
        SYNC_CHECK(0x80EB40C, R5, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80EB40C);
    }
    /* 080EB40C: b locret_80EB430 */
    goto L_080EB430;
L_080EB40E:;
    /* 080EB40E: cmp r1, #1 */
    if (r1 != 1) {
        goto L_080EB41E;
    }
    /* 080EB410: bne loc_80EB41E */
    /* 080EB412: mov r2, r0 */
    r2 = r0;
    /* 080EB414: ldrb r0, [r5,#0x12] */
    r0 = LD8(r5 + 0x12);
    /* 080EB416: ldrb r1, [r5,#0x13] */
    r1 = LD8(r5 + 0x13);
    /* 080EB418: bl battle_findFirstValidAdjacentPanel_800F998 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R5, R7) LR = (u32)0x80EB41C | 1u;
        CALL_LEAF(battle_findFirstValidAdjacentPanel_800F998, 0x80EB41C);
        SYNC_CHECK(0x80EB41C, R5, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80EB41C);
    }
    /* 080EB41C: b locret_80EB430 */
    goto L_080EB430;
L_080EB41E:;
    /* 080EB41E: cmp r1, #2 */
    if (r1 != 2) {
        goto L_080EB428;
    }
    /* 080EB420: bne loc_80EB428 */
    /* 080EB422: ldrb r0, [r7,#0x16] */
    r0 = LD8(r7 + 0x16);
    /* 080EB424: ldrb r1, [r7,#0x17] */
    r1 = LD8(r7 + 0x17);
    /* 080EB426: b locret_80EB430 */
    goto L_080EB430;
L_080EB428:;
    /* 080EB428: cmp r1, #3 */
    if (r1 != 3) {
        goto L_080EB432;
    }
    /* 080EB42A: bne loc_80EB432 */
    /* 080EB42C: bl battle_findPanelInAllianceDir */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x80EB430 | 1u;
        CALL_LEAF(battle_findPanelInAllianceDir, 0x80EB430);
        SYNC_CHECK(0x80EB430, R5, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80EB430);
    }
L_080EB430:;
    /* 080EB430: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
L_080EB432:;
    /* 080EB432: mov r0, #0 */
    r0 = 0;
    /* 080EB434: pop {pc} */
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
 * r1, r5, r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_getTargetPanelByMode_typed(u32 panel_offset_arg, u32 mode, u32 current_battle_object,
                                             u32 other_object) {
    R0 = panel_offset_arg;
    R1 = mode;
    R5 = current_battle_object;
    R7 = other_object;
    u32 return_address = LR;
    run(L_battle_getTargetPanelByMode);
    LR = return_address;
    return R0;
}

/*
 * battle_getTargetPanelByMode(r0 = panel_offset_arg, r1 = mode, r5 = current_battle_object, r7 = other_object)
 * -> r0. The other results its contract lists (r1 r2 r3 r4 r5 r6 r7) stay in the guest registers as the lifted
 * body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_getTargetPanelByMode(void) {
    R0 = battle_getTargetPanelByMode_typed(R0, R1, R5, R7);
    return DONE;
}

/* ── battle_aiAttackDispatch_80EB436 ── */
void fire_buster_step(BattleObject *object, AIAttackVars *attack, u32 sound_param, u32 *last_value, u32 *last_address,
                      u32 spawn_y, u32 spawn_z);
MoveWindowResult run_move_direction_window(BattleObject *object, u32 attack, AIAttackVars *attackVars,
                                           u32 objectAddress, u32 *checkedIndex);

/* Attack steps: byte offsets into the handler table */
enum { HANDLER_BUSTER_FIRE = 0, HANDLER_MOVE_DIRECTION_TIMER = 4 };

/* Run the handler of the attack's current step. LAST_VALUE gets what the handler leaves, or its table entry if it
 * leaves nothing; CHECKED_INDEX gets a second value from the steps that have one. */
static void run_buster_attack_step(BattleObject *object, AIAttackVars *attack, u32 sound_param, u32 chosen_attack,
                                   u32 *last_value, u32 *checked_index, u32 spawn_y, u32 spawn_z) {
    u32 step = attack->AttackStep;
    *last_value = jt_80EB448[step / sizeof(*jt_80EB448)];
    switch (step) {
    case HANDLER_BUSTER_FIRE:
        fire_buster_step(object, attack, sound_param, last_value, checked_index, spawn_y, spawn_z);
        break;
    case HANDLER_MOVE_DIRECTION_TIMER:
        *last_value =
            run_move_direction_window(object, chosen_attack, attack, (uintptr_t)object, checked_index).stepDetail;
        break;
    default: /* past the end of the table */
        break;
    }
}

/* battle_aiAttackDispatch_80EB436(r2, r5 = battle object, r6, r7 = attack vars) -> r1, r3 */
Next battle_aiAttackDispatch_80EB436(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    run_buster_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), R2, R6, &R1, &R3, R8, R9);
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_busterFireStep_80EB450 ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void clear_attack_var(BattleObject *actor, u32 spawn_y, u32 spawn_z);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);
SpawnLinkedResult_object_spawnLinkedType3 spawn_linked_type3_object_spawnLinkedType3(u32 x, u32 y, u32 z, u32 params,
                                                                                     BattleObject *owner, u32 damage,
                                                                                     u32 extra_vars);
front_scan_result spawn_object_on_front_panel_battle_SpawnObjectOnFrontPanel_800FAAC(u32 attack_boost, u32 damage,
                                                                                     u32 spawn_param, u32 spawn_offset,
                                                                                     BattleObject *owner,
                                                                                     u32 *spawned_param);

enum {
    BUSTER_FIRE_LAST_FRAME = 4,
    BUSTER_FIRE_LINKED_VARIANT = 2,
    BUSTER_FIRE_SPREAD_VARIANT = 1,
    BUSTER_FIRE_LINKED_SOUND = 0xFF,
    BUSTER_FIRE_LINKED_Z = 0xC0000,
    BUSTER_FIRE_LINKED_PARAMS = 6,
    BUSTER_FIRE_SHOT_Z = 0x180000,
    BUSTER_FIRE_SHOT_PARAMS = 5,
    BUSTER_FIRE_SPREAD_DOWN = 1, /* row offsets of the two extra shots */
    BUSTER_FIRE_SPREAD_UP = 0xFF,
    BUSTER_FIRE_SCAN_STRIDE = 6 /* what the shot's panel scan leaves where the next Y goes */
};

/* Spawn the shot, or the three shots of the spread variant, and the temporary attack object.
 * Returns the value the last spawn leaves. */
static u32 fire_buster_shots(BattleObject *object, AIAttackVars *attack, u32 sound_param, u32 *last_address) {
    u32 damage = attack->DamageAndExtraDamage;
    front_scan_result shot = spawn_object_on_front_panel_battle_SpawnObjectOnFrontPanel_800FAAC(
        attack->AttackBoost2, damage, sound_param, BUSTER_FIRE_SHOT_Z, object, last_address);
    attack->ChargeCycles = shot.table_byte;
    u32 incoming_value = attack->AttackVariant;
    if (attack->AttackVariant == BUSTER_FIRE_SPREAD_VARIANT) {
        attack->TimerOrCycles = BUSTER_FIRE_SPREAD_DOWN;
        spawn_object_on_front_panel_battle_SpawnObjectOnFrontPanel_800FAAC(
            attack->AttackBoost2 | BUSTER_FIRE_SPREAD_DOWN << 8, damage, BUSTER_FIRE_SCAN_STRIDE, BUSTER_FIRE_SHOT_Z,
            object, last_address);
        attack->TimerOrCycles = BUSTER_FIRE_SPREAD_UP;
        shot = spawn_object_on_front_panel_battle_SpawnObjectOnFrontPanel_800FAAC(
            attack->AttackBoost2 | BUSTER_FIRE_SPREAD_UP << 8, damage, BUSTER_FIRE_SCAN_STRIDE, BUSTER_FIRE_SHOT_Z,
            object, last_address);
        incoming_value = shot.table_byte;
    }
    return spawn_linked_temp_attack(shot.index, BUSTER_FIRE_SCAN_STRIDE, *last_address, BUSTER_FIRE_SHOT_PARAMS, object,
                                    (u32 *)&object->RelatedObject1Ptr, incoming_value, last_address)
        .active_flags_or_incoming_value;
}

/* The strongest variant: a second sound and one linked object in front, with its temporary attack object.
 * Returns the value the last spawn leaves. */
static u32 fire_linked_buster_shot(BattleObject *object, const AIAttackVars *attack, u32 sound_param,
                                   u32 *last_address) {
    play_sound_effect(BUSTER_FIRE_LINKED_SOUND, sound_param);
    PanelPos_object_getCoordinatesForPanels position =
        panel_to_screen_coords(front_direction_of(object).facing_multiplier + object->PanelX, object->PanelY);
    SpawnLinkedResult_object_spawnLinkedType3 linked = spawn_linked_type3_object_spawnLinkedType3(
        position.x, position.y, BUSTER_FIRE_LINKED_Z, BUSTER_FIRE_LINKED_PARAMS, object, attack->DamageAndExtraDamage,
        attack->ScratchVarWord);
    return spawn_linked_temp_attack(linked.link_value, linked.neighbor_or_slot_mask, linked.z_or_pool_end,
                                    BUSTER_FIRE_LINKED_PARAMS, object, (u32 *)&object->RelatedObject1Ptr, linked.object,
                                    last_address)
        .active_flags_or_incoming_value;
}

/* Attack step that fires the buster: set up on the first frame, fire on the next one, and go to the next step after a
 * few more. SOUND_PARAM goes with the sound. LAST_VALUE and LAST_ADDRESS get what the last call leaves, if any. */
void fire_buster_step(BattleObject *object, AIAttackVars *attack, u32 sound_param, u32 *last_value, u32 *last_address,
                      u32 spawn_y, u32 spawn_z) {
    if (attack->StepInitialized == 0) {
        set_object_animation_object_setAnimation(object, CUR_ANIM_DIM_ATTACK);
        clear_attack_var(object, spawn_y, spawn_z);
        *last_address = spawn_z;
        *last_value = (uintptr_t)object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object).collisionData;
        attack->StepInitialized = AI_STEP_INITIALIZED;
        attack->StepTimer = 0;
    }
    if (attack->StepTimer == 1) {
        play_sound_effect(SOUND_BUSTER_6A, sound_param);
        *last_value = attack->AttackVariant == BUSTER_FIRE_LINKED_VARIANT
                          ? fire_linked_buster_shot(object, attack, sound_param, last_address)
                          : fire_buster_shots(object, attack, sound_param, last_address);
    }
    u32 frame = attack->StepTimer + 1;
    attack->StepTimer = frame;
    if (frame > BUSTER_FIRE_LAST_FRAME) {
        attack->StepAndInitFlag = AI_ATTACK_STEP_START;
    }
}

/* aiAttack_busterFireStep_80EB450(r5 = battle object, r7 = attack vars, r2) -> r1, r3 */
Next aiAttack_busterFireStep_80EB450(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    fire_buster_step(G(BattleObject, R5), G(AIAttackVars, R7), R2, &R1, &R3, R8, R9);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_handleMoveDirectionTimerAndStartNewAttack_80EB502 ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);
bool object_can_move(BattleObject *object);
DirectionInput check_direction_buttons(BattleObject *object, u32 previous_key_mask, u32 object_address);
PanelStepResult_battleObject_tryGetNextPanelInFacingDirection_800F964
try_get_next_panel_in_facing_direction_with_checked_index(u32 facing, BattleObject *object, BattleObject *object_addr,
                                                          u32 caller_saved_a, AIAttackVars *caller_saved_b,
                                                          u32 *checked_index);
u32 cross_navi_table_byte(BattleObject *object);
u32 alliance_faction_from_battle_object(BattleObject *battleObject);
AttackStepResult_aiAttack_stepStateMachine_80EB04C start_ai_attack_aiAttack_initVarsAndStart_80116AE(
    u32 attackBoost2, u32 duration, u32 difficultyTier, BattleObject *battleObject, u32 callerValue, u32 left_word);

/* Detach the current attack's objects from the navi. */
static void clear_attack_objects(BattleObject *object) {
    object->RelatedObject1Ptr = NULL;
    AIData *aiData = object->AIDataPtr;
    aiData->TempAttackObjectPtr = NULL;
}

/* End the current attack, keeping or replacing the checked index as the exit says. */
static u32 exit_current_attack(BattleObject *object, u32 *checkedIndex) {
    ExitAttackResult exitResult = exit_attack_state_object_exitAttackState(object);
    *checkedIndex = (*checkedIndex & exitResult.keep_mask) | exitResult.ai_data;
    return exitResult.ai_or_collision_data;
}

/* One tick of the window in which a held direction starts a new attack. */
MoveWindowResult run_move_direction_window(BattleObject *object, u32 attack, AIAttackVars *attackVars,
                                           u32 objectAddress, u32 *checkedIndex) {
    MoveWindowResult result;
    result.objectAddress = objectAddress;

    /* Start the movement window on the first frame. */
    if (attackVars->StepInitialized == 0) {
        attackVars->StepTimer = attackVars->ChargeCycles;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    s32 timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;

    /* Out of time: just end the current attack. */
    if (timer < 0) {
        clear_attack_objects(object);
        result.stepDetail = exit_current_attack(object, checkedIndex);
        return result;
    }

    /* Wait for a direction with an available destination panel. */
    if (!object_can_move(object)) {
        result.stepDetail = OBJECT_IMMOBILE_FLAGS;
        return result;
    }

    /* The previous key mask is only handed back, and nothing here uses it. */
    DirectionInput input = check_direction_buttons(object, 0, result.objectAddress);
    result.stepDetail = input.flag_mask_or_held;
    result.objectAddress = input.object_address;
    u32 direction = input.direction;
    if (direction == 0) {
        return result;
    }

    PanelStepResult_battleObject_tryGetNextPanelInFacingDirection_800F964 step =
        try_get_next_panel_in_facing_direction_with_checked_index(direction, object, object, direction, attackVars,
                                                                  checkedIndex);
    result.stepDetail = step.y_or_blocked_word;
    result.objectAddress = step.object_after;
    if (step.panel_x == 0) {
        return result;
    }

    /* End the current attack and start a new one in the held direction. */
    clear_attack_objects(object);
    exit_current_attack(object, checkedIndex);

    u32 crossNaviByte = cross_navi_table_byte(object);
    u32 faction = alliance_faction_from_battle_object(object);
    AttackStepResult_aiAttack_stepStateMachine_80EB04C started = start_ai_attack_aiAttack_initVarsAndStart_80116AE(
        direction, crossNaviByte, faction, object, direction, *checkedIndex);
    result.stepDetail = started.detail;
    *checkedIndex = started.left_word;
    return result;
}

void handle_move_direction_timer_and_start_new_attack(BattleObject *object, u32 attack, AIAttackVars *attackVars) {
    u32 checkedIndex = 0;
    run_move_direction_window(object, attack, attackVars, (uintptr_t)object, &checkedIndex);
}

Next aiAttack_handleMoveDirectionTimerAndStartNewAttack_80EB502(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    MoveWindowResult result = run_move_direction_window(G(BattleObject, R5), R6, G(AIAttackVars, R7), R5, &R3);
    R1 = result.stepDetail;
    R5 = result.objectAddress;
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── ai_clearAttackVar ── */
u32 spawn_temp_attack_from_actor_state(u32 *resultSlot, u32 attackParam, BattleObject *actor, u32 spawnY, u32 spawnZ);

/* Spawns the temporary attack of an actor and notes it in its AI data. Its
 * place is made of leftovers of the caller. */
void clear_attack_var(BattleObject *actor, u32 spawn_y, u32 spawn_z) {
    spawn_temp_attack_from_actor_state((u32 *)&actor->AIDataPtr->TempAttackObjectPtr, 0, actor, spawn_y, spawn_z);
}

/* ai_clearAttackVar(r5 = actor, r8, r9 = place) -> r3 */
Next ai_clearAttackVar(void) {
    u32 spawn_z = R9;
    clear_attack_var(G(BattleObject, R5), R8, spawn_z);
    R3 = spawn_z;
    RETURN_TO_CALLER();
}

/* ── battle_spawnTempAttackFromActorState ── */
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
BattleEmotion forward_battle_emotion(u32 alliance);
struct AIDataFlagsResult_GetAIDataUnk0x48Flag read_ai_data_flags_GetAIDataUnk0x48Flag(BattleObject *battle_object);

SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *related_obj, u32 *result_addr,
                                                                    u32 orig_r0);
/* generated wrapper: spawn_t1_0x5_tempAttackObject_80B8E30 calls its typed function spawn_temp_attack directly (C values, no guest registers) */
static inline u32 call_spawn_t1_0x5_tempAttackObject_80B8E30_battle_spawnTempAttackFromActorState(
    u32 orig_r0, u32 x, u32 y, u32 z, u32 params, BattleObject *related_obj, u32 *result_addr) {
    return spawn_temp_attack(x, y, z, params, related_obj, result_addr, orig_r0).active_flags_or_incoming_value;
}

enum {
    ACTOR_TYPE_INDEXED = 1, /* actor whose variant comes from its AI index */

    ATTACK_TYPE_DEFAULT = 6,
    ATTACK_TYPE_INDEXED_ACTOR = 0x2B,

    MODIFIER_INDEXED_ACTOR = 0xD,
    MODIFIER_AI_FLAG = 0xE,
    MODIFIER_STAT_BASE = 0x14, /* added to a nonzero modifier stat */

    NAVI_STAT_TRANSFORMATION = 0x2C,
    NAVI_STAT_ATTACK_MODIFIER = 0x10,

    /* The attack modifier stat lookup leaves the battle NaviStats table address,
     * which is then passed on as the spawn's X argument. */
    BATTLE_NAVI_STATS_ADDRESS_battle_spawnTempAttackFromActorState = 0x0203CE00,

    AI_FLAG_ALTERNATE_ATTACK = 0x200,

    TRANSFORMATION_EMOTION_FIRST = 0xB, /* these two depend on the battle emotion */
    TRANSFORMATION_EMOTION_SECOND = 0xC,
    TRANSFORMATION_RANGE_FIRST = 0xD, /* these map to their own top type byte */
    TRANSFORMATION_RANGE_LAST = 0x11,
    TRANSFORMATION_RANGE_TYPE_BASE = 5,

    TRANSFORMED_SPAWN_ARG = 0xE, /* also the top type byte in the boosted emotion */
    EMOTION_BOOSTED = 2
};

/* Spawn the temporary attack object that suits the actor.
 * Returns the spawn's result, or the actor type if no object is made. */
u32 spawn_temp_attack_from_actor_state(u32 *resultSlot, u32 attackParam, BattleObject *actor, u32 spawnY, u32 spawnZ) {
    AIData *ai = actor->AIDataPtr;
    u32 actorType = ai->ActorType;
    u32 attackType = ATTACK_TYPE_DEFAULT;
    u32 variant = 0;
    u32 modifier = 0;
    u32 spawnX = actorType;

    if (actorType == ACTOR_TYPE_INDEXED) {
        attackType = ATTACK_TYPE_INDEXED_ACTOR;
        variant = ai->AIIndex - 1;
        modifier = MODIFIER_INDEXED_ACTOR;
    } else if (actorType != 0) {
        /* Only the primary actor gets a temporary attack object. */
        if (ai->AIIndex != 0) {
            ai->TempAttackObjectPtr = NULL;
            return actorType;
        }

        variant = get_alliance_navi_stats_byte(actor, NAVI_STAT_TRANSFORMATION);

        if (variant == 0) {
            struct AIDataFlagsResult_GetAIDataUnk0x48Flag aiFlags = read_ai_data_flags_GetAIDataUnk0x48Flag(actor);
            spawnZ = (uintptr_t)aiFlags.ai_data;
            spawnX = AI_FLAG_ALTERNATE_ATTACK;

            if (aiFlags.flags & AI_FLAG_ALTERNATE_ATTACK) {
                modifier = MODIFIER_AI_FLAG;
            } else {
                u32 modifierStat = get_alliance_navi_stats_byte(actor, NAVI_STAT_ATTACK_MODIFIER);
                spawnX = BATTLE_NAVI_STATS_ADDRESS_battle_spawnTempAttackFromActorState;
                if (modifierStat != 0) {
                    modifier = MODIFIER_STAT_BASE + modifierStat;
                }
            }
        } else {
            spawnX = TRANSFORMED_SPAWN_ARG;

            if (variant == TRANSFORMATION_EMOTION_FIRST || variant == TRANSFORMATION_EMOTION_SECOND) {
                /* These transformations change the attack type in the boosted emotion. */
                BattleEmotion emotion = forward_battle_emotion(actor->Alliance);
                spawnY = emotion.mood;
                spawnZ = emotion.beastOutCounter;

                if (emotion.emotion == EMOTION_BOOSTED) {
                    spawnX = TRANSFORMED_SPAWN_ARG << 24;
                    attackType |= spawnX;
                }
            } else if (variant >= TRANSFORMATION_RANGE_FIRST && variant <= TRANSFORMATION_RANGE_LAST) {
                spawnX = (TRANSFORMATION_RANGE_TYPE_BASE + variant - TRANSFORMATION_RANGE_FIRST) << 24;
                attackType |= spawnX;
            }
        }
    }

    /* Pack the actor variant and attack modifiers into the spawn parameters. */
    u32 packedParam = attackParam << 16;
    u32 attackData = attackType + (variant << 8) + (modifier << 24) + packedParam;

    return call_spawn_t1_0x5_tempAttackObject_80B8E30_battle_spawnTempAttackFromActorState(
        packedParam, spawnX, spawnY, spawnZ, attackData, actor, resultSlot);
}

Next battle_spawnTempAttackFromActorState(void) {
    const u32 saved[] = {R4, R6, R7, R8, R9};
    u32 result = spawn_temp_attack_from_actor_state(G(u32, R0), R1, G(BattleObject, R5), R8, R9);
    R1 = result;
    R2 = saved[3], R3 = saved[4];
    R4 = saved[0], R6 = saved[1], R7 = saved[2];
    R8 = saved[3], R9 = saved[4];
    RETURN_TO_CALLER();
}
