/*
 * battle/chips/elecman_chip.c
 * The ElecMan chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0x8_80B92B8 ── */
/* the handlers of off_80B92D0 (typed functions, called directly) */
void reload_object_sprite(BattleObject *obj);
void run_current_action_sub_80B931A(BattleObject *battle_object, u32 sound_param);
UnscalableResult release_battle_object_memory(BattleObject *obj);
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);

/* Per-frame update of the object: run the handler for its current state
 * (reload sprite, run the current action, or free the object), then advance its
 * sprite, respecting timestop. */
static void update_object_by_state_t1_0x8_80B92B8(BattleObject *object, u32 sound_param) {
    u32 state = object->CurState; /* byte offset into the table */

    switch (state) {
    case CUR_STATE_INITIALIZE:
        reload_object_sprite(object);
        break;
    case CUR_STATE_UPDATE:
        run_current_action_sub_80B931A(object, sound_param);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default: /* out of domain: not an entry of the handler table */
        break;
    }
    update_sprite_timestop_object_updateSpriteTimestop((ObjectHeader *)object, (ObjectHeader *)object, object);
}

/* t1_0x8_80B92B8(r5 = battle object, r2 = sound parameter of the action handler) */
Next t1_0x8_80B92B8(void) {
    u32 object = R5;
    update_object_by_state_t1_0x8_80B92B8(G(BattleObject, R5), R2);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_reloadObjectSprite ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);

/* Which sprite a reload loads, and how */
enum { RELOADED_SPRITE_LOAD_FLAGS = 0x80, RELOADED_SPRITE_CATEGORY = 8, RELOADED_SPRITE_INDEX = 2 };

/* Reload a battle object's sprite: snap it back to its panel on the ground, load the sprite again,
 * restart animation 0 with palette 0 and the object's facing, then put the object into its update
 * state. */
void reload_object_sprite(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;
    u32 flip;

    set_coordinates_from_panels(obj);
    obj->ZCoord = 0;

    load_object_sprite_sprite_load(RELOADED_SPRITE_LOAD_FLAGS, RELOADED_SPRITE_CATEGORY, RELOADED_SPRITE_INDEX, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_shadow_flags(header);

    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(0, header);

    flip = read_object_flip(obj).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj);

    /* One word write covers the state, action, phase and phase-initialized bytes */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

Next battle_reloadObjectSprite(void) {
    u32 object = R5;
    reload_object_sprite(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_runCurrentActionHandler_80B931A ── */
void start_anim_then_wait(BattleObject *obj, u32 sound_param);
WaitResult_sub_80B9376 update_timed_wait(BattleObject *obj, u32 incoming_phase);
void run_cust_swallow(BattleObject *obj);
PanelAttackResult_battleObject_runPanelRegionAttackTick_80B93C6 update_panel_region_attack(BattleObject *object,
                                                                                           u32 sound_arg);
void update_destroy_countdown(BattleObject *obj);

/* Byte offsets of the handlers in the action table, as stored in CurAction. */
enum {
    ACTION_START_ANIM_THEN_WAIT = 0,
    ACTION_TIMED_WAIT = 4,
    ACTION_CUST_SWALLOW = 8,
    ACTION_PANEL_REGION_ATTACK = 12,
    ACTION_DESTROY_COUNTDOWN = 16
};

/* Run the handler for the battle object's current action. */
void run_current_action_sub_80B931A(BattleObject *battle_object, u32 sound_param) {
    u32 action_offset = battle_object->CurAction;
    u32 handler_address =
        off_80B932C[action_offset / sizeof(*off_80B932C)]; /* Action handler table, bn6f has no member for it */

    switch (action_offset) {
    case ACTION_START_ANIM_THEN_WAIT:
        start_anim_then_wait(battle_object, sound_param);
        break;
    case ACTION_TIMED_WAIT:
        /* the timed wait receives its own table entry as the incoming phase */
        update_timed_wait(battle_object, handler_address);
        break;
    case ACTION_CUST_SWALLOW:
        run_cust_swallow(battle_object);
        break;
    case ACTION_PANEL_REGION_ATTACK:
        update_panel_region_attack(battle_object, sound_param);
        break;
    case ACTION_DESTROY_COUNTDOWN:
        update_destroy_countdown(battle_object);
        break;
    default: /* past the end of the table: not a valid action */
        break;
    }
}

/* battleObject_runCurrentActionHandler_80B931A(r5 = battle object, r2 = sound parameter for the handlers) */
Next battleObject_runCurrentActionHandler_80B931A(void) {
    run_current_action_sub_80B931A(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── sub_80B9340 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* Sound ID played when the wait animation starts. The ID has no name in the database,
 * so the constant is named after its use here. */
#define SOUND_WAIT_ANIM_START 0x94
/* Frames the object waits after its animation starts. BATTLE_OBJECT_TIMER_WAIT is the
 * shared wait step of several object types; this timer belongs to this animation only,
 * so it gets its own name. */
#define ANIM_START_WAIT_FRAMES 3

/* First frame: start the wait animation with its sound and timer.
 * Afterwards: count the timer down, then move on to the next action. */
void start_anim_then_wait(BattleObject *obj, u32 sound_param) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->CurAnim = CUR_ANIM_ANIM_WAIT;
        play_sound_effect(SOUND_WAIT_ANIM_START, sound_param);
        obj->Flags |= OBJECT_FLAG_VISIBLE;
        obj->TimerAndTimer2 = ANIM_START_WAIT_FRAMES;
    } else if (obj->Timer-- <= 1) {
        obj->CurAction = CUR_ACTION_WAIT_ANIM;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

/* Adapter for sub_80B9340: the battle object and the sound parameter come in registers. */
Next sub_80B9340(void) {
    start_anim_then_wait(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── sub_80B9376 ── */
enum {
    WAIT_PHASE_RUNNING = 4, /* CurPhase value once the wait has been set up */
    WAIT_FRAMES_sub_80B9376 = 0x1E,
    WAIT_NEXT_ACTION = 8 /* CurAction to switch to when the wait ends */
};

/* Battle object action: show animation 0 and wait 30 frames, then move on to
 * action 8. The phase is only changed on the setup frame. */
WaitResult_sub_80B9376 update_timed_wait(BattleObject *obj, u32 incoming_phase) {
    WaitResult_sub_80B9376 result;

    result.phase = incoming_phase;

    if (obj->CurPhase == 0) {
        /* first frame: set up the animation and the timer */
        obj->CurPhase = WAIT_PHASE_RUNNING;
        obj->CurAnim = 0;
        obj->TimerAndTimer2 = WAIT_FRAMES_sub_80B9376;
        result.frames_left = WAIT_FRAMES_sub_80B9376;
        result.phase = WAIT_PHASE_RUNNING;
        return result;
    }

    result.frames_left = obj->Timer - 1;
    obj->Timer = result.frames_left;

    if ((s32)result.frames_left <= 0) {
        /* time is up: start the next action from its first phase */
        obj->CurAction = WAIT_NEXT_ACTION;
        obj->CurPhaseAndPhaseInitialized = 0;
        result.frames_left = 0;
    }
    return result;
}

Next sub_80B9376(void) {
    WaitResult_sub_80B9376 result = update_timed_wait(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_runCustSwallow ── */
enum {
    SWALLOW_PHASE_COUNTDOWN = 4,
    SWALLOW_ANIM = 0x12,
    SWALLOW_FRAMES = 0xD,
    SWALLOW_NEXT_ACTION = 0xC,
};

/* Start the swallow animation on the first frame, then count it down and
 * move the object on to its next action when the timer runs out. */
void run_cust_swallow(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = SWALLOW_PHASE_COUNTDOWN;
        obj->CurAnim = SWALLOW_ANIM;
        obj->Timer = SWALLOW_FRAMES;
        return;
    }

    /* signed, so a timer already at 0 also counts as expired */
    s32 timeLeft = obj->Timer - 1;
    obj->Timer = timeLeft;

    if (timeLeft <= 0) {
        obj->CurAction = SWALLOW_NEXT_ACTION;
        /* reset phase and phase-initialized together for the new action */
        obj->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battleObject_runCustSwallow(r5 = battle object) */
Next battleObject_runCustSwallow(void) {
    run_cust_swallow(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_runPanelRegionAttackTick_80B93C6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80B93C6(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

void apply_element_to_panel_region(u32 effectVariant, BattleObject *obj);

enum {
    ATTACK_ANIM_sub_80B93C6 = 0x13,
    ATTACK_SOUND = 0xC6,
    ATTACK_DURATION_sub_80B93C6 = 0x78, /* frames */
    ATTACK_SECOND_STEP = 0x3C,          /* frames left when the panel region is changed again */
    ATTACK_NEXT_ACTION = 0x10
};

/* Panel-region attack state: set up on the first frame, then run down the timer.
 * No caller reads the returned value, so it is always zeroed. */
PanelAttackResult_battleObject_runPanelRegionAttackTick_80B93C6 update_panel_region_attack(BattleObject *object,
                                                                                           u32 sound_arg) {
    const PanelAttackResult_battleObject_runPanelRegionAttackTick_80B93C6 unread = {0};

    if (object->CurPhase == 0) {
        /* First frame: start the animation and sound, apply step 0 to the panels. */
        object->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        object->CurAnim = ATTACK_ANIM_sub_80B93C6;
        call_PlaySoundEffect_sub_80B93C6(ATTACK_SOUND, sound_arg);
        apply_element_to_panel_region(0, object);
        object->Timer = ATTACK_DURATION_sub_80B93C6;
        return unread;
    }

    s32 timer = object->Timer - 1;
    object->Timer = timer;

    if (timer == ATTACK_SECOND_STEP) {
        apply_element_to_panel_region(1, object);
    } else if (timer <= 0) {
        /* Time is up: move on to the next action and reset its phase. */
        object->CurAction = ATTACK_NEXT_ACTION;
        object->CurPhaseAndPhaseInitialized = 0;
    }
    return unread;
}

Next battleObject_runPanelRegionAttackTick_80B93C6(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    update_panel_region_attack(G(BattleObject, R5), R2);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickDestroyCountdown_80B9408 ── */
/* Fade-out before destruction: the first call starts the animation and a short timer; later calls
 * count it down and, once it runs out, disable collision and switch the object to its destroy state. */
void update_destroy_countdown(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->CurAnim = CUR_ANIM_DESPAWN;
        obj->TimerAndTimer2 = BATTLE_OBJECT_TIMER_WAIT;
        return;
    }

    /* The timer is decremented on every call, including the one that finds it already at zero. */
    if (obj->Timer-- != 0) {
        return;
    }

    /* Time is up: stop colliding and destroy the object. */
    obj->CollisionDataPtr->Enabled = 0;
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battleObject_tickDestroyCountdown_80B9408(r5 = battle object) */
Next battleObject_tickDestroyCountdown_80B9408(void) {
    update_destroy_countdown(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_spawnKind8Attached ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    ATTACHED_OBJECT_INDEX = 8, /* type 1 object index of the object spawned here */
};

/* Spawn a type 1 battle object of kind 8 attached to `parent`: it takes the given panel and
 * element, the parent's alliance and facing, and the supplied damage and collision data.
 * The spawner receives panel_y, element and z as its x, y and z, just as they arrive.
 * Returns the new object, or 0 if none could be spawned. */
BattleObject *spawn_kind8_attached(u32 panel_x, u32 panel_y, u32 element, u32 z, u32 params, BattleObject *parent,
                                   u32 damage, CollisionData *collision) {
    SpawnedBattleObject spawned = spawn_type1(ATTACHED_OBJECT_INDEX, panel_y, element, z, params);

    if (spawned.object != NULL) {
        /* Not level 1: spawn_type1 returns the new object only as a u32, so this cast stays
         * until its result field is typed as BattleObject *. */
        BattleObject *object = spawned.object;

        object->PanelX = panel_x;
        object->PanelY = panel_y;
        object->Element = element;
        object->RelatedObject1Ptr = parent;
        object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->CollisionDataPtr = collision;
        collision->Enabled = 1;
    }
    return spawned.object;
}

/* object_spawnKind8Attached(r0 = panel X, r1 = panel Y, r2 = element, r3 = z, r4 = params,
 * r5 = parent, r6 = damage, r7 = collision data) -> r0 = new object or 0 */
Next object_spawnKind8Attached(void) {
    u32 parent = R5;
    R0 = (u32)(uintptr_t)spawn_kind8_attached(R0, R1, R2, R3, R4, G(BattleObject, parent), R6, G(CollisionData, R7));
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battle_applyElementToPanelRegion ── */
PanelRegion get_panel_region_with_checked_index(u32 x, u32 y, u32 required_flags, u32 forbidden_flags, u32 shape,
                                                u32 alliance, u8 *out_list, u32 *checked_index);
u32 spawn_panel_hit_child(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams, u32 damageWord,
                          const BattleObject *parent);

enum {
    REGION_SHAPE_AROUND_OBJECT = 0x26,
    REGION_MAX_PANELS = 0x20,
    REGION_ALLIANCES = 2,
    REGION_PANEL_X_MASK = 7, /* a listed panel is X in the low 3 bits, Y in the high nibble */
    REGION_PANEL_Y_SHIFT = 4
};

/* Apply the object's element to every panel of the region around it.
 * effectVariant selects the panels that count and, plus 1, is the parameter of the hit objects. */
void apply_element_to_panel_region(u32 effectVariant, BattleObject *obj) {
    u8 panels[REGION_MAX_PANELS];
    /* each child gets as its height what the call before it left behind, as in the original */
    u32 height = 0;
    u32 required = region_panel_flags[effectVariant * REGION_ALLIANCES + obj->Alliance];
    u32 count = get_panel_region_with_checked_index(obj->PanelX, obj->PanelY, required, 0, REGION_SHAPE_AROUND_OBJECT,
                                                    obj->Alliance, panels, &height)
                    .count;

    for (s32 i = count - 1; i >= 0; i--) {
        u32 panel_x = panels[i] & REGION_PANEL_X_MASK;
        u32 panel_y = panels[i] >> REGION_PANEL_Y_SHIFT;

        height = spawn_panel_hit_child(panel_x, panel_y, obj->Element, height, effectVariant + 1,
                                       obj->DamageAndStaminaDamageCounterDisabler, obj);
    }
}

/* battle_applyElementToPanelRegion(r0 = effect variant, r5 = battle object) */
Next battle_applyElementToPanelRegion(void) {
    apply_element_to_panel_region(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}
