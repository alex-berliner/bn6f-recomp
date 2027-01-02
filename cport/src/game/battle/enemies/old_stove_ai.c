/*
 * battle/enemies/old_stove_ai.c
 * The AI of the virus OldStov.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── aiAttack_runCurrentStep_810D7E4 ── */
/* The attack-step state of an AI attack vars block is stored as a byte offset
 * into the game's table of 4-byte step handlers. */
enum {
    STEP_CHARGE_AND_SHOOT = 0,
    STEP_ATTACK_TICK = 4,
    STEP_COUNTDOWN_AND_SPAWN = 8,
    STEP_EXIT_AFTER_DELAY_aiAttack_runCurrentStep_810D7E4 = 12,

    /* Thumb code addresses of handlers, as the handler table holds them */
    COUNTDOWN_AND_SPAWN_HANDLER = 0x0810D8EB,
    EXIT_AFTER_DELAY_HANDLER = 0x081097BB
};

u32 charge_and_shoot_step(Rec_fire_charged_shot_aiData *aiData, BattleObject *battleObj,
                          Rec_begin_charge_attackVars *attackVars);
u32 tick_ai_attack(Rec_tick_ai_attack_object *object, Rec_tick_ai_attack_vars *vars, u32 sound_r2);
void run_attack_step_sub_810D8EA(BattleObject *battleObject, Rec_run_attack_step_sub_810D8EA_attackVars *attackVars,
                                 u32 *scratchAddressOut);
ExitDelayResult exit_attack_state_after_delay_genericAI_exitAttackStateAfterDelay_81097BA(BattleObject *object,
                                                                                          u32 useAltExit,
                                                                                          AIAttackVars *attackVars);

/* Run the current step of this AI attack. stepValueOut receives the value the
 * step leaves behind: its own value, or else the handler's code address. */
static void run_attack_step_sub_810D7E4(AIAttackVars *attackVars, Rec_fire_charged_shot_aiData *aiData,
                                        BattleObject *battleObject, u32 soundArg, u32 *stepValueOut) {
    switch (attackVars->AttackStep) {
    case STEP_CHARGE_AND_SHOOT:
        *stepValueOut = charge_and_shoot_step(aiData, battleObject, (Rec_begin_charge_attackVars *)attackVars);
        break;
    case STEP_ATTACK_TICK:
        *stepValueOut =
            tick_ai_attack((Rec_tick_ai_attack_object *)battleObject, (Rec_tick_ai_attack_vars *)attackVars, soundArg);
        break;
    case STEP_COUNTDOWN_AND_SPAWN:
        *stepValueOut = COUNTDOWN_AND_SPAWN_HANDLER;
        run_attack_step_sub_810D8EA(battleObject, (Rec_run_attack_step_sub_810D8EA_attackVars *)attackVars,
                                    stepValueOut);
        break;
    case STEP_EXIT_AFTER_DELAY_aiAttack_runCurrentStep_810D7E4:
        *stepValueOut = EXIT_AFTER_DELAY_HANDLER;
        exit_attack_state_after_delay_genericAI_exitAttackStateAfterDelay_81097BA(battleObject, 0, attackVars);
        break;
    default:
        /* past the end of the handler table: not a valid step */
        break;
    }
}

/* aiAttack_runCurrentStep_810D7E4(r2 = sound argument, r4 = AI data, r5 = battle object, r7 = AI attack vars)
 * -> r1 as the step leaves it */
Next aiAttack_runCurrentStep_810D7E4(void) {
    u32 objectAddress = R5, savedValue = R6, saved_r4 = R4;
    run_attack_step_sub_810D7E4(G(AIAttackVars, R7), G(Rec_fire_charged_shot_aiData, R4), G(BattleObject, R5), R2, &R1);
    R5 = objectAddress;
    R6 = savedValue;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── ai_attackVars_stepChargeAndShoot_810D808 ── */
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
FrontDirection front_direction_of(BattleObject *obj);
SpawnType4Result spawn_type4_with_extra_vars(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                             BattleObject *relatedObject, u32 damageCounterDisabler, u32 extraVars);
u32 set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(BattleObject *object, u32 previous_value);
PanelListRegs highlight_panels_in_list(u32 baseCol, u32 baseRow, u32 listIndex, u32 direction);

enum {
    CHARGE_FRAMES = 38,         /* length of the windup countdown */
    COUNTER_WINDOW_FRAMES = 30, /* counter time given at the start of the windup */
    CHARGE_OBJECT_ANIM = 5,     /* animation given to the attached object when the charge starts */
    HIGHLIGHT_BLINK_BIT = 4,    /* countdown bit: the target panel is not highlighted while it is set */
    SHOT_PARAMS_FLAG = 1 << 24  /* fixed flag in the shot's parameter word */
};

/* Start a charge: mark the attack as charging, set the charge countdown and counter window,
 * and switch the attached object (if any) to its charging animation. */
static void begin_charge(BattleObject *battleObj, Rec_begin_charge_attackVars *attackVars) {
    attackVars->StepInitialized = 1;
    object_set_flag1(1u << OBJECT_FLAGS_UNK_BIT_22_BIT, battleObj);
    attackVars->ChargeCycles = CHARGE_FRAMES;
    battleObj->CurAnim = 1; /* animation: windup */
    set_counter_time(COUNTER_WINDOW_FRAMES, battleObj, 0);

    /* The slot holds a pointer to a battle object. */
    BattleObject **attachedSlot = (BattleObject **)attackVars->PanelChooseCallback;
    BattleObject *attached = *attachedSlot;
    if (attached != NULL) {
        attached->CurAnim = CHARGE_OBJECT_ANIM;
    }
}

/* Charge finished: fire the type-4 shot aimed one panel ahead of the object,
 * then release the attached object and advance the attack. */
static void fire_charged_shot(Rec_fire_charged_shot_aiData *aiData, BattleObject *battleObj,
                              Rec_begin_charge_attackVars *attackVars) {
    /* Pack the shot parameters: version in bits 16+, boost-1 in bits 8+,
     * a fixed flag bit, and the step timer in the low halfword. */
    u32 versionBits = aiData->Version_16 << 16;
    u32 boostBits = (attackVars->AttackBoost2 - 1u) << 8;
    u32 shotParams = versionBits | boostBits | SHOT_PARAMS_FLAG | attackVars->StepTimer;

    u32 spawnX = front_direction_of(battleObj).facing_multiplier;
    spawnX += battleObj->PanelX;
    u32 spawnY = battleObj->PanelY;
    u32 damage = attackVars->Damage;
    u32 scratch = (uintptr_t)attackVars->ScratchVar;
    spawn_type4_with_extra_vars(spawnX, spawnY, 1, 0, shotParams, battleObj, damage, scratch);

    attackVars->SubStepIndex = 1;
    battleObj->CurAnim = CUR_ANIM_SETTLE;

    /* If there is still an attached object, start destroying it and forget it. */
    BattleObject **attachedSlot = (BattleObject **)attackVars->PanelChooseCallback;
    BattleObject *attached = *attachedSlot;
    if (attached != NULL) {
        set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(attached, 0);
        *attachedSlot = NULL;
    }

    *attackVars->ScratchVar = 1;
    attackVars->StepAndInitFlag = AI_ATTACK_STEP_START;
}

/* One step of the charge-and-shoot attack. Returns the last highlighted panel row,
 * or the blink bit if the highlight was skipped. */
u32 charge_and_shoot_step(Rec_fire_charged_shot_aiData *aiData, BattleObject *battleObj,
                          Rec_begin_charge_attackVars *attackVars) {
    if (attackVars->StepInitialized == 0) {
        begin_charge(battleObj, attackVars);
    }

    /* Count the charge down; the shot fires when it reaches zero. */
    if (--attackVars->ChargeCycles == 0) {
        fire_charged_shot(aiData, battleObj, attackVars);
    }

    if (attackVars->ChargeCycles & HIGHLIGHT_BLINK_BIT) {
        return HIGHLIGHT_BLINK_BIT;
    }

    /* Highlight the target panel one step ahead of the object. */
    u32 panelX = front_direction_of(battleObj).facing_multiplier;
    panelX += battleObj->PanelX;
    u32 panelY = battleObj->PanelY;
    u32 mirror = battleObj->Alliance ^ battleObj->DirectionFlip;
    u32 panelList = attackVars->TimerOrCycles;
    return highlight_panels_in_list(panelX, panelY, panelList, mirror).panel_row;
}

Next ai_attackVars_stepChargeAndShoot_810D808(void) {
    u32 aiDataAddress = R4, objectAddress = R5, savedValue = R6, attackVarsAddress = R7;
    R1 = charge_and_shoot_step(G(Rec_fire_charged_shot_aiData, R4), G(BattleObject, R5),
                               G(Rec_begin_charge_attackVars, R7));
    R4 = aiDataAddress;
    R5 = objectAddress;
    R6 = savedValue;
    R7 = attackVarsAddress;
    RETURN_TO_CALLER();
}

/* ── battleAiAttackTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    ATTACK_TICK_SOUND = 0x2C + 0xFF, /* sound effect repeated during the countdown */
    ATTACK_TICK_SOUND_PERIOD = 0x10, /* frames between repeats */
    ATTACK_NEXT_ANIM = 3,
    ATTACK_NEXT_CHARGE_CYCLES = 0x16,
    ATTACK_NEXT_ATTACK_STEP = 8,
};

/* One frame of the AI attack countdown. While the watched word is non-zero, play a
 * periodic sound and run the step timer down; once the timer expires (or the word is
 * zero), set up the object and attack vars for the next phase.
 * Returns the watched word, which the original leaves in r1 on every path. */
u32 tick_ai_attack(Rec_tick_ai_attack_object *object, Rec_tick_ai_attack_vars *vars, u32 sound_r2) {
    u32 watched = *vars->ScratchVar;

    if (watched != 0) {
        if (--vars->SubStepIndex == 0) {
            vars->SubStepIndex = ATTACK_TICK_SOUND_PERIOD;
            call_PlaySoundEffect(ATTACK_TICK_SOUND, sound_r2);
        }

        if (--vars->StepTimer != 0) {
            return watched;
        }
    }

    object->CurAnim = ATTACK_NEXT_ANIM;
    vars->StepTimer = vars->AttackDuration;
    vars->ChargeCycles = ATTACK_NEXT_CHARGE_CYCLES;
    vars->StepAndInitFlag = ATTACK_NEXT_ATTACK_STEP;
    return watched;
}

/* battleAiAttackTick(r5 = battle object, r7 = AI attack vars, r2 passed to the sound call) -> r1 */
Next battleAiAttackTick(void) {
    R1 = tick_ai_attack(G(Rec_tick_ai_attack_object, R5), G(Rec_tick_ai_attack_vars, R7), R2);
    RETURN_TO_CALLER();
}

/* ── aiAttack_countdownThenSpawnOwnedObject_810D8EA ── */
SpawnOnceResult spawn_owned_object_once(BattleObject *object);

/* AI attack step: counts down the step timer and the charge counter. When the charge counter
 * runs out, it stops the object's animation, sets the scratch flag, spawns the object's owned
 * auxiliary object (only once) and writes the attack step.
 * When the charge runs out, the scratch flag's address is stored in *scratchAddressOut before
 * the spawn call, which may replace it; otherwise *scratchAddressOut is left unchanged. */
void run_attack_step_sub_810D8EA(BattleObject *battleObject, Rec_run_attack_step_sub_810D8EA_attackVars *attackVars,
                                 u32 *scratchAddressOut) {
    attackVars->StepTimer--;

    if (--attackVars->ChargeCycles != 0) {
        return; /* still charging */
    }

    battleObject->CurAnim = 0;

    u32 *scratchVar = attackVars->ScratchVar;
    *scratchVar = 1;

    *scratchAddressOut = (uintptr_t)scratchVar;
    SpawnOnceResult once = spawn_owned_object_once(battleObject);
    if (once.spawned_now) {
        *scratchAddressOut = once.spawn.first_param;
    }

    attackVars->StepAndInitFlag = AI_ATTACK_STEP_INTRO;
}

/* Thin adapter: r5 = battle object, r7 = AI attack vars; r1 receives the scratch flag address. */
Next aiAttack_countdownThenSpawnOwnedObject_810D8EA(void) {
    u32 savedR4 = R4;
    run_attack_step_sub_810D8EA(G(BattleObject, R5), G(Rec_run_attack_step_sub_810D8EA_attackVars, R7), &R1);
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── battleInitObjectExtraVarsFromVersion ── */
SpawnOnceResult spawn_owned_object_once(BattleObject *object);

/* Entries per half of the version table: the second value sits this far past the first. */
enum { VERSION_TABLE_STRIDE = 6 };

typedef struct {
    u32 secondValue;      /* last value written, to the second extra var */
    u8 *table;            /* address of the version table */
    u32 version;          /* AI version used to index the table */
    SpawnOnceResult once; /* whether the entity was spawned now, and what that left */
} VersionExtraVars;

/* Spawn the object's auxiliary entity if it has none yet, then set the battle
 * object's first two extra vars according to its AI version. */
static VersionExtraVars init_extra_vars_from_version(BattleObject *object) {
    VersionExtraVars result;

    result.once = spawn_owned_object_once(object);

    result.version = object->AIDataPtr->Version_16;
    result.table = battleAiVersionExtraVarTable_810D964;

    object->ExtraWord60 = result.table[result.version];

    result.secondValue = result.table[result.version + VERSION_TABLE_STRIDE];
    object->ExtraWord64 = result.secondValue;

    return result;
}

/* battleInitObjectExtraVarsFromVersion(r5 = battle object) */
Next battleInitObjectExtraVarsFromVersion(void) {
    u32 saved_r4 = R4;
    VersionExtraVars result = init_extra_vars_from_version(G(BattleObject, R5));
    R4 = saved_r4;
    R3 = set_or_kept(result.once.spawned_now, result.once.spawn.third_param, R3);
    RETURN_TO_CALLER();
}

/* ── battleObject_runPhaseUpdateWithTimerReset_810D970 ── */
u32 set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(BattleObject *object, u32 previous_value);
void update_object_dispatch_phase(BattleObject *object, u32 r2, u32 r3);

/* Object update for battleObject_runPhaseUpdateWithTimerReset_810D970. On the first phase (CurPhase == 0), clear
 * the extra word at 0x6C and, if the extra word at 0x68 links another object, run the reset-to-8 helper on it.
 * Then run the phase dispatcher, handing on the dispatch bits and variant it was given. */
static void update_battle_object_phase(BattleObject *object, u32 dispatch_bits, u32 dispatch_variant) {
    if (object->CurPhase == 0) {
        object->ExtraWord6c = 0;
        BattleObject *linked_object = object->ExtraObject68;
        if (linked_object != 0) {

            set_object_destroy_state_battle_ResetObjectTimerTo8_80C4072(linked_object, 0);
        }
    }
    update_object_dispatch_phase(object, dispatch_bits, dispatch_variant);
}

/* battleObject_runPhaseUpdateWithTimerReset_810D970: object update entry point. The dispatcher leaves its own results
 * in place, so there is nothing to write back. */
Next battleObject_runPhaseUpdateWithTimerReset_810D970(void) {
    u32 saved_r5 = R5;
    update_battle_object_phase(G(BattleObject, R5), R2, R3);
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battleObject_rearmOwnedObjectSpawn_810D98C ── */
SpawnOnceResult spawn_owned_object_once(BattleObject *object);

static void rearm_owned_object_spawn(BattleObject *battleObject) {
    battleObject->ExtraWord6c = 0;
    spawn_owned_object_once(battleObject);
}

Next battleObject_rearmOwnedObjectSpawn_810D98C(void) {
    u32 saved_r4 = R4;
    rearm_owned_object_spawn(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── aiStepDispatch_810D998 ── */
EnemyAiPrecheckResult enemy_ai_precheck_chip_usage(BattleObject *object, AIAttackVars *attack_vars);
PickPanelTickResult pick_panel_and_change_script(BattleObject *object, AIState *ai_state, AIData *ai_data,
                                                 AIAttackVars *attack_vars, const u32 *panel_param_table);
RandomPanelPick choose_script_for_front_panel(BattleObject *object, AIState *aiState);
u32 dispatch_movement_state(AIData *ai_data, BattleObject *object, AIState *state, AIAttackVars *vars);
AttackSetupResult clear_script_id(AIData *ai_data, BattleObject *battle_obj, AIState *ai_state,
                                  AIAttackVars *attack_vars);

/* The scripts of this enemy: byte offsets into off_810D9B4 (sub_810D9C4, sub_810DA00, aiStateDispatch_810DA24,
 * ai_clearScriptId) */
enum { SCRIPT_PICK_PANEL = 0, SCRIPT_FRONT_PANEL = 4, SCRIPT_MOVEMENT = 8, SCRIPT_CLEAR = 12 };

/* The enemy's turn: use a chip if it can, or else run its script. Returns what the last call leaves for the caller. */
static u32 ai_step(AIData *ai_data, BattleObject *object, AIState *ai_state, AIAttackVars *attack) {
    EnemyAiPrecheckResult chip = enemy_ai_precheck_chip_usage(object, attack);
    if (chip.used_chip != 0) {
        return chip.last_value;
    }
    switch (ai_state->ScriptId) {
    case SCRIPT_PICK_PANEL:
        return pick_panel_and_change_script(object, ai_state, ai_data, attack, step_panel_filters).tested_flag;
    case SCRIPT_FRONT_PANEL:
        return choose_script_for_front_panel(object, ai_state).panel_y;
    case SCRIPT_MOVEMENT:
        return dispatch_movement_state(ai_data, object, ai_state, attack);
    case SCRIPT_CLEAR:
        return clear_script_id(ai_data, object, ai_state, attack).target_clear_value;
    default: /* no such script in the table */
        return chip.last_value;
    }
}

/* aiStepDispatch_810D998(r4 = AI data, r5 = battle object, r6 = AI state, r7 = attack vars) -> r1 */
Next aiStepDispatch_810D998(void) {
    R1 = ai_step(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── sub_810D9C4 ── */
PickedPanel_battle_pickRandomRegionPanel pick_random_region_panel(BattleObject *battle_object, const u32 *param_table);
AiAttackStepResult prepare_panel_attack(u32 target_x, u32 target_y, AIData *ai_data, BattleObject *attacker,
                                        u32 context, AIAttackVars *attack_vars, const u32 *panel_param_table);
u32 object_read_flags(BattleObject *object);

/* Object flag that decides which AI script follows. */
#define NEXT_SCRIPT_FLAG 0x2000

/* If a random panel can be picked, set up the attack on it and remember the object's current panel;
 * then switch the AI to its next script.
 * Returns the flag mask that was tested and the address of the object. */
PickPanelTickResult pick_panel_and_change_script(BattleObject *object, AIState *ai_state, AIData *ai_data,
                                                 AIAttackVars *attack_vars, const u32 *panel_param_table) {
    PickPanelTickResult result = {NEXT_SCRIPT_FLAG, (uintptr_t)object};
    PickedPanel_battle_pickRandomRegionPanel target = pick_random_region_panel(object, panel_param_table);

    if (target.panel_x != 0) {
        AiAttackStepResult setup = prepare_panel_attack(target.panel_x, target.panel_y, ai_data, object,
                                                        (uintptr_t)ai_state, attack_vars, panel_param_table);
        result.object_address = setup.object_address;

        /* current panel packed as 0xYX */
        u32 panel_x = object->PanelX;
        u32 panel_y = object->PanelY;
        object->ExtraWord70 = panel_x | (panel_y << 4);
    }

    /* The step counter has a period of 1, so it always wraps to 0 and the script changes now. */
    ai_state->StepCounter = 0;

    if (object_read_flags(object) & NEXT_SCRIPT_FLAG) {
        ai_state->ScriptId = AI_SCRIPT_MOVE;
    } else {
        ai_state->ScriptId = AI_SCRIPT_WAIT;
    }

    return result;
}

/* sub_810D9C4(r4 = AI data, r5 = battle object, r6 = AI state, r7 = attack vars) -> r1, r5; r8-r12 are left by the callees */
Next sub_810D9C4(void) {
    PickPanelTickResult tick = pick_panel_and_change_script(G(BattleObject, R5), G(AIState, R6), G(AIData, R4),
                                                            G(AIAttackVars, R7), G(u32, A_byte_810DBF0));
    R1 = tick.tested_flag;
    R5 = tick.object_address;
    RETURN_TO_CALLER();
}

/* ── sub_810DA00 ── */
FrontDirection front_direction_of(BattleObject *obj);
RandomPanelPick pick_random_panel_for_object_pickRandomPanelByAlliance_8109708(u32 panel_x, u32 panel_y, u32 list_index,
                                                                               const u32 *param_table,
                                                                               BattleObject *object);

/* Probe the panel one column ahead of the object on its own row with a random panel pick by alliance,
 * then set the AI state's next script. A successful (non-zero) pick selects the move script;
 * a failed one clears SubState and selects the attack script. */
RandomPanelPick choose_script_for_front_panel(BattleObject *object, AIState *aiState) {
    u32 panelX = front_direction_of(object).facing_multiplier + object->PanelX;
    RandomPanelPick pick = pick_random_panel_for_object_pickRandomPanelByAlliance_8109708(
        panelX, object->PanelY, object->ExtraWord64, ahead_panel_filters, object);

    if (pick.panel_x != 0) {
        aiState->ScriptId = AI_SCRIPT_MOVE;
    } else {
        aiState->SubState = 0;
        aiState->ScriptId = AI_SCRIPT_ATTACK;
    }
    return pick;
}

/* sub_810DA00(r5 = object, r6 = AI state) -> r1, r2, r3 as the pick leaves them */
Next sub_810DA00(void) {
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    RandomPanelPick pick = choose_script_for_front_panel(G(BattleObject, R5), G(AIState, R6));
    R1 = pick.panel_y, R2 = pick.match_count, R3 = pick.check_word;
    R4 = caller_r4;
    R6 = caller_r6;
    RETURN_TO_CALLER();
}

/* ── aiStateDispatch_810DA24 ── */
u32 ai_select_movement_target(BattleObject *battle, AIState *ai_state);
TargetOrApproachResult target_or_approach(BattleObject *battle_object, AIState *ai_state, AIData *ai_data,
                                          AIAttackVars *attack_vars, const u32 *front_param_table,
                                          const u32 *approach_param_table);

/* Parameters of the two searches for a panel to approach from (byte_810DBF0): a region and its flags each */
static const u32 approach_params[] = {0x10, 0x0F8800A0, 0x30, 0x0F880080};

/* SubState values (byte offsets into the handler table) */
enum { MOVEMENT_SELECT_TARGET = 0, MOVEMENT_APPROACH = 4 };

/* Runs the movement script of the AI by its sub-state. Returns what the step leaves, which some
 * callers hand on. */
u32 dispatch_movement_state(AIData *ai_data, BattleObject *object, AIState *state, AIAttackVars *vars) {
    u32 left_value = 0;

    switch (state->SubState) {
    case MOVEMENT_SELECT_TARGET:
        left_value = ai_select_movement_target(object, state);
        break;
    case MOVEMENT_APPROACH:
        left_value = target_or_approach(object, state, ai_data, vars, off_8109784, approach_params).step_value;
        break;
    default: /* past the handler table */
        break;
    }
    return left_value;
}

/* aiStateDispatch_810DA24(r5 = battle object) -> r1 */
Next aiStateDispatch_810DA24(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R1 = dispatch_movement_state(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_selectMovementTarget_810DA4C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
RandomPanelPick pick_random_panel_for_object_pickRandomPanelByAlliance_8109708(u32 panel_x, u32 panel_y, u32 list_index,
                                                                               const u32 *param_table,
                                                                               BattleObject *object);

enum {
    SUBSTATE_TARGET_CHOSEN = 4 /* AI sub-state once the target column is stored */
};

/* AI step: find a movement target column for the battle object.
 * Probes the panel ahead via pickRandomPanelByAlliance_8109708; if that
 * reports zero, locates the closest opposing object and picks a column
 * relative to it. Updates the AI state and returns the low end of the
 * column range (or the value the panel pick left, if it ended the step). */
u32 ai_select_movement_target(BattleObject *battle, AIState *ai_state) {
    /* Probe the panel one step ahead. */
    u32 front_x = call_object_getFrontDirection(battle) + battle->PanelX;
    u32 front_y = battle->PanelY;
    u32 pick_param = battle->ExtraWord64;

    RandomPanelPick pick = pick_random_panel_for_object_pickRandomPanelByAlliance_8109708(front_x, front_y, pick_param,
                                                                                          ahead_panel_filters, battle);
    if (pick.panel_x != 0) {
        ai_state->ScriptId = AI_SCRIPT_MOVE;
        return pick.panel_y;
    }

    /* Find the closest object of the opposing alliance. */
    BattleObject *enemy = find_closest_enemy(battle->Alliance ^ 1, battle).object;

    ai_state->AttackCounter = enemy->PanelY;

    /* Build the column range [low, high] in front of our column. */
    u32 direction = call_object_getFrontDirection(battle);
    s32 own_x = battle->PanelX;
    s32 low = own_x + direction;
    u32 reach = battle->ExtraWord60;
    u32 offset = direction * reach;
    s32 high = own_x + offset;

    if (low >= high) {
        s32 swapped = low;
        low = high;
        high = swapped;
    }

    /* Stay in our column if the enemy is in range, else line up at our reach from it. */
    s32 enemy_x = enemy->PanelX;
    s32 target_x;
    if (enemy_x >= low && enemy_x <= high) {
        target_x = own_x;
    } else {
        target_x = enemy_x - offset;
    }

    ai_state->TurnCounter = target_x;
    ai_state->SubState = SUBSTATE_TARGET_CHOSEN;

    return low;
}

Next ai_selectMovementTarget_810DA4C(void) {
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    R1 = ai_select_movement_target(G(BattleObject, R5), G(AIState, R6));
    R4 = caller_r4;
    R6 = caller_r6;
    RETURN_TO_CALLER();
}

/* ── ai_targetOrApproach ── */
FrontDirection front_direction_of(BattleObject *obj);
RandomPanelPick pick_random_panel_for_object_pickRandomPanelByAlliance_8109708(u32 panel_x, u32 panel_y, u32 list_index,
                                                                               const u32 *param_table,
                                                                               BattleObject *object);
u32 object_read_flags(BattleObject *object);
RandomPanelPick pick_random_rel_panel_by_alliance(BattleObject *object, const u32 *param_table);
PanelStepResult_aiStepPanelTowardTarget_810DB20 ai_step_panel_toward_target(BattleObject *battle_obj, AIState *ai_state,
                                                                            const u32 *param_table);
AiAttackStepResult prepare_panel_attack(u32 target_x, u32 target_y, AIData *ai_data, BattleObject *attacker,
                                        u32 context, AIAttackVars *attack_vars, const u32 *panel_param_table);

/* ai_targetOrApproach helpers.
 * Mask 0xA000 from the original: bits 13 and 15 of the object flags. */
#define AI_TARGET_FLAG_MASK 0xA000

/* Shared tail of the two panel-pick paths. A zero column means no panel:
 * mark the AI script as move. Otherwise commit the approach and prepare the attack. */
static TargetOrApproachResult commit_pick(u32 target_x, u32 target_y, AIData *ai_data, BattleObject *battle_object,
                                          AIState *ai_state, AIAttackVars *attack_vars, const u32 *panel_param_table) {
    if (target_x == 0) {
        ai_state->ScriptId = AI_SCRIPT_MOVE;
        return (TargetOrApproachResult){target_y, (uintptr_t)battle_object};
    }
    AiAttackStepResult step = prepare_panel_attack(target_x, target_y, ai_data, battle_object, (uintptr_t)ai_state,
                                                   attack_vars, panel_param_table);
    return (TargetOrApproachResult){step.step_value, step.object_address};
}

/* Find a panel in front of the object and approach it, or pick a random
 * panel when the object flags select random targeting. */
TargetOrApproachResult target_or_approach(BattleObject *battle_object, AIState *ai_state, AIData *ai_data,
                                          AIAttackVars *attack_vars, const u32 *front_param_table,
                                          const u32 *approach_param_table) {
    u32 panel_x = front_direction_of(battle_object).facing_multiplier + battle_object->PanelX;
    u32 panel_y = battle_object->PanelY;
    u32 list_index = battle_object->ExtraWord64;

    RandomPanelPick search = pick_random_panel_for_object_pickRandomPanelByAlliance_8109708(
        panel_x, panel_y, list_index, front_param_table, battle_object);
    if (search.panel_x != 0) {
        ai_state->ScriptId = AI_SCRIPT_MOVE;
        return (TargetOrApproachResult){search.panel_y, (uintptr_t)battle_object};
    }

    if ((object_read_flags(battle_object) & AI_TARGET_FLAG_MASK) == 0) {
        PanelStepResult_aiStepPanelTowardTarget_810DB20 step =
            ai_step_panel_toward_target(battle_object, ai_state, approach_param_table);
        return commit_pick(step.x, step.y, ai_data, battle_object, ai_state, attack_vars, approach_param_table);
    } else {
        RandomPanelPick pick = pick_random_rel_panel_by_alliance(battle_object, approach_param_table);
        return commit_pick(pick.panel_x, pick.panel_y, ai_data, battle_object, ai_state, attack_vars,
                           approach_param_table);
    }
}

/* ai_targetOrApproach(r4 = AI data, r5 = object, r6 = AI state, r7 = attack vars) -> r1, r5 */
Next ai_targetOrApproach(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    TargetOrApproachResult res = target_or_approach(G(BattleObject, R5), G(AIState, R6), G(AIData, R4),
                                                    G(AIAttackVars, R7), G(u32, A_off_8109784), G(u32, A_byte_810DBF0));
    R1 = res.step_value;
    R4 = saved_r4;
    R5 = res.object_address;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── ai_clearScriptId ── */
AttackSetupResult setup_attack_vars_sub_810DC4C(AIData *aiData, BattleObject *battleObj, AIAttackVars *attackVars);

/* Set up the enemy's attack variables and start the attack, then reset the
 * AI state's script ID to 0. Returns what the attack setup returns. */
AttackSetupResult clear_script_id(AIData *ai_data, BattleObject *battle_obj, AIState *ai_state,
                                  AIAttackVars *attack_vars) {
    AttackSetupResult setup = setup_attack_vars_sub_810DC4C(ai_data, battle_obj, attack_vars);
    ai_state->ScriptId = 0;
    return setup;
}

Next ai_clearScriptId(void) {
    u32 saved_r5 = R5;
    AttackSetupResult result = clear_script_id(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    R1 = result.target_clear_value;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_enemyAI_preCheckChipUsage_810DAF0 ── */
u32 battle_get_chip_use_frame_counter(void);
/* generated wrapper: battle_getStateUnk40_800A704 calls its typed function battle_get_chip_use_frame_counter directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk40_800A704_battle_enemyAI_preCheckChipUsage_810DAF0(void) {
    return battle_get_chip_use_frame_counter();
}

u32 set_attack_zero(u32 attack, BattleObject *object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_battle_enemyAI_preCheckChipUsage_810DAF0(u32 attack, BattleObject *object) {
    set_attack_zero(attack, object);
}

ChipSelection_battle_getSelectedChipForUse_800ED90 select_chip_for_use(BattleObject *object, u32 saved_value,
                                                                       Struct2035280 *saved_state, u32 saved_context,
                                                                       u32 saved_address);
ChipParamsResult write_chip_params(u32 chipId, BattleObject *object, AIAttackVars *attackVars, bool countUse);

/* Typed interface of battleObject_decrementChipHeldAndClearChip_800F322: takes the battle object. */
void decrement_chip_held_and_clear_chip(BattleObject *object);

enum {
    /* The chip id is the low 9 bits of the selected-chip value. */
    SELECTED_CHIP_ID_MASK_battle_enemyAI_preCheckChipUsage_810DAF0 = 0x1FF,
    /* Enemy AI may use a chip only once the chip use frame counter reaches this value. */
    CHIP_USE_MIN_FRAME_COUNTER = 0x12C
};

EnemyAiPrecheckResult enemy_ai_precheck_chip_usage(BattleObject *object, AIAttackVars *attack_vars) {
    /* Look up the chip the object has selected, from its side's hand when it has one.
     * The second argument is only saved and restored by the lookup, so nothing is carried in it. */
    ChipSelection_battle_getSelectedChipForUse_800ED90 selection =
        select_chip_for_use(object, 0, (Struct2035280 *)object, 0, (uintptr_t)attack_vars);
    EnemyAiPrecheckResult result = {0, selection.chip_stat};

    /* No chip selected. */
    if (selection.chips_held == 0) {
        return result;
    }

    u32 chip_id = selection.chip & SELECTED_CHIP_ID_MASK_battle_enemyAI_preCheckChipUsage_810DAF0;

    /* Only proceed once the frame counter has reached the threshold (signed compare). */
    if ((s32)call_battle_getStateUnk40_800A704_battle_enemyAI_preCheckChipUsage_810DAF0() <
        CHIP_USE_MIN_FRAME_COUNTER) {
        result.last_value = CHIP_USE_MIN_FRAME_COUNTER;
        return result;
    }

    /* Load the chip into the attack variables, counting one use of it. */
    ChipParamsResult params = write_chip_params(chip_id, object, attack_vars, true);

    /* Start the chip's attack action and remove the chip from the held ones. */
    call_object_setAttack0_battle_enemyAI_preCheckChipUsage_810DAF0(params.chipByteB, object);
    decrement_chip_held_and_clear_chip(object);

    result.used_chip = 1;
    return result;
}

/* battle_enemyAI_preCheckChipUsage_810DAF0 (0x0810DAF0): takes the battle object and its attack
 * variables, returns 1 if a chip was used, else 0. */
Next battle_enemyAI_preCheckChipUsage_810DAF0(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    EnemyAiPrecheckResult result = enemy_ai_precheck_chip_usage(G(BattleObject, R5), G(AIAttackVars, R7));
    R0 = result.used_chip;
    R1 = result.last_value;
    /* The original pops r4 and r6 back to their entry values, so restore them. */
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── aiStepPanelTowardTarget_810DB20 ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);

/* True if the object may step onto the panel at (x, y), using the panel requirements of its alliance. */
static bool can_step_to_panel(BattleObject *battle_obj, const u32 *param_table, u32 x, u32 y) {
    PanelParamPair params = get_alliance_dependent_panel_param_args(param_table, battle_obj);

    return check_panel_flags(x, y, params.param, params.args).result != 0;
}

/* aiStepPanelTowardTarget_810DB20: AI panel-step helper.
 *
 * Attempts to move a battle object one panel closer to its AI target.
 * Tries the Y axis first; if that gives a valid panel, returns it.
 * Otherwise tries the X axis.  If neither axis gives a valid step, the
 * returned X is 0.
 */
PanelStepResult_aiStepPanelTowardTarget_810DB20 ai_step_panel_toward_target(BattleObject *battle_obj, AIState *ai_state,
                                                                            const u32 *param_table) {
    /* --- Y axis attempt --- */
    u32 target_y = ai_state->AttackCounter;
    u32 panel_y = battle_obj->PanelY;

    if (panel_y != target_y) {
        /* Nudge Y one step toward the target. */
        u32 next_y = (panel_y < target_y) ? (panel_y + 1) : (panel_y - 1);
        u32 current_x = battle_obj->PanelX;

        if (can_step_to_panel(battle_obj, param_table, current_x, next_y)) {
            PanelStepResult_aiStepPanelTowardTarget_810DB20 step = {current_x, next_y};
            return step;
        }
        /* Y step not valid; fall through to try X axis. */
    }

    /* --- X axis attempt --- */
    u32 panel_x = battle_obj->PanelX;
    u32 target_x = ai_state->TurnCounter;

    if (panel_x == target_x) {
        /* Already aligned on X: no move possible. */
        PanelStepResult_aiStepPanelTowardTarget_810DB20 no_step = {0, target_x};
        return no_step;
    }

    /* Nudge X one step toward the target. */
    u32 next_x = (panel_x < target_x) ? (panel_x + 1) : (panel_x - 1);
    u32 current_y = battle_obj->PanelY;

    if (can_step_to_panel(battle_obj, param_table, next_x, current_y)) {
        PanelStepResult_aiStepPanelTowardTarget_810DB20 step = {next_x, current_y};
        return step;
    }

    /* No valid step found on either axis. */
    PanelStepResult_aiStepPanelTowardTarget_810DB20 no_step = {0, current_y};
    return no_step;
}

Next aiStepPanelTowardTarget_810DB20(void) {
    PanelStepResult_aiStepPanelTowardTarget_810DB20 res =
        ai_step_panel_toward_target(G(BattleObject, R5), G(AIState, R6), G(u32, A_byte_810DBF0));
    R0 = res.x;
    R1 = res.y;
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomRelPanelByAlliance ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
RandomPanelPick pick_random_panel_from_offset_list(u32 panel_x, u32 panel_y, u32 required_flags, u32 forbidden_flags,
                                                   u32 list_index, u32 direction);

enum {
    PANEL_OFFSET_LIST_INDEX = 10, /* which list of relative panel offsets to pick from */
};

/* battle_pickRandomRelPanelByAlliance: 0810DB72-0810DB88 THUMB, bn6f asm32.s:336
 *
 * Picks a random panel relative to the object's panel, filtered by its alliance. */
RandomPanelPick pick_random_rel_panel_by_alliance(BattleObject *object, const u32 *param_table) {
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    u32 alliance = object->Alliance;

    /* Get the alliance-specific panel filter flags from the table. */
    PanelParamPair filter = get_alliance_dependent_panel_param_args(param_table, object);

    /* Pick a random panel from the offset list that passes the alliance's filter. */
    return pick_random_panel_from_offset_list(panel_x, panel_y, filter.param, filter.args, PANEL_OFFSET_LIST_INDEX,
                                              alliance);
}

/* battle_pickRandomRelPanelByAlliance(r5 = object) -> r0 to r3; r4 and r6 are restored */
Next battle_pickRandomRelPanelByAlliance(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    RandomPanelPick pick = pick_random_rel_panel_by_alliance(G(BattleObject, R5), G(u32, A_byte_810DBF0));
    R0 = pick.panel_x, R1 = pick.panel_y, R2 = pick.match_count, R3 = pick.check_word;
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomRegionPanel ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelRegion get_panel_region(u32 x, u32 y, u32 required_flags, u32 forbidden_flags, u32 shape, u32 alliance,
                             u8 *out_list);
PositiveRngResult step_positive_rng(void);

enum {
    PANEL_LIST_BYTES = 0x18, /* size of the scratch list of packed panels */
    PANEL_OFFSET_LIST = 10,  /* which list of panel offsets makes up the region */
    PACKED_PANEL_X_MASK = 7, /* a packed panel holds X in its low bits */
    PACKED_PANEL_Y_SHIFT = 4 /* and Y from this bit up */
};

/* Removes the first entry equal to `value` by shifting the later entries down one slot.
 * Returns the new count. The copy loop reads the byte just past the last entry, as the
 * original does. */
static u32 remove_first_entry(u8 *list, u32 count, u32 value) {
    u32 index, k;

    for (index = 0; index < count; index++) {
        if (list[index] == value) {
            break;
        }
    }
    if (index == count) {
        return count;
    }

    for (k = index; k < count; k++) {
        list[k] = list[k + 1];
    }
    return count - 1;
}

/* Picks one panel of the battle object's region at random. */
PickedPanel_battle_pickRandomRegionPanel pick_random_region_panel(BattleObject *battle_object, const u32 *param_table) {
    PickedPanel_battle_pickRandomRegionPanel picked;
    PanelParamPair params;
    PanelRegion region;
    PositiveRngResult rng;
    u8 list[PANEL_LIST_BYTES] = {0};
    u32 origin_x, origin_y, alliance, count, index, entry;

    origin_x = battle_object->PanelX;
    origin_y = battle_object->PanelY;
    alliance = battle_object->Alliance;

    params = get_alliance_dependent_panel_param_args(param_table, battle_object);
    region = get_panel_region(origin_x, origin_y, params.param, params.args, PANEL_OFFSET_LIST, alliance, list);
    count = region.count;

    /* No panels in the region: nothing to pick. The second result is what the region search left. */
    if (count == 0) {
        picked.panel_x = 0;
        picked.panel_y = region.r1_left;
        return picked;
    }

    /* With two or more panels, drop the first one matching the object's excluded panel. */
    if (count > 1) {
        count = remove_first_entry(list, count, battle_object->ExtraWord70);
    }

    /* The divisor is the count after removal, which is at least 1 here. */
    rng = step_positive_rng();
    index = bios_divide(rng.value, count).remainder;

    entry = list[index];
    picked.panel_x = entry & PACKED_PANEL_X_MASK;
    picked.panel_y = entry >> PACKED_PANEL_Y_SHIFT;
    return picked;
}

Next battle_pickRandomRegionPanel(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    PickedPanel_battle_pickRandomRegionPanel picked =
        pick_random_region_panel(G(BattleObject, R5), G(u32, A_byte_810DBF0));
    R0 = picked.panel_x;
    R1 = picked.panel_y;
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── aiAttack_setTargetPanelAndAttack_810DC00 ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
u32 set_attack_zero(u32 attack, BattleObject *object);
AiAttackStepResult dispatch_attack_step_aiAttack_dispatchAttackHandler_8109804(BattleObject *object, u32 ai,
                                                                               AIAttackVars *attack_vars,
                                                                               u32 *step_extra, u32 entry_object,
                                                                               u32 entry_ai);

enum {
    PANEL_ATTACK_ACTION_aiAttack_setTargetPanelAndAttack_810DC00 =
        0xA, /* action state the attacker is put into for this panel attack */
};

/* Stores the AI's target panel and attack parameters, puts the attacker into the attack state
 * and dispatches the attack handler. Returns what the handler step leaves for the caller. */
AiAttackStepResult prepare_panel_attack(u32 target_x, u32 target_y, AIData *ai_data, BattleObject *attacker,
                                        u32 context, AIAttackVars *attack_vars, const u32 *panel_param_table) {
    u32 version = ai_data->Version_16;
    u32 version_param = byte_810DC34[version];

    attack_vars->TargetPanelX = target_x;
    attack_vars->TargetPanelY = target_y;
    attack_vars->AttackVariant = 1;
    attack_vars->ScratchVarWord = version_param;

    /* parameters that depend on the attacker's alliance */
    PanelParamPair panel = get_alliance_dependent_panel_param_args(panel_param_table, attacker);
    attack_vars->AiAttackParamWord = panel.param;
    attack_vars->PanelParamFlags2 = panel.args;

    set_attack_zero(PANEL_ATTACK_ACTION_aiAttack_setTargetPanelAndAttack_810DC00, attacker);
    return dispatch_attack_step_aiAttack_dispatchAttackHandler_8109804(attacker, context, attack_vars, &panel.args,
                                                                       (uintptr_t)attacker, context);
}

/* aiAttack_setTargetPanelAndAttack_810DC00: r0 r1 r4 r5 r6 r7 -> r1 r5 r6 (left by the attack handler step) */
Next aiAttack_setTargetPanelAndAttack_810DC00(void) {
    u32 saved_r7 = R7;
    AiAttackStepResult step = prepare_panel_attack(R0, R1, G(AIData, R4), G(BattleObject, R5), R6, G(AIAttackVars, R7),
                                                   G(u32, A_byte_810DBF0));
    R1 = step.step_value;
    R5 = step.object_address;
    R6 = step.ai_address;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── sub_810DC4C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_810DC4C(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

ClearPwrAtkResult set_object_attack(BattleObject *object, u32 action, u32 unk1c);

enum {
    ATTACK_ACTION_sub_810DC4C = 11,
    FLAGS_SHORT_ATTACK = 0xA000, /* either flag below */
    FLAG_FAST_ATTACK = 0x8000,
    FLAG_MEDIUM_ATTACK = 0x2000,
    SHORT_ATTACK_DURATION = 0x78,
    FAST_ATTACK_BOOST = 1,
    FAST_ATTACK_CYCLES = 1,
    MEDIUM_ATTACK_BOOST = 3,
    MEDIUM_ATTACK_CYCLES = 6
};

/* sub_810DC4C: fills the attack variables for battle object r5 from the AI data
 * (r4) and the attack vars block (r7), then sets up the attack via object_setAttack0. */

AttackSetupResult setup_attack_vars_sub_810DC4C(AIData *aiData, BattleObject *battleObj, AIAttackVars *attackVars) {
    /* Per-version tables, indexed by the AI version byte. */
    u32 version = aiData->Version_16;
    u32 shortFlags;
    u32 boostFlags;
    u32 boost2 = FAST_ATTACK_BOOST;
    u32 timerOrCycles = FAST_ATTACK_CYCLES;
    AttackSetupResult result;

    attackVars->Damage = byte_810DCBC[version];
    attackVars->ExtraDamage = AI_EXTRA_DAMAGE_SMALL_BONUS;
    attackVars->StepTimer = byte_810DCC2[version];
    attackVars->AttackDuration = byte_810DCC8[version];

    /* Flag bits 0xA000 cut the attack duration to 0x78. */
    shortFlags = call_object_getFlag_sub_810DC4C(battleObj);
    if (shortFlags & FLAGS_SHORT_ATTACK) {
        attackVars->AttackDuration = SHORT_ATTACK_DURATION;
    }

    /* Flag bits pick the boost and timer; with neither bit set, use the object's extra vars. */
    boostFlags = call_object_getFlag_sub_810DC4C(battleObj);
    if ((boostFlags & FLAG_FAST_ATTACK) == 0) {
        boost2 = MEDIUM_ATTACK_BOOST;
        timerOrCycles = MEDIUM_ATTACK_CYCLES;
        if ((boostFlags & FLAG_MEDIUM_ATTACK) == 0) {
            boost2 = battleObj->ExtraWord60;
            timerOrCycles = battleObj->ExtraWord64;
        }
    }
    attackVars->AttackBoost2 = boost2;
    attackVars->TimerOrCycles = timerOrCycles;

    /* Callbacks point into the battle object. */
    attackVars->PanelChooseWords = &battleObj->ExtraWord68;
    attackVars->ScratchWords = &battleObj->ExtraWord6c;

    result.target_clear_value = set_object_attack(battleObj, ATTACK_ACTION_sub_810DC4C, 0).targetClearValue;
    result.timer_or_cycles = timerOrCycles;
    return result;
}

/* Thin adapter: registers in, one typed call, registers out. */
Next sub_810DC4C(void) {
    AttackSetupResult result = setup_attack_vars_sub_810DC4C(G(AIData, R4), G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = result.target_clear_value;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnOwnedObjectOnce_810DCCE ── */
SpawnOwnedResult spawn_owned_object54(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, BattleObject *owner);

enum { OWNED_OBJECT54_PARAMS = 0x10B04, OWNED_OBJECT54_Z = 4 };

/* The extra variables of the owner; layout as this function uses it. */
typedef struct {
    u8 pad_00[8];
    u32 OwnedObject; /* address of the spawned object, 0 while there is none */
} OwnedObjectVars;

/* Spawn this object's owned helper object (type 0x54 pool) once, and remember it
 * in ExtraVars so later calls do nothing. Returns its address. */
SpawnOnceResult spawn_owned_object_once(BattleObject *object) {
    OwnedObjectVars *vars = (OwnedObjectVars *)object->ExtraVars;
    SpawnOnceResult result = {vars->OwnedObject, false};

    if (vars->OwnedObject == 0) {
        result.spawn = spawn_owned_object54(0, 0, OWNED_OBJECT54_Z, 0, OWNED_OBJECT54_PARAMS, object);
        result.spawned_now = true;
        result.owned_object = (uintptr_t)result.spawn.object;
        vars->OwnedObject = result.owned_object;
    }
    return result;
}

/* battleObject_spawnOwnedObjectOnce_810DCCE(r5 = battle object) -> r0; r1 and r3 too after a spawn */
Next battleObject_spawnOwnedObjectOnce_810DCCE(void) {
    u32 saved_r4 = R4;
    SpawnOnceResult once = spawn_owned_object_once(G(BattleObject, R5));
    R0 = once.owned_object;
    R4 = saved_r4;
    R1 = set_or_kept(once.spawned_now, once.spawn.first_param, R1);
    R3 = set_or_kept(once.spawned_now, once.spawn.third_param, R3);
    SET_FLAGS_CMP(R0, 0);
    RETURN_TO_CALLER();
}
