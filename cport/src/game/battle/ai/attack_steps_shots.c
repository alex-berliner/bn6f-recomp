/*
 * battle/ai/attack_steps_shots.c
 * Attack steps of AirShot, TankCan, MachGun and other guns.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_aiAttackStateDispatch_80EC884 ── */

/* the handlers of off_80EC898 (typed functions, called directly) */
AIAttackRegs_aiAttack_chargeAndFireStep_80EC8A0 ai_attack_step_sub_80EC8A0(u32 r1_in, u32 r3_in, BattleObject *obj,
                                                                           AIAttackVars *vars);
AttackTickResult_ai_attackTickDelayTimer_80EC90E ai_attackTickDelayTimer(BattleObject *battleObj,
                                                                         AIAttackVars *attackVars, u32 heldFirst,
                                                                         u32 heldSecond);

/* Selectors of off_80EC898 (a byte offset; the ROM words, in order: 0x080ec8a1, 0x080ec90f). */
enum {
    RUN_AI_ATTACK_CHARGE_AND_FIRE_STEP_80EC8A0 = 0,
    RUN_AI_ATTACK_TICK_DELAY_TIMER_80EC90E = 4,
};

/* battle_aiAttackStateDispatch_80EC884: pick the attack-state handler for the
 * current attack step and run it. The table is indexed by the raw element byte,
 * as the original does (no scaling). */
static void dispatch_attack_state(AIAttackVars *attack_vars, BattleObject *object, u32 *last_value, u32 *last_address) {
    u8 hit_element = attack_vars->AttackStep;
    *last_value =
        off_80EC898[hit_element / sizeof(*off_80EC898)]; /* the original enters the handler with this in the register */
    switch (hit_element) {
    case RUN_AI_ATTACK_CHARGE_AND_FIRE_STEP_80EC8A0: {
        AIAttackRegs_aiAttack_chargeAndFireStep_80EC8A0 out =
            ai_attack_step_sub_80EC8A0(*last_value, *last_address, object, attack_vars);
        *last_value = out.last_value;
        *last_address = out.last_address;
        break;
    }
    case RUN_AI_ATTACK_TICK_DELAY_TIMER_80EC90E: {
        AttackTickResult_ai_attackTickDelayTimer_80EC90E out =
            ai_attackTickDelayTimer(object, attack_vars, *last_value, *last_address);
        *last_value = out.last_value;
        *last_address = out.last_address;
        break;
    }
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b590) */
        break;
    }
}

/* battle_aiAttackStateDispatch_80EC884(r7 = attack vars, lr = return address) */
Next battle_aiAttackStateDispatch_80EC884(void) {
    u32 saved_r4 = R4;
    dispatch_attack_state(G(AIAttackVars, R7), G(BattleObject, R5), &R1, &R3);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── aiAttack_chargeAndFireStep_80EC8A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
/* generated wrapper: object_setAnimation calls its typed function set_object_animation_object_setAnimation directly (C values, no guest registers) */
static inline void call_object_setAnimation_sub_80EC8A0(u32 animation, BattleObject *object) {
    set_object_animation_object_setAnimation(object, animation);
}

CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_sub_80EC8A0(u32 flagBits, BattleObject *object) {
    return object_set_flag1(flagBits, object).flags;
}

AttackVariantResult read_attack_variant(BattleObject *battleObject);
typedef struct {
    u32 variant;
    u32 table;
} call_ai_getAttackVariant_result;
/* generated wrapper: ai_getAttackVariant calls its typed function read_attack_variant directly (C values, no guest registers) */
static inline call_ai_getAttackVariant_result call_ai_getAttackVariant(BattleObject *battleObject) {
    AttackVariantResult result = read_attack_variant(battleObject);
    return (call_ai_getAttackVariant_result){result.variant, result.table};
}

SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 attack_variant, u32 *z_or_pool_end);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80EC8A0(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

SpawnInitResult_battle_SpawnAndInitObjectType3_80C4FFE spawn_and_init_type3(u32 panel_x, u32 panel_y, u32 element,
                                                                            u32 spawn_z, u32 spawn_params,
                                                                            BattleObject *related_object,
                                                                            u32 damage_counter_disabler);

enum {
    CHARGE_AND_FIRE_ANIMATION = 9,
    CHARGE_AND_FIRE_SOUND = 0xAF,
    TEMP_ATTACK_SPAWN_PARAMS_aiAttack_chargeAndFireStep_80EC8A0 = 0x13, /* the attack variant goes in the byte above */
    PROJECTILE_SPAWN_Z = 0x18 << 16,
    ATTACK_END_TICK = 10
};

/* First tick: play the windup, spawn the temp attack object, play the sound
 * effect and mark the attack as in progress.
 * Returns the two values the object spawn leaves for the caller. */
static AIAttackRegs_aiAttack_chargeAndFireStep_80EC8A0 start_attack(u32 collision_address, BattleObject *obj,
                                                                    AIAttackVars *vars) {
    call_object_setAnimation_sub_80EC8A0(CHARGE_AND_FIRE_ANIMATION, obj);
    CounterResult counter = reset_counter_time(obj, collision_address);
    vars->StepTimer = 0;

    u32 flags = call_object_setFlag1_sub_80EC8A0(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, obj);

    call_ai_getAttackVariant_result attack = call_ai_getAttackVariant(obj);
    u32 spawnParams = (attack.variant << 8) + TEMP_ATTACK_SPAWN_PARAMS_aiAttack_chargeAndFireStep_80EC8A0;
    u32 spawnZ = counter.collision_address;
    SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 tempAttack =
        spawn_linked_temp_attack(attack.table, flags, spawnZ, spawnParams, obj,
                                 (u32 *)&obj->AIDataPtr->TempAttackObjectPtr, attack.variant, &spawnZ);

    play_sound_effect(CHARGE_AND_FIRE_SOUND, tempAttack.header_flags_or_slot_mask);

    vars->StepInitialized = AI_STEP_INITIALIZED;
    return (AIAttackRegs_aiAttack_chargeAndFireStep_80EC8A0){tempAttack.active_flags_or_incoming_value, spawnZ};
}

/* Attack already in progress: on step 5 spawn the projectile, then advance
 * the step timer and set AttackStep when it reaches 10.
 * The init result and collision address stay as they are unless the projectile
 * is spawned. */
static AIAttackRegs_aiAttack_chargeAndFireStep_80EC8A0 advance_attack(u32 init_result, u32 collision_address,
                                                                      BattleObject *obj, AIAttackVars *vars) {
    AIAttackRegs_aiAttack_chargeAndFireStep_80EC8A0 out = {init_result, collision_address};

    if (vars->StepTimer == AI_ATTACK_STEP_TIMER_SETTLE_DELAY) {
        u32 front = call_object_getFrontDirection_sub_80EC8A0(obj);
        u32 panelX = obj->PanelX;
        u32 panelY = obj->PanelY;
        u32 spawnParams = vars->BoostTimerAndStepIndexes;
        u32 damage = vars->DamageAndExtraDamage;
        u32 boost = vars->AttackBoost;

        SpawnInitResult_battle_SpawnAndInitObjectType3_80C4FFE projectile =
            spawn_and_init_type3(front + panelX, panelY, boost, PROJECTILE_SPAWN_Z, spawnParams, obj, damage + boost);
        out.last_value = projectile.init_result;
        out.last_address = boost;
    }

    u32 timer = vars->StepTimer + 1;
    vars->StepTimer = timer;
    if (timer == ATTACK_END_TICK) {
        vars->StepAndInitFlag = AI_ATTACK_STEP_START;
    }

    return out;
}

/* One tick of the charge-and-fire attack of a battle object's AI. */
AIAttackRegs_aiAttack_chargeAndFireStep_80EC8A0 ai_attack_step_sub_80EC8A0(u32 init_result, u32 collision_address,
                                                                           BattleObject *obj, AIAttackVars *vars) {
    if (vars->StepInitialized == 0) {
        return start_attack(collision_address, obj, vars);
    }
    return advance_attack(init_result, collision_address, obj, vars);
}

/* aiAttack_chargeAndFireStep_80EC8A0: adapter. R1 is read so it can be passed through when the
 * original leaves it unchanged. Flags are clobbered, so none are set.
 * The callees may leave R4, R5 and R7 changed, so they are put back. */
Next aiAttack_chargeAndFireStep_80EC8A0(void) {
    u32 savedR4 = R4, object = R5, savedR7 = R7;
    AIAttackRegs_aiAttack_chargeAndFireStep_80EC8A0 out =
        ai_attack_step_sub_80EC8A0(R1, R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = out.last_value;
    R3 = out.last_address;
    R4 = savedR4;
    R5 = object;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── ai_attackTickDelayTimer_80EC90E ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Counts down the attack's step timer. Once it runs out, detaches the attack
 * object from the battle object and exits the attack state. The two held values
 * pass through unchanged unless the attack state is exited. */
AttackTickResult_ai_attackTickDelayTimer_80EC90E ai_attackTickDelayTimer(BattleObject *battleObj,
                                                                         AIAttackVars *attackVars, u32 heldFirst,
                                                                         u32 heldSecond) {
    AttackTickResult_ai_attackTickDelayTimer_80EC90E unchanged = {heldFirst, heldSecond};
    s32 stepTimer;
    AIData *aiData;
    /* The leading word of the exit result is the value handed on as the first
     * held value: the AI data pointer, or what clearing the flags left. */
    ExitAttackResult exited; /* leaving the attack state does not need it */

    /* First tick: start the intro wait and set the default element. */
    if (attackVars->StepInitialized == 0) {
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_INTRO_WAIT;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Count down. The timer is loaded zero-extended, so "stepTimer >= 0"
     * is the same as the original's bge after the subtract. */
    stepTimer = attackVars->StepTimer - 1;
    attackVars->StepTimer = stepTimer;
    if (stepTimer >= 0) {
        return unchanged;
    }

    /* Delay finished: unlink the attack object and leave the attack state. */
    battleObj->RelatedObject1Ptr = NULL;
    aiData = battleObj->AIDataPtr;
    aiData->TempAttackObjectPtr = NULL;

    exited = exit_attack_state_object_exitAttackState(battleObj);
    return (AttackTickResult_ai_attackTickDelayTimer_80EC90E){exited.ai_or_collision_data,
                                                              (heldSecond & exited.keep_mask) | exited.ai_data};
}

/* ai_attackTickDelayTimer_80EC90E: r5 = battle object, r6 = exit parameter,
 * r7 = attack vars. Returns r1 and r3. */
Next ai_attackTickDelayTimer_80EC90E(void) {
    AttackTickResult_ai_attackTickDelayTimer_80EC90E out =
        ai_attackTickDelayTimer(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    R1 = out.last_value;
    R3 = out.last_address;
    RETURN_TO_CALLER();
}

/* ── ai_getAttackVariant ── */
/* Read the attack variant for an AI-driven battle object.
 * The variant is the byte at table[AIIndex], where the table is the
 * one at A_off_80EC944. Returns the variant and the table address. */

AttackVariantResult read_attack_variant(BattleObject *battleObject) {
    AIData *aiData = battleObject->AIDataPtr;
    u32 aiIndex = aiData->AIIndex;
    const u8 *table = off_80EC944;

    AttackVariantResult result;
    result.variant = table[aiIndex];
    result.table = (uintptr_t)table;
    return result;
}

/* ai_getAttackVariant: inputs r5 (battle object), outputs r0 (variant), r1 (table address) */
Next ai_getAttackVariant(void) {
    AttackVariantResult result = read_attack_variant(G(BattleObject, R5));
    R0 = result.variant;
    R1 = result.table;
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchStateStep_80EC960 ── */
/* AI attack state-machine dispatcher.
 *
 * Reads the attack state byte from the AI attack vars block and uses it as a
 * raw byte offset into the two-entry handler table at off_80EC974: either
 * spawn the attack's pattern objects, or count the attack's timer down and
 * leave the attack state when it expires. */

PatternAttackResult_ai_spawnPatternObjects spawn_pattern_objects(BattleObject *object, AIAttackVars *attack,
                                                                 u32 soundArg, u32 initialR1, u32 initialR3);
ExitAttackResult aiAttack_tickTimerAndExitWhenDone(BattleObject *object, AIAttackVars *attack);

/* The state byte is the byte offset of its handler in the table. */
enum { STEP_SPAWN_PATTERN = 0, STEP_TICK_AND_EXIT_aiAttack_dispatchStateStep_80EC960 = 4 };

typedef struct {
    PatternAttackResult_ai_spawnPatternObjects values; /* the two values the step hands back to the caller */
    u32 keep_entry; /* all ones when the caller's saved values must be put back after the step, else 0 */
} AttackStepResult_aiAttack_dispatchStateStep_80EC960;

/* One step of the AI attack: pick and run the handler for the state byte.
 * The table is indexed by the byte itself, not scaled by the entry size. */
static AttackStepResult_aiAttack_dispatchStateStep_80EC960 run_ai_attack_step_sub_80EC960(BattleObject *object,
                                                                                          AIAttackVars *attack_vars,
                                                                                          u32 sound_arg,
                                                                                          u32 carried_value) {
    u32 state = attack_vars->AttackStep;
    u32 handler = off_80EC974[state / sizeof(*off_80EC974)];
    AttackStepResult_aiAttack_dispatchStateStep_80EC960 step = {{handler, carried_value}, 0};

    switch (state) {
    case STEP_SPAWN_PATTERN:
        step.values = spawn_pattern_objects(object, attack_vars, sound_arg, handler, carried_value);
        step.keep_entry = -1;
        break;
    case STEP_TICK_AND_EXIT_aiAttack_dispatchStateStep_80EC960: {
        ExitAttackResult exit = aiAttack_tickTimerAndExitWhenDone(object, attack_vars);
        step.values = (PatternAttackResult_ai_spawnPatternObjects){(handler & exit.goes_on) | exit.ai_or_collision_data,
                                                                   (carried_value & exit.keep_mask) | exit.ai_data};
        break;
    }
    default: /* past the end of the table: out of domain */
        break;
    }
    return step;
}

/* aiAttack_dispatchStateStep_80EC960(r7 = AI attack vars block)
 * inputs: r2 r5 r6 r7 r10 lr; outputs: r1 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 */
Next aiAttack_dispatchStateStep_80EC960(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    AttackStepResult_aiAttack_dispatchStateStep_80EC960 step =
        run_ai_attack_step_sub_80EC960(G(BattleObject, R5), G(AIAttackVars, R7), R2, R3);
    R1 = step.values.r1;
    R3 = step.values.r3;
    R4 = savedR4;
    R6 = (R6 & ~step.keep_entry) | (savedR6 & step.keep_entry);
    R7 = (R7 & ~step.keep_entry) | (savedR7 & step.keep_entry);
    RETURN_TO_CALLER();
}

/* ── ai_spawnPatternObjects ── */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
DefaultCounterResult set_object_default_counter_time(BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
FrontDirection front_direction_of(BattleObject *obj);
SpawnInitResult_battle_spawnAndInitObject0x33_80CA686 spawn_and_init_object_0x33(u32 init_arg0, u32 spawn_arg1,
                                                                                 u32 spawn_arg2, u32 spawn_arg3,
                                                                                 u32 spawn_arg4,
                                                                                 BattleObject *caller_value,
                                                                                 u32 damage);

enum {
    PATTERN_ATTACK_ANIMATION = 0xC,
    PATTERN_ATTACK_SOUND_ai_spawnPatternObjects = 0xD8,
    PANEL_OFFSET_LIST_END_ai_spawnPatternObjects = 0x7F, /* dx value that closes an offset list */
    PATTERN_OBJECT_INIT_PARAM = 5
};

/* One entry of a panel offset list, layout as this function uses it. */
typedef struct {
    s8 dx;
    s8 dy;
} PanelOffset_ai_spawnPatternObjects;

/* Attack step: set up the attack, spawn its objects in a panel pattern on the
 * trigger frame, and count the step timer down to the next step.
 * The two returned values are the incoming ones unless a path replaces them. */
PatternAttackResult_ai_spawnPatternObjects spawn_pattern_objects(BattleObject *object, AIAttackVars *attack,
                                                                 u32 soundArg, u32 initialR1, u32 initialR3) {
    u32 collision_or_panel_row = initialR1;
    u32 collision_or_list_end = initialR3;

    /* Start the attack animation and open the counter window. */
    if (attack->StepInitialized == 0) {
        set_object_animation_object_setAnimation(object, PATTERN_ATTACK_ANIMATION);
        play_sound_effect(PATTERN_ATTACK_SOUND_ai_spawnPatternObjects, soundArg);
        DefaultCounterResult counter = set_object_default_counter_time(object);
        if (counter.collision_address != 0) { /* 0: the counter was not set */
            collision_or_list_end = counter.collision_address;
        }
        collision_or_panel_row = (uintptr_t)object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object).collisionData;
        /* Both values end up holding the object's collision data address. */

        attack->StepTimer = AI_ATTACK_STEP_TIMER_PERIODIC_RESET;
        attack->StepInitialized = AI_STEP_INITIALIZED;
    }

    if (attack->StepTimer == AI_ATTACK_STEP_TIMER_PERIODIC_TRIGGER) {
        u32 tier = attack->AttackVariant;
        u32 pattern = dword_80ECA08[tier];
        const PanelOffset_ai_spawnPatternObjects *offset =
            (const PanelOffset_ai_spawnPatternObjects *)PanelOffsetListsPointerTable[pattern];
        u32 direction = front_direction_of(object).facing_multiplier;
        u32 originX = object->PanelX + direction;
        u32 originY = object->PanelY;
        u32 damage = attack->DamageAndExtraDamage + attack->AttackBoost;
        u32 initFlag = attack->HitElementFlags;

        /* Mirror the pattern around the panel directly ahead of the attacker. */
        for (;;) {
            s32 dx = offset->dx;
            if (dx == PANEL_OFFSET_LIST_END_ai_spawnPatternObjects) {
                break;
            }

            s32 dy = offset->dy;
            spawn_and_init_object_0x33(originX + dx * direction, originY + dy, initFlag, 0, PATTERN_OBJECT_INIT_PARAM,
                                       object, damage);
            offset++;
        }

        collision_or_panel_row = originY;
        collision_or_list_end = PANEL_OFFSET_LIST_END_ai_spawnPatternObjects;
    }

    s32 remaining = attack->StepTimer - 1;
    attack->StepTimer = remaining;
    if (remaining < 0) {
        attack->StepTimer = AI_ATTACK_STEP_TIMER_SETTLE_DELAY;
        attack->StepAndInitFlag = AI_ATTACK_STEP_START;
    }

    return (PatternAttackResult_ai_spawnPatternObjects){collision_or_panel_row, collision_or_list_end};
}

Next ai_spawnPatternObjects(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    PatternAttackResult_ai_spawnPatternObjects result =
        spawn_pattern_objects(G(BattleObject, R5), G(AIAttackVars, R7), R2, R1, R3);
    R1 = result.r1;
    R3 = result.r3;
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickTimerAndExitWhenDone_80ECA0C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Count the attack's step timer down by one. When it goes negative,
 * leave the attack state through object_exitAttackState. */
ExitAttackResult aiAttack_tickTimerAndExitWhenDone(BattleObject *object, AIAttackVars *attack) {
    s32 step_timer = attack->StepTimer - 1;

    attack->StepTimer = step_timer;

    if (step_timer < 0) {
        return exit_attack_state_object_exitAttackState(object);
    }
    return ATTACK_GOES_ON;
}

Next aiAttack_tickTimerAndExitWhenDone_80ECA0C(void) {
    ExitAttackResult result = aiAttack_tickTimerAndExitWhenDone(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = (R1 & result.goes_on) | result.ai_or_collision_data;
    R3 = (R3 & result.keep_mask) | result.ai_data;
    RETURN_TO_CALLER();
}

/* ── aiAttackDispatch_80ECA34 ── */
void buster_shot_attack(u32 *spawn_result, u32 *spawn_unused, u32 *shot_params, u32 *shot_damage, u32 sound_param,
                        BattleObject *actor, AIAttackVars *vars, u32 spawn_y, u32 spawn_z);
ExitAttackResult tick_attack_step_aiAttack_waitTimerThenExit_80ECAA4(BattleObject *object, AIAttackVars *attack_vars,
                                                                     u32 incoming_value);

/* Byte offsets into the handler table, as held in the AttackStep byte. */
enum { HANDLER_BUSTER_SHOT = 0, HANDLER_WAIT_THEN_EXIT = 4 };

/* Dispatch on the attack's attack step: the byte is used as a byte offset into a
 * two-entry handler table, and that handler runs. The loaded handler address is
 * the starting value of the spawn result, which the handler may keep or replace. */
static void dispatch_hit_element(u32 *spawn_result, u32 *spawn_unused, u32 *shot_params, u32 *shot_damage,
                                 u32 sound_param, BattleObject *actor, AIAttackVars *vars, u32 spawn_y, u32 spawn_z) {
    u32 hit_element = vars->AttackStep;

    *spawn_result = off_80ECA48[hit_element / sizeof(*off_80ECA48)];

    switch (hit_element) {
    case HANDLER_BUSTER_SHOT:
        buster_shot_attack(spawn_result, spawn_unused, shot_params, shot_damage, sound_param, actor, vars, spawn_y,
                           spawn_z);
        break;
    case HANDLER_WAIT_THEN_EXIT: {
        ExitAttackResult result = tick_attack_step_aiAttack_waitTimerThenExit_80ECAA4(actor, vars, *spawn_result);

        *spawn_result = result.ai_or_collision_data;
        *spawn_unused = (*spawn_unused & result.keep_mask) | result.ai_data;
        break;
    }
    default:
        /* past the end of the table: out of domain */
        break;
    }
}

/* aiAttackDispatch_80ECA34(r2 = sound parameter, r5 = battle object, r7 = AI attack vars).
 * The handler's results are left in r1, r3, r4 and r6. */
Next aiAttackDispatch_80ECA34(void) {
    u32 actor = R5;
    dispatch_hit_element(&R1, &R3, &R4, &R6, R2, G(BattleObject, R5), G(AIAttackVars, R7), R8, R9);
    R5 = actor;
    RETURN_TO_CALLER();
}

/* ── aiAttack_runBusterShot_80ECA50 ── */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
void clear_attack_var(BattleObject *actor, u32 spawn_y, u32 spawn_z);
CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
FrontDirection front_direction_of(BattleObject *obj);
ChildSpawnLeftovers spawn_and_copy_panel(u32 panel_x, u32 panel_y, u32 spawn_y, u32 spawn_z, u32 spawn_params,
                                         u32 damage, BattleObject *source);

/* aiAttack_runBusterShot_80ECA50: AI buster-shot attack sequence.
 * State machine: on first call it starts the fire animation and seeds a frame timer;
 * on the next call (timer == 1) it plays the impact sound and spawns the damage
 * projectile; every call advances the small timer and caps the parent state word. */

enum {
    BUSTER_SHOT_ANIMATION_aiAttack_runBusterShot_80ECA50 = 0xE, /* animation the attacker plays while firing */
    BUSTER_SHOT_LAST_TICK = 4                                   /* the attack is over once the timer passes this */
};

/* The out-parameters are written only on the firing tick. The parameters, the damage and the
 * unused spawn argument must be stored before the spawn, which takes the damage from there. */
void buster_shot_attack(u32 *spawn_result, u32 *spawn_unused, u32 *shot_params, u32 *shot_damage, u32 sound_param,
                        BattleObject *actor, AIAttackVars *vars, u32 spawn_y, u32 spawn_z) {
    if (vars->StepInitialized == 0) {
        /* First entry: begin the fire animation and seed the timer at 0. */
        set_object_animation_object_setAnimation(actor, BUSTER_SHOT_ANIMATION_aiAttack_runBusterShot_80ECA50);
        clear_attack_var(actor, spawn_y, spawn_z);
        CounterResult counter_result = reset_counter_time(actor, spawn_z);
        *spawn_unused = counter_result.collision_address;
        *spawn_result = counter_result.actor_type_or_mask;

        vars->StepInitialized = AI_STEP_INITIALIZED;
        vars->StepTimer = 0;
    } else if (vars->StepTimer == 1) {
        /* Frame 1 of the timer: play the buster sound and fire the projectile. */
        play_sound_effect(SOUND_BUSTER_6A, sound_param);

        u32 front = front_direction_of(actor).facing_multiplier;

        /* full word starting at AttackBoost2 */
        *shot_params = *(u32 *)&vars->AttackBoost2;
        u32 boost = vars->AttackBoost;
        /* full word starting at Damage (includes ExtraDamage) */
        *shot_damage = *(u32 *)&vars->Damage + boost;
        u32 init_flag = vars->HitElementFlags;
        u32 panel_x = actor->PanelX;
        u32 panel_y = actor->PanelY;

        /* Spawn one panel ahead of the attacker. */
        ChildSpawnLeftovers left =
            spawn_and_copy_panel(front + panel_x, panel_y, init_flag, 0, *shot_params, *shot_damage, actor);
        *spawn_result = left.alliance_or_panel_x;
        *spawn_unused = left.z_or_pool_end;
    }

    /* Advance the per-attack frame timer; once past the last tick, signal completion. */
    s32 ticks = vars->StepTimer + 1;
    vars->StepTimer = ticks;
    if (ticks > BUSTER_SHOT_LAST_TICK) {
        *(u16 *)&vars->AttackStep = AI_ATTACK_STEP_START; /* halfword write: also clears StepInitialized */
    }
}

Next aiAttack_runBusterShot_80ECA50(void) {
    u32 actor = R5;
    buster_shot_attack(&R1, &R3, &R4, &R6, R2, G(BattleObject, R5), G(AIAttackVars, R7), R8, R9);
    R5 = actor;
    RETURN_TO_CALLER();
}

/* ── aiAttack_waitTimerThenExit_80ECAA4 ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* keep_mask value of a result that leaves the caller's values as they were */
#define KEEP_ALL_BITS 0xFFFFFFFF

/* Per-frame step of an AI attack. Once the step-initialized flag is set up, count the
 * step timer down. When it runs out, detach the attack from the object and
 * leave the attack state, returning what the exit produced. While still
 * waiting, the incoming value is handed back and everything else is kept. */
ExitAttackResult tick_attack_step_aiAttack_waitTimerThenExit_80ECAA4(BattleObject *object, AIAttackVars *attack_vars,
                                                                     u32 incoming_value) {
    /* First frame of the attack: start the timer and set the element phase. */
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_INTRO_WAIT;
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Count the timer down; it expires on the frame it was already 0. */
    u16 timer = attack_vars->StepTimer;
    attack_vars->StepTimer = timer - 1;
    if (timer != 0) {
        return (ExitAttackResult){incoming_value, 0, KEEP_ALL_BITS, 0, 0};
    }

    /* Timer expired: clear the object's links to this attack and exit the attack state. */
    object->RelatedObject1Ptr = NULL;
    AIData *ai_data = object->AIDataPtr;
    ai_data->TempAttackObjectPtr = NULL;
    return exit_attack_state_object_exitAttackState(object);
}

/* aiAttack_waitTimerThenExit_80ECAA4(r5 = object, r7 = attack vars) */
Next aiAttack_waitTimerThenExit_80ECAA4(void) {
    ExitAttackResult result =
        tick_attack_step_aiAttack_waitTimerThenExit_80ECAA4(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    R1 = result.ai_or_collision_data;
    R3 = (R3 & result.keep_mask) | result.ai_data;
    RETURN_TO_CALLER();
}

/* ── ai_attackElementDispatch ── */
AttackDelayResult step_delayed_element_attack_ai_attackDelayedElementUpdate(BattleObject *object,
                                                                            AIAttackVars *attackVars,
                                                                            u32 *collisionAddress, u32 *spawnWord);
SpawnOnPanelResult run_front_panel_strike_frame(BattleObject *object, AIAttackVars *attack, u32 left_panel_x,
                                                u32 left_element);
ExitAttackResult release_wait_step(BattleObject *object, AIAttackVars *attackVars, u32 handed_on);

/* Byte offsets into the element handler table */
enum { ELEMENT_STEP_DELAYED_UPDATE = 0, ELEMENT_STEP_FRONT_PANEL_STRIKE = 4, ELEMENT_STEP_RELEASE_WAIT = 8 };

/* Dispatch the current attack step according to its attack step.
 * AttackStep is already a byte offset into the handler table
 * (delayed element update, front panel strike, release wait).
 * The chosen handler's code address is published before it runs. The first two
 * handlers keep the AI state and attack vars values; the release wait may change them.
 * keep_mask is set by the last of these calls: step_delayed_element_attack_ai_attackDelayedElementUpdate, step_spawn_front_panel_strike, attack_release_wait; it stays as it is when there is none. */
static void dispatch_attack_element(BattleObject *object, BattleObject *object_address, AIAttackVars *attack_vars,
                                    AIAttackVars **attack_vars_value, u32 *ai_state_value, u32 *handler_address,
                                    u32 *keep_mask) {
    u32 element = attack_vars->AttackStep;
    u32 kept_ai_state = *ai_state_value;
    AIAttackVars *kept_attack_vars = *attack_vars_value;

    /* Element handler address table in ROM, no bn6f member covers it */
    *handler_address = off_80ECADC[element / sizeof(*off_80ECADC)];

    switch (element) {
    case ELEMENT_STEP_DELAYED_UPDATE:
        step_delayed_element_attack_ai_attackDelayedElementUpdate(object, attack_vars, handler_address, keep_mask);
        *ai_state_value = kept_ai_state;
        *attack_vars_value = kept_attack_vars;
        break;
    case ELEMENT_STEP_FRONT_PANEL_STRIKE:
        *keep_mask = run_front_panel_strike_frame(object_address, kept_attack_vars, 0, *keep_mask).element_or_side;
        *ai_state_value = kept_ai_state;
        *attack_vars_value = kept_attack_vars;
        break;
    case ELEMENT_STEP_RELEASE_WAIT:
        ExitAttackResult attack_result = release_wait_step(object, attack_vars, 0);
        *keep_mask = ((*keep_mask) & attack_result.keep_mask) | attack_result.ai_data;
        break;
    default:
        /* past the end of the handler table: out of domain */
        break;
    }
}

/* ai_attackElementDispatch(r5 = battle object, r7 = AI attack vars); results are the handler's */
Next ai_attackElementDispatch(void) {
    u32 entry_ai_data = R4;
    AIAttackVars *attack_vars_value = G(AIAttackVars, R7);
    dispatch_attack_element(G(BattleObject, R5), G(BattleObject, R5), attack_vars_value, &attack_vars_value, &R6, &R1,
                            &R3);
    R7 = (u32)(uintptr_t)attack_vars_value;
    R4 = entry_ai_data;
    RETURN_TO_CALLER();
}

/* ── ai_attackDelayedElementUpdate ── */
enum {
    ELEMENT_ATTACK_ANIMATION = 0xA, /* animation played when the delayed element attack starts */
    TEMP_ATTACK_PARAMS_ai_attackDelayedElementUpdate = 0x14 /* parameter word of the spawned temp attack object */
};

SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

/* Result of one update: the value the original leaves, and the left operand of the
 * compare that sets the flags (see the adapter). */

/* Delayed-element step of an attack AI.
 * While the step-initialized flag is unset, start the attack: play its animation, reset the
 * counter time, arm the step timer, spawn the temp attack object and flag the object.
 * Otherwise count the timer down, and when it runs out move to the next attack step.
 * collisionAddress receives the flagged collision data, and spawnWord carries the word
 * passed through the counter reset into the spawn; both keep their values on a countdown tick. */
AttackDelayResult step_delayed_element_attack_ai_attackDelayedElementUpdate(BattleObject *object,
                                                                            AIAttackVars *attackVars,
                                                                            u32 *collisionAddress, u32 *spawnWord) {
    if (attackVars->StepInitialized == 0) {
        set_object_animation_object_setAnimation(object, ELEMENT_ATTACK_ANIMATION);
        CounterResult counter = reset_counter_time(object, *spawnWord);
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_PERIODIC_RESET;

        /* The spawned object's pointer is stored in the AI data. */
        *spawnWord = counter.collision_address;
        spawn_linked_temp_attack(counter.actor_type_or_mask, (uintptr_t)counter.ai_data, counter.collision_address,
                                 TEMP_ATTACK_PARAMS_ai_attackDelayedElementUpdate, object,
                                 (u32 *)&object->AIDataPtr->TempAttackObjectPtr, AI_ATTACK_STEP_TIMER_PERIODIC_RESET,
                                 spawnWord);

        SetFlagResult flagged = object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);
        *collisionAddress = (uintptr_t)flagged.collisionData;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;

        return (AttackDelayResult){AI_STEP_INITIALIZED, 0};
    }

    /* Count the timer down. */
    u32 timer = attackVars->StepTimer;
    u32 countdown = timer - 1;
    attackVars->StepTimer = countdown;

    if ((s32)countdown > 0) {
        return (AttackDelayResult){countdown, timer};
    }

    attackVars->StepAndInitFlag = AI_ATTACK_STEP_START;
    return (AttackDelayResult){AI_ATTACK_STEP_START, timer};
}

/* Entry used by the element dispatch. The counter reset can hand its incoming word on to the
 * spawn; here that word is the battle state's address. */
AttackDelayResult attack_delayed_element_update(BattleObject *object, AIAttackVars *attackVars) {
    return step_delayed_element_attack_ai_attackDelayedElementUpdate(object, attackVars, &(u32){0},
                                                                     &(u32){(uintptr_t)&eBattleState});
}

/* ai_attackDelayedElementUpdate: r5 = object, r7 = attack vars.
 * r1 and r3 are left as the start of the attack sets them, else unchanged. r4, r6 and r7
 * keep their entry values. */
Next ai_attackDelayedElementUpdate(void) {
    u32 entryR4 = R4, entryR6 = R6, entryR7 = R7;
    u32 collisionAddress = R1, spawnWord = R3;
    AttackDelayResult res = step_delayed_element_attack_ai_attackDelayedElementUpdate(
        G(BattleObject, R5), G(AIAttackVars, R7), &collisionAddress, &spawnWord);
    R0 = res.r0, R1 = collisionAddress, R3 = spawnWord, R4 = entryR4, R6 = entryR6, R7 = entryR7;
    /* The original's compare of the timer against 1 sets C and V. Its N/Z then come
     * from r0 (the countdown or 4). */
    SET_FLAGS_CMP(res.flagsLhs, 1);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── aiAttack_stepSpawnFrontPanelStrike_80ECB28 ── */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
u32 battle_set_object_anim(BattleObject *object, u32 anim);
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
FrontDirection front_direction_of(BattleObject *obj);
SpawnOnPanelResult spawn_object3C_on_panel(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                           BattleObject *parent, u32 damage);

enum {
    OWNER_STRIKE_ANIM = 9,
    ATTACK_OBJECT_STRIKE_ANIM = 1,
    STRIKE_SPAWN_TICK = 5,
    STRIKE_END_TICK = 0x12,
    STRIKE_END_VALUE = 8, /* written over AttackStep and the phase when the timer runs out */
    STRIKE_SHAKE_STRENGTH = 1,
    STRIKE_SHAKE_DURATION = 0x14
};

#define STRIKE_SPAWN_HEIGHT (0x18 << 16)

/* One frame of the attack. The first frame starts the animations. Later frames
 * advance the step timer, shake the screen and spawn the hit on the panel in
 * front at STRIKE_SPAWN_TICK, and end the attack at STRIKE_END_TICK.
 * Returns the spawn's result on the spawn frame. On other frames it carries the
 * values the step leaves behind, starting from the ones passed in. */
SpawnOnPanelResult run_front_panel_strike_frame(BattleObject *object, AIAttackVars *attack, u32 left_panel_x,
                                                u32 left_element) {
    SpawnOnPanelResult result = {.panel_x = left_panel_x, .element_or_side = left_element};

    if (attack->StepInitialized == 0) {
        set_object_animation_object_setAnimation(object, OWNER_STRIKE_ANIM);
        attack->StepTimer = 0;

        BattleObject *attack_object = object->AIDataPtr->TempAttackObjectPtr;
        result.panel_x = battle_set_object_anim(attack_object, ATTACK_OBJECT_STRIKE_ANIM);

        attack->StepInitialized = AI_STEP_INITIALIZED;
        return result;
    }

    if (attack->StepTimer == STRIKE_SPAWN_TICK) {
        camera_initShakeEffect(STRIKE_SHAKE_STRENGTH, STRIKE_SHAKE_DURATION);

        u32 facing = front_direction_of(object).facing_multiplier;
        u32 front_x = facing + object->PanelX;
        u32 panel_y = object->PanelY;
        /* both are read as whole words, past the width of the named member */
        u32 boost = *(u32 *)&attack->AttackBoost2;
        u32 damage = *(u32 *)&attack->Damage;
        damage += attack->AttackBoost;

        result = spawn_object3C_on_panel(front_x, panel_y, 0, STRIKE_SPAWN_HEIGHT, boost, object, damage);
    }

    if (++attack->StepTimer == STRIKE_END_TICK) {
        *(u16 *)&attack->AttackStep = STRIKE_END_VALUE; /* halfword: also resets the phase */
    }

    return result;
}

void step_spawn_front_panel_strike(BattleObject *obj, AIAttackVars *vars) {
    run_front_panel_strike_frame(obj, vars, 0, 0);
}

/* aiAttack_stepSpawnFrontPanelStrike_80ECB28(r5 = battle object, r7 = attack vars) */
Next aiAttack_stepSpawnFrontPanelStrike_80ECB28(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    SpawnOnPanelResult result = run_front_panel_strike_frame(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    R1 = result.panel_x;
    R3 = result.element_or_side;
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackReleaseWait ── */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

#define WORD_ALL_ONES_ai_attackReleaseWait 0xFFFFFFFF /* a word with every bit set */

enum {
    RELEASE_ANIMATION = 7,
    RELEASE_WAIT_FRAMES = 3,
};

/* After an attack is released: on the first frame, drop the attack object and
 * play the release animation. Then count down and leave the attack state once
 * the timer runs out.
 * The result is that of leaving the attack state; while still waiting it hands
 * on the passed-in value (or what starting the animation produced) and keeps
 * the caller's other values. */
ExitAttackResult release_wait_step(BattleObject *object, AIAttackVars *attackVars, u32 handed_on) {
    if (attackVars->StepInitialized == 0) {
        object->RelatedObject1Ptr = NULL;
        object->AIDataPtr->TempAttackObjectPtr = NULL;
        handed_on = set_object_animation_object_setAnimation(object, RELEASE_ANIMATION).nameId;
        attackVars->StepTimer = RELEASE_WAIT_FRAMES;
        /* the element byte doubles as the "wait already started" marker */
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    s32 timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;

    if (timer >= 0) {
        /* still waiting: no carry, keep everything, add no AI data */
        ExitAttackResult waiting = {handed_on, 0, WORD_ALL_ONES_ai_attackReleaseWait, 0, 0};
        return waiting;
    }

    /* time is up */
    return exit_attack_state_object_exitAttackState(object);
}

void attack_release_wait(BattleObject *object, AIAttackVars *attackVars) { /* not used by this step */
    release_wait_step(object, attackVars, 0);
}

Next ai_attackReleaseWait(void) {
    ExitAttackResult result = release_wait_step(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    R1 = result.ai_or_collision_data;
    R3 = (R3 & result.keep_mask) | result.ai_data;
    RETURN_TO_CALLER();
}

/* ── bubbleShotAttack_80ECBB0 ── */
/* bubbleShotAttack_80ECBB0: the "bubble shot" AI attack step.
 *
 * It picks a follow-up from the AttackStep byte in the AI attack vars, which
 * is used as a byte offset into the handler table off_80ECBC4:
 *   0 -> ai_attackFrontStrikeStep   (struck an enemy: step in and strike)
 *   4 -> ai_attackHoldTimeoutUpdate (attack timed out while holding the shot)
 */

void front_strike_step(BattleObject *attacker, AIAttackVars *attack, u32 *last_value, u32 *last_address);
AttackHoldTimeoutResult update_attack_hold_timeout(u32 handler_or_ai_data, u32 ai_data, BattleObject *battleObject,
                                                   AIAttackVars *attackVars);

/* Byte offsets of the follow-ups in the handler table. */
enum { FOLLOW_UP_FRONT_STRIKE = 0, FOLLOW_UP_HOLD_TIMEOUT = 4 };

/* Run the follow-up for the element that was hit. The handler's table address
 * is the value it carries in; the result holds what it hands back and the
 * attacking object (unchanged unless the strike step replaces it).
 * ai_data is set from the last attackHoldTimeoutUpdate call; it stays as it is when there is none. */
static FrontStrikeResult dispatch_attack_step_handler(BattleObject *attacker, u32 attacker_value,
                                                      AIAttackVars *attack_vars, u32 *ai_data) {
    u32 element = attack_vars->AttackStep;
    u32 handler = off_80ECBC4[element / sizeof(*off_80ECBC4)];
    FrontStrikeResult result;

    result.carried_value = handler;
    result.battle_obj = attacker_value;

    switch (element) {
    case FOLLOW_UP_FRONT_STRIKE:
        front_strike_step(attacker, attack_vars, &result.carried_value, ai_data);
        break;
    case FOLLOW_UP_HOLD_TIMEOUT:
        AttackHoldTimeoutResult timeout_result = update_attack_hold_timeout(handler, *ai_data, attacker, attack_vars);
        *ai_data = timeout_result.ai_data;
        result.carried_value = timeout_result.handler_or_ai_data;
        break;
    default: /* past the end of the table: out of domain */
        break;
    }
    return result;
}

Next bubbleShotAttack_80ECBB0(void) {
    FrontStrikeResult result = dispatch_attack_step_handler(G(BattleObject, R5), R5, G(AIAttackVars, R7), &R3);
    R1 = result.carried_value;
    R5 = result.battle_obj;
    RETURN_TO_CALLER();
}

/* ── ai_attackFrontStrikeStep ── */
SpawnT3Result spawn_t3_then_init(u32 owner_obj, u32 spawn_a, u32 spawn_b, u32 arg3, u32 arg4, BattleObject *init_arg,
                                 u32 damage);
u32 ai_index_to_slot(BattleObject *battle_object);

enum { FRONT_STRIKE_SOUND = 0xAF, FRONT_STRIKE_ANIMATION = 0xB };

/* First frame: start the animation and attach the temporary attack object. */
static void start_front_strike(BattleObject *attacker, AIAttackVars *attack, u32 *last_value, u32 *last_address) {
    set_object_animation_object_setAnimation(attacker, FRONT_STRIKE_ANIMATION);
    CounterResult counter = reset_counter_time(attacker, *last_address);
    u32 kind = dword_80ECC54[attack->AttackVariant];
    *last_address = counter.collision_address;
    spawn_linked_temp_attack(A_dword_80ECC54, (uintptr_t)counter.ai_data, counter.collision_address,
                             (ai_index_to_slot(attacker) << 8) + kind, attacker,
                             (u32 *)&attacker->AIDataPtr->TempAttackObjectPtr, kind, last_address);
    *last_value = (uintptr_t)object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, attacker).collisionData;
    attack->StepInitialized = AI_STEP_INITIALIZED;
    attack->StepTimer = 0;
}

/* Front strike: after one frame of preparation, launch a projectile at the panel in front and start the next attack
 * step. LAST_VALUE and LAST_ADDRESS get what the spawns leave. */
void front_strike_step(BattleObject *attacker, AIAttackVars *attack, u32 *last_value, u32 *last_address) {
    if (attack->StepInitialized == 0) {
        start_front_strike(attacker, attack, last_value, last_address);
    }
    u32 frames = attack->StepTimer + 1;
    attack->StepTimer = frames;
    if (frames <= 1) {
        return;
    }
    attacker->AIDataPtr->TempAttackObjectPtr->CurAnim++;
    play_sound_effect(FRONT_STRIKE_SOUND, 0);
    SpawnT3Result projectile = spawn_t3_then_init(
        front_direction_of(attacker).facing_multiplier + attacker->PanelX, attacker->PanelY, attack->HitElementFlags,
        dword_80ECC5C[attack->AttackVariant] << 16, attack->BoostTimerAndStepIndexes, attacker,
        attack->DamageAndExtraDamage + attack->AttackBoost);
    *last_value = projectile.out_first;
    *last_address = projectile.out_third;
    attack->StepAndInitFlag = AI_ATTACK_STEP_START;
}

/* ai_attackFrontStrikeStep(r5 = battle object, r7 = attack vars) -> r1, r3 */
Next ai_attackFrontStrikeStep(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    front_strike_step(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3);
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_attackHoldTimeoutUpdate ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Per-frame timeout for the AI's held-attack state: count the hold down and,
 * once it runs out, drop the temporary attack object and leave the attack. */
AttackHoldTimeoutResult update_attack_hold_timeout(u32 handler_or_ai_data, u32 ai_data, BattleObject *battleObject,
                                                   AIAttackVars *attackVars) {
    /* First tick of the attack: no element assigned yet, so start the hold
     * and give the attack its default element. */
    if (attackVars->StepInitialized == 0) {
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_TIMEOUT;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* While frames remain, nothing else happens. */
    if (attackVars->StepTimer-- != 0) {
        return (AttackHoldTimeoutResult){handler_or_ai_data, ai_data};
    }

    /* Hold expired. */
    battleObject->RelatedObject1Ptr = NULL;
    AIData *aiData = battleObject->AIDataPtr;
    aiData->TempAttackObjectPtr = NULL;

    ExitAttackResult exit = exit_attack_state_object_exitAttackState(battleObject);
    return (AttackHoldTimeoutResult){exit.ai_or_collision_data, (ai_data & exit.keep_mask) | exit.ai_data};
}

/* Entry point for other attacks, which only need the handler or AI data address. */
u32 attackHoldTimeoutUpdate(u32 handler_or_ai_data, BattleObject *battleObject, u32 hold_arg,
                            AIAttackVars *attackVars) {
    return update_attack_hold_timeout(handler_or_ai_data, 0, battleObject, attackVars).handler_or_ai_data;
}

Next ai_attackHoldTimeoutUpdate(void) {
    AttackHoldTimeoutResult result = update_attack_hold_timeout(R1, R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = result.handler_or_ai_data;
    R3 = result.ai_data;
    RETURN_TO_CALLER();
}

/* ── battle_getAIHandlerSlot_80ECC86 ── */
/* Map a battle object's AI index to its AI behavior slot.
 * Reads the object's AI data pointer, takes the AI index from it, and looks the
 * index up in a small table (0 = no special AI, 2 = custom AI handler).
 * Returns the table byte in r0; lr is the return address and r5 the object. */

/* AI index -> handler slot table at 0x080ECC94 */
#define AI_SLOT_TABLE off_80ECC94

u32 ai_index_to_slot(BattleObject *battle_object) {
    AIData *ai_data = battle_object->AIDataPtr;
    u32 ai_index = ai_data->AIIndex;
    return AI_SLOT_TABLE[ai_index];
}

Next battle_getAIHandlerSlot_80ECC86(void) {
    R0 = ai_index_to_slot(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchElementHandler ── */
AttackStepRegs_ai_attackPeriodicSpawnStep attack_periodic_spawn_step(AIAttackVars *attack_vars, BattleObject *object,
                                                                     u32 r1, u32 r3);
ExitAttackResult aiAttack_tickTimerAndExitWhenDone(BattleObject *object, AIAttackVars *attack);

/* Byte offsets into the element handler table, as held in AttackStep. */
enum { STEP_PERIODIC_SPAWN = 0, STEP_TICK_AND_EXIT = 4 };

/* Merge mask that leaves a step value as it is. */
#define KEEP_ALL_BITS_aiAttack_dispatchElementHandler 0xFFFFFFFF

/* What a dispatched step leaves for the caller: the step's own values, and the
 * exit timer's result that is merged into them. */
typedef struct {
    AttackStepRegs_ai_attackPeriodicSpawnStep step;
    ExitAttackResult tick;
} ElementStepOutcome;

/* Run this frame's step of the attack, chosen by the attack's attack step:
 * either the periodic spawn step or the timer that exits when done.
 * AttackStep is used directly as a byte offset into the handler table.
 * The step values are, in order: the handler's address, the carried value and
 * the object's address, unless the periodic spawn step replaces them.
 * The timer result starts as one that changes nothing when merged. */
static ElementStepOutcome dispatch_element_handler(AIAttackVars *attackVars, BattleObject *object, u32 objectAddr,
                                                   u32 carriedValue) {
    u32 tableOffset = attackVars->AttackStep;
    /* The table of handler code addresses has no typed declaration */
    u32 handler = off_80ECCC4[tableOffset / sizeof(*off_80ECCC4)];
    ElementStepOutcome outcome = {.step = {handler, carriedValue, objectAddr},
                                  .tick = {.goes_on = KEEP_ALL_BITS_aiAttack_dispatchElementHandler,
                                           .keep_mask = KEEP_ALL_BITS_aiAttack_dispatchElementHandler}};

    switch (tableOffset) {
    case STEP_PERIODIC_SPAWN:
        outcome.step = attack_periodic_spawn_step(attackVars, object, handler, carriedValue);
        break;
    case STEP_TICK_AND_EXIT:
        outcome.tick = aiAttack_tickTimerAndExitWhenDone(object, attackVars);
        break;
    default: /* past the end of the table: out of domain */
        break;
    }
    return outcome;
}

/* aiAttack_dispatchElementHandler(r7 = AI attack vars); the output registers are
 * whatever the chosen handler leaves in them. */
Next aiAttack_dispatchElementHandler(void) {
    ElementStepOutcome out = dispatch_element_handler(G(AIAttackVars, R7), G(BattleObject, R5), R5, R3);
    R1 = (out.step.r1 & out.tick.goes_on) | out.tick.ai_or_collision_data;
    R3 = (out.step.r3 & out.tick.keep_mask) | out.tick.ai_data;
    R5 = out.step.r5;
    RETURN_TO_CALLER();
}

/* ── ai_attackPeriodicSpawnStep ── */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
DefaultCounterResult set_object_default_counter_time(BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
FrontDirection front_direction_of(BattleObject *obj);
SpawnChildResult_sub_80C9BA4 spawn_child_object_sub_80C9BA4(u32 panelX, u32 panelY, u32 element, u32 spawnArg,
                                                            u32 spawnArg4, BattleObject *parent, u32 damage);

enum {
    PERIODIC_ATTACK_ANIMATION = 0xC,
    PERIODIC_SPAWN_PARAMS = 0xA << 16 /* parameter word given to the spawned attack effect */
};

/* ai_attackPeriodicSpawnStep (0x080ECCCC): one step of an attack's periodic spawn timer.
 * On first use, sets the attack animation, counter and flag, and marks the element as active.
 * When the step timer reaches its trigger value, spawns a child attack effect in front of the object.
 * Then counts the timer down; at zero it restarts the timer and sets AttackStep to 4.
 * The two carried values come back unchanged unless a call on the way replaces them;
 * the object's address is returned with them. */

AttackStepRegs_ai_attackPeriodicSpawnStep attack_periodic_spawn_step(AIAttackVars *attack_vars, BattleObject *object,
                                                                     u32 collision_or_alliance,
                                                                     u32 collision_or_element) {
    u32 object_address = (uintptr_t)object;

    /* First call: start the attack animation, counter and flag, then mark the element as active. */
    if (attack_vars->StepInitialized == 0) {
        set_object_animation_object_setAnimation(object, PERIODIC_ATTACK_ANIMATION);
        DefaultCounterResult counter = set_object_default_counter_time(object);
        if (counter.collision_address != 0) { /* 0: the counter was not set */
            collision_or_element = counter.collision_address;
        }
        collision_or_alliance = (uintptr_t)object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object).collisionData;
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_PERIODIC_RESET;
    }

    /* At the trigger step, spawn the child attack effect one panel in front of the object. */
    if (attack_vars->StepTimer == AI_ATTACK_STEP_TIMER_PERIODIC_TRIGGER) {
        u32 front_direction = front_direction_of(object).facing_multiplier;
        u32 panel_x = front_direction + object->PanelX;
        u32 panel_y = object->PanelY;
        u32 element = attack_vars->HitElementFlags;
        u32 attack_boost_word = attack_vars->BoostTimerAndStepIndexes;
        u32 damage = attack_vars->DamageAndExtraDamage + attack_vars->AttackBoost;
        SpawnChildResult_sub_80C9BA4 spawned = spawn_child_object_sub_80C9BA4(
            panel_x, panel_y, element, PERIODIC_SPAWN_PARAMS, attack_boost_word, object, damage);
        collision_or_alliance = spawned.allianceOrPanelX;
        collision_or_element = spawned.element;
    }

    /* Count the step timer down. When it is no longer positive, restart it and set AttackStep to 4. */
    {
        s32 next_timer = attack_vars->StepTimer - 1;
        attack_vars->StepTimer = next_timer;
        if (next_timer <= 0) {
            attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_PERIODIC_RESET;
            attack_vars->StepAndInitFlag = AI_ATTACK_STEP_START;
        }
    }

    return (AttackStepRegs_ai_attackPeriodicSpawnStep){collision_or_alliance, collision_or_element, object_address};
}

/* ai_attackPeriodicSpawnStep(r5 = object, r7 = attack vars) -> r1 r3 r5 */
Next ai_attackPeriodicSpawnStep(void) {
    AttackStepRegs_ai_attackPeriodicSpawnStep out =
        attack_periodic_spawn_step(G(AIAttackVars, R7), G(BattleObject, R5), R1, R3);
    R1 = out.r1;
    R3 = out.r3;
    R5 = out.r5;
    RETURN_TO_CALLER();
}

/* ── battle_hitElementDispatch ── */
u32 spawn_attacks_and_wait(BattleObject *battleObj, AIAttackVars *attackVars, u32 soundParam, u32 *temp_attack_y,
                           u32 *temp_attack_z);
ElementTimerTickResult tick_element_timer(BattleObject *object, AIAttackVars *attack_vars, u32 ai_or_collision_data,
                                          u32 ai_data_address);

/* AttackStep is a byte offset into the two-entry handler table. */
enum { ATTACK_STEP_SPAWN_ATTACK = 0, ATTACK_STEP_TIMER_THEN_EXIT = 4 };

/* Table entry of the timer handler: its code address with the Thumb bit set. */
enum { TIMER_HANDLER_ENTRY = 0x080ECDD7 };

/* Dispatch to the handler for the attack's attack step.
 * The spawn step stores its result in handler_value; the timer step leaves it alone.
 * ai_data is set from the last tick_element_timer call; it stays as it is when there is none. */
static void dispatch_attack_step_battle_hitElementDispatch(BattleObject *object, AIAttackVars *attack_vars,
                                                           u32 spawn_param, u32 timer_param, u32 *handler_value,
                                                           u32 *ai_data) {
    switch (attack_vars->AttackStep) {
    case ATTACK_STEP_SPAWN_ATTACK:
        u32 temp_attack_y = 0;
        *handler_value = spawn_attacks_and_wait(object, attack_vars, spawn_param, &temp_attack_y, ai_data);
        break;
    case ATTACK_STEP_TIMER_THEN_EXIT:
        ElementTimerTickResult tick_result = tick_element_timer(object, attack_vars, *handler_value, *ai_data);
        *ai_data = tick_result.ai_data;
        *handler_value = tick_result.ai_or_collision_data;
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }
}

/* battle_hitElementDispatch(r5 = battle object, r7 = AI attack vars); r2 and r6 pass through to the
 * handlers. r1 starts as the timer handler's address, which stays visible if that handler leaves it. */
Next battle_hitElementDispatch(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    R1 = TIMER_HANDLER_ENTRY;
    dispatch_attack_step_battle_hitElementDispatch(G(BattleObject, R5), G(AIAttackVars, R7), R2, R6, &R1, &R3);
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_aiSpawnAttackObjectsAndWaitStep_80ECD44 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80ECD44(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_sub_80ECD44(u32 flagBits, BattleObject *object) {
    return object_set_flag1(flagBits, object).flags;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80ECD44(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

SpawnType4Result spawn_type4_with_extra_vars(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                             BattleObject *relatedObject, u32 damageCounterDisabler, u32 extraVars);
CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);

enum {
    TEMP_ATTACK_ID_NORMAL = 0x16,    /* temporary attack object for attack variant 0 */
    TEMP_ATTACK_ID_VARIANT = 0x1E,   /* temporary attack object for the other variants */
    TEMP_ATTACK_PARAM_FLAG = 1 << 8, /* added to the id in the spawn parameters */
    CHARGE_CYCLE_MASK_battle_aiSpawnAttackObjectsAndWaitStep_80ECD44 = 0xF, /* the charge cycle counts 16 ticks */
    CHARGE_SOUND_CYCLE_battle_aiSpawnAttackObjectsAndWaitStep_80ECD44 = 1,  /* cycle count on which the sound plays */
    CHARGE_SOUND_battle_aiSpawnAttackObjectsAndWaitStep_80ECD44 = 0x12B     /* sound effect of the charge cycle */
};

/* One tick of the AI attack step: launch the attack on the first tick, then hold it.
 * The temporary attack object's Y and Z are whatever the counter time reset leaves in
 * *temp_attack_y and *temp_attack_z; both are used only on the launch tick.
 * Returns the step limit (AttackBoost2). */
u32 spawn_attacks_and_wait(BattleObject *battleObj, AIAttackVars *attackVars, u32 soundParam, u32 *temp_attack_y,
                           u32 *temp_attack_z) {
    /* First tick of the attack: spawn its objects and arm it */
    if (attackVars->StepInitialized == 0) {
        /* Damage grows by the boost each time the attack starts */
        u32 damage = attackVars->DamageAndExtraDamage + attackVars->AttackBoost;
        attackVars->DamageAndExtraDamage = damage;

        u32 frontDir = call_object_getFrontDirection_sub_80ECD44(battleObj);
        u32 panelX = battleObj->PanelX;
        u32 panelY = battleObj->PanelY;
        u32 element = attackVars->HitElementFlags;
        u32 boostParams = attackVars->BoostTimerAndStepIndexes;

        /* Spawn the attack's object on the panel in front */
        SpawnType4Result spawned =
            spawn_type4_with_extra_vars(panelX + frontDir, panelY, element, 0, boostParams, battleObj, damage, 0);
        battleObj = spawned.savedR5;
        battleObj->CurAnim = CUR_ANIM_DELAY;

        /* The reset may overwrite the values the first spawn handed back */

        CounterResult counter = reset_counter_time(battleObj, spawned.element);
        *temp_attack_y = (uintptr_t)counter.ai_data;
        *temp_attack_z = counter.collision_address;

        /* The attack variant picks which temporary attack object to spawn */
        u32 variant = attackVars->AttackVariant;
        u32 tempAttackId = TEMP_ATTACK_ID_NORMAL;
        if (variant != 0) {
            tempAttackId = TEMP_ATTACK_ID_VARIANT;
        }

        spawn_linked_temp_attack(variant, *temp_attack_y, *temp_attack_z, TEMP_ATTACK_PARAM_FLAG + tempAttackId,
                                 battleObj, (u32 *)&battleObj->AIDataPtr->TempAttackObjectPtr, tempAttackId,
                                 temp_attack_z);

        soundParam = call_object_setFlag1_sub_80ECD44(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, battleObj);

        attackVars->StepTimer = 0;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Every tick: advance the charge cycle and play its sound */
    u32 chargeCycles =
        (attackVars->ChargeCycles + 1) & CHARGE_CYCLE_MASK_battle_aiSpawnAttackObjectsAndWaitStep_80ECD44;
    attackVars->ChargeCycles = chargeCycles;
    if (chargeCycles == CHARGE_SOUND_CYCLE_battle_aiSpawnAttackObjectsAndWaitStep_80ECD44) {
        call_PlaySoundEffect_sub_80ECD44(CHARGE_SOUND_battle_aiSpawnAttackObjectsAndWaitStep_80ECD44, soundParam);
    }

    /* Advance the step timer; once it reaches the boost count, mark the hit element.
     * The compare uses the sum before it is cut to the timer's width. */
    u32 stepTimer = attackVars->StepTimer + 1;
    attackVars->StepTimer = stepTimer;
    u32 stepLimit = attackVars->AttackBoost2;
    if (stepTimer >= stepLimit) {
        attackVars->StepAndInitFlag = AI_ATTACK_STEP_START;
    }

    return stepLimit;
}

/* One attack-sequence tick for a battle object, for callers that need only the step limit.
 * Here the temporary attack object's Y and Z stay as the first spawn handed them back. */
u32 ai_attack_tick_sub_80ECD44(BattleObject *battleObj, AIAttackVars *attackVars, u32 soundParam) {
    u32 temp_attack_y = 0;
    u32 temp_attack_z = 0;
    return spawn_attacks_and_wait(battleObj, attackVars, soundParam, &temp_attack_y, &temp_attack_z);
}

Next battle_aiSpawnAttackObjectsAndWaitStep_80ECD44(void) {
    /* The callees reuse r4, r6 and r7; the original pushes and pops them, so restore them */
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    R1 = spawn_attacks_and_wait(G(BattleObject, R5), G(AIAttackVars, savedR7), R2, &R2, &R3);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_elementTimerTickThenExit_80ECDD6 ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    ELEMENT_TIMER_FRAMES = 5,
};

/* What the timer tick hands back: both values stay as passed in unless the attack was exited. */

/* Tick the attack's step timer, and leave the attack state once it runs out.
 * An attack with no element yet first gets its element stage and a fresh timer. */
ElementTimerTickResult tick_element_timer(BattleObject *object, AIAttackVars *attack_vars, u32 ai_or_collision_data,
                                          u32 ai_data_address) {
    ElementTimerTickResult result = {ai_or_collision_data, ai_data_address};

    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepTimer = ELEMENT_TIMER_FRAMES;
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* still counting down */
    if (attack_vars->StepTimer-- != 0) {
        return result;
    }

    /* time is up: drop the attack's object references and exit the attack */
    object->RelatedObject1Ptr = NULL;
    AIData *ai_data = object->AIDataPtr;
    ai_data->TempAttackObjectPtr = NULL;

    ExitAttackResult exit_result = exit_attack_state_object_exitAttackState(object);
    result.ai_or_collision_data = exit_result.ai_or_collision_data;
    result.ai_data = (ai_data_address & exit_result.keep_mask) | exit_result.ai_data;
    return result;
}

/* Tick the element attack's timer for callers that need none of the exit's results. */
void element_timer_tick_then_exit(BattleObject *object, u32 timer_param, AIAttackVars *attack_vars) {
    (void)timer_param;
    tick_element_timer(object, attack_vars, 0, 0);
}

Next aiAttack_elementTimerTickThenExit_80ECDD6(void) {
    ElementTimerTickResult result = tick_element_timer(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    R1 = result.ai_or_collision_data;
    R3 = result.ai_data;
    RETURN_TO_CALLER();
}

/* ── ai_dispatchElementSlashAttack ── */

/* the handlers of off_80ECE10 (typed functions, called directly) */
WalkSlashRegs walk_slash_attack_step(BattleObject *object, AIAttackVars *attack_vars, u32 last_value,
                                     u32 *last_address);
AttackTimerResult_ai_attackObjectTimerUpdate ai_attack_timer_update(BattleObject *battle_obj, AIAttackVars *attack_vars,
                                                                    u32 entry_value, u32 entry_address);

/* Selectors of off_80ECE10 (a byte offset; the ROM words, in order: 0x080ece19, 0x080ecebd). */
enum {
    RUN_AI_WALK_SLASH_ATTACK_STEP = 0,
    RUN_AI_ATTACK_OBJECT_TIMER_UPDATE = 4,
};

/* Run the slash-attack routine selected by the attack's AttackStep byte.
 * The byte is a byte offset into the handler table:
 *   0 = ai_walkSlashAttackStep, 4 = ai_attackObjectTimerUpdate. */
static void dispatch_element_slash_attack(AIAttackVars *attackVars, BattleObject *object, u32 *last_value,
                                          u32 *last_address) {
    u32 tableOffset = attackVars->AttackStep;

    *last_value =
        off_80ECE10[tableOffset / sizeof(*off_80ECE10)]; /* the original enters the handler with this in the register */
    switch (tableOffset) {
    case RUN_AI_WALK_SLASH_ATTACK_STEP: {
        WalkSlashRegs regs = walk_slash_attack_step(object, attackVars, *last_value, last_address);
        *last_value = regs.last_value;
        *last_address = regs.last_address;
        break;
    }
    case RUN_AI_ATTACK_OBJECT_TIMER_UPDATE: {
        AttackTimerResult_ai_attackObjectTimerUpdate result =
            ai_attack_timer_update(object, attackVars, *last_value, *last_address);
        *last_value = result.value;
        *last_address = result.address;
        break;
    }
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7878b5d0) */
        break;
    }
}

/* ai_dispatchElementSlashAttack(r7 = AI attack vars; r5, r6, r10 pass to the handler) */
Next ai_dispatchElementSlashAttack(void) {
    u32 caller_r4 = R4, caller_r6 = R6;
    u32 saved_r7 = R7;
    dispatch_element_slash_attack(G(AIAttackVars, R7), G(BattleObject, R5), &R1, &R3);
    R7 = saved_r7;
    R4 = caller_r4, R6 = caller_r6;
    RETURN_TO_CALLER();
}

/* ── ai_walkSlashAttackStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_walkSlashAttackStep(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelTest test_panel_with_checked_index(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear, u32 *checked_index);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_ai_walkSlashAttackStep(u32 flagBits, BattleObject *object) {
    return (u32)(uintptr_t)object_set_flag1(flagBits, object).collisionData;
}

PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
SpawnLinkedResult_object_spawnLinkedType3 spawn_attack_hitbox_at_panel(u32 panelX, u32 panelY, u32 hitboxType,
                                                                       BattleObject *attacker,
                                                                       AIAttackVars *attackVars);
CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {

    WALK_SLASH_ANIM = 0x0A,
    WALK_SLASH_SWING_FRAMES = 0x18,
    WALK_SLASH_SFX = 0x18A,
    WALK_SLASH_EFFECT_PARAMS = 0x17,
    /* hitbox type of the panel before the first one ahead, and the drop per panel */
    WALK_SLASH_HITBOX_TYPE_BASE = 0x14,
    WALK_SLASH_HITBOX_TYPE_STEP = 4
};

/* Spawn a hitbox on each panel ahead of the attacker that passes the panel check,
 * stopping at the first one that fails. The hitbox type drops by one step per
 * panel (0x10, 0x0C, ...). The index of the last panel checked is left in * checked_index. */
static void spawn_hitboxes_ahead(BattleObject *object, AIAttackVars *attack_vars, u32 *checked_index) {
    u32 direction = call_object_getFrontDirection_ai_walkSlashAttackStep(object);
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    u32 hitbox_type = WALK_SLASH_HITBOX_TYPE_BASE;

    for (;;) {
        panel_x += direction;
        hitbox_type -= WALK_SLASH_HITBOX_TYPE_STEP;

        PanelParamPair panel_flags = get_alliance_dependent_panel_param_args(slash_panel_filters, object);
        if (test_panel_with_checked_index(panel_x, panel_y, panel_flags.param, panel_flags.args, checked_index)
                .check.result == 0) {
            break;
        }

        *checked_index =

            spawn_attack_hitbox_at_panel(panel_x, panel_y, hitbox_type, object, attack_vars).z_or_pool_end;
    }
}

/* One frame of the walking slash attack. The first frame sets up the hitboxes and
 * the slash effect object; once the step timer reaches the swing time, the attacker's
 * own panel is hit as well.
 * The effect state is returned unchanged on frames that do not set it, and the
 * height value is only changed by the spawns. */
WalkSlashRegs walk_slash_attack_step(BattleObject *object, AIAttackVars *attack_vars, u32 effect_state, u32 *height) {
    /* StepInitialized doubles as the "already set up" marker */
    if (attack_vars->StepInitialized == 0) {
        u32 boost = attack_vars->AttackBoost;
        u32 damage = attack_vars->DamageAndExtraDamage + boost;
        attack_vars->DamageAndExtraDamage = damage;

        spawn_hitboxes_ahead(object, attack_vars, height);

        object->CurAnim = WALK_SLASH_ANIM;
        CounterResult counter = reset_counter_time(object, *height);

        /* the effect object's pointer is kept in the attacker's AI data */
        u32 *effect_slot = (u32 *)&object->AIDataPtr->TempAttackObjectPtr;
        *height = counter.collision_address;
        spawn_linked_temp_attack(counter.actor_type_or_mask, (uintptr_t)counter.ai_data, counter.collision_address,
                                 WALK_SLASH_EFFECT_PARAMS, object, effect_slot, DEFAULT_COUNTER_TIME_FRAMES, height);

        effect_state = call_object_setFlag1_ai_walkSlashAttackStep(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);

        attack_vars->StepTimer = 0;
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    u32 timer = attack_vars->StepTimer + 1;
    attack_vars->StepTimer = timer;
    if (timer < WALK_SLASH_SWING_FRAMES) {
        return (WalkSlashRegs){effect_state, *height};
    }

    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    *height = spawn_attack_hitbox_at_panel(panel_x, panel_y, 0, object, attack_vars).z_or_pool_end;
    play_sound_effect(WALK_SLASH_SFX, 0);

    /* advance the effect object's state byte */
    AIData *ai_data = object->AIDataPtr;
    BattleObject *effect = ai_data->TempAttackObjectPtr;
    effect_state = effect->CurAnim + 1;
    effect->CurAnim = effect_state;

    attack_vars->StepAndInitFlag = AI_ATTACK_STEP_START;
    return (WalkSlashRegs){effect_state, *height};
}

/* ai_walkSlashAttackStep(r5 = battle object, r7 = AI attack vars) -> r1, r3 */
Next ai_walkSlashAttackStep(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    WalkSlashRegs regs = walk_slash_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), R1, &R3);
    R1 = regs.last_value, R3 = regs.last_address;
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_attackObjectTimerUpdate ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    ATTACK_PHASE_WAIT_FOR_HIT_FRAME = 1,
    FRAME_ATTR_HIT = 0x80, /* frame attribute bit that triggers the hit */
};

/* ai_attackObjectTimerUpdate: 080ECEBC-080ECF00 THUMB, bn6f asm31.s:119955
 *
 * Attack state machine for an attack object. Phase 0 starts the wind-up
 * (timer 15, phase 1). Phase 1 waits for the attack's hit frame,
 * then counts one hit on the temp attack object and moves to phase 2.
 * The step timer counts down every frame; when it runs out, the battle
 * object leaves its attack state. */
AttackTimerResult_ai_attackObjectTimerUpdate ai_attack_timer_update(BattleObject *battle_obj, AIAttackVars *attack_vars,
                                                                    u32 entry_value, u32 entry_address) {
    AttackTimerResult_ai_attackObjectTimerUpdate result = {entry_value, entry_address};
    u8 phase = attack_vars->StepInitialized;

    if (phase == ATTACK_PHASE_WAIT_FOR_HIT_FRAME) {
        /* Wait for the attack's hit frame before counting a hit. */
        struct sprite_frame_params_sprite_getFrameParameters frame =
            read_sprite_frame_params((ObjectHeader *)battle_obj);
        result.value = FRAME_ATTR_HIT;
        result.address = (uintptr_t)frame.sprite;
        if (frame.attr_flags & FRAME_ATTR_HIT) {
            AIData *ai_data = battle_obj->AIDataPtr;
            BattleObject *temp_obj = ai_data->TempAttackObjectPtr;
            result.value = temp_obj->CurAnim + 1; /* count one hit */
            temp_obj->CurAnim = result.value;
            attack_vars->StepInitialized = AI_ATTACK_ELEMENT_TIMED;
        }
    } else if (phase != AI_ATTACK_ELEMENT_TIMED) {
        /* Start the wind-up: 15-frame timer, then wait for the hit frame. */
        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_PERIODIC_RESET;
        attack_vars->StepInitialized = ATTACK_PHASE_WAIT_FOR_HIT_FRAME;
    }

    /* Count the step timer down; it runs out when it goes below 0. */
    s32 step_timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = step_timer;
    if (step_timer >= 0) {
        return result;
    }

    /* Timer ran out: detach from the attack and leave the attack state. */
    battle_obj->RelatedObject1Ptr = NULL;
    AIData *ai_data = battle_obj->AIDataPtr;
    ai_data->TempAttackObjectPtr = NULL;
    ExitAttackResult exit_view = exit_attack_state_object_exitAttackState(battle_obj);
    result.value = exit_view.ai_or_collision_data;
    result.address = (result.address & exit_view.keep_mask) | exit_view.ai_data;
    return result;
}

/* ai_attackObjectTimerUpdate(r5 = battle object, r7 = attack vars, r1, r3) -> r1 r3 */
Next ai_attackObjectTimerUpdate(void) {
    AttackTimerResult_ai_attackObjectTimerUpdate result =
        ai_attack_timer_update(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    R1 = result.value;
    R3 = result.address;
    RETURN_TO_CALLER();
}

/* ── ai_spawnAttackHitboxAtPanel ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b);
SpawnLinkedResult_object_spawnLinkedType3 spawn_linked_type3_object_spawnLinkedType3(u32 x, u32 y, u32 z, u32 params,
                                                                                     BattleObject *owner, u32 damage,
                                                                                     u32 extra_vars);

enum { HITBOX_ARM_POSE = 0x17, HITBOX_PARAMS = 2, HITBOX_TYPE_SHIFT = 8, ONE_PIXEL = 0x10000 };

/* Spawn a hit of the attack over a panel, at the height of the attacker's arm. */
SpawnLinkedResult_object_spawnLinkedType3 spawn_attack_hitbox_at_panel(u32 panel_x, u32 panel_y, u32 hitbox_type,
                                                                       BattleObject *attacker, AIAttackVars *attack) {
    PanelPos_object_getCoordinatesForPanels position = panel_to_screen_coords(panel_x, panel_y);
    u32 arm_height =
        get_battle_arm_position(attacker->NameID, HITBOX_ARM_POSE, attacker->Alliance, attacker->DirectionFlip).y;
    return spawn_linked_type3_object_spawnLinkedType3(position.x, position.y - ONE_PIXEL, arm_height << 16,
                                                      HITBOX_PARAMS + (hitbox_type << HITBOX_TYPE_SHIFT), attacker,
                                                      attack->DamageAndExtraDamage, (uintptr_t)attack);
}

/* ai_spawnAttackHitboxAtPanel(r0 = panel X, r1 = panel Y, r2 = hitbox type, r5 = attacker, r7 = attack vars):
 * r2 and r3 are left as the spawn leaves them. */
Next ai_spawnAttackHitboxAtPanel(void) {
    SpawnLinkedResult_object_spawnLinkedType3 spawned =
        spawn_attack_hitbox_at_panel(R0, R1, R2, G(BattleObject, R5), G(AIAttackVars, R7));
    R2 = spawned.neighbor_or_slot_mask;
    R3 = spawned.z_or_pool_end;
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchStateHandler_80ECF2E ── */
/* aiAttack_dispatchStateHandler_80ECF2E: AI attack-state dispatcher. Reads the current attack-state
 * byte from the AI attack variable block and calls the matching handler through the table at
 * off_80ECF40. The state is a byte offset into that table of code addresses: state 0 ->
 * aiAttack_startTempObjectAttack_80ECF48 state 4 -> aiAttack_bouncePanelTick_80ECF8E The handler is
 * given the state and its own address, and whatever it leaves behind is this function's result. */

/* the handlers of off_80ECF40 (typed functions, called directly) */
void start_temp_object_attack(BattleObject *object, AIAttackVars *attack_vars, u32 *last_address, u32 *z_or_pool_end);
void bounce_panel_tick(BattleObject *obj, AIAttackVars *vars, u32 *last_value, u32 *last_address);

/* Selectors of off_80ECF40 (a byte offset; the ROM words, in order: 0x080ecf49, 0x080ecf8f). */
enum {
    RUN_AI_ATTACK_START_TEMP_OBJECT_ATTACK_80ECF48 = 0,
    RUN_AI_ATTACK_BOUNCE_PANEL_TICK_80ECF8E = 4,
};

/* Look up the handler for the current attack state and call it. last_value and last_address
 * receive what the handler leaves; they keep what they hold where it leaves nothing. */
void ai_attack_dispatch(AIAttackVars *vars, BattleObject *object, u32 *last_value, u32 *last_address) {
    u32 state = vars->AttackStep;
    *last_value =
        off_80ECF40[state / sizeof(*off_80ECF40)]; /* the original enters the handler with this in the register */
    switch (state) {
    case RUN_AI_ATTACK_START_TEMP_OBJECT_ATTACK_80ECF48:
        start_temp_object_attack(object, vars, last_value, last_address);
        break;
    case RUN_AI_ATTACK_BOUNCE_PANEL_TICK_80ECF8E:
        bounce_panel_tick(object, vars, last_value, last_address);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x88f8b550) */
        break;
    }
}

Next aiAttack_dispatchStateHandler_80ECF2E(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    ai_attack_dispatch(G(AIAttackVars, R7), G(BattleObject, R5), &R1, &R3);
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_startTempObjectAttack_80ECF48 ── */
PanelColumnSearch find_filtered_panel_column_ahead_with_object_get_panel_data_offset_address(
    BattleObject *object, const u32 *filter_table, u32 *object_get_panel_data_offset_address,
    u32 *checked_index_value_out);
CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    ATTACK_ANIM = 0xA,
    ATTACK_TARGET_ROW = 3,
    COUNTER_TIMER_RESET_FRAMES = 0x10, /* the counter time that the setup has just applied */
    TEMP_ATTACK_KIND = 0x1D,
    ATTACK_NEXT_SUBSTEP = 9,
    ATTACK_STEP_TEMP_OBJECT_STARTED = 4
};

/* Start an AI attack: add the attack boost to the damage, pick the target panel,
 * play the attack animation, spawn the temporary attack object and set up the
  * attack's next sub-step. last_address receives the address of the object's collision data;
 * z_or_pool_end goes to the panel search and ends with the last Z position or object pool end
 * that the spawner left. */
void start_temp_object_attack(BattleObject *object, AIAttackVars *attack_vars, u32 *last_address, u32 *z_or_pool_end) {
    u32 boost = attack_vars->AttackBoost;
    u32 damage = attack_vars->DamageAndExtraDamage;
    attack_vars->DamageAndExtraDamage = damage + boost;

    u32 panel_data_offset_address = 0;
    PanelColumnSearch search = find_filtered_panel_column_ahead_with_object_get_panel_data_offset_address(
        object, temp_attack_panel_filters, &panel_data_offset_address, z_or_pool_end);
    attack_vars->TargetPanelX = search.column;
    attack_vars->TargetPanelY = ATTACK_TARGET_ROW;

    object->CurAnim = ATTACK_ANIM;

    /* the spawner takes its position from what the counter-time setup leaves behind */
    CounterResult counter = reset_counter_time(object, *z_or_pool_end);
    *z_or_pool_end = counter.collision_address;
    spawn_linked_temp_attack(counter.actor_type_or_mask, (uintptr_t)counter.ai_data, counter.collision_address,
                             TEMP_ATTACK_KIND, object, (u32 *)&object->AIDataPtr->TempAttackObjectPtr,
                             COUNTER_TIMER_RESET_FRAMES, z_or_pool_end);

    SetFlagResult flag = object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);

    attack_vars->SubStepIndex = ATTACK_NEXT_SUBSTEP;
    attack_vars->ScratchVarWord = -1;
    attack_vars->StepAndInitFlag = ATTACK_STEP_TEMP_OBJECT_STARTED;

    *last_address = (uintptr_t)flag.collisionData;
}

/* aiAttack_startTempObjectAttack_80ECF48(r5 = battle object, r7 = AI attack vars); r1 and r3 are left by the callees,
 * r4, r6 and r7 are preserved */
Next aiAttack_startTempObjectAttack_80ECF48(void) {
    u32 entry_r4 = R4, entry_r6 = R6, entry_r7 = R7;
    start_temp_object_attack(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3);
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_bouncePanelTick_80ECF8E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
/* generated wrapper: object_setAnimation calls its typed function set_object_animation_object_setAnimation directly (C values, no guest registers) */
static inline void call_object_setAnimation_sub_80ECF8E(u32 animation, BattleObject *object) {
    set_object_animation_object_setAnimation(object, animation);
}

SpawnAttackResult_battleObject_spawnAttackAtPanel_80C5F2C spawn_type3_object_9(u32 panelX, u32 panelY, u32 element,
                                                                               u32 spawnArg3, u32 spawnArg4,
                                                                               BattleObject *parent, u32 damage);

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result call_object_getCoordinatesForPanels(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result){result.x, result.y};
}

SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);
PanelColumnSearch find_filtered_panel_column_ahead_with_object_get_panel_data_offset_address(
    BattleObject *object, const u32 *filter_table, u32 *object_get_panel_data_offset_address,
    u32 *checked_index_value_out);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    AI_ATTACK_PHASE_WAIT = 1,         /* counting down the step timer */
    AI_ATTACK_PHASE_LAUNCH = 2,       /* next sub-hit: launch without the windup */
    AI_ATTACK_STEP_TICKS = 8,         /* step timer value after each launch */
    AI_ATTACK_WINDUP_ANIM = 0xD,      /* object_setAnimation id for the windup */
    AI_ATTACK_EFFECT_SPAWN_ID = 0x2F, /* spawn_t1_0x0_EffectObject effect id */
    AI_ATTACK_BOOST_FLAG = 0x10000,
    PANEL_ROW_FIRST = 1,
    PANEL_ROW_LAST = 3,
};

/* Per-frame step of the bouncing-panel attack: launch a hit at the target panel,
 * wait for the step timer, bounce the target to its next panel, and leave the
  * attack state after the last sub-hit. last_value and last_address receive the last value and
 * the AI data address that the step leaves; they keep what they hold when it leaves none. */
void bounce_panel_tick(BattleObject *obj, AIAttackVars *vars, u32 *last_value, u32 *last_address) {
    u32 phase = vars->StepInitialized;

    if (phase != AI_ATTACK_PHASE_WAIT) {
        if (phase != AI_ATTACK_PHASE_LAUNCH) {
            /* First hit: play the windup on the temporary attack object. */
            BattleObject *temp_obj = obj->AIDataPtr->TempAttackObjectPtr;
            temp_obj->CurAnim = 1;
            call_object_setAnimation_sub_80ECF8E(AI_ATTACK_WINDUP_ANIM, obj);
        }

        /* Launch the hit: set the wait phase and step timer, then spawn the attack and its effect. */
        vars->StepInitialized = AI_ATTACK_PHASE_WAIT;
        vars->StepTimer = AI_ATTACK_STEP_TICKS;
        u32 boost = (vars->BoostTimerAndStepIndexes & 0xFFFF) | AI_ATTACK_BOOST_FLAG;
        spawn_type3_object_9(vars->TargetPanelX, vars->TargetPanelY, vars->HitElementFlags, 0, boost, obj,
                             vars->DamageAndExtraDamage);

        /* Effect goes on the target panel's screen position. */
        call_object_getCoordinatesForPanels_result panel_pos =
            call_object_getCoordinatesForPanels(vars->TargetPanelX, vars->TargetPanelY);
        SpawnedBattleObject effect =
            spawn_effect_object_0_report(panel_pos.x, panel_pos.y, 0, AI_ATTACK_EFFECT_SPAWN_ID);
        *last_value = effect.list_head_or_slot_map;
        *last_address = effect.z_or_pool_end;
        if (effect.object != NULL) {
            /* Effect spawned: give it the attack's timer. */
            u32 timer = vars->TimerOrCycles;
            effect.object->Timer = timer;
            *last_value = timer;
        }
    }

    /* Countdown: act only when the step timer runs out. */
    if (vars->StepTimer-- != 0) {
        return;
    }

    /* Timer expired: move the target. Try a row step first (rows stay on the field).
     * If that is blocked, flip the row direction and step the column toward the search result. */
    s32 row_direction = vars->ScratchVarWord;
    s32 new_row = vars->TargetPanelY + row_direction;
    *last_value = new_row;
    if (new_row >= PANEL_ROW_FIRST && new_row <= PANEL_ROW_LAST) {
        vars->TargetPanelY = new_row;
    } else {
        vars->ScratchVarWord = -row_direction;
        u32 panel_data_offset = 0;
        PanelColumnSearch search = find_filtered_panel_column_ahead_with_object_get_panel_data_offset_address(
            obj, temp_attack_panel_filters, &panel_data_offset, last_address);
        s32 found_column = search.column;
        s32 panel_x = vars->TargetPanelX;

        if (found_column == panel_x) {
            /* Already in the target column: move the row in the flipped direction. */
            s32 row = vars->TargetPanelY + vars->ScratchVarWord;
            *last_value = row;
            vars->TargetPanelY = row;
        } else {
            /* Step one column toward the found column. */
            s32 column_step = (found_column > panel_x) ? 1 : -1;
            *last_value = panel_x + column_step;
            vars->TargetPanelX = panel_x + column_step;
        }
    }

    /* One sub-hit done: count down the sub-steps. Launch the next one if any remain. */
    if (--vars->SubStepIndex != 0) {
        vars->StepInitialized = AI_ATTACK_PHASE_LAUNCH;
        return;
    }

    /* Attack finished: detach it from the object and leave the attack state. */
    obj->RelatedObject1Ptr = NULL;
    obj->AIDataPtr->TempAttackObjectPtr = NULL;
    ExitAttackResult done = exit_attack_state_object_exitAttackState(obj);
    *last_value = done.ai_or_collision_data;
    *last_address = (*last_address & done.keep_mask) | done.ai_data;
}

/* aiAttack_bouncePanelTick_80ECF8E(r5 = battle object, r7 = AI attack vars) -> r1, r3; r4 to r6 are kept */
Next aiAttack_bouncePanelTick_80ECF8E(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6;
    bounce_panel_tick(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3);
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── battle_findFilteredPanelCountAhead ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_findFilteredPanelCountAhead(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelColumnScan scan_panel_column_with_object_get_panel_data_offset_address(u32 object, u8 *panel_id_list,
                                                                            u32 wanted_set, u32 wanted_clear,
                                                                            u32 *object_get_panel_data_offset_address,
                                                                            u32 *checked_index_value);

#define FIELD_LAST_COLUMN  6
#define FIELD_FIRST_COLUMN 1

enum {
    PANEL_ID_LIST_SIZE = 4 /* room for the IDs of one column's matching panels */
};

/* Number of panels in the column that pass the filter. */
static u32 count_filtered_panels_in_column(u32 column, PanelParamPair filter, u32 *object_get_panel_data_offset_address,
                                           u32 *checked_index_value_out) {
    u8 panel_ids[PANEL_ID_LIST_SIZE];

    u32 checked_index_value = 0;
    return scan_panel_column_with_object_get_panel_data_offset_address(column, panel_ids, filter.param, filter.args,
                                                                       object_get_panel_data_offset_address,
                                                                       checked_index_value_out)
        .count;
}

/* Walk the columns in front of a battle object, nearest first, and stop at the
 * first one holding a panel that passes the alliance-dependent filter.
 * object_get_panel_data_offset_address is set by the last of these calls: get_alliance_dependent_panel_param_args, scan_panel_column; it stays as it is when there is none.
 * checked_index_value_out is set by the last of these calls: get_alliance_dependent_panel_param_args, scan_panel_column_with_object_get_panel_data_offset_address; it stays as it is when there is none. */
PanelColumnSearch find_filtered_panel_column_ahead_with_object_get_panel_data_offset_address(
    BattleObject *object, const u32 *filter_table, u32 *object_get_panel_data_offset_address,
    u32 *checked_index_value_out) {
    u32 step = call_object_getFrontDirection_battle_findFilteredPanelCountAhead(object);
    u32 column = object->PanelX + step;
    PanelColumnSearch result;

    while (column != 0 && (s32)column < FIELD_LAST_COLUMN + 1) {
        PanelParamPair filter = get_alliance_dependent_panel_param_args(filter_table, object);
        *checked_index_value_out = filter.args;
        *object_get_panel_data_offset_address = filter.param;

        if (count_filtered_panels_in_column(column, filter, object_get_panel_data_offset_address,
                                            checked_index_value_out) != 0) {
            result.column = column;
            result.found = 1;
            return result;
        }
        column += step;
    }

    /* nothing found: report the edge of the field in the facing direction */
    result.column = (s32)step > 0 ? FIELD_LAST_COLUMN : FIELD_FIRST_COLUMN;
    result.found = 0;
    return result;
}

/* The same for callers that do not need object_get_panel_data_offset_address. */
PanelColumnSearch find_filtered_panel_column_ahead(BattleObject *object, const u32 *filter_table) {
    u32 checked_index_value_out = 0;
    u32 object_get_panel_data_offset_address = 0;
    return find_filtered_panel_column_ahead_with_object_get_panel_data_offset_address(
        object, filter_table, &object_get_panel_data_offset_address, &checked_index_value_out);
}

/* battle_findFilteredPanelCountAhead(r5 = battle object) -> r0 = column, r1 = found */
Next battle_findFilteredPanelCountAhead(void) {
    u32 saved_r7 = R7;
    PanelColumnSearch result = find_filtered_panel_column_ahead_with_object_get_panel_data_offset_address(
        G(BattleObject, R5), G(u32, A_byte_80ED080), &R2, &R3);
    R0 = result.column;
    R1 = result.found;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}
