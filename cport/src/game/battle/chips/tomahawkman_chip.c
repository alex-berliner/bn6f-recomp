/*
 * battle/chips/tomahawkman_chip.c
 * The TomahawkMan chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0xa_80B97C0 ── */
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);
void init_object_sprite_sub_80B97E4(BattleObject *object);
void run_cur_action_handler_battle_runCurActionHandler(BattleObject *object, BattleObject *object_address,
                                                       u32 sound_param, bool carry, bool overflow);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Per-frame update of a battle object: run the handler for its current state
 * (init, current action, or free), then advance its sprite, respecting timestop.
 * The sound parameter, carry and overflow are handed through to the action handler. */
static void update_object_by_state_t1_0xa_80B97C0(BattleObject *obj, BattleObject *object_address, u32 sound_param,
                                                  bool carry, bool overflow) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        init_object_sprite_sub_80B97E4(obj);
        break;
    case CUR_STATE_UPDATE:
        run_cur_action_handler_battle_runCurActionHandler(obj, object_address, sound_param, carry, overflow);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(obj);
        break;
    default:
        /* not a state of this object: past the end of the handler table */
        break;
    }
    update_sprite_timestop_object_updateSpriteTimestop((ObjectHeader *)obj, (ObjectHeader *)obj, obj);
}

/* t1_0xa_80B97C0(r5 = battle object) */
Next t1_0xa_80B97C0(void) {
    u32 object = R5, saved_r4 = R4;
    update_object_by_state_t1_0xa_80B97C0(G(BattleObject, R5), G(BattleObject, object), R2, CARRY_FLAG(),
                                          OVERFLOW_FLAG());
    R5 = object;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteOnPanel_80B97E4 ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);

/* Arguments of the sprite_load call that loads a battle object's sprite. */
enum {
    SPRITE_LOAD_FLAGS = 0x80,
    SPRITE_LOAD_CATEGORY = 8,
    SPRITE_LOAD_INDEX = 7,
};

/* Initialize a battle object's sprite: place it on its panel at ground height, load
 * its sprite, start animation 0 with palette 0, face it the right way and move it
 * to the update state. */
void init_object_sprite_sub_80B97E4(BattleObject *object) {
    ObjectHeader *header = (ObjectHeader *)object;

    set_coordinates_from_panels(object);
    object->Z16 = 0;

    /* load the sprite */
    load_object_sprite_sprite_load(SPRITE_LOAD_FLAGS, SPRITE_LOAD_CATEGORY, SPRITE_LOAD_INDEX, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);

    /* start from animation 0 */
    object->CurAnim = 0;
    object->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);

    set_sprite_palette(0, header);

    /* face the object the way its alliance and direction override say */
    u32 facing = read_object_flip(object).flipped;
    set_sprite_flip_sprite_setFlip(facing, (uintptr_t)object);

    /* also resets the action, phase and phase-initialized bytes */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

Next battleObject_initSpriteOnPanel_80B97E4(void) {
    init_object_sprite_sub_80B97E4(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_runCurActionHandler ── */
void check_panel_hole(BattleObject *obj, u32 sound_param);
WaitResult_sub_80B989C wait_then_change_action_sub_80B989C(BattleObject *obj, u32 incoming_extra, bool carry,
                                                           bool overflow);
void wait_then_change_action_sub_80B98C4(BattleObject *obj);
void update_dimming_region(BattleObject *obj);
CountdownResult_battle_objectCountdownThenDestroyState countdown_then_destroy(BattleObject *object, bool carry,
                                                                              bool overflow);

/* CurAction values: byte offsets into the game's table of action handlers. */
enum {
    ACTION_CHECK_PANEL_HOLE = 0,
    ACTION_WAIT_THEN_NEXT_battle_runCurActionHandler = 4,
    ACTION_WAIT_HALF_SECOND_THEN_NEXT = 8,
    ACTION_UPDATE_DIMMING_REGION = 0xC,
    ACTION_COUNTDOWN_THEN_DESTROY = 0x10
};

/* Run the battle object's current action (panel hole check, ..., countdown then destroy). */
void run_cur_action_handler_battle_runCurActionHandler(BattleObject *object, BattleObject *object_address,
                                                       u32 sound_param, bool carry, bool overflow) {
    switch (object->CurAction) {
    case ACTION_CHECK_PANEL_HOLE:
        check_panel_hole(object, sound_param);
        break;
    case ACTION_WAIT_THEN_NEXT_battle_runCurActionHandler:
        /* the second argument only feeds a reported value that is discarded here */
        wait_then_change_action_sub_80B989C(object, 0, carry, overflow);
        break;
    case ACTION_WAIT_HALF_SECOND_THEN_NEXT:
        wait_then_change_action_sub_80B98C4(object);
        break;
    case ACTION_UPDATE_DIMMING_REGION:
        update_dimming_region(object_address);
        break;
    case ACTION_COUNTDOWN_THEN_DESTROY:
        countdown_then_destroy(object, carry, overflow);
        break;
    default:
        /* past the end of the handler table: out of domain */
        break;
    }
}

/* battle_runCurActionHandler(r5 = battle object) */
Next battle_runCurActionHandler(void) {
    u32 saved_r4 = R4;
    run_cur_action_handler_battle_runCurActionHandler(G(BattleObject, R5), G(BattleObject, R5), R2, CARRY_FLAG(),
                                                      OVERFLOW_FLAG());
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_phaseCheckPanelHole ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct {
    bool c;
    bool v;
} call_PlaySoundEffect_result_battle_phaseCheckPanelHole;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_battle_phaseCheckPanelHole call_PlaySoundEffect_battle_phaseCheckPanelHole(
    u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_battle_phaseCheckPanelHole){
        (u32)result.lhs + (u32)result.rhs < (u32)result.lhs,
        ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0};
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_battle_phaseCheckPanelHole(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

#define PANEL_HOLE_CHECK_MASK 0x10010
#define SOUND_PANEL_HOLE      0x94

enum {
    ACTION_ON_MATCHING_PANEL = 4, /* next action when the panel has both checked bits */
    ACTION_ON_OTHER_PANEL = 0x10  /* next action for any other panel */
};

/* Battle phase: play the sound and wait a few frames, then pick the object's
 * next action based on the panel it is standing on. */
void check_panel_hole(BattleObject *obj, u32 sound_param) {
    if (obj->CurPhase == 0) {
        /* first frame: set up the animation, sound and delay */
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->CurAnim = CUR_ANIM_ANIM_WAIT;
        call_PlaySoundEffect_battle_phaseCheckPanelHole(SOUND_PANEL_HOLE, sound_param);
        obj->Flags |= OBJECT_FLAG_VISIBLE;
        obj->TimerAndTimer2 = BATTLE_OBJECT_TIMER_WAIT;
        return;
    }

    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;
    if (remaining > 0) {
        return;
    }

    u32 panel_bits =
        call_object_getPanelParameters_battle_phaseCheckPanelHole(obj->PanelX, obj->PanelY) & PANEL_HOLE_CHECK_MASK;

    /* timer expired: the next action depends on whether the panel has both bits */
    obj->CurAction = panel_bits == PANEL_HOLE_CHECK_MASK ? ACTION_ON_MATCHING_PANEL : ACTION_ON_OTHER_PANEL;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* battle_phaseCheckPanelHole(r5 = battle object, r2 = passed to the sound call) */
Next battle_phaseCheckPanelHole(void) {
    check_panel_hole(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_waitFramesThenNextAction_80B989C ── */
enum {
    WAIT_PHASE_COUNTDOWN = 4,
    WAIT_FRAMES_sub_80B989C = 0x1E,
    WAIT_NEXT_ACTION_sub_80B989C = 8,
};

#define ADD_SIGN_BIT     0x80000000u
#define ADD_MAX_POSITIVE 0x7FFFFFFFu
#define ADD_ALL_BITS_SET 0xFFFFFFFFu

/* Pick operands whose addition yields the wanted carry and overflow. */
static void encode_carry_overflow_sub_80B989C(WaitResult_sub_80B989C *result, bool carry, bool overflow) {
    if (carry && overflow) {
        result->addLhs = ADD_SIGN_BIT;
        result->addRhs = ADD_SIGN_BIT;
    } else if (carry) {
        result->addLhs = ADD_ALL_BITS_SET;
        result->addRhs = 1;
    } else if (overflow) {
        result->addLhs = ADD_MAX_POSITIVE;
        result->addRhs = 1;
    } else {
        result->addLhs = 0;
        result->addRhs = 0;
    }
}

/* Battle object action step: wait 30 frames, then move on to the next action.
 * The incoming extra value, carry and overflow are kept where the original does not touch them. */
WaitResult_sub_80B989C wait_then_change_action_sub_80B989C(BattleObject *obj, u32 incoming_extra, bool carry,
                                                           bool overflow) {
    WaitResult_sub_80B989C result;

    result.extra_out = incoming_extra;

    if (obj->CurPhase == 0) {
        /* first frame: set up the wait */
        result.extra_out = WAIT_PHASE_COUNTDOWN;
        obj->CurPhase = WAIT_PHASE_COUNTDOWN;
        obj->CurAnim = 0;
        obj->TimerAndTimer2 = WAIT_FRAMES_sub_80B989C;
        result.frames_left = WAIT_FRAMES_sub_80B989C;
    } else {
        u32 timer = obj->Timer;
        u32 remaining = timer - 1;

        obj->Timer = remaining;
        result.frames_left = remaining;
        /* flags of the decrement: no borrow unless the timer was 0, never overflows */
        carry = timer >= 1;
        overflow = false;

        if ((s32)remaining <= 0) {
            obj->CurAction = WAIT_NEXT_ACTION_sub_80B989C;
            obj->CurPhaseAndPhaseInitialized = 0;
            result.frames_left = 0;
        }
    }

    encode_carry_overflow_sub_80B989C(&result, carry, overflow);
    return result;
}

Next battleObject_waitFramesThenNextAction_80B989C(void) {
    WaitResult_sub_80B989C result =
        wait_then_change_action_sub_80B989C(G(BattleObject, R5), R1, CARRY_FLAG(), OVERFLOW_FLAG());
    RETURN_TO_CALLER();
}

/* ── battleObject_waitHalfSecondThenNextAction_80B98C4 ── */
/* On the first frame, start the animation and a half-second timer. After that, count the timer
 * down and switch to the timer-wait action when it runs out. */
void wait_then_change_action_sub_80B98C4(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->CurAnim = CUR_ANIM_WAIT_TIMER;
        obj->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
        return;
    }

    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;
    if (remaining > 0) {
        return;
    }

    /* time is up: move on to the next action, starting from its first phase */
    obj->CurAction = CUR_ACTION_WAIT_TIMER;
    obj->CurPhaseAndPhaseInitialized = 0;
}

/* battleObject_waitHalfSecondThenNextAction_80B98C4(r5 = battle object) */
Next battleObject_waitHalfSecondThenNextAction_80B98C4(void) {
    wait_then_change_action_sub_80B98C4(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_updateDimmingRegion ── */
FrontDirection front_direction_of(BattleObject *obj);
DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);
ObjectFlip read_object_flip(BattleObject *obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 camera_initShakeEffect(u16 magnitude, u16 duration);

enum {
    DIMMING_ANIM = 0x10,
    DIMMING_DURATION = 0x3C,
    DIMMING_STRIKE_TIME = 0x37, /* timer value at which the attack goes off */
    DIMMING_NEXT_ACTION = 0x10,
    DIMMING_REGION_PARAMS = 0x700FF11,
    DIMMING_EFFECT_ID = 0x33,
    DIMMING_EFFECT_Z = 0x10 << 16,
    DIMMING_SOUND = 0xB + 0xFF,
    DIMMING_SHAKE_POWER = 1,
    DIMMING_SHAKE_TIME = 0x1E
};

/* Put the collision region on the panel in front of the object, along with its
 * visual effect, sound and screen shake. */
static void strike_front_panel_object_updateDimmingRegion(BattleObject *obj) {
    u32 targetX = front_direction_of(obj).facing_multiplier + obj->PanelX;
    u32 targetY = obj->PanelY;
    u32 element = obj->Element;
    u32 damage = obj->DamageAndStaminaDamageCounterDisabler;
    spawn_dimming_region(targetX, targetY, element, 0, DIMMING_REGION_PARAMS, obj, damage, 1);

    /* effect id, with the object's flip in the next byte */
    u32 effectParams = (read_object_flip(obj).flipped << 8) + DIMMING_EFFECT_ID;

    u32 effectX = front_direction_of(obj).facing_multiplier + obj->PanelX;
    u32 effectY = obj->PanelY;
    PanelPos_object_getCoordinatesForPanels coords = panel_to_screen_coords(effectX, effectY);
    spawn_effect_object_0(coords.x, coords.y, DIMMING_EFFECT_Z, effectParams);

    /* the second sound argument is the effect's screen y */
    play_sound_effect(DIMMING_SOUND, coords.y);
    camera_initShakeEffect(DIMMING_SHAKE_POWER, DIMMING_SHAKE_TIME);
}

/* Run one frame of the dimming attack: set up, count down, strike shortly after
 * the start, and move to the next action once the timer runs out. */
void update_dimming_region(BattleObject *obj) {
    BattleObject *object = obj;

    if (object->PhaseInitialized == 0) {
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        object->CurAnim = DIMMING_ANIM;
        object->Timer = DIMMING_DURATION;
        return;
    }

    s32 timer = object->Timer - 1;
    object->Timer = timer;

    if (timer == DIMMING_STRIKE_TIME) {
        strike_front_panel_object_updateDimmingRegion(object);
    } else if (timer < 0) {
        object->CurAction = DIMMING_NEXT_ACTION;
        object->CurPhaseAndPhaseInitialized = 0;
    }
}

/* object_updateDimmingRegion(r5 = battle object); r4 to r7 are kept for the caller */
Next object_updateDimmingRegion(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    update_dimming_region(G(BattleObject, R5));
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_objectCountdownThenDestroyState ── */

enum { DESPAWN_FRAMES_battle_objectCountdownThenDestroyState = 3 };

/* Object state: on the first frame, switch to animation 4 and start a 3-frame timer.
 * Afterwards count the timer down; when it runs out, turn off collision and
 * move the object to its destroy state. */
CountdownResult_battle_objectCountdownThenDestroyState countdown_then_destroy(BattleObject *object, bool carry,
                                                                              bool overflow) {
    CountdownResult_battle_objectCountdownThenDestroyState result;

    if (object->PhaseInitialized == 0) {
        /* First frame: start the animation and the despawn timer. */
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        object->CurAnim = CUR_ANIM_DESPAWN;
        result.value = DESPAWN_FRAMES_battle_objectCountdownThenDestroyState;
        object->TimerAndTimer2 = result.value;
        result.carry = carry;
        result.overflow = overflow;
        return result;
    }

    u32 timer = object->Timer;
    result.value = timer - 1;
    object->Timer = result.value;
    /* Flags of the decrement; the narrow unsigned timer can never overflow. */
    result.carry = timer >= 1;
    result.overflow = false;

    if ((s32)result.value <= 0) {
        /* Timer expired: disable collision and queue the destroy state. */
        CollisionData *collisionData = object->CollisionDataPtr;
        collisionData->Enabled = 0;
        result.value = CUR_STATE_DESTROY;
        object->CurStateActionPhaseAndPhaseInitialized = result.value;
    }
    return result;
}

Next battle_objectCountdownThenDestroyState(void) {
    CountdownResult_battle_objectCountdownThenDestroyState result =
        countdown_then_destroy(G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── object_spawnType10Linked ── */
/* Declared as in the typed spawner. */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    LINKED_OBJECT_SPAWN_INDEX_object_spawnType10Linked = 0xA /* which type 1 battle object is spawned */
};

/* Spawn the linked battle object for `parent`: it takes the given panel and
 * element, copies the parent's alliance and facing direction, and gets the
 * caller's damage value and collision data, which is then enabled.
 * Returns the new object, or 0 if none could be spawned. */
BattleObject *spawn_type10_linked(u32 panelX, u32 panelY, u32 element, u32 z, u32 params, BattleObject *parent,
                                  u32 damage, CollisionData *collisionData) {
    /* The spawn receives panelY and element in its x and y arguments. */
    SpawnedBattleObject spawned =
        spawn_type1(LINKED_OBJECT_SPAWN_INDEX_object_spawnType10Linked, panelY, element, z, params);

    if (spawned.object != NULL) {
        /* The spawner's result type holds the new object only as a u32 address,
         * so it is converted to a pointer here. */
        BattleObject *object = spawned.object;

        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->RelatedObject1Ptr = parent;
        object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->CollisionDataPtr = collisionData;
        collisionData->Enabled = 1;
    }
    return spawned.object;
}

/* object_spawnType10Linked(r0 = panel x, r1 = panel y, r2 = element, r3 = z,
 * r4 = params, r5 = parent object, r6 = damage, r7 = collision data)
 * -> r0 = new object or 0 */
Next object_spawnType10Linked(void) {
    u32 parent = R5;
    R0 = (u32)(uintptr_t)spawn_type10_linked(R0, R1, R2, R3, R4, G(BattleObject, parent), R6, G(CollisionData, R7));
    R5 = parent;
    RETURN_TO_CALLER();
}
