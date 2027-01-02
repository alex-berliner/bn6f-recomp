/*
 * battle/enemies/nightmare_ai.c
 * The AI of the virus Nghtmare.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── aiAttack_dispatchHitElementTick_8115CD8 ── */
/* Run the current phase of a charged attack:
 * charge update, then attack on the flagged frame, then exit after a delay.
 * The phase byte is a byte offset into the handler table. */

u32 update_charged_attack(BattleObject *object, AIAttackVars *attack, u32 previousR1);
AttackOnFlagFrameResult attack_on_flag_frame(BattleObject *object, AIAttackVars *attackVars);
void exit_attack_state_after_delay(AIAttackVars *attack, bool keep_animation, BattleObject *object);

enum { PHASE_CHARGE = 0, PHASE_ATTACK = 4, PHASE_EXIT = 8 };

/* flag_mask and sprite_address receive what the charge and attack phases leave behind;
 * the exit phase does not write them. */
static void run_charged_attack_phase(BattleObject *object, AIAttackVars *attack_vars, u32 object_address,
                                     u32 *flag_mask, u32 *sprite_address) {
    switch (attack_vars->AttackStep) {
    case PHASE_CHARGE:
        /* the charge update is handed its own table entry as the value it may pass through */
        *flag_mask = update_charged_attack(object, attack_vars, off_8115CEC[PHASE_CHARGE / sizeof(*off_8115CEC)]);
        break;
    case PHASE_ATTACK: {
        AttackOnFlagFrameResult result = attack_on_flag_frame(object, attack_vars);
        *flag_mask = result.triggerFlagMask;
        *sprite_address = (uintptr_t)result.sprite;
        break;
    }
    case PHASE_EXIT:
        exit_attack_state_after_delay(attack_vars, true, (BattleObject *)(uintptr_t)object_address);
        break;
    default:
        /* past the end of the handler table: does not occur */
        break;
    }
}

/* aiAttack_dispatchHitElementTick_8115CD8(AI attack vars); the object and the toolkit pass through to the handler,
 * and the output registers are whatever the handler leaves. */
Next aiAttack_dispatchHitElementTick_8115CD8(void) {
    u32 kept_r4 = R4, ai_data = R6, saved_r5 = R5, attack_vars = R7;

    R1 = off_8115CEC[PHASE_EXIT / sizeof(*off_8115CEC)];
    run_charged_attack_phase(G(BattleObject, R5), G(AIAttackVars, R7), R5, &R1, &R3);
    R6 = ai_data, R7 = attack_vars, R5 = saved_r5, R4 = kept_r4;
    RETURN_TO_CALLER();
}

/* ── ai_chargedAttackUpdate ── */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_ai_chargedAttackUpdate(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

CounterResult set_counter_time(u32 value, BattleObject *obj, u32 previous_collision_address);
void spawn_front_hit_region(BattleObject *attacker, AIAttackVars *attackVars);
SpawnedBattleObject spawn_effect_on_facing_panel(BattleObject *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
PanelListRegs highlight_panels_in_list(u32 baseCol, u32 baseRow, u32 listIndex, u32 direction);

enum {
    RELEASE_COUNTER_FRAMES = 0x10,
    RELEASE_SOUND_EFFECT = 0x10A,
    FLASH_OFF_TIMER_BIT = 4, /* the panel is not highlighted while this bit of the step timer is set */
    TELEGRAPH_PANEL_LIST_ai_chargedAttackUpdate = 4, /* offset list of the highlighted panels */
    OBJECT_LIST_NODE_SIZE = 0x10                     /* the object list links stored just before each object */
};

u32 update_charged_attack(BattleObject *object, AIAttackVars *attack, u32 previousR1) {
    /* Start the windup as soon as charging finishes. */
    if (attack->StepInitialized == 0) {
        if (--attack->ChargeCycles != 0) {
            return previousR1;
        }

        attack->StepInitialized = 1;
    }

    u16 stepTimer = attack->StepTimer - 1;
    attack->StepTimer = stepTimer;

    if (stepTimer == 0) {
        /* Release the attack and open the counter window. */
        CounterResult counter = set_counter_time(RELEASE_COUNTER_FRAMES, object, 0);
        object->CurAnim = CUR_ANIM_SETTLE;
        spawn_front_hit_region(object, attack);
        spawn_effect_on_facing_panel(object);
        play_sound_effect(RELEASE_SOUND_EFFECT, (uintptr_t)counter.ai_data);

        attack->StepAndInitFlag = AI_ATTACK_STEP_START;
        attack->StepInitialized = 0;
        /* Spawning the effect leaves the address of the attacker's list links as the result. */
        return (uintptr_t)object - OBJECT_LIST_NODE_SIZE;
    }

    /* Flash the panel in front of the attacker every four frames. */
    if (stepTimer & FLASH_OFF_TIMER_BIT) {
        return FLASH_OFF_TIMER_BIT;
    }

    u32 direction = call_object_getFrontDirection_ai_chargedAttackUpdate(object);
    u32 panelX = object->PanelX + direction;
    u32 panelY = object->PanelY;
    u32 alliance = object->Alliance;
    u32 directionFlip = object->DirectionFlip;

    return highlight_panels_in_list(panelX, panelY, TELEGRAPH_PANEL_LIST_ai_chargedAttackUpdate,
                                    alliance ^ directionFlip)
        .panel_row;
}

Next ai_chargedAttackUpdate(void) {
    u32 savedValue = R4;
    R1 = update_charged_attack(G(BattleObject, R5), G(AIAttackVars, R7), R1);
    R4 = savedValue;
    RETURN_TO_CALLER();
}

/* ── ai_attackOnFlagFrame ── */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);

enum {
    ATTACK_TRIGGER_FRAME_FLAG = 0x80,    /* frame attribute bit that marks the frame on which the attack starts */
    ATTACK_STEP_ai_attackOnFlagFrame = 8 /* attack step set when the attack starts */
};

/* Once the object's animation reaches the flagged frame, start the attack step:
 * load the step timer, switch animation and set the attack step field.
 * Returns the flag mask and the object's sprite, both on either path. */
AttackOnFlagFrameResult attack_on_flag_frame(BattleObject *object, AIAttackVars *attackVars) {
    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)object);

    if (frame.attr_flags & ATTACK_TRIGGER_FRAME_FLAG) {
        object->ExtraWord64 = 0;
        attackVars->StepTimer = attackVars->AttackDuration;
        object->CurAnim = CUR_ANIM_DESPAWN;
        attackVars->StepAndInitFlag = ATTACK_STEP_ai_attackOnFlagFrame;
    }

    return (AttackOnFlagFrameResult){ATTACK_TRIGGER_FRAME_FLAG, frame.sprite};
}

Next ai_attackOnFlagFrame(void) {
    AttackOnFlagFrameResult result = attack_on_flag_frame(G(BattleObject, R5), G(AIAttackVars, R7));
    R1 = result.triggerFlagMask;
    RETURN_TO_CALLER();
}

/* ── ai_spawnFrontHitRegion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

enum {
    /* Four parameter bytes that the spawned region keeps in its extra vars. */
    COLLISION_REGION_PARAMS = 0x705FF04,
    /* Second setting of the region, present alongside the damage when it is spawned. */
    COLLISION_REGION_SPAWN_SETTING = 3,
    EXTRA_DAMAGE_SHIFT = 16,
};

/* The attack's damage in the low half, its extra damage in the high half. */
static u32 front_hit_damage(const AIAttackVars *attackVars) {
    u32 damage = attackVars->Damage;
    u32 extraDamage = attackVars->ExtraDamage;

    return damage | (extraDamage << EXTRA_DAMAGE_SHIFT);
}

/* Spawn a hit region on the panel directly in front of the attacker. */
void spawn_front_hit_region(BattleObject *attacker, AIAttackVars *attackVars) {
    u32 facingDirection = front_direction_of(attacker).facing_multiplier;
    u32 panelX = attacker->PanelX + facingDirection;
    u32 panelY = attacker->PanelY;
    u32 element = attackVars->HitElementFlags;

    spawn_collision_region_impl(panelX, panelY, element, 0, COLLISION_REGION_PARAMS, attacker,
                                front_hit_damage(attackVars), COLLISION_REGION_SPAWN_SETTING);
}

/* ai_spawnFrontHitRegion(r5 = attacker, r7 = attack vars) */
Next ai_spawnFrontHitRegion(void) {
    spawn_front_hit_region(G(BattleObject, R5), G(AIAttackVars, R7));
    RETURN_TO_CALLER();
}

/* ── spawn_effectOnFacingPanel ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);

enum {
    /* spawn parameter word of effect #22; the side of the spawner is ORed into its second byte */
    FACING_PANEL_EFFECT_PARAMS = 0x60216,
};

/* Spawn an effect on the panel directly in front of the battle object, at ground level.
 * Returns what the spawner reports. */
SpawnedBattleObject spawn_effect_on_facing_panel(BattleObject *object) {
    u32 side = object->Alliance ^ object->DirectionFlip;
    u32 direction = front_direction_of(object).facing_multiplier;
    u32 panelX = object->PanelX + direction;
    u32 panelY = object->PanelY;
    PanelPos_object_getCoordinatesForPanels screen = panel_to_screen_coords(panelX, panelY);

    return spawn_effect_object_0_report(screen.x, screen.y, 0, FACING_PANEL_EFFECT_PARAMS | (side << 8));
}

Next spawn_effectOnFacingPanel(void) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    R1 = spawn_effect_on_facing_panel(G(BattleObject, R5)).list_head_or_slot_map;
    R4 = savedR4;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── ai_dispatchScriptIdTick_8115E4C ── */
u32 tick_ai_substate(AIData *aiData, BattleObject *object, AIState *aiState, u32 soundArg);
void ai_startAttack0_if_no_actors_have_params(BattleObject *battleObj);
MoveToPanelResult start_sweep_attack_sub_8115F74(AIData *ai_data, BattleObject *battle_object, AIState *ai_state,
                                                 AIAttackVars *attack_vars);

/* AIState.ScriptId is a byte offset into the table of script handlers. */
enum { SCRIPT_SUBSTATE_TICK = 0, SCRIPT_START_ATTACK = 4, SCRIPT_START_SWEEP_ATTACK = 8 };

/* Run the current step of this AI's attack script.
 * Only the sub-state tick produces a result; the other steps leave *substate_result alone. */
static void run_ai_script_step(AIData *ai_data, BattleObject *object, AIState *ai_state, u32 sound_arg,
                               AIAttackVars *attack_vars, u32 *substate_result) {
    switch (ai_state->ScriptId) {
    case SCRIPT_SUBSTATE_TICK:
        *substate_result = tick_ai_substate(ai_data, object, ai_state, sound_arg);
        break;
    case SCRIPT_START_ATTACK:
        ai_startAttack0_if_no_actors_have_params(object);
        break;
    case SCRIPT_START_SWEEP_ATTACK:
        start_sweep_attack_sub_8115F74(ai_data, object, ai_state, attack_vars);
        break;
    default:
        break; /* past the three-entry table: out of domain */
    }
}

/* ai_dispatchScriptIdTick_8115E4C(r2 = sound argument, r4 = AI data, r5 = object, r6 = AI state, r7 = attack vars) */
Next ai_dispatchScriptIdTick_8115E4C(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    run_ai_script_step(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), R2, G(AIAttackVars, R7), &R1);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_dispatchSubStateTick_8115E6C ── */
u32 update_collision_wait(BattleObject *object, u32 soundArg);
u32 battle_anim_event(BattleObject *object);
u32 tick_frame_timer(BattleObject *object);
void select_battlesweep_cycle_script(AIData *aiData, BattleObject *object, AIState *aiState);

/* The substate is a byte offset into the handler table. */
enum {
    SUBSTATE_COLLISION_WAIT = 0x0,
    SUBSTATE_ANIM_EVENT = 0x4,
    SUBSTATE_FRAME_WAIT = 0x8,
    SUBSTATE_SCRIPT_CYCLE = 0xC
};

/* Run the AI handler for the object's current substate and return the handler's result
 * (the handler's table address for the script cycle, which produces none). */
u32 tick_ai_substate(AIData *aiData, BattleObject *object, AIState *aiState, u32 soundArg) {
    u8 substate = object->ExtraByte60;
    u32 result = off_8115E84[substate / sizeof(*off_8115E84)];

    switch (substate) {
    case SUBSTATE_COLLISION_WAIT:
        result = update_collision_wait(object, soundArg);
        break;
    case SUBSTATE_ANIM_EVENT:
        result = battle_anim_event(object);
        break;
    case SUBSTATE_FRAME_WAIT:
        result = tick_frame_timer(object);
        break;
    case SUBSTATE_SCRIPT_CYCLE:
        select_battlesweep_cycle_script(aiData, object, aiState);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
    return result;
}

Next ai_dispatchSubStateTick_8115E6C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;

    R1 = tick_ai_substate(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), R2);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_waitTimerThenStateFour_8115E94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum { WAIT_FRAMES = 60, WAIT_DONE_SOUND = 0x143, STATE_AFTER_WAIT = 4 };

/* Keep collision disabled until the wait ends, then start the attack animation, play a sound
 * and move to the next state. Returns the frame count while waiting, 0 once the wait is over. */
u32 update_collision_wait(BattleObject *object, u32 soundArg) {
    clear_collision_region_object_clearCollisionRegion(object);

    u32 timer = object->ExtraByte6b + 1;
    object->ExtraByte6b = timer;
    if (timer != WAIT_FRAMES) {
        return timer;
    }

    /* Reset the timer and switch to the next animation and state. */
    object->ExtraByte6b = 0;
    object->CurAnim = CUR_ANIM_ATTACK_START;
    play_sound_effect(WAIT_DONE_SOUND, soundArg);
    object->ExtraWord60 = STATE_AFTER_WAIT;
    return 0;
}

Next battleObject_waitTimerThenStateFour_8115E94(void) {
    R1 = update_collision_wait(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_animEvent ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);

#define FRAME_FLAG_ANIM_END 0x80 /* frame-parameter bit: last frame of the animation */
#define NEXT_ANIM           4
#define NEXT_EXTRA_VALUE    8

/* Clear the object's collision region. Once its current animation reaches the
 * final frame, switch to animation 4, enable collision region 1 and set the
 * first extra variable to 8.
 * Also hands back the object's sprite, as found by the frame lookup.
 * Returns the tested frame bit while the animation is still running, else the
 * result of enabling the collision region. */
static u32 run_anim_event(BattleObject *object, ObjectSprite **sprite) {
    clear_collision_region_object_clearCollisionRegion(object);

    struct sprite_frame_params_sprite_getFrameParameters frame = read_sprite_frame_params((ObjectHeader *)object);
    *sprite = frame.sprite;
    if (!(frame.attr_flags & FRAME_FLAG_ANIM_END)) {
        return FRAME_FLAG_ANIM_END;
    }

    object->CurAnim = NEXT_ANIM;
    u32 region_result = set_collision_region_object_setCollisionRegion(object, 1);
    object->ExtraWord60 = NEXT_EXTRA_VALUE;
    return region_result;
}

/* The animation event for callers that have no use for the sprite. */
u32 battle_anim_event(BattleObject *object) {
    ObjectSprite *sprite;
    return run_anim_event(object, &sprite);
}

Next battle_animEvent(void) {
    ObjectSprite *sprite;
    R1 = run_anim_event(G(BattleObject, R5), &sprite);
    RETURN_TO_CALLER();
}

/* ── ai_wait60FramesThenSetSubState0C_8115EDC ── */
/* Byte at +0x6B of the battle object, used here as a frame counter. */
#define FRAME_TIMER_LIMIT 60
#define NEXT_EXTRA_VAR    0xC

/* Count one frame on the object's timer. After 60 frames, restart the timer and
 * set the first ExtraVars word to 0xC (moving the object on to its next step).
 * Returns the value left in r1: the incremented count, or 0 when the timer expired. */
u32 tick_frame_timer(BattleObject *object) {
    u32 timer = object->ExtraByte6b + 1;
    object->ExtraByte6b = timer;

    if (timer == FRAME_TIMER_LIMIT) {
        timer = 0;
        object->ExtraByte6b = timer;
        object->ExtraWord60 = NEXT_EXTRA_VAR;
    }
    return timer;
}

/* ai_wait60FramesThenSetSubState0C_8115EDC(r5 = battle object) -> r1 = timer value */
Next ai_wait60FramesThenSetSubState0C_8115EDC(void) {
    R1 = tick_frame_timer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_battlesweepCycleScriptSelect ── */
/* Battlesweep AI cycle script selection.
 * Every table-specified number of frames the object hands one tick to AI script 4,
 * otherwise it runs script 8. While the object's lock flags are set, it never switches
 * and the cycle timer is reset. */

enum {
    BATTLESWEEP_SCRIPT_NORMAL = 8,        /* AI script run on ordinary ticks */
    BATTLESWEEP_SCRIPT_HANDOFF = 4,       /* AI script given one tick per cycle */
    BATTLESWEEP_LOCK_FLAGS_MASK = 0xA000, /* object flags that pin the current script */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_ai_battlesweepCycleScriptSelect(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

ArmRefreshResult refresh_flip_and_arm(BattleObject *object);
/* generated wrapper: battleObject_refreshSpriteAndArm_800F2C6 calls its typed function refresh_sprite_and_arm directly (C values, no guest registers) */
static inline void call_battleObject_refreshSpriteAndArm_800F2C6_ai_battlesweepCycleScriptSelect(
    BattleObject *object, u32 *flip_and_arm_value) {
    *flip_and_arm_value = refresh_flip_and_arm(object).arm_y;
}

/* flip_and_arm_value is set from the last refresh_sprite_and_arm call. */
void select_battlesweep_cycle_script_with_flip_and_arm_value(AIData *aiData, BattleObject *object, AIState *aiState,
                                                             u32 *flip_and_arm_value) {
    u8 *cycleCounter = &object->ExtraByte6b;
    u8 scriptId = BATTLESWEEP_SCRIPT_NORMAL;

    /* While a lock flag is set, keep the current script and restart the cycle. */
    if (call_object_getFlag_ai_battlesweepCycleScriptSelect(object) & BATTLESWEEP_LOCK_FLAGS_MASK) {
        *cycleCounter = 0;
    } else {
        /* Compare the full count even if the stored byte wraps. */
        u32 count = *cycleCounter + 1;
        *cycleCounter = count;

        u8 version = aiData->Version_16;
        u8 cycleLimit = byte_8115E34[version];
        if (count > cycleLimit) {
            /* Cycle complete: give the handoff script one tick and restart the count. */
            *cycleCounter = 0;
            scriptId = BATTLESWEEP_SCRIPT_HANDOFF;
        }
    }

    aiState->ScriptId = scriptId;
    call_battleObject_refreshSpriteAndArm_800F2C6_ai_battlesweepCycleScriptSelect(object, flip_and_arm_value);
}

/* The same for callers that do not need flip_and_arm_value. */
void select_battlesweep_cycle_script(AIData *aiData, BattleObject *object, AIState *aiState) {
    u32 flip_and_arm_value = 0;
    select_battlesweep_cycle_script_with_flip_and_arm_value(aiData, object, aiState, &flip_and_arm_value);
}

Next ai_battlesweepCycleScriptSelect(void) {
    select_battlesweep_cycle_script_with_flip_and_arm_value(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), &R1);
    RETURN_TO_CALLER();
}

/* ── ai_startAttack0IfNoActorsHaveParams ── */
ClearPwrAtkResult set_object_attack(BattleObject *object, u32 action, u32 unk1c);

NonzeroParamSum find_nonzero_params(u32 offset, u32 min_name_id, u32 max_name_id, const BattleObject *object);

enum {
    ACTOR_SEARCH_OFFSET = 0x64, /* offset of the parameter checked on each enemy actor */
    ACTOR_SEARCH_SUM_IN = 0xA9, /* the other two values handed to the actor search */
    ACTOR_SEARCH_THIRD_IN = 0xAE,
    CHARGE_ATTACK_CYCLES_ai_startAttack0IfNoActorsHaveParams = 16,
    CHARGE_ATTACK_ACTION = 0xA
};

/* Start attack 0 with the AI's per-version parameters, but only when no battle
 * actor has a nonzero param. Either way, clear the AI's script id.
 * Returns the AI version if the attack was started, else the sum of the params
 * found by the actor search. */
static u32 start_attack_if_no_actor_has_params(BattleObject *battleObj, AIData *aiData, AIState *aiState,
                                               AIAttackVars *attackVars) {
    NonzeroParamSum found =
        find_nonzero_params(ACTOR_SEARCH_OFFSET, ACTOR_SEARCH_SUM_IN, ACTOR_SEARCH_THIRD_IN, battleObj);
    u32 targetClearOrSum = found.sum;

    if (found.count == 0) {
        /* No actor has a nonzero param: load attack timings for this AI version. */
        u32 version = aiData->Version_16;

        attackVars->AttackDuration = byte_8115E44[version];
        attackVars->Damage = byte_8115E14[version];
        attackVars->ExtraDamage = byte_8115E1C[version];
        attackVars->StepTimer = byte_8115E3C[version];
        attackVars->ChargeCycles = CHARGE_ATTACK_CYCLES_ai_startAttack0IfNoActorsHaveParams;

        /* Play the attack animation and set the extra variable. */
        battleObj->CurAnim = 1;
        battleObj->ExtraWord64 = 1;

        targetClearOrSum = set_object_attack(battleObj, CHARGE_ATTACK_ACTION, 0).targetClearValue;

        attackVars->StepInitialized = 0;
    }

    /* Both paths end by clearing the AI's script id. */
    aiState->ScriptId = 0;

    return targetClearOrSum;
}

/* ai_startAttack0IfNoActorsHaveParams: 08115F2E-08115F74 THUMB */
void ai_startAttack0_if_no_actors_have_params(BattleObject *battleObj) {
    AIDataBlocks *blocks = (AIDataBlocks *)battleObj->AIDataPtr;
    start_attack_if_no_actor_has_params(battleObj, battleObj->AIDataPtr, &blocks->State, &blocks->AttackVars);
}

Next ai_startAttack0IfNoActorsHaveParams(void) {
    u32 aiData = R4, object = R5;
    u32 aiState = R6;
    u32 attackVars = R7;
    R1 = start_attack_if_no_actor_has_params(G(BattleObject, object), G(AIData, aiData), G(AIState, aiState),
                                             G(AIAttackVars, attackVars));
    R4 = aiData, R5 = object;
    R6 = aiState;
    R7 = attackVars;
    RETURN_TO_CALLER();
}

/* ── ai_startSweepAttack_8115F74 ── */
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
MoveToPanelResult sweep_attack_run_step(BattleObject *object, AIAttackVars *vars);

u32 object_read_flags(BattleObject *object_addr);
/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_sub_8115F74(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

u32 set_attack_zero(u32 attack, BattleObject *object);
/* generated wrapper: object_setAttack0 calls its typed function set_attack_zero directly (C values, no guest registers) */
static inline void call_object_setAttack0_sub_8115F74(u32 attack, BattleObject *object) {
    set_attack_zero(attack, object);
}

enum {
    SWEEP_ATTACK_ACTION_ai_startSweepAttack_8115F74 = 0xB, /* action state of the sweep attack */
    SWEEP_LONGER_DURATION_FLAGS = 0xA000,                  /* object flags that lengthen the attack */
    SWEEP_EXTRA_DURATION_FRAMES = 60,
    SWEEP_ATTACK_VARIANT = 2,
    SWEEP_ATTACK_BOOST2 = 20,
    SWEEP_TIMER_OR_CYCLES = 21
};

/* Start a sweep attack: set up the attack vars, pick the closest enemy as the
 * target, compute the attack duration from the AI table, then run the sweep. */
MoveToPanelResult start_sweep_attack_sub_8115F74(AIData *ai_data, BattleObject *battle_object, AIState *ai_state,
                                                 AIAttackVars *attack_vars) {
    battle_object->CurAnim = CUR_ANIM_DESPAWN;
    attack_vars->PanelChooseCallback = A_battle_pickMoveTarget + 1;

    /* Target the closest enemy (opposite alliance). */
    u32 enemy_alliance = battle_object->Alliance ^ 1;
    attack_vars->TargetObjectPtr = find_closest_enemy(enemy_alliance, battle_object).object;

    /* Base duration comes from the AI table; some object flags make it longer. */
    u32 attack_duration = byte_8115E2C[ai_data->Version_16];
    if ((call_object_getFlag_sub_8115F74(battle_object) & SWEEP_LONGER_DURATION_FLAGS) != 0) {
        attack_duration += SWEEP_EXTRA_DURATION_FRAMES;
    }
    attack_vars->AttackDuration = attack_duration;

    attack_vars->AttackVariant = SWEEP_ATTACK_VARIANT;
    attack_vars->AttackBoost2 = SWEEP_ATTACK_BOOST2;
    attack_vars->TimerOrCycles = SWEEP_TIMER_OR_CYCLES;

    u32 attack_param = byte_8115E24[ai_data->Version_16];
    attack_vars->ScratchVarWord = attack_param;
    attack_vars->AiAttackParamWord = attack_param;

    call_object_setAttack0_sub_8115F74(SWEEP_ATTACK_ACTION_ai_startSweepAttack_8115F74, battle_object);

    MoveToPanelResult left = sweep_attack_run_step(battle_object, attack_vars);
    /* Reset the AI script id. */
    ai_state->ScriptId = 0;
    return left;
}

/* ai_startSweepAttack_8115F74: thin adapter. The output registers are left as the sweep step leaves them. */
Next ai_startSweepAttack_8115F74(void) {
    MoveToPanelResult left =
        start_sweep_attack_sub_8115F74(G(AIData, R4), G(BattleObject, R5), G(AIState, R6), G(AIAttackVars, R7));
    R1 = left.value, R3 = left.panelIndexOrAiData;
    RETURN_TO_CALLER();
}

/* ── battle_pickMoveTarget ── */
u32 object_read_flags(BattleObject *object_addr);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
PanelFlagResult_panelFlagCheck_8015D80 pick_panel_near_closest_enemy(BattleObject *object);
PickedPanel_battle_pickFilteredPanelNearEnemy_811606A
pick_panel_near_closest_enemy_battle_pickFilteredPanelNearEnemy_811606A(BattleObject *object);
PickedPanelNearEnemy pick_panel_near_closest_enemy_battle_pickPanelNearClosestEnemy(BattleObject *object,
                                                                                    const u32 *panelParamTable,
                                                                                    const s8 *panelOffsetList);
RemovePanelReserveOutcome release_panel_reservation(u32 gridX, u32 gridY, u32 reserver);

/* generated wrapper: object_getFlag calls its typed function object_read_flags directly (C values, no guest registers) */
static inline u32 call_object_getFlag_battle_pickMoveTarget(BattleObject *object_addr) {
    return object_read_flags(object_addr);
}

PanelTargetResult pick_random_move_target_panel(BattleObject *battle_context);
typedef struct {
    u32 column;
    u32 row;
} call_battle_pickRandomMoveTargetPanel_81160B0_result;
/* generated wrapper: battle_pickRandomMoveTargetPanel_81160B0 calls its typed function pick_random_move_target_panel directly (C values, no guest registers) */
static inline call_battle_pickRandomMoveTargetPanel_81160B0_result call_battle_pickRandomMoveTargetPanel_81160B0(
    BattleObject *battle_context) {
    PanelTargetResult result = pick_random_move_target_panel(battle_context);
    return (call_battle_pickRandomMoveTargetPanel_81160B0_result){result.r0, result.r1};
}

DirectionFlipResult set_direction_flip_from_closest_object(u32 x, u32 y, BattleObject *object);
/* generated wrapper: battle_setDirectionFlipFromClosestObject calls its typed function set_direction_flip_from_closest_object directly (C values, no guest registers) */
static inline void call_battle_setDirectionFlipFromClosestObject(u32 x, u32 y, BattleObject *object) {
    set_direction_flip_from_closest_object(x, y, object);
}

void set_sweep_sector_toward_enemy(BattleObject *object);
/* generated wrapper: battle_setSweepSectorTowardEnemy calls its typed function set_sweep_sector_toward_enemy directly (C values, no guest registers) */
static inline void call_battle_setSweepSectorTowardEnemy(BattleObject *object) {
    set_sweep_sector_toward_enemy(object);
}

typedef struct {
    u32 x;
    u32 y;
} MoveTarget;

/* Choose the panel an AI object moves to. ExtraByte69/ExtraByte6a hold the last saved target
 * column and row, which is used again when no new panel is found.
 * checked_index is set from the last remove_panel_reserve call. */
static MoveTarget pick_move_target(BattleObject *object, const u32 *panel_param_table, const s8 *panel_offset_list,
                                   u32 *checked_index) {
    enum {
        RANDOM_MOVE_OBJECT_FLAGS = 0xA000 /* object flags that select a random destination */
    };
    MoveTarget target;

    /* Reserve the current panel while choosing a destination. */
    reserve_panel_result reservation = reserve_panel(object->PanelX, object->PanelY, (ObjectHeader *)object);

    if (call_object_getFlag_battle_pickMoveTarget(object) & RANDOM_MOVE_OBJECT_FLAGS) {
        call_battle_pickRandomMoveTargetPanel_81160B0_result random =
            call_battle_pickRandomMoveTargetPanel_81160B0(object);
        target.x = random.column;
        target.y = random.row;

        if (target.x == 0) {
            target.x = object->ExtraByte69;
            target.y = object->ExtraByte6a;
        }

        object->ExtraByte69 = target.x;
        object->ExtraByte6a = target.y;
        object->DirectionFlip = 0;
    } else {
        PanelFlagResult_panelFlagCheck_8015D80 preferred = pick_panel_near_closest_enemy(object);
        target.x = preferred.resultBits;
        /* Where the picker gives no row, the reservation's object flags remain in its place. */
        target.y = (preferred.pickedY & preferred.keepMask) | (reservation.object_flags & ~preferred.keepMask);

        if (target.x == 0) {
            PickedPanel_battle_pickFilteredPanelNearEnemy_811606A alternate =
                pick_panel_near_closest_enemy_battle_pickFilteredPanelNearEnemy_811606A(object);
            target.x = alternate.resultBits;
            target.y = alternate.row;
        }

        if (target.x != 0) {
            call_battle_setDirectionFlipFromClosestObject(target.x, target.y, object);
            call_battle_setSweepSectorTowardEnemy(object);
            object->ExtraByte69 = target.x;
            object->ExtraByte6a = target.y;
        } else {
            /* The fallback leaves the saved target and facing unchanged. */
            PickedPanelNearEnemy fallback = pick_panel_near_closest_enemy_battle_pickPanelNearClosestEnemy(
                object, panel_param_table, panel_offset_list);
            target.x = fallback.x;
            target.y = fallback.y;

            if (target.x == 0) {
                target.x = object->ExtraByte69;
                target.y = object->ExtraByte6a;
            }
        }
    }

    *checked_index = release_panel_reservation(object->PanelX, object->PanelY, (uintptr_t)object).checkedIndex;
    return target;
}

Next battle_pickMoveTarget(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    MoveTarget target = pick_move_target(G(BattleObject, R5), G(u32, A_byte_8116190), G(s8, A_byte_8116180), &R3);
    R0 = target.x;
    R1 = target.y;
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── ai_pickPanelNearClosestEnemy ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
typedef struct {
    u32 param;
    u32 args;
} call_GetAllianceDependentPanelParamArgs_result_ai_pickPanelNearClosestEnemy;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result_ai_pickPanelNearClosestEnemy
call_GetAllianceDependentPanelParamArgs_ai_pickPanelNearClosestEnemy(u32 *table, BattleObject *object) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(table, object);
    return (call_GetAllianceDependentPanelParamArgs_result_ai_pickPanelNearClosestEnemy){result.param, result.args};
}

ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
PanelDraw draw_flagged_panel_with_seed_sign(u32 panel_x, u32 panel_y, u32 arg2, u32 arg3, const s8 *table,
                                            BattleObject *enemy_object, u32 *seed_sign);

/* Search around the closest enemy using this object's panel search pattern.
 * second_value is set by the last of these calls: find_closest_enemy, panel_flag_check. */
PanelFlagResult_panelFlagCheck_8015D80 pick_panel_near_closest_enemy_with_second_value(BattleObject *object,
                                                                                       u32 *second_value) {
    u32 enemyAlliance = object->Alliance ^ 1;
    ClosestEnemy closest_enemy = find_closest_enemy(enemyAlliance, object);
    *second_value = closest_enemy.indexOrDistance;
    BattleObject *enemy = closest_enemy.object;

    u32 patternIndex = object->ExtraByte68;
    s8 *pattern = off_81160C4[patternIndex];
    u32 enemyY = enemy->PanelY;
    u32 enemyX = enemy->PanelX;

    call_GetAllianceDependentPanelParamArgs_result_ai_pickPanelNearClosestEnemy params =
        call_GetAllianceDependentPanelParamArgs_ai_pickPanelNearClosestEnemy(byte_8116190, object);

    u32 seed_sign = 0;
    PanelDraw panel_draw =
        draw_flagged_panel_with_seed_sign(enemyX, enemyY, params.param, params.args, pattern, object, &seed_sign);
    *second_value = (panel_draw.second_value & panel_draw.second_mask) | ((*second_value) & ~panel_draw.second_mask);
    return panel_draw.panel;
}

/* The same for callers that do not need second_value. */
PanelFlagResult_panelFlagCheck_8015D80 pick_panel_near_closest_enemy(BattleObject *object) {
    u32 second_value = 0;
    return pick_panel_near_closest_enemy_with_second_value(object, &second_value);
}

Next ai_pickPanelNearClosestEnemy(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    PanelFlagResult_panelFlagCheck_8015D80 pick =
        pick_panel_near_closest_enemy_with_second_value(G(BattleObject, R5), &R1);
    R0 = pick.resultBits;
    R1 = (pick.pickedY & pick.keepMask) | (R1 & ~pick.keepMask);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_pickFilteredPanelNearEnemy_811606A ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
typedef struct {
    u32 param;
    u32 args;
} call_GetAllianceDependentPanelParamArgs_result_sub_811606A;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result_sub_811606A
call_GetAllianceDependentPanelParamArgs_sub_811606A(u32 *table, BattleObject *object) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(table, object);
    return (call_GetAllianceDependentPanelParamArgs_result_sub_811606A){result.param, result.args};
}

ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
PanelFlagResult_panelFlagCheck_8015D80 panel_flag_check(u32 panel_x, u32 panel_y, u32 arg2, u32 arg3, const s8 *table,
                                                        BattleObject *enemy_object);

/* Pick a panel near the closest enemy, using the object's current search pattern. */
PickedPanel_battle_pickFilteredPanelNearEnemy_811606A
pick_panel_near_closest_enemy_battle_pickFilteredPanelNearEnemy_811606A(BattleObject *object) {
    ClosestEnemy target = find_closest_enemy(object->Alliance ^ 1u, object);

    const s8 *pattern = off_81160E0[object->ExtraByte68];
    u32 enemyRow = target.object->PanelY;
    u32 enemyColumn = target.object->PanelX;

    call_GetAllianceDependentPanelParamArgs_result_sub_811606A params =
        call_GetAllianceDependentPanelParamArgs_sub_811606A(byte_8116190, object);

    PanelFlagResult_panelFlagCheck_8015D80 pick =
        panel_flag_check(enemyColumn, enemyRow, params.param, params.args, pattern, object);

    return (PickedPanel_battle_pickFilteredPanelNearEnemy_811606A){pick.resultBits, (pick.pickedY & pick.keepMask) |
                                                                                        (enemyRow & ~pick.keepMask)};
}

Next battle_pickFilteredPanelNearEnemy_811606A(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    PickedPanel_battle_pickFilteredPanelNearEnemy_811606A picked =
        pick_panel_near_closest_enemy_battle_pickFilteredPanelNearEnemy_811606A(G(BattleObject, R5));
    R0 = picked.resultBits;
    R1 = picked.row;
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_pickPanelNearClosestEnemy ── */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
PanelFlagResult_panelFlagCheck_8015D80 panel_flag_check(u32 panel_x, u32 panel_y, u32 arg2, u32 arg3, const s8 *table,
                                                        BattleObject *enemy_object);

/* Battle AI: find the closest opposing battle object and pick a random valid panel
 * around it, using the panel parameters for the acting object's alliance.
 * If no panel coordinate is written by the picker, the enemy's panel row is returned as y. */
PickedPanelNearEnemy pick_panel_near_closest_enemy_battle_pickPanelNearClosestEnemy(BattleObject *object,
                                                                                    const u32 *panelParamTable,
                                                                                    const s8 *panelOffsetList) {
    BattleObject *enemy = find_closest_enemy(object->Alliance ^ 1, object).object;
    u32 enemyY = enemy->PanelY;
    u32 enemyX = enemy->PanelX;

    PanelParamPair params = get_alliance_dependent_panel_param_args(panelParamTable, object);

    PanelFlagResult_panelFlagCheck_8015D80 picked =
        panel_flag_check(enemyX, enemyY, params.param, params.args, panelOffsetList, object);

    /* keepMask is all ones when the picker produced a y coordinate, else zero */
    return (PickedPanelNearEnemy){picked.resultBits, picked.keepMask ? picked.pickedY : enemyY};
}

Next battle_pickPanelNearClosestEnemy(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    PickedPanelNearEnemy panel = pick_panel_near_closest_enemy_battle_pickPanelNearClosestEnemy(
        G(BattleObject, R5), G(u32, A_byte_8116190), G(s8, A_byte_8116180));
    R0 = panel.x;
    R1 = panel.y;
    R4 = saved4;
    R5 = saved5;
    R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── battle_pickRandomMoveTargetPanel_81160B0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelParamPair get_alliance_dependent_panel_param_args(const u32 *table, BattleObject *object);
typedef struct {
    u32 param;
    u32 args;
} call_GetAllianceDependentPanelParamArgs_result_battle_pickRandomMoveTargetPanel_81160B0;
/* generated wrapper: GetAllianceDependentPanelParamArgs calls its typed function get_alliance_dependent_panel_param_args directly (C values, no guest registers) */
static inline call_GetAllianceDependentPanelParamArgs_result_battle_pickRandomMoveTargetPanel_81160B0
call_GetAllianceDependentPanelParamArgs_battle_pickRandomMoveTargetPanel_81160B0(u32 *table, BattleObject *object) {
    PanelParamPair result = get_alliance_dependent_panel_param_args(table, object);
    return (call_GetAllianceDependentPanelParamArgs_result_battle_pickRandomMoveTargetPanel_81160B0){result.param,
                                                                                                     result.args};
}

PanelPick_sub_8015C94 pick_random_other_panel_sub_8015C94(u32 required, u32 forbidden, BattleObject *obj);

/* Picks a random panel for the battle object to move to: looks up the panel
 * requirements for its alliance in the ROM table byte_81161A0, then picks among
 * the matching panels other than the current one. Returns the panel's X and Y. */
PanelTargetResult pick_random_move_target_panel(BattleObject *battle_context) {
    call_GetAllianceDependentPanelParamArgs_result_battle_pickRandomMoveTargetPanel_81160B0 params =
        call_GetAllianceDependentPanelParamArgs_battle_pickRandomMoveTargetPanel_81160B0(byte_81161A0, battle_context);

    /* The context is the battle object. The shared signature of this function
     * carries its address as a u32, so it is converted to a pointer here; typing
     * the parameter as BattleObject * requires changing the callers as well. */
    PanelPick_sub_8015C94 picked = pick_random_other_panel_sub_8015C94(params.param, params.args, battle_context);

    PanelTargetResult result = {picked.panel_x, picked.panel_y};
    return result;
}

/* battle_pickRandomMoveTargetPanel_81160B0(r5 = battle context) -> r0, r1 */
Next battle_pickRandomMoveTargetPanel_81160B0(void) {
    PanelTargetResult result = pick_random_move_target_panel(G(BattleObject, R5));
    R0 = result.r0;
    R1 = result.r1;
    RETURN_TO_CALLER();
}

/* ── battle_setDirectionFlipFromClosestObject ── */
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);

/* Face the object back toward the closest enemy if the given panel column lies past
 * that enemy in the object's enemy direction. */
DirectionFlipResult set_direction_flip_from_closest_object(u32 x, u32 y, BattleObject *object) {
    u32 enemyAlliance = object->Alliance ^ 1;
    BattleObject *closest = find_closest_enemy(enemyAlliance, object).object;
    u32 columnsFromEnemy = x - closest->PanelX;
    u32 direction = get_alliance_direction_object_getEnemyDirection(object).direction;

    /* Only the column matters: the row does not change which way the object faces. */
    bool isPastEnemy = (s32)(columnsFromEnemy * direction) > 0;
    object->DirectionFlip = isPastEnemy;

    return (DirectionFlipResult){x, y, (uintptr_t)object};
}

Next battle_setDirectionFlipFromClosestObject(void) {
    DirectionFlipResult result = set_direction_flip_from_closest_object(R0, R1, G(BattleObject, R5));
    R0 = result.x;
    R1 = result.y;
    R5 = result.object;
    RETURN_TO_CALLER();
}

/* ── battle_setSweepSectorTowardEnemy ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
/* generated wrapper: object_getEnemyDirection calls its typed function get_alliance_direction_object_getEnemyDirection directly (C values, no guest registers) */
static inline u32 call_object_getEnemyDirection_battle_setSweepSectorTowardEnemy(BattleObject *object) {
    return get_alliance_direction_object_getEnemyDirection(object).direction;
}

typedef struct {
    BattleObject *enemy;
    BattleObject *sweepingObject;
} call_battleObject_findClosestEnemyBattleObject_80103F8_result_battle_setSweepSectorTowardEnemy;
ClosestEnemy find_closest_enemy(u32 alliance, BattleObject *self);
/* generated wrapper: battleObject_findClosestEnemyBattleObject_80103F8 calls its typed function find_closest_enemy directly (C values, no guest registers) */
static inline call_battleObject_findClosestEnemyBattleObject_80103F8_result_battle_setSweepSectorTowardEnemy
call_battleObject_findClosestEnemyBattleObject_80103F8_battle_setSweepSectorTowardEnemy(u32 r0, BattleObject *r5) {
    ClosestEnemy result = find_closest_enemy(r0, r5);
    return (call_battleObject_findClosestEnemyBattleObject_80103F8_result_battle_setSweepSectorTowardEnemy){
        result.object, r5};
}

/* Sweep sector codes: each row has a pair of sectors (ahead, behind); the
 * odd one of the pair faces backward. */
enum {
    SWEEP_PAIR_ROW_ABOVE_ENEMY = 0,
    SWEEP_PAIR_ROW_BELOW_ENEMY = 2,
    SWEEP_PAIR_ROW_SAME_AS_ENEMY = 4,
    SWEEP_BACKWARD_STEP = 1
};

void set_sweep_sector_toward_enemy(BattleObject *object) {
    u32 direction = call_object_getEnemyDirection_battle_setSweepSectorTowardEnemy(object);
    u32 enemyAlliance = object->Alliance ^ 1;
    call_battleObject_findClosestEnemyBattleObject_80103F8_result_battle_setSweepSectorTowardEnemy closest =
        call_battleObject_findClosestEnemyBattleObject_80103F8_battle_setSweepSectorTowardEnemy(enemyAlliance, object);

    BattleObject *enemy = closest.enemy;
    BattleObject *sweeper = closest.sweepingObject;
    u32 enemyX = enemy->PanelX;
    u32 enemyY = enemy->PanelY;
    u32 panelX = sweeper->PanelX;
    u32 panelY = sweeper->PanelY;
    s32 relativeX = (panelX - enemyX) * direction;
    u8 sector;

    /* Pick the row pair from the enemy's row, then the backward step on the odd sector. */
    if (panelY == enemyY) {
        sector = SWEEP_PAIR_ROW_SAME_AS_ENEMY;
    } else if (panelY < enemyY) {
        sector = SWEEP_PAIR_ROW_ABOVE_ENEMY;
    } else {
        sector = SWEEP_PAIR_ROW_BELOW_ENEMY;
    }

    if (relativeX > 0) {
        sector += SWEEP_BACKWARD_STEP;
    }

    sweeper->ExtraByte68 = sector;
}

Next battle_setSweepSectorTowardEnemy(void) {
    u32 savedR0 = R0, savedR1 = R1, object = R5;
    set_sweep_sector_toward_enemy(G(BattleObject, object));
    R0 = savedR0;
    R1 = savedR1;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ai_initRandomPanelState ── */
RngStep advance_rng_GetRNG(void);
SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);

enum {
    RANDOM_DIRECTION_MASK = 3, /* random direction 0..3 */
};

/* Reset the random-panel AI state of an object: pick a random direction,
 * remember the current panel, clear the extra vars and forbid sliding. */
static void ai_init_random_panel_state(BattleObject *obj) {
    RngStep rng;
    u8 panelX;
    u8 panelY;

    obj->ExtraWord64 = 0;

    rng = advance_rng_GetRNG();
    obj->ExtraByte68 = rng.result & RANDOM_DIRECTION_MASK;

    panelX = obj->PanelX;
    panelY = obj->PanelY;
    obj->ExtraByte69 = panelX; /* panel X when the AI started */
    obj->ExtraByte6a = panelY; /* panel Y when the AI started */
    obj->ExtraByte6b = 0;      /* step counter */

    obj->ExtraWord60 = 0;

    object_set_flag1(OBJECT_FLAGS_CANNOT_SLIDE, obj);
}

/* ai_initRandomPanelState(r5 = battle object) */
Next ai_initRandomPanelState(void) {
    ai_init_random_panel_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_noop_81162AA ── */
/* Empty routine: the original only saves and restores registers.
 * Callers read r5 afterwards, so the value passes through unchanged. */
u32 empty_routine(u32 value) {
    return value;
}

/* battle_noop_81162AA(r5 = value) -> r5 (unchanged) */
Next battle_noop_81162AA(void) {
    R5 = empty_routine(R5);
    RETURN_TO_CALLER();
}

/* ── battle_despawnObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 reset_object_action_state_battle_ResetObjectActionState_80165B8(BattleObject *object);
/* generated wrapper: battle_ResetObjectActionState_80165B8 calls its typed function reset_object_action_state_battle_ResetObjectActionState_80165B8 directly (C values, no guest registers) */
static inline void call_battle_ResetObjectActionState_80165B8_battle_despawnObject(BattleObject *object) {
    reset_object_action_state_battle_ResetObjectActionState_80165B8(object);
}

SetFlagResult object_set_flag1(u32 flagBits, BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

enum {
    DESPAWN_OBJECT_FLAG = 0x800000 /* collision ObjectFlags1 bit set on a despawning object */
};

/* Cancel the object's action, mark it for despawn, and remove its collision region.
 * Returns 0, the value that clearing the collision region leaves for the caller. */
static u32 despawn_battle_object(BattleObject *object) {
    call_battle_ResetObjectActionState_80165B8_battle_despawnObject(object);
    object_set_flag1(DESPAWN_OBJECT_FLAG, object);
    clear_collision_region_object_clearCollisionRegion(object);
    return 0;
}

Next battle_despawnObject(void) {
    R1 = despawn_battle_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}
