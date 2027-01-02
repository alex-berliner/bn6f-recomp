/*
 * battle/objects/colonel_force.c
 * The soldiers of ColForce.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0xcf_80DF328 ── */
void init_panel_object_spawn_panelObjectInitAndDispatch(BattleObject *object);
void update_panel_object_spawn_panelObjectInitAndDispatch(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
void step_paused_sprite(BattleObject *obj);

/* Per-frame update of a type 3 object, index 0xCF: run the handler of its current state, then advance the sprite
 * (also while it is paused). */
static void update_object_t3_0xcf(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_panel_object_spawn_panelObjectInitAndDispatch(object);
        break;
    case CUR_STATE_UPDATE:
        update_panel_object_spawn_panelObjectInitAndDispatch(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* past the handler table */
        break;
    }
    step_paused_sprite(object);
}

/* t3_0xcf_80DF328(r5 = battle object) */
Next t3_0xcf_80DF328(void) {
    u32 saved_r5 = R5;
    update_object_t3_0xcf(G(BattleObject, R5));
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── spawn_panelObjectInitAndDispatch ── */
void set_coordinates_from_panels(BattleObject *battleObject);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
ObjectFlip read_object_flip(BattleObject *obj);
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
WaitTimerResult_battle_updateWaitTimerPhase update_wait_timer_phase(BattleObject *obj, u32 callerValue, bool carry,
                                                                    bool overflow);
WaitPhaseResult_battle_waitPhaseHandler wait_phase_battle_waitPhaseHandler(BattleObject *obj, u32 incoming_value,
                                                                           bool carry, bool overflow);
Fire3ShotsResult fire_3_random_offset_shots(BattleObject *obj, u32 spawnOutFirst, u32 spawnOutThird);
WaitPhaseResult_battle_objectWaitPhaseHandler wait_phase_step_battle_objectWaitPhaseHandler(BattleObject *object,
                                                                                            u32 callerPhase, bool carry,
                                                                                            bool overflow);
DelayDestroyResult delay_then_destroy(BattleObject *object, u32 incoming_phase, bool carry, bool overflow);

enum {
    FALLING_SPRITE_LOAD_FLAGS = 0x80,
    FALLING_SPRITE_CATEGORY = 0x10,
    FALLING_SPRITE_INDEX = 0x1D,
    FALLING_ANIM = 3,
    FALLING_START_Z = 0xFF0000,
};

/* CurAction values (byte offsets into the handler table) */
enum { FALLING_WAIT = 0, FALLING_PHASE = 4, FALLING_SHOTS = 8, FALLING_PHASE_END = 0xC, FALLING_LEAVE = 0x10 };

/* Sets up an object that starts high above its panel. */
void init_panel_object_spawn_panelObjectInitAndDispatch(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;

    set_coordinates_from_panels(object);
    object->ZCoord = FALLING_START_Z;
    load_object_sprite_sprite_load(FALLING_SPRITE_LOAD_FLAGS, FALLING_SPRITE_CATEGORY, FALLING_SPRITE_INDEX, header);
    set_sprite_no_shadow(header);
    object->Flags |= OBJECT_FLAG_VISIBLE;
    object->CurAnim = FALLING_ANIM;
    object->CurAnimCopy = FALLING_ANIM;
    set_sprite_animation_sprite_setAnimation(header, FALLING_ANIM);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(0, header);
    set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* Runs the current action. The end of the battle destroys the object; time stop holds it. */
void update_panel_object_spawn_panelObjectInitAndDispatch(BattleObject *object) {
    if (check_battle_over().result != 0) {
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }
    if (battle_time_stop_flag() != 0) {
        return;
    }
    switch (object->CurAction) {
    case FALLING_WAIT:
        update_wait_timer_phase(object, 0, false, false);
        break;
    case FALLING_PHASE:
        wait_phase_battle_waitPhaseHandler(object, 0, false, false);
        break;
    case FALLING_SHOTS:
        fire_3_random_offset_shots(object, off_80DF3B8[FALLING_SHOTS / sizeof(*off_80DF3B8)],
                                   (uintptr_t)eToolkit.BattleStatePtr);
        break;
    case FALLING_PHASE_END:
        wait_phase_step_battle_objectWaitPhaseHandler(object, 0, false, false);
        break;
    case FALLING_LEAVE:
        delay_then_destroy(object, 0, false, false);
        break;
    default: /* past the handler table */
        break;
    }
}

/* spawn_panelObjectInitAndDispatch(r5 = battle object) */
Next spawn_panelObjectInitAndDispatch(void) {
    init_panel_object_spawn_panelObjectInitAndDispatch(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* loc_80DF390(r5 = battle object) */
Next loc_80DF390(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    update_panel_object_spawn_panelObjectInitAndDispatch(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_updateWaitTimerPhase ── */

enum { WAIT_TIMER_PHASE_COUNTING = 4, WAIT_TIMER_DONE_ACTION = 4 };

/* Wait phase of a battle object's action. The first call arms the timer from Param1.
 * Later calls count it down, and when it runs out the object moves to the next action
 * with its phase reset. The caller's value, carry and overflow pass through on the first call. */
WaitTimerResult_battle_updateWaitTimerPhase update_wait_timer_phase(BattleObject *obj, u32 callerValue, bool carry,
                                                                    bool overflow) {
    WaitTimerResult_battle_updateWaitTimerPhase result;
    u32 oldTimer;
    u32 timer;

    if (obj->CurPhase == 0) {
        u32 delay;

        obj->CurPhase = WAIT_TIMER_PHASE_COUNTING;
        delay = obj->Param1;
        obj->Timer = delay;

        result.timerValue = delay;
        result.phaseValue = WAIT_TIMER_PHASE_COUNTING;
        result.carry = carry;
        result.overflow = overflow;
        return result;
    }

    /* Count down by one frame */
    oldTimer = obj->Timer;
    timer = oldTimer - 1;
    obj->Timer = timer;

    result.phaseValue = callerValue;
    result.carry = oldTimer >= 1;
    result.overflow = (((oldTimer ^ 1) & (oldTimer ^ timer)) >> 31) != 0;

    /* Time is up: advance the action and clear the phase */
    if ((s32)timer <= 0) {
        obj->CurAction = WAIT_TIMER_DONE_ACTION;
        timer = 0;
        obj->CurPhaseAndPhaseInitialized = timer;
    }

    result.timerValue = timer;
    return result;
}

/* battle_updateWaitTimerPhase(r5 = battle object) -> r0, r1, flags */
Next battle_updateWaitTimerPhase(void) {
    WaitTimerResult_battle_updateWaitTimerPhase r =
        update_wait_timer_phase(G(BattleObject, R5), R1, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = r.timerValue;
    R1 = r.phaseValue;
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_waitPhaseHandler ── */

/* Wait phase of a battle object: on the first frame, start a 20-frame timer with the
 * object on the ground in animation 0; once the timer runs out, move to action 8.
 * incoming_value, carry and overflow are the incoming values, kept where the handler leaves them alone. */
WaitPhaseResult_battle_waitPhaseHandler wait_phase_battle_waitPhaseHandler(BattleObject *obj, u32 incoming_value,
                                                                           bool carry, bool overflow) {
    /* the two ends of the signed word range, used to reproduce a set overflow flag */
    static const u32 SIGNED_WORD_MIN = 1u << 31;

    WaitPhaseResult_battle_waitPhaseHandler result;
    result.phase_value = incoming_value;

    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->CurAnim = 0;
        /* one word-wide store: clears Z together with the halfword after it */
        *(u32 *)&obj->Z = 0;
        obj->Timer = BATTLE_OBJECT_TIMER_ATTACK_DELAY;

        result.last_value = BATTLE_OBJECT_TIMER_ATTACK_DELAY;
        result.phase_value = BATTLE_OBJECT_PHASE_WAIT;
    } else {
        u32 timer = obj->Timer;
        u32 remaining = timer - 1;
        obj->Timer = remaining;

        result.last_value = remaining;

        if ((s32)remaining <= 0) {
            obj->CurAction = CUR_ACTION_DELAY_WAIT;
            obj->CurPhaseAndPhaseInitialized = 0;
            result.last_value = 0;
        }
    }
    return result;
}

/* battle_waitPhaseHandler(battle object) -> last value, phase value, flags */
Next battle_waitPhaseHandler(void) {
    WaitPhaseResult_battle_waitPhaseHandler result =
        wait_phase_battle_waitPhaseHandler(G(BattleObject, R5), R1, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.last_value;
    R1 = result.phase_value;
    RETURN_TO_CALLER();
}

/* ── ai_fire3RandomOffsetShots ── */
PositiveRngResult step_positive_rng(void);
FrontDirection front_direction_of(BattleObject *obj);
SpawnT3Result spawn_t3_then_init(u32 owner_obj, u32 spawn_a, u32 spawn_b, u32 arg3, u32 arg4, BattleObject *init_arg,
                                 u32 damage);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    SHOT_COUNT = 3,
    SHOT_INTERVAL_FRAMES = 10,
    SHOT_OFFSET_INDEX_MASK = 3, /* picks one of the four table offsets */
    SHOT_SPAWN_PARAM = 0x12,
    SHOT_SOUND_EFFECT = 0xB9
};

/* Attack phase that fires three shots, one every 10 frames, each with a random offset.
 * After the third shot the object switches to action 0xC.
 * On frames without a shot the two spawn values are returned as they were passed in. */
Fire3ShotsResult fire_3_random_offset_shots(BattleObject *obj, u32 spawnOutFirst, u32 spawnOutThird) {
    Fire3ShotsResult result = {0, spawnOutFirst, spawnOutThird};

    if (obj->CurPhase == 0) {
        /* first frame: start the animation and fire right away */
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->CurAnim = 1;
        obj->Timer2 = SHOT_COUNT; /* shots left */
        obj->Timer = 0;           /* frames until the next shot */
    }

    s32 framesLeft = obj->Timer - 1;
    obj->Timer = framesLeft;
    if (framesLeft > 0) {
        result.value = framesLeft;
        return result;
    }
    obj->Timer = SHOT_INTERVAL_FRAMES;

    /* pick one of four offsets for this shot */
    u32 offsetIndex = step_positive_rng().value & SHOT_OFFSET_INDEX_MASK;
    u32 offset = dword_80DF484[offsetIndex] << 16;

    /* spawn the shot one panel in front of the object */
    u32 panelX = front_direction_of(obj).facing_multiplier + obj->PanelX;
    SpawnT3Result shot = spawn_t3_then_init(panelX, obj->PanelY, obj->Element, offset, SHOT_SPAWN_PARAM, obj,
                                            obj->DamageAndStaminaDamageCounterDisabler);
    result.spawnOutFirst = shot.out_first;
    result.spawnOutThird = shot.out_third;
    play_sound_effect(SHOT_SOUND_EFFECT, shot.out_second);

    s32 shotsLeft = obj->Timer2 - 1;
    obj->Timer2 = shotsLeft;
    if (shotsLeft > 0) {
        result.value = shotsLeft;
        return result;
    }

    /* all shots fired: move on to the next action */
    obj->CurAction = CUR_ACTION_WAIT_TIMER;
    obj->CurPhaseAndPhaseInitialized = 0;
    result.value = 0;
    return result;
}

/* ai_fire3RandomOffsetShots(r5 = battle object) -> r0, r1, r3; r4 and r6 are preserved */
Next ai_fire3RandomOffsetShots(void) {
    u32 savedR4 = R4, savedR6 = R6;
    Fire3ShotsResult result = fire_3_random_offset_shots(G(BattleObject, R5), R1, R3);
    R0 = result.value;
    R1 = result.spawnOutFirst;
    R3 = result.spawnOutThird;
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battle_objectWaitPhaseHandler ── */
enum {
    WAIT_PHASE_COUNTING_battle_objectWaitPhaseHandler = 4, /* CurPhase once the wait has been started */
    WAIT_ANIM = 3,
    WAIT_FRAMES_battle_objectWaitPhaseHandler = 10,
    ACTION_AFTER_WAIT_battle_objectWaitPhaseHandler = 0x10
};

/* Hold a battle object in a 10-frame wait, then move it on to its next action. */
WaitPhaseResult_battle_objectWaitPhaseHandler wait_phase_step_battle_objectWaitPhaseHandler(BattleObject *object,
                                                                                            u32 callerPhase, bool carry,
                                                                                            bool overflow) {
    WaitPhaseResult_battle_objectWaitPhaseHandler result;
    result.phase = callerPhase;
    result.carry = carry;
    result.overflow = overflow;

    if (object->CurPhase == 0) {
        /* first frame: set the pose and start the countdown */
        result.phase = WAIT_PHASE_COUNTING_battle_objectWaitPhaseHandler;
        object->CurPhase = WAIT_PHASE_COUNTING_battle_objectWaitPhaseHandler;
        object->CurAnim = WAIT_ANIM;
        object->Timer = WAIT_FRAMES_battle_objectWaitPhaseHandler;
        result.value = WAIT_FRAMES_battle_objectWaitPhaseHandler;
        return result;
    }

    /* later frames: tick the timer down by one */
    u32 timer = object->Timer;
    u32 framesLeft = timer - 1;
    object->Timer = framesLeft;

    result.carry = timer >= 1;
    result.overflow = false;
    result.value = framesLeft;

    if ((s32)framesLeft <= 0) {
        /* wait is over: change action and reset the phase for it */
        object->CurAction = ACTION_AFTER_WAIT_battle_objectWaitPhaseHandler;
        object->CurPhaseAndPhaseInitialized = 0;
        result.value = 0;
    }
    return result;
}

Next battle_objectWaitPhaseHandler(void) {
    WaitPhaseResult_battle_objectWaitPhaseHandler result =
        wait_phase_step_battle_objectWaitPhaseHandler(G(BattleObject, R5), R1, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.value;
    R1 = result.phase;
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_objectDelayThenDestroyUpdate ── */
enum { DELAY_PHASE_COUNTING = 4, DELAY_ANIM = 2, DELAY_FRAMES = 13 };

/* On the first frame, start the animation and the delay timer. On later frames, count the
 * timer down and switch the object to its destroy state once it runs out.
 * The phase, carry and overflow passed in are kept unless the path sets them. */
DelayDestroyResult delay_then_destroy(BattleObject *object, u32 incoming_phase, bool carry, bool overflow) {
    DelayDestroyResult result;
    result.phase = incoming_phase;
    result.carry = carry;
    result.overflow = overflow;

    if (object->CurPhase == 0) {
        object->CurPhase = DELAY_PHASE_COUNTING;
        object->CurAnim = DELAY_ANIM;
        object->Timer = DELAY_FRAMES;
        result.value = DELAY_FRAMES;
        result.phase = DELAY_PHASE_COUNTING;
        return result;
    }

    u32 timer = object->Timer;
    u32 frames_left = timer - 1;
    result.carry = timer >= 1;
    result.overflow = (((timer ^ 1) & (timer ^ frames_left)) >> 31) != 0;
    object->Timer = frames_left;
    result.value = frames_left;

    if ((s32)frames_left <= 0) {
        result.value = CUR_STATE_DESTROY;
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
    return result;
}

/* Battle object in; timer or state and phase out; flags set from the result. */
Next battle_objectDelayThenDestroyUpdate(void) {
    DelayDestroyResult result = delay_then_destroy(G(BattleObject, R5), R1, CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.value;
    R1 = result.phase;
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObjectCfAtPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 objectAddr;
    BattleObject *object;
    ObjectHeader *header;
} call_object_spawnType3_result_battle_spawnObjectCfAtPanel;
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: object_spawnType3 calls its typed function spawn_type3 directly (C values, no guest registers) */
static inline call_object_spawnType3_result_battle_spawnObjectCfAtPanel
call_object_spawnType3_battle_spawnObjectCfAtPanel(u32 index, u32 x, u32 y, u32 z, u32 params) {
    SpawnedBattleObject result = spawn_type3(index, x, y, z, params);
    return (call_object_spawnType3_result_battle_spawnObjectCfAtPanel){(u32)(uintptr_t)result.object, result.object,
                                                                       (ObjectHeader *)result.object};
}

#define SPAWN_TYPE3_OBJECT_CF 0xCF

/* The three values the function returns in its first outputs, and the parent's address */

/* Spawn type 3 object 0xCF at a panel, on the same side and facing the same way as its parent.
 * If no object could be spawned, the first three values are panelX, panelY and element. */
u32 spawn_object_cf_at_panel(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                             BattleObject *parentObject, u32 parentAddr, u32 damage) {
    u32 result = parentAddr;
    call_object_spawnType3_result_battle_spawnObjectCfAtPanel spawned =
        call_object_spawnType3_battle_spawnObjectCfAtPanel(SPAWN_TYPE3_OBJECT_CF, panelY, element, spawnArg3,
                                                           spawnArg4);

    if (spawned.objectAddr != 0) {
        BattleObject *object = spawned.object;
        ObjectHeader *header = spawned.header;
        u32 alliance;
        u32 headerFlags;

        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        /* damage and stamina damage counter disabler, as the spawn call returned it */
        object->DamageAndStaminaDamageCounterDisabler = damage;

        /* the new object takes its parent's side and facing */
        alliance = parentObject->AllianceAndDirectionFlip;
        object->AllianceAndDirectionFlip = alliance;

        headerFlags = header->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
        header->Flags = headerFlags;
    }
    return result;
}

/* battle_spawnObjectCfAtPanel(panel X, panel Y, element, spawn argument 3, spawn argument 4,
 * parent object) -> first output, second output, third output, parent (restored),
 * and the spawn call's last output */
Next battle_spawnObjectCfAtPanel(void) {
    u32 result = spawn_object_cf_at_panel(R0, R1, R2, R3, R4, G(BattleObject, R5), R5, R6);
    R5 = result;
    RETURN_TO_CALLER();
}
