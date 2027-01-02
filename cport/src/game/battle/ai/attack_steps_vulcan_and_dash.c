/*
 * battle/ai/attack_steps_vulcan_and_dash.c
 * Attack steps of the charge shot, Vulcan, WindRack, YoYo, BatCan, dash and Thunder.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── megamanChargeShotAiAttack_80EBE00 ── */
void attack_windup_tick(BattleObject *obj, AIAttackVars *attack, u32 sound_param, u32 spawn_y, u32 spawn_z);
void ai_buster_attack_tick(AIAttackVars *attack, BattleObject *object, u32 sound_param, u32 spawn_y, u32 spawn_z);
u32 tick_charge_battleObject_aiAttackTickCharge_80EBEB2(BattleObject *battleObj, AIAttackVars *attackVars,
                                                        u32 *lastDetail, u32 *checkedIndex);

/* Selectors of off_80EBE14 (a byte offset; the ROM words, in order: battle_aiAttackWindupTick,
 * battle_aiBusterAttackTick_80EBE54, battleObject_aiAttackTickCharge_80EBEB2) */
enum { ATTACK_STEP_WINDUP = 0, ATTACK_STEP_BUSTER = 4, ATTACK_STEP_CHARGE = 8 };

/* One frame of MegaMan's buster shot. The last two values are the position of the muzzle flash. */
static void charge_shot_attack_tick(BattleObject *object, AIAttackVars *attack, u32 sound_param, u32 spawn_y,
                                    u32 spawn_z) {
    u32 unused = 0;
    switch (attack->AttackStep) {
    case ATTACK_STEP_WINDUP:
        attack_windup_tick(object, attack, sound_param, spawn_y, spawn_z);
        break;
    case ATTACK_STEP_BUSTER:
        ai_buster_attack_tick(attack, object, sound_param, spawn_y, spawn_z);
        break;
    case ATTACK_STEP_CHARGE:
        tick_charge_battleObject_aiAttackTickCharge_80EBEB2(object, attack, &unused, &unused);
        break;
    default:
        break; /* past the three entries of the table */
    }
}

Next megamanChargeShotAiAttack_80EBE00(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    charge_shot_attack_tick(G(BattleObject, object), G(AIAttackVars, saved_r7), R2, R8, R9);
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackWindupTick ── */
void ai_buster_attack_tick(AIAttackVars *attack, BattleObject *object, u32 sound_param, u32 spawn_y, u32 spawn_z);

/* First step of the charge shot: wait, then go on with the buster shot in the same frame. */
void attack_windup_tick(BattleObject *obj, AIAttackVars *attack, u32 sound_param, u32 spawn_y, u32 spawn_z) {
    /* First tick: arm the timer and mark the attack as wound up. */
    if (attack->StepInitialized == 0) {
        attack->StepTimer = AI_ATTACK_STEP_TIMER_SETTLE_DELAY;
        attack->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Count down. The timer is tested as a signed value after the decrement,
     * so a timer that reaches zero (or was already zero) fires the attack. */
    s32 remaining = attack->StepTimer - 1;
    attack->StepTimer = remaining;
    if (remaining > 0) {
        return;
    }

    /* Time is up: set the attack step and fire the buster attack. The original
     * stores the step start as one 16-bit value covering AttackStep (low byte)
     * and StepInitialized (high byte); write those two bytes in the same order. */
    attack->AttackStep = AI_ATTACK_STEP_START & 0xFF;
    attack->StepInitialized = AI_ATTACK_STEP_START >> 8;

    ai_buster_attack_tick(attack, obj, sound_param, spawn_y, spawn_z);
}

/* Thin adapter for the guest entry point. */
Next battle_aiAttackWindupTick(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    attack_windup_tick(G(BattleObject, object), G(AIAttackVars, saved_r7), R2, R8, R9);
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_aiBusterAttackTick_80EBE54 ── */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
void clear_attack_var(BattleObject *actor, u32 spawn_y, u32 spawn_z);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
front_scan_result spawn_object_on_front_panel_battle_SpawnObjectOnFrontPanel_800FAAC(u32 attack_boost, u32 damage,
                                                                                     u32 spawn_param, u32 spawn_offset,
                                                                                     BattleObject *owner,
                                                                                     u32 *spawned_param);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);

enum {
    BUSTER_ANIMATION = 0x0E,
    BUSTER_ATTACK_FLAG = 1 << 22,
    BUSTER_SHOT_TICK = 1,
    BUSTER_LAST_TICK = 4,
    BUSTER_SHOT_HEIGHT = 0x180000,
    BUSTER_FLASH_PARAMS = 5,
    BUSTER_SCAN_STRIDE = 6, /* scan table entries per column */
    BUSTER_NEXT_STEP = 8
};

/* One frame of a buster attack: raise the arm, fire on the second frame, go on with the next step after the last. The
 * last two values go to the muzzle flash as its y and z. */
void ai_buster_attack_tick(AIAttackVars *attack, BattleObject *object, u32 sound_param, u32 spawn_y, u32 spawn_z) {
    if (attack->StepInitialized == 0) {
        set_object_animation_object_setAnimation(object, BUSTER_ANIMATION);
        clear_attack_var(object, spawn_y, spawn_z);
        attack->StepInitialized = AI_STEP_INITIALIZED;
        sound_param = object_set_flag1(BUSTER_ATTACK_FLAG, object).flags;
        attack->StepTimer = 0;
    }
    if (attack->StepTimer == BUSTER_SHOT_TICK) {
        play_sound_effect(SOUND_BUSTER_6A, sound_param);
        u32 scan_end = 0;
        front_scan_result shot = spawn_object_on_front_panel_battle_SpawnObjectOnFrontPanel_800FAAC(
            attack->AttackBoost2, attack->Damage, sound_param, BUSTER_SHOT_HEIGHT, object, &scan_end);
        attack->ChargeCycles = shot.table_byte;
        /* the original sets no position for the flash: it gets what the panel scan leaves */
        spawn_linked_temp_attack(shot.index, BUSTER_SCAN_STRIDE, scan_end, BUSTER_FLASH_PARAMS, object,
                                 (u32 *)&object->RelatedObject1Ptr, 0, &scan_end);
    }
    attack->StepTimer++;
    if (attack->StepTimer > BUSTER_LAST_TICK) {
        attack->StepAndInitFlag = BUSTER_NEXT_STEP;
    }
}

Next battle_aiBusterAttackTick_80EBE54(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    ai_buster_attack_tick(G(AIAttackVars, saved_r7), G(BattleObject, object), R2, R8, R9);
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_aiAttackTickCharge_80EBEB2 ── */
u32 cross_navi_table_byte(BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);
bool object_can_move(BattleObject *object);
DirectionInput check_direction_buttons(BattleObject *object, u32 previous_key_mask, u32 object_address);
PanelStepResult_battleObject_tryGetNextPanelInFacingDirection_800F964
try_get_next_panel_in_facing_direction_with_checked_index(u32 facing, BattleObject *object, BattleObject *object_addr,
                                                          u32 caller_saved_a, AIAttackVars *caller_saved_b,
                                                          u32 *checked_index);
u32 alliance_faction_from_battle_object(BattleObject *battleObject);
AttackStepResult_aiAttack_stepStateMachine_80EB04C start_ai_attack_aiAttack_initVarsAndStart_80116AE(
    u32 attackBoost2, u32 duration, u32 difficultyTier, BattleObject *battleObject, u32 callerValue, u32 left_word);

/* Ends the current attack: clears the object's related-object link and the AI's temp
 * attack-object pointer, then runs the attack-exit routine. Updates the checked index
 * the way that routine does (kept, or replaced by the AI data address). */
static void aiAttack_endAttackState(BattleObject *object, u32 *checkedIndex) {
    object->RelatedObject1Ptr = NULL;
    AIData *aiData = object->AIDataPtr;
    aiData->TempAttackObjectPtr = NULL;
    ExitAttackResult exited = exit_attack_state_object_exitAttackState(object);
    *checkedIndex = (*checkedIndex & exited.keep_mask) | exited.ai_data;
}

/* Charge-attack tick for an AI object. Counts the step timer down; when it runs out,
 * the attack ends. Then, if the object can move, a direction is held and that gives a
 * valid next panel, the charge ends and a new attack starts.
 * lastDetail receives the detail word of the last step that ran; checkedIndex is updated
 * by the attack exit and the panel check. Returns the object's address. */
u32 tick_charge_battleObject_aiAttackTickCharge_80EBEB2(BattleObject *battleObj, AIAttackVars *attackVars,
                                                        u32 *lastDetail, u32 *checkedIndex) {
    /* First tick of a charge: load the timer from the charge length */
    if (attackVars->StepInitialized == 0) {
        attackVars->StepTimer = attackVars->ChargeCycles;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Count down; the timer has expired when it was already 0 */
    s32 stepTimer = attackVars->StepTimer - 1;
    attackVars->StepTimer = stepTimer;
    if (stepTimer < 0) {
        aiAttack_endAttackState(battleObj, checkedIndex);
    }

    /* Only act while the object is free to move */
    bool canMove = object_can_move(battleObj);
    *lastDetail = OBJECT_IMMOBILE_FLAGS;
    if (!canMove) {
        return (uintptr_t)battleObj;
    }

    /* Read the held direction (no earlier key mask to hand in); no direction means no attack yet */
    DirectionInput input = check_direction_buttons(battleObj, 0, (uintptr_t)battleObj);
    *lastDetail = input.flag_mask_or_held;
    if (input.direction == 0) {
        return input.object_address;
    }

    /* The panel in that direction must exist */
    PanelStepResult_battleObject_tryGetNextPanelInFacingDirection_800F964 step =
        try_get_next_panel_in_facing_direction_with_checked_index(input.direction, battleObj, battleObj,
                                                                  input.direction, attackVars, checkedIndex);
    *lastDetail = step.y_or_blocked_word;
    if (step.panel_x == 0) {
        return step.object_after;
    }

    /* End the charge and start the attack */
    aiAttack_endAttackState(battleObj, checkedIndex);

    u32 crossNaviByte = cross_navi_table_byte(battleObj);
    u32 faction = alliance_faction_from_battle_object(battleObj);
    AttackStepResult_aiAttack_stepStateMachine_80EB04C started = start_ai_attack_aiAttack_initVarsAndStart_80116AE(
        input.direction, crossNaviByte, faction, battleObj, input.direction, *checkedIndex);
    *lastDetail = started.detail;
    *checkedIndex = started.left_word;
    return step.object_after;
}

/* The charge tick for callers that only need the object's address back. */
u32 aiAttack_tickCharge(BattleObject *battleObj, u32 entryParam, AIAttackVars *attackVars) {
    (void)entryParam; /* no step of the tick reads it */
    u32 lastDetail = 0;
    u32 checkedIndex = 0;
    return tick_charge_battleObject_aiAttackTickCharge_80EBEB2(battleObj, attackVars, &lastDetail, &checkedIndex);
}

Next battleObject_aiAttackTickCharge_80EBEB2(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    R5 = tick_charge_battleObject_aiAttackTickCharge_80EBEB2(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3);
    R4 = saved_r4;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackHandlerDispatch_80EBF10 ── */
ChargedSpawnerResult ai_chargedRepeatSpawner(BattleObject *battleObj, AIAttackVars *attackVars, u32 firstLeftover,
                                             u32 secondLeftover, u32 *spawnDamage);
ExitAttackResult ai_wind_rack_attack_step(BattleObject *battleObject, u32 heldValue, AIAttackVars *attackVars);
GenericSpawnResult genericSpawnAndCountdown(u32 collisionAddress, u32 spawnZ, BattleObject *object,
                                            AIAttackVars *aiVars);

/* Kinds of spawning attack: byte offsets into the handler table */
enum { SPAWN_ATTACK_GENERIC = 0, SPAWN_ATTACK_CHARGED = 4, SPAWN_ATTACK_WIND_RACK = 8 };

/* Run the handler of the attack. LAST_VALUE and LAST_ADDRESS get what the handler leaves. */
static void run_spawning_attack(BattleObject *object, AIAttackVars *attack, u32 *last_value, u32 *last_address,
                                u32 *spawn_damage) {
    u32 kind = attack->AttackStep;
    *last_value = spawning_attack_handlers[kind / sizeof(*spawning_attack_handlers)];
    switch (kind) {
    case SPAWN_ATTACK_GENERIC: {
        GenericSpawnResult result = genericSpawnAndCountdown(*last_value, *last_address, object, attack);
        *last_value = result.collisionAddress;
        *last_address = result.spawnZ;
        break;
    }
    case SPAWN_ATTACK_CHARGED: {
        ChargedSpawnerResult result = ai_chargedRepeatSpawner(object, attack, *last_value, *last_address, spawn_damage);
        *last_value = result.firstLeftover;
        *last_address = result.secondLeftover;
        break;
    }
    case SPAWN_ATTACK_WIND_RACK: {
        ExitAttackResult result = ai_wind_rack_attack_step(object, *last_value, attack);
        *last_value = result.ai_or_collision_data;
        *last_address = (*last_address & result.keep_mask) | result.ai_data;
        break;
    }
    default: /* past the end of the table */
        break;
    }
}

/* battle_aiAttackHandlerDispatch_80EBF10(r5 = battle object, r7 = attack vars) -> r1, r3 */
Next battle_aiAttackHandlerDispatch_80EBF10(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    run_spawning_attack(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3, &R6);
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_genericSpawnAndCountdown_80EBF30 ── */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

/* aiAttack_genericSpawnAndCountdown_80EBF30 (0x080EBF30)
 *
 * On the first step (StepInitialized == 0), play the attack animation, reset the
 * counter, spawn the attack object (its pointer is stored in the AI data), set
 * the bit-22 object flag, and move to the next element with a one-step timer.
 * Every step, including the first, counts the step timer down, and when it runs
 * out the attack step is set back to its start value.
 */

enum {
    COUNTER_TIME_FRAMES_aiAttack_genericSpawnAndCountdown_80EBF30 =
        0x10, /* what reset_counter_time() sets; the spawn is handed it too */
    ATTACK_SPAWN_ANIMATION = 0xA,
    ATTACK_SPAWN_PARAMS_aiAttack_genericSpawnAndCountdown_80EBF30 = 0xD,
    ATTACK_STEP_FRAMES_aiAttack_genericSpawnAndCountdown_80EBF30 = 1
};

GenericSpawnResult genericSpawnAndCountdown(u32 collisionAddress, u32 spawnZ, BattleObject *object,
                                            AIAttackVars *aiVars) {
    GenericSpawnResult result = {collisionAddress, spawnZ};

    if (aiVars->StepInitialized == 0) {
        set_object_animation_object_setAnimation(object, ATTACK_SPAWN_ANIMATION);
        CounterResult counter = reset_counter_time(object, result.spawnZ);

        /* The spawn takes its position and incoming value from what the counter reset produced. */
        result.spawnZ = counter.collision_address;
        spawn_linked_temp_attack(counter.actor_type_or_mask, (uintptr_t)counter.ai_data, result.spawnZ,
                                 ATTACK_SPAWN_PARAMS_aiAttack_genericSpawnAndCountdown_80EBF30, object,
                                 (u32 *)&object->AIDataPtr->TempAttackObjectPtr,
                                 COUNTER_TIME_FRAMES_aiAttack_genericSpawnAndCountdown_80EBF30, &result.spawnZ);

        SetFlagResult flagged = object_set_flag1(1 << OBJECT_FLAGS_UNK_BIT_22_BIT, object);
        result.collisionAddress = (uintptr_t)flagged.collisionData;

        aiVars->StepInitialized = AI_STEP_INITIALIZED;
        aiVars->StepTimer = ATTACK_STEP_FRAMES_aiAttack_genericSpawnAndCountdown_80EBF30;
    }

    /* Count the step timer down. When the new value is negative, restart the step. */
    s32 timer = aiVars->StepTimer - 1;
    aiVars->StepTimer = timer;
    if (timer < 0) {
        aiVars->StepAndInitFlag = AI_ATTACK_STEP_START;
    }

    return result;
}

/* aiAttack_genericSpawnAndCountdown_80EBF30: r5 = battle object, r7 = AI attack vars.
 * r4 and r7 keep their entry values; r1 and r3 change only on the first step. */
Next aiAttack_genericSpawnAndCountdown_80EBF30(void) {
    u32 savedR4 = R4;
    u32 savedR7 = R7;
    GenericSpawnResult res = genericSpawnAndCountdown(R1, R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = res.collisionAddress;
    R3 = res.spawnZ;
    R4 = savedR4;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── ai_attackChargedRepeatSpawner ── */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
PositiveRngResult step_positive_rng(void);
FrontDirection front_direction_of(BattleObject *obj);
SpawnT3Result spawn_t3_then_init(u32 owner_obj, u32 spawn_a, u32 spawn_b, u32 arg3, u32 arg4, BattleObject *init_arg,
                                 u32 damage);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum { CHARGE_ANIMATION = 0xD, SPAWN_PARAM_CHOICE_MASK = 3, SPAWN_PARAM_SHIFT = 16, CHARGED_SPAWN_SOUND = 0xB9 };

/* Values the attack step hands back to its caller: two words left over from the last call
 * that produced them. */
/* One spawn tick of the charged attack: pick a random spawn parameter, fire a spawn in front of
 * the boss, play the charge sound, and count down the charge. When the charge runs out,
 * advance the attack to its next step. The damage is also stored in spawnDamage before the
 * spawn, where the spawn initializer picks it up. */
static void fire_charged_spawn(BattleObject *battleObj, AIAttackVars *attackVars, u32 *spawnDamage,
                               ChargedSpawnerResult *result) {
    u32 choice = step_positive_rng().value & SPAWN_PARAM_CHOICE_MASK;
    u32 spawnParam = dword_80EBFF0[choice] << SPAWN_PARAM_SHIFT;

    u32 column = front_direction_of(battleObj).facing_multiplier + battleObj->PanelX;
    u32 row = battleObj->PanelY;
    u32 attackBoost2 = attackVars->BoostTimerAndStepIndexes;
    u32 damage = attackVars->DamageAndExtraDamage + attackVars->AttackBoost;
    u32 initFlag = attackVars->HitElementFlags;

    *spawnDamage = damage;
    SpawnT3Result spawned = spawn_t3_then_init(column, row, initFlag, spawnParam, attackBoost2, battleObj, damage);
    result->firstLeftover = spawned.out_first;
    result->secondLeftover = spawned.out_third;

    /* The sound call takes the second value the spawn returned as its parameter. */
    play_sound_effect(CHARGED_SPAWN_SOUND, spawned.out_second);

    s32 chargeLeft = attackVars->ChargeCycles - 1;
    attackVars->ChargeCycles = chargeLeft;
    if (chargeLeft <= 0) {
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
    }
}

/* Charged repeat attack: on the first tick, load the charge length for the difficulty
 * tier and start the charge animation. Every time the step timer runs out, reset it and
 * fire one spawn. */
ChargedSpawnerResult ai_chargedRepeatSpawner(BattleObject *battleObj, AIAttackVars *attackVars, u32 firstLeftover,
                                             u32 secondLeftover, u32 *spawnDamage) {
    ChargedSpawnerResult result = {firstLeftover, secondLeftover};

    if (attackVars->StepInitialized == 0) {
        u8 difficultyTier = attackVars->AttackVariant;
        attackVars->ChargeCycles = dword_80EBFEC[difficultyTier];

        /* Bump the counter at +0x10 of the temp attack object. */
        BattleObject *tempAttack = battleObj->AIDataPtr->TempAttackObjectPtr;
        tempAttack->CurAnim++;

        result.firstLeftover = set_object_animation_object_setAnimation(battleObj, CHARGE_ANIMATION).nameId;
        attackVars->StepTimer = 0;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Count the step timer down; it is negative when this tick should fire. */
    s32 stepTimer = attackVars->StepTimer - 1;
    attackVars->StepTimer = stepTimer;
    if (stepTimer < 0) {
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_INTRO_WAIT;
        fire_charged_spawn(battleObj, attackVars, spawnDamage, &result);
    }

    return result;
}

Next ai_attackChargedRepeatSpawner(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    ChargedSpawnerResult result = ai_chargedRepeatSpawner(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3, &R6);
    R1 = result.firstLeftover;
    R3 = result.secondLeftover;
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_aiWindRackAttackStep_80EBFF4 ── */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum { WIND_RACK_ATTACK_ANIMATION = 10 };

/* keep_mask value that leaves the caller's earlier values as they were */
#define KEEP_ALL_BITS 0xFFFFFFFF

/* Wind Rack attack step (bn6f 080EBFF4).
 * Returns what ending the attack state reports. While the attack goes on, the result carries
 * the held value (or the one from starting the animation) and keeps the other values as they were. */
ExitAttackResult ai_wind_rack_attack_step(BattleObject *battleObject, u32 heldValue, AIAttackVars *attackVars) {
    /* First step of the attack: play the wind animation and arm the step timer. */
    if (attackVars->StepInitialized == 0) {
        BattleObject *tempAttackObject = battleObject->AIDataPtr->TempAttackObjectPtr;
        tempAttackObject->CurAnim++;

        heldValue = set_object_animation_object_setAnimation(battleObject, WIND_RACK_ATTACK_ANIMATION).nameId;
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_INTRO_WAIT;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Count the step timer down. When it goes below zero, end the attack state. */
    s32 stepTimer = attackVars->StepTimer - 1;
    attackVars->StepTimer = stepTimer;
    if (stepTimer >= 0) {
        return (ExitAttackResult){heldValue, 0, KEEP_ALL_BITS, 0, 0};
    }

    /* Clear the links to the attack objects before leaving the state. */
    battleObject->RelatedObject1Ptr = NULL;
    battleObject->AIDataPtr->TempAttackObjectPtr = NULL;

    return exit_attack_state_object_exitAttackState(battleObject);
}

/* battle_aiWindRackAttackStep_80EBFF4: r5 = battle object, r7 = attack vars -> r1 r3 r6 r7 */
Next battle_aiWindRackAttackStep_80EBFF4(void) {
    ExitAttackResult result = ai_wind_rack_attack_step(G(BattleObject, R5), R1, G(AIAttackVars, R7));
    R1 = result.ai_or_collision_data;
    R3 = (R3 & result.keep_mask) | result.ai_data;
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchStrikeOrCleanupStep_80EC02A ── */

/* the handlers of off_80EC03C (typed functions, called directly) */
void ai_enemy_front_step_strike(BattleObject *battleObj, AIAttackVars *attackVars, u32 *last_value,
                                u32 *collision_address);
ExitAttackResult ai_attack_cleanup_wait(BattleObject *battle_obj, AIAttackVars *attack_vars);

/* Selectors of off_80EC03C (a byte offset; the ROM words, in order: 0x080ec045, 0x080ec0c1). */
enum {
    RUN_AI_ENEMY_FRONT_STEP_STRIKE = 0,
    RUN_AI_ATTACK_CLEANUP_WAIT = 4,
};

/* Front-step strike attack: run the current step of the attack
 * (0 = step in front of the enemy and strike, 4 = cleanup and wait).
 * The step byte is a byte offset into the handler table; the disassembly
 * labels this field AttackStep. */
static void run_front_step_strike(AIAttackVars *attack_vars, BattleObject *object, u32 *last_value, u32 *last_address) {
    u32 step_offset = attack_vars->AttackStep;

    *last_value =
        off_80EC03C[step_offset / sizeof(*off_80EC03C)]; /* the original enters the handler with this in the register */
    switch (step_offset) {
    case RUN_AI_ENEMY_FRONT_STEP_STRIKE:
        ai_enemy_front_step_strike(object, attack_vars, last_value, last_address);
        break;
    case RUN_AI_ATTACK_CLEANUP_WAIT: {
        ExitAttackResult result = ai_attack_cleanup_wait(object, attack_vars);
        *last_value = (*last_value & result.goes_on) | result.ai_or_collision_data;
        *last_address = (*last_address & result.keep_mask) | result.ai_data;
        break;
    }
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b550) */
        break;
    }
}

/* aiAttack_dispatchStrikeOrCleanupStep_80EC02A(r7 = AI attack vars); the other registers pass through to the step handler */
Next aiAttack_dispatchStrikeOrCleanupStep_80EC02A(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    run_front_step_strike(G(AIAttackVars, R7), G(BattleObject, R5), &R1, &R3);
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_enemyFrontStepStrike ── */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
FrontDirection front_direction_of(BattleObject *obj);
SpawnType52Result spawn_battle_type52(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *owner,
                                      u32 damageCounterDisabler, u32 extraWord);
BStrikeOutcome spawn_b_strike(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams, BattleObject *owner,
                              u32 damageCounterDisabler, u32 extraWord);

enum { FRONT_STEP_STRIKE_ANIMATION = 0xA, STEP_HELPER_PARAMS = 0xE, STRIKE_SPAWN_Z = 0x1B << 16 };

/* ai_enemyFrontStepStrike: 080EC044-080EC0C0 THUMB, bn6f asm31.s:120477
 *
 * Enemy attack that steps forward and strikes. On the first frame of the attack
 * (StepInitialized == 0) it plays the animation, spawns the step-strike helper,
 * and creates the strike object for the tile in front. It then arms the step
 * timer and marks the attack as started. Every frame, if the battle object has
 * no related strike object, it goes on to the next step.
 * The strike spawn's outcome is returned; on later frames the passed-in one is
 * returned unchanged. */
static u32 run_front_step_strike_ai_enemyFrontStepStrike(BattleObject *battleObj, AIAttackVars *attackVars,
                                                         u32 flagsOrPanel, u32 *collision_address) {
    if (attackVars->StepInitialized == 0) {
        set_object_animation_object_setAnimation(battleObj, FRONT_STEP_STRIKE_ANIMATION);

        /* Spawn the step helper, using the counter-time result as its position. */
        CounterResult counter = reset_counter_time(battleObj, *collision_address);
        u32 helperZ = counter.collision_address;
        spawn_linked_temp_attack(counter.actor_type_or_mask, (uintptr_t)counter.ai_data, helperZ, STEP_HELPER_PARAMS,
                                 battleObj, (u32 *)&battleObj->AIDataPtr->TempAttackObjectPtr,
                                 DEFAULT_COUNTER_TIME_FRAMES, &helperZ);

        object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, battleObj);

        /* Target tile: panel X plus the facing offset, panel Y as is. */
        u32 targetX = front_direction_of(battleObj).facing_multiplier + battleObj->PanelX;
        u32 targetY = battleObj->PanelY;
        u32 attackBoost2 = attackVars->BoostTimerAndStepIndexes;
        u32 damage = attackVars->DamageAndExtraDamage + attackVars->AttackBoost;
        u32 relatedSlot = (uintptr_t)&battleObj->RelatedObject1Ptr;

        /* Difficulty tier 1 uses the alternate strike; the others use the standard one. */
        if (attackVars->AttackVariant == 1) {
            BStrikeOutcome strike =
                spawn_b_strike(targetX, targetY, 0, STRIKE_SPAWN_Z, attackBoost2, battleObj, damage, relatedSlot);
            battleObj->RelatedObject1Ptr = strike.object;
            flagsOrPanel = strike.panelXOrInitValue;
            *collision_address = strike.element;
        } else {
            SpawnType52Result outcome =
                spawn_battle_type52(targetX, targetY, 0, STRIKE_SPAWN_Z, attackBoost2, battleObj, damage, relatedSlot);
            /* this spawn hands the object back as its address */
            *(u32 *)&battleObj->RelatedObject1Ptr = outcome.object;
            flagsOrPanel = outcome.flags_or_panel_x;
            *collision_address = outcome.element;
        }

        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* No strike object is attached: go on to the next step. */
    if (battleObj->RelatedObject1Ptr == NULL) {
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_START;
    }
    return flagsOrPanel;
}

/* The same; LAST_VALUE is kept or replaced as above. */
void ai_enemy_front_step_strike(BattleObject *battleObj, AIAttackVars *attackVars, u32 *last_value,
                                u32 *collision_address) {
    *last_value = run_front_step_strike_ai_enemyFrontStepStrike(battleObj, attackVars, *last_value, collision_address);
}

/* ai_enemyFrontStepStrike(r5 = battle object, r7 = attack vars) -> r1, r3 */
Next ai_enemyFrontStepStrike(void) {
    ai_enemy_front_step_strike(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3);
    RETURN_TO_CALLER();
}

/* ── ai_attackCleanupWait ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* ai_attackCleanupWait: 080EC0C0-080EC0E6 THUMB, bn6f asm31.s:120543
 *
 * Cleanup state of an attack AI. On the first tick it arms a short countdown
 * and marks the attack element as cleaning up. Each tick it counts down; when
 * the countdown has run out, it clears the object's links to its attack and
 * leaves the attack state. */
#define CLEANUP_WAIT_FRAMES 5

ExitAttackResult ai_attack_cleanup_wait(BattleObject *battle_obj, AIAttackVars *attack_vars) {
    s32 timer;
    AIData *ai_data;

    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepTimer = CLEANUP_WAIT_FRAMES;
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Count down one frame. The timer wraps to -1 when it was already 0. */
    timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;
    if (timer >= 0) {
        return ATTACK_GOES_ON;
    }

    /* Countdown finished: detach the attack from the object and leave the attack state. */
    battle_obj->RelatedObject1Ptr = NULL;
    ai_data = battle_obj->AIDataPtr;
    ai_data->TempAttackObjectPtr = NULL;
    return exit_attack_state_object_exitAttackState(battle_obj);
}

/* ai_attackCleanupWait(r5 = battle object, r7 = AI attack vars) -> r1, r3 */
Next ai_attackCleanupWait(void) {
    ExitAttackResult result = ai_attack_cleanup_wait(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = (R1 & result.goes_on) | result.ai_or_collision_data;
    R3 = (R3 & result.keep_mask) | result.ai_data;
    RETURN_TO_CALLER();
}

/* ── battle_aiRunMultishotAttackStep_80EC0E6 ── */
void set_attack_charge(AIAttackVars *attack_vars);
void fire_multishot_step(BattleObject *object, AIAttackVars *attack, u32 sound_param, u32 *last_value,
                         u32 *last_address);
ExitAttackResult ai_attackRecoverWait_step(BattleObject *object, AIAttackVars *attack);

/* Byte offsets of the attack steps into the ROM's handler table */
enum { STEP_SET_CHARGE = 0, STEP_MULTISHOT = 4, STEP_RECOVER_WAIT = 8 };

/* log2 of the size of one handler table entry, to turn a byte offset into an index */
enum { HANDLER_ENTRY_SHIFT = 2 };

/* Run the current step of a multishot attack: set the charge, fire the shots,
 * then wait out the recovery.
 * The pointed-to values are what the step leaves behind for the caller; apart from
 * the handler address, each is written only where the step hands back a value of its own. */
static void run_multishot_attack_step(AIAttackVars *attack_vars, const u32 *step_handlers, BattleObject *object,
                                      u32 sound_param, u32 *table_value, u32 *battle_value) {
    /* Despite its name, this field holds the step as a byte offset into the handler table */
    u32 step = attack_vars->AttackStep;
    u32 handler = step_handlers[step >> HANDLER_ENTRY_SHIFT];

    /* the handler's own address is left behind unless the step replaces it */
    *table_value = handler;

    switch (step) {
    case STEP_SET_CHARGE:
        set_attack_charge(attack_vars);
        *table_value = A_off_80EC118; /* charge table of the attack variants */
        break;
    case STEP_MULTISHOT:
        fire_multishot_step(object, attack_vars, sound_param, table_value, battle_value);
        break;
    case STEP_RECOVER_WAIT: {
        ExitAttackResult recover = ai_attackRecoverWait_step(object, attack_vars);
        *table_value = (*table_value & recover.goes_on) | recover.ai_or_collision_data;
        *battle_value = (*battle_value & recover.keep_mask) | recover.ai_data;
        break;
    }
    default: /* past the end of the handler table: out of domain */
        break;
    }
}

/* battle_aiRunMultishotAttackStep_80EC0E6(r7 = AI attack vars); registers are whatever the step handler leaves */
Next battle_aiRunMultishotAttackStep_80EC0E6(void) {
    u32 entry_r4 = R4, saved_r6 = R6;
    run_multishot_attack_step(G(AIAttackVars, R7), G(u32, A_off_80EC0F8), G(BattleObject, R5), R2, &R1, &R3);
    R4 = entry_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_aiSetAttackCharge ── */
/* Element value stored for the charge attack. */
#define CHARGE_ATTACK_STEP_battle_aiSetAttackCharge 4

/* Set up an AI attack's charge: the number of charge cycles depends on the AI's difficulty tier (table
 * of one byte per tier). */
void set_attack_charge(AIAttackVars *attack_vars) {
    u32 tier = attack_vars->AttackVariant;
    /* Charge cycles per difficulty tier (ROM byte table) */
    u32 charge_cycles = off_80EC118[tier];

    attack_vars->ChargeCycles = charge_cycles;
    /* The original stores one halfword at offset 0: attack step in the low byte,
     * zero in the attack element byte. */
    attack_vars->AttackStep = CHARGE_ATTACK_STEP_battle_aiSetAttackCharge;
    attack_vars->StepInitialized = 0;
}

Next battle_aiSetAttackCharge(void) {
    set_attack_charge(G(AIAttackVars, R7));
    R1 = A_off_80EC118;
    RETURN_TO_CALLER();
}

/* ── ai_windupThenMultishotStep_80EC11C ── */
void reset_battle_object_phase(BattleObject *battle_object);
CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);
u32 spawn_child_object_sub_80C5176(u32 x, u32 y, u32 z, u32 spawnArg3, u32 spawnArg4, BattleObject *parent, u32 damage);

enum {
    MULTISHOT_ATTACK_PARAMS = 0xF,
    MULTISHOT_SOUND = 0xAE,
    MULTISHOT_BOOSTED_VARIANT = 3, /* its boost depends on the shots that are left */
    MULTISHOT_Z = 0x180000,
    MULTISHOT_FRAMES_PER_SHOT = 0xF
};

/* First frame of a shot: wind up and spawn the temporary attack object. */
static void start_multishot(BattleObject *object, AIAttackVars *attack, u32 *last_value, u32 *last_address) {
    set_object_animation_object_setAnimation(object, CUR_ANIM_WINDUP);
    if (object->RelatedObject2Ptr != NULL) {
        object->RelatedObject2Ptr->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    }
    CounterResult counter = reset_counter_time(object, *last_address);
    attack->StepTimer = 0;
    BattleObject *previous = object->RelatedObject1Ptr;
    reset_battle_object_phase(previous);
    u32 attack_x = previous != NULL ? PHASE_NOT_INITIALIZED : counter.actor_type_or_mask;
    spawn_linked_temp_attack(attack_x, (uintptr_t)counter.ai_data, counter.collision_address, MULTISHOT_ATTACK_PARAMS,
                             object, (u32 *)&object->RelatedObject1Ptr, (uintptr_t)previous, last_address);
    *last_value = (uintptr_t)object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object).collisionData;
    attack->StepInitialized = AI_STEP_INITIALIZED;
}

/* Spawn the shot on the panel in front. */
static void fire_multishot(BattleObject *object, AIAttackVars *attack, u32 sound_param, u32 *last_value,
                           u32 *last_address) {
    play_sound_effect(MULTISHOT_SOUND, sound_param);
    if (attack->AttackVariant == MULTISHOT_BOOSTED_VARIANT) {
        u32 boost = multishot_boosts[attack->ChargeCycles - 1];
        attack->AttackBoost2 = boost;
        attack->TimerOrCycles = boost >> 8;
    }
    u32 element = attack->HitElementFlags;
    *last_value = spawn_child_object_sub_80C5176(front_direction_of(object).facing_multiplier + object->PanelX,
                                                 object->PanelY, element, MULTISHOT_Z, attack->BoostTimerAndStepIndexes,
                                                 object, attack->DamageAndExtraDamage + attack->AttackBoost);
    *last_address = element;
}

/* Attack step that fires ChargeCycles shots, each after a windup. SOUND_PARAM goes with the sound. LAST_VALUE and
 * LAST_ADDRESS get what the last call leaves, if any. */
void fire_multishot_step(BattleObject *object, AIAttackVars *attack, u32 sound_param, u32 *last_value,
                         u32 *last_address) {
    if (attack->StepInitialized == 0) {
        start_multishot(object, attack, last_value, last_address);
        return;
    }
    if (attack->StepTimer == AI_ATTACK_STEP_TIMER_SETTLE_DELAY) {
        fire_multishot(object, attack, sound_param, last_value, last_address);
    }
    u32 frame = attack->StepTimer + 1;
    attack->StepTimer = frame;
    if (frame != MULTISHOT_FRAMES_PER_SHOT) {
        return;
    }
    s32 shots_left = attack->ChargeCycles - 1;
    attack->ChargeCycles = shots_left;
    if (shots_left > 0) {
        attack->StepInitialized = 0; /* the next shot */
    } else {
        attack->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
    }
}

/* ai_windupThenMultishotStep_80EC11C(r5 = battle object, r7 = attack vars, r2) -> r1, r3 */
Next ai_windupThenMultishotStep_80EC11C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    fire_multishot_step(G(BattleObject, R5), G(AIAttackVars, R7), R2, &R1, &R3);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackRecoverWait ── */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum { ATTACK_STEP_TIMER_START = 0x14, RECOVERY_WAIT_PRESERVE_MASK = 0xFFFFFFFFu };

/* Wait for attack recovery to finish, then clear the animation and attack links
 * before leaving the attack state. */
ExitAttackResult ai_attackRecoverWait_step(BattleObject *object, AIAttackVars *attack) {
    /* Start the recovery timer on first entry. */
    if (attack->StepInitialized == 0) {
        attack->StepTimer = ATTACK_STEP_TIMER_START;
        attack->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Recovery ends when the timer counts down past zero. */
    s32 remaining = attack->StepTimer - 1;
    attack->StepTimer = remaining;
    if (remaining >= 0) {
        return (ExitAttackResult){.keep_mask = RECOVERY_WAIT_PRESERVE_MASK, .goes_on = RECOVERY_WAIT_PRESERVE_MASK};
    }

    set_object_animation_object_setAnimation(object, 0);
    object->RelatedObject1Ptr = NULL;
    AIData *aiData = object->AIDataPtr;
    aiData->TempAttackObjectPtr = NULL;

    return exit_attack_state_object_exitAttackState(object);
}

Next ai_attackRecoverWait(void) {
    ExitAttackResult result = ai_attackRecoverWait_step(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = (R1 & result.goes_on) | result.ai_or_collision_data;
    R3 = (R3 & result.keep_mask) | result.ai_data;
    RETURN_TO_CALLER();
}

/* ── ai_attackElementStepDispatch ── */

/* the handlers of off_80EC204 (typed functions, called directly) */
DashStepRegs ai_dash_attack_step(u32 r1_in, u32 r3_in, BattleObject *obj, AIAttackVars *vars);
u32 ai_attack_accel_x_step(BattleObject *battleObj, AIAttackVars *attackVars, CollisionPanelsResult *panels);
AttackLandResult ai_attack_land_step(BattleObject *obj, AIAttackVars *vars);

/* Selectors of off_80EC204 (a byte offset; the ROM words, in order: 0x080ec211, 0x080ec2a5, 0x080ec2eb). */
enum {
    RUN_AI_DASH_ATTACK_STEP = 0,
    RUN_AI_ATTACK_ACCEL_XSTEP = 4,
    RUN_AI_ATTACK_LAND = 8,
};

/* Run the current step of an attack according to its attack step:
 * dash attack, accelerating X movement, or landing.
 * AttackStep is stored as a byte offset into a ROM table of code pointers. */
static void attack_step_dispatch(AIAttackVars *attackVars, BattleObject *object, u32 *last_value, u32 *last_address) {
    u32 elementOffset = attackVars->AttackStep;
    /* ROM table of per-element step code pointers */

    *last_value = off_80EC204[elementOffset /
                              sizeof(*off_80EC204)]; /* the original enters the handler with this in the register */
    switch (elementOffset) {
    case RUN_AI_DASH_ATTACK_STEP: {
        DashStepRegs regs = ai_dash_attack_step(*last_value, *last_address, object, attackVars);
        *last_value = regs.last_value;
        *last_address = regs.last_address;
        break;
    }
    case RUN_AI_ATTACK_ACCEL_XSTEP: {
        CollisionPanelsResult panels = PANELS_NOT_UPDATED;
        *last_value = ai_attack_accel_x_step(object, attackVars, &panels);
        *last_address = (*last_address & ~panels.done_mask) | panels.old_y;
        break;
    }
    case RUN_AI_ATTACK_LAND: {
        AttackLandResult result = ai_attack_land_step(object, attackVars);
        *last_value = (*last_value & result.exitDataKeepMask) | result.exitDataBits;
        *last_address = (*last_address & result.aiDataKeepMask) | result.aiDataBits;
        break;
    }
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b550) */
        break;
    }
}

/* ai_attackElementStepDispatch(AI attack vars in r7); output registers are those left by the step */
Next ai_attackElementStepDispatch(void) {
    u32 saved_r4 = R4;
    attack_step_dispatch(G(AIAttackVars, R7), G(BattleObject, R5), &R1, &R3);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── ai_dashAttackStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_ai_dashAttackStep(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
/* generated wrapper: object_setAnimation calls its typed function set_object_animation_object_setAnimation directly (C values, no guest registers) */
static inline void call_object_setAnimation_ai_dashAttackStep(u32 animation, BattleObject *object) {
    set_object_animation_object_setAnimation(object, animation);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_dashAttackStep(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
/* generated wrapper: object_reservePanel calls its typed function reserve_panel directly (C values, no guest registers) */
static inline u32 call_object_reservePanel_ai_dashAttackStep(u32 panel_x, u32 panel_y, ObjectHeader *object) {
    return reserve_panel(panel_x, panel_y, object).object_flags;
}

CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);
void set_invulnerable_time_object_setInvulnerableTime(BattleObject *obj, u16 frames);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
SpawnChildResult_sub_80DB666 spawn_child_object_sub_80DB666(u32 x, u32 element, u32 z, u32 spawn_param,
                                                            BattleObject *parent, u32 damage_and_disabler,
                                                            u32 extra_word);

enum {
    DASH_WINDUP_ANIMATION = 0x15,
    DASH_LUNGE_ANIMATION = 0x16,
    DASH_LAUNCH_SOUND = 0x1BF,
    DASH_STRIKE_SOUND = 0x1C7,
    DASH_INVULNERABLE_FRAMES_ai_dashAttackStep = 0xFFFF,
    DASH_LUNGE_FRAMES = 0xB,
    DASH_LUNGE_SPEED = 0x10000, /* X velocity per unit of facing direction */
    DASH_LUNGE_Y_STEP = 0x10000,
    DASH_HIT_SPAWN_Z = 0x180000
};

/* ai_dashAttackStep (080EC210): one step of the dash attack.
 * The first step arms the dash. Later steps count down a timer; when it runs out,
 * the dash lunges forward and spawns its hit checks. */

/* First step: raise the dash flag, play the wind-up animation, arm the settle timer. */
static DashStepRegs dash_attack_begin(BattleObject *obj, AIAttackVars *vars, u32 previous_address) {
    call_object_setFlag1_ai_dashAttackStep(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, obj);
    call_object_setAnimation_ai_dashAttackStep(DASH_WINDUP_ANIMATION, obj);
    CounterResult counter = reset_counter_time(obj, previous_address);

    vars->StepTimer = AI_ATTACK_STEP_TIMER_SETTLE_DELAY;
    vars->StepInitialized = AI_STEP_INITIALIZED;

    DashStepRegs out = {counter.actor_type_or_mask, counter.collision_address, (uintptr_t)obj};
    return out;
}

/* Timer expired: stop self-damage, go invulnerable, lunge forward and
 * reserve the panel. Then spawn the two hit checks. */
static DashStepRegs dash_attack_impact(BattleObject *obj, AIAttackVars *vars) {
    obj->CollisionDataPtr->SelfDamage = 0;

    set_invulnerable_time_object_setInvulnerableTime(obj, DASH_INVULNERABLE_FRAMES_ai_dashAttackStep);
    u32 object_flags = obj->CollisionDataPtr->ObjectFlags1;

    u32 facing = call_object_getFrontDirection_ai_dashAttackStep(obj);
    u32 lunge_speed = facing * DASH_LUNGE_SPEED;
    obj->XVelocity = lunge_speed;
    vars->ScratchVarWord = lunge_speed;
    vars->StepTimer = DASH_LUNGE_FRAMES;

    call_object_setAnimation_ai_dashAttackStep(DASH_LUNGE_ANIMATION, obj);

    /* The sound calls are handed the object's flag word as their extra parameter. */
    play_sound_effect(DASH_LAUNCH_SOUND, object_flags);
    play_sound_effect(DASH_STRIKE_SOUND, object_flags);

    /* Move forward and copy the current panel to the reserved slot. */
    obj->YCoord += DASH_LUNGE_Y_STEP;
    obj->FuturePanelX = obj->PanelX;
    obj->FuturePanelY = obj->PanelY;
    u32 reserved = call_object_reservePanel_ai_dashAttackStep(obj->PanelX, obj->PanelY, (ObjectHeader *)obj);

    /* Hit checks: the first with spawn parameter 0, the second with 1. */
    u32 element = vars->HitElementFlags;
    u32 damage = vars->DamageAndExtraDamage;
    SpawnChildResult_sub_80DB666 first =
        spawn_child_object_sub_80DB666(reserved, element, DASH_HIT_SPAWN_Z, 0, obj, damage, (uintptr_t)vars);
    SpawnChildResult_sub_80DB666 second = spawn_child_object_sub_80DB666(
        first.allianceOrListHead, element, first.element, 1, obj, damage, (uintptr_t)vars);

    vars->StepAndInitFlag = AI_ATTACK_STEP_START;

    DashStepRegs out = {second.allianceOrListHead, second.element, second.parent};
    return out;
}

DashStepRegs ai_dash_attack_step(u32 hit_x, u32 step_or_value, BattleObject *obj, AIAttackVars *vars) {
    if (vars->StepInitialized == 0) {
        return dash_attack_begin(obj, vars, step_or_value);
    }

    /* Count the step timer down; while it runs, the incoming values are returned unchanged. */
    s32 timer = vars->StepTimer - 1;
    vars->StepTimer = timer;
    if (timer >= 0) {
        DashStepRegs waiting = {hit_x, step_or_value, (uintptr_t)obj};
        return waiting;
    }

    return dash_attack_impact(obj, vars);
}

/* The original keeps r4, r5 and r6 across the step, so the entry values are
 * saved here and written back after the call. */
Next ai_dashAttackStep(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6;
    DashStepRegs regs = ai_dash_attack_step(R1, R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = regs.last_value;
    R3 = regs.last_address;
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── ai_attackAccelXStep ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);

enum {
    OFF_PANEL_RESET_X = 0xDC0000, /* X position given to the object once it leaves the valid panels */
};

/* Advance an attack's X position by its velocity, keep the collision panels in sync,
 * and tick the acceleration step timer. When the object sits on an invalid panel,
 * snap it to a fixed X, re-arm the step timer and move to the next step.
 * Returns the second result of the current-panel check. */
u32 ai_attack_accel_x_step(BattleObject *battleObj, AIAttackVars *attackVars, CollisionPanelsResult *panels) {
    if (battleObj->CollisionDataPtr->FlagsFromCollision != 0) {
        clear_collision_region_object_clearCollisionRegion(battleObj);
    }

    /* Move by the current X velocity. */
    battleObj->XCoord += battleObj->XVelocity;

    update_object_panels(battleObj);
    *panels = update_collision_panels_object_updateCollisionPanels(battleObj);

    /* While the step timer runs, add the scratch acceleration to the velocity. */
    u16 stepTimer = attackVars->StepTimer;
    if (stepTimer != 0) {
        attackVars->StepTimer = stepTimer - 1;
        battleObj->XVelocity += attackVars->ScratchVarWord;
    }

    /* Off a valid panel: reset position, re-arm the timer and advance the step. */
    call_object_isValidPanel_result_object_isCurrentPanelValid panelCheck = check_current_panel(battleObj);
    if (panelCheck.resultX == 0) {
        battleObj->XCoord = OFF_PANEL_RESET_X;
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_PHASE_CHANGE;
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
    }
    return panelCheck.resultY;
}

Next ai_attackAccelXStep(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    R1 = ai_attack_accel_x_step(G(BattleObject, R5), G(AIAttackVars, R7), &panels),
    R3 = (R3 & ~panels.done_mask) | panels.old_y, R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── ai_attackLand ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
#define WORD_ALL_ONES 0xFFFFFFFF /* a word with every bit set */

/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_ai_attackLand(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

void clear_invulnerable_time(BattleObject *object);
/* generated wrapper: object_clearInvulnerableTime calls its typed function clear_invulnerable_time directly (C values, no guest registers) */
static inline void call_object_clearInvulnerableTime(BattleObject *object) {
    clear_invulnerable_time(object);
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SelfDamageResult apply_self_damage_from_battle_effect(BattleObject *battleObject);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    LANDING_EFFECT_Z = 0x1E0000,    /* height of the landing effect, 16.16 fixed point */
    LANDING_EFFECT_PARAMS = 0x13,   /* parameters of the landing effect object */
    LANDING_CLEARED_FLAG = 1 << 22, /* object flag dropped on touchdown */
    LANDED_COLLISION_REGION_ai_attackLand = 1
};

/* Values the step leaves for its caller besides its memory writes. Each is
 * what the callees left, masked by "keep" and combined with "bits". */

/* ai_attackLand (080EC2EA): counts down the attack's step timer. When the timer
 * reads 3, a landing effect is spawned at the future panel. When the timer runs
 * out, the attack lands on that panel and the attack state is exited. */
AttackLandResult ai_attack_land_step(BattleObject *obj, AIAttackVars *vars) {
    AttackLandResult result = {WORD_ALL_ONES, 0, WORD_ALL_ONES, 0};

    if (vars->StepTimer == AI_ATTACK_STEP_TIMER_BRIEF_PAUSE) {
        u32 futureX = obj->FuturePanelX;
        u32 futureY = obj->FuturePanelY;
        PanelPos_object_getCoordinatesForPanels pos = panel_to_screen_coords(futureX, futureY);
        result.exitDataKeepMask = 0;
        result.exitDataBits =
            spawn_effect_object_0_report(pos.x, pos.y, LANDING_EFFECT_Z, LANDING_EFFECT_PARAMS).list_head_or_slot_map;
        /* the effect height is left behind in place of the AI data */
        result.aiDataKeepMask = 0;
        result.aiDataBits = LANDING_EFFECT_Z;
    }

    /* Decrement the timer, then keep going while it was still nonzero. */
    u16 timer = vars->StepTimer;
    vars->StepTimer = timer - 1;
    if (timer != 0) {
        return result;
    }

    /* Timer expired: move the object onto the future panel and land. */
    u32 futureX = obj->FuturePanelX;
    u32 futureY = obj->FuturePanelY;
    obj->PanelX = futureX;
    obj->PanelY = futureY;

    remove_panel_reserve(futureX, futureY, (uintptr_t)obj);
    call_object_setCoordinatesFromPanels_ai_attackLand(obj);
    update_collision_panels_object_updateCollisionPanels(obj);

    obj->ZCoord = 0;
    clear_object_flags(LANDING_CLEARED_FLAG, obj);
    call_object_clearInvulnerableTime(obj);
    apply_self_damage_from_battle_effect(obj);
    set_collision_region_object_setCollisionRegion(obj, LANDED_COLLISION_REGION_ai_attackLand);
    ExitAttackResult exit = exit_attack_state_object_exitAttackState(obj);

    result.exitDataKeepMask = 0;
    result.exitDataBits = exit.ai_or_collision_data;
    result.aiDataKeepMask = exit.keep_mask;
    result.aiDataBits = exit.ai_data;
    return result;
}

/* ai_attackLand(r5 = object, r7 = attack vars) -> r1 r3 r5 */
Next ai_attackLand(void) {
    u32 entry_r4 = R4;
    u32 object = R5;
    AttackLandResult result = ai_attack_land_step(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = (R1 & result.exitDataKeepMask) | result.exitDataBits;
    R3 = (R3 & result.aiDataKeepMask) | result.aiDataBits;
    R4 = entry_r4; /* the original's pop {r4,pc} restores r4 */
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── aiAttack_resolveDamage_80EC350 ── */
SpawnRelatedResult_sub_80E37D2 place_panel_object(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                                  BattleObject *source, u32 damage, u32 chipIdWord);
u32 byte_203CF00_entry_offset(u32 index);
QueueResult queue_effect_with_head(u32 effect_id, u32 kind, u32 payload, u32 aux);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Chip IDs from this one up queue their effect with high priority. */
#define CHIP_ID_PRIORITY_THRESHOLD 0x170

/* The two words handed back by the effect queue, by name. */

typedef struct {
    u32 attack_data_address; /* AI or collision data address left by leaving the attack state */
    u32 element_word;        /* element or queue word still held after leaving the attack state */
} ResolveDamageResult;

/* aiAttack_resolveDamage_80EC350: place the attack's object on the attacker's panel,
 * queue an effect if the alliance's entry is empty, then leave the attack state. */
static ResolveDamageResult begin_attack_and_exit(BattleObject *battle_object, AIAttackVars *attack_vars) {
    u32 element = attack_vars->HitElementFlags;
    u32 variant = attack_vars->AttackVariant;
    u32 boost_timer_and_steps = attack_vars->BoostTimerAndStepIndexes;
    u32 damage = attack_vars->DamageAndExtraDamage;

    /* Chip ID in the low half-word, attack boost in the high half-word. */
    u32 boost = attack_vars->AttackBoost;
    u32 chip_and_boost = attack_vars->ChipID + (boost << 16);

    u32 panel_x = battle_object->PanelX;
    u32 panel_y = battle_object->PanelY;

    SpawnRelatedResult_sub_80E37D2 placed = place_panel_object(
        panel_x, panel_y, element, variant, boost_timer_and_steps, battle_object, damage, chip_and_boost);
    u32 element_word = placed.element;

    /* Look up the battle entry for this object's alliance. */
    u32 entry_offset = byte_203CF00_entry_offset(battle_object->Alliance);
    Rec_run_chip_attack_state_entry *entry = (Rec_run_chip_attack_state_entry *)((u8 *)byte_203CF00 + entry_offset);

    /* Queue an effect request only when the entry's flag word is zero. */
    if (entry->unk_08 == 0) {
        u32 high_priority = 0;
        if (attack_vars->ChipID >= CHIP_ID_PRIORITY_THRESHOLD) {
            high_priority = 1;
        }

        QueueResult queued =
            queue_effect_with_head(battle_object->Alliance, high_priority, placed.object, (uintptr_t)battle_object);
        element_word = queued.displaced_object;
    }

    ExitAttackResult exited = exit_attack_state_object_exitAttackState(battle_object);

    ResolveDamageResult result;
    result.attack_data_address = exited.ai_or_collision_data;
    result.element_word = (element_word & exited.keep_mask) | exited.ai_data;
    return result;
}

/* aiAttack_resolveDamage_80EC350: thin adapter. */
Next aiAttack_resolveDamage_80EC350(void) {
    u32 entry_r4 = R4, object = R5, entry_r6 = R6;
    ResolveDamageResult result = begin_attack_and_exit(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = result.attack_data_address;
    R3 = result.element_word;
    R4 = entry_r4;
    R5 = object;
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_runTierHandlerStep_80EC39C ── */
SpawnedBattleObject spawn_step_forward_effect(BattleObject *obj);
SpawnCopyOutputs spawn_side_variant_effect(BattleObject *battle_object, BattleObject *source_obj, u32 element,
                                           u32 spawn_params, u32 damage);
CollisionData *make_object_invisible(u32 timer, BattleObject *object);
battle_hit_result handle_battle_hit(BattleObject *object);
u32 process_battle_object_slots(BattleObject *parent, BattleObject *parent_addr, u32 arg_a, u32 arg_b, u32 aux,
                                u32 damage_counter_disabler);
u32 fill_cust_gauge(BattleObject *battle_object);
void tick_and_spawn_alliance_effects(const BattleObject *object, u32 *scratch, u32 *sound_param, u32 *depth);
u32 spawn_fire_hit_line(BattleObject *object, u32 spawnArg2, u32 spawnArg3, u32 spawnArg4, u32 spawnArg6,
                        u32 *checked_index);
SweepExit sweep_panels_for_alliance(u32 column, u32 row, u32 spawn_params, BattleObject *obj, u32 *checked_index);
SpawnedBattleObject add_navi_stat_and_spawn_arm_effect(
    u32 addend, Rec_add_navi_stat_and_spawn_arm_effect_battleObject *battleObject);
void set_entry_field_b_and_timer(BattleObject *battle_object, u8 field_b, BattleEntrySlot *entries);
SandwormSpawn spawn_sandworms_before_opponents(u32 element, u32 spawn_z, u32 spawn_params, u32 damage,
                                               BattleObject *self);
NaviFieldResult play_sound_and_set_navi_stats_field_0e(BattleObject *object, u32 sound_param);
SpawnedPanelObjectResult spawn_and_init_object(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                               BattleObject *source, u32 damage_word, u8 *caller_table);
u32 spawn_kind80_inheriting_element(u32 entry_value, u32 x, u32 element, u32 z, u32 params, BattleObject *parent,
                                    u32 damage);
SpawnType46Result spawn_type46_linked(u32 x, u32 y, u32 z, u32 params, BattleObject *parent, u32 damageDisabler);
SpawnTypeEResult spawn_type_e_from_source(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                          u32 damageWord, BattleObject *sourceObject);
InitObjAEResult spawn_facing_effect(u32 spawn_arg, u32 spawn_param, BattleObject *obj, u32 damage);
BackColumnSpawnResult spawn_back_column_objects(BattleObject *user, u32 spawn_param);
SetupCrackPanelEffectResult setup_crack_panel_effect(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                                     BattleObject *sourceObj, u32 damage);
u32 queue_party_object_sprites(u32 queue_value, u32 spawn_params, u32 damage, u32 element, BattleObject *source);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Indexes into off_80EC3F0 (the ROM words, in order: battle_stepObjectForward, battle_playSideVariantAnim,
 * battle_startObjectInvisible, battle_onHit, battle_spawnMirrorTriplet_80D2596, battle_fillCustGauge,
 * battle_allianceTickAndSpawnEffects_801050C, none, battle_sweepFireHitForward_80CFE08,
 * battle_spawnType3OnMatchingPanelsAhead_8015AA6, battle_addNaviStatByteAndSpawnArmEffect, battle_setEntryFieldBAndTimer,
 * sandwormAttack_80DEDE0, battle_playSound8DAndSetNaviStatsField0EToFF_80EC44C, object_spawnType4Obj8CAtPanel_80EA11C,
 * battle_spawnKind80InheritingElement, battle_spawnType46LinkedObject, object_spawnTypeEFromSourceObject, none,
 * battle_spawnObjAEByFacing_80DB4B4, battleObject_spawnBackColumnObjects_80CD4AC, battle_setupCrackPanelEffect,
 * battle_queuePartyObjectSprites) */
enum {
    EFFECT_STEP_FORWARD = 0x00,
    EFFECT_SIDE_VARIANT = 0x01,
    EFFECT_INVISIBLE = 0x02,
    EFFECT_HEAL = 0x03,
    EFFECT_MIRROR_TRIPLET = 0x04,
    EFFECT_FILL_GAUGE = 0x05,
    EFFECT_ALLIANCE_TICK = 0x06,
    EFFECT_FIRE_LINE = 0x08,
    EFFECT_MATCHING_PANELS = 0x09,
    EFFECT_ADD_NAVI_STAT = 0x0A,
    EFFECT_ENTRY_TIMER = 0x0B,
    EFFECT_SANDWORM = 0x0C,
    EFFECT_NAVI_STAT_0E = 0x0D,
    EFFECT_TYPE4_OBJECT_8C = 0x0E,
    EFFECT_KIND_80 = 0x0F,
    EFFECT_TYPE4_OBJECT_46 = 0x10,
    EFFECT_TYPE_E = 0x11,
    EFFECT_OBJECT_AE = 0x13,
    EFFECT_BACK_COLUMN = 0x14, /* the only one that keeps the user in the attack for a while */
    EFFECT_CRACK_PANEL = 0x15,
    EFFECT_PARTY_SPRITES = 0x16
};

/* Start a chip whose effect needs no attack animation. */
static void start_support_effect(BattleObject *object, const AIAttackVars *attack) {
    u32 x = object->PanelX;
    u32 y = object->PanelY;
    u32 z = object->ZCoord;
    u32 element = attack->HitElementFlags;
    u32 params = attack->BoostTimerAndStepIndexes;
    u32 damage = attack->DamageAndExtraDamage + (attack->AttackBoost & 0xFF);
    u32 unused_row = 0;
    u32 sound_param = 0;
    u32 unused_depth = 0;

    switch (attack->AttackVariant) {
    case EFFECT_STEP_FORWARD:
        spawn_step_forward_effect(object);
        break;
    case EFFECT_SIDE_VARIANT:
        spawn_side_variant_effect(object, object, element, params, damage);
        break;
    case EFFECT_INVISIBLE:
        make_object_invisible(params, object);
        break;
    case EFFECT_HEAL:
        handle_battle_hit(object);
        break;
    case EFFECT_MIRROR_TRIPLET:
        process_battle_object_slots(object, object, element, z, params, damage);
        break;
    case EFFECT_FILL_GAUGE:
        fill_cust_gauge(object);
        break;
    case EFFECT_ALLIANCE_TICK:
        tick_and_spawn_alliance_effects(object, &unused_row, &sound_param, &unused_depth);
        break;
    case EFFECT_FIRE_LINE:
        spawn_fire_hit_line(object, element, z, params, damage, &unused_depth);
        break;
    case EFFECT_MATCHING_PANELS:
        sweep_panels_for_alliance(x, y, params, object, &unused_depth);
        break;
    case EFFECT_ADD_NAVI_STAT:
        add_navi_stat_and_spawn_arm_effect(params, (Rec_add_navi_stat_and_spawn_arm_effect_battleObject *)object);
        break;
    case EFFECT_ENTRY_TIMER:
        set_entry_field_b_and_timer(object, params, (BattleEntrySlot *)battle_alliance_entries);
        break;
    case EFFECT_SANDWORM:
        spawn_sandworms_before_opponents(element, z, params, damage, object);
        break;
    case EFFECT_NAVI_STAT_0E:
        play_sound_and_set_navi_stats_field_0e(object, element);
        break;
    case EFFECT_TYPE4_OBJECT_8C:
        spawn_and_init_object(x, y, element, z, params, object, damage, NULL);
        break;
    case EFFECT_KIND_80:
        spawn_kind80_inheriting_element(x, y, element, z, params, object, damage);
        break;
    case EFFECT_TYPE4_OBJECT_46:
        spawn_type46_linked(y, element, z, params, object, damage);
        break;
    case EFFECT_TYPE_E:
        spawn_type_e_from_source(x, y, element, z, params, damage, object);
        break;
    case EFFECT_OBJECT_AE:
        spawn_facing_effect(z, params, object, damage);
        break;
    case EFFECT_BACK_COLUMN:
        spawn_back_column_objects(object, z);
        break;
    case EFFECT_CRACK_PANEL:
        setup_crack_panel_effect(x, y, element, z, params, object, damage);
        break;
    case EFFECT_PARTY_SPRITES:
        queue_party_object_sprites(y, params, damage, element, object);
        break;
    default:
        break; /* no such effect */
    }
}

/* One frame of an attack that only starts an effect: start it on the first frame and leave the attack, at once or, for the
 * objects of the back column, when the step timer has run out. */
static void run_support_attack(BattleObject *object, AIAttackVars *attack) {
    if (attack->AttackStep == 0) {
        attack->AttackStep = 1;
        start_support_effect(object, attack);
        if (attack->AttackVariant != EFFECT_BACK_COLUMN) {
            exit_attack_state_object_exitAttackState(object);
            return;
        }
        attack->StepTimer = AI_ATTACK_STEP_TIMER_PHASE_CHANGE;
    }
    if (attack->StepTimer-- == 0) {
        exit_attack_state_object_exitAttackState(object);
    }
}

Next aiAttack_runTierHandlerStep_80EC39C(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    run_support_attack(G(BattleObject, object), G(AIAttackVars, saved_r7));
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_playSound8DAndSetNaviStatsField0EToFF_80EC44C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80EC44C(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

NaviFieldResult set_player_navi_field_0e(u32 alliance, u32 value);

enum {
    /* sound effect that goes with the navi stats update */
    NAVI_STATS_UPDATE_SFX = 0x8D,
    /* value written into the navi stats field at offset 0x0E of the object's side */
    NAVI_FIELD_0E_SENTINEL = 0xFF
};

/* Play the sound effect, then set field 0x0E of the player navi stats on the
 * battle object's side to the sentinel value.
 * The sound parameter is handed on to PlaySoundEffect unchanged.
 * Returns what the navi stats write leaves for the caller. */
NaviFieldResult play_sound_and_set_navi_stats_field_0e(BattleObject *object, u32 sound_param) {
    call_PlaySoundEffect_sub_80EC44C(NAVI_STATS_UPDATE_SFX, sound_param);

    return set_player_navi_field_0e(object->Alliance, NAVI_FIELD_0E_SENTINEL);
}

/* battle_playSound8DAndSetNaviStatsField0EToFF_80EC44C(r2 = sound parameter, r5 = battle object) -> r1 */
Next battle_playSound8DAndSetNaviStatsField0EToFF_80EC44C(void) {
    u32 object = R5;
    NaviFieldResult result = play_sound_and_set_navi_stats_field_0e(G(BattleObject, R5), R2);
    R1 = result.table_base;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ai_attackHitElementDispatch ── */
/*
 * ai_attackHitElementDispatch: AI attack step: dispatches a per-element attack handler based on the hit
 * element, then performs the AI's chip attack if the AI-data 0x44 flag has bits 0x8600 set.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080EC45E-080EC490
 * THUMB, bn6f asm31.s:122570). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs nz c v
 * r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_attackHitElementDispatch_typed) */
static Next L_ai_attackHitElementDispatch(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        LR = lr;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080EC45E:;
    /* 080EC45E: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080EC460: ldr r1, off_80EC480 // =off_80EC484 */
    r1 = A_off_80EC484;
    /* 080EC462: ldrb r0, [r7,#oAIAttackVars_HitElement] */
    r0 = LD8(r7);
    /* 080EC464: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080EC466: mov lr, pc */
    lr = 0x80EC46A;
    /* 080EC468: bx r1 */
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
        r2 = R2;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x80EC46A, 0)) {
            RET_MISMATCH(0x80EC46A);
        }
    }
    /* 080EC46A: bl GetAIData_Unk_44_Flag */
    {
        SYNC_SNAP(R1, R2, R7) LR = (u32)0x80EC46E | 1u;
        CALL_LEAF(GetAIData_Unk_44_Flag, 0x80EC46E);
        SYNC_CHECK(0x80EC46E, R1, R2, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80EC46E);
    }
    /* 080EC46E: ldr r1, dword_80EC48C // =0x8600 */
    r1 = 0x8600;
    /* 080EC470: tst r0, r1 */
    nz = r0 & r1;
    /* 080EC472: beq locret_80EC47C */
    if (COND_EQ) {
        goto L_080EC47C;
    }
    /* 080EC474: mov r1, #0 */
    r1 = 0;
    /* 080EC476: mov r2, #0 */
    r2 = 0;
    /* 080EC478: bl ai_useChipAttack */
    {
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R7) LR = (u32)0x80EC47C | 1u;
        CALL_LEAF(ai_useChipAttack, 0x80EC47C);
        SYNC_CHECK(0x80EC47C, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80EC47C);
    }
L_080EC47C:;
    /* 080EC47C: pop {pc} */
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
static u32 ai_attackHitElementDispatch_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 ai_attack_vars, u32 a8, u32 a9,
                                             u32 a11, u32 a12, u32 flag_nz, u32 flag_c, u32 flag_v) {
    R2 = a2;
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = ai_attack_vars;
    R9 = a9;
    R11 = a11;
    R12 = a12;
    cpu.nz = flag_nz;
    cpu.c = flag_c;
    cpu.v = flag_v;
    u32 return_address = LR;
    run(L_ai_attackHitElementDispatch);
    LR = return_address;
    return R0;
}

/*
 * ai_attackHitElementDispatch(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = ai_attack_vars, r8 = a8, r9 =
 * a9, r11 = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted
 * body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ai_attackHitElementDispatch(void) {
    R0 = ai_attackHitElementDispatch_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── aiAttack_spawnRandomElementFrontShotStep ── */
/*
 * aiAttack_spawnRandomElementFrontShotStep: Per-frame step of one player/AI attack state: on its first tick it
 * spawns an attack object on the panel in front with a randomly chosen element and Damage+AttackBoost power,
 * runs for a fixed charge length, and can be cancelled early by walking.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080EC490-080EC556
 * THUMB, bn6f asm31.s:122601). Contract: inputs r2 r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9
 * r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_spawnRandomElementFrontShotStep_typed) */
static Next L_aiAttack_spawnRandomElementFrontShotStep(void) {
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
L_080EC490:;
    /* 080EC490: push {r4,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, lr);
    }
    /* 080EC492: ldrb r0, [r7,#oAIAttackVars_AttackElement] */
    r0 = LD8(r7 + oAIAttackVars_AttackElement);
    /* 080EC494: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080EC4BC;
    }
    /* 080EC496: bne loc_80EC4BC */
    /* 080EC498: mov r0, #0xe */
    r0 = 0xE;
    /* 080EC49A: bl object_setAnimation */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x80EC49E | 1u;
        CALL_LEAF(object_setAnimation, 0x80EC49E);
        SYNC_CHECK(0x80EC49E, R2, R3, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80EC49E);
    }
    /* 080EC49E: bl ai_clearAttackVar */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80EC4A2 | 1u;
        CALL_LEAF(ai_clearAttackVar, 0x80EC4A2);
        SYNC_CHECK(0x80EC4A2, R4, R5, R6, R7);
        r3 = R3;
        lr = LR;
        v = cpu.v;
        RET_ASSERT(0x80EC4A2);
    }
    /* 080EC4A2: mov r0, #1 */
    r0 = 1;
    /* 080EC4A4: lsl r0, r0, #OBJECT_FLAGS_UNK_BIT_22_BIT */
    {
        u32 t = (r0 << 22);
        c = ((r0 >> 10) & 1);
        r0 = t;
    }
    /* 080EC4A6: bl object_setFlag1 // (int a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x80EC4AA | 1u;
        CALL_LEAF(object_setFlag1, 0x80EC4AA);
        SYNC_CHECK(0x80EC4AA, R3, R4, R5, R6, R7);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80EC4AA);
    }
    /* 080EC4AA: mov r0, #4 */
    r0 = 4;
    /* 080EC4AC: strb r0, [r7,#oAIAttackVars_AttackElement] */
    ST8(r7 + oAIAttackVars_AttackElement, r0);
    /* 080EC4AE: mov r0, #6 */
    r0 = 6;
    /* 080EC4B0: mov r1, #1 */
    r1 = 1;
    /* 080EC4B2: lsl r1, r1, #1 */
    r1 = (r1 << 1);
    /* 080EC4B4: sub r0, r0, r1 */
    r0 = r0 - r1;
    /* 080EC4B6: strh r0, [r7,#oAIAttackVars_ChargeCycles] */
    ST16(r7 + oAIAttackVars_ChargeCycles, r0);
    /* 080EC4B8: mov r0, #0 */
    r0 = 0;
    /* 080EC4BA: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
L_080EC4BC:;
    /* 080EC4BC: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 080EC4BE: cmp r0, #1 */
    if (r0 != 1) {
        goto L_080EC4FE;
    }
    /* 080EC4C0: bne loc_80EC4FE */
    /* 080EC4C2: mov r0, #0xb9 */
    r0 = 0xB9;
    /* 080EC4C4: bl PlaySoundEffect */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x80EC4C8 | 1u;
        CALL_LEAF(PlaySoundEffect, 0x80EC4C8);
        SYNC_CHECK(0x80EC4C8, R2, R3, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80EC4C8);
    }
    /* 080EC4C8: bl GetPositiveSignedRNG */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80EC4CC | 1u;
        CALL_LEAF(GetPositiveSignedRNG, 0x80EC4CC);
        SYNC_CHECK(0x80EC4CC, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80EC4CC);
    }
    /* 080EC4CC: mov r1, #3 */
    r1 = 3;
    /* 080EC4CE: and r0, r1 */
    r0 = r0 & r1;
    /* 080EC4D0: ldr r1, off_80EC5A8 // =dword_80EC5B0 */
    r1 = A_dword_80EC5B0;
    /* 080EC4D2: ldrb r3, [r1,r0] */
    r3 = LD8(r1 + r0);
    /* 080EC4D4: lsl r3, r3, #0x10 */
    r3 = (r3 << 16);
    /* 080EC4D6: mov r1, #1 */
    r1 = 1;
    /* 080EC4D8: and r0, r1 */
    r0 = r0 & r1;
    /* 080EC4DA: ldr r1, off_80EC5AC // =dword_80EC5B4 */
    r1 = A_dword_80EC5B4;
    /* 080EC4DC: ldrb r0, [r1,r0] */
    r0 = LD8(r1 + r0);
    /* 080EC4DE: ldr r1, [r7,#oAIAttackVars_Damage] */
    r1 = LD32(r7 + oAIAttackVars_Damage);
    /* 080EC4E0: ldrh r2, [r7,#oAIAttackVars_AttackBoost] */
    r2 = LD16(r7 + oAIAttackVars_AttackBoost);
    /* 080EC4E2: add r1, r1, r2 */
    r1 = r1 + r2;
    /* 080EC4E4: bl battle_SpawnObjectOnFrontPanel_800FAAC */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80EC4E8 | 1u;
        CALL_LEAF(battle_SpawnObjectOnFrontPanel_800FAAC, 0x80EC4E8);
        SYNC_CHECK(0x80EC4E8, R4, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80EC4E8);
    }
    /* 080EC4E8: push {r7} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r7);
    }
    /* 080EC4EA: mov r4, #5 */
    r4 = 5;
    /* 080EC4EC: mov r7, #0x4c */
    r7 = 0x4C;
    /* 080EC4EE: add r7, r7, r5 */
    r7 = r7 + r5;
    /* 080EC4F0: bl spawn_t1_0x5_tempAttackObject_80B8E30 */
    {
        R4 = r4;
        R7 = r7;
        SYNC_SNAP(R5, R6) LR = (u32)0x80EC4F4 | 1u;
        CALL_LEAF(spawn_t1_0x5_tempAttackObject_80B8E30, 0x80EC4F4);
        SYNC_CHECK(0x80EC4F4, R5, R6);
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80EC4F4);
    }
    /* 080EC4F4: pop {r7} */
    {
        u32 a = SP;
        r7 = LD32(a);
        SP = a + 4;
    }
    /* 080EC4F6: b loc_80EC4FE */
    goto L_080EC4FE;
L_080EC4FE:;
    /* 080EC4FE: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 080EC500: add r0, #1 */
    r0 = r0 + 1;
    /* 080EC502: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080EC504: ldrh r1, [r7,#oAIAttackVars_ChargeCycles] */
    r1 = LD16(r7 + oAIAttackVars_ChargeCycles);
    /* 080EC506: cmp r0, r1 */
    nz = SUBS(r0, r1);
    /* 080EC508: ble loc_80EC510 */
    if (COND_LE) {
        goto L_080EC510;
    }
    /* 080EC50A: mov r0, #4 */
    r0 = 4;
    nz = r0;
    /* 080EC50C: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
    /* 080EC50E: b locret_80EC554 */
    goto L_080EC554;
L_080EC510:;
    /* 080EC510: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 080EC512: cmp r0, #3 */
    nz = SUBS(r0, 3);
    /* 080EC514: blt locret_80EC554 */
    if (COND_LT) {
        goto L_080EC554;
    }
    /* 080EC516: bl object_canMove */
    {
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x80EC51A | 1u;
        CALL_LEAF(object_canMove, 0x80EC51A);
        SYNC_CHECK(0x80EC51A, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80EC51A);
    }
    /* 080EC51A: beq locret_80EC554 */
    if (COND_EQ) {
        goto L_080EC554;
    }
    /* 080EC51C: bl playerObject_checkDirectionButtons_800FA54 */
    {
        R7 = r7;
        SYNC_SNAP(R3, R4, R5, R6) LR = (u32)0x80EC520 | 1u;
        CALL_LEAF(playerObject_checkDirectionButtons_800FA54, 0x80EC520);
        SYNC_CHECK(0x80EC520, R3, R4, R5, R6);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80EC520);
    }
    /* 080EC520: cmp r0, #0 */
    nz = SUBS(r0, 0);
    /* 080EC522: beq locret_80EC554 */
    if (COND_EQ) {
        goto L_080EC554;
    }
    /* 080EC524: mov r6, r0 */
    r6 = r0;
    /* 080EC526: bl battleObject_tryGetNextPanelInFacingDirection_800F964 */
    {
        R6 = r6;
        SYNC_SNAP(R4, R5, R7) LR = (u32)0x80EC52A | 1u;
        CALL_LEAF(battleObject_tryGetNextPanelInFacingDirection_800F964, 0x80EC52A);
        SYNC_CHECK(0x80EC52A, R4, R5, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80EC52A);
    }
    /* 080EC52A: cmp r0, #0 */
    nz = SUBS(r0, 0);
    /* 080EC52C: beq locret_80EC554 */
    if (COND_EQ) {
        goto L_080EC554;
    }
    /* 080EC52E: mov r0, #0 */
    r0 = 0;
    /* 080EC530: str r0, [r5,#oBattleObject_RelatedObject1Ptr] */
    ST32(r5 + oBattleObject_RelatedObject1Ptr, r0);
    /* 080EC532: ldr r0, [r5,#oBattleObject_AIDataPtr] */
    r0 = LD32(r5 + oBattleObject_AIDataPtr);
    /* 080EC534: ldr r0, [r0,#oAIData_TempAttackObjectPtr] */
    r0 = LD32(r0 + oAIData_TempAttackObjectPtr);
    /* 080EC536: bl battle_resetObjectPhaseCounter_80B8E58 */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x80EC53A | 1u;
        CALL_LEAF(battle_resetObjectPhaseCounter_80B8E58, 0x80EC53A);
        SYNC_CHECK(0x80EC53A, R2, R3, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80EC53A);
    }
    /* 080EC53A: bl object_exitAttackState */
    {
        R1 = r1;
        cpu.nz = nz;
        cpu.c = c;
        cpu.v = v;
        SYNC_SNAP(R4, R5) LR = (u32)0x80EC53E | 1u;
        CALL_DIRECT(object_exitAttackState);
        SYNC_CHECK(0x80EC53E, R4, R5);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        r6 = R6;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x80EC53E, 0)) {
            R4 = r4;
            RET_MISMATCH(0x80EC53E);
        }
    }
    /* 080EC53E: bl battle_getCrossNaviTableByte_8010332 */
    {
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x80EC542 | 1u;
        CALL_LEAF(battle_getCrossNaviTableByte_8010332, 0x80EC542);
        SYNC_CHECK(0x80EC542, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80EC542);
    }
    /* 080EC542: mov r4, r0 */
    r4 = r0;
    /* 080EC544: bl battle_GetAllianceFactionFromBattleObject_80103A8 */
    {
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x80EC548 | 1u;
        CALL_LEAF(battle_GetAllianceFactionFromBattleObject_80103A8, 0x80EC548);
        SYNC_CHECK(0x80EC548, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80EC548);
    }
    /* 080EC548: mov r2, r0 */
    r2 = r0;
    /* 080EC54A: mov r0, r6 */
    r0 = r6;
    /* 080EC54C: mov r1, r4 */
    r1 = r4;
    /* 080EC54E: bl aiAttack_initVarsAndStart_80116AE */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R4 = r4;
        SYNC_SNAP(R7) LR = (u32)0x80EC552 | 1u;
        CALL_LEAF(aiAttack_initVarsAndStart_80116AE, 0x80EC552);
        SYNC_CHECK(0x80EC552, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        r5 = R5;
        r6 = R6;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80EC552);
    }
    /* 080EC552: b locret_80EC554 */
    goto L_080EC554;
L_080EC554:;
    /* 080EC554: pop {r4,pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r2, r5,
 * r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 aiAttack_spawnRandomElementFrontShotStep_typed(u32 a2, u32 battle_object, u32 object) {
    R2 = a2;
    R5 = battle_object;
    R7 = object;
    u32 return_address = LR;
    run(L_aiAttack_spawnRandomElementFrontShotStep);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_spawnRandomElementFrontShotStep(r2 = a2, r5 = battle_object, r7 = object) -> r0. The other results
 * its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the
 * lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_spawnRandomElementFrontShotStep(void) {
    R0 = aiAttack_spawnRandomElementFrontShotStep_typed(R2, R5, R7);
    return DONE;
}

/* ── ai_busterShotUpdate ── */
/*
 * ai_busterShotUpdate: Per-frame update for a held-button buster-style AI attack: repeats the attack step while
 * the fire button is held, otherwise tears down and exits the attack state.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080EC556-080EC5BC
 * THUMB, bn6f asm31.s:122695). Contract: inputs r2 r5 r6 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8
 * r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_busterShotUpdate_typed) */
static Next L_ai_busterShotUpdate(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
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
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080EC556:;
    /* 080EC556: push {r4,r6,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, lr);
    }
    /* 080EC558: mov r0, #0 */
    r0 = 0;
    /* 080EC55A: str r0, [r5,#oBattleObject_RelatedObject1Ptr] */
    ST32(r5 + oBattleObject_RelatedObject1Ptr, r0);
    /* 080EC55C: ldr r0, [r5,#oBattleObject_AIDataPtr] */
    r0 = LD32(r5 + oBattleObject_AIDataPtr);
    /* 080EC55E: ldr r0, [r0,#oAIData_TempAttackObjectPtr] */
    r0 = LD32(r0 + oAIData_TempAttackObjectPtr);
    /* 080EC560: bl battle_resetObjectPhaseCounter_80B8E58 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80EC564 | 1u;
        CALL_LEAF(battle_resetObjectPhaseCounter_80B8E58, 0x80EC564);
        SYNC_CHECK(0x80EC564, R4, R5, R6, R7);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80EC564);
    }
    /* 080EC564: ldrb r0, [r7,#oAIAttackVars_TimerOrCycles] */
    r0 = LD8(r7 + oAIAttackVars_TimerOrCycles);
    /* 080EC566: cmp r0, #0 */
    if (r0 == 0) {
        goto L_080EC570;
    }
    /* 080EC568: beq loc_80EC570 */
    /* 080EC56A: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080EC56C: strb r0, [r7,#oAIAttackVars_TimerOrCycles] */
    ST8(r7 + oAIAttackVars_TimerOrCycles, r0);
    /* 080EC56E: bne loc_80EC594 */
    if (COND_NE) {
        goto L_080EC594;
    }
L_080EC570:;
    /* 080EC570: mov r1, #0x2c */
    r1 = 0x2C;
    /* 080EC572: bl GetBattleNaviStatsByte_AllianceFromBattleObject */
    {
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80EC576 | 1u;
        CALL_LEAF(GetBattleNaviStatsByte_AllianceFromBattleObject, 0x80EC576);
        SYNC_CHECK(0x80EC576, R4, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80EC576);
    }
    /* 080EC576: cmp r0, #0x17 */
    nz = SUBS(r0, 0x17);
    /* 080EC578: beq loc_80EC5A2 */
    if (COND_EQ) {
        goto L_080EC5A2;
    }
    /* 080EC57A: bl GetAIData_Unk_44_Flag */
    {
        SYNC_SNAP(R1, R4, R5, R6, R7) LR = (u32)0x80EC57E | 1u;
        CALL_LEAF(GetAIData_Unk_44_Flag, 0x80EC57E);
        SYNC_CHECK(0x80EC57E, R1, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80EC57E);
    }
    /* 080EC57E: ldr r1, dword_80EC5B8 // =0x10000 */
    r1 = 0x10000;
    /* 080EC580: tst r0, r1 */
    if ((r0 & r1) != 0) {
        goto L_080EC5A2;
    }
    /* 080EC582: bne loc_80EC5A2 */
    /* 080EC584: ldr r0, [r5,#oBattleObject_AIDataPtr] */
    r0 = LD32(r5 + oBattleObject_AIDataPtr);
    /* 080EC586: ldrb r1, [r0,#oAIData_ActorType] */
    r1 = LD8(r0);
    /* 080EC588: cmp r1, #2 */
    nz = SUBS(r1, 2);
    /* 080EC58A: bne loc_80EC5A2 */
    if (COND_NE) {
        goto L_080EC5A2;
    }
    /* 080EC58C: ldrh r0, [r0,#oAIData_JoypadHeld] */
    r0 = LD16(r0 + oAIData_JoypadHeld);
    /* 080EC58E: mov r1, #2 */
    r1 = 2;
    /* 080EC590: tst r0, r1 */
    if ((r0 & r1) == 0) {
        goto L_080EC5A2;
    }
    /* 080EC592: beq loc_80EC5A2 */
L_080EC594:;
    /* 080EC594: mov r0, #4 */
    r0 = 4;
    /* 080EC596: str r0, [r7,#oAIAttackVars_ScratchVar] */
    ST32(r7 + oAIAttackVars_ScratchVar, r0);
    /* 080EC598: mov r0, #0 */
    r0 = 0;
    /* 080EC59A: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
    /* 080EC59C: bl aiAttack_spawnRandomElementFrontShotStep */
    {
        R0 = r0;
        R1 = r1;
        cpu.nz = nz;
        cpu.c = c;
        cpu.v = v;
        SYNC_SNAP(R4) LR = (u32)0x80EC5A0 | 1u;
        CALL_LEAF(aiAttack_spawnRandomElementFrontShotStep, 0x80EC5A0);
        SYNC_CHECK(0x80EC5A0, R4);
        r0 = R0;
        r1 = R1;
        r5 = R5;
        r6 = R6;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x80EC5A0, 0)) {
            RET_MISMATCH(0x80EC5A0);
        }
    }
    /* 080EC5A0: b locret_80EC5A6 */
    goto L_080EC5A6;
L_080EC5A2:;
    /* 080EC5A2: bl object_exitAttackState */
    {
        R0 = r0;
        R1 = r1;
        cpu.nz = nz;
        cpu.c = c;
        cpu.v = v;
        SYNC_SNAP(R4, R5) LR = (u32)0x80EC5A6 | 1u;
        CALL_DIRECT(object_exitAttackState);
        SYNC_CHECK(0x80EC5A6, R4, R5);
        r0 = R0;
        r1 = R1;
        r6 = R6;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x80EC5A6, 0)) {
            R4 = r4;
            RET_MISMATCH(0x80EC5A6);
        }
    }
L_080EC5A6:;
    /* 080EC5A6: pop {r4,r6,pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r2, r5,
 * r6, r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_busterShotUpdate_typed(u32 a2, u32 battle_object, u32 a6, u32 ai_attack_vars) {
    R2 = a2;
    R5 = battle_object;
    R6 = a6;
    R7 = ai_attack_vars;
    u32 return_address = LR;
    run(L_ai_busterShotUpdate);
    LR = return_address;
    return R0;
}

/*
 * ai_busterShotUpdate(r2 = a2, r5 = battle_object, r6 = a6, r7 = ai_attack_vars) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted
 * body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ai_busterShotUpdate(void) {
    R0 = ai_busterShotUpdate_typed(R2, R5, R6, R7);
    return DONE;
}

/* ── battle_aiHandleAttackVarsSubtypeAndAction_80EC5BC ── */
AIDataFlags read_ai_data_flags(BattleObject *battle_object);
u32 use_chip_attack(u32 chip_flags, u32 use_delay, u32 difficulty_tier, BattleObject *battle);
void beast_strike_step(BattleObject *actor, AIAttackVars *attack, u32 spawn_y, u32 spawn_z);
void update_repeatable_attack(BattleObject *object, AIAttackVars *attack_vars);

enum {
    /* attack subtypes: byte offsets into the handler table */
    ATTACK_BEAST_STRIKE = 0,
    ATTACK_REPEATABLE = 4,
    /* AI flags that request a chip attack */
    AI_CHIP_ATTACK_MASK = 0x8600
};

/* Run one frame of the AI's current attack, then start a chip attack if the
 * actor's AI flags ask for one. The flag mask (or 0 when a chip attack is
 * started) and the actor's AI data address are stored through the out-pointers
 * before the chip attack runs, so whatever it leaves there stands. */
static u32 battle_aiHandleAttackVarsSubtypeAndAction(AIAttackVars *attack_vars, BattleObject *actor, u32 spawn_y,
                                                     u32 spawn_z) {
    switch (attack_vars->AttackStep) {
    case ATTACK_BEAST_STRIKE:
        beast_strike_step(actor, attack_vars, spawn_y, spawn_z);
        break;
    case ATTACK_REPEATABLE:
        update_repeatable_attack(actor, attack_vars);
        break;
    default: /* no such handler in the table */
        break;
    }

    AIDataFlags ai = read_ai_data_flags(actor);
    if ((ai.flags & AI_CHIP_ATTACK_MASK) == 0) {
        return (uintptr_t)ai.ai_data;
    }

    /* Start the chip attack requested by the actor's AI flags, with no delay. */
    return use_chip_attack(ai.flags, 0, 0, actor);
}

Next battle_aiHandleAttackVarsSubtypeAndAction_80EC5BC(void) {
    u32 object = R5, saved_r7 = R7;
    R3 = battle_aiHandleAttackVarsSubtypeAndAction(G(AIAttackVars, R7), G(BattleObject, object), R8, R9);
    R5 = object, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_beastStrikeStep_80EC5EC ── */
void clear_attack_var(BattleObject *actor, u32 spawn_y, u32 spawn_z);
void place_beast_strike_effects(u32 spawnFlags, BattleObject *battleObj, AIAttackVars *attackVars, u32 strikeZ,
                                u32 damage);
void reset_battle_object_phase(BattleObject *battle_object);

enum {
    BEAST_STRIKE_ANIMATION = 0xE,
    BEAST_STRIKE_HIT_SOUND = 0xB3,
    STRIKE_SPAWN_GROUNDED = 3,
    STRIKE_SPAWN_RAISED = 0x10003, /* used when the attacker is above the ground */
    STRIKE_SUB_STEP_COUNT = 3,
    STRIKE_CHARGE_CYCLES = 2,
    STRIKE_LAST_TIMER_FRAME = 4
};

/* First frame: start the animation and replace the temporary attack object. */
static void start_beast_strike(BattleObject *actor, AIAttackVars *attack, u32 spawn_y, u32 spawn_z) {
    set_object_animation_object_setAnimation(actor, BEAST_STRIKE_ANIMATION);
    actor->RelatedObject2Ptr->CurAnimCopy = 0;
    actor->RelatedObject1Ptr = NULL;
    AIData *ai_data = actor->AIDataPtr;
    if (ai_data != NULL) {
        reset_battle_object_phase(ai_data->TempAttackObjectPtr);
        ai_data->TempAttackObjectPtr = NULL;
    }
    clear_attack_var(actor, spawn_y, spawn_z);
    object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, actor);
    attack->StepInitialized = AI_STEP_INITIALIZED;
    attack->StepTimer = 0;
}

/* Beast strike, one step a frame: on the second frame play the sound and place the strike's effects, and after the
 * fifth start the next attack step. */
void beast_strike_step(BattleObject *actor, AIAttackVars *attack, u32 spawn_y, u32 spawn_z) {
    if (attack->StepInitialized == 0) {
        start_beast_strike(actor, attack, spawn_y, spawn_z);
    }
    if (attack->StepTimer == 1) {
        play_sound_effect(BEAST_STRIKE_HIT_SOUND, 0);
        u32 flags = actor->ZCoord != 0 ? STRIKE_SPAWN_RAISED : STRIKE_SPAWN_GROUNDED;
        u32 strike_z = (dword_80EC70C[0] << 16) + actor->ZCoord;
        place_beast_strike_effects(flags, actor, attack, strike_z, attack->DamageAndExtraDamage + attack->AttackBoost);
        attack->ChargeCycles = STRIKE_CHARGE_CYCLES;
        u32 sub_step = attack->SubStepIndex + 1;
        attack->SubStepIndex = sub_step >= STRIKE_SUB_STEP_COUNT ? 0 : sub_step;
    }
    u32 frames = attack->StepTimer + 1;
    attack->StepTimer = frames;
    if (frames > STRIKE_LAST_TIMER_FRAME) {
        attack->StepAndInitFlag = AI_ATTACK_STEP_START;
    }
}

/* ai_beastStrikeStep_80EC5EC(r5 = battle object, r7 = attack vars) */
Next ai_beastStrikeStep_80EC5EC(void) {
    beast_strike_step(G(BattleObject, R5), G(AIAttackVars, R7), R8, R9);
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackVarsTryResetAndProcessAction_80EC67E ── */
u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
AIDataFlags read_ai_data_flags(BattleObject *battle_object);
u32 clear_temp_attack(BattleObject *battle_object, u32 exit_arg6);
bool object_can_move(BattleObject *object);
DirectionInput check_direction_buttons(BattleObject *object, u32 previous_key_mask, u32 object_address);
PanelStepResult_battleObject_tryGetNextPanelInFacingDirection_800F964 try_get_next_panel_in_facing_direction(
    u32 facing, BattleObject *object, BattleObject *object_addr, u32 caller_saved_a, AIAttackVars *caller_saved_b);
u32 cross_navi_table_byte(BattleObject *object);
u32 alliance_faction_from_battle_object(BattleObject *battleObject);
SavedRegs_aiAttack_initVarsAndStart_80116AE init_attack_vars_and_start(u32 attackBoost2, u32 duration,
                                                                       u32 difficultyTier, BattleObject *battleObject,
                                                                       u32 r6, u32 savedR4, u32 savedR7);

#define NAVI_STAT_2C           0x2C /* navi stats byte checked before repeating */
#define NAVI_STAT_2C_NO_REPEAT 0x18 /* this value always ends the attack */
#define AI_FLAG_44_NO_REPEAT   0x10000
#define ACTOR_TYPE_PLAYER      2
#define JOYPAD_B               0x0002
#define REPEAT_ATTACK_STEP     4 /* scratch value that starts another attack cycle */

/* True if a player is still holding B and nothing forbids repeating the attack. */
static bool wants_to_repeat_attack(BattleObject *object) {
    if (get_alliance_navi_stats_byte(object, NAVI_STAT_2C) == NAVI_STAT_2C_NO_REPEAT) {
        return false;
    }
    if (read_ai_data_flags(object).flags & AI_FLAG_44_NO_REPEAT) {
        return false;
    }

    AIData *ai_data = object->AIDataPtr;
    if (ai_data->ActorType != ACTOR_TYPE_PLAYER) {
        return false;
    }
    return (ai_data->JoypadHeld & JOYPAD_B) != 0;
}

/* Cancel the current attack and start a move if a direction is pressed
 * and the panel that way can be entered. */
static void try_move_out_of_attack(BattleObject *object, AIAttackVars *attack_vars) {
    if (!object_can_move(object)) {
        return;
    }

    u32 direction = check_direction_buttons(object, 0, (uintptr_t)object).direction;
    if (direction == 0) {
        return;
    }

    if (try_get_next_panel_in_facing_direction(direction, object, object, direction, attack_vars).panel_x == 0) {
        return;
    }

    /* the direction is carried through ending the attack and then starts the move */
    u32 move_direction = clear_temp_attack(object, direction);
    u32 cross_byte = cross_navi_table_byte(object);
    u32 faction = alliance_faction_from_battle_object(object);
    init_attack_vars_and_start(move_direction, cross_byte, faction, object, move_direction, cross_byte,
                               (uintptr_t)attack_vars);
}

/* Per-frame update of a charged, repeatable attack. While the step timer runs,
 * the player may move out of it. When it expires, either flag another cycle
 * (forced cycles remaining, or B still held) or clear the attack.
 * exit_value is only handed on to the routine that ends the attack. */
static void step_repeatable_attack(BattleObject *object, AIAttackVars *attack_vars, u32 exit_value) {
    /* first frame: load the step timer */
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepTimer = attack_vars->ChargeCycles;
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    s32 step_timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = step_timer;
    if (step_timer >= 0) {
        try_move_out_of_attack(object, attack_vars);
        return;
    }

    bool repeat = false;
    u32 cycles = attack_vars->TimerOrCycles;
    if (cycles != 0) {
        cycles--;
        attack_vars->TimerOrCycles = cycles;
        repeat = cycles != 0;
    }

    if (!repeat) {
        repeat = wants_to_repeat_attack(object);
    }

    if (repeat) {
        attack_vars->ScratchVarWord = REPEAT_ATTACK_STEP;
        attack_vars->StepAndInitFlag = 0;
    } else {
        clear_temp_attack(object, exit_value);
    }
}

void update_repeatable_attack(BattleObject *object, AIAttackVars *attack_vars) {
    step_repeatable_attack(object, attack_vars, 0);
}

/* battle_aiAttackVarsTryResetAndProcessAction_80EC67E(r5 = battle object, r7 = attack vars);
 * r4 and r6 are preserved */
Next battle_aiAttackVarsTryResetAndProcessAction_80EC67E(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r5 = R5, saved_r7 = R7;
    step_repeatable_attack(G(BattleObject, R5), G(AIAttackVars, R7), R6);
    R4 = saved_r4;
    R6 = saved_r6;
    R5 = saved_r5, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_placeBeastStrikeEffects ── */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_placeBeastStrikeEffects(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_ai_placeBeastStrikeEffects;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_ai_placeBeastStrikeEffects
call_object_getCoordinatesForPanels_ai_placeBeastStrikeEffects(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_ai_placeBeastStrikeEffects){result.x, result.y};
}

u8 get_alliance_navi_stats_byte(BattleObject *battleObject, u32 statOffset);
SpawnLinkedResult_object_spawnLinkedType3 spawn_linked_type3_object_spawnLinkedType3(u32 x, u32 y, u32 z, u32 params,
                                                                                     BattleObject *owner, u32 damage,
                                                                                     u32 extra_vars);

/* Beast-strike effect spawns. Positions are in 16.16 fixed point. */
#define BEAST_STRIKE_STEP_X 0x1E0000u /* x step per facing unit */
#define BEAST_STRIKE_BACK_Y 0x180000u /* y offset for the back-row effects */
#define BEAST_STRIKE_FWD_Y  0x300000u /* y offset applied after BACK_Y */
#define BEAST_STRIKE_Z_STEP 0x0C0000u /* z offset of the last effect */

enum {
    NAVI_STATS_FORM_OFFSET = 0x2C, /* NaviStats byte holding the navi's current form */
    FIRST_BEAST_FORM = 0x0B,       /* form value of the first entry of the variant table */
    TRAILING_EFFECT_VARIANT = 2    /* added to the spawn flags for the effects after the first */
};

/* Spawns the strike effects on the panel in front of the attacker.
 * spawnFlags: base spawn flags; a byte chosen by the owner side's form goes into bits 24..31.
 * battleObj:  the attacking battle object.
 * attackVars: AI attack vars; a nonzero SubStepIndex adds two more effects.
 * strikeZ:    z position of the effects; the original also hands it on as their extra variable.
 * damage:     damage of the effects. */
void place_beast_strike_effects(u32 spawnFlags, BattleObject *battleObj, AIAttackVars *attackVars, u32 strikeZ,
                                u32 damage) {
    call_object_getCoordinatesForPanels_result_ai_placeBeastStrikeEffects coords;
    SpawnLinkedResult_object_spawnLinkedType3 spawn;
    u32 form, flags, facing, panelX, panelY, x, y, xShifted;

    /* The variant for the current form goes into the top byte of the spawn flags. */
    form = get_alliance_navi_stats_byte(battleObj, NAVI_STATS_FORM_OFFSET);
    flags = spawnFlags | (byte_80EC784[(form - FIRST_BEAST_FORM)] << 24);

    /* Target panel: one panel in front of the attacker. */
    facing = call_object_getFrontDirection_ai_placeBeastStrikeEffects(battleObj);
    panelX = battleObj->PanelX;
    panelY = battleObj->PanelY;
    coords = call_object_getCoordinatesForPanels_ai_placeBeastStrikeEffects(facing + panelX, panelY);
    x = coords.x;
    y = coords.y;

    /* The first effect sits on the target panel. */
    spawn = spawn_linked_type3_object_spawnLinkedType3(x, y, strikeZ, flags, battleObj, damage, strikeZ);
    battleObj = spawn.owner;
    flags += TRAILING_EFFECT_VARIANT;

    /* Shift x back by one step per facing unit (facing is queried again). */
    facing = call_object_getFrontDirection_ai_placeBeastStrikeEffects(battleObj);
    xShifted = x - facing * BEAST_STRIKE_STEP_X;

    /* Later sub-steps add two more effects around the shifted position. */
    if (attackVars->SubStepIndex != 0) {
        spawn = spawn_linked_type3_object_spawnLinkedType3(xShifted, y - BEAST_STRIKE_BACK_Y, strikeZ, flags, battleObj,
                                                           damage, strikeZ);
        battleObj = spawn.owner;

        spawn_linked_type3_object_spawnLinkedType3(xShifted, y - BEAST_STRIKE_BACK_Y + BEAST_STRIKE_FWD_Y,
                                                   strikeZ - BEAST_STRIKE_Z_STEP, flags, battleObj, damage, strikeZ);
    }
}

/* ai_placeBeastStrikeEffects: r0 = spawn flags, r1 = damage, r3 = z position, r5 = battle object,
 * r7 = AI attack vars. r4 to r7 end with their entry values. */
Next ai_placeBeastStrikeEffects(void) {
    u32 keepR4 = R4, keepR5 = R5, keepR6 = R6, keepR7 = R7;
    place_beast_strike_effects(R0, G(BattleObject, keepR5), G(AIAttackVars, keepR7), R3, R1);
    R4 = keepR4, R5 = keepR5;
    R6 = keepR6;
    R7 = keepR7;
    RETURN_TO_CALLER();
}

/* ── ai_clearTempAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void reset_battle_object_phase(BattleObject *battle_object);
/* generated wrapper: battle_resetObjectPhaseCounter_80B8E58 calls its typed function reset_battle_object_phase directly (C values, no guest registers) */
static inline void call_battle_resetObjectPhaseCounter_80B8E58(u32 battle_object) {
    reset_battle_object_phase(G(BattleObject, battle_object));
}

ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);
/* generated wrapper: object_exitAttackState calls its typed function exit_attack_state_object_exitAttackState directly (C values, no guest registers) */
static inline u32 call_object_exitAttackState_ai_clearTempAttack(BattleObject *battle_object, u32 r6) {
    exit_attack_state_object_exitAttackState(battle_object);
    return r6;
}

/* Clears the AI's temp-attack link on this battle object, then exits its attack state.
 * The exit call receives r5 (the object) plus r6 and r7 unchanged. Returns the r6 result
 * of object_exitAttackState. */
u32 clear_temp_attack(BattleObject *battle_object, u32 exit_arg6) {
    battle_object->RelatedObject1Ptr = NULL;

    AIData *ai_data = battle_object->AIDataPtr;
    u32 temp_attack_object = (uintptr_t)ai_data->TempAttackObjectPtr;
    call_battle_resetObjectPhaseCounter_80B8E58(temp_attack_object);

    u32 exit = call_object_exitAttackState_ai_clearTempAttack(battle_object, exit_arg6);
    return exit;
}

/* ai_clearTempAttack(r5 = battle object, r6, r7) -> r6 */
Next ai_clearTempAttack(void) {
    R6 = clear_temp_attack(G(BattleObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── dispatchAIAttackHandler_80EC7A6 ── */
void thunder_attack_step(BattleObject *object, AIAttackVars *vars, u32 *collisionOrColumn, u32 *spawnDetail,
                         u32 *spawnBoost, u32 *spawnDamage, ThunderSpawnResult *spawned, const u32 *elementOrAlliance,
                         u32 spawn_y, u32 spawn_z);
ExitAttackResult attack_step_countdown(BattleObject *battle_obj, AIAttackVars *attack_vars, u32 held_value);

/* The steps of the attack: byte offsets into off_80EC7B8 (aiAttack_thunder_80EC7C0, aiAttack_windUpCountdown_80EC81E) */
enum { THUNDER_STEP_CAST = 0, THUNDER_STEP_COUNTDOWN = 4 };

/* Run the current step of the attack; spawn_y and spawn_z are where the cast spawns its object. Returns what the step leaves
 * for the caller; rest: what was there before. */
static AttackStepRest run_ai_attack_handler(BattleObject *object, AIAttackVars *attack, u32 spawn_y, u32 spawn_z,
                                            AttackStepRest rest) {
    rest.value = thunder_attack_steps[attack->AttackStep / sizeof(*thunder_attack_steps)]; /* the address of the step */
    switch (attack->AttackStep) {
    case THUNDER_STEP_CAST: {
        ThunderSpawnResult spawned;
        thunder_attack_step(object, attack, &rest.value, &rest.detail, &rest.boost, &rest.damage, &spawned,
                            &spawned.element_or_facing, spawn_y, spawn_z);
        break;
    }
    case THUNDER_STEP_COUNTDOWN: {
        ExitAttackResult exit = attack_step_countdown(object, attack, rest.value);
        rest.value = exit.ai_or_collision_data;
        rest.detail = (rest.detail & exit.keep_mask) | exit.ai_data;
        break;
    }
    default: /* no such step in the table */
        break;
    }
    return rest;
}

/* dispatchAIAttackHandler_80EC7A6(r5 = battle object, r7 = AI attack vars, r8 and r9 = spawn position) */
Next dispatchAIAttackHandler_80EC7A6(void) {
    AttackStepRest rest = {R1, R3, R4, R6};
    rest = run_ai_attack_handler(G(BattleObject, R5), G(AIAttackVars, R7), R8, R9, rest);
    R1 = rest.value;
    R3 = rest.detail;
    R4 = rest.boost;
    R6 = rest.damage;
    RETURN_TO_CALLER();
}

/* ── aiAttack_thunder_80EC7C0 ── */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
void clear_attack_var(BattleObject *actor, u32 spawn_y, u32 spawn_z);
DefaultCounterResult set_object_default_counter_time(BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
FrontDirection front_direction_of(BattleObject *obj);
ThunderSpawnResult spawn_thunder_object(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                        BattleObject *parent, u32 damage, BattleObject *relatedObject);

enum { THUNDER_CAST_ANIMATION = 0x0E, THUNDER_SPAWN_STEP = 1, THUNDER_LAST_STEP = 4, THUNDER_SPAWN_PARAMS = 10 << 16 };

/* Advance the Thunder attack by one frame.
 * Update each output only on the paths that produce it. */
void thunder_attack_step(BattleObject *object, AIAttackVars *vars, u32 *collisionOrColumn, u32 *spawnDetail,
                         u32 *spawnBoost, u32 *spawnDamage, ThunderSpawnResult *spawned, const u32 *elementOrAlliance,
                         u32 spawn_y, u32 spawn_z) {
    if (vars->StepInitialized == 0) {
        set_object_animation_object_setAnimation(object, THUNDER_CAST_ANIMATION);
        clear_attack_var(object, spawn_y, spawn_z);
        *spawnDetail = spawn_z;
        set_object_default_counter_time(object);
        SetFlagResult flagged = object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);
        *collisionOrColumn = (uintptr_t)flagged.collisionData;
        vars->StepInitialized = AI_STEP_INITIALIZED;
        vars->StepTimer = 0;
    }

    if (vars->StepTimer == THUNDER_SPAWN_STEP) {
        /* Spawn Thunder one panel in front of the caster. */
        u32 facing = front_direction_of(object).facing_multiplier;
        u32 column = facing + object->PanelX;
        u32 row = object->PanelY;
        u32 element = vars->HitElementFlags;

        /* The packed boost word runs from AttackBoost2 through AttackStepIndex. */
        u32 boost = vars->AttackBoost2 | (vars->TimerOrCycles << 8) | (vars->SubStepIndex << 16) |
                    (vars->AttackStepIndex << 24);

        /* ExtraDamage occupies the upper half of the damage word. */
        u32 damage = (vars->Damage | (vars->ExtraDamage << 16)) + vars->AttackBoost;

        *spawned = spawn_thunder_object(column, row, element, THUNDER_SPAWN_PARAMS, boost, object, damage, NULL);
        *collisionOrColumn = spawned->panelX;
        *spawnDetail = *elementOrAlliance;
        *spawnBoost = boost;
        *spawnDamage = damage;
    }

    /* Check the full incremented timer before truncation to its stored width. */
    s32 stepTimer = vars->StepTimer + 1;
    vars->StepTimer = stepTimer;
    if (stepTimer > THUNDER_LAST_STEP) {
        /* Mark the hit and clear the step-initialized flag together. */
        vars->AttackStep = AI_ATTACK_STEP_START;
        vars->StepInitialized = 0;
    }
}

/* Advance the battle object's Thunder attack. */
Next aiAttack_thunder_80EC7C0(void) {
    u32 object = R5;
    u32 attack = R7;
    ThunderSpawnResult spawned;
    thunder_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3, &R4, &R6, &spawned,
                        &spawned.element_or_facing, R8, R9);
    R5 = object;
    R7 = attack;
    RETURN_TO_CALLER();
}

/* ── aiAttack_windUpCountdown_80EC81E ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Keep mask that leaves every bit of the caller's values in place. */
#define KEEP_ALL_BITS 0xFFFFFFFF

/* Ticks the wind-up timer of an attack. When it runs out, detaches the attack object
 * from the battle object and leaves the attack state.
 * Returns the attack-state exit result; while the timer is still running, the result
 * keeps the caller's values (`held_value` and an all-ones keep mask). */
ExitAttackResult attack_step_countdown(BattleObject *battle_obj, AIAttackVars *attack_vars, u32 held_value) {
    /* First step of this attack: arm the timer and set the attack element to 4. */
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Tick the timer down by one. The timer is a 16-bit value, so a result below
     * zero is stored as 0xFFFF and the exit test below is done on the signed value. */
    s32 timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;
    if (timer >= 0) {
        /* Order: held value, carry, keep mask, object flags, AI data. */
        ExitAttackResult still_waiting = {held_value, 0, KEEP_ALL_BITS, 0, 0};
        return still_waiting;
    }

    /* Timer expired: clear the battle object's links to the attack and leave the state. */
    battle_obj->RelatedObject1Ptr = NULL;
    AIData *ai_data = battle_obj->AIDataPtr;
    ai_data->TempAttackObjectPtr = NULL;
    return exit_attack_state_object_exitAttackState(battle_obj);
}

/* aiAttack_windUpCountdown_80EC81E: r5 = battle object, r7 = attack vars. */
Next aiAttack_windUpCountdown_80EC81E(void) {
    ExitAttackResult result = attack_step_countdown(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    R1 = result.ai_or_collision_data;
    R3 = (R3 & result.keep_mask) | result.ai_data;
    RETURN_TO_CALLER();
}

/* ── aiAttack_finishAndBumpAlliance_80EC844 ── */
u32 apply_hp_and_handle_special(u32 hp, u32 checkSpecial, u32 savedR4, BattleObject *obj);
TableAddResult add_saturated_table_byte(u32 row, u32 column, u32 addend);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    ALLIANCE_COUNTER_COLUMN = 5 /* column of the alliance's row that this attack bumps */
};

/* What is left over from ending the attack and handed back to the caller. */
typedef struct {
    ExitAttackResult attackExit; /* what leaving the attack state reported */
    u32 counterRowBase;          /* row of the alliance's counter in the table */
} FinishAttackResult;

/* Wind down an AI attack: apply this difficulty tier's HP amount from the table to the
 * battle object, bump the alliance's saturated counter, then leave the attack state. */
static FinishAttackResult finish_ai_attack(BattleObject *obj, AIAttackVars *aiVars) {
    /* Table of u16 amounts indexed by difficulty tier. */
    u32 tier = aiVars->AttackVariant;
    const u16 *amountEntry = &byte_80EC870[tier];

    /* The HP routine also takes the address of the table entry. */
    apply_hp_and_handle_special(*amountEntry, 1, (uintptr_t)amountEntry, obj);

    /* Saturating counter for the object's alliance. */
    TableAddResult counter = add_saturated_table_byte(obj->Alliance, ALLIANCE_COUNTER_COLUMN, 1);

    FinishAttackResult result;
    result.attackExit = exit_attack_state_object_exitAttackState(obj);
    result.counterRowBase = counter.row_base;
    return result;
}

/* aiAttack_finishAndBumpAlliance_80EC844: inputs r5 (battle object), r7 (AI attack vars).
 * The caller's r4 is held across the call and put back. */
Next aiAttack_finishAndBumpAlliance_80EC844(void) {
    u32 callerR4 = R4, saved_r6 = R6, saved_r7 = R7;
    FinishAttackResult result = finish_ai_attack(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = result.attackExit.ai_or_collision_data;
    R3 = (result.counterRowBase & result.attackExit.keep_mask) | result.attackExit.ai_data;
    R4 = callerR4;
    R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}
