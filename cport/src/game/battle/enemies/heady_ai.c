/*
 * battle/enemies/heady_ai.c
 * The AI of the virus HeadyA.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── ai_dispatchAttackPhase ── */

/* the handlers of off_810A940 (typed functions, called directly) */
u32 charge_attack_tick_ai_chargeAttackTick(BattleObject *object, AIAttackVars *vars);
u32 reset_attack_end_state(BattleObject *obj, AIAttackVars *attack_vars, u32 unchanged_value);
void exit_attack_state_after_delay(AIAttackVars *attack, bool keep_animation, BattleObject *object);

/* Selectors of off_810A940 (a byte offset; the ROM words, in order: 0x0810a94d, 0x0810a9af, 0x081097b5). */
enum {
    RUN_AI_CHARGE_ATTACK_TICK = 0,
    RUN_AI_ATTACK_END_RESET_STATE = 4,
    RUN_GENERIC_AI_EXIT_ATTACK_STATE_AFFTER_DELAY_81097B4 = 8,
};

/* Run the current phase of an AI attack. The byte in the attack vars is a byte
 * offset into the handler table: 0 = charge tick, 4 = end and reset state,
 * 8 = exit the attack state after a delay. */
static void dispatch_attack_phase(AIAttackVars *attackVars, BattleObject *object, u32 *last_value) {
    u32 phaseOffset = attackVars->AttackStep;

    *last_value =
        off_810A940[phaseOffset / sizeof(*off_810A940)]; /* the original enters the handler with this in the register */
    switch (phaseOffset) {
    case RUN_AI_CHARGE_ATTACK_TICK:
        *last_value = charge_attack_tick_ai_chargeAttackTick(object, attackVars);
        break;
    case RUN_AI_ATTACK_END_RESET_STATE:
        *last_value = reset_attack_end_state(object, attackVars, *last_value);
        break;
    case RUN_GENERIC_AI_EXIT_ATTACK_STATE_AFFTER_DELAY_81097B4:
        exit_attack_state_after_delay(attackVars, true, object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x8a38b510) */
        break;
    }
}

/* ai_dispatchAttackPhase(attack vars in the AI attack state); outputs are whatever the handler leaves */
Next ai_dispatchAttackPhase(void) {
    dispatch_attack_phase(G(AIAttackVars, R7), G(BattleObject, R5), &R1);
    RETURN_TO_CALLER();
}

/* ── ai_chargeAttackTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChargeLaunchResult launch_charge_attack(BattleObject *obj, u32 damage, u32 panelX, u32 panelY);
/* generated wrapper: ai_chargeAttackLaunch calls its typed function launch_charge_attack directly (C values, no guest registers) */
static inline u32 call_ai_chargeAttackLaunch(u32 obj, u32 damage, u32 panelX, u32 panelY) {
    return launch_charge_attack(G(BattleObject, obj), damage, panelX, panelY).panelXOrZero;
}

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_ai_chargeAttackTick(void) {
    return get_battle_mode();
}

CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
/* generated wrapper: object_setCounterTime calls its typed function set_counter_time directly (C values, no guest registers) */
static inline u32 call_object_setCounterTime_ai_chargeAttackTick(u32 value, u32 obj) {
    CounterResult result = set_counter_time(value, G(BattleObject, obj), 0);
    return (uintptr_t)result.ai_data;
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_ai_chargeAttackTick(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_ai_chargeAttackTick(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_chargeAttackTick(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelListRegs highlight_panels_in_list(u32 baseCol, u32 baseRow, u32 listIndex, u32 direction);
/* generated wrapper: highlightPanelIfSomeCondition_8109660 calls its typed function highlight_panels_in_list directly (C values, no guest registers) */
static inline u32 call_highlightPanelIfSomeCondition_8109660_ai_chargeAttackTick(u32 baseCol, u32 baseRow,
                                                                                 u32 listIndex, u32 direction) {
    return highlight_panels_in_list(baseCol, baseRow, listIndex, direction).panel_row;
}

enum {
    CHARGE_COUNTER_TIME_ai_chargeAttackTick = 0x14,
    CHARGE_RELEASE_SOUND = 0x21 + 0xFF, /* 0x120 */
    BATTLE_MODE_NO_COUNTER_RESET = 6,
    HIGHLIGHT_PANEL_LIST_CHARGE = 6, /* panel offset list used while charging */
    HIGHLIGHT_SKIP_TIMER_BIT = 4     /* no highlight while this timer bit is set */
};

/* ai_chargeAttackTick (0810A94C): counts down the charge timer. When it runs out,
 * the charged attack is launched. Before that, the panel in front of the attacker
 * flashes, on and off every four ticks.
 *
 * Returns the timer bit mask on the skipped ticks, 0 after the launch, otherwise
 * the value the highlight call left. */

/* Timer expired: fire the attack, reset the counter if needed, and stop charging.
 * The sound parameter is whatever the launch or the counter call left behind. */
static u32 charge_attack_release(BattleObject *object, AIAttackVars *vars) {
    u32 damage_word = vars->Damage | (vars->ExtraDamage << 16);
    u32 extra = object->ExtraWord64;
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;

    u32 launch = call_ai_chargeAttackLaunch(extra, damage_word, panel_x, panel_y);
    u32 sound_param = launch;

    if (call_GetBattleMode_ai_chargeAttackTick() != BATTLE_MODE_NO_COUNTER_RESET) {
        u32 counter =
            call_object_setCounterTime_ai_chargeAttackTick(CHARGE_COUNTER_TIME_ai_chargeAttackTick, (uintptr_t)object);
        sound_param = counter;
    }

    call_object_clearCollisionRegion_ai_chargeAttackTick(object);
    call_PlaySoundEffect_ai_chargeAttackTick(CHARGE_RELEASE_SOUND, sound_param);

    vars->StepAndInitFlag = AI_ATTACK_STEP_START;
    vars->StepInitialized = 0;
    return 0; /* the region number just stored in the collision data; the sound call keeps it */
}

/* Still charging: highlight the panel in front of the attacker.
 * Returns the value left by the highlight call. */
static u32 charge_attack_highlight(BattleObject *object) {
    u32 front = call_object_getFrontDirection_ai_chargeAttackTick(object);
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    u32 alliance = object->Alliance;
    u32 flip = object->DirectionFlip;

    u32 highlight = call_highlightPanelIfSomeCondition_8109660_ai_chargeAttackTick(
        front + panel_x, panel_y, HIGHLIGHT_PANEL_LIST_CHARGE, alliance ^ flip);
    return highlight;
}

u32 charge_attack_tick_ai_chargeAttackTick(BattleObject *object, AIAttackVars *vars) {
    u16 timer = vars->StepTimer - 1;
    vars->StepTimer = timer;

    if (timer == 0) {
        return charge_attack_release(object, vars);
    }

    /* Mid-charge ticks that are not on the highlight beat only report the mask. */
    if (timer & HIGHLIGHT_SKIP_TIMER_BIT) {
        return HIGHLIGHT_SKIP_TIMER_BIT;
    }

    return charge_attack_highlight(object);
}

Next ai_chargeAttackTick(void) {
    /* The callees clobber r4, but the original preserves it (push/pop), so restore it. */
    u32 saved_r4 = R4;
    R1 = charge_attack_tick_ai_chargeAttackTick(G(BattleObject, R5), G(AIAttackVars, R7));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── ai_attackEndResetState ── */
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
ObjectFlagsResult clear_object_flags(u32 clear_mask, BattleObject *object);

enum {
    ATTACK_END_COLLISION_REGION = 1,
    ATTACK_END_CLEARED_FLAG_ai_attackEndResetState = 0x40,
    ATTACK_END_ATTACK_STEP_ai_attackEndResetState = 8
};

/* After an attack ends: unless ExtraVars is set, set the animation from the
 * table indexed by the low halfword at the object's +0x7C, reset the step
 * timer to the attack duration, set the collision region, release the panel
 * reservation, clear an object flag, and reset the attack step.
 * Returns the object's collision data after a reset, else the value passed in. */
u32 reset_attack_end_state(BattleObject *obj, AIAttackVars *attack_vars, u32 unchanged_value) {
    if (obj->ExtraWord60 != 0) {
        return unchanged_value;
    }

    u16 anim_index = obj->ExtraWord7c;
    obj->CurAnim = byte_810A9E4[anim_index];

    attack_vars->StepTimer = attack_vars->AttackDuration;

    set_collision_region_object_setCollisionRegion(obj, ATTACK_END_COLLISION_REGION);
    remove_panel_reserve(obj->PanelX, obj->PanelY, (uintptr_t)obj);
    ObjectFlagsResult cleared = clear_object_flags(ATTACK_END_CLEARED_FLAG_ai_attackEndResetState, obj);

    attack_vars->StepAndInitFlag = ATTACK_END_ATTACK_STEP_ai_attackEndResetState;
    return cleared.collision_data;
}

Next ai_attackEndResetState(void) {
    R1 = reset_attack_end_state(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    RETURN_TO_CALLER();
}

/* ── ai_dispatchScriptStateHandlers ── */

/* the handlers of off_810AA84 (typed functions, called directly) */
u32 choose_next_ai_script(u8 *object, AIState *ai);
void run_charge_attack_step(AIData *ai_data, BattleObject *obj, AIState *ai_state, AIAttackVars *attack_vars,
                            u32 *leftover_flags);
MoveToPanelResult start_sweep_attack(AIData *aiData, BattleObject *battleObj, AIState *aiState,
                                     AIAttackVars *attackVars);

/* Selectors of off_810AA84 (a byte offset; the ROM words, in order: 0x0810aad1, 0x0810aae7, 0x0810ab41). */
enum {
    RUN_AI_SCRIPT_CHOOSE_NEXT_STATE_BY_CHECK_810AAD0 = 0,
    RUN_AI_START_CHARGE_ATTACK = 4,
    RUN_SUB_810AB40 = 8,
};

/* Run the handler for the enemy's current AI script state. */
static void dispatch_script_state(AIState *ai_state, u8 *object_bytes, AIData *ai_data, AIAttackVars *attack_vars,
                                  u32 *last_value) {
    /* Script IDs are byte offsets into the handler table. */
    u32 script_id = ai_state->ScriptId;

    *last_value =
        off_810AA84[script_id / sizeof(*off_810AA84)]; /* the original enters the handler with this in the register */
    switch (script_id) {
    case RUN_AI_SCRIPT_CHOOSE_NEXT_STATE_BY_CHECK_810AAD0:
        *last_value = choose_next_ai_script(object_bytes, ai_state);
        break;
    case RUN_AI_START_CHARGE_ATTACK:
        run_charge_attack_step(ai_data, (BattleObject *)object_bytes, ai_state, attack_vars, last_value);
        break;
    case RUN_SUB_810AB40:
        start_sweep_attack(ai_data, (BattleObject *)object_bytes, ai_state, attack_vars);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7aa8b500) */
        break;
    }
}

Next ai_dispatchScriptStateHandlers(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    dispatch_script_state(G(AIState, R6), G(u8, R5), G(AIData, R4), G(AIAttackVars, R7), &R1);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdateDropLinkedObjectsOnFlag_810AA90 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_object_state_if_present_sub_80BC3AE(BattleObject *object);
/* generated wrapper: object_setWord08To8IfNonNull_80BC3AE calls its typed function set_object_state_if_present_sub_80BC3AE directly (C values, no guest registers) */
static inline void call_sub_80BC3AE(BattleObject *object) {
    set_object_state_if_present_sub_80BC3AE(object);
}

u32 object_read_flags(BattleObject *object);
u32 set_target_field_to_8(Rec_set_target_field_to_8_target *target, u32 r1_unchanged);
void update_object_dispatch_phase(BattleObject *object, u32 r2, u32 r3);

enum {
    DROP_LINKED_OBJECTS_FLAG = 0x40000000 /* object flag (collision data): release the linked objects */
};

/* Object update, phase 0: if the object's drop-linked-objects flag is set,
 * release its extra-var object, and if its AI data has a subordinate object,
 * pause that object (still updating during time stop) and set its state.
 * Then run the common phase dispatch. The dispatcher's mode value is replaced
 * by the pause bits only when the subordinate was marked. */
static void battle_object_phase0_update(u32 dispatch_mode, u32 dispatch_param, BattleObject *obj) {
    AIData *ai_data;
    BattleObject *subordinate;

    if (obj->CurPhase == 0 && (object_read_flags(obj) & DROP_LINKED_OBJECTS_FLAG)) {
        call_sub_80BC3AE(obj->ExtraObject64);
        obj->ExtraObject64 = NULL;

        ai_data = obj->AIDataPtr;
        if (ai_data != NULL) {
            subordinate = ai_data->SubordinateObjectPtr;
            if (subordinate != NULL) {
                u8 flags = subordinate->Flags | (OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_UPDATE_DURING_TIMESTOP);

                subordinate->Flags = flags;
                dispatch_mode = OBJECT_FLAG_PAUSE_UPDATE | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
                set_target_field_to_8((Rec_set_target_field_to_8_target *)subordinate, flags);
            }
        }
    }

    update_object_dispatch_phase(obj, dispatch_mode, dispatch_param);
}

/* battle_objectUpdateDropLinkedObjectsOnFlag_810AA90: thin adapter. Outputs are left by the dispatch call;
 * the object register is restored after it. */
Next battle_objectUpdateDropLinkedObjectsOnFlag_810AA90(void) {
    u32 object = R5;
    battle_object_phase0_update(R2, R3, G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── aiScript_chooseNextStateByCheck_810AAD0 ── */
CounterStepResult advance_counter(u8 *base);

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 step_result, step_detail;
} call_sub_810AC9A_result;
static inline call_sub_810AC9A_result call_sub_810AC9A(u8 *object) {
    CounterStepResult step = advance_counter(object);
    return (call_sub_810AC9A_result){step.r0, step.r1};
}

/* Advance the object's random step counter, then pick the AI's next script from what it reports:
 * wait if the step result is nonzero, attack if it is zero.
 * Returns the counter step's second value, which callers of this function receive. */
u32 choose_next_ai_script(u8 *object, AIState *ai) {
    call_sub_810AC9A_result step = call_sub_810AC9A(object);

    if (step.step_result != 0) {
        ai->ScriptId = AI_SCRIPT_WAIT;
    } else {
        ai->ScriptId = AI_SCRIPT_ATTACK;
    }

    return step.step_detail;
}

/* aiScript_chooseNextStateByCheck_810AAD0(r5 = battle object, r6 = AI state) -> r1; r3 and r5 are not written here */
Next aiScript_chooseNextStateByCheck_810AAD0(void) {
    R1 = choose_next_ai_script(G(u8, R5), G(AIState, R6));
    RETURN_TO_CALLER();
}

/* ── ai_startChargeAttack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
bool object_can_move(BattleObject *object);
typedef struct {
    u32 value;
    bool z;
} call_object_canMove_result_ai_startChargeAttack;
/* generated wrapper: object_canMove calls its typed function object_can_move directly (C values, no guest registers) */
static inline call_object_canMove_result_ai_startChargeAttack call_object_canMove_ai_startChargeAttack(
    BattleObject *object) {
    bool result = object_can_move(object);
    return (call_object_canMove_result_ai_startChargeAttack){0x5040, result == 0};
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
/* generated wrapper: object_setFlag1 calls its typed function object_set_flag1 directly (C values, no guest registers) */
static inline void call_object_setFlag1_ai_startChargeAttack(u32 flagBits, BattleObject *object) {
    object_set_flag1(flagBits, object);
}

reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
u32 set_attack_zero(u32 attack, BattleObject *object);

enum {
    CHARGE_ATTACK_DURATION = 0x30,
    CHARGE_ATTACK_ACTION = 0xA,
};

/* ai_startChargeAttack: 0810AAE6-0810AB40 THUMB, bn6f asm31.s:188331.
 * Starts the charge attack if the object can move, then ends the AI script. */

/* Sets up the charge attack on an object that can move: per-version damage, its own panel
 * reserved, the attack animation and no sliding. */
static void begin_charge_attack(AIData *ai_data, BattleObject *obj, AIAttackVars *attack_vars, u32 *leftover_flags) {
    u8 version = ai_data->Version_16;
    u8 panel_x = obj->PanelX;
    u8 panel_y = obj->PanelY;
    reserve_panel_result panel;
    u16 anim_index;

    /* Attack timing and damage come from the per-version tables. */
    attack_vars->AttackDuration = CHARGE_ATTACK_DURATION;
    attack_vars->Damage = byte_810AA20[version];
    attack_vars->ExtraDamage = byte_810AA28[version];

    obj->ExtraByte68 = 0;

    panel = reserve_panel(panel_x, panel_y, (ObjectHeader *)obj);
    /* The reservation's object flags are left for the caller unless a later call replaces them. */
    *leftover_flags = panel.object_flags;

    /* Read after reserving the panel, since that call may change the object. Only the low halfword is used. */
    anim_index = *(const u16 *)&obj->ExtraWord7c;
    obj->CurAnim = byte_810AB38[anim_index];

    attack_vars->StepTimer = AI_ATTACK_STEP_TIMER_TIMEOUT;
    obj->ExtraWord60 = 1;
    call_object_setFlag1_ai_startChargeAttack(OBJECT_FLAGS_CANNOT_SLIDE, obj);

    set_attack_zero(CHARGE_ATTACK_ACTION, obj);
}

/* The script step itself. A blocked object skips the attack and leaves the movement check's value. */
void run_charge_attack_step(AIData *ai_data, BattleObject *obj, AIState *ai_state, AIAttackVars *attack_vars,
                            u32 *leftover_flags) {
    call_object_canMove_result_ai_startChargeAttack can_move = call_object_canMove_ai_startChargeAttack(obj);

    if (can_move.z) {
        *leftover_flags = can_move.value;
    } else {
        begin_charge_attack(ai_data, obj, attack_vars, leftover_flags);
    }

    ai_state->ScriptId = 0;
}

/* ai_startChargeAttack(r4 = AI data, r5 = object, r6 = AI state, r7 = attack vars) -> r1 */
Next ai_startChargeAttack(void) {
    run_charge_attack_step(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7), &R1);
    RETURN_TO_CALLER();
}

/* ── sub_810AB40 ── */
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
u32 object_read_flags(BattleObject *object);
u32 set_attack_zero(u32 attack, BattleObject *object);
MoveToPanelResult sweep_attack_run_step(BattleObject *object, AIAttackVars *vars);

enum {
    SWEEP_ATTACK_ID = 0xB,
    SWEEP_LONG_DURATION_FLAG = 0x8000, /* object flag that lengthens the sweep */
    SWEEP_EXTRA_DURATION_FRAMES = 60,
    SWEEP_ATTACK_VARIANT = 2,
    SWEEP_ATTACK_BOOST = 0x14,
    SWEEP_TIMER_OR_CYCLES = 0x15,
    SWEEP_SCRATCH_VALUE = 3,
    SWEEP_ATTACK_PARAM = 3
};

/* sub_810AB40 (0810AB40): start the sweep attack. Sets the panel-choose callback,
 * targets the nearest enemy, sets the timing and AI tuning, then runs the first sweep step. */
MoveToPanelResult start_sweep_attack(AIData *aiData, BattleObject *battleObj, AIState *aiState,
                                     AIAttackVars *attackVars) {
    ClosestEnemy closest;

    /* Panel-choose callback for this attack (Thumb address = sub_810ACC4 + 1). */
    attackVars->PanelChooseCallback = A_sub_810ACC4 + 1;

    /* Find the nearest object on the opposing side. */
    closest = find_closest_enemy(battleObj->Alliance ^ 1, battleObj);
    attackVars->TargetObjectPtr = closest.object;

    /* Base duration comes from a per-version table; flagged objects sweep for longer. */
    attackVars->AttackDuration = byte_810AA6C[aiData->Version_16];
    if (object_read_flags(battleObj) & SWEEP_LONG_DURATION_FLAG) {
        attackVars->AttackDuration += SWEEP_EXTRA_DURATION_FRAMES;
    }

    /* AI tuning for this attack. */
    attackVars->AttackVariant = SWEEP_ATTACK_VARIANT;
    attackVars->AttackBoost2 = SWEEP_ATTACK_BOOST;
    attackVars->TimerOrCycles = SWEEP_TIMER_OR_CYCLES;
    attackVars->ScratchVarWord = SWEEP_SCRATCH_VALUE;
    attackVars->AiAttackParamWord = SWEEP_ATTACK_PARAM;

    set_attack_zero(SWEEP_ATTACK_ID, battleObj);

    /* Run the first sweep step, then clear the AI script id. */
    MoveToPanelResult left = sweep_attack_run_step(battleObj, attackVars);
    aiState->ScriptId = 0;
    return left;
}

/* Thin adapter: r4-r7 in, the typed function does the work, RETURN_TO_CALLER returns to lr. */
Next sub_810AB40(void) {
    MoveToPanelResult left =
        start_sweep_attack(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    R1 = left.value, R3 = left.panelIndexOrAiData;
    RETURN_TO_CALLER();
}

/* ── sub_810AB8C ── */
SpawnedBattleObject spawn_child_object_sub_80BC38A(u32 x, u32 y, u32 z, u32 param, BattleObject *parent);
u32 apply_ai_version_barrier(u32 spawn_y, u32 unchanged_value, BattleObject *battle);

enum {
    /* the two halfwords of the object's extra word at 0x7C */
    STATE_TIMER_HALF = 0,
    INIT_STATE_HALF = 1,
    /* spawn Y handed to the barrier setup */
    BARRIER_SPAWN_Y = 0x78
};

typedef struct {
    u32 packedParams; /* both parameter halfwords, the second one in the upper half */
    u32 barrierValue; /* what the barrier setup hands back */
} LinkedChildInit;

static LinkedChildInit init_linked_child(u32 childZ, Rec_init_linked_child_config *config, BattleObject *object,
                                         Rec_init_linked_child_params *params) {
    u32 low = params->unk_08;
    u32 high = params->unk_0A << 16;
    u32 packedParams = low | high;
    u32 childType = config->unk_16;

    /* Spawn the linked child and reset the object's state. */
    SpawnedBattleObject spawned = spawn_child_object_sub_80BC38A(high, 0, childZ, childType, object);
    object->ExtraWord64 = (uintptr_t)spawned.object;
    object->ExtraWord60 = 0;
    u16 *stateHalves = (u16 *)&object->ExtraWord7c;
    stateHalves[STATE_TIMER_HALF] = 0;
    stateHalves[INIT_STATE_HALF] = 0;

    /* Record the starting position before applying the barrier. */
    u32 y = object->YCoord;
    object->ExtraWord70 = y;
    u32 x = object->XCoord;
    object->ExtraWord74 = x;
    object->ExtraWord78 = y;

    u32 barrierValue = apply_ai_version_barrier(BARRIER_SPAWN_Y, spawned.z_or_pool_end, object);
    stateHalves[INIT_STATE_HALF] = 1;

    return (LinkedChildInit){packedParams, barrierValue};
}

Next sub_810AB8C(void) {
    u32 config = R4, object = R5, params = R7;
    LinkedChildInit result = init_linked_child(R3, G(Rec_init_linked_child_config, config), G(BattleObject, object),
                                               G(Rec_init_linked_child_params, params));
    R3 = result.barrierValue;
    R4 = config;
    R5 = object;
    R6 = result.packedParams;
    R7 = params;
    RETURN_TO_CALLER();
}

/* ── battle_barrierLatchPlayAnim ── */
/* The object's extra word at ExtraWord7c, layout as this function uses it: two halfwords. */
typedef struct {
    u16 Latched;   /* set to 1 once the latch fires */
    u16 GateCount; /* must be nonzero before latching */
} BarrierLatchWord;

/* Start the barrier animation if the object has no barrier, its gate count is
 * nonzero, and it has not latched yet. On the latch path, return the offset of
 * the latch word; otherwise return the passed value unchanged. */
u32 barrier_latch_play_anim(BattleObject *battle_obj, u32 passed_value) {
    BarrierLatchWord *latch;

    /* A barrier collision on this object blocks the latch. */
    if (battle_obj->CollisionDataPtr->Barrier != 0) {
        return passed_value;
    }

    latch = (BarrierLatchWord *)&battle_obj->ExtraWord7c;

    /* Nothing to latch unless the gate count is nonzero. */
    if (latch->GateCount == 0) {
        return passed_value;
    }

    /* Only latch once. */
    if (latch->Latched != 0) {
        return passed_value;
    }

    /* Latch the barrier and switch the object to animation 2. */
    latch->Latched = 1;
    battle_obj->CurAnim = CUR_ANIM_SETTLE;
    return __builtin_offsetof(BattleObject, ExtraWord7c);
}

/* battle_barrierLatchPlayAnim: inputs r5 = battle object, r1 = passed through.
 * outputs r1. */
Next battle_barrierLatchPlayAnim(void) {
    R1 = barrier_latch_play_anim(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_clearObjectActionWrapper ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 reset_object_action_state_battle_ResetObjectActionState_80165B8(BattleObject *object);
/* generated wrapper: battle_ResetObjectActionState_80165B8 calls its typed function reset_object_action_state_battle_ResetObjectActionState_80165B8 directly (C values, no guest registers) */
static inline void call_battle_ResetObjectActionState_80165B8(BattleObject *object) {
    reset_object_action_state_battle_ResetObjectActionState_80165B8(object);
}

/* Clear a battle object's current action by resetting its action state.
 * object is the battle object the game keeps in r5. */
static void clear_object_action(BattleObject *object) {
    call_battle_ResetObjectActionState_80165B8(object);
}

/* battle_clearObjectActionWrapper(r5 = battle object) */
Next battle_clearObjectActionWrapper(void) {
    clear_object_action(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_applyAIVersionBarrier ── */
InstalledBarrier install_barrier(u32 barrier_type, BattleObject *battle_object);
LinkedSpawn_sub_80E0D98 spawn_and_link_child(u32 x, u32 y, u32 z, u32 params, BattleObject *parent, u32 *owner_slot);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    NO_VERSION_BARRIER = 0xFF /* table entry of an AI version without a barrier */
};

/* Installs the AI version's barrier (if the table has one), spawns the linked
 * barrier object and plays the barrier sound. spawn_y is passed on unchanged
 * as the spawn's Y argument. Returns the value the spawn leaves behind, or
 * unchanged_value when this version has no barrier. */
u32 apply_ai_version_barrier(u32 spawn_y, u32 unchanged_value, BattleObject *battle) {
    u32 version = battle->AIDataPtr->Version_16;
    u32 barrier_type = byte_810AC2C[version];

    if (barrier_type == NO_VERSION_BARRIER) {
        return unchanged_value;
    }

    InstalledBarrier installed = install_barrier(barrier_type, battle);

    /* The AI data pointer is reloaded after the barrier is installed. */
    u32 *owner_slot = (u32 *)&battle->AIDataPtr->SubordinateObjectPtr;

    LinkedSpawn_sub_80E0D98 spawn =
        spawn_and_link_child(installed.counter, spawn_y, installed.collision_data, barrier_type, battle, owner_slot);

    play_sound_effect(SOUND_UNK_89, spawn.child.pause_flag_or_slot_mask);

    return spawn.spawned.z_or_pool_end;
}

/* battle_applyAIVersionBarrier: r2, r5 -> r3; r4-r7 restored to entry values */
Next battle_applyAIVersionBarrier(void) {
    u32 saved4 = R4, object = R5, saved6 = R6, saved7 = R7;
    R3 = apply_ai_version_barrier(R2, R3, G(BattleObject, object));
    R4 = saved4;
    R5 = object;
    R6 = saved6;
    R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── nullsub_810AC34 ── */
/*
 * nullsub_810AC34: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0810AC34-0810AC38 THUMB, bn6f asm31.s:190571). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_810AC34_typed) */
static Next L_nullsub_810AC34(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        lr = LR;                                                                                                       \
    } while (0)
    u32 lr = LR;
L_0810AC34:;
    /* 0810AC34: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 0810AC36: pop {pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_810AC34_typed(void) {
    u32 return_address = LR;
    run(L_nullsub_810AC34);
    LR = return_address;
}

/*
 * nullsub_810AC34() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next nullsub_810AC34(void) {
    sub_810AC34_typed();
    return DONE;
}

/* ── battle_checkEnemySameRowNearTarget ── */
/*
 * battle_checkEnemySameRowNearTarget: Battle-side condition check: finds the closest enemy battle object, and
 * if no blockers exist, the enemy is on the same row and within half a panel of this object's x-position,
 * stores it as a target and returns 1.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0810AC38-0810AC8A
 * THUMB, bn6f asm31.s:190582). Contract: inputs r5 r7 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_checkEnemySameRowNearTarget_typed) */
static Next L_battle_checkEnemySameRowNearTarget(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 0810AC38: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 0810AC3A: ldr r0, [r5,#0x6c] */
    r0 = LD32(r5 + 0x6C);
    /* 0810AC3C: tst r0, r0 */
    if ((r0 & r0) != 0) {
        goto L_0810AC82;
    }
    /* 0810AC3E: bne loc_810AC82 */
    /* 0810AC40: bl object_getFlag */
    {
        SYNC_SNAP(R2, R4, R5, R6, R7) LR = (u32)0x810AC44 | 1u;
        CALL_LEAF(object_getFlag, 0x810AC44);
        SYNC_CHECK(0x810AC44, R2, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x810AC44);
    }
    /* 0810AC44: ldr r1, dword_810AE2C // =0xa000 */
    r1 = 0xA000;
    /* 0810AC46: tst r0, r1 */
    if ((r0 & r1) != 0) {
        goto L_0810AC86;
    }
    /* 0810AC48: bne loc_810AC86 */
    /* 0810AC4A: mov r0, #0x60 */
    r0 = 0x60;
    /* 0810AC4C: mov r1, #0xd */
    r1 = 0xD;
    /* 0810AC4E: mov r2, #0x12 */
    r2 = 0x12;
    /* 0810AC50: bl FindBattleActorsWithNonzeroParam_ReturnCountAndSum */
    {
        R0 = r0;
        R1 = r1;
        R2 = r2;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x810AC54 | 1u;
        CALL_LEAF(FindBattleActorsWithNonzeroParam_ReturnCountAndSum, 0x810AC54);
        SYNC_CHECK(0x810AC54, R4, R5, R6, R7);
        r0 = R0;
        r2 = R2;
        lr = LR;
        RET_ASSERT(0x810AC54);
    }
    /* 0810AC54: cmp r0, #0 */
    if (r0 != 0) {
        goto L_0810AC86;
    }
    /* 0810AC56: bne loc_810AC86 */
    /* 0810AC58: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0810AC5A: mov r1, #1 */
    r1 = 1;
    /* 0810AC5C: eor r0, r1 */
    r0 = r0 ^ r1;
    /* 0810AC5E: bl battleObject_findClosestEnemyBattleObject_80103F8 */
    {
        R0 = r0;
        SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x810AC62 | 1u;
        CALL_LEAF(battleObject_findClosestEnemyBattleObject_80103F8, 0x810AC62);
        SYNC_CHECK(0x810AC62, R4, R5, R6, R7);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x810AC62);
    }
    /* 0810AC62: ldrb r1, [r0,#0x13] */
    r1 = LD8(r0 + 0x13);
    /* 0810AC64: ldrb r2, [r5,#0x13] */
    r2 = LD8(r5 + 0x13);
    /* 0810AC66: cmp r1, r2 */
    if (r1 != r2) {
        goto L_0810AC86;
    }
    /* 0810AC68: bne loc_810AC86 */
    /* 0810AC6A: str r0, [r7,#0x2c] */
    ST32(r7 + 0x2C, r0);
    /* 0810AC6C: ldr r1, [r0,#0x38] */
    r1 = LD32(r0 + 0x38);
    /* 0810AC6E: ldr r2, [r5,#0x38] */
    r2 = LD32(r5 + 0x38);
    /* 0810AC70: sub r1, r1, r2 */
    r1 = r1 - r2;
    /* 0810AC72: cmp r1, #0 */
    if ((s32)r1 >= (s32)0) {
        goto L_0810AC78;
    }
    /* 0810AC74: bge loc_810AC78 */
    /* 0810AC76: neg r1, r1 */
    r1 = 0 - r1;
L_0810AC78:;
    /* 0810AC78: ldr r2, dword_810AE28 // =0x8000 */
    r2 = 0x8000;
    /* 0810AC7A: cmp r1, r2 */
    if ((s32)r1 > (s32)r2) {
        goto L_0810AC86;
    }
    /* 0810AC7C: bgt loc_810AC86 */
    /* 0810AC7E: mov r0, #1 */
    r0 = 1;
    /* 0810AC80: pop {r4-r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        r6 = LD32(a + 8);
        r7 = LD32(a + 12);
        u32 t = LD32(a + 16);
        SP = a + 20;
        RETURN(t);
    }
L_0810AC82:;
    /* 0810AC82: mov r0, #0 */
    r0 = 0;
    /* 0810AC84: str r0, [r5,#0x6c] */
    ST32(r5 + 0x6C, r0);
L_0810AC86:;
    /* 0810AC86: mov r0, #0 */
    r0 = 0;
    /* 0810AC88: pop {r4-r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        r6 = LD32(a + 8);
        r7 = LD32(a + 12);
        u32 t = LD32(a + 16);
        SP = a + 20;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, r7,
 * and LR is kept as GUEST_CALL keeps it
 */
static void battle_checkEnemySameRowNearTarget_typed(u32 source_battle_object, u32 caller_work_struct) {
    R5 = source_battle_object;
    R7 = caller_work_struct;
    u32 return_address = LR;
    run(L_battle_checkEnemySameRowNearTarget);
    LR = return_address;
}

/*
 * battle_checkEnemySameRowNearTarget(r5 = source_battle_object, r7 = caller_work_struct) -> nothing. The lifted
 * body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_checkEnemySameRowNearTarget(void) {
    battle_checkEnemySameRowNearTarget_typed(R5, R7);
    return DONE;
}

/* ── noOpStub ── */
/*
 * noOpStub: Empty stub function that preserves registers and returns without doing anything.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0810AC8A-0810AC8E
 * THUMB, bn6f asm31.s:190630). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is noOpStub_typed) */
static Next L_noOpStub(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 0810AC8A: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 0810AC8C: pop {r4-r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        r6 = LD32(a + 8);
        r7 = LD32(a + 12);
        u32 t = LD32(a + 16);
        SP = a + 20;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void noOpStub_typed(void) {
    u32 return_address = LR;
    run(L_noOpStub);
    LR = return_address;
}

/*
 * noOpStub() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next noOpStub(void) {
    noOpStub_typed();
    return DONE;
}

/* ── nullsub_810AC8E ── */
/*
 * nullsub_810AC8E: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0810AC8E-0810AC92
 * THUMB, bn6f asm31.s:190638). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_810AC8E_typed) */
static Next L_nullsub_810AC8E(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 0810AC8E: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 0810AC90: pop {r4-r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        r6 = LD32(a + 8);
        r7 = LD32(a + 12);
        u32 t = LD32(a + 16);
        SP = a + 20;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_810AC8E_typed(void) {
    u32 return_address = LR;
    run(L_nullsub_810AC8E);
    LR = return_address;
}

/*
 * nullsub_810AC8E() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next nullsub_810AC8E(void) {
    sub_810AC8E_typed();
    return DONE;
}

/* ── nullsub_810AC92 ── */
/*
 * nullsub_810AC92: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0810AC92-0810AC96
 * THUMB, bn6f asm31.s:190646). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_810AC92_typed) */
static Next L_nullsub_810AC92(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 0810AC92: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 0810AC94: pop {r4-r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        r6 = LD32(a + 8);
        r7 = LD32(a + 12);
        u32 t = LD32(a + 16);
        SP = a + 20;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_810AC92_typed(void) {
    u32 return_address = LR;
    run(L_nullsub_810AC92);
    LR = return_address;
}

/*
 * nullsub_810AC92() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next nullsub_810AC92(void) {
    sub_810AC92_typed();
    return DONE;
}

/* ── stub_810AC96 ── */
/*
 * stub_810AC96: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0810AC96-0810AC9A
 * THUMB, bn6f asm31.s:190654). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_810AC96_typed) */
static Next L_stub_810AC96(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R4 = r4;                                                                                                       \
        R5 = r5;                                                                                                       \
        R6 = r6;                                                                                                       \
        R7 = r7;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r4 = R4;                                                                                                       \
        r5 = R5;                                                                                                       \
        r6 = R6;                                                                                                       \
        r7 = R7;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR;
    /* 0810AC96: push {r4-r7,lr} */
    {
        u32 a = SP - 20;
        SP = a;
        ST32(a, r4);
        ST32(a + 4, r5);
        ST32(a + 8, r6);
        ST32(a + 12, r7);
        ST32(a + 16, lr);
    }
    /* 0810AC98: pop {r4-r7,pc} */
    {
        u32 a = SP;
        r4 = LD32(a);
        r5 = LD32(a + 4);
        r6 = LD32(a + 8);
        r7 = LD32(a + 12);
        u32 t = LD32(a + 16);
        SP = a + 20;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_810AC96_typed(void) {
    u32 return_address = LR;
    run(L_stub_810AC96);
    LR = return_address;
}

/*
 * stub_810AC96() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next stub_810AC96(void) {
    sub_810AC96_typed();
    return DONE;
}

/* ── sub_810AC9A ── */
PositiveRngResult step_positive_rng(void);

enum {
    COUNTER_CYCLE_LENGTH = 5 /* the plain step that reaches this wraps the counter */
};

/* Advance the object's cycle counter by one plus a random extra 0 or 1.
 * When the plain step would reach the cycle length, reset the counter to 0 and report 1;
 * otherwise report 0. The second result is the plain new count, or the counter's position
 * within the object when it wrapped.
 * seed_sign receives the RNG's old seed sign bit; it is left unchanged on a wrap. */
static CounterStepResult step_cycle_counter(BattleObject *object, u32 *seed_sign) {
    u32 count = object->ExtraByte6b + 1;
    object->ExtraByte6b = count;

    if (count >= COUNTER_CYCLE_LENGTH) {
        object->ExtraByte6b = 0;
        return (CounterStepResult){1, offsetof(BattleObject, ExtraByte6b)};
    }

    PositiveRngResult rng = step_positive_rng();
    object->ExtraByte6b = (rng.value & 1) + count;
    *seed_sign = rng.seed_sign;
    return (CounterStepResult){0, count};
}

/* The counter step for callers that do not need the RNG's seed sign bit. */
CounterStepResult advance_counter(u8 *base) {
    u32 seed_sign = 0;
    return step_cycle_counter((BattleObject *)base, &seed_sign);
}

Next sub_810AC9A(void) {
    u32 seed_sign = R3;
    CounterStepResult step = step_cycle_counter(G(BattleObject, R5), &seed_sign);
    R0 = step.r0;
    R1 = step.r1;
    RETURN_TO_CALLER();
}

/* ── sub_810ACC4 ── */
AheadPanelPick pick_panel_three_ahead_of_closest_enemy(BattleObject *self, const u32 *param_table);
PanelPick_sub_8015C94 pick_random_panel_for_alliance(const u32 *alliance_params_table, BattleObject *object);
RandomPanelPick pick_random_panel_from_effect_param(BattleObject *effect, const u32 *param_table);
NearEnemyPanelPick pick_random_panel_near_enemy(BattleObject *self, const u32 *panel_param_table, u32 list_address);

enum {
    TARGET_PANEL_RANDOM_FLAGS = 0xA000,    /* with one of these object flags, any panel of the alliance will do */
    TARGET_PANEL_LEVEL_AHEAD_OF_ENEMY = 4, /* from this level on, the panel is ahead of the closest enemy */
    TARGET_PANEL_FRAME_BYTES = 0x5C        /* stack depth of the original's candidate list */
};

/* Choose the panel that a battle object should aim at, by its level; near its own panel or near an enemy. Without one, a
 * random panel of its alliance, and at last the object's own panel. CANDIDATE_LIST is the address of the original's list
 * of candidates; LAST_VALUE gets what the last search leaves. */
static RandomPanelPick choose_target_panel(BattleObject *object, u32 candidate_list, u32 *last_value) {
    RandomPanelPick target = {0, 0, 0, 0};
    if ((object_read_flags(object) & TARGET_PANEL_RANDOM_FLAGS) == 0) {
        if (object->ExtraByte6b >= TARGET_PANEL_LEVEL_AHEAD_OF_ENEMY) {
            AheadPanelPick ahead = pick_panel_three_ahead_of_closest_enemy(object, near_enemy_panel_filters);
            target = (RandomPanelPick){ahead.panel, ahead.second_value, 0, 0};
            if (ahead.searched) {
                *last_value = ahead.check_word;
            }
        } else if ((step_positive_rng().value & 1) == 0) {
            NearEnemyPanelPick near = pick_random_panel_near_enemy(object, near_enemy_panel_filters, candidate_list);
            target = (RandomPanelPick){near.panel_x, near.panel_y, 0, 0};
            *last_value = near.list_end_or_quotient;
        } else {
            target = pick_random_panel_from_effect_param(object, near_enemy_panel_filters);
            *last_value = target.check_word;
        }
    }
    if (target.panel_x == 0) {
        PanelPick_sub_8015C94 any = pick_random_panel_for_alliance(near_enemy_panel_filters, object);
        *last_value = any.quotient_or_forbidden;
        target = any.flag_value != 0 ? (RandomPanelPick){any.panel_x, any.panel_y}
                                     : (RandomPanelPick){object->PanelX, object->PanelY};
    }
    return target;
}

/* sub_810ACC4(r5 = battle object) -> r0 = column, r1 = row, r3 */
Next sub_810ACC4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    RandomPanelPick target = choose_target_panel(G(BattleObject, R5), SP - TARGET_PANEL_FRAME_BYTES, &R3);
    R0 = target.panel_x, R1 = target.panel_y;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_getRandomPanelNearEnemySafe ── */
NearEnemyPanelPick pick_random_panel_near_enemy(BattleObject *self, const u32 *panel_param_table, u32 list_address);

enum { NEAR_ENEMY_FRAME_BYTES = 0x48 /* stack depth of the original's candidate list */ };

/* battle_getRandomPanelNearEnemySafe(r5 = battle object) -> r0 = column, r1 = row, r3 */
Next battle_getRandomPanelNearEnemySafe(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    NearEnemyPanelPick pick =
        pick_random_panel_near_enemy(G(BattleObject, R5), near_enemy_panel_filters, SP - NEAR_ENEMY_FRAME_BYTES);
    R0 = pick.panel_x;
    R1 = pick.panel_y;
    R3 = pick.list_end_or_quotient;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_getRandomPanelNearEnemy ── */
u32 collect_enemies_in_name_range(BattleObject **outList, s32 minNameId, s32 maxNameId, u32 actorSetIndex);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
RandomPanelPick pick_random_panel_from_offset_list(u32 panel_x, u32 panel_y, u32 required_flags, u32 forbidden_flags,
                                                   u32 list_index, u32 direction);
PositiveRngResult step_positive_rng(void);

enum {
    FIRST_ENEMY_NAME_ID = 1,
    LAST_ENEMY_NAME_ID = 0xAE,
    ENEMY_LIST_SLOTS = 4,       /* actors the search can find on one side */
    LIST_ENTRY_BYTES = 4,       /* size of one object pointer in the game's candidate list */
    NEAR_ENEMY_OFFSET_LIST = 8, /* panel offset list used around each enemy */
    PACKED_PANEL_X_MASK_battle_getRandomPanelNearEnemy =
        7, /* packed panel byte: column in the low bits, row from bit 4 */
    PACKED_PANEL_Y_SHIFT_battle_getRandomPanelNearEnemy = 4,
    PICK_FRAME_BYTES = 0x34 /* stack depth of the original's candidate list */
};

/* Picks a random panel near one of the enemies of `self`: one random panel is chosen around each enemy,
 * then one of those is drawn at random. list_address is where the game keeps its enemy list. */
NearEnemyPanelPick pick_random_panel_near_enemy(BattleObject *self, const u32 *panel_param_table, u32 list_address) {
    BattleObject *enemies[ENEMY_LIST_SLOTS];
    u8 packed_panels[ENEMY_LIST_SLOTS];

    u32 enemy_count = collect_enemies_in_name_range(enemies, FIRST_ENEMY_NAME_ID, LAST_ENEMY_NAME_ID, self->Alliance);
    if (enemy_count == 0) {
        return (NearEnemyPanelPick){0, FIRST_ENEMY_NAME_ID, ENEMY_LIST_SLOTS};
    }

    u32 packed_count = 0;
    u32 last_panel_y = 0;

    for (u32 i = 0; i < enemy_count; i++) {
        BattleObject *enemy = enemies[i];
        if (enemy == self) {
            last_panel_y = (uintptr_t)enemy; /* skip ourselves; the row result then holds the object's address */
            continue;
        }

        u32 enemy_alliance = enemy->Alliance;
        u32 enemy_x = enemy->PanelX;
        u32 enemy_y = enemy->PanelY;

        PanelParamPair params = get_alliance_dependent_panel_param_args(panel_param_table, self);
        RandomPanelPick near_panel = pick_random_panel_from_offset_list(enemy_x, enemy_y, params.param, params.args,
                                                                        NEAR_ENEMY_OFFSET_LIST, enemy_alliance);
        last_panel_y = near_panel.panel_y;

        if (near_panel.panel_x != 0) {
            last_panel_y = near_panel.panel_y << PACKED_PANEL_Y_SHIFT_battle_getRandomPanelNearEnemy;
            packed_panels[packed_count++] = near_panel.panel_x | last_panel_y;
        }
    }

    if (packed_count == 0) {
        return (NearEnemyPanelPick){0, last_panel_y, list_address + enemy_count * LIST_ENTRY_BYTES};
    }

    /* Draw one of the recorded panels. */
    PositiveRngResult rng = step_positive_rng();
    BiosDivision draw = bios_divide(rng.value, packed_count);
    u32 packed = packed_panels[draw.remainder];
    return (NearEnemyPanelPick){packed & PACKED_PANEL_X_MASK_battle_getRandomPanelNearEnemy,
                                packed >> PACKED_PANEL_Y_SHIFT_battle_getRandomPanelNearEnemy, draw.magnitude};
}

/* battle_getRandomPanelNearEnemy: r5 = battle object -> r0 = panel x, r1 = panel y, r3 */
Next battle_getRandomPanelNearEnemy(void) {
    u32 caller_r4 = R4, caller_r6 = R6, caller_r7 = R7;
    SP -= PICK_FRAME_BYTES;
    NearEnemyPanelPick pick = pick_random_panel_near_enemy(G(BattleObject, R5), G(u32, A_byte_810AE08), SP);
    SP += PICK_FRAME_BYTES;
    R4 = caller_r4, R6 = caller_r6, R7 = caller_r7; /* restore the preserved registers */
    R0 = pick.panel_x, R1 = pick.panel_y;
    R3 = pick.list_end_or_quotient;
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomPanelFromEffectParam ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
RandomPanelPick pick_random_panel_from_offset_list(u32 panel_x, u32 panel_y, u32 required_flags, u32 forbidden_flags,
                                                   u32 list_index, u32 direction);

enum {
    PANEL_OFFSET_LIST_INDEX = 0x2C /* which panel offset list the picker searches */
};

/* Pick a random panel relative to the effect object's panel, filtered by the
 * panel flags that the parameter table gives for the object's alliance. The
 * alliance also sets the direction of the offset list. The column is 0 without such a panel. */
RandomPanelPick pick_random_panel_from_effect_param(BattleObject *effect, const u32 *param_table) {
    u32 panel_x = effect->PanelX;
    u32 panel_y = effect->PanelY;

    PanelParamPair panel_flags = get_alliance_dependent_panel_param_args(param_table, effect);

    return pick_random_panel_from_offset_list(panel_x, panel_y, panel_flags.param, panel_flags.args,
                                              PANEL_OFFSET_LIST_INDEX, effect->Alliance);
}

/* battle_pickRandomPanelFromEffectParam(r5 = effect object) -> r0-r3 from the panel picker */
Next battle_pickRandomPanelFromEffectParam(void) {
    /* the picker's inner code may use r4 and r6, which this function must hand back unchanged */
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    RandomPanelPick pick = pick_random_panel_from_effect_param(G(BattleObject, R5), G(u32, A_byte_810AE08));
    R0 = pick.panel_x, R1 = pick.panel_y, R2 = pick.match_count, R3 = pick.check_word;
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── aiAttack_pickRandomPanelByAlliance_810AD9E ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
PanelPick_sub_8015C94 pick_random_other_panel_sub_8015C94(u32 required, u32 forbidden, BattleObject *obj);

/* Pick the panel filter parameters from the table entry that matches the object's alliance
 * and run the random panel picker with them. The picker's result is this function's result. */
PanelPick_sub_8015C94 pick_random_panel_for_alliance(const u32 *alliance_params_table, BattleObject *object) {
    PanelParamPair panel_params = get_alliance_dependent_panel_param_args(alliance_params_table, object);

    return pick_random_other_panel_sub_8015C94(panel_params.param, panel_params.args, object);
}

/* aiAttack_pickRandomPanelByAlliance_810AD9E(battle object) -> picker results and N/Z as left by the picker */
Next aiAttack_pickRandomPanelByAlliance_810AD9E(void) {
    PanelPick_sub_8015C94 pick = pick_random_panel_for_alliance(G(u32, A_byte_810AE08), G(BattleObject, R5));
    R0 = pick.panel_x;
    R1 = pick.panel_y;
    R3 = pick.quotient_or_forbidden;
    SET_FLAGS_ADD(pick.flag_value, 0);
    RETURN_TO_CALLER();
}

/* ── ai_pickPanelThreeAheadOfClosestEnemy ── */
RandomPanelPick pick_random_panel_from_offset_list(u32 panel_x, u32 panel_y, u32 required_flags, u32 forbidden_flags,
                                                   u32 list_index, u32 direction);

ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
FrontDirection front_direction_of(BattleObject *obj);
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);

enum {
    ANCHOR_PANELS_AHEAD = 3,       /* columns in front of the enemy */
    FIRST_PANEL_OFFSET_LIST = 1,   /* offset list tried first */
    FALLBACK_PANEL_OFFSET_LIST = 7 /* offset list tried if the first finds no panel */
};

/* Pick a random panel relative to the anchor three columns ahead of the enemy (in the
 * direction it faces, same row), using the alliance-dependent filters from the table. */
static AheadPanelPick panel_three_ahead_of_enemy(BattleObject *self, BattleObject *enemy, const u32 *param_table,
                                                 u32 offset_list) {
    u32 facing = front_direction_of(enemy).facing_multiplier;
    u32 anchor_x = facing * ANCHOR_PANELS_AHEAD + enemy->PanelX;
    u32 anchor_y = enemy->PanelY;
    PanelParamPair filters = get_alliance_dependent_panel_param_args(param_table, self);
    u32 self_alliance = self->Alliance;
    RandomPanelPick picked =
        pick_random_panel_from_offset_list(anchor_x, anchor_y, filters.param, filters.args, offset_list, self_alliance);
    return (AheadPanelPick){picked.panel_x, picked.panel_y, picked.check_word, true};
}

/* Pick a panel three ahead of the closest enemy. Tries the first offset list, then the
 * fallback list. The panel is 0 if there is no enemy or neither attempt picks one. */
AheadPanelPick pick_panel_three_ahead_of_closest_enemy(BattleObject *self, const u32 *param_table) {
    u32 enemy_alliance = self->Alliance ^ 1;
    ClosestEnemy search = find_closest_enemy(enemy_alliance, self);
    BattleObject *enemy = search.object;
    if (enemy == 0) {
        return (AheadPanelPick){0, search.indexOrDistance, 0, false};
    }

    AheadPanelPick pick = panel_three_ahead_of_enemy(self, enemy, param_table, FIRST_PANEL_OFFSET_LIST);
    if (pick.panel != 0) {
        return pick;
    }
    return panel_three_ahead_of_enemy(self, enemy, param_table, FALLBACK_PANEL_OFFSET_LIST);
}

/* ai_pickPanelThreeAheadOfClosestEnemy(r5 = battle object) -> r0.
 * The original's push/pop leaves r4-r7 as they were on entry, so restore them. */
Next ai_pickPanelThreeAheadOfClosestEnemy(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    AheadPanelPick pick = pick_panel_three_ahead_of_closest_enemy(G(BattleObject, R5), G(u32, A_byte_810AE08));
    R0 = pick.panel, R1 = pick.second_value, R3 = set_or_kept(pick.searched, pick.check_word, R3), R4 = saved_r4;
    R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}
