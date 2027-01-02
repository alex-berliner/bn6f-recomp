/*
 * battle/chips/tenguman_chip.c
 * The TenguMan chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t1_0xc_80B9C14 ── */
/* the handlers of off_80B9C2C (typed functions, called directly) */
void init_battle_object_battleObject_initSpriteAndCollision_80B9C38(BattleObject *object);
void update_object_action(BattleObject *object);
void clear_extra_and_free_object(BattleObject *object);
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow);

/* Per-frame update of battle object type 1, index 0xC: run the handler for the
 * current state, then update the sprite (respecting timestop). */
static void update_t1_0xc(BattleObject *object, u32 palette_record, u32 last_value, bool carry, bool overflow) {
    /* CurState is a byte offset into the table: init, update, free */
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_battle_object_battleObject_initSpriteAndCollision_80B9C38(object);
        break;
    case CUR_STATE_UPDATE:
        update_object_action(object);
        break;
    case CUR_STATE_DESTROY:
        clear_extra_and_free_object(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf754b500) */
        break;
    }

    advance_sprite_timestop((ObjectHeader *)object, (ObjectHeader *)object, object, palette_record, last_value, carry,
                            overflow);
}

/* t1_0xc_80B9C14(r5 = battle object) */
Next t1_0xc_80B9C14(void) {
    u32 saved_r5 = R5, saved_r4 = R4;
    update_t1_0xc(G(BattleObject, R5), R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    R5 = saved_r5; /* a handler may work on another object; the caller goes on with its own */
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteAndCollision_80B9C38 ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
CollisionAlloc create_collision_data(BattleObject *object);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);

enum {
    /* sprite loaded for this object */
    OBJECT_SPRITE_LOAD_FLAGS_battleObject_initSpriteAndCollision_80B9C38 = 0x80,
    OBJECT_SPRITE_CATEGORY_battleObject_initSpriteAndCollision_80B9C38 = 8,
    OBJECT_SPRITE_INDEX_battleObject_initSpriteAndCollision_80B9C38 = 8,

    /* collision setup of this object */
    SELF_COLLISION_TYPE_battleObject_initSpriteAndCollision_80B9C38 = 4,
    TARGET_COLLISION_TYPE_battleObject_initSpriteAndCollision_80B9C38 = 5,
    COLLISION_HIT_MODIFIER = 3,
    COLLISION_HIT_EFFECT = 6
};

/* Initialise a battle object: place it on its panel, set up its sprite and give it collision data. If
 * no collision data slot is available, the object is marked for destruction. */
void init_battle_object_battleObject_initSpriteAndCollision_80B9C38(BattleObject *object) {
    set_coordinates_from_panels(object);
    object->Z16 = 0;

    /* load the sprite and start its first animation with palette 0 */
    load_object_sprite_sprite_load(OBJECT_SPRITE_LOAD_FLAGS_battleObject_initSpriteAndCollision_80B9C38,
                                   OBJECT_SPRITE_CATEGORY_battleObject_initSpriteAndCollision_80B9C38,
                                   OBJECT_SPRITE_INDEX_battleObject_initSpriteAndCollision_80B9C38,
                                   (ObjectHeader *)object);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    set_sprite_shadow_flags((ObjectHeader *)object);
    object->CurAnim = 0;
    object->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, 0);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    set_sprite_palette(0, (ObjectHeader *)object);
    set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);

    CollisionData *collision = create_collision_data(object).data;
    if (collision == NULL) {
        object->CurState = CUR_STATE_DESTROY;
        return;
    }

    u32 frozen_self_flags = TARGET_COLLISION_TYPE_battleObject_initSpriteAndCollision_80B9C38;
    setup_collision_data_reporting_frozen_flags(
        collision, object, object, SELF_COLLISION_TYPE_battleObject_initSpriteAndCollision_80B9C38,
        TARGET_COLLISION_TYPE_battleObject_initSpriteAndCollision_80B9C38, COLLISION_HIT_MODIFIER, &frozen_self_flags);
    set_collision_hit_effect(object, COLLISION_HIT_EFFECT);
    clear_collision_region_object_clearCollisionRegion(object);
    present_collision_data(object);

    /* also resets the action, phase and phase-initialized bytes */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

Next battleObject_initSpriteAndCollision_80B9C38(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    u32 saved_lr = LR;
    init_battle_object_battleObject_initSpriteAndCollision_80B9C38(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = object;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battleObject_runCurActionAndCollision_80B9C9C ── */
u32 play_anim_then_advance(BattleObject *obj, u32 unchanged_value, u32 sound_param);
u32 wait_30_then_set_action8(BattleObject *obj, u32 passthrough);
u32 obj_lift_off_phase(BattleObject *obj, u32 result_flag);
void update_dash_forward_phase(BattleObject *obj, u32 *leftover);
u32 update_slide(BattleObject *obj);
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);

/* CurAction values (byte offsets into the handler table) */
enum { DASHER_PLAY_ANIM = 0, DASHER_WAIT = 4, DASHER_LIFT_OFF = 8, DASHER_DASH = 0xC, DASHER_FLY_FORWARD = 0x10 };

/* Runs the handler of the current action and returns what it leaves as collision flags: its own table word
 * where it gives none. */
static u32 run_dasher_action(BattleObject *object) {
    u8 action = object->CurAction;
    u32 collision_flags = off_80B9CC8[action / sizeof(*off_80B9CC8)];

    switch (action) {
    case DASHER_PLAY_ANIM:
        return play_anim_then_advance(object, collision_flags, 0);
    case DASHER_WAIT:
        return wait_30_then_set_action8(object, collision_flags);
    case DASHER_LIFT_OFF:
        return obj_lift_off_phase(object, collision_flags);
    case DASHER_DASH:
        update_dash_forward_phase(object, &collision_flags);
        return collision_flags;
    case DASHER_FLY_FORWARD:
        return update_slide(object);
    default: /* past the handler table */
        return collision_flags;
    }
}

/* Per-frame update: take the object's collision off the panels, run its current action and put the
 * collision back. A hit takes its collision region away. */
void update_object_action(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);
    if (object->CollisionDataPtr->FlagsFromCollision != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
    }
    run_dasher_action(object);
    present_collision_data(object);
}

/* battleObject_runCurActionAndCollision_80B9C9C(r5 = battle object) */
Next battleObject_runCurActionAndCollision_80B9C9C(void) {
    update_object_action(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectActPlayAnimAdvance ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    ANIM_START_SOUND = 0x94, /* sound effect started with the animation */
    ANIM_WAIT_FRAMES = 3,    /* frames to wait before the next action */
    WAIT_ANIM_FLAG = 2       /* object flag bit set when the wait starts */
};

/* Object action step: start animation 3 with its sound, wait a few frames,
 * then advance to action 4. Returns the flag bit on the setup frame, else
 * unchanged_value as it was passed in. */
u32 play_anim_then_advance(BattleObject *obj, u32 unchanged_value, u32 sound_param) {
    if (obj->CurPhase == 0) {
        /* First frame: set up the animation and the wait timer */
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->CurAnim = CUR_ANIM_ANIM_WAIT;

        play_sound_effect(ANIM_START_SOUND, sound_param);

        obj->Flags |= OBJECT_FLAG_VISIBLE;
        obj->TimerAndTimer2 = ANIM_WAIT_FRAMES;
        return WAIT_ANIM_FLAG;
    }

    /* Count down; once the timer runs out, move on to the next action */
    s32 frames_left = obj->Timer - 1;
    obj->Timer = frames_left;

    if (frames_left <= 0) {
        obj->CurAction = CUR_ACTION_WAIT_ANIM;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
    return unchanged_value;
}

/* battle_objectActPlayAnimAdvance(object = battle object, sound_param = passed to the sound call) */
Next battle_objectActPlayAnimAdvance(void) {
    R1 = play_anim_then_advance(G(BattleObject, R5), R1, R2);
    RETURN_TO_CALLER();
}

/* ── battle_objPhase4Wait30ThenSetAction8 ── */
enum {
    WAIT30_PHASE_COUNTDOWN = 4,
    WAIT30_FRAMES = 30,
    WAIT30_NEXT_ACTION = 8,
};

/* First call: start a 30-frame wait. Later calls count it down and, once it
 * runs out, switch the object to action 8 and reset its phase.
 * Returns the new phase number on the first call, else the passed-in value
 * unchanged. */
u32 wait_30_then_set_action8(BattleObject *obj, u32 passthrough) {
    u32 timer;

    if (obj->CurPhase == 0) {
        obj->CurPhase = WAIT30_PHASE_COUNTDOWN;
        obj->TimerAndTimer2 = WAIT30_FRAMES;
        return WAIT30_PHASE_COUNTDOWN;
    }

    timer = obj->Timer;
    obj->Timer = timer - 1;

    /* A timer of 0 or 1 ends the wait on this frame. */
    if (timer <= 1) {
        obj->CurAction = WAIT30_NEXT_ACTION;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
    return passthrough;
}

/* battle_objPhase4Wait30ThenSetAction8(r5 = battle object, r1) -> r1 */
Next battle_objPhase4Wait30ThenSetAction8(void) {
    R1 = wait_30_then_set_action8(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_objLiftOffPhase ── */
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);

enum {
    LIFT_OFF_PHASE_STARTED = 4,
    LIFT_OFF_ANIM = 4,
    LIFT_OFF_DURATION = 0x17,
    LIFT_OFF_SHADOW_OFF_TIME = 0x14, /* timer value at which the shadow is removed */
    LIFT_OFF_Z = 0xFF,
    LIFT_OFF_NEXT_ACTION = 0xC
};

/* Battle object lift-off: start the animation, drop the shadow partway through
 * while moving the object to its lifted Z, then advance to the next action.
 * Returns sprite_noShadow's result flag on the frame that removes the shadow,
 * else result_flag unchanged. */
u32 obj_lift_off_phase(BattleObject *obj, u32 result_flag) {
    s32 timer;

    if (obj->CurPhase == 0) {
        /* first frame: set up the phase */
        obj->CurPhase = LIFT_OFF_PHASE_STARTED;
        obj->CurAnim = LIFT_OFF_ANIM;
        obj->Timer = LIFT_OFF_DURATION;
        return result_flag;
    }

    timer = obj->Timer - 1;
    obj->Timer = timer;

    if (timer == LIFT_OFF_SHADOW_OFF_TIME) {
        obj->Z16 = LIFT_OFF_Z;
        return set_sprite_no_shadow((ObjectHeader *)obj).resultFlag;
    }

    if (timer <= 0) {
        /* finished: move on to the next action and reset the phase */
        obj->CurAction = LIFT_OFF_NEXT_ACTION;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
    return result_flag;
}

/* battle_objLiftOffPhase(r5 = battle object, r1) -> r1 */
Next battle_objLiftOffPhase(void) {
    R1 = obj_lift_off_phase(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_updateDashForwardPhase ── */
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
FrontDirection front_direction_of(BattleObject *obj);
u32 set_panels_from_object(BattleObject *obj);
HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum {
    DASH_SOUND_ID = 0x13C, /* sound played when the dash reaches DASH_SOUND_FRAME */
    DASH_TOTAL_FRAMES = 0x28,
    DASH_SOUND_FRAME = 0x1E,    /* frames left when the sound plays */
    DASH_START_SPEED = 0x50000, /* X velocity, along the facing direction */
    DASH_ACCELERATION = 0xA000, /* added to X velocity each frame */
    DASH_HIGHLIGHT_TYPE = 0x23, /* panel shape list of the blinking highlight */
    DASH_COLLISION = 4,         /* collision region while dashing */
    DASH_NEXT_ACTION = 0x10,    /* action started when the dash time runs out */
    HIGHLIGHT_BLINK_BIT = 4     /* frame counter bit: highlight 4 frames on, 4 off */
};

/* First frame: place the object at its side's starting panel and launch it forward.
 * The value left behind for the caller is zero here. */
static void start_dash(BattleObject *obj, u32 *leftover) {
    obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
    set_collision_region_object_setCollisionRegion(obj, DASH_COLLISION);
    obj->CurAnim = CUR_ANIM_DASH;
    obj->Z16 = BATTLE_OBJ_Z16_DASH_FORWARD;
    set_sprite_shadow_flags((ObjectHeader *)obj);

    const Rec_dword_80B9E34 *startPanel = &dword_80B9E34[obj->Alliance];
    u8 panelX = startPanel->unk_00;
    u8 panelY = startPanel->unk_01;
    obj->PanelX = panelX;
    obj->PanelY = panelY;
    set_coordinates_from_panels(obj);
    update_collision_panels_object_updateCollisionPanels(obj);

    obj->XVelocity = front_direction_of(obj).facing_multiplier * DASH_START_SPEED;
    obj->YVelocity = 0;
    obj->Timer = DASH_TOTAL_FRAMES;
    obj->Timer2 = 0;
    *leftover = 0;
}

/* Later frames: move and accelerate, highlight panels, and end the action when time runs out.
 * The value left behind for the caller is the previous X velocity, unless the collision region
 * or the panel highlight was updated afterwards. */
static void continue_dash(BattleObject *obj, u32 *leftover) {
    obj->XCoord += obj->XVelocity;
    obj->YCoord += obj->YVelocity;

    u8 previousPanelX = obj->PanelX;
    set_panels_from_object(obj);
    u32 soundParam = update_collision_panels_object_updateCollisionPanels(obj).old_x;

    u32 direction = front_direction_of(obj).facing_multiplier;
    u32 velocityX = obj->XVelocity;
    obj->XVelocity = direction * DASH_ACCELERATION + velocityX;

    u32 callerValue = velocityX;
    if (obj->PanelX != previousPanelX) {
        callerValue = set_collision_region_object_setCollisionRegion(obj, DASH_COLLISION);
    }

    /* The panel highlight blinks. */
    if ((++obj->Timer2 & HIGHLIGHT_BLINK_BIT) == 0) {
        const Rec_dword_80B9E3C *region = &dword_80B9E3C[obj->Alliance];
        u8 regionX = region->unk_00;
        u8 regionY = region->unk_01;
        HighlightRegionLeftovers highlight =
            highlight_panel_region(regionX, regionY, DASH_HIGHLIGHT_TYPE, obj->AllianceAndDirectionFlip);
        soundParam = highlight.row_or_lookup_address;
        callerValue = highlight.highlighted;
    }

    s32 timeLeft = obj->Timer - 1;
    obj->Timer = timeLeft;

    if (timeLeft == DASH_SOUND_FRAME) {
        play_sound_effect(DASH_SOUND_ID, soundParam);
    } else if (timeLeft <= 0) {
        obj->CurAction = DASH_NEXT_ACTION;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
    *leftover = callerValue;
}

/* Forward phase of a dash attack, run once per frame for the battle object obj. */
void update_dash_forward_phase(BattleObject *obj, u32 *leftover) {
    if (obj->CurPhase == 0) {
        start_dash(obj, leftover);
    } else {
        continue_dash(obj, leftover);
    }
}

/* battle_updateDashForwardPhase(r5 = battle object) */
Next battle_updateDashForwardPhase(void) {
    update_dash_forward_phase(G(BattleObject, R5), &R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_flyForwardTick_80B9E40 ── */
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
FrontDirection front_direction_of(BattleObject *obj);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

enum {
    SLIDE_PHASE_MOVE = 4,
    SLIDE_ANIM = 0x14,
    SLIDE_Z16 = 0x10,
    SLIDE_PANEL_SPEED_X = 0xC0000,
    SLIDE_SPEED_Y = 0x73333,
    SLIDE_DISTANCE_X = 0x280000 * 5,
    SLIDE_SOUND = 0x13C,
    SLIDE_COLLISION_REGION = 4,
    SLIDE_HIGHLIGHT = 0x25,
    HIGHLIGHT_OFF_FRAME_BIT = 4
};

/* First frame: place the object on its side's starting panel, give it its
 * velocity and lifetime, and play the sound. Returns the remainder of the
 * lifetime division. */
static u32 start_slide_sub_80B9E40(BattleObject *obj) {
    obj->CurPhase = SLIDE_PHASE_MOVE;
    obj->CurAnim = SLIDE_ANIM;
    obj->Z16 = SLIDE_Z16;
    set_sprite_shadow_flags((ObjectHeader *)obj);

    const Rec_dword_80B9EF4 *start_panel = &dword_80B9EF4[obj->Alliance];
    u32 panel_x = start_panel->unk_00;
    u32 panel_y = start_panel->unk_01;
    obj->PanelX = panel_x;
    obj->PanelY = panel_y;
    set_coordinates_from_panels(obj);
    CollisionPanelsResult collision = update_collision_panels_object_updateCollisionPanels(obj);

    obj->XVelocity = front_direction_of(obj).facing_multiplier * SLIDE_PANEL_SPEED_X;
    obj->YVelocity = SLIDE_SPEED_Y;
    BiosDivision lifetime = bios_divide(SLIDE_DISTANCE_X, SLIDE_PANEL_SPEED_X);
    obj->Timer = lifetime.quotient;

    /* The sound parameter is the panel column the object came from. */
    play_sound_effect(SLIDE_SOUND, collision.old_x);
    obj->Timer2 = 0;
    return lifetime.remainder;
}

/* Later frames: move, update the collision, flash the panel and count down
 * until the object is destroyed. Returns the value of the last panel step:
 * the row change, the collision data address, 1 after highlighting, or 0 once
 * the object is destroyed. */
static u32 move_slide(BattleObject *obj) {
    obj->XCoord += obj->XVelocity;
    obj->YCoord += obj->YVelocity;

    u32 old_panel_x = obj->PanelX;
    update_object_panels(obj);
    u32 panel_value = update_collision_panels_object_updateCollisionPanels(obj).delta_y;
    if (obj->PanelX != old_panel_x) {
        panel_value = set_collision_region_object_setCollisionRegion(obj, SLIDE_COLLISION_REGION);
    }

    /* Highlight the panel for 4 frames out of every 8. */
    u32 frames = obj->Timer2 + 1;
    obj->Timer2 = frames;
    if (!(frames & HIGHLIGHT_OFF_FRAME_BIT)) {
        const Rec_off_80B9EFC *region = &off_80B9EFC[obj->Alliance];
        u32 region_x = region->unk_00;
        u32 region_y = region->unk_01;
        highlight_panel_region(region_x, region_y, SLIDE_HIGHLIGHT, obj->AllianceAndDirectionFlip);
        /* the highlight mark left by the last panel of the shape */
        panel_value = 1;
    }

    s32 time_left = obj->Timer - 1;
    obj->Timer = time_left;
    if (time_left <= 0) {
        clear_collision_region_object_clearCollisionRegion(obj);
        obj->CurState = CUR_STATE_DESTROY;
        panel_value = 0;
    }
    return panel_value;
}

u32 update_slide(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        return start_slide_sub_80B9E40(obj);
    }
    return move_slide(obj);
}

/* battleObject_flyForwardTick_80B9E40(r5 = battle object) */
Next battleObject_flyForwardTick_80B9E40(void) {
    R1 = update_slide(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_clearExtraAndFree ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_object_clearExtraAndFree(BattleObject *obj) {
    release_battle_object_memory(obj);
}

/* Clear the first byte of the object's extra variables, then free the object.
 * The registers and flags left behind are those of object_freeMemory. */
void clear_extra_and_free_object(BattleObject *object) {
    u8 *extra_vars = object->ExtraBytes60;

    *extra_vars = 0;
    call_object_freeMemory_object_clearExtraAndFree(object);
}

/* object_clearExtraAndFree(r5 = battle object) */
Next object_clearExtraAndFree(void) {
    clear_extra_and_free_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_80B9F0E ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SPAWN_OBJECT_INDEX = 0xC /* type 1 battle object spawned on the panel */
};

/* Spawn battle object 0xC on a panel with the given element, owned by `parent`.
 * The spawner receives panelY, element, z and params in its x, y, z and params slots.
 * The new object keeps the damage word and the ExtraVars pointer; the byte at ExtraVars
 * is set to 1 once the object is set up. Returns the object, or NULL if the spawn failed. */
BattleObject *spawn_panel_object_sub_80B9F0E(u32 panelX, u32 panelY, u32 element, u32 z, u32 params,
                                             BattleObject *parent, u32 damage, u8 *extraVars) {
    BattleObject *object = spawn_type1(SPAWN_OBJECT_INDEX, panelY, element, z, params).object;

    if (object != NULL) {
        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->RelatedObject1Ptr = parent;
        /* the new object takes its parent's side and facing */
        object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->ExtraWord60 = (uintptr_t)extraVars;
        *extraVars = 1;
    }
    return object;
}

/* sub_80B9F0E(r0 = panelX, r1 = panelY, r2 = element, r3 = z, r4 = params,
 *             r5 = parent, r6 = damage, r7 = ExtraVars) -> r0 = object, or 0 if none */
Next sub_80B9F0E(void) {
    u32 parent = R5;
    BattleObject *object = spawn_panel_object_sub_80B9F0E(R0, R1, R2, R3, R4, G(BattleObject, parent), R6, G(u8, R7));
    R0 = (u32)(uintptr_t)object;
    R5 = parent;
    RETURN_TO_CALLER();
}
