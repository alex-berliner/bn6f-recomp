/*
 * battle/enemies/trumpy_ai.c
 * The AI of the virus Trumpy.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── aiAttack_dispatchHitElementHandler_810D258 ── */
/* the handlers of off_810D26C (typed functions, called directly) */
u32 try_start_attack_battle_attackChooseAndReservePanel_810D280(BattleObject *object, AIAttackVars *vars);
void update_attack_step(BattleObject *obj, Rec_update_attack_step_attack_vars *attack_vars, u32 *effectXOrCollision,
                        u32 *effectZ);
u32 update_attack_step_timer_object_updateAttackStepTimer(BattleObject *battery_object, AIAttackVars *attack_vars,
                                                          u32 actor_type_or_mask, u32 collision_address);
u32 update_difficulty_attack(AIAttackVars *attack_vars, BattleObject *battle_object, u32 spawn_z);
AttackTimerExitOutputs tick_attack_step_timer_sub_810D466(BattleObject *battle_object, AIAttackVars *attack_vars,
                                                          AttackTimerExitOutputs outputs);

/* Selectors of off_810D26C (a byte offset; the ROM words, in order: 0x0810d281, 0x0810d2e5, 0x0810d34d, 0x0810d379, 0x0810d467). */
enum {
    RUN_BATTLE_ATTACK_CHOOSE_AND_RESERVE_PANEL_810D280 = 0,
    RUN_BATTLE_ATTACK_WARP_TO_RESERVED_PANEL_810D2E4 = 4,
    RUN_OBJECT_UPDATE_ATTACK_STEP_TIMER = 8,
    RUN_BATTLE_ATTACK_RUN_TIER_HANDLER_WITH_SFX_810D378 = 12,
    RUN_BATTLE_TICK_STEP_TIMER_AND_EXIT_ATTACK_810D466 = 16,
};

/* Picks the attack handler by the attack's attack step and runs it.
 * The table is indexed by the raw byte value, as the original does. */
static void run_attack_hit_handler(AIAttackVars *attack_vars, BattleObject *object, u32 effectZ, u32 *last_value) {
    u32 hit_element = attack_vars->AttackStep;
    *last_value =
        off_810D26C[hit_element / sizeof(*off_810D26C)]; /* the original enters the handler with this in the register */
    switch (hit_element) {
    case RUN_BATTLE_ATTACK_CHOOSE_AND_RESERVE_PANEL_810D280: {
        *last_value = try_start_attack_battle_attackChooseAndReservePanel_810D280(object, attack_vars);
        break;
    }
    case RUN_BATTLE_ATTACK_WARP_TO_RESERVED_PANEL_810D2E4: {
        u32 effectZ_out = effectZ;
        update_attack_step(object, (Rec_update_attack_step_attack_vars *)attack_vars, last_value, &effectZ_out);
        break;
    }
    case RUN_OBJECT_UPDATE_ATTACK_STEP_TIMER: {
        u32 result = update_attack_step_timer_object_updateAttackStepTimer(object, attack_vars, *last_value, effectZ);
        *last_value = result;
        break;
    }
    case RUN_BATTLE_ATTACK_RUN_TIER_HANDLER_WITH_SFX_810D378:
        *last_value = update_difficulty_attack(attack_vars, object, effectZ);
        break;
    case RUN_BATTLE_TICK_STEP_TIMER_AND_EXIT_ATTACK_810D466: {
        AttackTimerExitOutputs result =
            tick_attack_step_timer_sub_810D466(object, attack_vars, (AttackTimerExitOutputs){*last_value, effectZ});
        *last_value = result.exit_value;
        break;
    }
    default: /* out of domain: byte offset 20 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf701b500) */
        break;
    }
}

/* aiAttack_dispatchHitElementHandler_810D258(r7 = attack vars): runs the handler for the attack's attack step.
 * The handler's results stay in the registers; r6 and lr are kept for the return. */
Next aiAttack_dispatchHitElementHandler_810D258(void) {
    u32 saved_r6 = R6;
    run_attack_hit_handler(G(AIAttackVars, R7), G(BattleObject, R5), R3, &R1);
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_attackChooseAndReservePanel_810D280 ── */
AiPanelPosition choose_ai_target_panel(u32 target, u32 chooser, u32 requiredFlags, u32 excludedFlags,
                                       BattleObject *object, AIAttackVars *vars);
bool object_can_move(BattleObject *object);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* Tries to start an attack for this battle object: lets the attack's chooser pick a panel, by the flag words of the object's
 * alliance, reserves it and starts the attack. Without a panel, or when the object cannot move, the attack ends. Returns the
 * value left in r1. */
u32 try_start_attack_battle_attackChooseAndReservePanel_810D280(BattleObject *object, AIAttackVars *vars) {
    if (object_can_move(object)) {
        const Rec_byte_810D2D4 *panelFlags = &byte_810D2D4[object->Alliance];
        AiPanelPosition panel = choose_ai_target_panel((uintptr_t)vars->TargetObjectPtr, vars->PanelChooseCallback,
                                                       panelFlags->unk_00, panelFlags->unk_04, object, vars);
        if (panel.x != 0) {
            object->FuturePanelX = panel.x;
            object->FuturePanelY = panel.y;
            reserve_panel(panel.x, panel.y, (ObjectHeader *)object);
            object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, object);
            SetFlagResult flags = object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, object);
            object->CurAnim = 1;
            vars->StepTimer = AI_ATTACK_STEP_TIMER_SNAKE_ARM_PART_START;
            vars->StepAndInitFlag = AI_ATTACK_STEP_START;
            return (uintptr_t)flags.collisionData;
        }
    }
    vars->AttackSucceeded = 0;
    return exit_attack_state_object_exitAttackState(object).ai_or_collision_data;
}

/* battle_attackChooseAndReservePanel_810D280(r5 = object, r7 = attack vars) -> r1 */
Next battle_attackChooseAndReservePanel_810D280(void) {
    R1 = try_start_attack_battle_attackChooseAndReservePanel_810D280(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── battle_attackWarpToReservedPanel_810D2E4 ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    FUTURE_PANEL_EFFECT = 0x15,    /* effect shown over the destination panel */
    DEPARTURE_EFFECT = 0x14,       /* effect left where the object was before moving */
    EFFECT_HEIGHT = 16 << 16,      /* 16 pixels in 16.16 fixed point */
    FLAG_CLEARED_ON_ARRIVAL = 0x40 /* object flag dropped once the move is done */
};

/* Spawn an effect over the panel the object is moving to.
 * The effect's position is stored for the caller before spawning, since the spawn may replace it. */
static void spawn_future_panel_effect(BattleObject *obj, u32 *effectXOrCollision, u32 *effectZ) {
    u32 futureX = obj->FuturePanelX;
    u32 futureY = obj->FuturePanelY;
    PanelPos_object_getCoordinatesForPanels coords = panel_to_screen_coords(futureX, futureY);
    SpawnedBattleObject spawn = spawn_effect_object_0_report(coords.x, coords.y, EFFECT_HEIGHT, FUTURE_PANEL_EFFECT);
    *effectXOrCollision = spawn.list_head_or_slot_map;
    *effectZ = spawn.z_or_pool_end;
}

/* Count down the attack's step timer. When it reaches zero, commit the object's
 * future panel and start its next animation.
 * The two output words are left alone unless an effect is spawned or the move is committed. */
void update_attack_step(BattleObject *obj, Rec_update_attack_step_attack_vars *attack_vars, u32 *effectXOrCollision,
                        u32 *effectZ) {
    if (attack_vars->StepTimer == AI_ATTACK_STEP_TIMER_BRIEF_PAUSE) {
        spawn_future_panel_effect(obj, effectXOrCollision, effectZ);
    }

    /* Read the timer again: the effect above may have run. */
    if (--attack_vars->StepTimer != 0) {
        return;
    }

    /* Timer expired: spawn an effect just above the object's position. */
    u32 posX = obj->XCoord;
    u32 posY = obj->YCoord;
    u32 posZ = obj->ZCoord + EFFECT_HEIGHT;
    *effectXOrCollision = posX;
    *effectZ = posZ;
    spawn_effect_object_0(posX, posY, posZ, DEPARTURE_EFFECT);

    /* Commit the future panel as the current panel and release its reservation. */
    u32 futureX = obj->FuturePanelX;
    obj->PanelX = futureX;
    u32 futureY = obj->FuturePanelY;
    obj->PanelY = futureY;
    remove_panel_reserve(futureX, futureY, (uintptr_t)obj);

    set_coordinates_from_panels(obj);
    update_collision_panels_object_updateCollisionPanels(obj);
    clear_object_flags(FLAG_CLEARED_ON_ARRIVAL, obj);
    SetFlagResult moving = object_set_flag1(1u << OBJECT_FLAGS_CURRENTLY_MOVING_1_BIT, obj);
    *effectXOrCollision = (uintptr_t)moving.collisionData;

    /* Switch to the waiting animation and reset the attack's timer and attack step. */
    obj->CurAnim = CUR_ANIM_ANIM_WAIT;
    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_STANDARD;
    attack_vars->StepAndInitFlag = AI_ATTACK_STEP_NEXT_STEP;
}

/* The original keeps r4 and r5, which the effect spawn code can change,
 * so the adapter restores both to their entry values before returning. */
Next battle_attackWarpToReservedPanel_810D2E4(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    update_attack_step(G(BattleObject, R5), G(Rec_update_attack_step_attack_vars, R7), &R1, &R3);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── object_updateAttackStepTimer ── */
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);

enum {
    ATTACK_COUNTER_TIME = 0x14, /* counter time given to the object at the intro wait step */
};

/* Values the counter time setup leaves for the caller; passed through when it does not run. */

/* object_updateAttackStepTimer (0810D34C): counts down the attack step timer.
 * At the intro wait step it sets the object's counter time. When the timer reaches 0 it
 * switches the object to animation 4, reloads the timer from AttackDuration, and resets the
 * charge cycles, scratch var and attack step. */
u32 update_attack_step_timer_object_updateAttackStepTimer(BattleObject *battery_object, AIAttackVars *attack_vars,
                                                          u32 actor_type_or_mask, u32 collision_address) {
    u32 result = actor_type_or_mask;

    if (attack_vars->StepTimer == AI_ATTACK_STEP_TIMER_INTRO_WAIT) {
        CounterResult counter = set_counter_time(ATTACK_COUNTER_TIME, battery_object, collision_address);
        result = counter.actor_type_or_mask;
    }

    /* The timer is read again here: the call above may have changed it. */
    if (--attack_vars->StepTimer != 0) {
        return result;
    }

    /* Timer expired: start the next attack phase. */
    battery_object->CurAnim = CUR_ANIM_DESPAWN;
    attack_vars->StepTimer = attack_vars->AttackDuration;
    attack_vars->ChargeCycles = 0;
    attack_vars->ScratchVarWord = 1;
    attack_vars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
    return result;
}

Next object_updateAttackStepTimer(void) {
    u32 result =
        update_attack_step_timer_object_updateAttackStepTimer(G(BattleObject, R5), G(AIAttackVars, R7), R1, R3);
    R1 = result;
    RETURN_TO_CALLER();
}

/* ── battle_attackRunTierHandlerWithSfx_810D378 ── */
CollisionRegionResult spawn_target_region(u32 param, u32 spawn_z, BattleObject *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void tick_target_invulnerability(BattleObject *object, AIAttackVars *attack_vars, u32 *last_flag);
u32 advance_charge_cycle(Rec_advance_charge_cycle_attack_vars *attack_vars, u32 region_arg, BattleObject *object);
u32 spawn_ai_target_region(u32 region_arg, BattleObject *object);
bool attack_step_check(const Rec_attack_step_check_attackVars *attackVars, BattleObject *battleObj, u32 *result);

/* The attack of each difficulty (aiDifficultyAttackHandlers_810D3B8: 0810D3EB, 0810D415, 0810D41F, 0810D445, 0810D44F,
 * 0810D3EB) */
enum {
    DIFFICULTY_ATTACK_INVULNERABLE = 0,
    DIFFICULTY_ATTACK_REGION = 1,
    DIFFICULTY_ATTACK_CHARGE = 2,
    DIFFICULTY_ATTACK_AI_REGION = 3,
    DIFFICULTY_ATTACK_HEAL = 4,
    DIFFICULTY_ATTACK_INVULNERABLE_AGAIN = 5
};

enum {
    REGION_ATTACK_PARAM = 0x23,
    ATTACK_SOUND_PERIOD = 0x40, /* frames between two sounds */
    ATTACK_END_FRAMES = 0x28,
    ATTACK_STEP_END = 0x10
};

/* One frame of the attack that belongs to this difficulty. Returns what it leaves for the caller. */
static u32 run_difficulty_attack(AIAttackVars *attack_vars, BattleObject *object, u32 spawn_z) {
    u32 left_value = A_aiDifficultyAttackHandlers_810D3B8;
    switch (attack_vars->AttackVariant) {
    case DIFFICULTY_ATTACK_INVULNERABLE:
    case DIFFICULTY_ATTACK_INVULNERABLE_AGAIN:
        tick_target_invulnerability(object, attack_vars, &left_value);
        break;
    case DIFFICULTY_ATTACK_REGION:
        left_value = spawn_target_region(REGION_ATTACK_PARAM, spawn_z, object).panel_x;
        break;
    case DIFFICULTY_ATTACK_CHARGE:
        left_value = advance_charge_cycle((Rec_advance_charge_cycle_attack_vars *)attack_vars, spawn_z, object);
        break;
    case DIFFICULTY_ATTACK_AI_REGION:
        left_value = spawn_ai_target_region(spawn_z, object);
        break;
    case DIFFICULTY_ATTACK_HEAL: {
        u32 unhealed_value;
        if (attack_step_check((Rec_attack_step_check_attackVars *)attack_vars, object, &unhealed_value)) {
            left_value = SECOND_NAME_RANGE_LOW;
        }
        break;
    }
    default: /* no such difficulty in the table */
        break;
    }
    return left_value;
}

/* AI attack step: run the attack of this difficulty, play its sound every time the sound countdown ends, and when the
 * step timer runs out reset the object's animation and go to the last step. */
/* Returns what the last call leaves for the caller. */
u32 update_difficulty_attack(AIAttackVars *attack_vars, BattleObject *battle_object, u32 spawn_z) {
    u32 left_value = run_difficulty_attack(attack_vars, battle_object, spawn_z);

    attack_vars->ScratchVarWord--;
    if (attack_vars->ScratchVarWord == 0) {
        attack_vars->ScratchVarWord = ATTACK_SOUND_PERIOD;
        play_sound_effect(difficulty_attack_sounds[attack_vars->AttackVariant], 0);
        left_value = (uintptr_t)difficulty_attack_sounds;
    }

    attack_vars->StepTimer--;
    if (attack_vars->StepTimer == 0) {
        battle_object->CurAnim = 0;
        attack_vars->StepTimer = ATTACK_END_FRAMES;
        attack_vars->StepAndInitFlag = ATTACK_STEP_END;
    }
    return left_value;
}

/* battle_attackRunTierHandlerWithSfx_810D378(r3 = spawn height, r5 = battle object, r7 = AI attack vars) */
Next battle_attackRunTierHandlerWithSfx_810D378(void) {
    R1 = update_difficulty_attack(G(AIAttackVars, R7), G(BattleObject, R5), R3);
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackStepTimerHandler_810D3EA ── */
void clear_ai_attack_invulnerables(AIAttackVars *vars, BattleObject *attacker);
u32 make_targets_invulnerable(BattleObject *attacker, AIAttackVars *attack_vars);

enum { LAST_STEP_TICK = 1 };

/* Attack step: once, give the attack's targets the longest invulnerability and raise the flag word the attack was
 * given (StepInitialized serves as the "already done" flag). On the step timer's last tick, take both back.
 * last_flag receives the flag word's new value; it is not written on the other frames. */
void tick_target_invulnerability(BattleObject *object, AIAttackVars *attack_vars, u32 *last_flag) {
    /* PanelParamFlags2 holds panel flags or an object for other attacks, and here the address of a flag word */
    u32 *flag_word = (u32 *)(uintptr_t)attack_vars->PanelParamFlags2;

    if (attack_vars->StepTimer == LAST_STEP_TICK) {
        clear_ai_attack_invulnerables(attack_vars, object);
        *last_flag = false;
        *flag_word = false;
    } else if (attack_vars->StepInitialized == 0) {
        attack_vars->StepInitialized = 1;
        make_targets_invulnerable(object, attack_vars);
        *last_flag = true;
        *flag_word = true;
    }
}

/* battle_aiAttackStepTimerHandler_810D3EA(r5 = battle object, r7 = AI attack vars) -> r1 */
Next battle_aiAttackStepTimerHandler_810D3EA(void) {
    tick_target_invulnerability(G(BattleObject, R5), G(AIAttackVars, R7), &R1);
    RETURN_TO_CALLER();
}

/* ── battle_aiAttackHandlerArg23_810D414 ── */
CollisionRegionResult spawn_target_region(u32 param, u32 spawn_z, BattleObject *object);

enum { TARGET_REGION_PARAM_23 = 0x23 };

/* battle_aiAttackHandlerArg23_810D414(r3 = spawn height, r5 = battle object) -> r0 = the region's object, r1 */
Next battle_aiAttackHandlerArg23_810D414(void) {
    CollisionRegionResult region = spawn_target_region(TARGET_REGION_PARAM_23, R3, G(BattleObject, R5));
    R0 = (u32)(uintptr_t)region.object;
    R1 = region.panel_x;
    RETURN_TO_CALLER();
}

/* ── battle_tickChargeCyclesWithShake_810D41E ── */
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
CollisionRegionResult spawn_target_region(u32 param, u32 spawn_z, BattleObject *object);

enum {
    CHARGE_FIRST_TICK = 1,
    CHARGE_CYCLE_TICKS = 0x16,
    CHARGE_SHAKE_MAGNITUDE = 3,
    CHARGE_SHAKE_DURATION = 0x12,
    CHARGE_REGION_PARAM = 0x43,
};

/* Advance the charge counter in the AI attack vars by one tick. On the first tick
 * (counter was 0) start the charge-up camera shake. Once the counter reaches the
 * end of the cycle it wraps back to 0. Then spawn the attack's target region.
 * Returns panel_x, from spawn_target_region(). */
u32 advance_charge_cycle(Rec_advance_charge_cycle_attack_vars *attack_vars, u32 region_arg, BattleObject *object) {
    u32 cycles = attack_vars->ChargeCycles + 1;
    attack_vars->ChargeCycles = cycles;

    if (cycles == CHARGE_FIRST_TICK) {
        camera_initShakeEffect(CHARGE_SHAKE_MAGNITUDE, CHARGE_SHAKE_DURATION);
    } else if (cycles >= CHARGE_CYCLE_TICKS) {
        attack_vars->ChargeCycles = 0;
    }

    return spawn_target_region(CHARGE_REGION_PARAM, region_arg, object).panel_x;
}

/* battle_tickChargeCyclesWithShake_810D41E(r3, r5 = object, r7 = attack vars) -> r1 */
Next battle_tickChargeCyclesWithShake_810D41E(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7, savedLR = LR;
    R1 = advance_charge_cycle(G(Rec_advance_charge_cycle_attack_vars, R7), R3, G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    LR = savedLR;
    RETURN_TO_CALLER();
}

/* ── battle_callSub810D476With33_810D444 ── */
CollisionRegionResult spawn_target_region(u32 param, u32 spawn_z, BattleObject *object);

enum {
    TARGET_REGION_PARAM = 0x33, /* the parameter this AI routine gives its target region */
};

/* Spawn a battle target region for the object, with this routine's fixed parameter.
 * The second argument of the spawn is passed on from the caller unchanged.
 * Returns panel_x, from spawn_target_region(). */
u32 spawn_ai_target_region(u32 region_arg, BattleObject *object) {
    return spawn_target_region(TARGET_REGION_PARAM, region_arg, object).panel_x;
}

/* battle_callSub810D476With33_810D444(r3, r5 = object) */
Next battle_callSub810D476With33_810D444(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7, savedLR = LR;
    R1 = spawn_ai_target_region(R3, G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    LR = savedLR;
    RETURN_TO_CALLER();
}

/* ── battle_aiCallSub810D516AtTimer19_810D44E ── */
void heal_targets_in_name_range(BattleObject *attacker);

enum {
    HEAL_STEP_TIMER = 0x19 /* step timer value on which the targets are healed */
};

/* Attack step: when the step-initialized flag is 0 and the step timer is exactly
 * HEAL_STEP_TIMER, mark the battle object's phase as initialized and heal the
 * targets. Otherwise write no memory and call nothing.
 *
 * result receives the value that failed a check. It is not written on the heal
 * path, so it keeps what the heal routine left there. Returns whether it healed.
 *
 * Known gap: on the heal path the original's flags come from the heal routine;
 * here they are reported as an equal compare. */
bool attack_step_check(const Rec_attack_step_check_attackVars *attackVars, BattleObject *battleObj, u32 *result) {
    u8 element = attackVars->StepInitialized;
    if (element != 0) {
        *result = element;
        return false;
    }

    u16 stepTimer = attackVars->StepTimer;
    if (stepTimer != HEAL_STEP_TIMER) {
        *result = stepTimer;
        return false;
    }

    battleObj->PhaseInitialized = 1;
    heal_targets_in_name_range(battleObj);
    return true;
}

/* battle_aiCallSub810D516AtTimer19_810D44E(r5 = battle object, r7 = AI attack vars) -> r0 */
Next battle_aiCallSub810D516AtTimer19_810D44E(void) {
    bool healed = attack_step_check(G(Rec_attack_step_check_attackVars, R7), G(BattleObject, R5), &R0);
    R1 = set_or_kept(healed, SECOND_NAME_RANGE_LOW, R1);
    RETURN_TO_CALLER();
}

/* ── battle_tickStepTimerAndExitAttack_810D466 ── */
ExitAttackResult exit_attack_state_object_exitAttackState(BattleObject *battle_object);

/* The two values the caller gets back from ticking the attack step timer. */

/* Count down the attack step timer in the AI attack vars. When it reaches zero,
 * end the current attack state. While the timer runs, both values stay as passed in. */
AttackTimerExitOutputs tick_attack_step_timer_sub_810D466(BattleObject *battle_object, AIAttackVars *attack_vars,
                                                          AttackTimerExitOutputs outputs) {
    if (--attack_vars->StepTimer == 0) {
        ExitAttackResult exited = exit_attack_state_object_exitAttackState(battle_object);
        outputs.exit_value = exited.ai_or_collision_data;
        outputs.ai_data = (outputs.ai_data & exited.keep_mask) | exited.ai_data;
    }
    return outputs;
}

/* battle_tickStepTimerAndExitAttack_810D466(r5 = battle object, r7 = attack vars) -> r1 r3 */
Next battle_tickStepTimerAndExitAttack_810D466(void) {
    AttackTimerExitOutputs result =
        tick_attack_step_timer_sub_810D466(G(BattleObject, R5), G(AIAttackVars, R7), (AttackTimerExitOutputs){R1, R3});
    R1 = result.exit_value;
    R3 = result.ai_data;
    RETURN_TO_CALLER();
}

/* ── battle_spawnCollisionRegionWithArgShl8_810D476 ── */
/* object_spawnCollisionRegion: its result type comes from the headers */
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

enum {
    TARGET_REGION_PARAMS_BASE = 0x2D00FF00,  /* fixed part of the region's spawn parameter word */
    TARGET_REGION_ALLIANCE_COMPLEMENT = 0x85 /* the owner's alliance is subtracted from this and added to the word */
};

/* Spawn a collision region at panel (1, 1) with the object's element and no damage.
 * The spawn parameter word depends on the object's alliance. */
CollisionRegionResult spawn_target_region(u32 param, u32 spawn_z, BattleObject *object) {
    u32 alliance = object->Alliance;
    u32 element = object->Element;
    u32 spawn_params = TARGET_REGION_PARAMS_BASE + (TARGET_REGION_ALLIANCE_COMPLEMENT - alliance);

    return spawn_collision_region_impl(1, 1, element, spawn_z, spawn_params, object, 0, param << 8);
}

/* The same spawn for callers that need nothing back. */
void spawn_battle_target_region(u32 param, u32 spawn_z, BattleObject *object) {
    spawn_target_region(param, spawn_z, object);
}

/* battle_spawnCollisionRegionWithArgShl8_810D476(r0 = param, r3 = spawn z, r5 = object) -> r1 */
Next battle_spawnCollisionRegionWithArgShl8_810D476(void) {
    u32 savedLR = LR;
    CollisionRegionResult res = spawn_target_region(R0, R3, G(BattleObject, R5));
    R1 = res.panel_x;
    LR = savedLR;
    RETURN_TO_CALLER();
}

/* ── battle_getAttackTargetCountByNameRange ── */
u32 collect_enemies_in_name_range(BattleObject **outList, s32 minNameId, s32 maxNameId, u32 actorSetIndex);

enum {
    /* Name ID ranges of the two categories of enemy objects that are counted. */
    FIRST_NAME_RANGE_LOW = 1,
    FIRST_NAME_RANGE_HIGH = 0x36,
    /* Actor slots of the opposing side that each search scans. */
    SCANNED_ENEMY_SLOTS = 4
};

/* Counts the enemy objects matching two name ranges for the attacker's alliance.
 * The pointers of the first category are written to the output list first; the
 * second category continues after them (4 bytes per entry). */
u32 count_attack_targets(BattleObject **outList, BattleObject *attacker) {
    u32 firstCount =
        collect_enemies_in_name_range(outList, FIRST_NAME_RANGE_LOW, FIRST_NAME_RANGE_HIGH, attacker->Alliance);
    u32 secondCount = collect_enemies_in_name_range(outList + firstCount, SECOND_NAME_RANGE_LOW, SECOND_NAME_RANGE_HIGH,
                                                    attacker->Alliance);

    return secondCount + firstCount;
}

/* battle_getAttackTargetCountByNameRange(output list, attacker) -> count;
 * also leaves the second search's name range and the scanned slot count behind */
Next battle_getAttackTargetCountByNameRange(void) {
    R0 = count_attack_targets(G(BattleObject *, R0), G(BattleObject, R5));
    R1 = SECOND_NAME_RANGE_LOW;
    R2 = SECOND_NAME_RANGE_HIGH;
    R3 = SCANNED_ENEMY_SLOTS;
    RETURN_TO_CALLER();
}

/* ── battle_setTargetsInvulnerableTimeMax_810D4BA ── */
u32 count_attack_targets(BattleObject **outList, BattleObject *attacker);
void set_invulnerable_time_object_setInvulnerableTime(BattleObject *obj, u16 frames);

enum {
    INVULNERABLE_TIME_MAX = 0xFFFF,
    TARGET_LIST_SIZE = 8 /* entries of the target list */
};

/* Make the attack's targets invulnerable for the longest time and note in the attack's parameter that there is at
 * least one. Returns how many there are. */
u32 make_targets_invulnerable(BattleObject *attacker, AIAttackVars *attack_vars) {
    BattleObject *target_list[TARGET_LIST_SIZE];
    u32 target_count = count_attack_targets(target_list, attacker);
    if (target_count != 0) {
        attack_vars->AiAttackParamWord = true;
    }
    for (u32 i = 0; i < target_count; i++) {
        set_invulnerable_time_object_setInvulnerableTime(target_list[i], INVULNERABLE_TIME_MAX);
    }
    return target_count;
}

/* battle_setTargetsInvulnerableTimeMax_810D4BA(r5 = acting object, r7 = its AI attack vars) -> r0 = 0, r1 */
Next battle_setTargetsInvulnerableTimeMax_810D4BA(void) {
    u32 target_count = make_targets_invulnerable(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = 0;
    R1 = set_or_kept(target_count != 0, true, SECOND_NAME_RANGE_LOW);
    RETURN_TO_CALLER();
}

/* ── object_clearAiAttackInvulnerables ── */
u32 count_attack_targets(BattleObject **outList, BattleObject *attacker);
void clear_invulnerable_time(BattleObject *object);

enum { ATTACK_TARGET_SLOTS = 8 };

/* End the invulnerability of every target of an AI attack, once: the attack's AiAttackParam asks for it. */
void clear_ai_attack_invulnerables(AIAttackVars *vars, BattleObject *attacker) {
    BattleObject *targets[ATTACK_TARGET_SLOTS];

    if (vars->AiAttackParam == 0) {
        return;
    }
    vars->AiAttackParam = 0;

    u32 count = count_attack_targets(targets, attacker);
    for (u32 i = 0; i < count; i++) {
        clear_invulnerable_time(targets[i]);
    }
}

/* object_clearAiAttackInvulnerables(r5 = attacker, r7 = attack vars) */
Next object_clearAiAttackInvulnerables(void) {
    clear_ai_attack_invulnerables(G(AIAttackVars, R7), G(BattleObject, R5));
    SET_FLAGS_CMP(1, 0); /* every path ends with C set and V clear */
    RETURN_TO_CALLER();
}

/* ── battle_addMaxHPToTargetsWithEffect_810D516 ── */
u32 count_attack_targets(BattleObject **outList, BattleObject *attacker);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
void object_add_hp(BattleObject *object, s32 amount);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    HEALED_TARGET_SLOTS = 4, /* the two name ranges do not overlap, so each of the four slots counts once */
    HEAL_EFFECT_PARAMS = 6
};

/* Heal every enemy virus and navi the attacker can target by its full HP, each with an effect, and play the sound. */
void heal_targets_in_name_range(BattleObject *attacker) {
    BattleObject *targets[HEALED_TARGET_SLOTS];
    u32 count = count_attack_targets(targets, attacker);

    for (u32 i = 0; i < count; i++) {
        BattleObject *target = targets[i];
        spawn_effect_object_0(target->XCoord, target->YCoord, target->ZCoord, HEAL_EFFECT_PARAMS);
        object_add_hp(target, target->MaxHP);
    }
    if (count != 0) {
        play_sound_effect(SOUND_UNK_8A, SECOND_NAME_RANGE_HIGH);
    }
}

/* battle_addMaxHPToTargetsWithEffect_810D516(r5 = acting object) -> r1 */
Next battle_addMaxHPToTargetsWithEffect_810D516(void) {
    u32 saved_r5 = R5;
    heal_targets_in_name_range(G(BattleObject, R5));
    R1 = SECOND_NAME_RANGE_LOW;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── sub_810D590 ── */
void clear_ai_attack_invulnerables(AIAttackVars *vars, BattleObject *attacker);
void update_object_dispatch_phase(BattleObject *object, u32 handler_param_a, u32 handler_param_b);

/* One frame of a battle object. In the first phase it first ends the invulnerability of its attack. The two
 * parameters are for the phase handler. */
static void update_battle_object_phase(AIAttackVars *vars, BattleObject *object, u32 handler_param_a,
                                       u32 handler_param_b) {
    if (object->CurPhase == 0) {
        clear_ai_attack_invulnerables(vars, object);
        object->ExtraWord60 = 0;
    }
    update_object_dispatch_phase(object, handler_param_a, handler_param_b);
}

Next sub_810D590(void) {
    u32 object = R5;
    update_battle_object_phase(G(AIAttackVars, R7), G(BattleObject, object), R2, R3);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_runAiFrameAndPostStep_810D5A6 ── */
void clear_ai_attack_invulnerables(AIAttackVars *vars, BattleObject *attacker);
u32 make_targets_invulnerable(BattleObject *attacker, AIAttackVars *attack_vars);
AiInitResult battleObject_initAndRunAI(BattleObject *obj, u32 aiData, u32 attackVars, u32 collisionData);

enum { AI_STEP_GATE_FLAG = 0x800 /* the object flag the AI step tests last */ };

/* Run one AI step of the object.
 * The attack's targets stop being invulnerable before the object's first step and are made invulnerable again after
 * every step, when the object has such an attack. Returns a leftover of the last routine that ran. */
static u32 run_ai_step_and_protect_targets(AIData *ai_data, BattleObject *object, AIAttackVars *attack_vars,
                                           u32 collision_address) {
    if (object->PhaseInitialized == 0 && object->ExtraWord60 != 0) {
        clear_ai_attack_invulnerables(attack_vars, object);
    }

    battleObject_initAndRunAI(object, (uintptr_t)ai_data, (uintptr_t)attack_vars, collision_address);
    u32 last_value = AI_STEP_GATE_FLAG;

    if (object->CurAction != CUR_ACTION_WAIT_ANIM && object->ExtraWord60 != 0) {
        last_value = make_targets_invulnerable(object, attack_vars) != 0 ? true : SECOND_NAME_RANGE_LOW;
    }
    return last_value;
}

/* battleObject_runAiFrameAndPostStep_810D5A6(r4 = AI data, r5 = battle object, r7 = attack vars, r8 = collision data) -> r1 */
Next battleObject_runAiFrameAndPostStep_810D5A6(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    R1 = run_ai_step_and_protect_targets(G(AIData, R4), G(BattleObject, R5), G(AIAttackVars, R7), R8);
    R4 = saved_r4, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_objThinkCustom ── */
void clear_ai_attack_invulnerables(AIAttackVars *vars, BattleObject *attacker);
u32 make_targets_invulnerable(BattleObject *attacker, AIAttackVars *attack_vars);
PendingCommitResult commit_pending_state(u32 ai_data, BattleObject *object, u32 ai_state, u32 collision_data,
                                         bool overflow);

enum {
    COMMIT_WAIT_FLAG = 0x10000, /* the object flag the commit tests last */
    ACTION_AFTER_COMMIT = 6
};

/* Commit the object's pending state.
 * The attack's targets stop being invulnerable before the object's first step and are made invulnerable again after
 * every step, when the object has such an attack. Returns a leftover of the last routine that ran. */
static u32 commit_state_and_protect_targets(AIData *ai_data, BattleObject *object, AIAttackVars *attack_vars,
                                            u32 collision_address) {
    if (object->PhaseInitialized == 0 && object->ExtraWord60 != 0) {
        clear_ai_attack_invulnerables(attack_vars, object);
    }

    commit_pending_state((uintptr_t)ai_data, object, (uintptr_t)attack_vars, collision_address, false);
    u32 last_value = COMMIT_WAIT_FLAG;

    if (object->CurAction != ACTION_AFTER_COMMIT && object->ExtraWord60 != 0) {
        last_value = make_targets_invulnerable(object, attack_vars) != 0 ? true : SECOND_NAME_RANGE_LOW;
    }
    return last_value;
}

/* battle_objThinkCustom(r4 = AI data, r5 = battle object, r7 = attack vars, r8 = collision data) -> r1 */
Next battle_objThinkCustom(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    R1 = commit_state_and_protect_targets(G(AIData, R4), G(BattleObject, R5), G(AIAttackVars, R7), R8);
    R4 = saved_r4, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_virusHoverBobHandler_810D5F6 ── */
void clear_ai_attack_invulnerables(AIAttackVars *vars, BattleObject *attacker);
u32 make_targets_invulnerable(BattleObject *attacker, AIAttackVars *attack_vars);
HoverBobResult hover_bob_update(BattleObject *object, u32 attack_vars, u32 collision_address);

enum { ACTION_AFTER_HOVER = 7 };

/* Move the hovering virus up or down one step.
 * The attack's targets stop being invulnerable before the object's first step and are made invulnerable again after
 * every step, when the object has such an attack. Returns a leftover of the last routine that ran. */
static u32 hover_step_and_protect_targets(BattleObject *object, AIAttackVars *attack_vars, u32 collision_address) {
    if (object->PhaseInitialized == 0 && object->ExtraWord60 != 0) {
        clear_ai_attack_invulnerables(attack_vars, object);
    }

    u32 last_value = hover_bob_update(object, (uintptr_t)attack_vars, collision_address).collision_flags;

    if (object->CurAction != ACTION_AFTER_HOVER && object->ExtraWord60 != 0) {
        last_value = make_targets_invulnerable(object, attack_vars) != 0 ? true : SECOND_NAME_RANGE_LOW;
    }
    return last_value;
}

/* battle_virusHoverBobHandler_810D5F6(r5 = battle object, r7 = attack vars, r8 = collision data) -> r1 */
Next battle_virusHoverBobHandler_810D5F6(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    R1 = hover_step_and_protect_targets(G(BattleObject, R5), G(AIAttackVars, R7), R8);
    R4 = saved_r4, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_aiSetAttackByCounter_810D61E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_810D61E(BattleObject *object) {
    return object_read_flags(object);
}

u32 set_attack_zero(u32 attack, BattleObject *object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_sub_810D61E(u32 attack, BattleObject *object) {
    set_attack_zero(attack, object);
}

enum {
    COUNTED_ATTACKS_PER_CYCLE = 3,        /* counted attacks before the cycle's special one */
    SPECIAL_ATTACK_OBJECT_FLAGS = 0xA000, /* object flags that select the timed special attack */

    ATTACK_TIMED_SPECIAL = 9,
    ATTACK_COUNTED = 10,
    ATTACK_PLAIN_SPECIAL = 11,

    COUNTED_DIFFICULTY_TIER = 3,
    COUNTED_ATTACK_BOOST = 0x14,
    COUNTED_TIMER_OR_CYCLES = 0x15,
    COUNTED_STEP_INDEX = 2,
    COUNTED_SCRATCH_VALUE = 0xC,
    COUNTED_ATTACK_PARAM = 0xE
};

/* AI data block with the AI state that follows the AI data header, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x80];
    AIState State;
} AIDataWithState;

/* Panel-choose callback used by every AI attack: virusAI_choosePanel_810D69A, with the Thumb bit set. */
static void set_panel_choose_callback(Rec_set_panel_choose_callback_attackVars *attackVars) {
    attackVars->PanelChooseCallback = A_virusAI_choosePanel_810D69A + 1;
}

/* Starts the next AI attack for a battle object, filling the AI attack-vars block.
 * Every path ends by setting the object's attack. */
static void start_ai_attack(BattleObject *battleObject, Rec_set_panel_choose_callback_attackVars *attackVars) {
    AIData *aiData = battleObject->AIDataPtr;
    AIState *aiState = &((AIDataWithState *)aiData)->State;
    u8 aiVersion = aiData->Version_16;
    u8 attackCounter = aiState->AttackCounter;

    if (attackCounter >= COUNTED_ATTACKS_PER_CYCLE) {
        /* Every fourth attack: reset the counter, then pick the flagged or plain variant. */
        aiState->AttackCounter = 0;

        if (call_object_getFlag_sub_810D61E(battleObject) & SPECIAL_ATTACK_OBJECT_FLAGS) {
            /* Flagged object: short timed attack. */
            attackVars->StepTimer = AI_ATTACK_STEP_TIMER_WAIT_LONG;
            call_object_setAttack0_sub_810D61E(ATTACK_TIMED_SPECIAL, battleObject);
        } else {
            /* Plain variant: duration from the per-version table. */
            set_panel_choose_callback(attackVars);
            attackVars->AiDifficultyTier = aiVersion;
            attackVars->AttackDuration = byte_810D58A[aiVersion];
            attackVars->PanelParamFlags2 = (uintptr_t)battleObject->ExtraVars;
            call_object_setAttack0_sub_810D61E(ATTACK_PLAIN_SPECIAL, battleObject);
        }
    } else {
        /* Normal attack: advance the counter and set up the full attack state. */
        aiState->AttackCounter = attackCounter + 1;
        set_panel_choose_callback(attackVars);
        attackVars->AttackDuration = aiAttackDurationByVersion_810D584[aiVersion];
        attackVars->AiDifficultyTier = COUNTED_DIFFICULTY_TIER;
        attackVars->AttackBoost2 = COUNTED_ATTACK_BOOST;
        attackVars->TimerOrCycles = COUNTED_TIMER_OR_CYCLES;
        attackVars->SubStepIndex = 1;
        attackVars->AttackStepIndex = COUNTED_STEP_INDEX;
        attackVars->ScratchVar = COUNTED_SCRATCH_VALUE;
        attackVars->AiAttackParam = COUNTED_ATTACK_PARAM;
        call_object_setAttack0_sub_810D61E(ATTACK_COUNTED, battleObject);
    }
}

/* battle_aiSetAttackByCounter_810D61E(r5 = battle object, r7 = AI attack vars) */
Next battle_aiSetAttackByCounter_810D61E(void) {
    start_ai_attack(G(BattleObject, R5), G(Rec_set_panel_choose_callback_attackVars, R7));
    RETURN_TO_CALLER();
}

/* ── virusAI_choosePanel_810D69A ── */
u32 object_read_flags(BattleObject *object);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelDraw draw_flagged_panel_with_seed_sign(u32 panel_x, u32 panel_y, u32 arg2, u32 arg3, const s8 *table,
                                            BattleObject *enemy_object, u32 *seed_sign);

/* Object flag bit 14: when set, the object stands on the panel it reports in its own
 * PanelX/PanelY fields. When clear, the panel comes from the alliance-dependent check. */
#define OBJECT_FLAG_DIRECT_PANEL (1u << 14)

typedef struct {
    u32 x;
    u32 y;
    u32 yMask;        /* bits of y to report; the others stay as the panel check left them */
    u32 quotient;     /* random quotient from the panel check */
    u32 quotientMask; /* bits of quotient to report; the others stay as they were left */
} PanelChoice_virusAI_choosePanel_810D69A;

/* Returns the panel an object should choose. The alliance-dependent flag check
 * (used when OBJECT_FLAG_DIRECT_PANEL is clear) may replace the position with
 * its own result, otherwise the object's own panel is returned. The offset list
 * address keeps the value passed in when the check does not run.
 * quotient_value is set from the last panel_flag_check call; it stays as it is when there is none. */
static PanelChoice_virusAI_choosePanel_810D69A chooseObjectPanel(BattleObject *object, const u32 *paramTable,
                                                                 const s8 *offsetTable, u32 *quotient_value) {
    PanelChoice_virusAI_choosePanel_810D69A choice;
    choice.yMask = ~0u;
    choice.quotient = 0;
    choice.quotientMask = 0;

    u32 objectFlags = object_read_flags(object);

    /* Flag set: the object is already on its panel. */
    if (objectFlags & OBJECT_FLAG_DIRECT_PANEL) {
        choice.x = object->PanelX;
        choice.y = object->PanelY;
        return choice;
    }

    /* Flag clear: look up alliance-dependent panel parameters and run the panel flag check. */
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    PanelParamPair params = get_alliance_dependent_panel_param_args(paramTable, object);
    u32 seed_sign = 0;
    PanelDraw panel_draw =
        draw_flagged_panel_with_seed_sign(panelX, panelY, params.param, params.args, offsetTable, object, &seed_sign);
    *quotient_value =
        (panel_draw.panel.quotient & panel_draw.panel.keepMask) | (seed_sign & ~panel_draw.panel.keepMask);
    PanelFlagResult_panelFlagCheck_8015D80 check = panel_draw.panel;

    choice.quotient = check.quotient;
    choice.quotientMask = check.keepMask;

    /* Check returned non-zero: use its result position. */
    if (check.resultBits != 0) {
        choice.x = check.resultBits;
        choice.y = check.pickedY;
        choice.yMask = check.keepMask;
        return choice;
    }

    /* Check returned zero: fall back to the object's own panel. */
    choice.x = object->PanelX;
    choice.y = object->PanelY;
    return choice;
}

/* virusAI_choosePanel_810D69A: r5 = battle object -> r0 = panel X, r1 = panel Y */
Next virusAI_choosePanel_810D69A(void) {
    PanelChoice_virusAI_choosePanel_810D69A choice =
        chooseObjectPanel(G(BattleObject, R5), G(u32, A_byte_810D6D4), G(s8, A_byte_810D6C8), &R3);
    R0 = choice.x;
    R1 = (choice.y & choice.yMask) | (R1 & ~choice.yMask);
    R3 = (choice.quotient & choice.quotientMask) | (R3 & ~choice.quotientMask);
    RETURN_TO_CALLER();
}
