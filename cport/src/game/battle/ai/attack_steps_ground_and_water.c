/*
 * battle/ai/attack_steps_ground_and_water.c
 * Attack steps of CornSht, snake arm, AquaNdl, AirSpin and others up to it.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_dispatchDelayedAttackStrikeByHitElement ── */
StrikeStepResult_ai_stepDelayedAttackStrike strike_step(BattleObject *battleObj, AIAttackVars *attackVars, u32 r1,
                                                        u32 r2, u32 r3, u32 savedR4, u32 savedR6);
u32 tick_attack_timer_battle_aiAttackTimedElementSwitch(BattleObject *battleObj, AIAttackVars *attackVars);

/* Byte offsets into the strike handler table, as stored in the attack's attack step. */
enum { STRIKE_HANDLER_STEP = 0, STRIKE_HANDLER_ELEMENT_SWITCH = 4 };

/* Run this frame of a delayed attack strike, choosing the handler by the attack's
 * attack step (stored as a byte offset into the handler table). */
static StrikeStepResult_ai_stepDelayedAttackStrike dispatch_delayed_attack_strike(BattleObject *battle_obj,
                                                                                  AIAttackVars *attack_vars,
                                                                                  u32 step_input, u32 scratch,
                                                                                  u32 caller_value, u32 caller_extra,
                                                                                  u32 attack_vars_word) {
    u32 hit_element = attack_vars->AttackStep;
    /* The handler's own address is part of what it is entered with. */
    u32 handler = off_80ED0A4[hit_element / sizeof(*off_80ED0A4)];
    /* What the caller gets back if the strike step does not run, in the result's member order. */
    StrikeStepResult_ai_stepDelayedAttackStrike result = {
        0, handler, step_input, scratch, caller_value, caller_extra, attack_vars_word};

    switch (hit_element) {
    case STRIKE_HANDLER_STEP:
        result = strike_step(battle_obj, attack_vars, handler, step_input, scratch, caller_value, caller_extra);
        break;
    case STRIKE_HANDLER_ELEMENT_SWITCH:
        tick_attack_timer_battle_aiAttackTimedElementSwitch(battle_obj, attack_vars);
        break;
    default:
        break; /* past the end of the handler table: never happens */
    }
    return result;
}

/* ai_dispatchDelayedAttackStrikeByHitElement(r5 = battle object, r7 = AI attack vars) */
Next ai_dispatchDelayedAttackStrikeByHitElement(void) {
    StrikeStepResult_ai_stepDelayedAttackStrike res =
        dispatch_delayed_attack_strike(G(BattleObject, R5), G(AIAttackVars, R7), R2, R3, R4, R6, R7);
    R1 = res.r1;
    R3 = res.r3;
    R4 = res.r4;
    R6 = res.r6;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── ai_stepDelayedAttackStrike ── */
CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
SpawnedObject_battleObject_spawnType3Child_80C67D8 spawn_type3_object_10(u32 x, u32 y, u32 z, u32 spawn_arg,
                                                                         u32 spawn_params, BattleObject *parent,
                                                                         u32 damage_counter_disabler);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* ai_stepDelayedAttackStrike (080ED0AC-080ED118, bn6f).
 * First step (StepInitialized == 0): boost damage, start the attack animation, spawn the strike.
 * Every step: advance StepTimer. At 10 or more, spawn the hit child, bump the temp attack's
 * byte at +0x10, play the hit sound and set AttackStep. */

enum {
    STRIKE_CHARGE_PARAMS = 0x18, /* spawn parameters of the temporary attack object */
    STRIKE_DELAY_STEPS = 10,     /* step timer value at which the attack strikes */
    STRIKE_HIT_SOUND = 0x180     /* sound effect played when the attack strikes */
};

/* Compare operands that produce a signed overflow or a borrow. */
#define CMP_OVERFLOW_LHS 0x80000000u
#define CMP_BORROW_RHS   0x80000001u

/* Operands for SET_FLAGS_CMP that give N=0 and Z=0 with the requested C and V.
 * C=0 with V=1 and N=0 cannot come from a CMP or ADD, so that case uses C=0 V=0. */
static void late_path_flag_operands(bool carry, bool overflow, u32 *lhs, u32 *rhs) {
    if (carry && overflow) {
        *lhs = CMP_OVERFLOW_LHS;
        *rhs = 1u;
    } /* C=1 V=1 */
    else if (carry) {
        *lhs = 1u;
        *rhs = 0u;
    } /* C=1 V=0 */
    else {
        *lhs = 0u;
        *rhs = CMP_BORROW_RHS;
    } /* C=0 V=0 */
}

StrikeStepResult_ai_stepDelayedAttackStrike strike_step(BattleObject *battleObj, AIAttackVars *attackVars, u32 spawnX,
                                                        u32 spawnY, u32 spawnZ, u32 callerValue, u32 callerExtra) {
    if (attackVars->StepInitialized == 0) {
        /* First step: fold the boost into damage, start the attack, spawn the strike. */
        attackVars->DamageAndExtraDamage += attackVars->AttackBoost;
        battleObj->CurAnim = CUR_ANIM_DELAY;

        CounterResult counter = reset_counter_time(battleObj, spawnZ);

        u32 chargeZ = counter.collision_address;

        /* The new object's pointer is stored in the AI data's temporary attack slot. */
        spawn_linked_temp_attack(counter.actor_type_or_mask, (uintptr_t)counter.ai_data, chargeZ, STRIKE_CHARGE_PARAMS,
                                 battleObj, (u32 *)&battleObj->AIDataPtr->TempAttackObjectPtr,
                                 DEFAULT_COUNTER_TIME_FRAMES, &chargeZ);
        SetFlagResult flagged = object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, battleObj);

        attackVars->StepTimer = 0;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;

        spawnX = (uintptr_t)flagged.collisionData;
        spawnY = flagged.flags;
        spawnZ = chargeZ;
    }

    /* Advance the timer. The compare that follows sets the flags. */
    u32 timer = attackVars->StepTimer + 1;
    attackVars->StepTimer = timer;

    if (timer < STRIKE_DELAY_STEPS) {
        return (StrikeStepResult_ai_stepDelayedAttackStrike){
            timer, spawnX, spawnY, spawnZ, callerValue, callerExtra, (uintptr_t)attackVars, timer, STRIKE_DELAY_STEPS};
    }

    /* The timer ran out: spawn the hit child and finish the strike. */
    SpawnedObject_battleObject_spawnType3Child_80C67D8 child =
        spawn_type3_object_10(battleObj->PanelX, battleObj->PanelY, attackVars->HitElementFlags, 0,
                              attackVars->BoostTimerAndStepIndexes, battleObj, attackVars->DamageAndExtraDamage);

    BattleObject *tempAttack = battleObj->AIDataPtr->TempAttackObjectPtr;
    u32 bumped = tempAttack->CurAnim + 1;
    tempAttack->CurAnim = bumped;

    SoundQueueFlags sound = play_sound_effect(STRIKE_HIT_SOUND, child.y);

    attackVars->StepAndInitFlag = AI_ATTACK_STEP_START;

    /* The carry and overflow left by the sound call are those of its final addition. */
    u32 sum = sound.lhs + sound.rhs;
    bool carry = sum < sound.lhs;
    bool overflow = ((~(sound.lhs ^ sound.rhs) & (sound.lhs ^ sum)) >> 31) != 0;
    u32 flagsLhs;
    u32 flagsRhs;
    late_path_flag_operands(carry, overflow, &flagsLhs, &flagsRhs);

    return (StrikeStepResult_ai_stepDelayedAttackStrike){
        AI_ATTACK_STEP_START,  bumped,   child.y, child.z, callerValue, callerExtra,
        (uintptr_t)attackVars, flagsLhs, flagsRhs};
}

Next ai_stepDelayedAttackStrike(void) {
    StrikeStepResult_ai_stepDelayedAttackStrike res =
        strike_step(G(BattleObject, R5), G(AIAttackVars, R7), R1, R2, R3, R4, R6);
    /* All output registers are written in one expression to keep the adapter thin. */
    R0 = res.r0, R1 = res.r1, R2 = res.r2, R3 = res.r3, R4 = res.r4, R6 = res.r6, R7 = res.r7;
    SET_FLAGS_CMP(res.flagsA, res.flagsB);
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackTimedElementSwitch ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* The timer value left by this tick, and the values left by leaving the attack
 * state (the incoming ones while the attack is still running). */
typedef struct {
    u32 timer;
    ExitAttackResult exit;
} AttackTimerTick;

/* battle_aiAttackTimedElementSwitch (080ED118): arms the attack element switch timer
 * and counts it down. When the timer runs out, it detaches the temp attack object
 * and exits the attack state. */
static AttackTimerTick run_attack_timer_battle_aiAttackTimedElementSwitch(BattleObject *battle_object,
                                                                          AIAttackVars *attack_vars,
                                                                          ExitAttackResult incoming) {
    /* First tick of the attack: start the timer and switch to element 4. */
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_CHARGE_FIRE;
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Count down. The timer goes negative only when it was already 0. */
    s32 timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;
    if (timer >= 0) {
        return (AttackTimerTick){timer, incoming};
    }

    /* Timer expired: clear the references and leave the attack state. */
    battle_object->RelatedObject1Ptr = NULL;
    AIData *ai_data = battle_object->AIDataPtr;
    ai_data->TempAttackObjectPtr = NULL;
    return (AttackTimerTick){0, exit_attack_state_object_exitAttackState(battle_object)};
}

/* Ticks the element switch timer for other attack handlers.
 * Returns the timer value after the decrement, or 0 once the attack has ended. */
u32 tick_attack_timer_battle_aiAttackTimedElementSwitch(BattleObject *battleObj, AIAttackVars *attackVars) {
    return run_attack_timer_battle_aiAttackTimedElementSwitch(battleObj, attackVars, (ExitAttackResult){0}).timer;
}

/* Thin adapter. While the timer runs, the second and fourth outputs keep their
 * incoming values; on expiry they are what leaving the attack state produced. */
Next battle_aiAttackTimedElementSwitch(void) {
    AttackTimerTick tick = run_attack_timer_battle_aiAttackTimedElementSwitch(
        G(BattleObject, R5), G(AIAttackVars, R7),
        (ExitAttackResult){.ai_or_collision_data = R1, .keep_mask = 0xFFFFFFFF});
    R1 = tick.exit.ai_or_collision_data;
    R3 = (R3 & tick.exit.keep_mask) | tick.exit.ai_data;
    RETURN_TO_CALLER();
}

/* ── ai_attack_dispatch_80ED13E ── */
SnakeArmRegs snake_arm_attack_update(u32 step_value, BattleObject *obj, AIAttackVars *ai);

/* Byte offsets of the handlers in the attack-type jump table. */
enum { ATTACK_TYPE_SNAKE_ARM = 0 };

/* Run the AI handler for this attack's type, chosen by the byte in the attack
  * variables. The step value is handed on to the handler. */
static SnakeArmRegs ai_attack_dispatch_sub_80ED13E(u32 step_value, BattleObject *obj, AIAttackVars *ai_vars) {
    SnakeArmRegs result = {0};

    switch (ai_vars->AttackStep) {
    case ATTACK_TYPE_SNAKE_ARM:
        result = snake_arm_attack_update(step_value, obj, ai_vars);
        break;
    default: /* past the end of the jump table: out of domain */
        break;
    }
    return result;
}

/* ai_attack_dispatch_80ED13E(r5 = battle object, r7 = AI attack variables, r3 = step value) -> r1, r3 */
Next ai_attack_dispatch_80ED13E(void) {
    SnakeArmRegs out = ai_attack_dispatch_sub_80ED13E(R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = out.last_value;
    R3 = out.step_value;
    RETURN_TO_CALLER();
}

/* ── battle_object_aiSnakeArmUpdate_80ED154 ── */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_battle_object_aiSnakeArmUpdate_80ED154(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
/* generated wrapper: object_setAnimation calls its typed function set_object_animation_object_setAnimation directly (C values, no guest registers) */
static inline u32 call_object_setAnimation_battle_object_aiSnakeArmUpdate_80ED154(u32 animation, BattleObject *object) {
    return set_object_animation_object_setAnimation(object, animation).animCopyMarker;
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_object_aiSnakeArmUpdate_80ED154(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
/* generated wrapper: object_clearFlag calls its typed function clear_object_flags directly (C values, no guest registers) */
static inline void call_object_clearFlag_battle_object_aiSnakeArmUpdate_80ED154(u32 clear_mask, BattleObject *object) {
    clear_object_flags(clear_mask, object);
}

ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b);
SpawnedBattleObject spawn_linked_battle_object(u32 x, u32 y, u32 z, u32 params, BattleObject *owner, u32 *link_slot);
u32 set_anim_if_alliance_matches(u32 anim, BattleObject *battleObject);
SpawnInitResult spawn_and_initialize(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, BattleObject *arg5, u32 damage);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpawnInitResult_battle_SpawnAndInitObjectType3_80C4FFE spawn_and_init_type3(u32 panel_x, u32 panel_y, u32 element,
                                                                            u32 spawn_z, u32 spawn_params,
                                                                            BattleObject *related_object,
                                                                            u32 damage_counter_disabler);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    ARM_ATTACHMENT_POSE = 6,     /* attachment slot looked up for the arm */
    VARIANT_LAST_PROJECTILE = 2, /* variants up to this one strike with object type 0x2F */
    VARIANT_NO_STRIKE = 3,
    VARIANT_TYPE3_STRIKE = 4,
    SHIFT_WIDTH_LIMIT = 32,     /* a register shift this large gives 0 on the GBA */
    COLLISION_BLOCKED_FLAG = 2, /* bit of FlagsFromCollision that releases the arm */
    STRIKE_ELEMENT = 2,
    PROJECTILE_STRIKE_HEIGHT = 0x10,
    TYPE3_STRIKE_HEIGHT = 0x14,
    TYPE3_STRIKE_PARAMS = 6,
    ARM_STRIKE_SOUND = 0xC5
};

/* Per-frame step of the SnakeArm attack of the battle object obj, with its attack variables ai.
 * The first call spawns the arm; later calls strike the front panel at most once and count
 * up until the attack's duration has passed. */
SnakeArmRegs snake_arm_attack_update(u32 step_value, BattleObject *obj, AIAttackVars *ai) {
    SnakeArmRegs out;
    u32 step_result = step_value; /* updated by the spawn and strike steps */
    u32 variant, step_timer, duration;

    if (ai->StepInitialized == 0) {
        /* Attack just started: spawn the arm object and set up the attack state. */
        ArmPosition_getBattleArmPositionMaybe_8018810 arm =
            get_battle_arm_position(obj->NameID, ARM_ATTACHMENT_POSE, obj->Alliance, obj->DirectionFlip);
        SpawnedBattleObject spawned = spawn_linked_battle_object(
            arm.x << 16, 0, arm.y << 16, ai->BoostTimerAndStepIndexes, obj, (u32 *)&obj->RelatedObject1Ptr);
        u32 animation;
        u32 anim_result;

        call_object_setFlag1_battle_object_aiSnakeArmUpdate_80ED154(OBJECT_FLAGS_GUARD, obj);
        call_object_setFlag1_battle_object_aiSnakeArmUpdate_80ED154(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, obj);
        animation = call_object_setAnimation_battle_object_aiSnakeArmUpdate_80ED154(0, obj);
        anim_result = set_anim_if_alliance_matches(animation, obj);

        ai->ScratchVarWord = 0;
        ai->StepInitialized = AI_STEP_INITIALIZED;
        ai->StepTimer = 0;

        out.last_value = anim_result;
        out.step_value = spawned.z_or_pool_end;

        return out;
    }

    /* Attack in progress. */
    variant = ai->AttackVariant;
    if (variant != VARIANT_NO_STRIKE) {
        CollisionData *collision = obj->CollisionDataPtr;
        u32 direction = obj->DirectionFlip;
        u32 direction_bit = (direction >= SHIFT_WIDTH_LIMIT) ? 0 : (1u << direction);

        if ((direction_bit & collision->HitFlipMask) != 0) {
            if ((collision->FlagsFromCollision & COLLISION_BLOCKED_FLAG) != 0) {
                /* Blocked: detach from the target and clear the attack flag. */
                obj->RelatedObject1Ptr = NULL;
                obj->AIDataPtr->TempAttackObjectPtr = NULL;
                call_object_clearFlag_battle_object_aiSnakeArmUpdate_80ED154(1, obj);
            } else if (ai->ScratchVarWord == 0) {
                u32 facing, panel_column, panel_row, damage;

                /* Strike once per attack. */
                ai->ScratchVarWord = 1;
                facing = call_object_getFrontDirection_battle_object_aiSnakeArmUpdate_80ED154(obj);
                panel_column = facing + obj->PanelX;
                panel_row = obj->PanelY;
                damage = ai->DamageAndExtraDamage + ai->AttackBoost;
                step_result = 0;

                if (variant <= VARIANT_LAST_PROJECTILE) {
                    SpawnInitResult shot = spawn_and_initialize(panel_column, panel_row, STRIKE_ELEMENT,
                                                                PROJECTILE_STRIKE_HEIGHT << 16, 0, obj, damage);

                    play_sound_effect(ARM_STRIKE_SOUND, shot.result_arg1);
                    obj = shot.result_arg5;
                    step_result = shot.result_arg2;
                } else if (variant == VARIANT_TYPE3_STRIKE) {
                    spawn_and_init_type3(panel_column, panel_row, STRIKE_ELEMENT, TYPE3_STRIKE_HEIGHT << 16,
                                         TYPE3_STRIKE_PARAMS, obj, damage);
                    step_result = STRIKE_ELEMENT;
                }
            }
        }
    }

    /* Advance the step timer. Once it passes AttackBoost2, the attack ends. */
    step_timer = ai->StepTimer + 1;
    ai->StepTimer = step_timer;
    duration = ai->AttackBoost2;
    if (step_timer <= duration) {
        out.last_value = duration;
        out.step_value = step_result;

        return out;
    }

    obj->RelatedObject1Ptr = NULL;
    obj->AIDataPtr->TempAttackObjectPtr = NULL;
    call_object_clearFlag_battle_object_aiSnakeArmUpdate_80ED154(1, obj);
    {
        ExitAttackResult exit_state = exit_attack_state_object_exitAttackState(obj);

        out.last_value = exit_state.ai_or_collision_data;
        out.step_value = (step_result & exit_state.keep_mask) | exit_state.ai_data;
    }
    return out;
}

Next battle_object_aiSnakeArmUpdate_80ED154(void) {
    SnakeArmRegs out = snake_arm_attack_update(R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = out.last_value;
    R3 = out.step_value;

    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitElementStep_80ED25C ── */
ColumnHitStep attack_step_spawn_column_hit(BattleObject *object, AIAttackVars *vars, u32 in_r1, u32 in_r2, u32 in_r3,
                                           u32 in_r4, u32 in_r6);
ExitAttackResult aiAttack_tickTimerAndExitWhenDone(BattleObject *object, AIAttackVars *attack);

/* Byte offsets of the step handlers in the table. */
enum { STEP_SPAWN_COLUMN_HIT = 0, STEP_WAIT_AND_EXIT = 4 };

/* Working values that a step handler may replace and that the caller gets back. */
typedef struct {
    ColumnHitStep handler; /* in the layout of the spawn step's result, for both steps */
    ExitAttackResult exit; /* masks and replacement values applied on top of the handler values */
    u32 attackVarsValue;
} ColumnHitAttackValues;

/* Run the current step of this attack: spawn the column hit, then count down and leave the attack.
 * The step's table offset is stored in the byte labelled AttackStep in the attack vars. */
static ColumnHitAttackValues run_column_hit_attack_step(BattleObject *object, AIAttackVars *attackVars,
                                                        u32 attackVarsAddress, u32 handlerArg, u32 battleStateValue,
                                                        u32 aiDataValue, u32 aiStateValue) {
    u32 stepOffset = attackVars->AttackStep;
    /* ROM table of step handler code addresses, indexed by byte offset; the handlers also receive the address. */
    u32 handlerAddress = off_80ED270[stepOffset / sizeof(*off_80ED270)];
    ColumnHitAttackValues values = {
        {0, handlerAddress, 0, battleStateValue, aiDataValue, aiStateValue, 0, 0}, {0}, attackVarsAddress};

    /* Unless the exit step runs, the handler values pass through unchanged (all mask bits set). */
    values.exit.goes_on = -1;
    values.exit.keep_mask = -1;

    switch (stepOffset) {
    case STEP_SPAWN_COLUMN_HIT:
        values.handler = attack_step_spawn_column_hit(object, attackVars, handlerAddress, handlerArg, battleStateValue,
                                                      aiDataValue, aiStateValue);
        break;
    case STEP_WAIT_AND_EXIT:
        values.exit = aiAttack_tickTimerAndExitWhenDone(object, attackVars);
        break;
    default:
        break; /* the table has only two entries */
    }
    return values;
}

/* aiAttack_dispatchHitElementStep_80ED25C(r5 = battle object, r7 = AI attack vars); results are those of the step handler */
Next aiAttack_dispatchHitElementStep_80ED25C(void) {
    ColumnHitAttackValues values =
        run_column_hit_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), R7, R2, R3, R4, R6);
    R1 = (values.handler.r1 & values.exit.goes_on) | values.exit.ai_or_collision_data;
    R3 = (values.handler.r3 & values.exit.keep_mask) | values.exit.ai_data;
    R4 = values.handler.r4;
    R6 = values.handler.r6;
    R7 = values.attackVarsValue;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepSpawnColumnHit ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
/* generated wrapper: object_setAnimation calls its typed function set_object_animation_object_setAnimation directly (C values, no guest registers) */
static inline void call_object_setAnimation_ai_attackStepSpawnColumnHit(u32 animation, BattleObject *object) {
    set_object_animation_object_setAnimation(object, animation);
}

DefaultCounterResult set_object_default_counter_time(BattleObject *object);

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
typedef struct {
    u32 collisionData;
    u32 flags;
} call_object_setFlag1_result_ai_attackStepSpawnColumnHit;
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline call_object_setFlag1_result_ai_attackStepSpawnColumnHit call_object_setFlag1_ai_attackStepSpawnColumnHit(
    u32 flagBits, BattleObject *object) {
    SetFlagResult result = object_set_flag1(flagBits, object);
    return (call_object_setFlag1_result_ai_attackStepSpawnColumnHit){(u32)(uintptr_t)result.collisionData,
                                                                     result.flags};
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_attackStepSpawnColumnHit(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

SpawnEffect34Result spawn_type3_object_34(u32 x, u32 y, u32 z, u32 spawn_arg3, u32 spawn_params, BattleObject *parent,
                                          u32 damage);
typedef struct {
    u32 x;
    u32 z;
    u32 z2;
} call_battleObject_spawnType3AndInit_80CA90E_result;
/* generated wrapper: battleObject_spawnType3AndInit_80CA90E calls its typed function spawn_type3_object_34 directly (C values, no guest registers) */
static inline call_battleObject_spawnType3AndInit_80CA90E_result call_battleObject_spawnType3AndInit_80CA90E(
    u32 x, u32 y, u32 z, u32 spawn_arg3, u32 spawn_params, BattleObject *parent, u32 damage) {
    SpawnEffect34Result result = spawn_type3_object_34(x, y, z, spawn_arg3, spawn_params, parent, damage);
    return (call_battleObject_spawnType3AndInit_80CA90E_result){result.x, z, result.z};
}

enum {
    COLUMN_HIT_ANIMATION = 0xC,  /* animation the attacker plays for this attack */
    ALLIANCE_COLUMN_SPACING = 5, /* distance between the two alliances' hit columns */
    THIRD_ROW_OFFSET = 2         /* last piece of the three-tall column */
};

/* Compare operand that, against 0, leaves all four condition flags clear. */
#define NO_FLAGS_COMPARE_OPERAND 0x80000001u

/* One frame of the column-hit attack step.
 * The last five arguments are the caller's values; they come back unchanged on paths
 * that do not replace them. The result lists, in order: the step count, three values
 * left over from the calls, the two preserved values, and the two operands of the
 * compare that reproduces the final condition flags. */
ColumnHitStep attack_step_spawn_column_hit(BattleObject *object, AIAttackVars *vars, u32 handler_address,
                                           u32 unchanged_flags, u32 battle_state_value, u32 ai_data_value,
                                           u32 ai_state_value) {
    u32 second_value = handler_address;
    u32 third_value = unchanged_flags;
    u32 fourth_value = battle_state_value;
    u32 timer;

    /* First frame of the attack: start the animation, set the counter and flag, arm the timer. */
    if (vars->StepInitialized == 0) {
        DefaultCounterResult counter;
        call_object_setFlag1_result_ai_attackStepSpawnColumnHit flag1;

        call_object_setAnimation_ai_attackStepSpawnColumnHit(COLUMN_HIT_ANIMATION, object);
        counter = set_object_default_counter_time(object);
        flag1 = call_object_setFlag1_ai_attackStepSpawnColumnHit(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);
        second_value = flag1.collisionData;
        third_value = flag1.flags;
        if (counter.collision_address != 0) { /* 0: the counter was not set */
            fourth_value = counter.collision_address;
        }

        vars->StepTimer = AI_ATTACK_STEP_TIMER_PERIODIC_RESET;
        vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* On the trigger step of the timer, spawn the column of hit pieces. */
    if (vars->StepTimer == AI_ATTACK_STEP_TIMER_PERIODIC_TRIGGER) {
        u32 column;
        u32 row;
        u32 damage;
        u32 init_flag;
        u32 boost2;
        call_battleObject_spawnType3AndInit_80CA90E_result spawn;

        /* Sub-step 0 uses the square in front of the object; otherwise the alliance's column. */
        if (vars->SubStepIndex == 0) {
            column = call_object_getFrontDirection_ai_attackStepSpawnColumnHit(object) + object->PanelX;
            row = object->PanelY;
        } else {
            column = object->Alliance * ALLIANCE_COLUMN_SPACING + 1;
            row = 1;
        }
        damage = vars->DamageAndExtraDamage + vars->AttackBoost;
        init_flag = vars->HitElementFlags;
        boost2 = vars->BoostTimerAndStepIndexes;

        spawn = call_battleObject_spawnType3AndInit_80CA90E(column, row, init_flag, 0, boost2, object, damage);
        /* The first spawn leaves the values that were passed to it. */
        second_value = row;
        third_value = init_flag;
        fourth_value = 0;

        /* The sub-step is read again after the spawn: a non-zero one adds the next two rows. */
        if (vars->SubStepIndex != 0) {
            spawn = call_battleObject_spawnType3AndInit_80CA90E(column, row + 1, init_flag, 0, boost2, object, damage);
            spawn = call_battleObject_spawnType3AndInit_80CA90E(column, row + THIRD_ROW_OFFSET, init_flag, 0, boost2,
                                                                object, damage);
            /* The last spawn's results remain. */
            second_value = spawn.x;
            third_value = spawn.z;
            fourth_value = spawn.z2;
        }
    }

    /* Count the step timer down. */
    timer = vars->StepTimer;
    vars->StepTimer = timer - 1;
    if (timer != 0) {
        /* The flags are those of timer - 1. */
        return (ColumnHitStep){timer - 1,     second_value,   third_value, fourth_value,
                               ai_data_value, ai_state_value, timer,       1};
    }

    /* It was already 0: restart the timer and arm the hit element. All flags end clear. */
    vars->StepTimer = AI_ATTACK_STEP_TIMER_PERIODIC_RESET;
    vars->StepAndInitFlag = AI_ATTACK_STEP_START;
    return (ColumnHitStep){AI_ATTACK_STEP_START, second_value,   third_value, fourth_value,
                           ai_data_value,        ai_state_value, 0,           NO_FLAGS_COMPARE_OPERAND};
}

/* ai_attackStepSpawnColumnHit: 080ED278-080ED2F8 THUMB.
 * Reads object (r5) and AI vars (r7), passes r1..r4 and r6 through, and returns r0..r3,
 * r4 and r6 (restored to their entry values, as the original's pop does) and N/Z/C/V.
 * The register writes are one comma-sequenced statement so the adapter stays within its
 * statement limit. */
Next ai_attackStepSpawnColumnHit(void) {
    ColumnHitStep res = attack_step_spawn_column_hit(G(BattleObject, R5), G(AIAttackVars, R7), R1, R2, R3, R4, R6);
    R0 = res.r0, R1 = res.r1, R2 = res.r2, R3 = res.r3, R4 = res.r4, R6 = res.r6;
    SET_FLAGS_CMP(res.flags_lhs, res.flags_rhs);
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitElementTick_80ED2F8 ── */
enum {
    /* byte offsets into the step table */
    STEP_SPAWN_FRONT_PANEL = 0,
    STEP_WAIT_AND_EXIT_aiAttack_dispatchHitElementTick_80ED2F8 = 4
};

typedef struct {
    u32 carried_value;    /* step handler address, unless the step replaced it */
    u32 spawn_z;          /* z carried through the step */
    u32 front_panel_mask; /* all ones when the front panel step ran, else 0 */
} AttackStepValues;

SpawnFrontPanelTickValues front_panel_tick(u32 carried_value, u32 sound_param, u32 carried_spawn_z,
                                           BattleObject *object, AIAttackVars *vars);
ExitAttackResult aiAttack_tickTimerAndExitWhenDone(BattleObject *object, AIAttackVars *attack);

/* Run the current step of this attack. The AttackStep byte of the attack vars
 * is used here as a byte offset into the step table. */
static AttackStepValues run_attack_step_sub_80ED2F8(BattleObject *object, AIAttackVars *attack_vars, u32 sound_param,
                                                    u32 spawn_z) {
    u32 step_offset = attack_vars->AttackStep;
    u32 handler = off_80ED30C[step_offset / sizeof(*off_80ED30C)]; /* Step handler jump table */
    AttackStepValues values = {handler, spawn_z, 0};

    switch (step_offset) {
    case STEP_SPAWN_FRONT_PANEL: {
        SpawnFrontPanelTickValues spawn = front_panel_tick(handler, sound_param, spawn_z, object, attack_vars);

        values.carried_value = spawn.callee_value;
        values.spawn_z = spawn.spawn_z;
        values.front_panel_mask = -1;
        break;
    }
    case STEP_WAIT_AND_EXIT_aiAttack_dispatchHitElementTick_80ED2F8: {
        ExitAttackResult exit_result = aiAttack_tickTimerAndExitWhenDone(object, attack_vars);

        values.carried_value = (handler & exit_result.goes_on) | exit_result.ai_or_collision_data;
        values.spawn_z = (spawn_z & exit_result.keep_mask) | exit_result.ai_data;
        break;
    }
    default: /* past the end of the step table: out of domain */
        break;
    }
    return values;
}

/* aiAttack_dispatchHitElementTick_80ED2F8(r5 = battle object, r7 = AI attack vars) -> r1, r3 as the step leaves them */
Next aiAttack_dispatchHitElementTick_80ED2F8(void) {
    u32 kept_params = R4, kept_damage = R6, kept_vars = R7;
    AttackStepValues values = run_attack_step_sub_80ED2F8(G(BattleObject, R5), G(AIAttackVars, R7), R2, R3);
    R1 = values.carried_value;
    R3 = values.spawn_z;
    R4 = kept_params;
    R6 = (kept_damage & values.front_panel_mask) | (R6 & ~values.front_panel_mask);
    R7 = (kept_vars & values.front_panel_mask) | (R7 & ~values.front_panel_mask);
    RETURN_TO_CALLER();
}

/* ── ai_attackSpawnFrontPanelTick ── */
/* Front-panel attack AI tick (080ED314).
 * First tick: start the attack animation and sound, set the counter time and flag,
 * and arm the step timer. Each tick counts the timer down. At the spawn step the
 * attack creates its child object on the panel in front of the attacker. When the
 * timer runs out it re-arms and marks the hit element.
 */

#define FRONT_PANEL_ANIM_ID      0x0C
#define FRONT_PANEL_START_SFX    0xD8
#define FRONT_PANEL_SPAWN_SFX    0xB4
#define FRONT_PANEL_SPAWN_STEP   0x0D
#define FRONT_PANEL_TIMER_ARMED  0x0F
#define FRONT_PANEL_ELEMENT_MARK 0x04

SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
DefaultCounterResult set_object_default_counter_time(BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
FrontDirection front_direction_of(BattleObject *obj);
SpawnType3Object42Result spawn_type3_object_42(u32 x, u32 y, u32 z, u32 spawn_extra, u32 params, BattleObject *parent,
                                               u32 damage);

/* Values the tick's callees leave behind for the caller. */

SpawnFrontPanelTickValues front_panel_tick(u32 carried_value, u32 sound_param, u32 carried_spawn_z,
                                           BattleObject *object, AIAttackVars *vars) {
    SpawnFrontPanelTickValues values = {carried_value, carried_spawn_z};

    if (vars->StepInitialized == 0) {
        /* First tick: start the attack. */
        set_object_animation_object_setAnimation(object, FRONT_PANEL_ANIM_ID);
        play_sound_effect(FRONT_PANEL_START_SFX, sound_param);
        set_object_default_counter_time(object);
        SetFlagResult flagged = object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);
        values.callee_value = (uintptr_t)flagged.collisionData;
        vars->StepTimer = FRONT_PANEL_TIMER_ARMED;
        vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    if (vars->StepTimer == FRONT_PANEL_SPAWN_STEP) {
        /* Spawn the child object on the panel in front of the attacker. */
        u32 facing = front_direction_of(object).facing_multiplier;
        u32 panel_x = facing + object->PanelX;
        u32 panel_y = object->PanelY;
        u32 damage = vars->DamageAndExtraDamage + vars->AttackBoost;
        u32 hit_flags = vars->HitElementFlags;
        u32 boost_params = vars->BoostTimerAndStepIndexes;
        SpawnType3Object42Result spawned =
            spawn_type3_object_42(panel_x, panel_y, hit_flags, 0, boost_params, object, damage);
        values.callee_value = spawned.first_result;
        values.spawn_z = spawned.z;
        play_sound_effect(FRONT_PANEL_SPAWN_SFX, spawned.y);
    }

    /* Count the step timer down. */
    s32 timer = vars->StepTimer - 1;
    vars->StepTimer = timer;

    if (timer < 0) {
        /* Timer ran out: re-arm it and mark the hit element. */
        vars->StepTimer = FRONT_PANEL_TIMER_ARMED;
        vars->StepAndInitFlag = FRONT_PANEL_ELEMENT_MARK;
    }

    return values;
}

Next ai_attackSpawnFrontPanelTick(void) {
    u32 kept_params = R4, kept_damage = R6, kept_vars = R7;
    SpawnFrontPanelTickValues values = front_panel_tick(R1, R2, R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = values.callee_value;
    R3 = values.spawn_z;
    R4 = kept_params;
    R6 = kept_damage;
    R7 = kept_vars;
    RETURN_TO_CALLER();
}

/* ── battle_elementHitDispatcher ── */
void ai_attack_step_tick_aiAttackStepTick_80ED394(AIAttackVars *attack, BattleObject *attacker, u32 launch_context,
                                                  u32 caller_value, u32 *actor_type_or_mask, u32 *collision_address,
                                                  u32 *total_damage);
LaunchStep launch_attack_step(AIAttackVars *attack_vars, BattleObject *battle_object, u32 actor_type_or_mask,
                              u32 launch_context, u32 saved_value, u32 total_damage);
ExitAttackResult run_attackSpawnTimedTempObject(BattleObject *object, AIAttackVars *vars, u32 carried_value);

/* The steps of the attack: byte offsets into off_80ED388 (aiAttackStepTick_80ED394,
 * aiAttack_launchAttackStep_80ED3B6, ai_attackSpawnTimedTempObject) */
enum { LAUNCH_STEP_WAIT = 0, LAUNCH_STEP_LAUNCH = 4, LAUNCH_STEP_EXIT = 8 };

/* Run the current step of the attack; spawn_z is the height at which the launch spawns its object. Returns what the step
 * leaves for the caller; rest: what was there before. */
static AttackStepRest element_hit_dispatch(BattleObject *object, AIAttackVars *attack, u32 spawn_z,
                                           AttackStepRest rest) {
    rest.value = launch_attack_steps[attack->AttackStep / sizeof(*launch_attack_steps)]; /* the address of the step */
    switch (attack->AttackStep) {
    case LAUNCH_STEP_WAIT:
        ai_attack_step_tick_aiAttackStepTick_80ED394(attack, object, spawn_z, 0, &rest.value, &rest.detail,
                                                     &rest.damage);
        break;
    case LAUNCH_STEP_LAUNCH: {
        LaunchStep launch = launch_attack_step(attack, object, rest.value, spawn_z, 0, rest.damage);
        rest.value = launch.actor_type_or_mask;
        rest.detail = launch.collision_address;
        rest.damage = launch.total_damage;
        break;
    }
    case LAUNCH_STEP_EXIT: {
        ExitAttackResult exit = run_attackSpawnTimedTempObject(object, attack, rest.value);
        rest.value = exit.ai_or_collision_data;
        rest.detail = (rest.detail & exit.keep_mask) | exit.ai_data;
        break;
    }
    default: /* no such step in the table */
        break;
    }
    return rest;
}

/* battle_elementHitDispatcher(r3 = spawn height, r5 = battle object, r7 = AI attack vars) */
Next battle_elementHitDispatcher(void) {
    AttackStepRest rest = {R1, R3, R4, R6};
    rest = element_hit_dispatch(G(BattleObject, R5), G(AIAttackVars, R7), R3, rest);
    R1 = rest.value;
    R3 = rest.detail;
    R4 = rest.boost;
    R6 = rest.damage;
    RETURN_TO_CALLER();
}

/* ── aiAttackStepTick_80ED394 ── */
/* AI attack step handler. Each tick it counts the attack's step timer down.
 * On the very first tick (attack element still 0) it seeds the timer with
 * the intro wait and arms the element. When the countdown expires it stores
 * the attack step and hands control to the attack's launch routine. */
enum {
    EXPIRED_ATTACK_STEP_aiAttackStepTick_80ED394 = 4 /* attack step armed when the step timer runs out */
};

LaunchStep launch_attack_step(AIAttackVars *attack_vars, BattleObject *battle_object, u32 actor_type_or_mask,
                              u32 launch_context, u32 saved_value, u32 total_damage);

/* actor_type_or_mask is set from the last update_ai_attack call; it stays as it is when there is none.
 * collision_address is set from the last launch_attack_step call; it stays as it is when there is none.
 * total_damage is set from the last launch_attack_step call; it stays as it is when there is none. */
void ai_attack_step_tick_aiAttackStepTick_80ED394(AIAttackVars *attack, BattleObject *attacker, u32 launch_context,
                                                  u32 caller_value, u32 *actor_type_or_mask, u32 *collision_address,
                                                  u32 *total_damage) {
    /* Arm a freshly selected attack: set the countdown and attack element. */
    if (attack->StepInitialized == 0) {
        attack->StepTimer = AI_ATTACK_STEP_TIMER_INTRO_WAIT;
        attack->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Count the step timer down; while it is still positive, wait.
     * The count is signed, so an already-zero timer reads as negative. */
    s32 remaining = attack->StepTimer - 1;
    attack->StepTimer = remaining;
    if (remaining > 0) {
        return;
    }

    /* Timer expired: record the attack step and run the attack.
     * The original stores the attack step as 16 bits, so the attack element
     * byte that follows it is cleared. */
    attack->AttackStep = EXPIRED_ATTACK_STEP_aiAttackStepTick_80ED394;
    attack->StepInitialized = 0;
    LaunchStep launch_step =
        launch_attack_step(attack, attacker, *actor_type_or_mask, launch_context, caller_value, *total_damage);
    *total_damage = launch_step.total_damage;
    *collision_address = launch_step.collision_address;
    *actor_type_or_mask = launch_step.actor_type_or_mask;
}

/* Thin adapter: the values the caller keeps across the step are put back after it. */
Next aiAttackStepTick_80ED394(void) {
    u32 caller_value = R4;
    u32 attack_vars = R7;
    ai_attack_step_tick_aiAttackStepTick_80ED394(G(AIAttackVars, R7), G(BattleObject, R5), R3, R4, &R1, &R3, &R6);
    R4 = caller_value;
    R7 = attack_vars;
    RETURN_TO_CALLER();
}

/* ── aiAttack_launchAttackStep_80ED3B6 ── */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);
SpawnedBattleObject spawn_linked_type71(u32 x, u32 element, u32 z, u32 params, BattleObject *related_object,
                                        u32 damage_disabler, u32 *back_reference);
CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    ATTACK_LAUNCH_ANIMATION = 0xA,
    TEMP_ATTACK_PARAMS_aiAttack_launchAttackStep_80ED3B6 = (1 << 8) + 0x20,
    LINKED_OBJECT_Z_aiAttack_launchAttackStep_80ED3B6 = 0x10 << 16,
    LAUNCH_EXTRA_FRAMES = 0xA,
    ATTACK_LAUNCH_SOUND = 0xF0
};

/* What one tick of the launch step hands back to its caller. The values after the first
 * come from the launch on its first tick, and are the ones passed in on later ticks. */

/* Battle-object AI attack step that launches an attack.
 * On the first tick (StepInitialized == 0) it flags and animates the attacker, spawns the attack
 * objects, resets the counter time, plays the launch sound and marks the step as started.
 * Every tick it counts the step timer down and moves to the next step once the timer runs out. */
LaunchStep launch_attack_step(AIAttackVars *attack_vars, BattleObject *battle_object, u32 actor_type_or_mask,
                              u32 launch_context, u32 saved_value, u32 total_damage) {
    LaunchStep step = {{saved_value, (uintptr_t)attack_vars}, actor_type_or_mask, launch_context, total_damage};

    if (attack_vars->StepInitialized == 0) {
        /* Start the attack: flag the object, set its animation, spawn the temporary attack object. */
        SetFlagResult flag = object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, battle_object);
        SetAnimationResult anim = set_object_animation_object_setAnimation(battle_object, ATTACK_LAUNCH_ANIMATION);

        u32 variant = attack_vars->AttackVariant;
        AIData *ai_data = battle_object->AIDataPtr;
        u32 spawn_z = launch_context;
        SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 temp_attack = spawn_linked_temp_attack(
            anim.nameId, flag.flags, launch_context, TEMP_ATTACK_PARAMS_aiAttack_launchAttackStep_80ED3B6,
            battle_object, (u32 *)&ai_data->TempAttackObjectPtr, variant, &spawn_z);

        /* Spawn the linked attack object, with the attack boost added to the damage. */
        u32 element = attack_vars->HitElementFlags;
        u32 attack_boost2 = attack_vars->BoostTimerAndStepIndexes;
        step.total_damage = attack_vars->DamageAndExtraDamage + attack_vars->AttackBoost;
        SpawnedBattleObject linked = spawn_linked_type71(
            temp_attack.active_flags_or_incoming_value, element, LINKED_OBJECT_Z_aiAttack_launchAttackStep_80ED3B6,
            attack_boost2, battle_object, step.total_damage, (u32 *)&battle_object->RelatedObject1Ptr);

        /* Set the counter time and start the step timer from the attack's cycle count. */
        CounterResult counter = reset_counter_time(battle_object, linked.z_or_pool_end);
        step.actor_type_or_mask = counter.actor_type_or_mask;
        step.collision_address = counter.collision_address;
        attack_vars->StepTimer = attack_vars->TimerOrCycles + LAUNCH_EXTRA_FRAMES;

        play_sound_effect(ATTACK_LAUNCH_SOUND, (uintptr_t)counter.ai_data);

        /* Mark the attack as started so the next ticks skip this block. */
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Count the step timer down; when it runs out, move the attack to the next step. */
    s32 step_timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = step_timer;
    if (step_timer <= 0) {
        attack_vars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
    }

    return step;
}

AttackRestore update_ai_attack(AIAttackVars *attack_vars, BattleObject *battle_object, u32 launch_context,
                               u32 saved_value) {
    return launch_attack_step(attack_vars, battle_object, 0, launch_context, saved_value, 0).restore;
}

/* aiAttack_launchAttackStep_80ED3B6: r7 = attack vars, r5 = battle object, r3 = spawn Z / collision address */
Next aiAttack_launchAttackStep_80ED3B6(void) {
    LaunchStep step = launch_attack_step(G(AIAttackVars, R7), G(BattleObject, R5), R1, R3, R4, R6);
    R1 = step.actor_type_or_mask;
    R3 = step.collision_address;
    R6 = step.total_damage;
    RETURN_TO_CALLER();
}

/* ── ai_attackSpawnTimedTempObject ── */
u32 battle_set_object_anim(BattleObject *object, u32 anim);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    TEMP_ATTACK_OBJECT_ANIM = 0,      /* animation the temp object is started on */
    TEMP_ATTACK_OBJECT_FLAG = 1 << 22 /* object flag dropped when the temp object is torn down */
};

/* keep_mask of an exit result that leaves the caller's values in place */
#define KEEP_PREVIOUS_VALUES 0xFFFFFFFF

/* AI attack step: drive the temporary attack object spawned by an AI attack.
 *
 * While the attack element in the variable block is still zero, the temp
 * attack object's animation is (re)started, the step timer is armed (10 steps)
 * and the attack element moves to its countdown phase (4). Every call also
 * decrements the timer; once it reaches zero the attack is torn down: the
 * temp-object flag is cleared, the temp object reference is dropped from both
 * the battle object and the AI data, and the object leaves its attack state.
 *
 * The result has the form of the attack-state exit's result. While the timer
 * is still running it keeps the fourth value as it was and hands on
 * carried_value, or the animation call's result if the object was started. */
ExitAttackResult run_attackSpawnTimedTempObject(BattleObject *object, AIAttackVars *vars, u32 carried_value) {
    if (vars->StepInitialized == 0) {
        carried_value = battle_set_object_anim(object->AIDataPtr->TempAttackObjectPtr, TEMP_ATTACK_OBJECT_ANIM);
        vars->StepTimer = AI_ATTACK_STEP_TIMER_INTRO_WAIT;
        vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    s32 remaining = vars->StepTimer - 1;
    vars->StepTimer = remaining;
    if (remaining > 0) { /* still counting down */
        ExitAttackResult still_running = {carried_value, 0, KEEP_PREVIOUS_VALUES, 0, 0};
        return still_running;
    }

    clear_object_flags(TEMP_ATTACK_OBJECT_FLAG, object);
    object->RelatedObject1Ptr = NULL;
    object->AIDataPtr->TempAttackObjectPtr = NULL;
    return exit_attack_state_object_exitAttackState(object);
}

Next ai_attackSpawnTimedTempObject(void) {
    ExitAttackResult result = run_attackSpawnTimedTempObject(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    R1 = result.ai_or_collision_data;
    R3 = (R3 & result.keep_mask) | result.ai_data;
    RETURN_TO_CALLER();
}

/* ── tornadoAiAttack_80ED454 ── */

/* the handlers of off_80ED468 (typed functions, called directly) */
StrikeStepResult_ai_strikeTwoFrontPanels strike_two_front_panels(BattleObject *battle_object, AIAttackVars *attack_vars,
                                                                 u32 r1_on_entry, u32 *collision_address);
ExitAttackResult release_attack_phase(u32 loweredAnim, BattleObject *obj, AIAttackVars *attack);

/* Selectors of off_80ED468 (a byte offset; the ROM words, in order: 0x080ed471, 0x080ed52d). */
enum {
    RUN_AI_STRIKE_TWO_FRONT_PANELS = 0,
    RUN_AI_ATTACK_RELEASE_PHASE = 4,
};

/* Tornado attack AI: dispatch to the current phase of the attack
 * (0 = strike the two front panels, 4 = release). The phase is kept in the
 * AttackStep byte and is used directly as a byte offset into the table. */
static void tornado_ai_attack(const struct AIAttackVars *attack_vars, BattleObject *object,
                              AIAttackVars *attack_vars_in, u32 *last_value, u32 *last_address) {
    u32 phase = attack_vars->AttackStep;

    *last_value =
        off_80ED468[phase / sizeof(*off_80ED468)]; /* the original enters the handler with this in the register */
    switch (phase) {
    case RUN_AI_STRIKE_TWO_FRONT_PANELS: {
        StrikeStepResult_ai_strikeTwoFrontPanels res =
            strike_two_front_panels(object, attack_vars_in, *last_value, last_address);
        *last_value = res.last_value;
        break;
    }
    case RUN_AI_ATTACK_RELEASE_PHASE: {
        ExitAttackResult result = release_attack_phase(*last_value, object, attack_vars_in);
        *last_value = result.ai_or_collision_data;
        *last_address = (*last_address & result.keep_mask) | result.ai_data;
        break;
    }
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b550) */
        break;
    }
}

/* tornadoAiAttack_80ED454(r7 = AI attack vars) */
Next tornadoAiAttack_80ED454(void) {
    u32 saved_r4 = R4, saved_r7 = R7, saved_r6 = R6;
    tornado_ai_attack(G(struct AIAttackVars, R7), G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3);
    R4 = saved_r4;
    R7 = saved_r7;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_strikeTwoFrontPanels ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
FrontDirection front_direction_of(BattleObject *obj);
void spawn_object31(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4, BattleObject *parent,
                    u32 damage);
u32 count_active_navi_bonuses(BattleObject *battle_object);
u32 spawn_area_panels(u32 panel_x, u32 panel_y, u32 element, u32 spawn_arg3, BattleObject *caster, s32 size,
                      u32 damage);
ByteRowLookup get_byte_in_row(u32 row, u32 index);
u32 spawn_effect_pattern(u32 baseX, u32 baseY, u32 element, u32 spawnArg3, BattleObject *parent, s32 pattern,
                         u32 damage);
CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);

/* ai_strikeTwoFrontPanels (080ED470): one step of the two-panel strike.
 * Step 0 (StepInitialized == 0) starts the attack. When StepTimer reads
 * STRIKE_AT_TIMER the panel attack is fired. Every step counts StepTimer
 * down; when it runs out, the attack step is set back to its start value. */

enum {
    STRIKE_ANIMATION = 0x0A,
    STRIKE_TIMER_FRAMES_ai_strikeTwoFrontPanels = 0x2A,
    STRIKE_AT_TIMER = 0x20,
    STRIKE_DISTANCE_PANELS = 2,
    VARIANT_AREA_PANELS = 2,
    VARIANT_EFFECT_PATTERN = 3,
    TEMP_ATTACK_PARAMS_ai_strikeTwoFrontPanels = 0x21,
    TEMP_ATTACK_PARAMS_UPGRADED = 0x22,
    TEMP_ATTACK_TOP_TIER_BIT = 1u << 24,
    EFFECT_PATTERN_COLUMN = 3
};

typedef struct {
    u32 value;                     /* frames left, or the attack step start value once the timer ran out */
    u32 collision_or_strike_count; /* collision data address after the start, strike count after firing, else as passed in */
    u32 spawn_z_or_element;        /* word left behind by the last spawn, else as passed in */
    u32 step_timer;                /* StepTimer before this step's countdown */
} StrikeOutcome;

/* Start step: play the animation, spawn the temp attack object, flag the
 * battle object, and arm the attack. Returns the address of the flagged
 * collision data. */
static u32 strike_begin(BattleObject *battle_object, AIAttackVars *attack_vars, u32 *spawn_z_or_element) {
    u32 tier_bonus = 0; /* the hardest variant adds a top bit to the spawn parameters */
    u32 spawn_base = TEMP_ATTACK_PARAMS_ai_strikeTwoFrontPanels;
    u32 variant;
    AIData *ai_data;
    CounterResult counter;
    SetFlagResult flagged;

    set_object_animation_object_setAnimation(battle_object, STRIKE_ANIMATION);
    counter = reset_counter_time(battle_object, *spawn_z_or_element);

    variant = attack_vars->AttackVariant;
    if (variant == VARIANT_AREA_PANELS) {
        spawn_base = TEMP_ATTACK_PARAMS_UPGRADED;
    } else if (variant == VARIANT_EFFECT_PATTERN) {
        tier_bonus = TEMP_ATTACK_TOP_TIER_BIT;
        spawn_base = TEMP_ATTACK_PARAMS_UPGRADED;
    }

    ai_data = battle_object->AIDataPtr;
    *spawn_z_or_element = counter.collision_address;
    spawn_linked_temp_attack(variant, (uintptr_t)counter.ai_data, counter.collision_address, spawn_base + tier_bonus,
                             battle_object, (u32 *)&ai_data->TempAttackObjectPtr, tier_bonus, spawn_z_or_element);

    flagged = object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, battle_object);
    attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    attack_vars->StepTimer = STRIKE_TIMER_FRAMES_ai_strikeTwoFrontPanels;
    return (uintptr_t)flagged.collisionData;
}

/* Fire step: aim at the panel two ahead, spawn the panel attack for the
 * current variant, then bump a counter byte in the temp attack object.
 * Returns the new counter. */
static u32 strike_fire(BattleObject *battle_object, AIAttackVars *attack_vars, u32 *spawn_z_or_element) {
    u32 facing = front_direction_of(battle_object).facing_multiplier;
    u32 target_x = facing * STRIKE_DISTANCE_PANELS + battle_object->PanelX;
    u32 panel_y = battle_object->PanelY;
    u32 damage = attack_vars->DamageAndExtraDamage + attack_vars->AttackBoost;
    u32 element = attack_vars->HitElementFlags;
    u32 boost2 = attack_vars->BoostTimerAndStepIndexes;
    u32 variant = attack_vars->AttackVariant;
    BattleObject *temp_obj;
    u32 strike_count;

    if (variant == VARIANT_AREA_PANELS) {
        /* Area panels; the navi bonus count picks the area size. */
        u32 bonus_count = count_active_navi_bonuses(battle_object);
        *spawn_z_or_element = spawn_area_panels(target_x, panel_y, element, 0, battle_object, bonus_count, damage);
    } else if (variant == VARIANT_EFFECT_PATTERN) {
        u32 pattern = get_byte_in_row(battle_object->Alliance, EFFECT_PATTERN_COLUMN).byte_value;
        *spawn_z_or_element = spawn_effect_pattern(target_x, panel_y, element, 0, battle_object, pattern, damage);
    } else {
        spawn_object31(target_x, panel_y, element, 0, boost2, battle_object, damage);
        *spawn_z_or_element = element;
    }

    temp_obj = battle_object->AIDataPtr->TempAttackObjectPtr;
    strike_count = temp_obj->CurAnim + 1;
    temp_obj->CurAnim = strike_count;
    return strike_count;
}

/* One step of the strike. The carried value and the spawn leftover only change
 * on the start and fire steps, so otherwise they pass through. */
static StrikeOutcome run_two_panel_strike(BattleObject *battle_object, AIAttackVars *attack_vars,
                                          u32 collision_or_strike_count, u32 spawn_z_or_element) {
    StrikeOutcome out;
    u32 timer;

    out.collision_or_strike_count = collision_or_strike_count;
    out.spawn_z_or_element = spawn_z_or_element;
    if (attack_vars->StepInitialized == 0) {
        out.collision_or_strike_count = strike_begin(battle_object, attack_vars, &out.spawn_z_or_element);
    }
    if (attack_vars->StepTimer == STRIKE_AT_TIMER) {
        out.collision_or_strike_count = strike_fire(battle_object, attack_vars, &out.spawn_z_or_element);
    }

    /* Count down. The timer is a 16-bit value; it runs out when it was 1 or 0. */
    timer = attack_vars->StepTimer;
    attack_vars->StepTimer = timer - 1;
    out.step_timer = timer;
    if (timer > 1) {
        out.value = timer - 1;
    } else {
        out.value = AI_ATTACK_STEP_START;
        attack_vars->StepAndInitFlag = AI_ATTACK_STEP_START;
    }
    return out;
}

/* ai_strikeTwoFrontPanels(r5 = battle object, r7 = attack vars, r1, r3 as entered).
 * The saved registers are written back because callees may change them. */
StrikeStepResult_ai_strikeTwoFrontPanels strike_two_front_panels(BattleObject *battle_object, AIAttackVars *attack_vars,
                                                                 u32 collision_or_strike_count,
                                                                 u32 *collision_address) {
    StrikeOutcome out = run_two_panel_strike(battle_object, attack_vars, collision_or_strike_count, *collision_address);
    *collision_address = out.spawn_z_or_element;
    return (StrikeStepResult_ai_strikeTwoFrontPanels){out.value, out.collision_or_strike_count, out.step_timer};
}

Next ai_strikeTwoFrontPanels(void) {
    u32 object = R5, entry_r4 = R4, entry_r6 = R6, entry_r7 = R7;
    StrikeOutcome res = run_two_panel_strike(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    R0 = res.value, R1 = res.collision_or_strike_count, R3 = res.spawn_z_or_element;
    R4 = entry_r4, R5 = object, R6 = entry_r6, R7 = entry_r7;
    SET_FLAGS_CMP(res.step_timer, 1); /* C = timer != 0, V = 0 (the countdown's SUBS) */
    SET_FLAGS_NZ(res.value);          /* the last MOV/SUBS result sets N and Z */
    RETURN_TO_CALLER();
}

/* ── ai_attackReleasePhase ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

#define KEEP_HELD_VALUES 0xFFFFFFFF /* keep mask: the values held before the step stay */

/* ai_attackReleasePhase (0x080ED52C): on the first call, lower the temp attack object's
 * animation value by one and start the step timer. Each call counts the timer down. When
 * it runs out, detach the attack object and leave the attack state.
 * While waiting, the result carries the lowered value (or the one passed in) and keeps
 * what was held before; on exit it is what leaving the attack state returned. */

ExitAttackResult release_attack_phase(u32 loweredAnim, BattleObject *obj, AIAttackVars *attack) {
    /* First call: release the temp attack object and start the countdown. */
    if (attack->StepInitialized == 0) {
        BattleObject *attackObj = obj->AIDataPtr->TempAttackObjectPtr;

        loweredAnim = attackObj->CurAnim - 1;
        attackObj->CurAnim = loweredAnim;
        attack->StepTimer = AI_ATTACK_STEP_TIMER_TIMEOUT;
        attack->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Members in order: value, carry, keep mask, object flags, AI data. */
    ExitAttackResult result = {loweredAnim, 0, KEEP_HELD_VALUES, 0, 0};

    /* Count the step timer down. It has run out when it was already 0. */
    if (attack->StepTimer-- == 0) {
        /* Detach the attack object and leave the attack state. */
        obj->RelatedObject1Ptr = NULL;
        obj->AIDataPtr->TempAttackObjectPtr = NULL;
        result = exit_attack_state_object_exitAttackState(obj);
    }
    return result;
}

/* ai_attackReleasePhase(r1, r3, r5, r7) -> r1, r3 */
Next ai_attackReleasePhase(void) {
    ExitAttackResult result = release_attack_phase(R1, G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = result.ai_or_collision_data;
    R3 = (R3 & result.keep_mask) | result.ai_data;
    RETURN_TO_CALLER();
}

/* ── ai_attackRunSetupFireWaitStep_80ED55C ── */

/* the handlers of off_80ED570 (typed functions, called directly) */
u32 setup_t1_attack(BattleObject *battleObject, AIAttackVars *attackVars, u32 *collision_address, u32 *spawn_params);
AttackStepShot attack_step_fire(BattleObject *battleObject, AIAttackVars *attackVars, AttackStepShot shot);
ExitAttackResult attack_wait_temp_object(u32 passedValue, BattleObject *battleObj, AIAttackVars *attackVars);

/* Selectors of off_80ED570 (a byte offset; the ROM words, in order: 0x080ed57d, 0x080ed5bf, 0x080ed61d). */
enum {
    RUN_AI_ATTACK_SETUP_WITH_TEMP_OBJECT_80ED57C = 0,
    RUN_AI_ATTACK_STEP_FIRE = 4,
    RUN_AI_ATTACK_WAIT_TEMP_OBJECT = 8,
};

/* Dispatch the current step of this attack: ai_attackSetupWithTempObject_80ED57C, then ai_attackStepFire, then
 * ai_attackWaitTempObject. The step byte (named AttackStep in the disassembly) is
 * already a byte offset into the handler table. */
static void run_attack_step_sub_80ED55C(AIAttackVars *attack_vars, BattleObject *object, u32 *last_value,
                                        u32 *last_address, u32 *spawn_params, u32 *damage) {
    u32 step_offset = attack_vars->AttackStep;

    *last_value =
        off_80ED570[step_offset / sizeof(*off_80ED570)]; /* the original enters the handler with this in the register */
    switch (step_offset) {
    case RUN_AI_ATTACK_SETUP_WITH_TEMP_OBJECT_80ED57C: {
        u32 result = setup_t1_attack(object, attack_vars, last_address, spawn_params);
        *last_value = result;
        break;
    }
    case RUN_AI_ATTACK_STEP_FIRE: {
        AttackStepShot shot =
            attack_step_fire(object, attack_vars, (AttackStepShot){*last_value, *last_address, *spawn_params, *damage});
        *last_value = shot.targetColumn;
        *last_address = shot.spawnResult;
        *spawn_params = shot.spawnParams;
        *damage = shot.damage;
        break;
    }
    case RUN_AI_ATTACK_WAIT_TEMP_OBJECT: {
        ExitAttackResult result = attack_wait_temp_object(*last_value, object, attack_vars);
        *last_value = result.ai_or_collision_data;
        *last_address = (*last_address & result.keep_mask) | result.ai_data;
        break;
    }
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x200ab500) */
        break;
    }
}

/* ai_attackRunSetupFireWaitStep_80ED55C(r7 = AI attack vars) */
Next ai_attackRunSetupFireWaitStep_80ED55C(void) {
    u32 saved_r7 = R7;
    run_attack_step_sub_80ED55C(G(AIAttackVars, R7), G(BattleObject, R5), &R1, &R3, &R4, &R6);
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackSetupWithTempObject_80ED57C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    TEMP_ATTACK_SETUP_ANIMATION = 0xA,
    STRONG_ATTACK_VARIANT = 2,
    TEMP_ATTACK_PARAMS_ai_attackSetupWithTempObject_80ED57C = 0x23,
    STRONG_TEMP_ATTACK_PARAMS = 0x37
};

typedef struct {
    const u8 *chargeTable; /* the ROM table of charge cycles per attack variant */
    u32 spawnZ;            /* the Z value as the spawn leaves it */
    u32 attackParams;      /* the parameters the attack object was spawned with */
} SetupTempAttackResult;

/* Sets up the attack of a battle object: starts its animation and default counter time, spawns
 * the temporary attack object (stronger parameters for attack variant 2), flags the battle
 * object, and fills in the AI attack vars. */
static SetupTempAttackResult set_up_temp_attack(BattleObject *battleObject, AIAttackVars *attackVars,
                                                u32 previousCollisionAddress) {
    set_object_animation_object_setAnimation(battleObject, TEMP_ATTACK_SETUP_ANIMATION);
    CounterResult counter = reset_counter_time(battleObject, previousCollisionAddress);

    u8 variant = attackVars->AttackVariant;
    u32 attackParams = TEMP_ATTACK_PARAMS_ai_attackSetupWithTempObject_80ED57C;
    if (variant == STRONG_ATTACK_VARIANT) {
        attackParams = STRONG_TEMP_ATTACK_PARAMS;
    }

    /* The spawned object's pointer is stored in the AI data. */
    AIData *aiData = battleObject->AIDataPtr;
    u32 spawnZ = counter.collision_address;
    spawn_linked_temp_attack(counter.actor_type_or_mask, (uintptr_t)counter.ai_data, spawnZ, attackParams, battleObject,
                             (u32 *)&aiData->TempAttackObjectPtr, variant, &spawnZ);

    object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, battleObject);

    attackVars->StepAndInitFlag = AI_ATTACK_STEP_START;

    /* The attack variant is read again after the calls. */
    const u8 *chargeTable = byte_80ED5BC;
    attackVars->ChargeCycles = chargeTable[attackVars->AttackVariant];

    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_SETTLE_DELAY;

    return (SetupTempAttackResult){chargeTable, spawnZ, attackParams};
}

/* ai_attackSetupWithTempObject_80ED57C: r5 = battle object, r7 = AI attack vars -> r1 = charge table,
 * r3 = spawn Z, r4 = attack object parameters. r7 keeps its entry value. */
u32 setup_t1_attack(BattleObject *battleObject, AIAttackVars *attackVars, u32 *collision_address, u32 *spawn_params) {
    SetupTempAttackResult result = set_up_temp_attack(battleObject, attackVars, *collision_address);
    *collision_address = result.spawnZ;
    *collision_address = result.spawnZ;
    *spawn_params = result.attackParams;
    return (uintptr_t)result.chargeTable;
}

Next ai_attackSetupWithTempObject_80ED57C(void) {
    u32 attackVars = R7;
    SetupTempAttackResult result = set_up_temp_attack(G(BattleObject, R5), G(AIAttackVars, attackVars), R3);
    R1 = (u32)(uintptr_t)result.chargeTable;
    R3 = result.spawnZ;
    R4 = result.attackParams;
    R7 = attackVars;
    RETURN_TO_CALLER();
}

/* ── ai_attackStepFire ── */
FrontDirection front_direction_of(BattleObject *obj);
u32 spawn_attack_object_3B(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams, BattleObject *spawner,
                           u32 damage, AIAttackVars *attackVars);

enum { STEP_FIRE_INTERVAL_FRAMES = 14 };

/* Height argument of the spawned panel attack. */
#define PANEL_ATTACK_SPAWN_Z (0x10u << 16)

/* What a shot leaves for the caller; each value stays as passed in while the step is still waiting. */

/* Fire the step of an attack: count down the step timer, and once it runs out
 * spawn a panel attack in front of the object and count down the charge. */
AttackStepShot attack_step_fire(BattleObject *battleObject, AIAttackVars *attackVars, AttackStepShot shot) {
    s32 stepTimer;
    s32 chargeLeft;
    u32 panelY;
    u32 element;

    /* Count down the step timer. While it is still above zero, just wait. */
    stepTimer = attackVars->StepTimer - 1;
    attackVars->StepTimer = stepTimer;
    if (stepTimer > 0) {
        return shot;
    }

    /* First step after the wait: advance the temp attack object's animation and set the element. */
    if (attackVars->StepInitialized == 0) {
        BattleObject *tempAttack = battleObject->AIDataPtr->TempAttackObjectPtr;
        tempAttack->CurAnim++;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Reset the step timer and load the next timer from the charge table. */
    attackVars->StepTimer = STEP_FIRE_INTERVAL_FRAMES;
    attackVars->TimerOrCycles = dword_80ED618[attackVars->ChargeCycles];

    /* Spawn the panel attack on the panel in front of the object. */
    shot.targetColumn = front_direction_of(battleObject).facing_multiplier + battleObject->PanelX;
    panelY = battleObject->PanelY;
    shot.damage = attackVars->DamageAndExtraDamage + attackVars->AttackBoost;
    shot.spawnParams = attackVars->BoostTimerAndStepIndexes;
    element = attackVars->HitElementFlags;
    shot.spawnResult = spawn_attack_object_3B(shot.targetColumn, panelY, element, PANEL_ATTACK_SPAWN_Z,
                                              shot.spawnParams, battleObject, shot.damage, attackVars);

    /* Count down the charge. Once it runs out, move on to the next step. */
    chargeLeft = attackVars->ChargeCycles - 1;
    attackVars->ChargeCycles = chargeLeft;
    if (chargeLeft <= 0) {
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
    }

    return shot;
}

Next ai_attackStepFire(void) {
    u32 object = R5;
    AttackStepShot shot = attack_step_fire(G(BattleObject, R5), G(AIAttackVars, R7), (AttackStepShot){R1, R3, R4, R6});
    R1 = shot.targetColumn;
    R3 = shot.spawnResult;
    R4 = shot.spawnParams;
    R6 = shot.damage;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ai_attackWaitTempObject ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* ExitAttackResult keep_mask: all ones, so the caller's values stay as they are. */
#define KEEP_CALLER_VALUE 0xFFFFFFFF

/* ai_attackWaitTempObject (0x080ED61C): counts down the attack's step timer. When the timer runs out,
 * detaches the temp attack object from the battle object and leaves the attack state.
 * Returns what leaving the attack state returns; while still waiting, a result that keeps the
 * caller's values, with the value to pass on (the temp object's new animation on the first frame). */
ExitAttackResult attack_wait_temp_object(u32 passedValue, BattleObject *battleObj, AIAttackVars *attackVars) {
    /* First frame of this attack: step the temp object's animation back by one and arm the timer. */
    if (attackVars->StepInitialized == 0) {
        BattleObject *tempObj = battleObj->AIDataPtr->TempAttackObjectPtr;

        passedValue = tempObj->CurAnim - 1;
        tempObj->CurAnim = passedValue;
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_TIMEOUT;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Count the timer down; keep waiting until it passes zero. */
    if (attackVars->StepTimer-- != 0) {
        ExitAttackResult stillWaiting = {passedValue, 0, KEEP_CALLER_VALUE, 0, 0};

        return stillWaiting;
    }

    /* Timer expired: detach the temp object and leave the attack state. */
    battleObj->RelatedObject1Ptr = NULL;
    battleObj->AIDataPtr->TempAttackObjectPtr = NULL;
    return exit_attack_state_object_exitAttackState(battleObj);
}

Next ai_attackWaitTempObject(void) {
    ExitAttackResult result = attack_wait_temp_object(R1, G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = result.ai_or_collision_data;
    R3 = (R3 & result.keep_mask) | result.ai_data;
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitElement ── */
void ai_attack_step_sub_80ED668_with_collision_address(u32 soundParam, BattleObject *object, AIAttackVars *attackVars,
                                                       u32 *leftoverValue, u32 *collision_address);
ExitAttackResult aiAttack_tickTimerAndExitWhenDone(BattleObject *object, AIAttackVars *attack);

/* Byte offsets into the handler table, as stored in AttackStep. */
enum { ATTACK_STEP_SPAWN_PANEL_OBJECTS = 0, ATTACK_STEP_TICK_TIMER = 4 };

/* What the chosen attack step leaves behind for the caller, besides its leftover value. */
typedef struct {
    u32 keep_mask;       /* bits of the step's working value that survive */
    u32 ai_data;         /* AI data address handed back by the timer step, or 0 */
    u32 spawn_step_mask; /* all ones when the panel object spawn step ran, else 0 */
} AttackStepResult_aiAttack_dispatchHitElement;

/* Run the attack's behaviour for its attack step. AttackStep is used directly as
 * a byte offset into the handler table. The leftover value starts as the handler
 * address; the step and the functions it calls may replace it at any point.
 * keep_mask_value is set by the last of these calls: ai_attack_step_sub_80ED668, aiAttack_tickTimerAndExitWhenDone; it stays as it is when there is none. */
static AttackStepResult_aiAttack_dispatchHitElement dispatch_attack_step_aiAttack_dispatchHitElement(
    u32 sound_param, BattleObject *object, AIAttackVars *attack_vars, u32 *leftover_value, u32 *keep_mask_value) {
    u32 element_offset = attack_vars->AttackStep;
    AttackStepResult_aiAttack_dispatchHitElement result;

    *leftover_value = off_80ED660[element_offset / sizeof(*off_80ED660)];
    result.keep_mask = -1;
    result.ai_data = 0;
    result.spawn_step_mask = 0;

    switch (element_offset) {
    case ATTACK_STEP_SPAWN_PANEL_OBJECTS:
        ai_attack_step_sub_80ED668_with_collision_address(sound_param, object, attack_vars, leftover_value,
                                                          keep_mask_value);
        result.spawn_step_mask = -1;
        break;
    case ATTACK_STEP_TICK_TIMER: {
        ExitAttackResult exit_result = aiAttack_tickTimerAndExitWhenDone(object, attack_vars);
        *keep_mask_value = ((*keep_mask_value) & exit_result.keep_mask) | exit_result.ai_data;

        *leftover_value = (*leftover_value & exit_result.goes_on) | exit_result.ai_or_collision_data;
        result.keep_mask = exit_result.keep_mask;
        result.ai_data = exit_result.ai_data;
        break;
    }
    default: /* past the end of the table: out of domain */
        break;
    }

    return result;
}

/* aiAttack_dispatchHitElement(r5 = BattleObject, r7 = AIAttackVars); registers are
 * left as the chosen handler returns them */
Next aiAttack_dispatchHitElement(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    AttackStepResult_aiAttack_dispatchHitElement result =
        dispatch_attack_step_aiAttack_dispatchHitElement(R2, G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3);
    R3 = (R3 & result.keep_mask) | result.ai_data;
    R4 = saved_r4;
    R6 = (saved_r6 & result.spawn_step_mask) | (R6 & ~result.spawn_step_mask);
    RETURN_TO_CALLER();
}

/* ── ai_attackSpawnPanelObjectsStep_80ED668 ── */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80ED668(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);
/* generated wrapper: object_setDefaultCounterTime calls its typed function set_object_default_counter_time directly (C values, no guest registers) */
static inline void call_object_setDefaultCounterTime_sub_80ED668(BattleObject *object, u32 *collision_address) {
    *collision_address = reset_counter_time(object, *collision_address).collision_address;
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
FrontDirection front_direction_of(BattleObject *obj);
void spawn_panel_attack_object_ai_spawnPanelAttackObject(u32 offset_x, u32 offset_y, BattleObject *attacker,
                                                         AIAttackVars *attack_vars);
SpawnKind16Result spawn_attack_object_at_panel_offset(u32 offset_x, u32 offset_y, BattleObject *attacker,
                                                      AIAttackVars *attack_vars);

/* AI attack step. */

enum {
    ATTACK_ANIM_ID = 0xC,
    ATTACK_SOUND_ID = 0xD8,
    ATTACK_STEP_TIMER_START_sub_80ED668 = 0xF,
    ATTACK_TRIGGER_STEP = 0xD,
    ATTACK_STEP_RESET = 4,
    DIFFICULTY_TIER_SPREAD = 1,
};

/* leftoverValue receives the value this step leaves for its caller: the collision
 * data address on the first frame, or what the latest panel attack's spawn handed back.
 * It is left alone when neither happens.
 * collision_address is set by the last of these calls: spawn_attack_object_at_panel_offset, set_object_default_counter_time; it stays as it is when there is none. */
void ai_attack_step_sub_80ED668_with_collision_address(u32 soundParam, BattleObject *object, AIAttackVars *attackVars,
                                                       u32 *leftoverValue, u32 *collision_address) {
    /* First frame of the attack: start the animation and sound, arm the
     * attack flag, and start the step timer. */
    if (attackVars->StepInitialized == 0) {
        set_object_animation_object_setAnimation(object, ATTACK_ANIM_ID);
        call_PlaySoundEffect_sub_80ED668(ATTACK_SOUND_ID, soundParam);
        call_object_setDefaultCounterTime_sub_80ED668(object, collision_address);
        SetFlagResult flagResult = object_set_flag1(1 << OBJECT_FLAGS_UNK_BIT_22_BIT, object);
        *leftoverValue = (uintptr_t)flagResult.collisionData;
        attackVars->StepTimer = ATTACK_STEP_TIMER_START_sub_80ED668;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* On the trigger step, spawn the panel attacks. On the harder tier,
     * also spawn one to each side. */
    if (attackVars->StepTimer == ATTACK_TRIGGER_STEP) {
        u32 facing = front_direction_of(object).facing_multiplier;
        SpawnKind16Result spawned = spawn_attack_object_at_panel_offset(facing, 0, object, attackVars);
        if (attackVars->AttackVariant == DIFFICULTY_TIER_SPREAD) {
            spawn_panel_attack_object_ai_spawnPanelAttackObject(0, -1, object, attackVars);
            spawned = spawn_attack_object_at_panel_offset(0, 1, object, attackVars);
        }
        *leftoverValue = spawned.panel_x_or_init_result;
        *collision_address = spawned.spawn_y;
    }

    /* Count the step timer down; once it runs out, restart it and reset AttackStep. */
    if (attackVars->StepTimer-- == 0) {
        attackVars->StepTimer = ATTACK_STEP_TIMER_START_sub_80ED668;
        /* Halfword store at AttackStep. */
        attackVars->StepAndInitFlag = ATTACK_STEP_RESET;
    }
}

/* The same for callers that do not need collision_address. */
void ai_attack_step_sub_80ED668(u32 soundParam, BattleObject *object, AIAttackVars *attackVars, u32 *leftoverValue) {
    u32 collision_address = 0;
    ai_attack_step_sub_80ED668_with_collision_address(soundParam, object, attackVars, leftoverValue,
                                                      &collision_address);
}

Next ai_attackSpawnPanelObjectsStep_80ED668(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    ai_attack_step_sub_80ED668_with_collision_address(R2, G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_spawnPanelAttackObject ── */
SpawnKind16Result spawn_basic_object_kind_16(u32 panelX, u32 panelY, u32 spawnY, u32 spawnZ, u32 spawnParams,
                                             BattleObject *relatedObject, u32 damageCounterDisabler);

/* Spawn the panel attack object at an offset from the attacker's panel.
 * The damage passed on is the attack's base damage plus its boost.
 * Returns what the spawn leaves behind. */
SpawnKind16Result spawn_attack_object_at_panel_offset(u32 offset_x, u32 offset_y, BattleObject *attacker,
                                                      AIAttackVars *attack_vars) {
    u32 panel_x = offset_x + attacker->PanelX;
    u32 panel_y = offset_y + attacker->PanelY;
    u32 damage = attack_vars->DamageAndExtraDamage + attack_vars->AttackBoost;
    u32 hit_element_flags = attack_vars->HitElementFlags;
    u32 spawn_params = attack_vars->BoostTimerAndStepIndexes;

    return spawn_basic_object_kind_16(panel_x, panel_y, hit_element_flags, 0, spawn_params, attacker, damage);
}

/* Spawn the panel attack object, for callers that need no result. */
void spawn_panel_attack_object_ai_spawnPanelAttackObject(u32 offset_x, u32 offset_y, BattleObject *attacker,
                                                         AIAttackVars *attack_vars) {
    spawn_attack_object_at_panel_offset(offset_x, offset_y, attacker, attack_vars);
}

/* ai_spawnPanelAttackObject(r0 = panel x offset, r1 = panel y offset,
 *                           r5 = attacker, r7 = attack vars) */
Next ai_spawnPanelAttackObject(void) {
    /* r4 and r6 are preserved for our caller */
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    SpawnKind16Result r = spawn_attack_object_at_panel_offset(R0, R1, G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = r.panel_x_or_init_result;
    R3 = r.spawn_y;
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_attackTickDispatchByHitElement ── */
/* Hit-element tick table: the AttackStep byte is used directly as a byte
 * offset into this word table, so valid elements are 0 and 4. */
enum { TICK_PERIODIC = 0, TICK_TIMED_EXIT = 4 };

/* mask that keeps every bit of the value left behind by the tick */
#define KEEP_ALL_ai_attackTickDispatchByHitElement 0xFFFFFFFF

void attack_periodic_tick(u32 *x, u32 *z, BattleObject *object, AIAttackVars *vars);
ExitAttackResult aiAttack_tickTimerAndExitWhenDone(BattleObject *object, AIAttackVars *attack);

/* What the tick leaves behind: each value is (old & keep) | set. */
typedef struct {
    u32 handlerKeep;
    u32 handlerSet;
    u32 dataKeep;
    u32 dataSet;
} AttackTickResult_ai_attackTickDispatchByHitElement;

/* Looks up the tick handler for this attack's attack step and runs it. */
static AttackTickResult_ai_attackTickDispatchByHitElement dispatch_attack_tick(u32 battleStateAddress,
                                                                               u32 objectAddress, BattleObject *object,
                                                                               AIAttackVars *attackVars) {
    u32 hitElement = attackVars->AttackStep;
    u32 handler = off_80ED6F8[hitElement / sizeof(*off_80ED6F8)];

    AttackTickResult_ai_attackTickDispatchByHitElement result = {KEEP_ALL_ai_attackTickDispatchByHitElement, 0,
                                                                 KEEP_ALL_ai_attackTickDispatchByHitElement, 0};

    switch (hitElement) {
    case TICK_PERIODIC:
        /* entered with the handler's address and the battle state's as the spawn coordinates */
        result.handlerKeep = 0;
        result.handlerSet = handler;
        result.dataKeep = 0;
        result.dataSet = battleStateAddress;
        attack_periodic_tick(&result.handlerSet, &result.dataSet, object, attackVars);
        break;
    case TICK_TIMED_EXIT: {
        ExitAttackResult exitResult = aiAttack_tickTimerAndExitWhenDone(object, attackVars);
        result.handlerKeep = 0;
        result.handlerSet = (handler & exitResult.goes_on) | exitResult.ai_or_collision_data;
        result.dataKeep = exitResult.keep_mask;
        result.dataSet = exitResult.ai_data;
        break;
    }
    default: /* not a table entry: out of domain */
        break;
    }
    return result;
}

/* ai_attackTickDispatchByHitElement: 080ED6E6-080ED700 THUMB, bn6f asm31.s:121158
 * inputs: r3 r5 r6 r7 r10 lr; outputs: r1 r3 r5 r8 r9 r10 r11 r12 (left by the handler) */
Next ai_attackTickDispatchByHitElement(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    R1 = off_80ED6F8[0]; /* the periodic tick is entered with its own address here */
    AttackTickResult_ai_attackTickDispatchByHitElement result =
        dispatch_attack_tick(R3, R5, G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = (R1 & result.handlerKeep) | result.handlerSet;
    R3 = (R3 & result.dataKeep) | result.dataSet;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_attackPeriodicTick ── */
/* prototypes of the game functions it calls */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

SpawnedBattleObject spawn_damage_hit_object(u32 x, u32 y, u32 z, u32 params, BattleObject *source, u32 damage);

enum {
    ATTACK_ANIMATION = 0xC, /* animation started with the attack */
};

/* Attack timer tick. On the first tick (StepInitialized == 0) it starts the attack:
 * sets the animation, sets the counter time and flag, and arms the step timer.
 * When the step timer reaches its trigger step it spawns the hit object. Then it
 * counts the timer down, and when the count passes zero it re-arms the timer and
 * sets the next step.
 * x and z are the coordinates handed to the hit object; they end as what the setup or the spawn leaves. */
void attack_periodic_tick(u32 *x, u32 *z, BattleObject *object, AIAttackVars *vars) {
    /* First tick: start the attack. */
    if (vars->StepInitialized == 0) {
        set_object_animation_object_setAnimation(object, ATTACK_ANIMATION);
        *z = reset_counter_time(object, *z).collision_address;
        SetFlagResult flagged = object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);
        *x = (uintptr_t)flagged.collisionData;
        vars->StepTimer = AI_ATTACK_STEP_TIMER_PERIODIC_RESET;
        vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Fire the hit object at the trigger step. Damage includes the attack boost. */
    if (vars->StepTimer == AI_ATTACK_STEP_TIMER_PERIODIC_TRIGGER) {
        u32 damage = vars->DamageAndExtraDamage + vars->AttackBoost;
        u32 element = vars->HitElementFlags;
        u32 params = vars->BoostTimerAndStepIndexes;
        SpawnedBattleObject spawned = spawn_damage_hit_object(*x, element, *z, params, object, damage);
        *x = spawned.list_head_or_slot_map;
        *z = spawned.z_or_pool_end;
    }

    /* Count the step timer down. If it was already zero, re-arm it and set
     * the next step. */
    if (vars->StepTimer-- == 0) {
        vars->StepTimer = AI_ATTACK_STEP_TIMER_PERIODIC_RESET;
        vars->StepAndInitFlag = AI_ATTACK_STEP_START;
    }
}

/* ai_attackPeriodicTick: inputs r1 r3 r5 r7; outputs r1 r3 r5 */
Next ai_attackPeriodicTick(void) {
    /* The callees may run register code, so hold the registers that must come back unchanged. */
    u32 saved_r4 = R4, object = R5, saved_r6 = R6;
    attack_periodic_tick(&R1, &R3, G(BattleObject, object), G(AIAttackVars, R7));
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchByHitElement ── */
/* aiAttack_dispatchByHitElement: run the AI attack handler for the element that was
 * just hit. The raw AttackStep byte of the AI attack vars is the byte offset into a
 * two-entry handler table: the first entry is the default telegraph step, the other
 * is walk forward, then attack. */

u32 telegraph_step(AIAttackVars *vars, BattleObject *actor, u32 soundParam, u32 *collisionDataAddress, u32 spawn_y,
                   u32 spawn_z, u32 *left_word);
void walk_forward_then_attack(BattleObject *object, u32 attack, AIAttackVars *vars, u32 *last_value, u32 *last_address,
                              u32 *object_address);

enum { HANDLER_TELEGRAPH_STEP = 0, HANDLER_WALK_FORWARD_THEN_ATTACK = 4 };

/* Read the attack step and run the matching handler. The chosen handler's code
 * address is reported through handlerAddress before the handler runs; the telegraph
 * step's result is reported through actorAddress. The walk step replaces all three values. */
static void dispatch_by_attack_step(AIAttackVars *aiVars, BattleObject *actor, u32 soundParam, u32 attack,
                                    u32 *handlerAddress, u32 *lastAddress, u32 *actorAddress, u32 spawn_y,
                                    u32 spawn_z) {
    u32 element = aiVars->AttackStep;

    *handlerAddress = off_80ED75C[element / sizeof(*off_80ED75C)];
    switch (element) {
    case HANDLER_TELEGRAPH_STEP:
        *actorAddress = telegraph_step(aiVars, actor, soundParam, handlerAddress, spawn_y, spawn_z, lastAddress);
        break;
    case HANDLER_WALK_FORWARD_THEN_ATTACK:
        walk_forward_then_attack(actor, attack, aiVars, handlerAddress, lastAddress, actorAddress);
        break;
    default:
        break; /* past the two-entry table: out of domain */
    }
}

Next aiAttack_dispatchByHitElement(void) {
    u32 caller_r7 = R7;
    dispatch_by_attack_step(G(AIAttackVars, R7), G(BattleObject, R5), R2, R6, &R1, &R3, &R5, R8, R9);
    R7 = caller_r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackTelegraphStep ── */
void clear_attack_var(BattleObject *actor, u32 spawn_y, u32 spawn_z);
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    TELEGRAPH_CHARGE_ANIMATION = 0xE,
    TELEGRAPH_CHARGE_SOUND = 0xF8,
};

/* Telegraph phase of an enemy AI attack. vars is the acting object's AI
 * attack variable block, actor is the object itself.
 *
 * While no attack element is queued (StepInitialized == 0) this starts the
 * wind-up once: play the charge animation, clear the AI attack state, raise
 * the object's "charging attack" flag, reset the step timer and mark the
 * attack as telegraphing (StepInitialized = 4). Every frame afterwards the
 * step timer ticks; the charge sound plays on its first tick, and once more
 * than 4 ticks have elapsed the attack step is armed so the next step can
 * fire the attack. The actor is returned unchanged.
 *
 * When the wind-up starts, collisionDataAddress receives the address of the
 * collision data whose flag was raised; otherwise it is left as it was. */
u32 telegraph_step(AIAttackVars *vars, BattleObject *actor, u32 soundParam, u32 *collisionDataAddress, u32 spawn_y,
                   u32 spawn_z, u32 *left_word) {
    if (vars->StepInitialized == 0) {
        set_object_animation_object_setAnimation(actor, TELEGRAPH_CHARGE_ANIMATION);
        clear_attack_var(actor, spawn_y, spawn_z);
        *left_word = spawn_z;
        SetFlagResult chargingFlag = object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, actor);
        *collisionDataAddress = (uintptr_t)chargingFlag.collisionData;
        vars->StepTimer = 0;
        vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    u32 timer = vars->StepTimer;
    if (timer == 1) {
        play_sound_effect(TELEGRAPH_CHARGE_SOUND, soundParam);
    }

    timer += 1;
    vars->StepTimer = timer;
    if (timer > AI_ATTACK_STEP_TIMER_TELEGRAPH) {
        /* the attack step is armed with a 16-bit store, which also clears StepInitialized */
        vars->AttackStep = AI_ATTACK_STEP_START;
        vars->StepInitialized = 0;
    }

    return (uintptr_t)actor;
}

Next ai_attackTelegraphStep(void) {
    u32 collisionDataAddress = R1;
    R5 = telegraph_step(G(AIAttackVars, R7), G(BattleObject, R5), R2, &collisionDataAddress, R8, R9, &R3);
    R1 = collisionDataAddress;
    RETURN_TO_CALLER();
}

/* ── aiAttack_walkForwardThenAttack_80ED7A2 ── */
AllianceNaviStat read_alliance_navi_stat(BattleObject *battleObject, u32 statOffset);
front_scan_result scan_front_panels_with_checked_index(u32 x, u32 y, u32 column, BattleObject *object,
                                                       u32 *checked_index);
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

enum {
    NAVI_STAT_FRONT_SCAN_COLUMN = 2, /* NaviStats byte that picks the column of the front panel scan */
    NO_PREVIOUS_KEY_MASK = 0         /* the direction check only hands this back, and it is not read here */
};

/* Count down the walk, and leave the attack when it ends or when a held direction leads to a free panel;
 * in the second case the next attack is started right away.
 * last_value receives what the last step left: a scan index, flag mask, panel row or attack data.
 * last_address receives the last index checked by a panel scan or step, or the AI data after leaving the
 * attack; starting the next attack can change it. object_address is the battle object, as the
 * direction check and the panel step hand it on. */
void walk_forward_then_attack(BattleObject *object, u32 attack, AIAttackVars *vars, u32 *last_value, u32 *last_address,
                              u32 *object_address) {

    /* On the first frame, count the panels ahead. */
    if (vars->StepInitialized == 0) {
        u32 column = read_alliance_navi_stat(object, NAVI_STAT_FRONT_SCAN_COLUMN).value;
        u32 x = object->PanelX;
        u32 y = object->PanelY;
        front_scan_result scan = scan_front_panels_with_checked_index(x, y, column, object, last_address);

        *last_value = scan.index;
        vars->StepTimer = scan.table_byte;
        vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    s32 remaining = vars->StepTimer - 1;
    vars->StepTimer = remaining;

    if (remaining >= 0) {
        if (!object_can_move(object)) {
            *last_value = OBJECT_IMMOBILE_FLAGS;
            return;
        }

        DirectionInput input = check_direction_buttons(object, NO_PREVIOUS_KEY_MASK, *object_address);
        *last_value = input.flag_mask_or_held;
        *object_address = input.object_address;
        if (input.direction == 0) {
            return;
        }

        PanelStepResult_battleObject_tryGetNextPanelInFacingDirection_800F964 step =
            try_get_next_panel_in_facing_direction_with_checked_index(input.direction, object, object, input.direction,
                                                                      vars, last_address);
        *last_value = step.y_or_blocked_word;
        *object_address = step.object_after;
        if (step.panel_x == 0) {
            return;
        }

        attack = input.direction;
    }

    /* Release the temporary attack object before leaving this state. */
    object->RelatedObject1Ptr = NULL;
    AIData *aiData = object->AIDataPtr;
    aiData->TempAttackObjectPtr = NULL;
    ExitAttackResult exit = exit_attack_state_object_exitAttackState(object);
    *last_value = exit.ai_or_collision_data;
    *last_address = (*last_address & exit.keep_mask) | exit.ai_data;

    if (remaining < 0) {
        return;
    }

    u32 crossNavi = cross_navi_table_byte(object);
    u32 faction = alliance_faction_from_battle_object(object);
    AttackStepResult_aiAttack_stepStateMachine_80EB04C started =
        start_ai_attack_aiAttack_initVarsAndStart_80116AE(attack, crossNavi, faction, object, attack, *last_address);
    *last_value = started.detail;
    *last_address = started.left_word;
}

/* aiAttack_walkForwardThenAttack_80ED7A2(r5 = battle object, r6 = attack, r7 = AI attack vars) -> r1, r3, r5 */
Next aiAttack_walkForwardThenAttack_80ED7A2(void) {
    u32 caller_r5 = R5, caller_r7 = R7;
    u32 savedR4 = R4;
    walk_forward_then_attack(G(BattleObject, R5), R6, G(AIAttackVars, R7), &R1, &R3, &R5);
    R4 = savedR4;
    R5 = caller_r5, R7 = caller_r7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchStrikeOrTimeout_80ED810 ── */
FrontPanelStrikeFrame run_front_panel_strike_frame_ai_attackStrikeFrontPanel(BattleObject *battleObj,
                                                                             AIAttackVars *attackVars, u32 soundParam,
                                                                             u32 collisionDataOrAlliance,
                                                                             u32 spawnZOrElement, u32 spawnParam,
                                                                             u32 damage);
AttackTimeoutTick tick_attack_timeout(BattleObject *battleObj, AIAttackVars *attackVars, u32 heldDataAddress,
                                      u32 heldAiData);

/* Byte offsets of the steps in the handler table. */
enum { STEP_STRIKE_FRONT_PANEL = 0, STEP_TIMEOUT_EXIT = 4 };

/* Run the current step of the attack: either strike the front panel
 * (ai_attackStrikeFrontPanel) or wait out the timer and exit
 * (ai_attackTimeoutExit). The step is stored as a byte offset into the table.
 * handlerAddress receives the table entry of the step before the step runs.
 * The strike step keeps the word at attackVarsWord unchanged.
 * ai_data is set from the last tick_attack_timeout call; it stays as it is when there is none.
 * spawn_param is set from the last run_front_panel_strike_frame_ai_attackStrikeFrontPanel call; it stays as it is when there is none.
 * damage is set from the last run_front_panel_strike_frame_ai_attackStrikeFrontPanel call; it stays as it is when there is none. */
static void run_strike_front_panel_step(BattleObject *battleObj, AIAttackVars *attackVars, u32 strikeArg,
                                        u32 timeoutArg, u32 *handlerAddress, u32 *attackVarsWord, u32 *ai_data,
                                        u32 *spawn_param, u32 *damage) {
    u32 stepOffset = attackVars->AttackStep;

    *handlerAddress = off_80ED824[stepOffset / sizeof(*off_80ED824)];

    switch (stepOffset) {
    case STEP_STRIKE_FRONT_PANEL: {
        u32 savedAttackVarsWord = *attackVarsWord;

        FrontPanelStrikeFrame strike_frame = run_front_panel_strike_frame_ai_attackStrikeFrontPanel(
            battleObj, attackVars, strikeArg, *handlerAddress, (uintptr_t)&eBattleState, *spawn_param, *damage);
        *damage = strike_frame.damage;
        *ai_data = strike_frame.spawnZOrElement;
        *spawn_param = strike_frame.spawnParam;
        *handlerAddress = strike_frame.collisionDataOrAlliance;
        *attackVarsWord = savedAttackVarsWord;
        break;
    }
    case STEP_TIMEOUT_EXIT:
        AttackTimeoutTick timeout_tick = tick_attack_timeout(battleObj, attackVars, *handlerAddress, *ai_data);
        *ai_data = timeout_tick.aiData;
        *handlerAddress = timeout_tick.aiOrCollisionData;
        break;
    default: /* past the two-entry table: out of domain */
        break;
    }
}

/* aiAttack_dispatchStrikeOrTimeout_80ED810(r7 = AI attack vars) -> whatever the step handler leaves */
Next aiAttack_dispatchStrikeOrTimeout_80ED810(void) {
    run_strike_front_panel_step(G(BattleObject, R5), G(AIAttackVars, R7), R2, R6, &R1, &R7, &R3, &R4, &R6);
    RETURN_TO_CALLER();
}

/* ── ai_attackStrikeFrontPanel ── */
/* ai_attackStrikeFrontPanel (080ED82C): one frame of the front-panel strike AI. */

SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
FrontDirection front_direction_of(BattleObject *obj);
StrikeAttackSpawn spawn_strike_attack_object(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParam,
                                             BattleObject *spawner, u32 damage);

enum {
    STRIKE_ANIMATION_ai_attackStrikeFrontPanel = 0xB,
    STRIKE_COUNTER_TIME_FRAMES = 0x10, /* the default counter time, also handed to the temp object spawn */
    STRIKE_TEMP_OBJECT_PARAMS = 0x15,
    STRIKE_SOUND_ai_attackStrikeFrontPanel = 0xAF
};

FrontPanelStrikeFrame run_front_panel_strike_frame_ai_attackStrikeFrontPanel(BattleObject *battleObj,
                                                                             AIAttackVars *attackVars, u32 soundParam,
                                                                             u32 collisionDataOrAlliance,
                                                                             u32 spawnZOrElement, u32 spawnParam,
                                                                             u32 damage) {
    FrontPanelStrikeFrame frame;
    u32 timer;

    frame.collisionDataOrAlliance = collisionDataOrAlliance;
    frame.spawnZOrElement = spawnZOrElement;
    frame.spawnParam = spawnParam;
    frame.damage = damage;

    if (attackVars->StepInitialized == 0) {
        /* First step: start the strike animation, spawn the temp object, arm the attack. */
        set_object_animation_object_setAnimation(battleObj, STRIKE_ANIMATION_ai_attackStrikeFrontPanel);
        CounterResult counter = reset_counter_time(battleObj, frame.spawnZOrElement);
        AIData *aiData = battleObj->AIDataPtr;
        frame.spawnParam = STRIKE_TEMP_OBJECT_PARAMS;
        frame.spawnZOrElement = counter.collision_address;
        spawn_linked_temp_attack(counter.actor_type_or_mask, (uintptr_t)counter.ai_data, frame.spawnZOrElement,
                                 frame.spawnParam, battleObj, (u32 *)&aiData->TempAttackObjectPtr,
                                 STRIKE_COUNTER_TIME_FRAMES, &frame.spawnZOrElement);
        SetFlagResult flagged = object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, battleObj);
        frame.collisionDataOrAlliance = (uintptr_t)flagged.collisionData;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        attackVars->StepTimer = 0;
    }

    /* Every step advances the timer. The first step only arms it and returns. */
    timer = attackVars->StepTimer + 1u;
    attackVars->StepTimer = timer;
    if (timer <= 1) {
        frame.step.cmpA = timer;
        frame.step.cmpB = 1;
        return frame;
    }

    /* Later steps: bump the animation of the temp attack object, play the sound,
     * and spawn the strike attack on the panel in front of the object. */
    AIData *aiData = battleObj->AIDataPtr;
    BattleObject *tempObj = aiData->TempAttackObjectPtr;
    tempObj->CurAnim++;

    play_sound_effect(STRIKE_SOUND_ai_attackStrikeFrontPanel, soundParam);

    FrontDirection direction = front_direction_of(battleObj);
    u32 panelX = direction.facing_multiplier + battleObj->PanelX;
    u32 panelY = battleObj->PanelY;
    frame.spawnParam = attackVars->BoostTimerAndStepIndexes;
    frame.damage = attackVars->DamageAndExtraDamage + attackVars->AttackBoost;
    u32 element = attackVars->HitElementFlags;

    StrikeAttackSpawn spawn =
        spawn_strike_attack_object(panelX, panelY, element, 0, frame.spawnParam, battleObj, frame.damage);
    frame.collisionDataOrAlliance = spawn.alliance_or_panel_x;
    frame.spawnZOrElement = spawn.element;

    attackVars->StepAndInitFlag = AI_ATTACK_STEP_START;

    /* A compare that leaves carry and overflow clear. */
    frame.step.cmpA = 0;
    frame.step.cmpB = 1;
    return frame;
}

/* Returns only the compare operands. The AI runs with the battle state's address at hand, which is
 * the temp object's spawn Z when the counter time reset does not replace it. */
StrikeStepResult attack_strike_front_panel(BattleObject *battleObj, AIAttackVars *attackVars, u32 soundParam) {
    return run_front_panel_strike_frame_ai_attackStrikeFrontPanel(battleObj, attackVars, soundParam, 0,
                                                                  (uintptr_t)&eBattleState, 0, 0)
        .step;
}

/* The attack variables pointer is restored on return, as the original's push/pop does. */
Next ai_attackStrikeFrontPanel(void) {
    u32 attackVarsAddress = R7;
    FrontPanelStrikeFrame frame = run_front_panel_strike_frame_ai_attackStrikeFrontPanel(
        G(BattleObject, R5), G(AIAttackVars, R7), R2, R1, R3, R4, R6);
    R1 = frame.collisionDataOrAlliance;
    R3 = frame.spawnZOrElement;
    R4 = frame.spawnParam;
    R6 = frame.damage;
    R7 = attackVarsAddress;
    RETURN_TO_CALLER();
}

/* ── ai_attackTimeoutExit ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Frames the attack state lasts before it times out. */
#define ATTACK_TIMEOUT_FRAMES 0x14
/* Element value stored when the attack starts with no element set. */
/* Bit cleared from the battle object's flags when the attack times out. */
#define OBJ_FLAG_ATTACK_TIMEOUT (1u << 22)

/* What one timeout tick leaves behind for the caller. */

/* Count down the attack state; once it runs out, leave the state.
 * While counting down, the two held addresses are returned unchanged. */
AttackTimeoutTick tick_attack_timeout(BattleObject *battleObj, AIAttackVars *attackVars, u32 heldDataAddress,
                                      u32 heldAiData) {
    AttackTimeoutTick tick = {0, heldDataAddress, heldAiData};

    /* First frame of the attack: start the countdown and set the default element. */
    if (attackVars->StepInitialized == 0) {
        attackVars->StepTimer = ATTACK_TIMEOUT_FRAMES;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Tick the countdown. */
    u32 newTimer = attackVars->StepTimer - 1;
    attackVars->StepTimer = newTimer;

    if ((s32)newTimer >= 0) {
        /* Still counting down. */
        tick.timer = newTimer;
        return tick;
    }

    /* Timed out: drop the attack flag, unlink the attack object, leave the attack state. */
    clear_object_flags(OBJ_FLAG_ATTACK_TIMEOUT, battleObj);
    battleObj->RelatedObject1Ptr = NULL;
    battleObj->AIDataPtr->TempAttackObjectPtr = NULL;

    ExitAttackResult exitResult = exit_attack_state_object_exitAttackState(battleObj);
    tick.aiOrCollisionData = exitResult.ai_or_collision_data;
    tick.aiData = (heldAiData & exitResult.keep_mask) | exitResult.ai_data;
    return tick;
}

AttackTimeoutResult ai_attack_timeout_exit(BattleObject *battleObj, u32 timeout_arg, AIAttackVars *attackVars) {
    /* Only the countdown value is part of this result. */
    return (AttackTimeoutResult){tick_attack_timeout(battleObj, attackVars, 0, 0).timer};
}

/* ai_attackTimeoutExit: 080ED896-080ED8C4 THUMB
 * inputs: r5 r6 r7 lr; outputs: r1 r3 r6 r7 lr */
Next ai_attackTimeoutExit(void) {
    AttackTimeoutTick tick = tick_attack_timeout(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    R0 = tick.timer;
    R1 = tick.aiOrCollisionData;
    R3 = tick.aiData;
    RETURN_TO_CALLER();
}

/* ── greatfirePossiblyOthersAiAttack_80ED8C4 ── */
/*
 * greatfirePossiblyOthersAiAttack_80ED8C4: Attack-phase dispatcher for an AI attack keyed by hit element. It
 * reads the element byte from the attack vars and jumps to either the wood attack handler or aiAttack_chargeCycleTickAndExit_80ED924.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080ED8C4-080ED8E0
 * THUMB, bn6f asm31.s:125626). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs nz c v
 * r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is greatfirePossiblyOthersAiAttack_80ED8C4_typed) */
static Next L_greatfirePossiblyOthersAiAttack_80ED8C4(void) {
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
L_080ED8C4:;
    /* 080ED8C4: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080ED8C6: ldr r1, off_80ED8D4 // =off_80ED8D8 */
    r1 = A_off_80ED8D8;
    /* 080ED8C8: ldrb r0, [r7,#oAIAttackVars_HitElement] */
    r0 = LD8(r7);
    /* 080ED8CA: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080ED8CC: mov lr, pc */
    lr = 0x80ED8D0;
    /* 080ED8CE: bx r1 */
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
        if (__builtin_expect(cpu.ret != (u32)0x80ED8D0, 0)) {
            RET_MISMATCH(0x80ED8D0);
        }
    }
    /* 080ED8D0: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r2, r3,
 * r4, r5, r6, r7, r8, r9, r11, r12, flag nz, flag c, flag v, the result comes from r0, and LR is kept as
 * GUEST_CALL keeps it
 */
static u32 greatfirePossiblyOthersAiAttack_80ED8C4_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9,
                                                         u32 a11, u32 a12, u32 flag_nz, u32 flag_c, u32 flag_v) {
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
    run(L_greatfirePossiblyOthersAiAttack_80ED8C4);
    LR = return_address;
    return R0;
}

/*
 * greatfirePossiblyOthersAiAttack_80ED8C4(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8, r9 =
 * a9, r11 = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted
 * body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next greatfirePossiblyOthersAiAttack_80ED8C4(void) {
    R0 = greatfirePossiblyOthersAiAttack_80ED8C4_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── ai_woodAttackHandler ── */
/*
 * ai_woodAttackHandler: Per-frame handler for an AI wood-element attack: sets up the windup animation once,
 * then on the attack-active frame switches to the strike animation and arms wood-element hit data.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080ED8E0-080ED924
 * THUMB, bn6f asm31.s:125646). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_woodAttackHandler_typed) */
static Next L_ai_woodAttackHandler(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
        cpu.c = c;                                                                                                     \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r4 = R4;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080ED8E0:;
    /* 080ED8E0: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 080ED8E2: ldrb r0, [r7,#oAIAttackVars_AttackElement] */
    r0 = LD8(r7 + oAIAttackVars_AttackElement);
    /* 080ED8E4: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080ED906;
    }
    /* 080ED8E6: bne loc_80ED906 */
    /* 080ED8E8: mov r0, #0x12 */
    r0 = 0x12;
    /* 080ED8EA: bl object_setAnimation */
    {
        R0 = r0;
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x80ED8EE | 1u;
        CALL_LEAF(object_setAnimation, 0x80ED8EE);
        SYNC_CHECK(0x80ED8EE, R4, R6, R7);
        lr = LR;
        RET_ASSERT(0x80ED8EE);
    }
    /* 080ED8EE: bl object_setDefaultCounterTime */
    {
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x80ED8F2 | 1u;
        CALL_LEAF(object_setDefaultCounterTime, 0x80ED8F2);
        SYNC_CHECK(0x80ED8F2, R4, R6, R7);
        lr = LR;
        v = cpu.v;
        RET_ASSERT(0x80ED8F2);
    }
    /* 080ED8F2: mov r0, #1 */
    r0 = 1;
    /* 080ED8F4: lsl r0, r0, #OBJECT_FLAGS_UNK_BIT_22_BIT */
    {
        u32 t = (r0 << 22);
        c = ((r0 >> 10) & 1);
        r0 = t;
    }
    /* 080ED8F6: bl object_setFlag1 // (int a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x80ED8FA | 1u;
        CALL_LEAF(object_setFlag1, 0x80ED8FA);
        SYNC_CHECK(0x80ED8FA, R4, R6, R7);
        lr = LR;
        RET_ASSERT(0x80ED8FA);
    }
    /* 080ED8FA: mov r0, #OBJECT_FLAGS_CANNOT_SLIDE */
    r0 = OBJECT_FLAGS_CANNOT_SLIDE;
    /* 080ED8FC: bl object_setFlag1 // (int a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x80ED900 | 1u;
        CALL_LEAF(object_setFlag1, 0x80ED900);
        SYNC_CHECK(0x80ED900, R4, R6, R7);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80ED900);
    }
    /* 080ED900: mov r0, #4 */
    r0 = 4;
    nz = r0;
    /* 080ED902: strb r0, [r7,#oAIAttackVars_AttackElement] */
    ST8(r7 + oAIAttackVars_AttackElement, r0);
    /* 080ED904: b locret_80ED922 */
    goto L_080ED922;
L_080ED906:;
    /* 080ED906: bl sprite_getFrameParameters */
    {
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x80ED90A | 1u;
        CALL_LEAF(sprite_getFrameParameters, 0x80ED90A);
        SYNC_CHECK(0x80ED90A, R4, R6, R7);
        r0 = R0;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80ED90A);
    }
    /* 080ED90A: mov r1, #0x80 */
    r1 = 0x80;
    /* 080ED90C: tst r0, r1 */
    nz = r0 & r1;
    /* 080ED90E: beq locret_80ED922 */
    if (COND_EQ) {
        goto L_080ED922;
    }
    /* 080ED910: mov r0, #0x13 */
    r0 = 0x13;
    /* 080ED912: bl object_setAnimation */
    {
        R0 = r0;
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x80ED916 | 1u;
        CALL_LEAF(object_setAnimation, 0x80ED916);
        SYNC_CHECK(0x80ED916, R4, R6, R7);
        lr = LR;
        RET_ASSERT(0x80ED916);
    }
    /* 080ED916: bl ai_woodAttackSpawnPanelHits */
    {
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x80ED91A | 1u;
        CALL_LEAF(ai_woodAttackSpawnPanelHits, 0x80ED91A);
        SYNC_CHECK(0x80ED91A, R4, R6, R7);
        r1 = R1;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80ED91A);
    }
    /* 080ED91A: mov r0, #0x5a */
    r0 = 0x5A;
    /* 080ED91C: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080ED91E: mov r0, #4 */
    r0 = 4;
    nz = r0;
    /* 080ED920: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
L_080ED922:;
    /* 080ED922: pop {r4,r6,r7,pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_woodAttackHandler_typed(u32 a5, u32 object) {
    R5 = a5;
    R7 = object;
    u32 return_address = LR;
    run(L_ai_woodAttackHandler);
    LR = return_address;
    return R0;
}

/*
 * ai_woodAttackHandler(r5 = a5, r7 = object) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r5
 * r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the
 * adapter returns DONE.
 */
Next ai_woodAttackHandler(void) {
    R0 = ai_woodAttackHandler_typed(R5, R7);
    return DONE;
}

/* ── aiAttack_chargeCycleTickAndExit_80ED924 ── */
/*
 * aiAttack_chargeCycleTickAndExit_80ED924: Proposed name: aiAttack_chargeCycleTickAndExit_80ED924. Counts down
 * the charge cycle counter. When it runs out, it plays a sound effect (ID computed as 0x2C + 0xFF) and reloads
 * the counter to 0x10. Then it counts down the step timer, and when that runs out it clears flag 0x40 and ends
 * the attack state.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080ED924-080ED94E
 * THUMB, bn6f asm31.s:125681). Contract: inputs r2 r5 r6 r7 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r10 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_chargeCycleTickAndExit_80ED924_typed) */
static Next L_aiAttack_chargeCycleTickAndExit_80ED924(void) {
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
L_080ED924:;
    /* 080ED924: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080ED926: ldrh r0, [r7,#oAIAttackVars_ChargeCycles] */
    r0 = LD16(r7 + oAIAttackVars_ChargeCycles);
    /* 080ED928: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080ED92A: strh r0, [r7,#oAIAttackVars_ChargeCycles] */
    ST16(r7 + oAIAttackVars_ChargeCycles, r0);
    /* 080ED92C: bge loc_80ED93A */
    if (COND_GE) {
        goto L_080ED93A;
    }
    /* 080ED92E: mov r0, #0x10 */
    r0 = 0x10;
    /* 080ED930: strh r0, [r7,#oAIAttackVars_ChargeCycles] */
    ST16(r7 + oAIAttackVars_ChargeCycles, r0);
    /* 080ED932: mov r0, #0x2c */
    r0 = 0x2C;
    /* 080ED934: add r0, #0xff */
    r0 = r0 + 0xFF;
    /* 080ED936: bl PlaySoundEffect */
    {
        R0 = r0;
        SYNC_SNAP(R7) LR = (u32)0x80ED93A | 1u;
        CALL_LEAF(PlaySoundEffect, 0x80ED93A);
        SYNC_CHECK(0x80ED93A, R7);
        lr = LR;
        RET_ASSERT(0x80ED93A);
    }
L_080ED93A:;
    /* 080ED93A: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 080ED93C: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080ED93E: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080ED940: bge locret_80ED94C */
    if (COND_GE) {
        goto L_080ED94C;
    }
    /* 080ED942: mov r0, #0x40 */
    r0 = 0x40;
    /* 080ED944: bl object_clearFlag // (int bitfield) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R7) LR = (u32)0x80ED948 | 1u;
        CALL_LEAF(object_clearFlag, 0x80ED948);
        SYNC_CHECK(0x80ED948, R7);
        lr = LR;
        RET_ASSERT(0x80ED948);
    }
    /* 080ED948: bl object_exitAttackState */
    {
        cpu.nz = nz;
        cpu.c = c;
        cpu.v = v;
        LR = (u32)0x80ED94C | 1u;
        CALL_DIRECT(object_exitAttackState);
        r0 = R0;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x80ED94C, 0)) {
            RET_MISMATCH(0x80ED94C);
        }
    }
L_080ED94C:;
    /* 080ED94C: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r2, r5,
 * r6, r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 aiAttack_chargeCycleTickAndExit_80ED924_typed(u32 a2, u32 a5, u32 a6, u32 a7) {
    R2 = a2;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_chargeCycleTickAndExit_80ED924);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_chargeCycleTickAndExit_80ED924(r2 = a2, r5 = a5, r6 = a6, r7 = a7) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r10 lr) stay in the guest registers as the lifted body leaves
 * them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_chargeCycleTickAndExit_80ED924(void) {
    R0 = aiAttack_chargeCycleTickAndExit_80ED924_typed(R2, R5, R6, R7);
    return DONE;
}

/* ── ai_woodAttackSpawnPanelHits ── */
/*
 * ai_woodAttackSpawnPanelHits: Spawns the wood attack's hit at every panel of a facing-relative offset pattern
 * around the attacker.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080ED94E-080ED998
 * THUMB, bn6f asm31.s:125708). Contract: inputs r5 r7 lr; outputs c v r1 r2 r3 r5 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_woodAttackSpawnPanelHits_typed) */
static Next L_ai_woodAttackSpawnPanelHits(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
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
    /* 080ED94E: push {r4,r6,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, lr);
    }
    /* 080ED950: ldr r6, off_80EDCB8 // =PanelOffsetListsPointerTable */
    r6 = A_PanelOffsetListsPointerTable;
    /* 080ED952: ldr r6, [r6,#0x68] // (off_8019BE0 - 0x8019b78) */
    r6 = LD32(r6 + 0x68);
    /* 080ED954: bl object_getFrontDirection // () -> int */
    {
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x80ED958 | 1u;
        CALL_DIRECT(object_getFrontDirection);
        SYNC_CHECK(0x80ED958, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80ED958);
    }
    /* 080ED958: mov r4, r0 */
    r4 = r0;
    /* 080ED95A: ldrb r1, [r5,#oBattleObject_PanelX] */
    r1 = LD8(r5 + oBattleObject_PanelX);
    /* 080ED95C: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080ED95E: ldrb r1, [r5,#oBattleObject_PanelY] */
    r1 = LD8(r5 + oBattleObject_PanelY);
L_080ED960:;
    /* 080ED960: mov r2, #0 */
    r2 = 0;
    /* 080ED962: ldrsb r2, [r6,r2] */
    r2 = LDS8(r6 + r2);
    /* 080ED964: cmp r2, #0x7f */
    nz = SUBS(r2, 0x7F);
    /* 080ED966: beq locret_80ED996 */
    if (COND_EQ) {
        goto L_080ED996;
    }
    /* 080ED968: push {r0,r1,r4,r6} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, r4);
        ST32(a + 12, r6);
    }
    /* 080ED96A: mul r2, r4 */
    r2 = r2 * r4;
    /* 080ED96C: add r0, r0, r2 */
    r0 = r0 + r2;
    /* 080ED96E: mov r2, #1 */
    r2 = 1;
    /* 080ED970: ldrsb r2, [r6,r2] */
    r2 = LDS8(r6 + r2);
    /* 080ED972: add r1, r1, r2 */
    r1 = r1 + r2;
    /* 080ED974: cmp r0, #1 */
    if ((s32)r0 < (s32)1) {
        goto L_080ED990;
    }
    /* 080ED976: blt loc_80ED990 */
    /* 080ED978: cmp r0, #6 */
    if ((s32)r0 > (s32)6) {
        goto L_080ED990;
    }
    /* 080ED97A: bgt loc_80ED990 */
    /* 080ED97C: cmp r1, #1 */
    if ((s32)r1 < (s32)1) {
        goto L_080ED990;
    }
    /* 080ED97E: blt loc_80ED990 */
    /* 080ED980: cmp r1, #3 */
    if ((s32)r1 > (s32)3) {
        goto L_080ED990;
    }
    /* 080ED982: bgt loc_80ED990 */
    /* 080ED984: ldrb r2, [r7,#oAIAttackVars_HitElementFlags] */
    r2 = LD8(r7 + oAIAttackVars_HitElementFlags);
    /* 080ED986: mov r3, #0 */
    r3 = 0;
    /* 080ED988: ldr r4, dword_80EDCBC // =0x45a00 */
    r4 = 0x45A00;
    /* 080ED98A: ldr r6, [r7,#oAIAttackVars_Damage] */
    r6 = LD32(r7 + oAIAttackVars_Damage);
    /* 080ED98C: bl ai_spawnPanelAttackHit_80D07A0 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R6 = r6;
        SYNC_SNAP(R5, R7) LR = (u32)0x80ED990 | 1u;
        CALL_LEAF(ai_spawnPanelAttackHit_80D07A0, 0x80ED990);
        SYNC_CHECK(0x80ED990, R5, R7);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80ED990);
    }
L_080ED990:;
    /* 080ED990: pop {r0,r1,r4,r6} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        r4 = LD32(a + 8);
        r6 = LD32(a + 12);
        SP = a + 16;
    }
    /* 080ED992: add r6, #2 */
    r6 = r6 + 2;
    /* 080ED994: b loc_80ED960 */
    goto L_080ED960;
L_080ED996:;
    /* 080ED996: pop {r4,r6,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r6 = LD32(a + 4);
        u32 t = LD32(a + 8);
        SP = a + 12;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * and LR is kept as GUEST_CALL keeps it
 */
static void ai_woodAttackSpawnPanelHits_typed(u32 attacker_battle_object, u32 ai_attack_vars) {
    R5 = attacker_battle_object;
    R7 = ai_attack_vars;
    u32 return_address = LR;
    run(L_ai_woodAttackSpawnPanelHits);
    LR = return_address;
}

/*
 * ai_woodAttackSpawnPanelHits(r5 = attacker_battle_object, r7 = ai_attack_vars) -> nothing. The other results
 * its contract lists (c v r1 r2 r3 r5 r7 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ai_woodAttackSpawnPanelHits(void) {
    ai_woodAttackSpawnPanelHits_typed(R5, R7);
    return DONE;
}

/* ── aiAttack_tickStepTimerAndExit_80ED998 ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Object flag cleared when the attack ends. */
#define ATTACK_OBJECT_FLAG 0x40

/* Flag-helper values: the sign bit, an all-ones word, and the largest positive s32. */
#define SIGN_BIT_U32     0x80000000u
#define ALL_BITS_U32     0xFFFFFFFFu
#define MAX_POSITIVE_S32 0x7FFFFFFFu

static StepTimerExit step_timer_exit(u32 resultValue, bool n, bool z, bool c, bool v) {
    StepTimerExit result;

    result.resultValue = resultValue;
    result.nzValue = n ? SIGN_BIT_U32 : (z ? 0u : 1u);

    /* Operand pairs whose sum produces each carry/overflow combination */
    if (c && v) {
        result.carryLhs = SIGN_BIT_U32;
        result.carryRhs = SIGN_BIT_U32;
    } else if (c) {
        result.carryLhs = ALL_BITS_U32;
        result.carryRhs = 1;
    } else if (v) {
        result.carryLhs = MAX_POSITIVE_S32;
        result.carryRhs = 1;
    } else {
        result.carryLhs = 0;
        result.carryRhs = 0;
    }
    return result;
}

/* Count down the attack's step timer; once it runs out, end the attack.
 * exitState is filled by the exit routine and left as passed in while the timer is still running. */
StepTimerExit tick_attack_step_timer_sub_80ED998(BattleObject *object, AIAttackVars *attackVars,
                                                 ExitAttackResult *exitState) {
    s32 timeLeft = attackVars->StepTimer - 1;
    attackVars->StepTimer = timeLeft;

    if (timeLeft >= 0) {
        /* Still running: flags are those of the decrement (no borrow, no overflow) */
        return step_timer_exit(timeLeft, false, timeLeft == 0, true, false);
    }

    clear_object_flags(ATTACK_OBJECT_FLAG, object);
    *exitState = exit_attack_state_object_exitAttackState(object);

    /* Ending the attack returns 0 with Z set; C follows the exit routine's carry */
    return step_timer_exit(0, false, true, exitState->carry != 0, false);
}

/* aiAttack_tickStepTimerAndExit_80ED998(object, attack vars) -> exit value, AI data */
Next aiAttack_tickStepTimerAndExit_80ED998(void) {
    ExitAttackResult exitState = {.ai_or_collision_data = R1, .keep_mask = ALL_BITS_U32, .ai_data = 0};
    tick_attack_step_timer_sub_80ED998(G(BattleObject, R5), G(AIAttackVars, R7), &exitState);
    R1 = exitState.ai_or_collision_data;
    R3 = (R3 & exitState.keep_mask) | exitState.ai_data;
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchHitElementStep_80ED9AE ── */
/* the handlers of off_80ED9C0 (typed functions, called directly) */
spawn_countdown_result spawn_then_countdown(u32 ai_data, AIAttackVars *vars, BattleObject *object,
                                            u32 collision_or_cycles, u32 *collision_address);
BarrageStepResult barrage_step_with_element(u32 lastValue, u32 firstSaved, BattleObject *battleObj, u32 secondSaved,
                                            AIAttackVars *attackVars, u32 *spawnElement);
ExitAttackResult attack_wait_then_exit_step(BattleObject *battleObj, AIAttackVars *attackVars);

/* Selectors of off_80ED9C0 (a byte offset; the ROM words, in order: 0x080ed9cd, 0x080eda0f, 0x080edabb). */
enum {
    RUN_AI_ATTACK_SPAWN_TEMP_OBJECT_THEN_COUNTDOWN_80ED9CC = 0,
    RUN_AI_BARRAGE_SPAWN_STEP = 4,
    RUN_BATTLE_AI_ATTACK_WAIT_THEN_EXIT_STEP = 8,
};

/* Run the current step of the AI barrage attack: spawn step, then
 * wait-then-exit step (table off_80ED9C0). */
static void run_barrage_attack_step(AIAttackVars *attack_vars, u32 caller_r4, BattleObject *object, u32 r6In,
                                    u32 *last_value, u32 *last_address) {
    /* the step is stored as a byte offset into the pointer table */
    u32 step = attack_vars->AttackStep;
    /* Step handler pointer table off_80ED9C0 */

    *last_value =
        off_80ED9C0[step / sizeof(*off_80ED9C0)]; /* the original enters the handler with this in the register */
    switch (step) {
    case RUN_AI_ATTACK_SPAWN_TEMP_OBJECT_THEN_COUNTDOWN_80ED9CC: {
        spawn_countdown_result res = spawn_then_countdown(caller_r4, attack_vars, object, *last_value, last_address);
        *last_value = res.last_value;
        break;
    }
    case RUN_AI_BARRAGE_SPAWN_STEP: {
        BarrageStepResult result =
            barrage_step_with_element(*last_value, caller_r4, object, r6In, attack_vars, last_address);
        *last_value = result.last_value;
        break;
    }
    case RUN_BATTLE_AI_ATTACK_WAIT_THEN_EXIT_STEP: {
        ExitAttackResult result = attack_wait_then_exit_step(object, attack_vars);
        *last_value = (*last_value & result.goes_on) | result.ai_or_collision_data;
        *last_address = (*last_address & result.keep_mask) | result.ai_data;
        break;
    }
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b510) */
        break;
    }
}

/* aiAttack_dispatchHitElementStep_80ED9AE(AI attack vars in r7); results are whatever the step handler leaves */
Next aiAttack_dispatchHitElementStep_80ED9AE(void) {
    u32 saved_r6 = R6;
    u32 saved_r4 = R4, saved_r7 = R7;
    run_barrage_attack_step(G(AIAttackVars, R7), R4, G(BattleObject, R5), R6, &R1, &R3);
    R4 = saved_r4;
    R7 = saved_r7;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnTempObjectThenCountdown_80ED9CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
/* generated wrapper: object_setAnimation calls its typed function set_object_animation_object_setAnimation directly (C values, no guest registers) */
static inline void call_object_setAnimation_aiAttack_spawnTempObjectThenCountdown_80ED9CC(u32 animation,
                                                                                          BattleObject *object) {
    set_object_animation_object_setAnimation(object, animation);
}

CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);

SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_aiAttack_spawnTempObjectThenCountdown_80ED9CC(u32 flagBits,
                                                                                     BattleObject *object) {
    SetFlagResult result = object_set_flag1(flagBits, object);
    return (u32)(uintptr_t)result.collisionData;
}

/* aiAttack_spawnTempObjectThenCountdown_80ED9CC
 * On the first run (StepInitialized == 0), spawn the temp attack object and arm the step timer.
 * Then count the step timer down; when it runs out, set the charge cycles to 2 and go on to the next step.
 */

enum {
    SPAWN_ATTACK_ANIMATION = 0xA, /* animation started together with the temp attack object */
    TEMP_ATTACK_PARAMS_aiAttack_spawnTempObjectThenCountdown_80ED9CC =
        0x27,                 /* parameter word of the spawned temp attack object */
    SPAWN_STEP_FRAMES = 1,    /* step timer armed after spawning */
    EXPIRED_CHARGE_CYCLES = 2 /* charge cycles set when the step timer runs out */
};

/* collision_or_cycles: becomes the collision data address after a spawn, and the charge cycle count
 * when the timer runs out. spawn_z: the Z value given to the spawn, as the spawn leaves it.
 * Both stay unchanged on the paths that do not set them. */
static void spawn_temp_attack_and_count_down(AIAttackVars *vars, BattleObject *object, u32 *collision_or_cycles,
                                             u32 *spawn_z) {
    /* Not started yet: spawn the temp attack object once and arm the timer. */
    if (vars->StepInitialized == 0) {
        CounterResult counter;

        call_object_setAnimation_aiAttack_spawnTempObjectThenCountdown_80ED9CC(SPAWN_ATTACK_ANIMATION, object);
        counter = reset_counter_time(object, *spawn_z);
        *spawn_z = counter.collision_address;
        spawn_linked_temp_attack(counter.actor_type_or_mask, (uintptr_t)counter.ai_data, *spawn_z,
                                 TEMP_ATTACK_PARAMS_aiAttack_spawnTempObjectThenCountdown_80ED9CC, object,
                                 (u32 *)&object->AIDataPtr->TempAttackObjectPtr, DEFAULT_COUNTER_TIME_FRAMES, spawn_z);
        *collision_or_cycles = call_object_setFlag1_aiAttack_spawnTempObjectThenCountdown_80ED9CC(
            1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);

        vars->StepInitialized = AI_STEP_INITIALIZED;
        vars->StepTimer = SPAWN_STEP_FRAMES;
    }

    /* Count the step timer down by one. Going from 0 to -1 means the countdown has run out. */
    if (vars->StepTimer-- == 0) {
        vars->ChargeCycles = EXPIRED_CHARGE_CYCLES;
        vars->StepAndInitFlag = AI_ATTACK_STEP_START;
        *collision_or_cycles = EXPIRED_CHARGE_CYCLES;
    }
}

spawn_countdown_result spawn_then_countdown(u32 ai_data, AIAttackVars *vars, BattleObject *object,
                                            u32 collision_or_cycles, u32 *collision_address) {
    spawn_temp_attack_and_count_down(vars, object, &collision_or_cycles, collision_address);
    return (spawn_countdown_result){collision_or_cycles, ai_data, (uintptr_t)vars};
}

Next aiAttack_spawnTempObjectThenCountdown_80ED9CC(void) {
    u32 collision_or_cycles = R1, spawn_z = R3;
    u32 saved_r4 = R4, saved_r7 = R7;
    spawn_temp_attack_and_count_down(G(AIAttackVars, R7), G(BattleObject, R5), &collision_or_cycles, &spawn_z);
    R1 = collision_or_cycles;
    R3 = spawn_z;
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_barrageSpawnStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_barrageSpawnStep(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

spawn_object66_result spawn_object66_linked(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                            BattleObject *ownerObj, u32 damage, BattleObject *relatedObj);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* ai_barrageSpawnStep (080EDA0E): one step of the barrage attack.
 * StepInitialized is the phase: AI_STEP_INITIALIZED = winding up before a shot,
 * AI_BARRAGE_PHASE_REST = resting after a shot, anything else = idle, which arms
 * the attack and falls into the wind-up. */

enum {
    AI_BARRAGE_PHASE_REST = 8,
    AI_BARRAGE_ARM_DELAY = 3,   /* ticks before the first shot */
    AI_BARRAGE_REST_DELAY = 10, /* ticks between shots and during rest */
    AI_BARRAGE_HIT_ELEMENT = 8,
    AI_BARRAGE_SPAWN_Z = 0x10 << 16, /* height of the spawned object */
    AI_BARRAGE_SFX_SPAWN_A = 0xA7 + 0xFF,
    AI_BARRAGE_SFX_SPAWN_B = 0xA8 + 0xFF,
    BYTE_IN_WORD_MASK = 3,
    WORD_BITS = 32
};

/* The target panel row for the user's row and the shots left. The table is read as a
 * word at a byte offset: the aligned word, rotated so the addressed byte comes first. */
static u32 barrage_target_row(s32 offset) {
    u32 word = byte_80EDAB4[offset >> 2];
    u32 shift = (offset & BYTE_IN_WORD_MASK) << 3;
    return (word >> shift) | (word << ((WORD_BITS - shift) % WORD_BITS));
}

/* Spawn one barrage object one column ahead and play its two sound effects. */
static spawn_object66_result barrage_spawn(BattleObject *battleObj, AIAttackVars *attackVars) {
    attackVars->StepTimer = AI_BARRAGE_REST_DELAY;

    u32 spawnColumn = call_object_getFrontDirection_ai_barrageSpawnStep(battleObj) + battleObj->PanelX;
    s32 rowOffset = ((battleObj->PanelY - 1) << 1) + (attackVars->ChargeCycles - 1);
    u32 targetRow = barrage_target_row(rowOffset);
    u32 spawnParams = attackVars->BoostTimerAndStepIndexes;
    u32 damage = attackVars->DamageAndExtraDamage + attackVars->AttackBoost;
    u32 element = attackVars->HitElementFlags;

    spawn_object66_result spawned = spawn_object66_linked(spawnColumn, targetRow, element, AI_BARRAGE_SPAWN_Z,
                                                          spawnParams, battleObj, damage, NULL);

    play_sound_effect(AI_BARRAGE_SFX_SPAWN_A, spawned.panel_y_or_link_flag);
    play_sound_effect(AI_BARRAGE_SFX_SPAWN_B, spawned.panel_y_or_link_flag);
    return spawned;
}

/* The step logic. A shot also reports the element of the spawned object. */
static BarrageStepResult barrage_step(u32 lastValue, BattleObject *battleObj, AIAttackVars *attackVars,
                                      u32 *spawnElement) {
    BarrageStepResult result = {0};
    result.last_value = lastValue;
    u32 phase = attackVars->StepInitialized;

    if (phase != AI_STEP_INITIALIZED && phase != AI_BARRAGE_PHASE_REST) {
        /* Idle: arm the attack. The first shot follows after a short wind-up. */
        attackVars->StepTimer = AI_BARRAGE_ARM_DELAY;
        BattleObject *tempAttack = battleObj->AIDataPtr->TempAttackObjectPtr;
        tempAttack->CurAnim = 1;
        tempAttack->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
        phase = AI_STEP_INITIALIZED;
        result.last_value = BATTLE_OBJ_ANIM_NONE;
    }

    if (phase == AI_STEP_INITIALIZED) {
        s32 windupLeft = attackVars->StepTimer - 1;
        attackVars->StepTimer = windupLeft;
        if (windupLeft >= 0) {
            return result;
        }

        /* Wind-up finished: shoot, then rest. */
        spawn_object66_result spawned = barrage_spawn(battleObj, attackVars);
        result.last_value = spawned.panel_x_or_flags;
        *spawnElement = spawned.element;
        attackVars->StepInitialized = AI_BARRAGE_PHASE_REST;
        attackVars->StepTimer = AI_BARRAGE_REST_DELAY;

        s32 shotsLeft = attackVars->ChargeCycles - 1;
        attackVars->ChargeCycles = shotsLeft;
        if (shotsLeft <= 0) {
            /* Last shot: set the hit element. */
            attackVars->StepAndInitFlag = AI_BARRAGE_HIT_ELEMENT;
        }
        return result;
    }

    /* Resting: count down, then return to idle. */
    s32 restLeft = attackVars->StepTimer - 1;
    attackVars->StepTimer = restLeft;
    if (restLeft <= 0) {
        attackVars->StepInitialized = 0;
    }
    return result;
}

/* Full step: adds the saved values and the attack variables, which are the same on every exit. */
BarrageStepResult barrage_step_with_element(u32 lastValue, u32 firstSaved, BattleObject *battleObj, u32 secondSaved,
                                            AIAttackVars *attackVars, u32 *spawnElement) {
    BarrageStepResult result = barrage_step(lastValue, battleObj, attackVars, spawnElement);
    result.kept_first = firstSaved;
    result.kept_second = secondSaved;
    result.attack_vars = (uintptr_t)attackVars;
    return result;
}

/* The step for callers that have no use for the spawned object's element. */
BarrageStepResult barrage_spawn_step(u32 r1In, u32 r4In, BattleObject *battleObj, u32 r6In, AIAttackVars *attackVars) {
    u32 spawnElement = 0;
    return barrage_step_with_element(r1In, r4In, battleObj, r6In, attackVars, &spawnElement);
}

/* Thin adapter: arguments and results go through the guest registers. */
Next ai_barrageSpawnStep(void) {
    u32 spawnElement = R3;
    BarrageStepResult result =
        barrage_step_with_element(R1, R4, G(BattleObject, R5), R6, G(AIAttackVars, R7), &spawnElement);
    R1 = result.last_value;
    R3 = spawnElement;
    R4 = result.kept_first;
    R6 = result.kept_second;
    R7 = result.attack_vars;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackWaitThenExitStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* battle_aiAttackWaitThenExitStep: count down the attack's wait timer. While it is still running,
 * store the new value. When it hits zero, detach the attack object from the battle object and its AI
 * data, then exit the attack state. */

ExitAttackResult attack_wait_then_exit_step(BattleObject *battleObj, AIAttackVars *attackVars) {
    /* A fresh attack starts the countdown at 4 and marks the element as set. */
    if (attackVars->StepInitialized == 0) {
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_TELEGRAPH;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Count down one step and store it back. */
    u32 timerBefore = attackVars->StepTimer;
    u32 timerAfter = timerBefore - 1;
    attackVars->StepTimer = timerAfter;

    /* bge: the countdown is still running (timer was nonzero). */
    if (timerBefore != 0) {
        return ATTACK_GOES_ON;
    }

    /* Timer expired: detach the attack object, then leave the attack state. */
    battleObj->RelatedObject1Ptr = NULL;
    AIData *aiData = battleObj->AIDataPtr;
    aiData->TempAttackObjectPtr = NULL;

    return exit_attack_state_object_exitAttackState(battleObj);
}

/* battle_aiAttackWaitThenExitStep(r5 = battle object, r7 = AI attack vars) -> r1, r3 */
Next battle_aiAttackWaitThenExitStep(void) {
    ExitAttackResult result = attack_wait_then_exit_step(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = (R1 & result.goes_on) | result.ai_or_collision_data;
    R3 = (R3 & result.keep_mask) | result.ai_data;
    RETURN_TO_CALLER();
}

/* ── ai_hitReactDispatchByElement ── */
/* ai_hitReactDispatchByElement (0x080EDAE0): run the hit-reaction handler for the attack's hit
 * element, then, if the object's AI flags have any of the follow-up bits, fire a chip attack. */

enum {
    /* the attack step is a byte offset into the handler table */
    HANDLER_CHARGED_FOLLOWUP = 0,
    HANDLER_FRONT_PILLAR = 4,
    HANDLER_ATTACK_CLEANUP = 8,

    CHIP_FOLLOWUP_AI_FLAGS = 0x8600, /* AI flags that trigger the follow-up chip attack */
};

AIDataFlags read_ai_data_flags(BattleObject *battle_object);
u32 use_chip_attack(u32 chip_flags, u32 use_delay, u32 difficulty_tier, BattleObject *battle);
ChargedFollowupResult charged_attack_followup(u32 entryR4, BattleObject *battleObj, AIAttackVars *attackVars);
void spawn_front_pillar_region(BattleObject *obj, AIAttackVars *attackVars);
void attack_cleanup_body(BattleObject *battle_object, AIAttackVars *attack_vars);

static u32 dispatch_hit_reaction(AIAttackVars *attack_vars, BattleObject *obj, u32 behavior_value) {
    /* Look up the handler for this attack's attack step and run it. */
    u32 element = attack_vars->AttackStep;

    switch (element) {
    case HANDLER_CHARGED_FOLLOWUP:
        charged_attack_followup(behavior_value, obj, attack_vars);
        break;
    case HANDLER_FRONT_PILLAR:
        spawn_front_pillar_region(obj, attack_vars);
        break;
    case HANDLER_ATTACK_CLEANUP: {
        attack_cleanup_body(obj, attack_vars);
        break;
    }
    default: /* past the end of the table: not a valid attack step */
        break;
    }

    AIDataFlags info = read_ai_data_flags(obj);

    if ((info.flags & CHIP_FOLLOWUP_AI_FLAGS) == 0) {
        return (uintptr_t)info.ai_data;
    }

    /* Follow up with a chip attack: no use delay, difficulty tier 0. */
    return use_chip_attack(info.flags, 0, 0, obj);
}

/* Thin adapter for ai_hitReactDispatchByElement. */
Next ai_hitReactDispatchByElement(void) {
    u32 object = R5, saved_r7 = R7;
    R3 = dispatch_hit_reaction(G(AIAttackVars, saved_r7), G(BattleObject, object), R4);
    R5 = object, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_chargedAttackSpawnFollowup ── */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                    BattleObject *related_obj, u32 *result_addr,
                                                                    u32 orig_r0);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
AllianceNaviStat read_alliance_navi_stat(BattleObject *battleObject, u32 statOffset);
FrontDirection front_direction_of(BattleObject *obj);
BattleObject *spawn_linked_object_sub_80E5D12(u32 x, u32 y, u32 z, u32 params, BattleObject *owner, u32 *linkSlot);

/* ai_chargedAttackSpawnFollowup (080EDB14). StepInitialized == 0: start the attack (spawn the temp
 * attack object, play the cue, arm the step timer). Otherwise count the step timer down; when it
 * expires, reload it from the difficulty table, advance the charge cycle and fire the follow-up shot. */

enum {
    CHARGE_ATTACK_ANIM = 0xA,
    CHARGE_START_SOUND_ai_chargedAttackSpawnFollowup = 0xF8,
    COUNTER_WINDOW_FRAMES_ai_chargedAttackSpawnFollowup = 0x10, /* the default counter time just set on the attacker */
    TEMP_ATTACK_ID_BASE = 7,                                    /* plus the difficulty tier */
    CHARGE_CYCLES_LEAD = 0x14,                                  /* charge cycles end this long before the step timer */
    FOLLOWUP_NAVI_STAT = 0x22,                                  /* navi stat that picks the half of the shot table */
    SHOT_TABLE_TIERS = 4,                                       /* entries per half of the shot table */
    SHOT_X_DISTANCE = 0x50 /* integer part of the 16.16 offset ahead of the attacker */
};

/* Operands of a compare that reproduces a given carry and overflow. */
#define CMP_MOST_NEGATIVE_ai_chargedAttackSpawnFollowup 0x80000000u
#define CMP_MOST_POSITIVE_ai_chargedAttackSpawnFollowup 0x7FFFFFFFu

static void cv_compare_operands(bool carry, bool overflow, u32 *a, u32 *b) {
    if (carry) {
        if (overflow) {
            *a = CMP_MOST_NEGATIVE_ai_chargedAttackSpawnFollowup;
            *b = CMP_MOST_POSITIVE_ai_chargedAttackSpawnFollowup;
        } else {
            *a = 1u;
            *b = 0u;
        }
    } else {
        if (overflow) {
            *a = CMP_MOST_POSITIVE_ai_chargedAttackSpawnFollowup;
            *b = CMP_MOST_NEGATIVE_ai_chargedAttackSpawnFollowup;
        } else {
            *a = 0u;
            *b = 1u;
        }
    }
}

/* previousCollisionAddress: what the counter-time reset hands on to the temp object's spawn
 * when it does not look up the collision data itself. */
static ChargedFollowupResult run_charged_followup(u32 behaviorValue, BattleObject *battleObj, AIAttackVars *attackVars,
                                                  u32 previousCollisionAddress) {
    /* the behaviour value, the attacker and its attack variables are handed back unchanged */
    ChargedFollowupResult res = {behaviorValue, (uintptr_t)battleObj, (uintptr_t)attackVars};

    u8 attackStep = attackVars->StepInitialized;

    if (attackStep == 0) {
        /* Start the attack: flag, animate, spawn the temp attack object, play the cue. */
        object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, battleObj);
        set_object_animation_object_setAnimation(battleObj, CHARGE_ATTACK_ANIM);
        CounterResult counter = reset_counter_time(battleObj, previousCollisionAddress);

        u8 difficultyTier = attackVars->AttackVariant;
        AIData *aiData = battleObj->AIDataPtr;
        SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn = spawn_temp_attack(
            difficultyTier, (uintptr_t)counter.ai_data, counter.collision_address, TEMP_ATTACK_ID_BASE + difficultyTier,
            battleObj, (u32 *)&aiData->TempAttackObjectPtr, COUNTER_WINDOW_FRAMES_ai_chargedAttackSpawnFollowup);
        SoundQueueFlags sound =
            play_sound_effect(CHARGE_START_SOUND_ai_chargedAttackSpawnFollowup, spawn.header_flags_or_slot_mask);

        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_WINDUP_STEP;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;

        u32 lhs = sound.lhs;
        u32 rhs = sound.rhs;
        u32 sum = lhs + rhs;
        cv_compare_operands(sum < lhs, ((~(lhs ^ rhs) & (lhs ^ sum)) >> 31) != 0, &res.cmp_a, &res.cmp_b);
        return res;
    }

    /* Charging: count the step timer down. */
    u16 stepTimer = attackVars->StepTimer;
    s32 countdown = stepTimer - 1;
    attackVars->StepTimer = countdown;

    if (countdown > 0) {
        /* Still counting: flags are those of stepTimer - 1. */
        res.cmp_a = stepTimer;
        res.cmp_b = 1u;
        return res;
    }

    /* Timer expired: reload it from the difficulty table and advance the charge cycle. */
    u8 difficultyTier = attackVars->AttackVariant;
    u16 reloadTime = dword_80EDBC8[difficultyTier];
    attackVars->StepTimer = reloadTime;
    attackVars->ChargeCycles = reloadTime - CHARGE_CYCLES_LEAD;

    BattleObject *tempAttackObj = battleObj->AIDataPtr->TempAttackObjectPtr;
    tempAttackObj->CurAnim++;

    /* A zero stat uses the first half of the shot table, any other value the second. */
    u32 naviStat = read_alliance_navi_stat(battleObj, FOLLOWUP_NAVI_STAT).value;
    u32 tableHalf = 0;
    if (naviStat != 0) {
        tableHalf = SHOT_TABLE_TIERS;
    }
    u8 tierNow = attackVars->AttackVariant;
    u16 hitParam = byte_80EDBB8[tierNow + tableHalf];

    /* Fire the follow-up shot, offset by the facing direction. */
    u32 direction = front_direction_of(battleObj).facing_multiplier;
    u32 xOffset = (SHOT_X_DISTANCE * direction) << 16;
    BattleObject *shot =
        spawn_linked_object_sub_80E5D12(xOffset, 0, 0, hitParam, battleObj, (u32 *)&battleObj->RelatedObject1Ptr);
    battleObj->RelatedObject1Ptr = shot;
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_START;

    res.cmp_a = 1u;
    res.cmp_b = 0u;
    return res;
}

ChargedFollowupResult charged_attack_followup(u32 behaviorValue, BattleObject *battleObj, AIAttackVars *attackVars) {
    /* the attack dispatch runs with the battle state's address as the value handed to the counter-time reset */
    return run_charged_followup(behaviorValue, battleObj, attackVars, (uintptr_t)&eBattleState);
}

/* The unreachable mov/strh after the original's pop is not reproduced. */
Next ai_chargedAttackSpawnFollowup(void) {
    ChargedFollowupResult res = run_charged_followup(R4, G(BattleObject, R5), G(AIAttackVars, R7), R3);
    R4 = res.r4;
    R5 = res.r5;
    R7 = res.r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackSpawnFrontPillarRegion ── */
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
FrontDirection front_direction_of(BattleObject *obj);
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
PanelDataLookup panel_data_lookup(u32 panelX, u32 panelY);
u32 set_object_state8(BattleObject *object);

/* Collision region parameters: the stronger one is used from difficulty tier 3. */
#define PILLAR_REGION_PARAMS_LOW  0x2C05FF04
#define PILLAR_REGION_PARAMS_HIGH 0x2C05FF11

enum {
    PILLAR_HIGH_TIER = 3,
    PILLAR_NAVI_STAT = 0x22,
    PILLAR_COLUMN_HEIGHT = 3,
    PILLAR_PANELS_AHEAD = 2,
    PILLAR_ELEMENT = 5,
    PILLAR_DAMAGE = 2,
    PILLAR_DAMAGE_BOOSTED = 4 /* used when the side's navi stat is set */
};

/* Look up the three panels of column x, starting at row topY. */
static void read_pillar_column(u32 x, u32 topY) {
    for (u32 row = 0; row < PILLAR_COLUMN_HEIGHT; row++) {
        panel_data_lookup(x, topY + row);
    }
}

/* One step of the front pillar attack: spawn the pillar's collision region two panels
 * ahead of the attacker until the step timer runs out, then finish the attack. */
void spawn_front_pillar_region(BattleObject *obj, AIAttackVars *attackVars) {
    if (attackVars->StepTimer-- == 0) {
        BattleObject *related = obj->RelatedObject1Ptr;
        if (related != NULL) {
            set_object_state8(related);
        }
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
        return;
    }

    u32 damage = PILLAR_DAMAGE;
    if (get_alliance_navi_stats_byte(obj, PILLAR_NAVI_STAT) != 0) {
        damage = PILLAR_DAMAGE_BOOSTED;
    }

    u32 regionParams = PILLAR_REGION_PARAMS_LOW;
    if (attackVars->AttackVariant >= PILLAR_HIGH_TIER) {
        regionParams = PILLAR_REGION_PARAMS_HIGH;
    }

    u32 frontDir = front_direction_of(obj).facing_multiplier;
    u32 pillarX = frontDir * PILLAR_PANELS_AHEAD + obj->PanelX;
    u32 panelY = obj->PanelY;
    spawn_collision_region_impl(pillarX, panelY, PILLAR_ELEMENT, 0, regionParams, obj, damage, 0);

    u32 topY = panelY - 1;
    read_pillar_column(pillarX, topY);

    if (attackVars->AttackVariant == PILLAR_HIGH_TIER) {
        /* top tier also checks the column one panel further ahead */
        u32 nextX = front_direction_of(obj).facing_multiplier + pillarX;
        read_pillar_column(nextX, topY);
    }
}

/* ai_attackSpawnFrontPillarRegion(r5 = battle object, r7 = attack vars); r4, r6, r7 are preserved */
Next ai_attackSpawnFrontPillarRegion(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    spawn_front_pillar_region(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = savedR4, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── ai_attackObjectWaitAndCleanup ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* ai_attackObjectWaitAndCleanup (0x080EDC78).
 * AI attack step, run once per frame. On its first frame it advances the temporary
 * attack object to its next animation and arms the step timer. It then counts the
 * timer down; once the timer is already zero, it clears the attack flag, resets the
 * animation, detaches the temporary attack object and exits the attack state. */
void attack_cleanup_body(BattleObject *battle_object, AIAttackVars *attack_vars) {
    AIData *ai_data;

    /* First frame of the attack. */
    if (attack_vars->StepInitialized == 0) {
        BattleObject *temp_attack_object = battle_object->AIDataPtr->TempAttackObjectPtr;
        temp_attack_object->CurAnim++;
        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_INTRO_WAIT;
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Count down; the timer wraps when it expires. */
    if (attack_vars->StepTimer-- != 0) {
        return;
    }

    /* Timer expired: clean up and return control to the AI. */
    clear_object_flags(1u << 22, battle_object);
    set_object_animation_object_setAnimation(battle_object, 0);
    battle_object->RelatedObject1Ptr = NULL;
    ai_data = battle_object->AIDataPtr;
    ai_data->TempAttackObjectPtr = NULL;
    exit_attack_state_object_exitAttackState(battle_object);
}

/* ai_attackObjectWaitAndCleanup(r5 = battle object, r7 = attack vars) */
Next ai_attackObjectWaitAndCleanup(void) {
    attack_cleanup_body(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── airspinAttack_80EDCC0 ── */
/* airspinAttack_80EDCC0 -- AI "air spin" attack dispatcher.
 *
 * The element of the last hit, kept in the AI attack variable block, picks
 * the handler: the Beast PET special attack for the neutral element, the
 * step-timer attack state otherwise.  The element is the byte offset into the
 * handler table at off_80EDCD4. */

void beast_sp_attack_step(BattleObject *obj, AIAttackVars *vars, u32 *data_word, u32 *spawn_extra);
ExitAttackResult ai_attack_step_tick_ai_attack_stepTick_80EDD5C(u32 exit_value, BattleObject *object,
                                                                AIAttackVars *vars);

/* Byte offsets of the handlers in the table. */
enum { HANDLER_BEAST_SP_ATTACK = 0, HANDLER_ATTACK_STEP_TICK = 4 };

typedef struct {
    u32 ai_or_collision_data; /* data address the handler ends with; the table entry if none ran */
    u32 keep_mask;            /* all ones when the attack's flags stay as they were */
    u32 ai_data;              /* the AI data address set by the step tick, or 0 */
} AirspinAttackResult;

/* Look up the per-element handler for the last hit and run it. spawn_extra changes only when the
 * Beast attack spawns something. */
static AirspinAttackResult run_airspin_attack(BattleObject *obj, AIAttackVars *attackVars, u32 *spawn_extra) {
    u32 element = attackVars->AttackStep;
    u32 handler = off_80EDCD4[element / sizeof(*off_80EDCD4)];
    AirspinAttackResult result = {handler, -1, 0};

    switch (element) {
    case HANDLER_BEAST_SP_ATTACK:
        beast_sp_attack_step(obj, attackVars, &result.ai_or_collision_data, spawn_extra);
        break;
    case HANDLER_ATTACK_STEP_TICK: {
        ExitAttackResult tick = ai_attack_step_tick_ai_attack_stepTick_80EDD5C(handler, obj, attackVars);
        result.ai_or_collision_data = tick.ai_or_collision_data;
        result.keep_mask = tick.keep_mask;
        result.ai_data = tick.ai_data;
        break;
    }
    default: /* past the two-entry table: out of domain */
        break;
    }
    return result;
}

/* inputs: r5 = the attacking object, r7 = its AI attack variable block */
Next airspinAttack_80EDCC0(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    AirspinAttackResult result = run_airspin_attack(G(BattleObject, R5), G(AIAttackVars, R7), &R3);
    R1 = result.ai_or_collision_data;
    R3 = (R3 & result.keep_mask) | result.ai_data;
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_beastSpAttackStep ── */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
FrontDirection front_direction_of(BattleObject *obj);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SpawnInitResult_battle_spawnObject9BHeader10 spawn_object_9b_header10(u32 panel_x, u32 panel_y, u32 element,
                                                                      u32 spawn_z, u32 spawn_params,
                                                                      BattleObject *related_object,
                                                                      u32 damage_counter_disabler);
u32 sub_80E025E_typed(u32 a0, u32 a1, u32 a2, u32 a4, u32 a5, u32 a6);

enum {
    BEAST_SP_ATTACK_ANIMATION = 0xC,
    /* ObjectFlags1 bits set when the attack starts, and the one cleared when it expires */
    SP_ATTACK_START_OBJECT_FLAGS = 0x400040,
    SP_ATTACK_END_CLEAR_OBJECT_FLAGS = 0x40,
    SP_ATTACK_SPAWN_HEIGHT = 0,
    /* AttackVariant: which spawn function fires the attack */
    SP_ATTACK_VARIANT_AT_OWN_COLUMN = 0,
    SP_ATTACK_VARIANT_FIRST_PANEL_AHEAD = 1
};

/* Spawn the attack in front of the object, using the variant's spawn function.
 * data_word and spawn_extra are the two words the step leaves for its caller. */
static void fire_beast_sp_attack(BattleObject *obj, AIAttackVars *vars, u32 *data_word, u32 *spawn_extra) {
    u8 variant = vars->AttackVariant;
    u32 facing = front_direction_of(obj).facing_multiplier;
    u32 column = facing + obj->PanelX;
    u32 row = obj->PanelY;
    u32 damage = vars->DamageAndExtraDamage + vars->AttackBoost;
    u32 spawn_params = vars->BoostTimerAndStepIndexes;
    u32 element = vars->HitElementFlags;

    /* The target row and zero stand unless the spawn function replaces them */
    *data_word = row;
    *spawn_extra = 0;

    switch (variant) {
    case SP_ATTACK_VARIANT_AT_OWN_COLUMN: {
        SpawnInitResult_battle_spawnObject9BHeader10 spawn =
            spawn_object_9b_header10(column, row, element, SP_ATTACK_SPAWN_HEIGHT, spawn_params, obj, damage);
        *data_word = spawn.field_address;
        *spawn_extra = spawn.element_or_slot_value;
        break;
    }
    case SP_ATTACK_VARIANT_FIRST_PANEL_AHEAD:
        /* this spawner leaves its own two words behind */
        sub_80E025E_typed(column, row, element, spawn_params, (uintptr_t)obj, damage);
        break;
    default: /* past the end of the spawn table: out of domain */
        break;
    }
}

/* Advance one tick of Beast's special-attack AI: start the pose, fire when the
 * step timer reaches the trigger, and end the attack once the timer runs out. */
void beast_sp_attack_step(BattleObject *obj, AIAttackVars *vars, u32 *data_word, u32 *spawn_extra) {
    /* First tick: set the animation, counter time and flags, start the countdown */
    if (vars->StepInitialized == 0) {
        set_object_animation_object_setAnimation(obj, BEAST_SP_ATTACK_ANIMATION);
        *spawn_extra = reset_counter_time(obj, *spawn_extra).collision_address;
        *data_word = (uintptr_t)object_set_flag1(SP_ATTACK_START_OBJECT_FLAGS, obj).collisionData;
        vars->StepTimer = AI_ATTACK_STEP_TIMER_PERIODIC_RESET;
        vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    if (vars->StepTimer == AI_ATTACK_STEP_TIMER_PERIODIC_TRIGGER) {
        fire_beast_sp_attack(obj, vars, data_word, spawn_extra);
    }

    /* Count down; once the timer passes zero, clear the flag and reset the step */
    if (vars->StepTimer-- == 0) {
        *data_word = clear_object_flags(SP_ATTACK_END_CLEAR_OBJECT_FLAGS, obj).collision_data;
        vars->StepAndInitFlag = AI_ATTACK_STEP_START;
    }
}

/* ai_beastSpAttackStep(r5=obj, r7=vars, r10, lr) -> r1, r3; preserves r4,r6,r7;
 * r5,r8-r12 pass through unchanged. */
Next ai_beastSpAttackStep(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    beast_sp_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3);
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_attack_stepTick_80EDD5C ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

#define WORD_ALL_ONES_ai_attack_stepTick_80EDD5C 0xFFFFFFFF /* a word with every bit set */

/* AI attack step handler.
 *
 * If no attack element is queued yet, seed the step timer with 5 frames and
 * mark the attack as element 4. Then count the step timer down; when it runs
 * out, end the object's current attack.
 *
 * Returns the attack exit's result. While the timer is still counting, the
 * result carries the given exit value and keeps the AI data value as it was. */
ExitAttackResult ai_attack_step_tick_ai_attack_stepTick_80EDD5C(u32 exit_value, BattleObject *object,
                                                                AIAttackVars *vars) {
    /* Element 0 means "nothing chosen yet": start a fresh attack step. */
    if (vars->StepInitialized == 0) {
        vars->StepTimer = AI_ATTACK_STEP_TIMER_SETTLE_DELAY;
        vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Tick the step timer down one frame; nothing else to do while it was still counting. */
    if (vars->StepTimer-- != 0) {
        /* exit value, carry, keep mask, object flags, AI data */
        ExitAttackResult still_counting = {exit_value, 0, WORD_ALL_ONES_ai_attack_stepTick_80EDD5C, 0, 0};
        return still_counting;
    }

    /* Step finished: leave the attack state. */
    return exit_attack_state_object_exitAttackState(object);
}

/* ai_attack_stepTick_80EDD5C(r1, r3, r5, r7) -> r1, r3 (both untouched unless the attack exits) */
Next ai_attack_stepTick_80EDD5C(void) {
    ExitAttackResult result =
        ai_attack_step_tick_ai_attack_stepTick_80EDD5C(R1, G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = result.ai_or_collision_data;
    R3 = (R3 & result.keep_mask) | result.ai_data;
    RETURN_TO_CALLER();
}
