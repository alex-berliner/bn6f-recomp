/*
 * battle/ai/attack_steps_special_chips.c
 * Attack steps of RskyHny, the aqua spiral, MoonBld, illusion, ElcPuls, AuraHed and MagCoil.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── riskyHoneyAttack_80EDD80 ── */
RiskyHoneyStepResult run_risky_honey_attack(u32 spawn_y, u32 spawn_z, BattleObject *obj, AIAttackVars *vars,
                                            u32 ai_data_flags);
void riskyHoney_follow_up(BattleObject *obj, AIAttackVars *vars, u32 *animReset, u32 *spawnResult);
HoneyExitValues run_honey_exit_step(BattleObject *obj, AIAttackVars *vars, u32 data, u32 ai_data);

/* Phase of the attack, as a byte offset into the handler table. */
enum { PHASE_INIT = 0, PHASE_UPDATE = 4, PHASE_EXIT = 8 };

/* Run the current phase of the Risky Honey attack: init, update or exit.
 * The AttackStep byte of the attack vars holds the phase.
 * The phase's table entry is stored in handler_address before the phase runs, so the
 * phase may replace it. The init and update phases also store in vars_address the
 * attack vars, or what the init step hands back in their place.
 * spawnResult_value is set from the last riskyHoney_follow_up call; it stays as it is when there is none. */
static void risky_honey_attack(u32 init_arg_a, u32 init_arg_b, BattleObject *obj, u32 exit_arg,
                               AIAttackVars *attack_vars, u32 *handler_address, u32 *vars_address,
                               u32 *spawnResult_value) {
    u32 phase = attack_vars->AttackStep;

    *handler_address = off_80EDD94[phase / sizeof(*off_80EDD94)];

    switch (phase) {
    case PHASE_INIT:
        RiskyHoneyStepResult step_result =
            run_risky_honey_attack(init_arg_a, init_arg_b, obj, attack_vars, *handler_address);
        *spawnResult_value = step_result.spawn_z_or_ai_data;
        *handler_address = step_result.ai_data_flags;
        *vars_address = step_result.vars_address;
        break;
    case PHASE_UPDATE:
        u32 spawnResult = 0;
        riskyHoney_follow_up(obj, attack_vars, handler_address, spawnResult_value);
        *vars_address = (uintptr_t)attack_vars;
        break;
    case PHASE_EXIT:
        HoneyExitValues exit_values = run_honey_exit_step(obj, attack_vars, *handler_address, *spawnResult_value);
        *spawnResult_value = exit_values.ai_data;
        *handler_address = exit_values.data;
        break;
    default: /* past the handler table: out of domain */
        break;
    }
}

/* riskyHoneyAttack_80EDD80(r7 = AI attack vars) */
Next riskyHoneyAttack_80EDD80(void) {
    u32 incoming_r4 = R4;
    risky_honey_attack(R2, R3, G(BattleObject, R5), R6, G(AIAttackVars, R7), &R1, &R7, &R3);
    R4 = incoming_r4;
    RETURN_TO_CALLER();
}

/* ── riskyHoneyAttack_init_80EDDA0 ── */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
AIDataFlagsResult set_ai_data_flag_bits(u32 flag_bits, BattleObject *battle_object);

/* riskyHoneyAttack_init_80EDDA0 (080EDDA0): step the risky honey attack.
 * On its first step (StepInitialized == 0) it starts the attack, then counts
 * StepTimer down. When the timer runs out it arms the attack step. */

enum { HONEY_ATTACK_ANIMATION = 0xA, HONEY_SPAWN_PARAMS = 0x28, HONEY_AI_DATA_FLAG = 0x200000, HONEY_START_TIMER = 1 };

/* First step of the attack: play the animation, spawn the honey projectile,
 * raise its flag, and mark the attack as started. */
static AIDataFlagsResult risky_honey_attack_begin(u32 spawn_y, u32 spawn_z, BattleObject *obj, AIAttackVars *vars) {
    SetAnimationResult animation = set_object_animation_object_setAnimation(obj, HONEY_ATTACK_ANIMATION);

    /* The AI data pointer is read after the animation call, as in the original. */
    u32 *spawned_slot = (u32 *)&obj->AIDataPtr->TempAttackObjectPtr;
    u32 pool_end = spawn_z;
    spawn_linked_temp_attack(animation.nameId, spawn_y, spawn_z, HONEY_SPAWN_PARAMS, obj, spawned_slot,
                             animation.animCopyMarker, &pool_end);

    object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, obj);
    AIDataFlagsResult ai_flags = set_ai_data_flag_bits(HONEY_AI_DATA_FLAG, obj);

    vars->StepInitialized = AI_STEP_INITIALIZED;
    vars->StepTimer = HONEY_START_TIMER;
    return ai_flags;
}

RiskyHoneyStepResult run_risky_honey_attack(u32 spawn_y, u32 spawn_z, BattleObject *obj, AIAttackVars *vars,
                                            u32 ai_data_flags) {
    RiskyHoneyStepResult result = {(uintptr_t)vars, ai_data_flags, spawn_z};

    if (vars->StepInitialized == 0) {
        AIDataFlagsResult started = risky_honey_attack_begin(spawn_y, spawn_z, obj, vars);
        result.ai_data_flags = started.flags;
        result.spawn_z_or_ai_data = (uintptr_t)started.ai_data;
    }

    /* Count the step timer down; when it has run out, arm the attack step. */
    if (vars->StepTimer-- == 0) {
        vars->StepAndInitFlag = AI_ATTACK_STEP_START;
    }
    return result;
}

u32 risky_honey_attack_step(u32 spawn_y, u32 spawn_z, BattleObject *obj, AIAttackVars *vars) {
    return run_risky_honey_attack(spawn_y, spawn_z, obj, vars, 0).vars_address;
}

Next riskyHoneyAttack_init_80EDDA0(void) {
    /* The step calls other functions, which leave r4 and r7 changed.
     * Save r4 on entry and restore it, as the original's push/pop does. */
    u32 entry_r4 = R4;
    RiskyHoneyStepResult res = run_risky_honey_attack(R2, R3, G(BattleObject, R5), G(AIAttackVars, R7), R1);
    R1 = res.ai_data_flags;
    R3 = res.spawn_z_or_ai_data;
    R4 = entry_r4;
    R7 = res.vars_address;
    RETURN_TO_CALLER();
}

/* ── riskyHoneyAttack_update_80EDDE0 ── */
u32 riskyHoneyAttack_update(BattleObject *object, AIAttackVars *attackVars);

enum {
    FOLLOW_UP_CHARGE_CYCLES = 3,
    SPAWN_ANIM_RESET = 0xFF /* animation reset value the honey spawn leaves behind */
};

/* While the timer is running, reset the movement sub-state; once it reaches 0,
 * spawn the risky honey. Either way, reload the charge cycles and move on to the
 * next attack step. The two spawn values change only when the honey is spawned. */
void riskyHoney_follow_up(BattleObject *obj, AIAttackVars *vars, u32 *animReset, u32 *spawnResult) {
    if (vars->TimerOrCycles != 0) {
        obj->MoveSubState = 0;
    } else {
        *spawnResult = riskyHoneyAttack_update(obj, vars);
        *animReset = SPAWN_ANIM_RESET;
    }

    vars->ChargeCycles = FOLLOW_UP_CHARGE_CYCLES;
    vars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
}

/* RiskyHoney attack update for callers that need no result. */
RiskyHoneyCarryOverflow riskyHoney_attack_update(BattleObject *obj, AIAttackVars *vars) {
    u32 animReset = 0;
    u32 spawnResult = 0;

    riskyHoney_follow_up(obj, vars, &animReset, &spawnResult);

    return (RiskyHoneyCarryOverflow){0, 0};
}

/* riskyHoneyAttack_update_80EDDE0(r5 = battle object, r7 = attack vars) */
Next riskyHoneyAttack_update_80EDDE0(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    u32 animReset = R1, spawnResult = R3;
    riskyHoney_follow_up(G(BattleObject, R5), G(AIAttackVars, R7), &animReset, &spawnResult);
    R1 = animReset;
    R3 = spawnResult;
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── riskyHoneyAttack_exit_80EDDFC ── */
u32 riskyHoneyAttack_update(BattleObject *object, AIAttackVars *attackVars);
ClearAIFlagResult clear_ai_data_flags_ClearAIDataUnk0x48Flag(u32 clear_mask, BattleObject *battle_object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    HONEY_PHASE_START = 0,
    HONEY_PHASE_ARMED = 1,
    RISKY_HONEY_ANIM_RESET_riskyHoneyAttack_exit_80EDDFC = 0xFF, /* left behind by the honey spawn */
    AI_FLAG_RISKY_HONEY_ATTACK = 0x200000                        /* AI flag cleared when the attack ends */
};

/* The two values a frame of the attack hands back besides its memory writes. */

/* riskyHoneyAttack_exit_80EDDFC: 080EDDFC-080EDE4A THUMB. Advances the attack's phase and timers. The
 * phase byte is 0 (just started), 1 (armed) or 2 (update done). After the step timer runs out, the
 * charge cycles count down. When they run out too, the object leaves its attack state. */
HoneyExitValues run_honey_exit_step(BattleObject *obj, AIAttackVars *vars, u32 data, u32 ai_data) {
    HoneyExitValues exit_values = {data, ai_data};
    u32 phase = vars->StepInitialized;

    /* Phase 0 restarts the attack. Phases 0 and 1 may spawn the honey. */
    if (phase <= HONEY_PHASE_ARMED) {
        if (phase == HONEY_PHASE_START) {
            vars->StepInitialized = HONEY_PHASE_ARMED;
            vars->StepTimer = AI_ATTACK_STEP_TIMER_INTRO_WAIT;
            vars->ScratchVarWord = 0;
        }
        if (vars->ScratchVarWord != 0) {
            exit_values.ai_data = riskyHoneyAttack_update(obj, vars);
            exit_values.data = RISKY_HONEY_ANIM_RESET_riskyHoneyAttack_exit_80EDDFC;
            vars->StepInitialized = AI_ATTACK_ELEMENT_TIMED;
        }
    }

    /* Count down the step timer. Stay in the attack until it runs out. */
    if (vars->StepTimer-- != 0) {
        return exit_values;
    }

    /* Count down the charge cycles. While some remain, restart the phase. */
    if (vars->ChargeCycles-- > 1) {
        vars->StepInitialized = HONEY_PHASE_START;
        return exit_values;
    }

    /* Out of charges: detach from the object and end the attack state. */
    obj->RelatedObject1Ptr = NULL;
    obj->AIDataPtr->TempAttackObjectPtr = NULL;
    {
        ClearAIFlagResult cleared = clear_ai_data_flags_ClearAIDataUnk0x48Flag(AI_FLAG_RISKY_HONEY_ATTACK, obj);
        ExitAttackResult exited = exit_attack_state_object_exitAttackState(obj);

        exit_values.data = exited.ai_or_collision_data;
        exit_values.ai_data = ((uintptr_t)cleared.ai_data & exited.keep_mask) | exited.ai_data;
    }
    return exit_values;
}

void riskyHoneyAttack_exit_step(BattleObject *battle_obj, AIAttackVars *attack_vars, u32 attack_arg) {
    run_honey_exit_step(battle_obj, attack_vars, 0, 0);
}

/* riskyHoneyAttack_exit_80EDDFC: r5 = battle object, r7 = attack vars -> r1, r3 */
Next riskyHoneyAttack_exit_80EDDFC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    HoneyExitValues exit_values = run_honey_exit_step(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    R1 = exit_values.data;
    R3 = exit_values.ai_data;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── riskyHoneyAttack_update_sub_80EDE4A ── */
FrontDirection front_direction_of(BattleObject *obj);
u32 spawn_risky_honey(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params, BattleObject *parent,
                      u32 damage);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* riskyHoneyAttack_update_sub_80EDE4A: 080EDE4A-080EDE7E THUMB.
 * Spawns a Risky Honey object on the panel in front of the attacker, then
 * points the attacker's temp attack object at the attack animation and plays
 * the attack sound. */

enum {
    RISKY_HONEY_ANIM_ATTACK = 1,
    RISKY_HONEY_ANIM_RESET = 0xFF,
    RISKY_HONEY_SPAWN_Z = 0x100000,
    SOUND_RISKY_HONEY_ATTACK = 0x1A8
};

/* Spawns the hazard and starts the attack animation. Returns the element the
 * hazard was spawned with. */
u32 riskyHoneyAttack_update(BattleObject *object, AIAttackVars *attackVars) {
    /* Panel the attacker faces, offset by the attacker's own panel column. */
    u32 frontOffset = front_direction_of(object).facing_multiplier;
    u32 column = frontOffset + object->PanelX;
    u32 row = object->PanelY;

    /* Attack parameters for the spawned hazard. */
    u32 spawnParams = attackVars->BoostTimerAndStepIndexes;
    u32 damage = attackVars->DamageAndExtraDamage + attackVars->AttackBoost;
    u32 element = attackVars->HitElementFlags;

    u32 soundParam = spawn_risky_honey(column, row, element, RISKY_HONEY_SPAWN_Z, spawnParams, object, damage);

    /* The attacker's AI data holds the temp attack object to animate. */
    AIData *aiData = object->AIDataPtr;
    BattleObject *tempAttack = aiData->TempAttackObjectPtr;

    tempAttack->CurAnim = RISKY_HONEY_ANIM_ATTACK;
    tempAttack->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;

    play_sound_effect(SOUND_RISKY_HONEY_ATTACK, soundParam);
    return element;
}

/* Thin adapter: inputs r5 (object), r7 (attack vars). The element goes out in
 * r3 and the animation reset value in r1. The original keeps r4 to r6, so they
 * are held across the call. */
Next riskyHoneyAttack_update_sub_80EDE4A(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    R3 = riskyHoneyAttack_update(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = RISKY_HONEY_ANIM_RESET;
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── aquaSpiralAiAttack_80EDE7E ── */
u32 tick_spiral_spawn(BattleObject *object, AIAttackVars *vars, u32 data_or_alliance, u32 *collision_or_element);
ExitAttackResult tick_attack_exit_timer(BattleObject *battle_object, AIAttackVars *attack_vars, u32 exit_value,
                                        u32 ai_data);

/* Attack step, as a byte offset into the handler table. */
enum { STEP_SPAWN = 0, STEP_EXIT = 4 };

/* Aqua Spiral attack AI: run the handler for the attack's current step
 * (spawn the spiral, then wait out the exit timer).
 * handler_or_data is left holding the step handler's address unless the step
 * replaces it; ai_data is only replaced by the exit step. */
static void aqua_spiral_attack_update(BattleObject *object, AIAttackVars *attack_vars, u32 *handler_or_data,
                                      u32 *ai_data) {
    u32 step = attack_vars->AttackStep;

    /* Set before the step runs: the spawn step may leave it as it is. */
    *handler_or_data = off_80EDE90[step / sizeof(*off_80EDE90)];

    switch (step) {
    case STEP_SPAWN:
        u32 collision_or_element = 0;
        *handler_or_data = tick_spiral_spawn(object, attack_vars, *handler_or_data, ai_data);
        break;
    case STEP_EXIT: {
        /* The exit handler is given its own address as the value it may hand back. */
        ExitAttackResult exit_result = tick_attack_exit_timer(object, attack_vars, *handler_or_data, *ai_data);

        *handler_or_data = exit_result.ai_or_collision_data;
        *ai_data = exit_result.ai_data;
        break;
    }
    default: /* past the two-entry table: does not happen */
        break;
    }
}

/* aquaSpiralAiAttack_80EDE7E(r5 = attack object, r7 = AI attack vars) */
Next aquaSpiralAiAttack_80EDE7E(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    aqua_spiral_attack_update(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3);
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_aquaSpiralSpawnStep_80EDE98 ── */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
DefaultCounterResult set_object_default_counter_time(BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
FrontDirection front_direction_of(BattleObject *obj);
Spawn76Result spawn_object_76(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnParam4, BattleObject *parent,
                              u32 damage);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* Object attack AI. The step-initialized flag is 0 until the attack starts. Starting an
 * attack sets the animation and flags, then arms a 7-tick step timer. While the
 * timer counts down, nothing happens. When it expires, the attack resolves at the
 * object's facing panel, plays two sound effects, and re-arms the timer.
 * Original: aiAttack_aquaSpiralSpawnStep_80EDE98 (080EDE98). */

enum {
    SPIRAL_START_ANIMATION = 0x12,
    SPIRAL_WINDUP_TICKS = 7,
    SPIRAL_AFTER_SPAWN_TICKS = 0x3C,
    SPIRAL_STEP_AFTER_SPAWN = 4,
    SPIRAL_SPAWN_PARAM = 0xC3C,
    SOUND_SPIRAL_SPAWN = 0xF4,
    SOUND_SPIRAL_SPAWN_LAYER = 0xB8
};

/* Element 0: begin the attack. Returns the address of the flagged collision data. */
static u32 start_attack_sub_80EDE98(BattleObject *object, AIAttackVars *vars, u32 *collision_or_element) {
    set_object_animation_object_setAnimation(object, SPIRAL_START_ANIMATION);
    DefaultCounterResult counter = set_object_default_counter_time(object);
    if (counter.collision_address != 0) { /* 0: the counter was not set */
        *collision_or_element = counter.collision_address;
    }
    object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);
    SetFlagResult flagged = object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
    vars->StepTimer = SPIRAL_WINDUP_TICKS;
    vars->StepInitialized = AI_STEP_INITIALIZED;
    return (uintptr_t)flagged.collisionData;
}

/* Element set: count the step timer down; resolve the hit when it expires.
 * A spawn returns the owner's alliance and stores the spawned element; while still
 * counting down, both are left as they were. */
static u32 run_attack_step_sub_80EDE98(BattleObject *object, AIAttackVars *vars, u32 data_or_alliance,
                                       u32 *collision_or_element) {
    s32 timer = vars->StepTimer - 1;
    vars->StepTimer = timer;
    if (timer >= 0) {
        return data_or_alliance; /* still counting down */
    }

    u32 facing = front_direction_of(object).facing_multiplier;
    u32 column = facing + object->PanelX;
    u32 row = object->PanelY;
    u32 element = vars->HitElementFlags;
    u32 damage = vars->DamageAndExtraDamage;

    Spawn76Result spawn = spawn_object_76(column, row, element, 0, SPIRAL_SPAWN_PARAM, object, damage);
    play_sound_effect(SOUND_SPIRAL_SPAWN, spawn.panelY);
    play_sound_effect(SOUND_SPIRAL_SPAWN_LAYER, spawn.panelY);

    vars->StepTimer = SPIRAL_AFTER_SPAWN_TICKS;
    vars->StepAndInitFlag = SPIRAL_STEP_AFTER_SPAWN;

    *collision_or_element = spawn.element;
    return spawn.owner_alliance;
}

/* One tick of the spawn step. */
u32 tick_spiral_spawn(BattleObject *object, AIAttackVars *vars, u32 data_or_alliance, u32 *collision_or_element) {
    if (vars->StepInitialized == 0) {
        return start_attack_sub_80EDE98(object, vars, collision_or_element);
    }
    return run_attack_step_sub_80EDE98(object, vars, data_or_alliance, collision_or_element);
}

void attack_tick(BattleObject *object, AIAttackVars *vars) {
    u32 collision_or_element = 0;
    tick_spiral_spawn(object, vars, 0, &collision_or_element);
}

/* aiAttack_aquaSpiralSpawnStep_80EDE98(r5 = object, r7 = attack vars) */
Next aiAttack_aquaSpiralSpawnStep_80EDE98(void) {
    R1 = tick_spiral_spawn(G(BattleObject, R5), G(AIAttackVars, R7), R1, &R3);
    RETURN_TO_CALLER();
}

/* ── ai_attackTimerExitState ── */
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* ObjectFlags1 bit that object_clearFlag clears when the attack ends. */
enum { ATTACK_EXIT_CLEAR_FLAG = 0x40 };

/* Count down the attack's step timer. Once it runs out (goes below zero),
 * clear the attack flag and leave the attack state.
 * The result starts with the value left by leaving the attack state and ends
 * with the AI data pointer value; both stay as passed in while the timer runs. */
ExitAttackResult tick_attack_exit_timer(BattleObject *battle_object, AIAttackVars *attack_vars, u32 exit_value,
                                        u32 ai_data) {
    ExitAttackResult result = {exit_value, 0, 0, 0, ai_data};
    s32 timer = attack_vars->StepTimer - 1;
    attack_vars->StepTimer = timer;

    if (timer >= 0) {
        return result;
    }

    clear_object_flags(ATTACK_EXIT_CLEAR_FLAG, battle_object);
    result = exit_attack_state_object_exitAttackState(battle_object);

    /* keep or replace the incoming AI data pointer value, as leaving the state says */
    result.ai_data |= ai_data & result.keep_mask;
    return result;
}

/* ai_attackTimerExitState(R5 = battle object, R7 = AI attack vars) -> R1, R3 */
Next ai_attackTimerExitState(void) {
    ExitAttackResult result = tick_attack_exit_timer(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    R1 = result.ai_or_collision_data;
    R3 = result.ai_data;
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackVarsTickOrExit_80EDF0C ── */
AIDataFlags read_ai_data_flags(BattleObject *battle_object);
void refresh_sprite_and_arm(BattleObject *object);
ArmRefreshResult refresh_tracked_arm_pos(BattleObject *object, u32 r1_in);
ClearAIFlagsResult clear_ai_data_flags_ClearAIData_Unk_44_Flag(u32 mask, BattleObject *battle_object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Fields and constants of the AI attack state. */
enum {
    AI_FLAG_FLIP_OFF = 0x1000,  /* AI flag: direction flip off */
    AI_FLAG_FLIP_ON = 0x2000,   /* AI flag: direction flip on */
    AI_FLAGS_FLIP_MASK = 0x3000 /* both flip bits, cleared when the attack ends */
};

/* Keep mask that leaves every bit of a held value in place. */
#define KEEP_ALL_BITS 0xFFFFFFFF

/* What one tick hands back: the exit call's result and the AI data value held before that call
 * (the exit result says whether that value is kept or replaced). */
typedef struct {
    ExitAttackResult exit;
    u32 ai_data_before_exit;
} AttackTickResult;

/* Advance the attack step timer for one tick of the AI attack. When the timer
 * runs out, apply the requested direction flip, refresh the sprite and arm,
 * and exit the attack state. While the timer is still running, the two values
 * passed in are handed back unchanged. */
static AttackTickResult tick_ai_attack(BattleObject *object, AIAttackVars *attack_vars, u32 held_exit_value,
                                       u32 held_ai_data) {
    /* First tick of a new attack: start the timer and mark the element. */
    if (attack_vars->StepInitialized == 0) {
        attack_vars->StepTimer = 1;
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Count the timer down; the attack ends on the tick that finds it at zero. */
    if (attack_vars->StepTimer-- != 0) {
        /* No exit this tick: keeping all bits leaves the held AI data value as it is. */
        AttackTickResult running = {{held_exit_value, 0, KEEP_ALL_BITS, 0, 0}, held_ai_data};
        return running;
    }

    /* Timer expired: check whether the AI requested a direction flip. */
    u32 ai_flags = read_ai_data_flags(object).flags;
    bool flip_off = (ai_flags & AI_FLAG_FLIP_OFF) != 0;
    if (flip_off || (ai_flags & AI_FLAG_FLIP_ON)) {
        object->DirectionFlip = !flip_off;
        refresh_sprite_and_arm(object);
        /* The second argument only feeds a result that the flag clear below replaces. */
        refresh_tracked_arm_pos(object, 0);
    }

    /* Clear the flip request bits and leave the attack state. */
    ClearAIFlagsResult cleared = clear_ai_data_flags_ClearAIData_Unk_44_Flag(AI_FLAGS_FLIP_MASK, object);
    AttackTickResult finished = {exit_attack_state_object_exitAttackState(object), cleared.ai_data};
    return finished;
}

/* battle_aiAttackVarsTickOrExit_80EDF0C: r5 r7 r1 r3 -> r1 r3 */
Next battle_aiAttackVarsTickOrExit_80EDF0C(void) {
    AttackTickResult result = tick_ai_attack(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    R1 = result.exit.ai_or_collision_data;
    R3 = (result.ai_data_before_exit & result.exit.keep_mask) | result.exit.ai_data;
    RETURN_TO_CALLER();
}

/* ── ai_dispatchHitElementFunc ── */
/*
 * ai_dispatchHitElementFunc: Dispatches to one of two handlers based on the AI attack's hit element
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080EDF5C-080EDF78
 * THUMB, bn6f asm31.s:126617). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs nz c v
 * r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_dispatchHitElementFunc_typed) */
static Next L_ai_dispatchHitElementFunc(void) {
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
L_080EDF5C:;
    /* 080EDF5C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080EDF5E: ldr r1, off_80EDF6C // =off_80EDF70 */
    r1 = A_off_80EDF70;
    /* 080EDF60: ldrb r0, [r7,#oAIAttackVars_HitElement] */
    r0 = LD8(r7);
    /* 080EDF62: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080EDF64: mov lr, pc */
    lr = 0x80EDF68;
    /* 080EDF66: bx r1 */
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
        if (__builtin_expect(cpu.ret != (u32)0x80EDF68, 0)) {
            RET_MISMATCH(0x80EDF68);
        }
    }
    /* 080EDF68: pop {pc} */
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
static u32 ai_dispatchHitElementFunc_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 ai_attack_vars, u32 a8, u32 a9,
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
    run(L_ai_dispatchHitElementFunc);
    LR = return_address;
    return R0;
}

/*
 * ai_dispatchHitElementFunc(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = ai_attack_vars, r8 = a8, r9 = a9,
 * r11 = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results its
 * contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted
 * body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ai_dispatchHitElementFunc(void) {
    R0 = ai_dispatchHitElementFunc_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c, cpu.v);
    return DONE;
}

/* ── ai_chargeThenStrikeFacingPanels_80EDF78 ── */
/*
 * ai_chargeThenStrikeFacingPanels_80EDF78: Proposed name: ai_chargeThenStrikeFacingPanels_80EDF78. AI attack
 * step: on its first run it sets the charge animation (0x12) and flags, then waits for frame flag 0x80, then
 * switches to animation 0x13, strikes the facing panels, and sets the step timer to 0x5A and AttackStep to 4.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080EDF78-080EDFC0
 * THUMB, bn6f asm31.s:126636). Contract: inputs r5 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_chargeThenStrikeFacingPanels_80EDF78_typed) */
static Next L_ai_chargeThenStrikeFacingPanels_80EDF78(void) {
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
L_080EDF78:;
    /* 080EDF78: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 080EDF7A: ldrb r0, [r7,#oAIAttackVars_AttackElement] */
    r0 = LD8(r7 + oAIAttackVars_AttackElement);
    /* 080EDF7C: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080EDF9E;
    }
    /* 080EDF7E: bne loc_80EDF9E */
    /* 080EDF80: mov r0, #0x12 */
    r0 = 0x12;
    /* 080EDF82: bl object_setAnimation */
    {
        R0 = r0;
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x80EDF86 | 1u;
        CALL_LEAF(object_setAnimation, 0x80EDF86);
        SYNC_CHECK(0x80EDF86, R4, R6, R7);
        lr = LR;
        RET_ASSERT(0x80EDF86);
    }
    /* 080EDF86: bl object_setDefaultCounterTime */
    {
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x80EDF8A | 1u;
        CALL_LEAF(object_setDefaultCounterTime, 0x80EDF8A);
        SYNC_CHECK(0x80EDF8A, R4, R6, R7);
        lr = LR;
        v = cpu.v;
        RET_ASSERT(0x80EDF8A);
    }
    /* 080EDF8A: mov r0, #1 */
    r0 = 1;
    /* 080EDF8C: lsl r0, r0, #OBJECT_FLAGS_UNK_BIT_22_BIT */
    {
        u32 t = (r0 << 22);
        c = ((r0 >> 10) & 1);
        r0 = t;
    }
    /* 080EDF8E: bl object_setFlag1 // (int a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x80EDF92 | 1u;
        CALL_LEAF(object_setFlag1, 0x80EDF92);
        SYNC_CHECK(0x80EDF92, R4, R6, R7);
        lr = LR;
        RET_ASSERT(0x80EDF92);
    }
    /* 080EDF92: mov r0, #OBJECT_FLAGS_CANNOT_SLIDE */
    r0 = OBJECT_FLAGS_CANNOT_SLIDE;
    /* 080EDF94: bl object_setFlag1 // (int a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x80EDF98 | 1u;
        CALL_LEAF(object_setFlag1, 0x80EDF98);
        SYNC_CHECK(0x80EDF98, R4, R6, R7);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80EDF98);
    }
    /* 080EDF98: mov r0, #4 */
    r0 = 4;
    nz = r0;
    /* 080EDF9A: strb r0, [r7,#oAIAttackVars_AttackElement] */
    ST8(r7 + oAIAttackVars_AttackElement, r0);
    /* 080EDF9C: b locret_80EDFBE */
    goto L_080EDFBE;
L_080EDF9E:;
    /* 080EDF9E: bl sprite_getFrameParameters */
    {
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x80EDFA2 | 1u;
        CALL_LEAF(sprite_getFrameParameters, 0x80EDFA2);
        SYNC_CHECK(0x80EDFA2, R4, R6, R7);
        r0 = R0;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80EDFA2);
    }
    /* 080EDFA2: mov r1, #0x80 */
    r1 = 0x80;
    /* 080EDFA4: tst r0, r1 */
    nz = r0 & r1;
    /* 080EDFA6: beq locret_80EDFBE */
    if (COND_EQ) {
        goto L_080EDFBE;
    }
    /* 080EDFA8: mov r0, #0x13 */
    r0 = 0x13;
    /* 080EDFAA: bl object_setAnimation */
    {
        R0 = r0;
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x80EDFAE | 1u;
        CALL_LEAF(object_setAnimation, 0x80EDFAE);
        SYNC_CHECK(0x80EDFAE, R4, R6, R7);
        lr = LR;
        RET_ASSERT(0x80EDFAE);
    }
    /* 080EDFAE: bl ai_strikeFacingPanels */
    {
        SYNC_SNAP(R4, R6, R7) LR = (u32)0x80EDFB2 | 1u;
        CALL_LEAF(ai_strikeFacingPanels, 0x80EDFB2);
        SYNC_CHECK(0x80EDFB2, R4, R6, R7);
        r1 = R1;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80EDFB2);
    }
    /* 080EDFB2: mov r0, #0x5a */
    r0 = 0x5A;
    /* 080EDFB4: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080EDFB6: mov r0, #1 */
    r0 = 1;
    /* 080EDFB8: strh r0, [r7,#oAIAttackVars_ChargeCycles] */
    ST16(r7 + oAIAttackVars_ChargeCycles, r0);
    /* 080EDFBA: mov r0, #4 */
    r0 = 4;
    nz = r0;
    /* 080EDFBC: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
L_080EDFBE:;
    /* 080EDFBE: pop {r4,r6,r7,pc} */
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
static u32 ai_chargeThenStrikeFacingPanels_80EDF78_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_ai_chargeThenStrikeFacingPanels_80EDF78);
    LR = return_address;
    return R0;
}

/*
 * ai_chargeThenStrikeFacingPanels_80EDF78(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v
 * r1 r2 r3 r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next ai_chargeThenStrikeFacingPanels_80EDF78(void) {
    R0 = ai_chargeThenStrikeFacingPanels_80EDF78_typed(R5, R7);
    return DONE;
}

/* ── ai_chargeTickStep ── */
/*
 * ai_chargeTickStep: Per-frame AI charge attack tick: every 16 frames plays charge sound 0x9A; when step timer
 * expires, clears object flag 0x40 and exits the attack state.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080EDFC0-080EDFEA
 * THUMB, bn6f asm31.s:126674). Contract: inputs r2 r5 r6 r7 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 r10 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_chargeTickStep_typed) */
static Next L_ai_chargeTickStep(void) {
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
L_080EDFC0:;
    /* 080EDFC0: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080EDFC2: ldrh r0, [r7,#oAIAttackVars_ChargeCycles] */
    r0 = LD16(r7 + oAIAttackVars_ChargeCycles);
    /* 080EDFC4: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080EDFC6: strh r0, [r7,#oAIAttackVars_ChargeCycles] */
    ST16(r7 + oAIAttackVars_ChargeCycles, r0);
    /* 080EDFC8: bge loc_80EDFD6 */
    if (COND_GE) {
        goto L_080EDFD6;
    }
    /* 080EDFCA: mov r0, #0x10 */
    r0 = 0x10;
    /* 080EDFCC: strh r0, [r7,#oAIAttackVars_ChargeCycles] */
    ST16(r7 + oAIAttackVars_ChargeCycles, r0);
    /* 080EDFCE: mov r0, #0x9b */
    r0 = 0x9B;
    /* 080EDFD0: add r0, #0xff */
    r0 = r0 + 0xFF;
    /* 080EDFD2: bl PlaySoundEffect */
    {
        R0 = r0;
        SYNC_SNAP(R7) LR = (u32)0x80EDFD6 | 1u;
        CALL_LEAF(PlaySoundEffect, 0x80EDFD6);
        SYNC_CHECK(0x80EDFD6, R7);
        lr = LR;
        RET_ASSERT(0x80EDFD6);
    }
L_080EDFD6:;
    /* 080EDFD6: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 080EDFD8: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080EDFDA: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080EDFDC: bge locret_80EDFE8 */
    if (COND_GE) {
        goto L_080EDFE8;
    }
    /* 080EDFDE: mov r0, #0x40 */
    r0 = 0x40;
    /* 080EDFE0: bl object_clearFlag // (int bitfield) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R7) LR = (u32)0x80EDFE4 | 1u;
        CALL_LEAF(object_clearFlag, 0x80EDFE4);
        SYNC_CHECK(0x80EDFE4, R7);
        lr = LR;
        RET_ASSERT(0x80EDFE4);
    }
    /* 080EDFE4: bl object_exitAttackState */
    {
        cpu.nz = nz;
        cpu.c = c;
        cpu.v = v;
        LR = (u32)0x80EDFE8 | 1u;
        CALL_DIRECT(object_exitAttackState);
        r0 = R0;
        r7 = R7;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        if (__builtin_expect(cpu.ret != (u32)0x80EDFE8, 0)) {
            RET_MISMATCH(0x80EDFE8);
        }
    }
L_080EDFE8:;
    /* 080EDFE8: pop {pc} */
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
static u32 ai_chargeTickStep_typed(u32 a2, u32 a5, u32 a6, u32 battle_object_ai) {
    R2 = a2;
    R5 = a5;
    R6 = a6;
    R7 = battle_object_ai;
    u32 return_address = LR;
    run(L_ai_chargeTickStep);
    LR = return_address;
    return R0;
}

/*
 * ai_chargeTickStep(r2 = a2, r5 = a5, r6 = a6, r7 = battle_object_ai) -> r0. The other results its contract
 * lists (nz c v r1 r2 r3 r4 r5 r6 r7 r10 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next ai_chargeTickStep(void) {
    R0 = ai_chargeTickStep_typed(R2, R5, R6, R7);
    return DONE;
}

/* ── ai_strikeFacingPanels ── */
/*
 * ai_strikeFacingPanels: AI attack step that iterates a facing-offset panel list (entry at +0x68 of
 * PanelOffsetListsPointerTable, terminated by 0x7F dx), applying each (dx,dy) relative to the object's
 * facing-adjusted position and calling ai_spawnPanelAttackHit_80D07A0 with InitFlag, 0, 0x95A01, and Damage for every in-bounds
 * panel (1..6 x 1..3).
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080EDFEA-080EE044
 * THUMB, bn6f asm31.s:126702). Contract: inputs r5 r7 lr; outputs c v r1 r2 r3 r5 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_strikeFacingPanels_typed) */
static Next L_ai_strikeFacingPanels(void) {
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
    /* 080EDFEA: push {r4,r6,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, lr);
    }
    /* 080EDFEC: ldr r6, off_80EE03C // =PanelOffsetListsPointerTable */
    r6 = A_PanelOffsetListsPointerTable;
    /* 080EDFEE: ldr r6, [r6,#0x68] // (off_8019BE0 - 0x8019b78) */
    r6 = LD32(r6 + 0x68);
    /* 080EDFF0: bl object_getFrontDirection // () -> int */
    {
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x80EDFF4 | 1u;
        CALL_DIRECT(object_getFrontDirection);
        SYNC_CHECK(0x80EDFF4, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80EDFF4);
    }
    /* 080EDFF4: mov r4, r0 */
    r4 = r0;
    /* 080EDFF6: ldrb r1, [r5,#oBattleObject_PanelX] */
    r1 = LD8(r5 + oBattleObject_PanelX);
    /* 080EDFF8: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080EDFFA: ldrb r1, [r5,#oBattleObject_PanelY] */
    r1 = LD8(r5 + oBattleObject_PanelY);
L_080EDFFC:;
    /* 080EDFFC: mov r2, #0 */
    r2 = 0;
    /* 080EDFFE: ldrsb r2, [r6,r2] */
    r2 = LDS8(r6 + r2);
    /* 080EE000: cmp r2, #0x7f */
    nz = SUBS(r2, 0x7F);
    /* 080EE002: beq locret_80EE032 */
    if (COND_EQ) {
        goto L_080EE032;
    }
    /* 080EE004: push {r0,r1,r4,r6} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, r4);
        ST32(a + 12, r6);
    }
    /* 080EE006: mul r2, r4 */
    r2 = r2 * r4;
    /* 080EE008: add r0, r0, r2 */
    r0 = r0 + r2;
    /* 080EE00A: mov r2, #1 */
    r2 = 1;
    /* 080EE00C: ldrsb r2, [r6,r2] */
    r2 = LDS8(r6 + r2);
    /* 080EE00E: add r1, r1, r2 */
    r1 = r1 + r2;
    /* 080EE010: cmp r0, #1 */
    if ((s32)r0 < (s32)1) {
        goto L_080EE02C;
    }
    /* 080EE012: blt loc_80EE02C */
    /* 080EE014: cmp r0, #6 */
    if ((s32)r0 > (s32)6) {
        goto L_080EE02C;
    }
    /* 080EE016: bgt loc_80EE02C */
    /* 080EE018: cmp r1, #1 */
    if ((s32)r1 < (s32)1) {
        goto L_080EE02C;
    }
    /* 080EE01A: blt loc_80EE02C */
    /* 080EE01C: cmp r1, #3 */
    if ((s32)r1 > (s32)3) {
        goto L_080EE02C;
    }
    /* 080EE01E: bgt loc_80EE02C */
    /* 080EE020: ldrb r2, [r7,#oAIAttackVars_HitElementFlags] */
    r2 = LD8(r7 + oAIAttackVars_HitElementFlags);
    /* 080EE022: mov r3, #0 */
    r3 = 0;
    /* 080EE024: ldr r4, dword_80EE040 // =0x95a01 */
    r4 = 0x95A01;
    /* 080EE026: ldr r6, [r7,#oAIAttackVars_Damage] */
    r6 = LD32(r7 + oAIAttackVars_Damage);
    /* 080EE028: bl ai_spawnPanelAttackHit_80D07A0 */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R6 = r6;
        SYNC_SNAP(R5, R7) LR = (u32)0x80EE02C | 1u;
        CALL_LEAF(ai_spawnPanelAttackHit_80D07A0, 0x80EE02C);
        SYNC_CHECK(0x80EE02C, R5, R7);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80EE02C);
    }
L_080EE02C:;
    /* 080EE02C: pop {r0,r1,r4,r6} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        r4 = LD32(a + 8);
        r6 = LD32(a + 12);
        SP = a + 16;
    }
    /* 080EE02E: add r6, #2 */
    r6 = r6 + 2;
    /* 080EE030: b loc_80EDFFC */
    goto L_080EDFFC;
L_080EE032:;
    /* 080EE032: pop {r4,r6,pc} */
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
static void ai_strikeFacingPanels_typed(u32 battle_object, u32 a7) {
    R5 = battle_object;
    R7 = a7;
    u32 return_address = LR;
    run(L_ai_strikeFacingPanels);
    LR = return_address;
}

/*
 * ai_strikeFacingPanels(r5 = battle_object, r7 = a7) -> nothing. The other results its contract lists (c v r1
 * r2 r3 r5 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret,
 * so the adapter returns DONE.
 */
Next ai_strikeFacingPanels(void) {
    ai_strikeFacingPanels_typed(R5, R7);
    return DONE;
}

/* ── ai_attackDispatchOnHitElement ── */
ChargeSpawnOutcome charge_then_spawn_object81_with_element_or_facing_value(BattleObject *obj, AIAttackVars *vars,
                                                                           u32 *element_or_facing_value);
StepTimerExit tick_attack_step_timer_sub_80ED998(BattleObject *object, AIAttackVars *attackVars,
                                                 ExitAttackResult *exitState);

/* AttackStep is a byte offset into the table of on-hit handlers. */
enum { HIT_HANDLER_CHARGE_THEN_SPAWN = 0, HIT_HANDLER_TICK_TIMER_AND_EXIT = 4 };

/* Bit mask that leaves every bit of a word as it was. */
#define KEEP_ALL_BITS_ai_attackDispatchOnHitElement 0xFFFFFFFF

/* What the chosen handler leaves for the caller of the dispatcher. */
typedef struct {
    u32 word;          /* main result word of the handler */
    u32 extra;         /* bits the handler sets in the second result */
    u32 extraKeptBits; /* bits of the second result that stay as they were */
    u32 entryKeptMask; /* all ones when the caller's working values must be put back */
} AttackStepDispatch;

/* Dispatch the current attack's on-hit behaviour by its attack step. */
static AttackStepDispatch dispatch_attack_on_attack_step(BattleObject *obj, AIAttackVars *attack_vars,
                                                         u32 *element_or_facing) {
    u32 element_offset = attack_vars->AttackStep;
    u32 handler = off_80EE058[element_offset / sizeof(*off_80EE058)]; /* ROM table of handler pointers */
    AttackStepDispatch result = {
        .word = handler, .extra = 0, .extraKeptBits = KEEP_ALL_BITS_ai_attackDispatchOnHitElement, .entryKeptMask = 0};

    switch (element_offset) {
    case HIT_HANDLER_CHARGE_THEN_SPAWN: {
        ChargeSpawnOutcome outcome =
            charge_then_spawn_object81_with_element_or_facing_value(obj, attack_vars, element_or_facing);

        result.word = outcome.word;
        result.extra = outcome.extra;
        result.extraKeptBits = outcome.extraKeptBits;
        result.entryKeptMask = KEEP_ALL_BITS_ai_attackDispatchOnHitElement;
        break;
    }
    case HIT_HANDLER_TICK_TIMER_AND_EXIT: {
        ExitAttackResult exit_state = {
            .ai_or_collision_data = handler, .keep_mask = KEEP_ALL_BITS_ai_attackDispatchOnHitElement, .ai_data = 0};

        tick_attack_step_timer_sub_80ED998(obj, attack_vars, &exit_state);
        result.word = exit_state.ai_or_collision_data;
        result.extra = exit_state.ai_data;
        result.extraKeptBits = exit_state.keep_mask;
        break;
    }
    default:
        break; /* the table has only two entries */
    }
    return result;
}

/* ai_attackDispatchOnHitElement(r5 = BattleObject, r7 = AIAttackVars); results are the handler's */
Next ai_attackDispatchOnHitElement(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    AttackStepDispatch result = dispatch_attack_on_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), &R3);
    R1 = result.word;
    R3 = (R3 & result.extraKeptBits) | result.extra;
    R4 = savedR4, R5 = savedR5;
    R6 = (R6 & ~result.entryKeptMask) | (savedR6 & result.entryKeptMask);
    R7 = (R7 & ~result.entryKeptMask) | (savedR7 & result.entryKeptMask);
    RETURN_TO_CALLER();
}

/* ── ai_chargeThenSpawnLinkedObject_80EE060 ── */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
FrontDirection front_direction_of(BattleObject *obj);
LinkedSpawnResult_battle_spawnObject81LinkedToSource spawn_object81_linked_to_source(u32 panelX, u32 panelY,
                                                                                     u32 element, u32 spawnArg3,
                                                                                     u32 spawnParam,
                                                                                     BattleObject *source, u32 damage);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

#define WORD_ALL_ONES_ai_chargeThenSpawnLinkedObject_80EE060 0xFFFFFFFF /* a word with every bit set */

enum {
    CHARGE_ANIM = 0x13,
    RELEASE_ANIM = 0x14,
    FRAME_FLAG_ANIM_END = 0x80,
    SPAWN_SOUND = 0xB8,
    RECOVERY_FRAMES_ai_chargeThenSpawnLinkedObject_80EE060 = 0x2D,
    NEXT_ATTACK_STEP = 4,
};

/* The two values this attack step leaves for its caller. The second one is
 * `extra` merged with the bits of the previous value selected by `extraKeptBits`. */

/* Charge up, then, when the charge animation ends, spawn an object linked to the
 * attacker on the panel in front of it.
 * element_or_facing_value is set by the last of these calls: set_object_default_counter_time, read_sprite_frame_params, spawn_object81_linked_to_source; it stays as it is when there is none. */
ChargeSpawnOutcome charge_then_spawn_object81_with_element_or_facing_value(BattleObject *obj, AIAttackVars *vars,
                                                                           u32 *element_or_facing_value) {
    ChargeSpawnOutcome outcome;

    if (vars->StepInitialized == 0) {
        /* First frame: start charging. */
        set_object_animation_object_setAnimation(obj, CHARGE_ANIM);
        *element_or_facing_value = reset_counter_time(obj, *element_or_facing_value).collision_address;
        object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, obj);
        SetFlagResult flagged = object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);
        vars->StepInitialized = AI_STEP_INITIALIZED;

        outcome.word = (uintptr_t)flagged.collisionData;
        outcome.extra = 0;
        outcome.extraKeptBits = WORD_ALL_ONES_ai_chargeThenSpawnLinkedObject_80EE060;
        return outcome;
    }

    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)obj);
    *element_or_facing_value = (uintptr_t)frame.sprite;
    if (!(frame.attr_flags & FRAME_FLAG_ANIM_END)) {
        /* Still charging. */
        outcome.word = FRAME_FLAG_ANIM_END;
        outcome.extra = (uintptr_t)frame.sprite;
        outcome.extraKeptBits = 0;
        return outcome;
    }

    /* Charge finished: spawn the object one panel ahead. */
    set_object_animation_object_setAnimation(obj, RELEASE_ANIM);
    u32 targetX = front_direction_of(obj).facing_multiplier + obj->PanelX;
    u32 targetY = obj->PanelY;
    LinkedSpawnResult_battle_spawnObject81LinkedToSource spawned;
    LinkedSpawnResult_battle_spawnObject81LinkedToSource to_source = spawn_object81_linked_to_source(
        targetX, targetY, vars->HitElementFlags, 0, vars->BoostTimerAndStepIndexes, obj, vars->DamageAndExtraDamage);
    *element_or_facing_value = to_source.element_or_facing;
    spawned = to_source;
    play_sound_effect(SPAWN_SOUND, spawned.panel_y);

    vars->StepTimer = RECOVERY_FRAMES_ai_chargeThenSpawnLinkedObject_80EE060;
    vars->StepAndInitFlag = NEXT_ATTACK_STEP;

    outcome.word = spawned.panel_x;
    outcome.extra = spawned.element_or_facing;
    outcome.extraKeptBits = 0;
    return outcome;
}

/* The same for callers that do not need element_or_facing_value. */
ChargeSpawnOutcome charge_then_spawn_object81(BattleObject *obj, AIAttackVars *vars) {
    u32 element_or_facing_value = 0;
    return charge_then_spawn_object81_with_element_or_facing_value(obj, vars, &element_or_facing_value);
}

/* ai_chargeThenSpawnLinkedObject_80EE060(r5 = battle object, r7 = attack vars) */
Next ai_chargeThenSpawnLinkedObject_80EE060(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6,
        savedR7 = R7; /* the callees may change these; the caller's values are kept */
    ChargeSpawnOutcome outcome =
        charge_then_spawn_object81_with_element_or_facing_value(G(BattleObject, R5), G(AIAttackVars, R7), &R3);
    R1 = outcome.word;
    R3 = (R3 & outcome.extraKeptBits) | outcome.extra;
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── dollThunderAttack_80EE0BC ── */
void doll_thunder_attack_init(BattleObject *battleObject, AIAttackVars *attackVars, u32 *collision_address,
                              u32 *collision_data, u32 *spawn_params);
DollThunderOutcome doll_thunder_run(BattleObject *battleObj, AIAttackVars *attackVars, u32 spawnX, u32 spawned,
                                    u32 boostTimers, u32 damage);
void doll_thunder_attack_exit(BattleObject *obj, AIAttackVars *attack, u32 *last_value, u32 *ai_data);

/* Attack states, as byte offsets into the game's handler table. */
enum { STATE_INIT = 0, STATE_UPDATE = 4, STATE_EXIT = 8 };

/* Thumb code addresses of the handlers, as the handler table holds them. */
enum { INIT_HANDLER_ADDRESS = 0x080EE0DD, UPDATE_HANDLER_ADDRESS = 0x080EE111, EXIT_HANDLER_ADDRESS = 0x080EE163 };

/* Doll Thunder attack: run the current state's handler (init, update or exit).
 * The pointed-to words are values carried from frame code to the caller. The
 * handler's address is left in the spawn position word unless the handler
 * replaces it, and the returned pair hands that word back in its second member. */
static DollThunderExitResult doll_thunder_attack(BattleObject *battleObj, AIAttackVars *attackVars, u32 *attackVarsWord,
                                                 u32 *spawnX, u32 *spawned, u32 *boostTimers, u32 *damage) {
    DollThunderExitResult carried;

    switch (attackVars->AttackStep) {
    case STATE_INIT: {
        u32 savedAttackVars = *attackVarsWord;

        *spawnX = INIT_HANDLER_ADDRESS;
        doll_thunder_attack_init(battleObj, attackVars, spawned, spawnX, boostTimers);
        *attackVarsWord = savedAttackVars;
        carried = (DollThunderExitResult){0, *spawnX};
        break;
    }
    case STATE_UPDATE: {
        /* the handler's own code address is its incoming spawn position */
        *spawnX = UPDATE_HANDLER_ADDRESS;
        DollThunderOutcome outcome = doll_thunder_run(battleObj, attackVars, *spawnX, *spawned, *boostTimers, *damage);

        *spawned = outcome.spawn.spawned;
        *boostTimers = outcome.spawn.boost_timers;
        *damage = outcome.spawn.damage;
        carried = (DollThunderExitResult){0, outcome.spawn.spawn_x};
        break;
    }
    case STATE_EXIT:
        *spawnX = EXIT_HANDLER_ADDRESS;
        doll_thunder_attack_exit(battleObj, attackVars, spawnX, spawned);
        carried = (DollThunderExitResult){0, *spawnX};
        break;
    default:
        /* past the three-entry table: out of domain */
        carried = (DollThunderExitResult){0, *spawnX};
        break;
    }
    return carried;
}

/* dollThunderAttack_80EE0BC(r5 = battle object, r7 = AI attack vars) */
Next dollThunderAttack_80EE0BC(void) {
    u32 object = R5;
    DollThunderExitResult carried =
        doll_thunder_attack(G(BattleObject, R5), G(AIAttackVars, R7), &R7, &R1, &R3, &R4, &R6);
    R1 = carried.r1;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── dollThunderAttack_init_80EE0DC ── */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum { DOLL_THUNDER_ANIMATION = 0xA, DOLL_THUNDER_SHORT_PARAMS = 0x29, DOLL_THUNDER_LONG_PARAMS = 0x1906 };

typedef struct {
    CollisionData *collisionData;
    u32 attackParams;
    u32 spawnZ;
} DollThunderInitResult;

/* Spawn the temporary attack object, arm Doll Thunder, and start the intro wait. */
static DollThunderInitResult init_doll_thunder(BattleObject *battleObject, AIAttackVars *attackVars,
                                               u32 previousCollisionAddress) {
    set_object_animation_object_setAnimation(battleObject, DOLL_THUNDER_ANIMATION);
    CounterResult counter = reset_counter_time(battleObject, previousCollisionAddress);
    /* Only the first sub-step uses the short attack parameters. */
    u8 subStepIndex = attackVars->SubStepIndex;
    u32 attackParams = subStepIndex == 0 ? DOLL_THUNDER_SHORT_PARAMS : DOLL_THUNDER_LONG_PARAMS;

    u32 spawnZ = counter.collision_address;
    spawn_linked_temp_attack(counter.actor_type_or_mask, (uintptr_t)counter.ai_data, spawnZ, attackParams, battleObject,
                             (u32 *)&battleObject->AIDataPtr->TempAttackObjectPtr, subStepIndex, &spawnZ);

    SetFlagResult flag = object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, battleObject);

    attackVars->StepTimer = AI_ATTACK_STEP_TIMER_INTRO_WAIT;
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_START;

    return (DollThunderInitResult){flag.collisionData, attackParams, spawnZ};
}

void doll_thunder_attack_init(BattleObject *battleObject, AIAttackVars *attackVars, u32 *collision_address,
                              u32 *collision_data, u32 *spawn_params) {
    DollThunderInitResult result = init_doll_thunder(battleObject, attackVars, *collision_address);
    *collision_address = result.spawnZ;
    *collision_data = (uintptr_t)result.collisionData;
    *spawn_params = result.attackParams;
}

Next dollThunderAttack_init_80EE0DC(void) {
    u32 attackVars = R7;
    DollThunderInitResult result = init_doll_thunder(G(BattleObject, R5), G(AIAttackVars, attackVars), R3);
    R1 = (u32)(uintptr_t)result.collisionData;
    R3 = result.spawnZ;
    R4 = result.attackParams;
    R7 = attackVars;
    RETURN_TO_CALLER();
}

/* ── dollThunderAttack_update_80EE110 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_dollThunderAttack_update_80EE110(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

FrontDirection front_direction_of(BattleObject *obj);
u32 spawn_doll_thunder(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params, BattleObject *parent,
                       u32 damage, u32 extra_vars);

/* dollThunderAttack_update_80EE110: one frame of the doll thunder attack's AI.
 * While the attack is idle, its step timer counts down; when it runs out, the
 * attack fires and the charge phase begins. The charge phase counts down the
 * charge and, when it runs out, sets the hit element. */

enum {
    CHARGE_FRAMES = 15,
    SOUND_DOLL_THUNDER_FIRE = 0x19A,
    /* operands of a compare that leaves the carry set / clear */
    CARRY_SET_MINUEND = 2,
    CARRY_CLEAR_SUBTRAHEND = 0x80000001u
};

/* The values of the last spawn that the attack hands back to its caller. */

static u32 spawn_doll_thunder_with_damage(u32 panel_x, u32 panel_y, u32 element, u32 boost_timers, BattleObject *parent,
                                          u32 damage, u32 extra_vars) {
    u32 spawned = spawn_doll_thunder(panel_x, panel_y, element, 0, boost_timers, parent, damage, extra_vars);
    return spawned;
}

/* Fire the doll thunder: spawn its attack object, then play the sound. */
static DollThunderSpawn doll_thunder_fire(BattleObject *battleObj, AIAttackVars *attackVars) {
    AIData *aiData = battleObj->AIDataPtr;
    BattleObject *tempAttack = aiData->TempAttackObjectPtr;
    tempAttack->CurAnim++;

    attackVars->ChargeCycles = CHARGE_FRAMES;
    attackVars->StepInitialized = AI_STEP_INITIALIZED;

    u32 frontDir = front_direction_of(battleObj).facing_multiplier;
    u32 spawnX = frontDir + battleObj->PanelX;
    u32 spawnY = battleObj->PanelY;
    u32 damage = attackVars->DamageAndExtraDamage + attackVars->AttackBoost;
    u32 boostTimers = attackVars->BoostTimerAndStepIndexes;
    u32 element = attackVars->HitElementFlags;

    u32 spawned =
        spawn_doll_thunder_with_damage(spawnX, spawnY, element, boostTimers, battleObj, damage, (uintptr_t)attackVars);
    /* The sound parameter is the panel row of the spawn. */
    call_PlaySoundEffect_dollThunderAttack_update_80EE110(SOUND_DOLL_THUNDER_FIRE, spawnY);

    return (DollThunderSpawn){spawnX, spawned, boostTimers, damage};
}

/* Charge phase: count the charge down. Once it has run out, the hit element
 * is set (the disassembly stores AttackStep at its own offset). */
static DollThunderResult doll_thunder_charge(AIAttackVars *attackVars) {
    u32 charge = attackVars->ChargeCycles;
    s32 chargeLeft = charge - 1;
    attackVars->ChargeCycles = chargeLeft;

    if (chargeLeft > 0) {
        return (DollThunderResult){chargeLeft, charge, 1};
    }

    attackVars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
    /* Pick compare operands that give exactly that. */
    if (charge != 0) {
        return (DollThunderResult){AI_ATTACK_STEP_NEXT_STEP, CARRY_SET_MINUEND, 1}; /* N=0 Z=0 C=1 V=0 */
    }
    return (DollThunderResult){AI_ATTACK_STEP_NEXT_STEP, 0, CARRY_CLEAR_SUBTRAHEND}; /* N=0 Z=0 C=0 V=0 */
}

/* Run one frame. The spawn values change only on the frame the thunder fires. */
DollThunderOutcome doll_thunder_run(BattleObject *battleObj, AIAttackVars *attackVars, u32 spawnX, u32 spawned,
                                    u32 boostTimers, u32 damage) {
    DollThunderSpawn spawn = {spawnX, spawned, boostTimers, damage};

    if (attackVars->StepInitialized == 0) {
        /* Idle: count down the step timer; fire when it runs out. */
        u32 timer = attackVars->StepTimer;
        s32 timerLeft = timer - 1;
        attackVars->StepTimer = timerLeft;

        if (timerLeft > 0) {
            return (DollThunderOutcome){{timerLeft, timer, 1}, spawn};
        }

        spawn = doll_thunder_fire(battleObj, attackVars);
    }
    DollThunderResult status = doll_thunder_charge(attackVars);
    return (DollThunderOutcome){status, spawn};
}

Next dollThunderAttack_update_80EE110(void) {
    u32 object = R5;
    DollThunderOutcome res = doll_thunder_run(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3, R4, R6);
    R1 = res.spawn.spawn_x;
    R3 = res.spawn.spawned;
    R4 = res.spawn.boost_timers;
    R5 = object;
    R6 = res.spawn.damage;
    RETURN_TO_CALLER();
}

/* ── dollThunderAttack_exit_80EE162 ── */
enum { DOLL_THUNDER_EXIT_DELAY = 6 /* frames to wait before leaving the attack */ };

/* Last step of Doll Thunder: put the doll back to the animation before, wait, let go of it and leave the attack state.
 * LAST_VALUE and AI_DATA get the animation number, and what the end of the attack leaves behind. */
void doll_thunder_attack_exit(BattleObject *obj, AIAttackVars *attack, u32 *last_value, u32 *ai_data) {
    if (attack->StepInitialized == 0) {
        BattleObject *doll = obj->AIDataPtr->TempAttackObjectPtr;
        *last_value = doll->CurAnim - 1;
        doll->CurAnim = *last_value;
        attack->StepTimer = DOLL_THUNDER_EXIT_DELAY;
        attack->StepInitialized = AI_STEP_INITIALIZED;
    }
    s32 frames_left = attack->StepTimer - 1;
    attack->StepTimer = frames_left;
    if (frames_left < 0) {
        obj->RelatedObject1Ptr = NULL;
        obj->AIDataPtr->TempAttackObjectPtr = NULL;
        ExitAttackResult exit = exit_attack_state_object_exitAttackState(obj);
        *last_value = exit.ai_or_collision_data;
        *ai_data = (*ai_data & exit.keep_mask) | exit.ai_data;
    }
}

/* dollThunderAttack_exit_80EE162(r5 = battle object, r7 = attack vars) -> r1, r3 */
Next dollThunderAttack_exit_80EE162(void) {
    doll_thunder_attack_exit(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3);
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchMeleeOrEndDelay_80EE192 ── */
MeleeRegs run_melee_attack(BattleObject *obj, AIAttackVars *vars, MeleeRegs regs);
void ai_attackEndDelay_step(BattleObject *battleObj, AIAttackVars *attackVars);

/* Byte offsets of the melee attack steps in the handler table. */
enum { STEP_MELEE_ATTACK = 0, STEP_END_DELAY = 4 };

/* Run the current step of an AI melee attack: either the attack itself
 * (battle_aiRunMeleeAttack) or the delay that ends it (ai_attackEndDelay).
 * Returns the handler address and the carried value, as updated by the attack step. */
static MeleeRegs run_melee_attack_step(BattleObject *battleObj, AIAttackVars *attackVars, u32 carriedValue) {
    /* The byte is a ready-made offset into the word table. */
    u32 stepOffset = attackVars->AttackStep;
    u32 handler = off_80EE1A4[stepOffset / sizeof(*off_80EE1A4)];
    MeleeRegs result = {handler, carriedValue};

    switch (stepOffset) {
    case STEP_MELEE_ATTACK:
        result = run_melee_attack(battleObj, attackVars, result);
        break;
    case STEP_END_DELAY:
        ai_attackEndDelay_step(battleObj, attackVars);
        break;
    default:
        /* The table has only these two steps. */
        break;
    }
    return result;
}

/* aiAttack_dispatchMeleeOrEndDelay_80EE192(r5 = battle object, r7 = AI attack vars) -> r1, r3 */
Next aiAttack_dispatchMeleeOrEndDelay_80EE192(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    MeleeRegs regs = run_melee_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), R3);
    R1 = regs.last_value;
    R3 = regs.height_or_element;
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_aiRunMeleeAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
/* generated wrapper: object_setAnimation calls its typed function set_object_animation_object_setAnimation directly (C values, no guest registers) */
static inline void call_object_setAnimation_battle_aiRunMeleeAttack(u32 animation, BattleObject *object) {
    set_object_animation_object_setAnimation(object, animation);
}

CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

NaviIdResult resolve_navi_id_from_actor(BattleObject *battleObj);
/* generated wrapper: battle_getNaviIdFromActor calls its typed function resolve_navi_id_from_actor directly (C values, no guest registers) */
static inline u32 call_battle_getNaviIdFromActor_battle_aiRunMeleeAttack(BattleObject *battleObj) {
    return resolve_navi_id_from_actor(battleObj).naviId;
}

SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_battle_aiRunMeleeAttack(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battle_aiRunMeleeAttack(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_battle_aiRunMeleeAttack;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_battle_aiRunMeleeAttack
call_object_getCoordinatesForPanels_battle_aiRunMeleeAttack(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_battle_aiRunMeleeAttack){result.x, result.y};
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_aiRunMeleeAttack(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

SpawnObject49Outcome spawn_object49(u32 panel_x, u32 panel_y, u32 alliance, u32 spawn_z, u32 spawn_params, u32 damage,
                                    u8 *spawned_flag, BattleObject *owner);

enum {
    MELEE_ANIMATION = 5,
    MELEE_SOUND = 0x11F,
    MELEE_WINDUP_FRAMES = 0x15,
    MELEE_STRIKE_TIMER = 0xC, /* step timer value on which the hit lands */
    MELEE_DONE = 4,
    MELEE_HITBOX_TIMER = 10,
    MELEE_HEIGHT = 0x100000,
    MELEE_HITBOX_PARAMS = 0x1205FF04,
    MELEE_HITBOX_TYPE = 0x49,
    TEMP_ATTACK_PARAMS_BASE_TIER = 0x2A,   /* temporary attack, lowest AI variant */
    TEMP_ATTACK_PARAMS_HIGHER_TIER = 0x33, /* temporary attack, any other AI variant */
    SWING_EFFECT_PARAMS = 0x44,
    STRIKE_OBJECT_PARAMS = 0x80,
    STRIKE_FIRST_ROW = 1,
    STRIKE_LAST_ROW = 3,
    OBJECT_LIST_NODE_SIZE = 0x10 /* list links stored just ahead of each object */
};

/* First frame: start the swing animation and sound, and spawn the attack's visuals. */
static MeleeRegs start_melee_swing(BattleObject *obj, AIAttackVars *vars, u32 previous_collision_address) {
    call_object_setAnimation_battle_aiRunMeleeAttack(MELEE_ANIMATION, obj);
    CounterResult counter = reset_counter_time(obj, previous_collision_address);
    play_sound_effect(MELEE_SOUND, (uintptr_t)counter.ai_data);

    /* temporary attack object, chosen by navi and AI difficulty */
    u32 naviBits = call_battle_getNaviIdFromActor_battle_aiRunMeleeAttack(obj) << 8;
    u32 difficulty = vars->AttackVariant;
    u32 attackKind = (difficulty == 0 ? TEMP_ATTACK_PARAMS_BASE_TIER : TEMP_ATTACK_PARAMS_HIGHER_TIER) + naviBits;
    u32 attackZ = counter.collision_address;
    spawn_linked_temp_attack(difficulty, (uintptr_t)counter.ai_data, attackZ, attackKind, obj,
                             (u32 *)&obj->RelatedObject1Ptr, naviBits, &attackZ);

    call_object_setFlag1_battle_aiRunMeleeAttack(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, obj);

    /* swing effect on the user's panel, mirrored with the user */
    u32 effectKind = (call_object_getFlip_battle_aiRunMeleeAttack(obj) << 8) + SWING_EFFECT_PARAMS;
    u32 panelX = obj->PanelX;
    u32 panelY = obj->PanelY;
    call_object_getCoordinatesForPanels_result_battle_aiRunMeleeAttack pos =
        call_object_getCoordinatesForPanels_battle_aiRunMeleeAttack(panelX, panelY);
    spawn_effect_object_0(pos.x, pos.y, MELEE_HEIGHT, effectKind);

    vars->StepTimer = MELEE_WINDUP_FRAMES;
    vars->StepInitialized = AI_STEP_INITIALIZED;

    /* the caller receives the user's object list node (the effect is linked in next to it) and the effect height */
    return (MeleeRegs){(uintptr_t)obj - OBJECT_LIST_NODE_SIZE, MELEE_HEIGHT};
}

/* Strike frame: put the hitbox on the panel in front and spawn effects for rows 1-3. */
static MeleeRegs strike_melee(BattleObject *obj, AIAttackVars *vars) {
    u32 frontX = call_object_getFrontDirection_battle_aiRunMeleeAttack(obj) + obj->PanelX;
    u32 panelY = obj->PanelY;
    u32 element = vars->HitElementFlags;
    u32 damage = vars->DamageAndExtraDamage + vars->AttackBoost;

    CollisionRegionResult region = spawn_collision_region_impl(frontX, panelY, element, MELEE_HEIGHT,
                                                               MELEE_HITBOX_PARAMS, obj, damage, MELEE_HITBOX_TYPE);
    region.object->Timer = MELEE_HITBOX_TIMER;

    u32 columnX = call_object_getFrontDirection_battle_aiRunMeleeAttack(obj) + obj->PanelX;
    u32 alliance = obj->AllianceAndDirectionFlip;
    u32 row;
    for (row = STRIKE_FIRST_ROW; row <= STRIKE_LAST_ROW; row++) {
        spawn_object49(columnX, row, alliance, region.element, STRIKE_OBJECT_PARAMS, 0, NULL, obj);
    }

    /* the caller receives the row past the last one and the region's element */
    return (MeleeRegs){row, region.element};
}

/* One frame of an AI navi's melee attack. */
MeleeRegs run_melee_attack(BattleObject *obj, AIAttackVars *vars, MeleeRegs regs) {
    /* StepInitialized is zero until the swing has been set up */
    if (vars->StepInitialized == 0) {
        regs = start_melee_swing(obj, vars, regs.height_or_element);
    }

    if (vars->StepTimer == MELEE_STRIKE_TIMER) {
        regs = strike_melee(obj, vars);
    }

    u32 timer = vars->StepTimer;
    vars->StepTimer = timer - 1;
    if (timer == 0) { /* counted past zero: the attack is over */
        vars->StepAndInitFlag = MELEE_DONE;
    }

    return regs;
}

/* battle_aiRunMeleeAttack(r5 = battle object, r7 = AI attack vars) -> r1, r3 */
Next battle_aiRunMeleeAttack(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    MeleeRegs regs = run_melee_attack(G(BattleObject, R5), G(AIAttackVars, R7), (MeleeRegs){R1, R3});
    R1 = regs.last_value;
    R3 = regs.height_or_element;
    R4 = savedR4, R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── ai_attackEndDelay ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Keep mask that leaves every bit of the values held before as it was. */
#define KEEP_ALL_BITS 0xFFFFFFFFu

/* Counts down the attack-end delay. When the timer runs out, detaches the
 * attack object from the battle object and leaves the attack state.
 * Returns what leaving the attack state hands back; while still waiting, the
 * result carries the given value through and marks the other values as kept. */
static ExitAttackResult count_down_attack_end_delay(BattleObject *battleObj, AIAttackVars *attackVars,
                                                    u32 carriedValue) {
    /* carried value, carry, keep mask, object flags, AI data */
    ExitAttackResult result = {carriedValue, 0, KEEP_ALL_BITS, 0, 0};

    /* First tick of a new attack: start the delay and mark the element as set. */
    if (attackVars->StepInitialized == 0) {
        attackVars->StepTimer = AI_ATTACK_STEP_TIMER_SETTLE_DELAY;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Count the timer down: keep waiting while the result is non-negative,
     * exit once it goes below zero. */
    s32 timer = attackVars->StepTimer - 1;
    attackVars->StepTimer = timer;
    if (timer >= 0) {
        return result;
    }

    /* Timer expired: clear the object links and leave the attack state. */
    battleObj->RelatedObject1Ptr = NULL;
    AIData *aiData = battleObj->AIDataPtr;
    aiData->TempAttackObjectPtr = NULL;
    return exit_attack_state_object_exitAttackState(battleObj);
}

/* ai_attackEndDelay: 080EE274-080EE2A0.
 * One tick of the attack-end delay, for callers that need nothing back.
 * The second argument plays no part in it. */
void ai_attackEndDelay_step(BattleObject *battleObj, AIAttackVars *attackVars) {
    count_down_attack_end_delay(battleObj, attackVars, 0);
}

/* ai_attackEndDelay(r5 = battle object, r7 = attack vars) -> r1, r3 */
Next ai_attackEndDelay(void) {
    ExitAttackResult result = count_down_attack_end_delay(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    R1 = result.ai_or_collision_data;
    R3 = (R3 & result.keep_mask) | result.ai_data;
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchChargeShotPhase_80EE2A0 ── */
ExitAttackResult clear_temp_attack_object(BattleObject *object);
void init_ai_attack_vars_initAiAttackVars(AIAttackVars *attack_vars);
ChargeShotUpdateResult run_charge_shot(u32 spawn_y, u32 spawn_z, BattleObject *battle_obj, AIAttackVars *attack_vars);

/* Steps of the charge shot: byte offsets into the handler table */
enum { CHARGE_SHOT_SETUP = 0, CHARGE_SHOT_CHARGE = 4, CHARGE_SHOT_TEARDOWN = 8 };

/* Run the current step of a charge shot attack. LAST_VALUE and LAST_ADDRESS get what the handler leaves. */
static void run_charge_shot_attack_step(BattleObject *object, AIAttackVars *attack, u32 *last_value,
                                        u32 *last_address) {
    u32 step = attack->AttackStep;
    *last_value = off_80EE2B4[step / sizeof(*off_80EE2B4)];
    switch (step) {
    case CHARGE_SHOT_SETUP:
        init_ai_attack_vars_initAiAttackVars(attack);
        break;
    case CHARGE_SHOT_CHARGE: {
        ChargeShotUpdateResult charge = run_charge_shot(*last_value, *last_address, object, attack);
        *last_value = charge.spawn_y;
        *last_address = charge.spawn_z;
        break;
    }
    case CHARGE_SHOT_TEARDOWN: {
        ExitAttackResult result = clear_temp_attack_object(object);
        *last_value = result.ai_or_collision_data;
        *last_address = (*last_address & result.keep_mask) | result.ai_data;
        break;
    }
    default: /* past the end of the table */
        break;
    }
}

/* aiAttack_dispatchChargeShotPhase_80EE2A0(r5 = battle object, r7 = attack vars) -> r1, r3 */
Next aiAttack_dispatchChargeShotPhase_80EE2A0(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    run_charge_shot_attack_step(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3);
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── initAiAttackVars ── */
/* Reset the AI attack variables before a new attack: one charge cycle, cleared scratch value, hit
 * element 4. */
void init_ai_attack_vars_initAiAttackVars(AIAttackVars *attack_vars) {
    const u32 hit_element = 4;

    attack_vars->ChargeCycles = 1;
    attack_vars->ScratchVarWord = 0;
    attack_vars->StepAndInitFlag = hit_element;
}

Next initAiAttackVars(void) {
    init_ai_attack_vars_initAiAttackVars(G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── ai_chargeShotUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
/* generated wrapper: object_setAnimation calls its typed function set_object_animation_object_setAnimation directly (C values, no guest registers) */
static inline void call_object_setAnimation_ai_chargeShotUpdate(u32 animation, BattleObject *object) {
    set_object_animation_object_setAnimation(object, animation);
}

CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline u32 call_object_setFlag1_ai_chargeShotUpdate(u32 flagBits, BattleObject *object) {
    SetFlagResult result = object_set_flag1(flagBits, object);
    return (u32)(uintptr_t)result.collisionData;
}

ChargeShotSpawnResult spawn_object_85(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                      BattleObject *owner, u32 damageCounterDisabler);

enum {
    CHARGE_SHOT_ANIMATION = 0xC,
    CHARGE_SHOT_SOUND = 0xC7,
    SHOT_SPAWN_STEP_TIMER = 0x12, /* step timer value at which the shot object appears */
    SHOT_SPAWN_ELEMENT = 0,
    SHOT_SPAWN_PARAMS = 0
};

/* The two values one charge-shot step hands back to its caller. */

/* Advance one charge-shot step on the battle object and its AI attack vars.
 * spawn_y and spawn_z go to the shot spawn; the calls made along the way replace them. */
ChargeShotUpdateResult run_charge_shot(u32 spawn_y, u32 spawn_z, BattleObject *battle_obj, AIAttackVars *attack_vars) {
    /* First step of a new charge: start the animation, sound and flag. */
    if (attack_vars->StepInitialized == 0) {
        call_object_setAnimation_ai_chargeShotUpdate(CHARGE_SHOT_ANIMATION, battle_obj);
        CounterResult counter = reset_counter_time(battle_obj, spawn_z);
        spawn_z = counter.collision_address;
        play_sound_effect(CHARGE_SHOT_SOUND, (uintptr_t)counter.ai_data);
        spawn_y = call_object_setFlag1_ai_chargeShotUpdate(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, battle_obj);
        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_WINDUP_WAIT;
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Partway through the wind-up, spawn the shot with the boosted damage. */
    if (attack_vars->StepTimer == SHOT_SPAWN_STEP_TIMER) {
        u32 attack_boost = attack_vars->AttackBoost;
        u32 damage = attack_vars->DamageAndExtraDamage + attack_boost;
        ChargeShotSpawnResult shot =
            spawn_object_85(attack_boost, spawn_y, SHOT_SPAWN_ELEMENT, spawn_z, SHOT_SPAWN_PARAMS, battle_obj, damage);
        spawn_y = shot.panelXOrInitResult;
        spawn_z = shot.element;
    }

    /* Count the step timer down. When it runs out, count down the charge cycles. */
    if (attack_vars->StepTimer-- == 0) {
        if (attack_vars->ChargeCycles-- <= 1) {
            /* Last cycle: move the attack on to its next step. */
            attack_vars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
        } else {
            /* Cycles remain: unlink the related objects and restart the charge. */
            battle_obj->RelatedObject1Ptr = NULL;
            AIData *ai_data = battle_obj->AIDataPtr;
            ai_data->TempAttackObjectPtr = NULL;
            spawn_y = (uintptr_t)ai_data;
            attack_vars->StepInitialized = 0;
        }
    }

    return (ChargeShotUpdateResult){spawn_y, spawn_z};
}

ai_charge_result charge_shot_update(u32 spawn_y, u32 spawn_z, u32 ai_data, BattleObject *battle_obj, u32 ai_state,
                                    AIAttackVars *attack_vars) {
    ChargeShotUpdateResult result = run_charge_shot(spawn_y, spawn_z, battle_obj, attack_vars);
    return (ai_charge_result){result.spawn_y, ai_data, ai_state, (uintptr_t)attack_vars};
}

Next ai_chargeShotUpdate(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, attack_vars = R7;
    ChargeShotUpdateResult result = run_charge_shot(R1, R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = result.spawn_y;
    R3 = result.spawn_z;
    R4 = saved_r4, R5 = object, R6 = saved_r6, R7 = attack_vars; /* the original keeps these */
    RETURN_TO_CALLER();
}

/* ── battle_clearTempAttackObject ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Forget the temporary attack object a battle object was using, then leave the
 * attack state. Returns what leaving the attack state reports. */
ExitAttackResult clear_temp_attack_object(BattleObject *object) {
    object->RelatedObject1Ptr = NULL;

    AIData *ai_data = object->AIDataPtr;
    ai_data->TempAttackObjectPtr = NULL;

    return exit_attack_state_object_exitAttackState(object);
}

Next battle_clearTempAttackObject(void) {
    ExitAttackResult result = clear_temp_attack_object(G(BattleObject, R5));
    R1 = result.ai_or_collision_data;
    R3 = (R3 & result.keep_mask) | result.ai_data;
    RETURN_TO_CALLER();
}

/* ── aiAttack_dispatchIllusionOrChargeStep_80EE34A ── */
/*
 * aiAttack_dispatchIllusionOrChargeStep_80EE34A: Proposed name: aiAttack_dispatchIllusionOrChargeStep_80EE34A.
 * Dispatches the current AI attack step for the AttackStep byte across five steps: illusion spawn (0), charge
 * shot setup (4), the charge and fire tick (8), the panel move commit (0xC), and waiting for attack object
 * expiry (0x10).
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080EE34A-080EE370
 * THUMB, bn6f asm31.s:127210). Contract: inputs nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr; outputs nz c v
 * r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is aiAttack_dispatchIllusionOrChargeStep_80EE34A_typed) */
static Next L_aiAttack_dispatchIllusionOrChargeStep_80EE34A(void) {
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
L_080EE34A:;
    /* 080EE34A: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080EE34C: ldr r1, off_80EE358 // =off_80EE35C */
    r1 = A_off_80EE35C;
    /* 080EE34E: ldrb r0, [r7,#oAIAttackVars_HitElement] */
    r0 = LD8(r7);
    /* 080EE350: ldr r1, [r1,r0] */
    r1 = LD32(r1 + r0);
    /* 080EE352: mov lr, pc */
    lr = 0x80EE356;
    /* 080EE354: bx r1 */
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
        if (__builtin_expect(cpu.ret != (u32)0x80EE356, 0)) {
            RET_MISMATCH(0x80EE356);
        }
    }
    /* 080EE356: pop {pc} */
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
static u32 aiAttack_dispatchIllusionOrChargeStep_80EE34A_typed(u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8,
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
    run(L_aiAttack_dispatchIllusionOrChargeStep_80EE34A);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_dispatchIllusionOrChargeStep_80EE34A(r2 = a2, r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7, r8 = a8,
 * r9 = a9, r11 = a11, r12 = a12, flag nz = flag_nz, flag c = flag_c, flag v = flag_v) -> r0. The other results
 * its contract lists (nz c v r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the
 * lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_dispatchIllusionOrChargeStep_80EE34A(void) {
    R0 = aiAttack_dispatchIllusionOrChargeStep_80EE34A_typed(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12, cpu.nz, cpu.c,
                                                             cpu.v);
    return DONE;
}

/* ── ai_spawnIllusionOnPanel ── */
/*
 * ai_spawnIllusionOnPanel: AI attack step: stores AttackStep=4, gates on object_isFlagMask1040Clear and AttackBoost2, reserves
 * a panel, and on success spawns an illusion via spawnIllusionObject_80E33FA then moves the actor onto that
 * illusion's panel; on failure it plays animation 4 and overwrites AttackStep with 0xC.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080EE370-080EE3F0
 * THUMB, bn6f asm31.s:127233). Contract: inputs r5 r7 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_spawnIllusionOnPanel_typed) */
static Next L_ai_spawnIllusionOnPanel(void) {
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
L_080EE370:;
    /* 080EE370: push {r4,r6,lr} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, lr);
    }
    /* 080EE372: mov r0, #4 */
    r0 = 4;
    /* 080EE374: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
    /* 080EE376: ldrb r4, [r7,#oAIAttackVars_AttackBoost2] */
    r4 = LD8(r7 + oAIAttackVars_AttackBoost2);
    /* 080EE378: tst r4, r4 */
    nz = r4 & r4;
    /* 080EE37A: beq locret_80EE3DC */
    if (COND_EQ) {
        goto L_080EE3DC;
    }
    /* 080EE37C: bl object_isFlagMask1040Clear */
    {
        R4 = r4;
        SYNC_SNAP(R2, R3, R5, R6, R7) LR = (u32)0x80EE380 | 1u;
        CALL_LEAF(object_isFlagMask1040Clear, 0x80EE380);
        SYNC_CHECK(0x80EE380, R2, R3, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80EE380);
    }
    /* 080EE380: tst r0, r0 */
    nz = r0 & r0;
    /* 080EE382: beq locret_80EE3DC */
    if (COND_EQ) {
        goto L_080EE3DC;
    }
    /* 080EE384: mov r0, #OBJECT_FLAGS_CANNOT_SLIDE */
    r0 = OBJECT_FLAGS_CANNOT_SLIDE;
    /* 080EE386: bl object_setFlag1 // (int a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x80EE38A | 1u;
        CALL_LEAF(object_setFlag1, 0x80EE38A);
        SYNC_CHECK(0x80EE38A, R3, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80EE38A);
    }
    /* 080EE38A: ldrb r0, [r5,#oBattleObject_PanelX] */
    r0 = LD8(r5 + oBattleObject_PanelX);
    /* 080EE38C: strb r0, [r5,#oBattleObject_FuturePanelX] */
    ST8(r5 + oBattleObject_FuturePanelX, r0);
    /* 080EE38E: ldrb r1, [r5,#oBattleObject_PanelY] */
    r1 = LD8(r5 + oBattleObject_PanelY);
    /* 080EE390: strb r1, [r5,#oBattleObject_FuturePanelY] */
    ST8(r5 + oBattleObject_FuturePanelY, r1);
    /* 080EE392: bl object_reservePanel */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80EE396 | 1u;
        CALL_LEAF(object_reservePanel, 0x80EE396);
        SYNC_CHECK(0x80EE396, R4, R5, R6, R7);
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80EE396);
    }
    /* 080EE396: bl battleObject_findPanelTwoAhead_8015B00 */
    {
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x80EE39A | 1u;
        CALL_LEAF(battleObject_findPanelTwoAhead_8015B00, 0x80EE39A);
        SYNC_CHECK(0x80EE39A, R4, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80EE39A);
    }
    /* 080EE39A: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080EE3D2;
    }
    /* 080EE39C: beq loc_80EE3D2 */
    /* 080EE39E: push {r0,r1,r4,r7} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, r4);
        ST32(a + 12, r7);
    }
    /* 080EE3A0: bl object_getFlip // () -> int */
    {
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x80EE3A4 | 1u;
        CALL_LEAF(object_getFlip, 0x80EE3A4);
        SYNC_CHECK(0x80EE3A4, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80EE3A4);
    }
    /* 080EE3A4: mov r4, r0 */
    r4 = ADDS(r0, 0);
    /* 080EE3A6: lsl r4, r4, #8 */
    {
        u32 t = (r4 << 8);
        c = ((r4 >> 24) & 1);
        r4 = t;
    }
    /* 080EE3A8: mov r0, #0 */
    r0 = 0;
    /* 080EE3AA: bl battleObject_runEmptyNameHook_800F2AA */
    {
        SYNC_SNAP(R0, R2, R3, R4, R5, R6) LR = (u32)0x80EE3AE | 1u;
        CALL_LEAF(battleObject_runEmptyNameHook_800F2AA, 0x80EE3AE);
        SYNC_CHECK(0x80EE3AE, R0, R2, R3, R4, R5, R6);
        lr = LR;
        RET_ASSERT(0x80EE3AE);
    }
    /* 080EE3AE: add r4, r4, r0 */
    r4 = r4 + r0;
    /* 080EE3B0: lsl r4, r4, #0x10 */
    r4 = (r4 << 16);
    /* 080EE3B2: add r4, #0xff */
    r4 = r4 + 0xFF;
    /* 080EE3B4: mov r0, #0x34 */
    r0 = 0x34;
    /* 080EE3B6: add r0, r0, r5 */
    r0 = r0 + r5;
    /* 080EE3B8: ldmia r0!, {r1-r3} */
    {
        u32 a = r0;
        r1 = LD32(a);
        r2 = LD32(a + 4);
        r3 = LD32(a + 8);
        r0 = a + 12;
    }
    /* 080EE3BA: ldr r6, dword_80EE3E8 // =0xffe0 */
    r6 = 0xFFE0;
    /* 080EE3BC: ldr r7, dword_80EE3EC // =0x1010014 */
    r7 = 0x1010014;
    /* 080EE3BE: bl spawnIllusionObject_80E33FA */
    {
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R5) LR = (u32)0x80EE3C2 | 1u;
        CALL_LEAF(spawnIllusionObject_80E33FA, 0x80EE3C2);
        SYNC_CHECK(0x80EE3C2, R5);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80EE3C2);
    }
    /* 080EE3C2: pop {r0,r1,r4,r7} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        r4 = LD32(a + 8);
        r7 = LD32(a + 12);
        SP = a + 16;
    }
    /* 080EE3C4: strb r0, [r5,#oBattleObject_PanelX] */
    ST8(r5 + oBattleObject_PanelX, r0);
    /* 080EE3C6: strb r1, [r5,#oBattleObject_PanelY] */
    ST8(r5 + oBattleObject_PanelY, r1);
    /* 080EE3C8: bl object_setCoordinatesFromPanels // () -> void */
    {
        SYNC_SNAP(R3, R4, R5, R6, R7) LR = (u32)0x80EE3CC | 1u;
        CALL_LEAF(object_setCoordinatesFromPanels, 0x80EE3CC);
        SYNC_CHECK(0x80EE3CC, R3, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80EE3CC);
    }
    /* 080EE3CC: bl object_updateCollisionPanels */
    {
        R4 = r4;
        SYNC_SNAP(R5, R6, R7) LR = (u32)0x80EE3D0 | 1u;
        CALL_LEAF(object_updateCollisionPanels, 0x80EE3D0);
        SYNC_CHECK(0x80EE3D0, R5, R6, R7);
        r0 = R0;
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        nz = cpu.nz;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80EE3D0);
    }
    /* 080EE3D0: b locret_80EE3DC */
    goto L_080EE3DC;
L_080EE3D2:;
    /* 080EE3D2: mov r0, #4 */
    r0 = 4;
    /* 080EE3D4: bl object_setAnimation */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x80EE3D8 | 1u;
        CALL_LEAF(object_setAnimation, 0x80EE3D8);
        SYNC_CHECK(0x80EE3D8, R2, R3, R4, R5, R6, R7);
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80EE3D8);
    }
    /* 080EE3D8: mov r0, #0xc */
    r0 = 0xC;
    nz = r0;
    /* 080EE3DA: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
L_080EE3DC:;
    /* 080EE3DC: pop {r4,r6,pc} */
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
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_spawnIllusionOnPanel_typed(u32 battle_object, u32 ai_attack_vars) {
    R5 = battle_object;
    R7 = ai_attack_vars;
    u32 return_address = LR;
    run(L_ai_spawnIllusionOnPanel);
    LR = return_address;
    return R0;
}

/*
 * ai_spawnIllusionOnPanel(r5 = battle_object, r7 = ai_attack_vars) -> r0. The other results its contract lists
 * (nz c v r1 r2 r3 r4 r5 r6 r7 lr) stay in the guest registers as the lifted body leaves them. The lifted body
 * has set cpu.ret, so the adapter returns DONE.
 */
Next ai_spawnIllusionOnPanel(void) {
    R0 = ai_spawnIllusionOnPanel_typed(R5, R7);
    return DONE;
}

/* ── ai_initChargeShotVars ── */
/*
 * ai_initChargeShotVars: Initializes oAIAttackVars charge-shot fields: sets 1 charge cycle (2 for Falzar tier
 * 0xb), zeroes ScratchVar, and writes AttackStep=8.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080EE3F0-080EE406
 * THUMB, bn6f asm31.s:127293). Contract: inputs r7 lr; outputs nz c v r0 r1.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is ai_initChargeShotVars_typed) */
static Next L_ai_initChargeShotVars(void) {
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
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080EE3F0:;
    /* 080EE3F0: mov r0, #1 */
    r0 = 1;
    /* 080EE3F2: ldrb r1, [r7,#oAIAttackVars_AttackVariant] */
    r1 = LD8(r7 + oAIAttackVars_AttackVariant);
    /* 080EE3F4: cmp r1, #0xb */
    nz = SUBS(r1, 0xB);
    /* 080EE3F6: bne loc_80EE3FA */
    if (COND_NE) {
        goto L_080EE3FA;
    }
    /* 080EE3F8: mov r0, #2 */
    r0 = 2;
L_080EE3FA:;
    /* 080EE3FA: strh r0, [r7,#oAIAttackVars_ChargeCycles] */
    ST16(r7 + oAIAttackVars_ChargeCycles, r0);
    /* 080EE3FC: mov r0, #0 */
    r0 = 0;
    /* 080EE3FE: str r0, [r7,#oAIAttackVars_ScratchVar] */
    ST32(r7 + oAIAttackVars_ScratchVar, r0);
    /* 080EE400: mov r0, #8 */
    r0 = 8;
    nz = r0;
    /* 080EE402: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
    /* 080EE404: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r7, the
 * result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 ai_initChargeShotVars_typed(u32 ai_attack_state) {
    R7 = ai_attack_state;
    u32 return_address = LR;
    run(L_ai_initChargeShotVars);
    LR = return_address;
    return R0;
}

/*
 * ai_initChargeShotVars(r7 = ai_attack_state) -> r0. The other results its contract lists (nz c v r1) stay in
 * the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next ai_initChargeShotVars(void) {
    R0 = ai_initChargeShotVars_typed(R7);
    return DONE;
}

/* ── aiAttack_timedSpawnCycleStep_80EE406 ── */
/*
 * aiAttack_timedSpawnCycleStep_80EE406: Proposed name: aiAttack_chargeAndFireTick_80EE406. Runs one frame of an enemy charge attack:
 * starts the charge animation and sound, then fires the elemental attack on the panel in front after a timed
 * delay and counts down the charge cycles.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080EE406-080EE50C
 * THUMB, bn6f asm31.s:127311). Contract: inputs r3 r4 r5 r6 r7 r10 lr; outputs nz c v r0 r1 r2 r3 r4 r5 r6 r7
 * r8 r9 r10 r11 r12 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80EE406_typed) */
static Next L_aiAttack_timedSpawnCycleStep_80EE406(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R3 = r3;                                                                                                       \
        R4 = r4;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
        R8 = r8;                                                                                                       \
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
        r8 = R8;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r8 = R8, lr = LR, nz = cpu.nz,
        c = cpu.c, v = cpu.v;
L_080EE406:;
    /* 080EE406: push {r4,r6,r7,lr} */
    {
        u32 a = SP - 16;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r6);
        ST32(a + 8, r7);
        ST32(a + 12, lr);
    }
    /* 080EE408: ldrb r0, [r7,#oAIAttackVars_AttackElement] */
    r0 = LD8(r7 + oAIAttackVars_AttackElement);
    /* 080EE40A: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_080EE484;
    }
    /* 080EE40C: bne loc_80EE484 */
    /* 080EE40E: mov r0, #5 */
    r0 = 5;
    /* 080EE410: ldrb r1, [r7,#oAIAttackVars_AttackVariant] */
    r1 = LD8(r7 + oAIAttackVars_AttackVariant);
    /* 080EE412: cmp r1, #0x10 */
    nz = SUBS(r1, 0x10);
    /* 080EE414: beq loc_80EE41A */
    if (COND_EQ) {
        goto L_080EE41A;
    }
    /* 080EE416: cmp r1, #0x11 */
    nz = SUBS(r1, 0x11);
    /* 080EE418: bne loc_80EE41C */
    if (COND_NE) {
        goto L_080EE41C;
    }
L_080EE41A:;
    /* 080EE41A: mov r0, #0xc */
    r0 = 0xC;
L_080EE41C:;
    /* 080EE41C: bl object_setAnimation */
    {
        R0 = r0;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x80EE420 | 1u;
        CALL_LEAF(object_setAnimation, 0x80EE420);
        SYNC_CHECK(0x80EE420, R2, R3, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80EE420);
    }
    /* 080EE420: bl battle_RunObjectActorEndHandler_8011450 */
    {
        LR = (u32)0x80EE424 | 1u;
        CALL_LEAF(battle_RunObjectActorEndHandler_8011450, 0x80EE424);
        r3 = R3;
        r4 = R4;
        r5 = R5;
        r6 = R6;
        r7 = R7;
        r8 = R8;
        lr = LR;
        RET_ASSERT(0x80EE424);
    }
    /* 080EE424: bl object_setDefaultCounterTime */
    {
        SYNC_SNAP(R4, R5, R6, R7, R8) LR = (u32)0x80EE428 | 1u;
        CALL_LEAF(object_setDefaultCounterTime, 0x80EE428);
        SYNC_CHECK(0x80EE428, R4, R5, R6, R7, R8);
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80EE428);
    }
    /* 080EE428: mov r0, #0xb0 */
    r0 = 0xB0;
    /* 080EE42A: ldrb r1, [r7,#oAIAttackVars_AttackVariant] */
    r1 = LD8(r7 + oAIAttackVars_AttackVariant);
    /* 080EE42C: cmp r1, #5 */
    if (r1 == 5) {
        goto L_080EE43C;
    }
    /* 080EE42E: beq loc_80EE43C */
    /* 080EE430: cmp r1, #0xb */
    if (r1 == 0xB) {
        goto L_080EE43C;
    }
    /* 080EE432: beq loc_80EE43C */
    /* 080EE434: cmp r1, #0x12 */
    if (r1 == 0x12) {
        goto L_080EE43C;
    }
    /* 080EE436: beq loc_80EE43C */
    /* 080EE438: cmp r1, #6 */
    if (r1 != 6) {
        goto L_080EE43E;
    }
    /* 080EE43A: bne loc_80EE43E */
L_080EE43C:;
    /* 080EE43C: mov r0, #0xce */
    r0 = 0xCE;
L_080EE43E:;
    /* 080EE43E: bl PlaySoundEffect */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x80EE442 | 1u;
        CALL_LEAF(PlaySoundEffect, 0x80EE442);
        SYNC_CHECK(0x80EE442, R2, R3, R4, R5, R6, R7);
        lr = LR;
        RET_ASSERT(0x80EE442);
    }
    /* 080EE442: ldrb r0, [r7,#oAIAttackVars_AttackVariant] */
    r0 = LD8(r7 + oAIAttackVars_AttackVariant);
    /* 080EE444: cmp r0, #0x10 */
    nz = SUBS(r0, 0x10);
    /* 080EE446: beq loc_80EE474 */
    if (COND_EQ) {
        goto L_080EE474;
    }
    /* 080EE448: cmp r1, #0x11 */
    nz = SUBS(r1, 0x11);
    /* 080EE44A: beq loc_80EE474 */
    if (COND_EQ) {
        goto L_080EE474;
    }
    /* 080EE44C: cmp r0, #0x12 */
    if (r0 != 0x12) {
        goto L_080EE452;
    }
    /* 080EE44E: bne loc_80EE452 */
    /* 080EE450: mov r0, #0xb */
    r0 = 0xB;
L_080EE452:;
    /* 080EE452: push {r7} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, r7);
    }
    /* 080EE454: bl battle_getSpecialActorSlotIfAiMatches_80EBB78 */
    {
        SYNC_SNAP(R3, R4, R5, R6, R7, R8) LR = (u32)0x80EE458 | 1u;
        CALL_LEAF(battle_getSpecialActorSlotIfAiMatches_80EBB78, 0x80EE458);
        SYNC_CHECK(0x80EE458, R3, R4, R5, R6, R7, R8);
        r0 = R0;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80EE458);
    }
    /* 080EE458: mov r4, r0 */
    r4 = r0;
    /* 080EE45A: lsl r4, r4, #0x10 */
    r4 = (r4 << 16);
    /* 080EE45C: bl battle_getNaviIdFromActor */
    {
        R4 = r4;
        SYNC_SNAP(R2, R3, R5, R6, R7, R8) LR = (u32)0x80EE460 | 1u;
        CALL_LEAF(battle_getNaviIdFromActor, 0x80EE460);
        SYNC_CHECK(0x80EE460, R2, R3, R5, R6, R7, R8);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80EE460);
    }
    /* 080EE460: add r4, r4, r0 */
    r4 = r4 + r0;
    /* 080EE462: lsl r4, r4, #8 */
    r4 = (r4 << 8);
    /* 080EE464: bl aiAttack_lookupTierAttackValue_80EBB34 */
    {
        R4 = r4;
        SYNC_SNAP(R2, R3, R5, R6, R7, R8) LR = (u32)0x80EE468 | 1u;
        CALL_LEAF(aiAttack_lookupTierAttackValue_80EBB34, 0x80EE468);
        SYNC_CHECK(0x80EE468, R2, R3, R5, R6, R7, R8);
        r0 = R0;
        r1 = R1;
        lr = LR;
        RET_ASSERT(0x80EE468);
    }
    /* 080EE468: add r4, r4, r0 */
    r4 = r4 + r0;
    /* 080EE46A: mov r7, #0x4c */
    r7 = 0x4C;
    /* 080EE46C: add r7, r7, r5 */
    r7 = r7 + r5;
    /* 080EE46E: bl spawn_t1_0x5_tempAttackObject_80B8E30 */
    {
        R4 = r4;
        R7 = r7;
        SYNC_SNAP(R5, R6, R8) LR = (u32)0x80EE472 | 1u;
        CALL_LEAF(spawn_t1_0x5_tempAttackObject_80B8E30, 0x80EE472);
        SYNC_CHECK(0x80EE472, R5, R6, R8);
        r3 = R3;
        lr = LR;
        v = cpu.v;
        RET_ASSERT(0x80EE472);
    }
    /* 080EE472: pop {r7} */
    {
        u32 a = SP;
        r7 = LD32(a);
        SP = a + 4;
    }
L_080EE474:;
    /* 080EE474: mov r0, #1 */
    r0 = 1;
    /* 080EE476: lsl r0, r0, #OBJECT_FLAGS_UNK_BIT_22_BIT */
    {
        u32 t = (r0 << 22);
        c = ((r0 >> 10) & 1);
        r0 = t;
    }
    /* 080EE478: bl object_setFlag1 // (int a1) -> void */
    {
        R0 = r0;
        SYNC_SNAP(R3, R4, R5, R6, R7, R8) LR = (u32)0x80EE47C | 1u;
        CALL_LEAF(object_setFlag1, 0x80EE47C);
        SYNC_CHECK(0x80EE47C, R3, R4, R5, R6, R7, R8);
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x80EE47C);
    }
    /* 080EE47C: mov r0, #0x15 */
    r0 = 0x15;
    /* 080EE47E: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080EE480: mov r0, #4 */
    r0 = 4;
    /* 080EE482: strb r0, [r7,#oAIAttackVars_AttackElement] */
    ST8(r7 + oAIAttackVars_AttackElement, r0);
L_080EE484:;
    /* 080EE484: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 080EE486: mov r1, #0xc */
    r1 = 0xC;
    /* 080EE488: ldrb r0, [r7,#oAIAttackVars_AttackVariant] */
    r0 = LD8(r7 + oAIAttackVars_AttackVariant);
    /* 080EE48A: cmp r1, #0x10 */
    if (r1 == 0x10) {
        goto L_080EE492;
    }
    /* 080EE48C: beq loc_80EE492 */
    /* 080EE48E: cmp r1, #0x11 */
    if (r1 != 0x11) {
        goto L_080EE494;
    }
    /* 080EE490: bne loc_80EE494 */
L_080EE492:;
    /* 080EE492: mov r1, #0x11 */
    r1 = 0x11;
L_080EE494:;
    /* 080EE494: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 080EE496: cmp r0, r1 */
    if (r0 != r1) {
        goto L_080EE4CE;
    }
    /* 080EE498: bne loc_80EE4CE */
    /* 080EE49A: ldrb r4, [r7,#oAIAttackVars_AttackVariant] */
    r4 = LD8(r7 + oAIAttackVars_AttackVariant);
    /* 080EE49C: bl object_getFrontDirection // () -> int */
    {
        SYNC_SNAP(R2, R3, R4, R5, R6, R7) LR = (u32)0x80EE4A0 | 1u;
        CALL_DIRECT(object_getFrontDirection);
        SYNC_CHECK(0x80EE4A0, R2, R3, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80EE4A0);
    }
    /* 080EE4A0: ldrb r1, [r5,#oBattleObject_PanelX] */
    r1 = LD8(r5 + oBattleObject_PanelX);
    /* 080EE4A2: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080EE4A4: ldrb r1, [r5,#oBattleObject_PanelY] */
    r1 = LD8(r5 + oBattleObject_PanelY);
    /* 080EE4A6: ldrb r2, [r7,#oAIAttackVars_HitElementFlags] */
    r2 = LD8(r7 + oAIAttackVars_HitElementFlags);
    /* 080EE4A8: ldr r6, [r7,#oAIAttackVars_Damage] */
    r6 = LD32(r7 + oAIAttackVars_Damage);
    /* 080EE4AA: ldrh r3, [r7,#oAIAttackVars_AttackBoost] */
    r3 = LD16(r7 + oAIAttackVars_AttackBoost);
    /* 080EE4AC: add r6, r6, r3 */
    r6 = r6 + r3;
    /* 080EE4AE: mov r3, #0 */
    r3 = 0;
    /* 080EE4B0: push {r0-r2} */
    {
        u32 a = SP - 12;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
        ST32(a + 8, r2);
    }
    /* 080EE4B2: bl spawnType3CopyOfObject */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R3 = r3;
        R4 = r4;
        R6 = r6;
        R7 = r7;
        SYNC_SNAP(R5, R8) LR = (u32)0x80EE4B6 | 1u;
        CALL_LEAF(spawnType3CopyOfObject, 0x80EE4B6);
        SYNC_CHECK(0x80EE4B6, R5, R8);
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80EE4B6);
    }
    /* 080EE4B6: pop {r0-r2} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        r2 = LD32(a + 8);
        SP = a + 12;
    }
    /* 080EE4B8: cmp r4, #0xa */
    if (r4 != 0xA) {
        goto L_080EE4C6;
    }
    /* 080EE4BA: bne loc_80EE4C6 */
    /* 080EE4BC: mov r4, #1 */
    r4 = 1;
    /* 080EE4BE: lsl r4, r4, #8 */
    r4 = (r4 << 8);
    /* 080EE4C0: bl spawnType3CopyOfObject */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        R4 = r4;
        SYNC_SNAP(R5, R6, R7, R8) LR = (u32)0x80EE4C4 | 1u;
        CALL_LEAF(spawnType3CopyOfObject, 0x80EE4C4);
        SYNC_CHECK(0x80EE4C4, R5, R6, R7, R8);
        r1 = R1;
        r2 = R2;
        r3 = R3;
        lr = LR;
        RET_ASSERT(0x80EE4C4);
    }
    /* 080EE4C4: b loc_80EE4CE */
    goto L_080EE4CE;
L_080EE4C6:;
    /* 080EE4C6: cmp r4, #0xb */
    if (r4 != 0xB) {
        goto L_080EE4CE;
    }
    /* 080EE4C8: bne loc_80EE4CE */
    /* 080EE4CA: mov r0, #0x12 */
    r0 = 0x12;
    /* 080EE4CC: strb r0, [r7,#oAIAttackVars_AttackVariant] */
    ST8(r7 + oAIAttackVars_AttackVariant, r0);
L_080EE4CE:;
    /* 080EE4CE: ldrh r0, [r7,#oAIAttackVars_StepTimer] */
    r0 = LD16(r7 + oAIAttackVars_StepTimer);
    /* 080EE4D0: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080EE4D2: strh r0, [r7,#oAIAttackVars_StepTimer] */
    ST16(r7 + oAIAttackVars_StepTimer, r0);
    /* 080EE4D4: bge locret_80EE4FC */
    if (COND_GE) {
        goto L_080EE4FC;
    }
    /* 080EE4D6: ldrh r0, [r7,#oAIAttackVars_ChargeCycles] */
    r0 = LD16(r7 + oAIAttackVars_ChargeCycles);
    /* 080EE4D8: sub r0, #1 */
    r0 = SUBS(r0, 1);
    nz = r0;
    /* 080EE4DA: strh r0, [r7,#oAIAttackVars_ChargeCycles] */
    ST16(r7 + oAIAttackVars_ChargeCycles, r0);
    /* 080EE4DC: ble loc_80EE4F0 */
    if (COND_LE) {
        goto L_080EE4F0;
    }
    /* 080EE4DE: mov r0, #0 */
    r0 = 0;
    /* 080EE4E0: str r0, [r5,#0x4c] */
    ST32(r5 + 0x4C, r0);
    /* 080EE4E2: ldr r1, [r5,#0x58] */
    r1 = LD32(r5 + 0x58);
    /* 080EE4E4: str r0, [r1,#0x68] */
    ST32(r1 + 0x68, r0);
    /* 080EE4E6: mov r0, #0 */
    r0 = 0;
    nz = r0;
    /* 080EE4E8: strb r0, [r7,#1] */
    ST8(r7 + 1, r0);
    /* 080EE4EA: pop {r0} // mismatched pop? */
    {
        u32 a = SP;
        r0 = LD32(a);
        SP = a + 4;
    }
    /* 080EE4EC: mov r8, r0 */
    r8 = r0;
    /* 080EE4EE: pop {r4,r6,r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r6 = LD32(a + 4);
        r7 = LD32(a + 8);
        u32 t = LD32(a + 12);
        SP = a + 16;
        RETURN(t);
    }
L_080EE4F0:;
    /* 080EE4F0: mov r0, #0x10 */
    r0 = 0x10;
    /* 080EE4F2: ldrb r1, [r7,#oAIAttackVars_AttackBoost2] */
    r1 = LD8(r7 + oAIAttackVars_AttackBoost2);
    /* 080EE4F4: tst r1, r1 */
    nz = r1 & r1;
    /* 080EE4F6: beq loc_80EE4FA */
    if (COND_EQ) {
        goto L_080EE4FA;
    }
    /* 080EE4F8: mov r0, #0xc */
    r0 = 0xC;
    nz = r0;
L_080EE4FA:;
    /* 080EE4FA: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
L_080EE4FC:;
    /* 080EE4FC: pop {r4,r6,r7,pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r3, r4,
 * r5, r6, r7, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80EE406_typed(u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    R3 = a3;
    R4 = a4;
    R5 = a5;
    R6 = a6;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_timedSpawnCycleStep_80EE406);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_timedSpawnCycleStep_80EE406(r3 = a3, r4 = a4, r5 = a5, r6 = a6, r7 = a7) -> r0. The other results its contract lists (nz c v
 * r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr) stay in the guest registers as the lifted body leaves them. The
 * lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next aiAttack_timedSpawnCycleStep_80EE406(void) {
    R0 = sub_80EE406_typed(R3, R4, R5, R6, R7);
    return DONE;
}

/* ── aiAttack_moveToFuturePanelOnFrameFlag_80EE50C ── */
/*
 * aiAttack_moveToFuturePanelOnFrameFlag_80EE50C: Proposed name: aiAttack_commitFuturePanelMove_80EE50C. When the current frame has the flag set,
 * moves the actor from its future panel to its current panel, releases the old panel reservation, and refreshes
 * its position.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080EE50C-080EE532
 * THUMB, bn6f asm31.s:127445). Contract: inputs r5 r7 lr; outputs nz c v r0 r1 r2 r3 r4 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80EE50C_typed) */
static Next L_aiAttack_moveToFuturePanelOnFrameFlag_80EE50C(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r5 = R5;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r5 = R5, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
L_080EE50C:;
    /* 080EE50C: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080EE50E: bl sprite_getFrameParameters */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x80EE512 | 1u;
        CALL_LEAF(sprite_getFrameParameters, 0x80EE512);
        SYNC_CHECK(0x80EE512, R5, R7);
        r0 = R0;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80EE512);
    }
    /* 080EE512: mov r1, #0x80 */
    r1 = 0x80;
    /* 080EE514: tst r0, r1 */
    nz = r0 & r1;
    /* 080EE516: beq locret_80EE55C */
    if (COND_EQ) {
        TAIL(locret_80EE55C);
    }
    /* 080EE518: ldrb r0, [r5,#oBattleObject_FuturePanelX] */
    r0 = LD8(r5 + oBattleObject_FuturePanelX);
    /* 080EE51A: ldrb r1, [r5,#oBattleObject_FuturePanelY] */
    r1 = LD8(r5 + oBattleObject_FuturePanelY);
    /* 080EE51C: strb r0, [r5,#oBattleObject_PanelX] */
    ST8(r5 + oBattleObject_PanelX, r0);
    /* 080EE51E: strb r1, [r5,#oBattleObject_PanelY] */
    ST8(r5 + oBattleObject_PanelY, r1);
    /* 080EE520: bl object_removePanelReserve */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5, R7) LR = (u32)0x80EE524 | 1u;
        CALL_LEAF(object_removePanelReserve, 0x80EE524);
        SYNC_CHECK(0x80EE524, R5, R7);
        lr = LR;
        RET_ASSERT(0x80EE524);
    }
    /* 080EE524: bl object_updateCollisionPanels */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x80EE528 | 1u;
        CALL_LEAF(object_updateCollisionPanels, 0x80EE528);
        SYNC_CHECK(0x80EE528, R5, R7);
        lr = LR;
        RET_ASSERT(0x80EE528);
    }
    /* 080EE528: bl object_setCoordinatesFromPanels // () -> void */
    {
        SYNC_SNAP(R5, R7) LR = (u32)0x80EE52C | 1u;
        CALL_LEAF(object_setCoordinatesFromPanels, 0x80EE52C);
        SYNC_CHECK(0x80EE52C, R5, R7);
        r1 = R1;
        lr = LR;
        c = cpu.c;
        v = cpu.v;
        RET_ASSERT(0x80EE52C);
    }
    /* 080EE52C: mov r0, #0x10 */
    r0 = 0x10;
    nz = r0;
    /* 080EE52E: strh r0, [r7,#oAIAttackVars_HitElement] */
    ST16(r7, r0);
    /* 080EE530: pop {pc} */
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
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_80EE50C_typed(u32 a5, u32 a7) {
    R5 = a5;
    R7 = a7;
    u32 return_address = LR;
    run(L_aiAttack_moveToFuturePanelOnFrameFlag_80EE50C);
    LR = return_address;
    return R0;
}

/*
 * aiAttack_moveToFuturePanelOnFrameFlag_80EE50C(r5 = a5, r7 = a7) -> r0. The other results its contract lists (nz c v r1 r2 r3 r4 r6 r7 lr) stay
 * in the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next aiAttack_moveToFuturePanelOnFrameFlag_80EE50C(void) {
    R0 = sub_80EE50C_typed(R5, R7);
    return DONE;
}

/* ── aiAttack_jumpHitElementHandler_80EE55E ── */
TempAttackStart start_temp_attack_ai_beginTempAttack(BattleObject *object, AIAttackVars *attackVars,
                                                     u32 previous_collision_address);
void update_charge_attack(BattleObject *battle_obj, AIAttackVars *attack_vars, u32 *panel_x, u32 *element_or_flip,
                          u32 *spawn_params, u32 *damage);
ChipAttackWaitResult chip_attack_wait(u32 attack_data, u32 ai_data, BattleObject *battle_object,
                                      AIAttackVars *attack_vars);

/* Attack steps, as byte offsets into the handler table. */
enum { STEP_BEGIN_TEMP_ATTACK = 0, STEP_UPDATE_CHARGE_ATTACK = 4, STEP_CHIP_ATTACK_WAIT = 8 };

/* Run the current step of a temporary/charge chip attack. The first byte of the
 * attack vars (named AttackStep in the disassembly) holds the step.
 * handlerValue receives the step handler's address before the step runs, and the
 * wait step's result after it. objectAddress and attackVarsAddress are kept
 * unchanged across the begin and charge steps; the wait step may change them.
 * spawnZ is what places the temp attack when the object has no collision data, and the Z it leaves;
 * spawnParams gets the parameters it was spawned with, attackDamage the damage of the charged attack. */
static void run_attack_step_sub_80EE55E(BattleObject *object, AIAttackVars *attackVars, u32 *attackDamage,
                                        u32 *handlerValue, u32 *objectAddress, u32 *attackVarsAddress, u32 *spawnZ,
                                        u32 *spawnParams) {
    u32 stepOffset = attackVars->AttackStep;
    /* ROM table of attack step handler addresses */
    *handlerValue = off_80EE570[stepOffset / sizeof(*off_80EE570)];

    switch (stepOffset) {
    case STEP_BEGIN_TEMP_ATTACK: {
        u32 heldAttackVars = *attackVarsAddress;

        TempAttackStart attack_start_result = start_temp_attack_ai_beginTempAttack(object, attackVars, *spawnZ);
        *spawnZ = attack_start_result.spawnZOrPoolEnd;
        *spawnParams = attack_start_result.spawnParams;
        *handlerValue = (uintptr_t)attack_start_result.collisionData;
        *attackVarsAddress = heldAttackVars;
        break;
    }
    case STEP_UPDATE_CHARGE_ATTACK: {
        u32 heldObject = *objectAddress;
        u32 heldAttackVars = *attackVarsAddress;

        update_charge_attack(object, attackVars, handlerValue, spawnZ, spawnParams, attackDamage);
        *objectAddress = heldObject;
        *attackVarsAddress = heldAttackVars;
        break;
    }
    case STEP_CHIP_ATTACK_WAIT:
        ChipAttackWaitResult wait_result = chip_attack_wait(*handlerValue, *spawnZ, object, attackVars);
        *spawnZ = wait_result.ai_data;
        *handlerValue = wait_result.attack_data;
        break;
    default:
        break; /* past the end of the table: never happens */
    }
}

/* aiAttack_jumpHitElementHandler_80EE55E(r5 = object, r6, r7 = AI attack vars); other registers and flags are left as the step handler sets them */
Next aiAttack_jumpHitElementHandler_80EE55E(void) {
    run_attack_step_sub_80EE55E(G(BattleObject, R5), G(AIAttackVars, R7), &R6, &R1, &R5, &R7, &R3, &R4);
    RETURN_TO_CALLER();
}

/* ── ai_beginTempAttack ── */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    TEMP_ATTACK_ANIMATION = 0xA,
    TEMP_ATTACK_SPAWN_PARAMS_ai_beginTempAttack = 0x2B,
    TEMP_ATTACK_STEP_FRAMES = 1,
    TEMP_ATTACK_COUNTER_FRAMES = 0x10, /* the default counter time */
};

/* What starting a temp attack leaves for the caller of the original entry point. */

/* Start the attack animation and counter window, spawn the temp attack object and arm the attack's timers.
 * previous_collision_address places the spawn when setting the counter finds no collision data. */
TempAttackStart start_temp_attack_ai_beginTempAttack(BattleObject *object, AIAttackVars *attackVars,
                                                     u32 previous_collision_address) {
    set_object_animation_object_setAnimation(object, TEMP_ATTACK_ANIMATION);
    CounterResult counter = reset_counter_time(object, previous_collision_address);

    /* The spawn takes its coordinates from what setting the counter time left behind,
     * and stores the new object in the AI data's temp attack slot. */
    u32 spawnZ = counter.collision_address;
    AIData *aiData = object->AIDataPtr;
    spawn_linked_temp_attack(counter.actor_type_or_mask, (uintptr_t)counter.ai_data, spawnZ,
                             TEMP_ATTACK_SPAWN_PARAMS_ai_beginTempAttack, object, (u32 *)&aiData->TempAttackObjectPtr,
                             TEMP_ATTACK_COUNTER_FRAMES, &spawnZ);

    SetFlagResult flagged = object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);

    /* Arm the attack's timers in the caller's attack vars. */
    attackVars->StepTimer = TEMP_ATTACK_STEP_FRAMES;
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_START;

    return (TempAttackStart){flagged.collisionData, spawnZ, TEMP_ATTACK_SPAWN_PARAMS_ai_beginTempAttack};
}

/* Start the temp attack. object: the battle object; attackVars: its AI attack vars. */
void begin_temp_attack(BattleObject *object, AIAttackVars *attackVars) {
    start_temp_attack_ai_beginTempAttack(object, attackVars, 0);
}

Next ai_beginTempAttack(void) {
    /* The original pushes r7 and pops it back, so r7 must hold the caller's value on return. */
    u32 attackVars = R7;
    TempAttackStart started =
        start_temp_attack_ai_beginTempAttack(G(BattleObject, R5), G(AIAttackVars, attackVars), R3);
    R1 = (u32)(uintptr_t)started.collisionData;
    R3 = started.spawnZOrPoolEnd;
    R4 = started.spawnParams;
    R7 = attackVars;
    RETURN_TO_CALLER();
}

/* ── ai_updateChargeAttack ── */
/* ai_updateChargeAttack (080EE5A8): step the attack's wait timer, then its charge countdown. */

FrontDirection front_direction_of(BattleObject *obj);
LinkedType3Spawn spawn_linked_type3_object(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                           u32 damage, BattleObject *linked, u32 *object_slot);

enum {
    FIRST_ATTACK_STEP = 1,
    FIRST_STEP_CHARGE_CYCLES = 5,
    SUB_STEP_CHARGE_BIAS = 5 /* later steps: charge length is the sub-step index minus this */
};

/* Spawn the charged attack object and start the charge (called when the wait timer runs out). */
static ChargeSpawnValues begin_charge(BattleObject *battle_obj, AIAttackVars *attack_vars) {
    AIData *ai_data = battle_obj->AIDataPtr;
    BattleObject *temp_obj = ai_data->TempAttackObjectPtr;
    u32 charge_cycles, panel_y, element, base_damage;
    ChargeSpawnValues values;
    LinkedType3Spawn spawn;

    /* Bump the temp attack object's counter. */
    temp_obj->CurAnim++;

    if (attack_vars->AttackStepIndex == FIRST_ATTACK_STEP) {
        charge_cycles = FIRST_STEP_CHARGE_CYCLES;
    } else {
        charge_cycles = attack_vars->SubStepIndex - SUB_STEP_CHARGE_BIAS;
    }
    attack_vars->ChargeCycles = charge_cycles;
    attack_vars->StepInitialized = AI_STEP_INITIALIZED;

    /* Spawn the charged attack in front of the battle object. */
    values.panel_x = front_direction_of(battle_obj).facing_multiplier;
    values.panel_x += battle_obj->PanelX;
    panel_y = battle_obj->PanelY;
    base_damage = attack_vars->DamageAndExtraDamage;
    values.damage = base_damage + attack_vars->AttackBoost;
    values.spawn_params = attack_vars->BoostTimerAndStepIndexes;
    element = attack_vars->HitElementFlags;
    spawn = spawn_linked_type3_object(values.panel_x, panel_y, element, 0, values.spawn_params, values.damage,
                                      battle_obj, (u32 *)&battle_obj->RelatedObject1Ptr);
    values.element_or_flip = spawn.element_or_flip;
    return values;
}

/* Run one frame of the attack. The values are returned unchanged unless the attack spawns. */
static ChargeSpawnValues step_charge_attack_ai_updateChargeAttack(BattleObject *battle_obj, AIAttackVars *attack_vars,
                                                                  ChargeSpawnValues values) {
    s32 cycles_left;

    if (attack_vars->StepInitialized == 0) {
        /* Wait phase: count the step timer down. */
        s32 time_left = attack_vars->StepTimer - 1;
        attack_vars->StepTimer = time_left;
        if (time_left > 0) {
            return values;
        }
        values = begin_charge(battle_obj, attack_vars);
    }

    /* Charge phase: count the charge cycles down. */
    cycles_left = attack_vars->ChargeCycles - 1;
    attack_vars->ChargeCycles = cycles_left;
    if (cycles_left > 0) {
        return values;
    }

    /* Charge finished: move on to the next attack step. */
    attack_vars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
    return values;
}

/* One frame of the charge attack. The pointed-to values are replaced on the frame that spawns the attack. */
void update_charge_attack(BattleObject *battle_obj, AIAttackVars *attack_vars, u32 *panel_x, u32 *element_or_flip,
                          u32 *spawn_params, u32 *damage) {
    ChargeSpawnValues values = {
        .panel_x = *panel_x, .element_or_flip = *element_or_flip, .spawn_params = *spawn_params, .damage = *damage};
    values = step_charge_attack_ai_updateChargeAttack(battle_obj, attack_vars, values);
    *panel_x = values.panel_x;
    *element_or_flip = values.element_or_flip;
    *spawn_params = values.spawn_params;
    *damage = values.damage;
}

/* ai_updateChargeAttack(r5 = battle object, r7 = AI attack vars) -> r1, r3, r4, r6; r5 is kept */
Next ai_updateChargeAttack(void) {
    u32 battle_obj = R5;
    update_charge_attack(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3, &R4, &R6);
    R5 = battle_obj;
    RETURN_TO_CALLER();
}

/* ── ai_chipAttackWaitStep ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* ai_chipAttackWaitStep (080EE604): count down the chip attack's wait timer. On the first step of the
 * attack it arms the timer and ticks the temp attack object's counter. When the timer runs out it clears
 * the related-object links and leaves the attack state. */
ChipAttackWaitResult chip_attack_wait(u32 attack_data, u32 ai_data, BattleObject *battle_object,
                                      AIAttackVars *attack_vars) {
    ChipAttackWaitResult result;

    result.attack_data = attack_data; /* unchanged unless a block below runs */
    result.ai_data = ai_data;

    /* First step of the attack: arm the timer and tick the temp attack object's counter. */
    if (attack_vars->StepInitialized == 0) {
        BattleObject *temp_attack = battle_object->AIDataPtr->TempAttackObjectPtr;
        result.attack_data = temp_attack->CurAnim - 1;
        temp_attack->CurAnim = result.attack_data;
        attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_WINDUP_STEP;
        attack_vars->StepInitialized = AI_STEP_INITIALIZED;
    }

    /* Count the timer down; while it is still running there is nothing more to do. */
    if (attack_vars->StepTimer-- != 0) {
        return result;
    }

    /* Timer expired: clear the links and leave the attack state. */
    battle_object->RelatedObject1Ptr = NULL;
    battle_object->AIDataPtr->TempAttackObjectPtr = NULL;
    {
        ExitAttackResult exit_result = exit_attack_state_object_exitAttackState(battle_object);
        result.attack_data = exit_result.ai_or_collision_data;
        result.ai_data = (result.ai_data & exit_result.keep_mask) | exit_result.ai_data;
    }
    return result;
}

/* The wait step for callers that only use the attack data value. */
u32 chip_attack_wait_step(u32 attack_data, BattleObject *battle_object, u32 attack_state, AIAttackVars *attack_vars) {
    return chip_attack_wait(attack_data, 0, battle_object, attack_vars).attack_data;
}

Next ai_chipAttackWaitStep(void) {
    ChipAttackWaitResult result = chip_attack_wait(R1, R3, G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = result.attack_data;
    R3 = result.ai_data;
    RETURN_TO_CALLER();
}

/* ── aiAttack_runElementStateHandler_80EE634 ── */
CollisionData *init_attack_anim_14(BattleObject *object, AIAttackVars *attackVars, u32 spawn_y, u32 spawn_z);
FireAtPanelResult setup_attack_state(BattleObject *obj, AIAttackVars *vars);
ExitAttackResult backstep_tick(BattleObject *battle, AIAttackVars *attack_vars);

/* Attack steps, as byte offsets into the ROM's step handler table. */
enum { STEP_INIT_ANIM = 0, STEP_FIRE_AT_PANEL = 4, STEP_BACKSTEP = 8 };

/* Keep mask of a step that leaves the earlier flag value as it is. */
#define KEEP_ALL_BITS_aiAttack_runElementStateHandler_80EE634 0xFFFFFFFF

/* What the step that ran leaves for the caller. */
typedef struct {
    u32 stepData;     /* data address or boost level the step ends with */
    u32 flagKeepMask; /* bits to keep of the value the step itself left behind */
    u32 flagBits;     /* bits the step adds: spawn init flag or AI data address */
    u32 damage;       /* damage given to the spawn, else the value passed in */
} AttackStepResult_aiAttack_runElementStateHandler_80EE634;

/* Run the current step of this attack: init anim, fire at the panel, or backstep tick. */
static AttackStepResult_aiAttack_runElementStateHandler_80EE634 run_attack_step_aiAttack_runElementStateHandler_80EE634(
    BattleObject *object, AIAttackVars *attackVars, u32 damage, u32 spawn_y, u32 spawn_z) {
    AttackStepResult_aiAttack_runElementStateHandler_80EE634 result = {
        0, KEEP_ALL_BITS_aiAttack_runElementStateHandler_80EE634, 0, damage};

    switch (attackVars->AttackStep) {
    case STEP_INIT_ANIM: {
        CollisionData *collisionData = init_attack_anim_14(object, attackVars, spawn_y, spawn_z);
        result.stepData = (uintptr_t)collisionData;
        result.flagKeepMask = 0;
        result.flagBits = spawn_z;
        break;
    }
    case STEP_FIRE_AT_PANEL: {
        FireAtPanelResult fired = setup_attack_state(object, attackVars);
        result.stepData = fired.boostLevel;
        result.flagKeepMask = 0;
        result.flagBits = fired.initFlag;
        result.damage = fired.totalDamage;
        break;
    }
    case STEP_BACKSTEP: {
        ExitAttackResult backstep = backstep_tick(object, attackVars);
        result.stepData = backstep.ai_or_collision_data;
        result.flagKeepMask = backstep.keep_mask;
        result.flagBits = backstep.ai_data;
        break;
    }
    default:
        /* not a step of this attack: out of the table's domain */
        break;
    }
    return result;
}

/* aiAttack_runElementStateHandler_80EE634(r5 = battle object, r7 = AI attack vars, r6 = damage)
 * -> r1, r3, r6 as the step leaves them */
Next aiAttack_runElementStateHandler_80EE634(void) {
    u32 entry_r4 = R4, entry_r5 = R5;
    AttackStepResult_aiAttack_runElementStateHandler_80EE634 result =
        run_attack_step_aiAttack_runElementStateHandler_80EE634(G(BattleObject, R5), G(AIAttackVars, R7), R6, R8, R9);
    R1 = result.stepData;
    R3 = (R3 & result.flagKeepMask) | result.flagBits;
    R6 = result.damage;
    R4 = entry_r4, R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── ai_initAttackAnim14 ── */
/* Start attack animation 14 on the object: set the animation, reset the attack
 * variables, raise the attack-active flag and set the attack step to 4. */

enum { ATTACK_14_ANIMATION = 0xE, ATTACK_14_ATTACK_STEP = 4 };

SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
void clear_attack_var(BattleObject *actor, u32 spawn_y, u32 spawn_z);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

/* Returns the object's collision data, as handed back by the flag call. */
CollisionData *init_attack_anim_14(BattleObject *object, AIAttackVars *attackVars, u32 spawn_y, u32 spawn_z) {
    SetFlagResult flagged;

    set_object_animation_object_setAnimation(object, ATTACK_14_ANIMATION);
    clear_attack_var(object, spawn_y, spawn_z);

    flagged = object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);

    /* The original stores the attack step as one halfword, which also clears
     * the byte after it (StepInitialized). */
    attackVars->AttackStep = ATTACK_14_ATTACK_STEP;
    attackVars->StepInitialized = 0;

    return flagged.collisionData;
}

/* ai_initAttackAnim14(battle object, AI attack vars) -> the object's collision data */
Next ai_initAttackAnim14(void) {
    u32 spawn_z = R9;
    CollisionData *collisionData = init_attack_anim_14(G(BattleObject, R5), G(AIAttackVars, R7), R8, spawn_z);
    R3 = spawn_z;
    R1 = (u32)(uintptr_t)collisionData;
    RETURN_TO_CALLER();
}

/* ── aiAttack_fireAtPanelAndSetTimer_80EE66E ── */
void spawn_object_92(u32 setupParam1, u32 setupParam2, u32 setupParam3, u32 spawnArg3, u32 spawnArg4,
                     BattleObject *parent, u32 damage);

/* Fixed parameter that the type 3 spawn routine expects in its fourth argument. */
#define SPAWN_TYPE3_FIXED_PARAM 0xFFF40000u

/* Step timer lengths and launch values for the fire-at-panel attack. */
enum {
    ATTACK_STEP_TIMER_LONG_FRAMES = 30,
    ATTACK_STEP_TIMER_SHORT_FRAMES = 15,
    ATTACK_LONG_STEP_BOOST_LEVEL = 4,
    ATTACK_LAUNCH_SPEED_WHOLE = 3 /* launch velocity 3.0 in 16.16 fixed point */
};

/* Damage of the attack including its boost. */
static u32 attack_total_damage(AIAttackVars *vars) {
    /* The original reads Damage as a 32-bit word, so ExtraDamage supplies the high half. */
    u32 damage = vars->Damage | (vars->ExtraDamage << 16);
    u32 boost = vars->AttackBoost;
    return damage + boost;
}

/* Fires the attack at the object's panel, then sets up the step timer, launch velocity and hit element. */
FireAtPanelResult setup_attack_state(BattleObject *obj, AIAttackVars *vars) {
    u32 totalDamage = attack_total_damage(vars);
    u32 panelX = obj->PanelX;
    u32 panelY = obj->PanelY;
    u32 initFlag = vars->HitElementFlags;
    /* The original reads AttackBoost2 as a 32-bit word covering the four bytes up to AttackStepIndex. */
    u32 boost2Word =
        vars->AttackBoost2 | (vars->TimerOrCycles << 8) | (vars->SubStepIndex << 16) | (vars->AttackStepIndex << 24);
    spawn_object_92(panelX, panelY, initFlag, SPAWN_TYPE3_FIXED_PARAM, boost2Word, obj, totalDamage);

    u32 tier = vars->AttackVariant;
    u32 boost2Byte = vars->AttackBoost2;

    /* Tier 0, or boost level 4, gets the longer step timer, otherwise the shorter one. */
    u32 stepTimer = (tier == 0 || boost2Byte == ATTACK_LONG_STEP_BOOST_LEVEL) ? ATTACK_STEP_TIMER_LONG_FRAMES
                                                                              : ATTACK_STEP_TIMER_SHORT_FRAMES;
    vars->StepTimer = stepTimer;

    obj->XVelocity = ATTACK_LAUNCH_SPEED_WHOLE << 16;

    /* Store AI_ATTACK_STEP_NEXT_STEP as a 16-bit value over AttackStep and StepInitialized. */
    vars->AttackStep = AI_ATTACK_STEP_NEXT_STEP;
    vars->StepInitialized = AI_ATTACK_STEP_NEXT_STEP >> 8;

    return (FireAtPanelResult){(tier == 0) ? 0 : boost2Byte, initFlag, totalDamage};
}

/* aiAttack_fireAtPanelAndSetTimer_80EE66E(r5 = battle object, r7 = AI attack vars) */
Next aiAttack_fireAtPanelAndSetTimer_80EE66E(void) {
    /* The spawn can leave these changed, while this function keeps them. */
    u32 entry_r4 = R4, entry_r5 = R5, entry_lr = LR;
    FireAtPanelResult result = setup_attack_state(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = result.boostLevel;
    R3 = result.initFlag;
    R6 = result.totalDamage;
    R4 = entry_r4, R5 = entry_r5;
    LR = entry_lr;
    RETURN_TO_CALLER();
}

/* ── ai_attackBackstepTick ── */
FrontDirection front_direction_of(BattleObject *obj);
void set_coordinates_from_panels(BattleObject *battleObject);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    BACKSTEP_VELOCITY_DECAY = 0x8000, /* velocity lost per tick (half a pixel, 16.16 fixed point) */
    ATTACK_BOOST_FULL = 4,            /* attack boost count at which the boost is full */
};

/* Keep mask of a tick that stays in the attack: every bit of the values held is kept. */
#define KEEP_HELD_VALUES 0xFFFFFFFFu

/* Result of a tick that does not leave the attack state, in the same shape as the exit's result:
 * the value left over, no carry, the held values kept and nothing added to them. */
static ExitAttackResult stay_in_attack(u32 leftover) {
    return (ExitAttackResult){leftover, 0, KEEP_HELD_VALUES, 0, 0};
}

/* Backstep attack tick. */
ExitAttackResult backstep_tick(BattleObject *battle, AIAttackVars *attack_vars) {
    u32 facing = front_direction_of(battle).facing_multiplier;
    u32 velocity = battle->XVelocity;

    /* Drift back against the facing direction while the velocity lasts. */
    if (velocity != 0) {
        battle->XCoord -= facing * velocity;
        battle->XVelocity = velocity - BACKSTEP_VELOCITY_DECAY;
    }

    /* Count the step timer down. While it has not run out, nothing else happens. */
    if (attack_vars->StepTimer-- != 0) {
        return stay_in_attack(velocity);
    }

    /* Step finished: snap to the panels, then either advance the attack boost
     * or leave the attack state. */
    set_coordinates_from_panels(battle);
    u32 variant = attack_vars->AttackVariant;
    if (variant != 0) {
        u32 boost = attack_vars->AttackBoost2;
        if (boost != ATTACK_BOOST_FULL) {
            boost++;
            attack_vars->AttackBoost2 = boost;
            if (boost == ATTACK_BOOST_FULL) {
                attack_vars->SubStepIndex = 1;
            }
            attack_vars->StepAndInitFlag = AI_ATTACK_STEP_START;
            return stay_in_attack(variant);
        }
    }

    /* Leave the attack: drop the temp attack object, then exit the attack state. */
    battle->AIDataPtr->TempAttackObjectPtr = NULL;
    return exit_attack_state_object_exitAttackState(battle);
}

Next ai_attackBackstepTick(void) {
    u32 saved_r6 = R6;
    ExitAttackResult result = backstep_tick(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = result.ai_or_collision_data;
    R3 = (R3 & result.keep_mask) | result.ai_data;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_runHitElementPhaseTable_80EE6FC ── */
void init_charge_and_spawn_temp_object(BattleObject *battleObject, AIAttackVars *vars, u32 *collisionAddress,
                                       u32 *collision_data, u32 *spawn_params);
void tick_charge_and_fire(BattleObject *object, AIAttackVars *attackVars, u32 *panel_x, u32 *element_or_facing,
                          u32 *spawn_params, u32 *damage);
RecoverTickResult tick_recover_and_exit_state(BattleObject *object, AIAttackVars *attackVars, u32 r1);

/* Byte offsets into the handler table, as stored in the AttackStep byte. */
enum { STEP_INIT_CHARGE = 0, STEP_CHARGE_AND_FIRE = 4, STEP_RECOVER = 8 };

/* Run the attack step selected by the attack's AttackStep byte.
 * dispatchValue receives the selected handler's address before the handler runs (the handler may
 * then replace it); attackDamage the damage word of the shot; varsWord is the word holding
 * the attack vars address, which the first two steps keep unchanged.
 * The second member of the result is the final dispatch value. */
static RecoverTickResult dispatch_attack_by_attack_step(AIAttackVars *attackVars, BattleObject *object,
                                                        u32 *dispatchValue, u32 *collisionAddress, u32 *attackDamage,
                                                        u32 *varsWord, u32 *spawnParams) {
    u32 tableOffset = attackVars->AttackStep;
    u32 handler = off_80EE710[tableOffset / sizeof(*off_80EE710)];
    u32 savedVarsWord = *varsWord;

    *dispatchValue = handler;

    switch (tableOffset) {
    case STEP_INIT_CHARGE:
        init_charge_and_spawn_temp_object(object, attackVars, collisionAddress, dispatchValue, spawnParams);
        *varsWord = savedVarsWord;
        break;
    case STEP_CHARGE_AND_FIRE:
        tick_charge_and_fire(object, attackVars, dispatchValue, collisionAddress, spawnParams, attackDamage);
        *varsWord = savedVarsWord;
        break;
    case STEP_RECOVER:
        return tick_recover_and_exit_state(object, attackVars, handler);
    default: /* past the three-entry table: out of domain */
        break;
    }

    RecoverTickResult outcome = {0, *dispatchValue};
    return outcome;
}

/* aiAttack_runHitElementPhaseTable_80EE6FC(r5 = battle object, r6 = carried value, r7 = AI attack vars)
 * -> r1, r6, r7 as the selected handler leaves them */
Next aiAttack_runHitElementPhaseTable_80EE6FC(void) {
    RecoverTickResult outcome =
        dispatch_attack_by_attack_step(G(AIAttackVars, R7), G(BattleObject, R5), &R1, &R3, &R6, &R7, &R4);
    R1 = outcome.r1;
    RETURN_TO_CALLER();
}

/* ── aiAttack_initChargeAndSpawnTempObj_80EE71C ── */
SetAnimationResult set_object_animation_object_setAnimation(BattleObject *object, u32 animation);
CounterResult reset_counter_time(BattleObject *object, u32 previous_collision_address);
SpawnResult_spawn_t1_0x5_tempAttackObject_80B8E30 spawn_linked_temp_attack(u32 x, u32 y, u32 z, u32 params,
                                                                           BattleObject *related_obj, u32 *result_addr,
                                                                           u32 incoming_value, u32 *z_or_pool_end);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    CHARGE_ATTACK_ANIMATION = 0xA,
    TEMP_ATTACK_SPAWN_PARAMS_aiAttack_initChargeAndSpawnTempObj_80EE71C = 0x2C,
    CHARGE_STEP_TIMER_START = 1
};

typedef struct {
    CollisionData *collisionData; /* collision data whose flags were set */
    u32 zOrPoolEnd;               /* spawn height, or what the spawn left in its place */
} InitChargeSpawnOutputs;

/* Start a charge attack: set the attack animation, reset the counter time, spawn the temp attack
 * object (its pointer is stored in the AI data), set object flag bit 22, then start the attack's
 * step timer and step. */
static CollisionData *start_charge_and_spawn(BattleObject *battleObject, AIAttackVars *vars, u32 *collisionAddress) {
    set_object_animation_object_setAnimation(battleObject, CHARGE_ATTACK_ANIMATION);

    CounterResult counter = reset_counter_time(battleObject, *collisionAddress);

    *collisionAddress = counter.collision_address;
    spawn_linked_temp_attack(counter.actor_type_or_mask, (uintptr_t)counter.ai_data, *collisionAddress,
                             TEMP_ATTACK_SPAWN_PARAMS_aiAttack_initChargeAndSpawnTempObj_80EE71C, battleObject,
                             (u32 *)&battleObject->AIDataPtr->TempAttackObjectPtr, DEFAULT_COUNTER_TIME_FRAMES,
                             collisionAddress);

    SetFlagResult flagged = object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, battleObject);

    vars->StepTimer = CHARGE_STEP_TIMER_START;
    vars->StepAndInitFlag = AI_ATTACK_STEP_START;

    return flagged.collisionData;
}

/* Start the charge attack for a caller that does not need the collision data. */
void init_charge_and_spawn_temp_object(BattleObject *battleObject, AIAttackVars *vars, u32 *collisionAddress,
                                       u32 *collision_data, u32 *spawn_params) {
    *collision_data = (uintptr_t)start_charge_and_spawn(battleObject, vars, collisionAddress);
    *spawn_params = TEMP_ATTACK_SPAWN_PARAMS_aiAttack_initChargeAndSpawnTempObj_80EE71C;
}

/* Thin adapter. */
Next aiAttack_initChargeAndSpawnTempObj_80EE71C(void) {
    R1 = (u32)(uintptr_t)start_charge_and_spawn(G(BattleObject, R5), G(AIAttackVars, R7), &R3);
    R4 = TEMP_ATTACK_SPAWN_PARAMS_aiAttack_initChargeAndSpawnTempObj_80EE71C;
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickChargeAndFireShot_80EE748 ── */
FrontDirection front_direction_of(BattleObject *obj);
LinkedSpawnRegs_battle_spawnLinkedType3 spawn_linked_object_battle_spawnLinkedType3(u32 panel_x, u32 panel_y,
                                                                                    u32 element, u32 spawn_z,
                                                                                    u32 spawn_params,
                                                                                    BattleObject *parent, u32 *slot);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum { CHARGE_CYCLES_START = 10, STEP_AFTER_FIRING = 8, SFX_CHARGE_FIRE = 0xF3 };

typedef struct {
    u32 panel_x;
    u32 element_or_facing; /* as the spawn left it */
    u32 spawn_params;
    u32 damage;
} ChargeAndFireResult;

/* Advance the attack step when the charge countdown expires. */
static void tick_charge_cycles(AIAttackVars *attackVars) {
    s32 remaining = attackVars->ChargeCycles - 1;
    attackVars->ChargeCycles = remaining;

    if (remaining <= 0) {
        attackVars->StepAndInitFlag = STEP_AFTER_FIRING;
    }
}

/* Advance the temporary attack object's animation and fire at the panel ahead. */
static ChargeAndFireResult start_charge_and_fire(BattleObject *object, AIAttackVars *attackVars) {
    BattleObject *tempObj = object->AIDataPtr->TempAttackObjectPtr;
    tempObj->CurAnim++;
    attackVars->ChargeCycles = CHARGE_CYCLES_START;
    attackVars->StepInitialized = AI_STEP_INITIALIZED;

    u32 facing = front_direction_of(object).facing_multiplier;
    u32 spawnX = facing + object->PanelX;
    u32 spawnY = object->PanelY;
    u32 damage = attackVars->DamageAndExtraDamage;
    damage += attackVars->AttackBoost;
    u32 spawnParams = attackVars->BoostTimerAndStepIndexes;
    u32 element = attackVars->HitElementFlags;

    LinkedSpawnRegs_battle_spawnLinkedType3 spawned = spawn_linked_object_battle_spawnLinkedType3(
        spawnX, spawnY, element, 0, spawnParams, object, (u32 *)&object->RelatedObject1Ptr);

    play_sound_effect(SFX_CHARGE_FIRE, spawned.panel_y);

    return (ChargeAndFireResult){.panel_x = spawned.panel_x,
                                 .element_or_facing = spawned.element_or_facing,
                                 .spawn_params = spawnParams,
                                 .damage = damage};
}

/* The firing frame also consumes the first charge cycle. */
static ChargeAndFireResult update_charge_and_fire(BattleObject *object, AIAttackVars *attackVars,
                                                  ChargeAndFireResult result) {
    if (attackVars->StepInitialized == 0) {
        s32 remaining = attackVars->StepTimer - 1;
        attackVars->StepTimer = remaining;

        if (remaining > 0) {
            return result;
        }

        result = start_charge_and_fire(object, attackVars);
    }

    tick_charge_cycles(attackVars);
    return result;
}

/* One tick of the charge step. The pointed-to values are replaced on the tick that fires. */
void tick_charge_and_fire(BattleObject *object, AIAttackVars *attackVars, u32 *panel_x, u32 *element_or_facing,
                          u32 *spawn_params, u32 *damage) {
    ChargeAndFireResult result = {*panel_x, *element_or_facing, *spawn_params, *damage};
    result = update_charge_and_fire(object, attackVars, result);
    *panel_x = result.panel_x;
    *element_or_facing = result.element_or_facing;
    *spawn_params = result.spawn_params;
    *damage = result.damage;
}

/* aiAttack_tickChargeAndFireShot_80EE748(r5 = battle object, r7 = AI attack vars) -> r1, r3, r4, r6; r7 is kept */
Next aiAttack_tickChargeAndFireShot_80EE748(void) {
    u32 attackVars = R7;
    tick_charge_and_fire(G(BattleObject, R5), G(AIAttackVars, R7), &R1, &R3, &R4, &R6);
    R7 = attackVars;
    RETURN_TO_CALLER();
}

/* ── aiAttack_tickRecoverAndExitState_80EE7A0 ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

enum {
    RECOVER_TICKS = 6,
};

/* Count down the recovery frames after an attack, then leave the attack state.
 * The attack's element byte is reused here as the recovery phase (0 = not started).
 * carriedValue is handed back unless the first tick or the exit replaces it; exitAiData changes only on exit.
 * The result is built in declaration order: timer value, carried value, N/Z value, compare operands. */
static RecoverTickResult count_down_recovery(BattleObject *object, AIAttackVars *attackVars, u32 carriedValue,
                                             u32 *exitAiData) {
    if (attackVars->StepInitialized == 0) {
        /* First tick: step the temporary attack object's animation back by one and start the timer. */
        BattleObject *tempObject = object->AIDataPtr->TempAttackObjectPtr;

        carriedValue = tempObject->CurAnim - 1;
        tempObject->CurAnim = carriedValue;
        attackVars->StepTimer = RECOVER_TICKS;
        attackVars->StepInitialized = AI_STEP_INITIALIZED;
    }

    u32 timer = attackVars->StepTimer;
    u32 remaining = timer - 1;
    attackVars->StepTimer = remaining;

    if ((s32)remaining >= 0) {
        return (RecoverTickResult){remaining, carriedValue, remaining, timer, 1};
    }

    /* Recovery is over: drop the links to the attack object and exit. */
    object->RelatedObject1Ptr = NULL;
    object->AIDataPtr->TempAttackObjectPtr = NULL;

    ExitAttackResult exitState = exit_attack_state_object_exitAttackState(object);
    *exitAiData = (*exitAiData & exitState.keep_mask) | exitState.ai_data;

    /* Zero result; the compare operands reproduce the carry left by the exit. */
    return (RecoverTickResult){0, exitState.ai_or_collision_data, 0, 0, exitState.carry == 0};
}

RecoverTickResult tick_recover_and_exit_state(BattleObject *object, AIAttackVars *attackVars, u32 carriedValue) {
    u32 exitAiData = 0;

    return count_down_recovery(object, attackVars, carriedValue, &exitAiData);
}

Next aiAttack_tickRecoverAndExitState_80EE7A0(void) {
    u32 exitAiData = R3;
    RecoverTickResult result = count_down_recovery(G(BattleObject, R5), G(AIAttackVars, R7), R1, &exitAiData);
    R1 = result.r1;
    R3 = exitAiData;
    RETURN_TO_CALLER();
}
