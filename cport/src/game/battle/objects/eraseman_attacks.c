/*
 * battle/objects/eraseman_attacks.c
 * Attack objects of EraseMan, used by the enemy and by the chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x65_80D0F8C ── */
SpawnResult_sub_80D0FB0 init_object_sub_80D0FB0(BattleObject *self);
void think_battle_object(BattleObject *object, u32 effectArg);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
void step_paused_sprite(BattleObject *obj);

/* Per-frame update of battle object type 3, index 0x65: run the handler for its
 * current state (init, think or destroy), then update its sprite. */
static void update_t3_0x65(BattleObject *object, u32 effect_arg, bool carry, bool overflow) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_object_sub_80D0FB0(object);
        break;
    case CUR_STATE_UPDATE:
        think_battle_object(object, effect_arg);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default:
        /* no handler for other states */
        break;
    }

    step_paused_sprite(object);
}

/* t3_0x65_80D0F8C(r5 = battle object) */
Next t3_0x65_80D0F8C(void) {
    u32 object = R5, saved_r4 = R4;
    update_t3_0x65(G(BattleObject, object), R2, CARRY_FLAG(), OVERFLOW_FLAG());
    R5 = object;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_initPanelSpriteAndCollision_80D0FB0 ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
reserve_panel_result reserve_panel(u32 panel_x, u32 panel_y, ObjectHeader *object);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
CollisionWalkCompare store_hit_and_cover_panels(BattleObject *battle_object, u32 *row_out, u32 *bitmap_out,
                                                u32 *filter_out);

enum {
    START_HEIGHT_battleObject_initPanelSpriteAndCollision_80D0FB0 = 0xFF0000,
    SPRITE_LOAD_FLAGS_battleObject_initPanelSpriteAndCollision_80D0FB0 = 0x80,
    OBJECT_SPRITE_CATEGORY_battleObject_initPanelSpriteAndCollision_80D0FB0 = 0x10,
    OBJECT_SPRITE_INDEX_battleObject_initPanelSpriteAndCollision_80D0FB0 = 0x4B,
    FIRST_ANIMATION = 0,
    DEFAULT_PALETTE = 0,
    SELF_COLLISION_TYPE_battleObject_initPanelSpriteAndCollision_80D0FB0 = 0xC,
    TARGET_COLLISION_TYPE_battleObject_initPanelSpriteAndCollision_80D0FB0 = 0xD,
    COLLISION_HIT_MODIFIER_battleObject_initPanelSpriteAndCollision_80D0FB0 = 3,
    OBJECT_HIT_EFFECT_battleObject_initPanelSpriteAndCollision_80D0FB0 = 6,
};

/* First-frame setup of a battle object: place it on its panel, load its sprite,
 * create its collision data and give it HP according to Param1.
 * If no collision data is available, the object is freed instead.
 * offset_or_filter receives the side filter of the panel walk, or the offset/mask of the memory release. */
PanelObjectInit init_panel_object_battleObject_initPanelSpriteAndCollision_80D0FB0(BattleObject *self,
                                                                                   u32 *offset_or_filter) {
    PanelObjectInit result;

    set_coordinates_from_panels(self);
    self->ZCoord = START_HEIGHT_battleObject_initPanelSpriteAndCollision_80D0FB0;
    reserve_panel(self->PanelX, self->PanelY, (ObjectHeader *)self);

    load_object_sprite_sprite_load(SPRITE_LOAD_FLAGS_battleObject_initPanelSpriteAndCollision_80D0FB0,
                                   OBJECT_SPRITE_CATEGORY_battleObject_initPanelSpriteAndCollision_80D0FB0,
                                   OBJECT_SPRITE_INDEX_battleObject_initPanelSpriteAndCollision_80D0FB0,
                                   (ObjectHeader *)self);
    set_sprite_no_shadow((ObjectHeader *)self);
    self->Flags |= OBJECT_FLAG_VISIBLE;
    self->CurAnim = FIRST_ANIMATION;
    self->CurAnimCopy = FIRST_ANIMATION;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)self, FIRST_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)self);
    set_sprite_palette(DEFAULT_PALETTE, (ObjectHeader *)self);
    set_sprite_flip_sprite_setFlip(read_object_flip(self).flipped, (uintptr_t)self);

    CollisionAlloc collision = create_collision_data(self);
    if (collision.data == NULL) {
        UnscalableResult released = release_battle_object_memory(self);
        *offset_or_filter = released.offset_or_mask;
        result.status = released.value;
        result.tableOrMask = released.mask_or_addr;
        return result;
    }

    u32 frozen_self_flags = TARGET_COLLISION_TYPE_battleObject_initPanelSpriteAndCollision_80D0FB0;
    setup_collision_data_reporting_frozen_flags(
        collision.data, self, self, SELF_COLLISION_TYPE_battleObject_initPanelSpriteAndCollision_80D0FB0,
        TARGET_COLLISION_TYPE_battleObject_initPanelSpriteAndCollision_80D0FB0,
        COLLISION_HIT_MODIFIER_battleObject_initPanelSpriteAndCollision_80D0FB0, &frozen_self_flags);
    set_collision_hit_effect(self, OBJECT_HIT_EFFECT_battleObject_initPanelSpriteAndCollision_80D0FB0);
    clear_collision_region_object_clearCollisionRegion(self);
    u32 walk_row, walk_bitmap;
    store_hit_and_cover_panels(self, &walk_row, &walk_bitmap, offset_or_filter);

    u16 hp = byte_80D0F84[self->Param1];
    self->HP = hp;
    self->MaxHP = hp;
    self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    result.status = CUR_STATE_UPDATE;
    result.tableOrMask = A_byte_80D0F84;
    return result;
}

/* The same setup for the spawners that call it from C; they ignore the result. */
SpawnResult_sub_80D0FB0 init_object_sub_80D0FB0(BattleObject *self) {
    u32 offset_or_filter;

    init_panel_object_battleObject_initPanelSpriteAndCollision_80D0FB0(self, &offset_or_filter);
    return (SpawnResult_sub_80D0FB0){0};
}

/* battleObject_initPanelSpriteAndCollision_80D0FB0(r5 = battle object, r8) -> r0, r1, r3 */
Next battleObject_initPanelSpriteAndCollision_80D0FB0(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    PanelObjectInit result =
        init_panel_object_battleObject_initPanelSpriteAndCollision_80D0FB0(G(BattleObject, R5), &R3);
    R0 = result.status;
    R1 = result.tableOrMask;
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battle_objectThink ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
DamageOutcome basic_handle_battle_object_damage(u32 kind, u32 spawnArg2, BattleObject *object);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);
BattleObject *spawn_effect0_at_object(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 wait_param2_frames_then_action4(BattleObject *obj, u32 incomingPhase);
u32 run_timed_appear(BattleObject *obj, u32 collision_data, u32 sound_param);
RemovePanelReserveResult panel_release_phase(BattleObject *object, u32 reserver, u32 passThrough);
void move_offscreen_and_destroy(BattleObject *obj, u32 *second_result);

enum {
    /* CurAction values: byte offsets into the action handler table */
    ACTION_WAIT = 0,
    ACTION_APPEAR = 4,
    ACTION_PANEL_RELEASE = 8,
    ACTION_MOVE_OFFSCREEN = 0xC,

    DAMAGE_KIND_NORMAL_battle_objectThink = 0,
    /* the battle flag bit that the time-stop test hands on to the collision presentation */
};

/* Run the handler of the object's current action and return the value it leaves
 * for the collision presentation. */
static u32 run_think_action(BattleObject *object, u32 effectArg) {
    u32 action = object->CurAction;
    u32 handler = off_80D1084[action / sizeof(*off_80D1084)];
    u32 collisionFlags = handler;

    switch (action) {
    case ACTION_WAIT:
        collisionFlags = wait_param2_frames_then_action4(object, handler);
        break;
    case ACTION_APPEAR:
        collisionFlags = run_timed_appear(object, handler, effectArg);
        break;
    case ACTION_PANEL_RELEASE: {
        RemovePanelReserveResult release = panel_release_phase(object, (uintptr_t)object, handler);
        collisionFlags = release.panel_flags_or_owner;
        break;
    }
    case ACTION_MOVE_OFFSCREEN:
        move_offscreen_and_destroy(object, &collisionFlags);
        break;
    default: /* past the end of the table: not a valid action */
        break;
    }
    return collisionFlags;
}

/* Per-frame think of a battle object: handle collisions and damage, run the current
 * action (frozen during time stop), or tear the object down once the battle is over,
 * it has taken a lethal hit, or something has collided with it. */
void think_battle_object(BattleObject *object, u32 effectArg) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    bool destroy = check_battle_over().result != 0;

    if (!destroy) {
        DamageOutcome damage =
            basic_handle_battle_object_damage(DAMAGE_KIND_NORMAL_battle_objectThink, effectArg, object);
        u32 minuend = damage.flags.a;
        u32 subtrahend = damage.flags.b;
        bool overflow = (((minuend ^ subtrahend) & (minuend ^ (minuend - subtrahend))) >> 31) != 0;
        effectArg = damage.kind_or_palette_mask;

        /* signed "less than zero" against the overflow flag left by the damage handler */
        destroy = ((s32)damage.result < 0) != overflow;
        if (!destroy) {
            destroy = object->CollisionDataPtr->FlagsFromCollision != 0;
        }
    }

    if (!destroy) {

        if (battle_time_stop_flag() == 0) {
            run_think_action(object, effectArg);
        }

        present_collision_data(object);
        return;
    }

    /* Free the panel, show the destroy effect and mark the object for removal. */
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    remove_panel_reserve(panelX, panelY, (uintptr_t)object);

    spawn_effect0_at_object(object);
    clear_collision_region_object_clearCollisionRegion(object);

    object->CurState = CUR_STATE_DESTROY;
}

Next battle_objectThink(void) {
    u32 object = R5, saved_r4 = R4;
    think_battle_object(G(BattleObject, object), R2);
    R5 = object;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_waitParam2FramesThenAction4 ── */
enum {
    PHASE_COUNTDOWN_battle_waitParam2FramesThenAction4 = 4, /* the timer is loaded and counting down */
};

/* Wait Param2 frames, then switch the battle object to action 4.
 * The first frame loads the timer; later frames count it down until it goes below zero.
 * Returns the new phase on the first frame, else the incoming phase. */
u32 wait_param2_frames_then_action4(BattleObject *obj, u32 incomingPhase) {
    if (obj->CurPhase == 0) {
        /* First frame: enter the countdown phase and load the timer from Param2. */
        obj->CurPhase = PHASE_COUNTDOWN_battle_waitParam2FramesThenAction4;
        obj->Timer = obj->Param2;
        return PHASE_COUNTDOWN_battle_waitParam2FramesThenAction4;
    }

    s32 framesLeft = obj->Timer - 1;
    obj->Timer = framesLeft;

    if (framesLeft < 0) {
        /* Time is up: go to action 4 and restart its phases. */
        obj->CurAction = CUR_ACTION_WAIT_ANIM;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
    return incomingPhase;
}

Next battle_waitParam2FramesThenAction4(void) {
    R1 = wait_param2_frames_then_action4(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_runTimedAppearAction_80D10B8 ── */
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* Timer set when the object appears, and the tick at which its animation changes */
#define SPAWN_TIMER      10
#define ANIM_SWITCH_TICK 0xD
#define SPAWN_SFX        (0x58 + 0xFF)

/* Battle object update: on the first frame, set up the sprite and collision and
 * play the sound; afterwards count the timer down, change animation at one tick,
 * and move to action 8 once the timer runs out.
 * Returns the collision data pointer on the first frame, else the value passed in. */
u32 run_timed_appear(BattleObject *obj, u32 collision_data, u32 sound_param) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->CurAnim = 0;
        obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE; /* force the animation to reload */
        obj->ZCoord = 0;

        set_sprite_shadow_flags((ObjectHeader *)obj);
        collision_data = set_collision_region_object_setCollisionRegion(obj, 1);
        play_sound_effect(SPAWN_SFX, sound_param);

        obj->Timer = SPAWN_TIMER;
        return collision_data;
    }

    s32 timer = obj->Timer - 1;
    obj->Timer = timer;

    if (timer == ANIM_SWITCH_TICK) {
        obj->CurAnim = 1;
    } else if (timer < 0) {
        obj->CurAction = CUR_ACTION_DELAY_WAIT;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
    return collision_data;
}

Next battleObject_runTimedAppearAction_80D10B8(void) {
    R1 = run_timed_appear(G(BattleObject, R5), R1, R2);
    RETURN_TO_CALLER();
}

/* ── object_panelReleasePhase ── */
RemovePanelReserveResult remove_panel_reserve(u32 gridX, u32 gridY, u32 reserver);

enum {
    RELEASE_PHASE_STARTED = 4, /* CurPhase value once the release has begun */
    RELEASE_ANIM = 2,
    RELEASE_FRAMES = 12,
    ACTION_AFTER_RELEASE = 0xC,
};

/* Panel release phase: on the first frame, drop the object's reservation on its
 * panel and start a countdown. When the countdown runs out, switch actions.
 * Returns the reservation removal's result on the first frame; afterwards only
 * its second value is meaningful and is passThrough unchanged. */
RemovePanelReserveResult panel_release_phase(BattleObject *object, u32 reserver, u32 passThrough) {
    if (object->CurPhase == 0) {
        object->CurPhase = RELEASE_PHASE_STARTED;
        object->CurAnim = RELEASE_ANIM;

        RemovePanelReserveResult removed = remove_panel_reserve(object->PanelX, object->PanelY, reserver);

        object->Timer = RELEASE_FRAMES;
        return removed;
    }

    if (object->Timer-- == 0) {
        object->CurAction = ACTION_AFTER_RELEASE;
        object->CurPhaseAndPhaseInitialized = 0;
    }
    return (RemovePanelReserveResult){0, passThrough};
}

/* object_panelReleasePhase: the battle object is passed in the entry register */
Next object_panelReleasePhase(void) {
    R1 = panel_release_phase(G(BattleObject, R5), R5, R1).panel_flags_or_owner;
    RETURN_TO_CALLER();
}

/* ── battle_moveOffscreenAndDestroy ── */
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
EdgeDashDivision dash_toward_enemy_edge(BattleObject *obj);

/* Dash the object off the screen. It is destroyed once it hits something
 * or its timer runs out.
 * second_result is left as the edge dash set it on the first frame. Later frames
 * store the panel check's second value there, or zero once collision is cleared. */
void move_offscreen_and_destroy(BattleObject *obj, u32 *second_result) {
    /* First frame: set up the dash. */
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->CurAnim = CUR_ANIM_ANIM_WAIT;
        *second_result = dash_toward_enemy_edge(obj).distance_remainder;
        return;
    }

    /* Advance along X and move the collision region with the object. */
    obj->XCoord += obj->XVelocity;
    set_panels_from_object(obj);
    update_collision_panels_object_updateCollisionPanels(obj);

    call_object_isValidPanel_result_object_isCurrentPanelValid panel = check_current_panel(obj);
    *second_result = panel.resultY;

    /* Off the field: stop colliding. */
    if (panel.resultX == 0) {
        clear_collision_region_object_clearCollisionRegion(obj);
        *second_result = 0;
    }

    /* Keep flying while nothing was hit and the timer has not run out. */
    if (obj->CollisionDataPtr->FlagsFromCollision == 0 && obj->Timer-- != 0) {
        return;
    }

    clear_collision_region_object_clearCollisionRegion(obj);
    *second_result = 0;
    obj->CurState = CUR_STATE_DESTROY;
}

/* battle_moveOffscreenAndDestroy(r5 = battle object) */
Next battle_moveOffscreenAndDestroy(void) {
    u32 savedR4 = R4;
    move_offscreen_and_destroy(G(BattleObject, R5), &R1);
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnType3Id65OnPanel_80D1182 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);
PanelObjectInit init_panel_object_battleObject_initPanelSpriteAndCollision_80D0FB0(BattleObject *self,
                                                                                   u32 *offset_or_modifier);
enum {
    LINKED_PANEL_OBJECT_ID = 0x65 /* type-3 object spawned here */
};

/* Spawn a type-3 battle object on a panel, link it to the object that spawned it and start it.
 * LAST_OFFSET gets the element, or what the start of the new object leaves in its place. */
void spawn_panel_object_0x65(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params, BattleObject *owner,
                             u32 damage, u32 *last_offset) {
    BattleObject *object = spawn_type3(LINKED_PANEL_OBJECT_ID, panel_y, element, spawn_z, spawn_params).object;
    if (object == NULL) {
        *last_offset = element;
        return;
    }
    object->PanelX = panel_x;
    object->PanelY = panel_y;
    object->Element = element;
    object->RelatedObject1Ptr = owner;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->AllianceAndDirectionFlip = owner->AllianceAndDirectionFlip;
    object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    init_panel_object_battleObject_initPanelSpriteAndCollision_80D0FB0(object, last_offset);
}

/* battleObject_spawnType3Id65OnPanel_80D1182(r0 = panel X, r1 = panel Y, r2 = element, r3, r4 = spawner arguments,
 * r5 = owner, r6 = damage) -> r3 */
Next battleObject_spawnType3Id65OnPanel_80D1182(void) {
    spawn_panel_object_0x65(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, &R3);
    RETURN_TO_CALLER();
}

/* ── battle_startEdgeDash ── */
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);

enum {
    /* Column behind the far edge of the field that each side dashes toward. */
    EDGE_DASH_RIGHT_COLUMN = 7,
    EDGE_DASH_LEFT_COLUMN = 0,
    /* Distance covered per panel, in the same fixed-point units as the X velocity. */
    EDGE_DASH_PANEL_WIDTH = 0x280000
};

/* The dash that was set up, plus what is left over from dividing its distance by the speed. */

/* Start a dash toward the enemy's edge of the field: set the X velocity from the
 * speed level in Param1, and the timer to the time needed to reach the edge. */
EdgeDashDivision dash_toward_enemy_edge(BattleObject *obj) {
    u32 direction = get_alliance_direction_object_getEnemyDirection(obj).direction;
    u32 speed = byte_80D11EC[obj->Param1];
    obj->XVelocity = direction * speed;

    s32 target_column = EDGE_DASH_RIGHT_COLUMN;
    if (obj->Alliance != 0) {
        target_column = EDGE_DASH_LEFT_COLUMN;
    }

    s32 panels = target_column - obj->PanelX;
    if (panels < 0) {
        panels = -panels;
    }

    EdgeDashDivision result;
    result.dash.travel_distance = panels * EDGE_DASH_PANEL_WIDTH;
    BiosDivision frames = bios_divide(result.dash.travel_distance, speed);
    result.dash.duration = frames.quotient;
    result.distance_remainder = frames.remainder;
    obj->Timer = result.dash.duration;
    return result;
}

EdgeDash start_edge_dash(BattleObject *obj) {
    return dash_toward_enemy_edge(obj).dash;
}

/* battle_startEdgeDash(r5 = battle object) */
Next battle_startEdgeDash(void) {
    EdgeDashDivision result = dash_toward_enemy_edge(G(BattleObject, R5));
    R0 = result.dash.duration;
    R1 = result.distance_remainder;
    R2 = EDGE_DASH_PANEL_WIDTH;
    SET_FLAGS_ADD(result.dash.travel_distance, 0); /* N/Z of the distance, C and V clear */
    RETURN_TO_CALLER();
}

/* ── object_spawnEffect0AtSelf ── */
/* Effect object 0 is spawned with this height and parameter word. */
enum {
    SPAWN_EFFECT_Z = 0x10 << 16, /* 16.0 in 16.16 fixed point */
    SPAWN_EFFECT_PARAMS = (1 << 16) | 2
};

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

/* Spawn effect object 0 at this battle object's X/Y position and return the spawned object. */
BattleObject *spawn_effect0_at_object(BattleObject *object) {
    u32 x = object->XCoord;
    u32 y = object->YCoord;

    return spawn_effect_object_0(x, y, SPAWN_EFFECT_Z, SPAWN_EFFECT_PARAMS);
}

/* object_spawnEffect0AtSelf(r5 = battle object); r4 and r5 are kept across the spawn */
Next object_spawnEffect0AtSelf(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    R0 = (u32)(uintptr_t)spawn_effect0_at_object(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── t3_0x67_80D1514 ── */
void step_paused_sprite(BattleObject *obj);
VariantSpriteInit init_variant_sprite_object(BattleObject *obj);
void update_attached_object_sub_80D15A4(BattleObject *obj);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

/* Per-frame update of this type 3 battle object: run the handler for its current
 * state (set up, update or destroy), then advance its sprite, honouring pause.
 * The palette record, last value, carry and overflow are leftovers that the
 * sprite update takes over; destroying the object replaces them. */
static void update_variant_sprite_object(BattleObject *object, u32 palette_record, u32 last_value, bool carry,
                                         bool overflow) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_variant_sprite_object(object);
        break;
    case CUR_STATE_UPDATE:
        update_attached_object_sub_80D15A4(object);
        break;
    case CUR_STATE_DESTROY: {
        UnscalableResult released = destroy_and_report_slot_release(object);
        u32 sum = released.flags_a + released.flags_b;

        palette_record = released.flag_word;
        last_value = released.offset_or_mask;
        carry = sum < released.flags_a;
        overflow = ((~(released.flags_a ^ released.flags_b) & (released.flags_a ^ sum)) >> 31) != 0;
        break;
    }
    default:
        /* outside the handler table: not a state of this object */
        break;
    }

    step_paused_sprite(object);
}

/* t3_0x67_80D1514(r5 = battle object); the object address is kept. */
Next t3_0x67_80D1514(void) {
    u32 object = R5;
    update_variant_sprite_object(G(BattleObject, R5), R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_initVariantSpriteObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_initVariantSpriteObject(
    BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battle_initVariantSpriteObject(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battle_initVariantSpriteObject(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_battle_initVariantSpriteObject(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battle_initVariantSpriteObject(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battle_initVariantSpriteObject(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_battle_initVariantSpriteObject(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

/* Arguments of sprite_load for this object's sprite. */
enum { VARIANT_SPRITE_LOAD_FLAGS = 0x80, VARIANT_SPRITE_CATEGORY = 0x10, VARIANT_SPRITE_INDEX = 0x4A };

/* Set up the sprite of a battle object whose variant is chosen by Param1,
 * then move the object to its update state. */
VariantSpriteInit init_variant_sprite_object(BattleObject *obj) {
    VariantSpriteInit result;

    /* Place the object on its panel, at ground height. */
    call_object_setCoordinatesFromPanels_battle_initVariantSpriteObject(obj);
    obj->ZCoord = 0;

    /* Load the sprite (no shadow) and mark the object visible. */
    load_object_sprite_sprite_load(VARIANT_SPRITE_LOAD_FLAGS, VARIANT_SPRITE_CATEGORY, VARIANT_SPRITE_INDEX,
                                   (ObjectHeader *)obj);
    call_sprite_noShadow_battle_initVariantSpriteObject((ObjectHeader *)obj);
    obj->Flags = obj->Flags | OBJECT_FLAG_VISIBLE;

    /* Start animation 0 with palette 0, facing the object's way. */
    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    call_sprite_setAnimation_battle_initVariantSpriteObject(0, (ObjectHeader *)obj);
    call_sprite_loadAnimationData_battle_initVariantSpriteObject((ObjectHeader *)obj);
    call_sprite_setPalette_battle_initVariantSpriteObject(0, (ObjectHeader *)obj);
    u32 flip = call_object_getFlip_battle_initVariantSpriteObject(obj);
    call_sprite_setFlip_battle_initVariantSpriteObject(flip, (uintptr_t)obj);

    /* Look up this variant's value and reset the object's working variables. */
    result.variant_table = byte_80D1594;
    u32 variant = obj->Param1;
    obj->ExtraWord64 = result.variant_table[variant];
    obj->ExtraWord60 = 0;
    obj->Param2 = 0;

    /* Switch to the update state (also clears action, phase and init flag). */
    result.state = CUR_STATE_UPDATE;
    obj->CurStateActionPhaseAndPhaseInitialized = result.state;

    return result;
}

/* battle_initVariantSpriteObject(r5 = battle object) */
Next battle_initVariantSpriteObject(void) {
    VariantSpriteInit result = init_variant_sprite_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_runActionWhileRelatedInAction0B_80D15A4 ── */
/* The related object must stay in this action for the attached object to live. */
enum { OWNER_REQUIRED_ACTION = 0xB };

/* CurAction of the attached object is a byte offset into its step table. */
enum { STEP_HIGHLIGHT_COUNTDOWN = 0, STEP_SLIDE_TO_PANEL = 4 };

/* ExtraVars layout as this function uses it: SelfRef is the pointer slot that
 * refers to this object and is cleared when the object is destroyed. */
typedef struct {
    u8 pad_00[8];
    BattleObject **SelfRef;
} AttachedObjectVars;

BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
void highlight_panel_countdown(BattleObject *obj);
u32 slide_to_target_panel_tick(BattleObject *obj);

/* Run the object's current step while the battle-over check returns 0 and the
 * related object is still in the required action; time stop pauses it. Otherwise,
 * clear the reference to this object and mark it for destruction. */
void update_attached_object_sub_80D15A4(BattleObject *obj) {
    if (check_battle_over().result == 0 && obj->RelatedObject1Ptr->CurAction == OWNER_REQUIRED_ACTION) {
        if (battle_time_stop_flag() == 0) {
            switch (obj->CurAction) {
            case STEP_HIGHLIGHT_COUNTDOWN:
                highlight_panel_countdown(obj);
                break;
            case STEP_SLIDE_TO_PANEL:
                slide_to_target_panel_tick(obj);
                break;
            default: /* outside the step table */
                break;
            }
        }
        return;
    }

    AttachedObjectVars *vars = (AttachedObjectVars *)obj->ExtraVars;
    *vars->SelfRef = NULL;
    obj->CurState = CUR_STATE_DESTROY;
}

/* battleObject_runActionWhileRelatedInAction0B_80D15A4(r5 = battle object) */
Next battleObject_runActionWhileRelatedInAction0B_80D15A4(void) {
    u32 object = R5;
    update_attached_object_sub_80D15A4(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickPanelHighlightCountdown_80D15E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline void call_object_highlightPanel_sub_80D15E4(u32 panel, u32 arg1) {
    highlight_panel(panel, arg1);
}

/* Keep the object's panel highlighted while a short countdown runs, then
 * switch the object to action 4. The highlight happens on every call,
 * including the one that ends the countdown. */
void highlight_panel_countdown(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        /* First call: start the countdown. Any nonzero phase means "counting". */
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->Timer = BATTLE_OBJECT_TIMER_FIVE_FRAME_DELAY;
    } else {
        s32 timeLeft = obj->Timer - 1;

        obj->Timer = timeLeft;
        if (timeLeft < 0) {
            /* Time is up: go to the next action, with its phase state reset. */
            obj->CurAction = CUR_ACTION_WAIT_ANIM;
            obj->CurPhaseAndPhaseInitialized = 0;
        }
    }

    /* The result and flags of this call are also this function's. */
    call_object_highlightPanel_sub_80D15E4(obj->PanelX, obj->PanelY);
}

/* battleObject_tickPanelHighlightCountdown_80D15E4(r5 = battle object); the results and flags are left by object_highlightPanel */
Next battleObject_tickPanelHighlightCountdown_80D15E4(void) {
    highlight_panel_countdown(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_slideToTargetPanelTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_slideToTargetPanelTick(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_battle_slideToTargetPanelTick;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_battle_slideToTargetPanelTick
call_object_getCoordinatesForPanels_battle_slideToTargetPanelTick(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_battle_slideToTargetPanelTick){result.x, result.y};
}

bool is_value_in_range_inclusive(s32 boundA, s32 boundB, s32 value);
/* generated wrapper: e_isValueInRangeInclusive calls its typed function is_value_in_range_inclusive directly (C values, no guest registers) */
static inline u32 call_e_isValueInRangeInclusive(u32 r0, u32 r1, u32 r2) {
    return is_value_in_range_inclusive((s32)r0, (s32)r1, (s32)r2);
}

void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_slideToTargetPanelTick(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

void turn_at_waypoint(BattleObject *obj);
/* generated wrapper: battleObject_advanceSlideWaypoint_80D172C calls its typed function turn_at_waypoint directly (C values, no guest registers) */
static inline void call_sub_80D172C(BattleObject *obj) {
    turn_at_waypoint(obj);
}

u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_battle_slideToTargetPanelTick(BattleObject *obj) {
    set_panels_from_object(obj);
}

highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline void call_object_highlightPanel_battle_slideToTargetPanelTick(u32 panel, u32 arg1) {
    highlight_panel(panel, arg1);
}

u32 check_panel_is_hole_for_alliance(BattleObject *object);
/* generated wrapper: battle_checkPanelIsHoleForAlliance calls its typed function check_panel_is_hole_for_alliance directly (C values, no guest registers) */
static inline u32 call_battle_checkPanelIsHoleForAlliance(BattleObject *object) {
    return check_panel_is_hole_for_alliance(object);
}

call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
typedef struct {
    u32 resultX;
    u32 resultY;
} call_object_isCurrentPanelValid_result_battle_slideToTargetPanelTick;
/* generated wrapper: object_isCurrentPanelValid calls its typed function check_current_panel directly (C values, no guest registers) */
static inline call_object_isCurrentPanelValid_result_battle_slideToTargetPanelTick
call_object_isCurrentPanelValid_battle_slideToTargetPanelTick(BattleObject *battleObject) {
    call_object_isValidPanel_result_object_isCurrentPanelValid result = check_current_panel(battleObject);
    return (call_object_isCurrentPanelValid_result_battle_slideToTargetPanelTick){result.resultX, result.resultY};
}

CollisionRegionResult spawn_slide_panel_region(BattleObject *object, u32 damage, u32 region_colors);
/* generated wrapper: battle_spawnSlidePanelRegion calls its typed function spawn_slide_panel_region directly (C values, no guest registers) */
static inline u32 call_battle_spawnSlidePanelRegion(BattleObject *object) {
    return spawn_slide_panel_region(object, 0, 0x1000).panel_y;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_slideToTargetPanelTick(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 spawn_linked_object31(u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *parent);
/* generated wrapper: battle_spawnLinkedObject31 calls its typed function spawn_linked_object31 directly (C values, no guest registers) */
static inline u32 call_battle_spawnLinkedObject31(u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *parent) {
    return spawn_linked_object31(r1, r2, r3, r4, parent);
}

enum {
    SLIDE_PHASE_MOVING = 4,    /* CurPhase value once the slide velocity has been set up */
    SLIDE_SOUND = 0xBD,        /* sound effect played when the object is over a hole */
    HOLE_OBJECT_BASE_PARAM = 8 /* low byte of the linked object's params; the alliance goes above it */
};

/* One tick of an object sliding toward a target panel. ExtraVars holds:
 *   +0: slide axis (bit 0 clear = X, set = Y)
 *   +4: slide speed
 *   +8: pointer to a word that is cleared when the object is destroyed */
u32 slide_to_target_panel_tick(BattleObject *obj) {
    u32 result;

    /* First tick: set the velocity along the facing direction */
    if (obj->CurPhase == 0) {
        obj->CurPhase = SLIDE_PHASE_MOVING;
        u32 front = call_object_getFrontDirection_battle_slideToTargetPanelTick(obj);
        obj->XVelocity = front * obj->ExtraWord64;
        obj->YVelocity = 0;
    }

    /* Coordinate of the target panel along the slide axis */
    call_object_getCoordinatesForPanels_result_battle_slideToTargetPanelTick target =
        call_object_getCoordinatesForPanels_battle_slideToTargetPanelTick(obj->PanelX, obj->PanelY);
    bool alongY = (obj->ExtraWord60 & 1) != 0;
    u32 targetCoord = alongY ? target.y : target.x;

    /* Move */
    u32 oldX = obj->XCoord;
    u32 newX = obj->XVelocity + oldX;
    obj->XCoord = newX;
    u32 yVelocity = obj->YVelocity;
    u32 oldY = obj->YCoord;
    u32 newY = yVelocity + oldY;
    obj->YCoord = newY;

    u32 oldCoord = alongY ? oldY : oldX;
    u32 newCoord = alongY ? newY : newX;

    /* Snap to the target panel if this step reached or passed it */
    if (targetCoord != oldCoord) {
        u32 reached = call_e_isValueInRangeInclusive(newCoord, oldCoord, targetCoord);
        if (reached != 0) {
            call_object_setCoordinatesFromPanels_battle_slideToTargetPanelTick(obj);
            call_sub_80D172C(obj);
        }
    }

    call_object_setPanelsFromCoordinates_battle_slideToTargetPanelTick(obj);
    call_object_highlightPanel_battle_slideToTargetPanelTick(obj->PanelX, obj->PanelY);

    /* With Param2 clear, check whether the object is now over a hole */
    bool overHole = false;
    if (obj->Param2 == 0) {
        u32 hole = call_battle_checkPanelIsHoleForAlliance(obj);
        overHole = hole != 0;
    }

    if (overHole) {
        /* Play the effect and spawn the linked object on this panel */
        u32 region = call_battle_spawnSlidePanelRegion(obj);
        call_PlaySoundEffect_battle_slideToTargetPanelTick(SLIDE_SOUND, region);

        call_object_getCoordinatesForPanels_result_battle_slideToTargetPanelTick pos =
            call_object_getCoordinatesForPanels_battle_slideToTargetPanelTick(obj->PanelX, obj->PanelY);
        u32 params = HOLE_OBJECT_BASE_PARAM | (obj->Alliance << 8);
        u32 spawn = call_battle_spawnLinkedObject31(pos.x, pos.y, 0, params, obj->RelatedObject1Ptr);

        result = spawn;
        return result;
    }

    call_object_isCurrentPanelValid_result_battle_slideToTargetPanelTick panel =
        call_object_isCurrentPanelValid_battle_slideToTargetPanelTick(obj);
    if (panel.resultX != 0) {
        result = panel.resultX;
    } else {
        /* Left the field: clear the owner's word and destroy the object */
        u32 *ownerWord = obj->ExtraWords68;
        *ownerWord = 0;
        obj->CurState = CUR_STATE_DESTROY;
        result = CUR_STATE_DESTROY;
    }
    return result;
}

/* battle_slideToTargetPanelTick(r5 = battle object); r4, r5 and r6 are kept */
Next battle_slideToTargetPanelTick(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    u32 result = slide_to_target_panel_tick(G(BattleObject, R5));
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnType3_0x67AtPanel_80D16D6 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SPAWNED_TYPE3_INDEX_battleObject_spawnType3_0x67AtPanel_80D16D6 = 0x67, /* type-3 object id spawned here */
    SPAWNED_OBJECT_HEADER_FLAG_battleObject_spawnType3_0x67AtPanel_80D16D6 =
        0x10 /* header flag bit turned on for the new object */
};

/* Spawn type-3 object 0x67 on a panel, on behalf of `parent`, and store its address in
 * *owner_slot. The new object takes the parent's alliance and facing.
 * The result pair is panel_x and element if no object could be spawned, else the header
 * flag bit and the alliance/facing value. */
SpawnAttackResult_sub_80D16D6 spawn_type3_object_67(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z,
                                                    u32 spawn_params, BattleObject *parent, u32 *owner_slot) {
    /* the spawn routine receives panel_y and element as its position arguments */
    BattleObject *object = spawn_type3(SPAWNED_TYPE3_INDEX_battleObject_spawnType3_0x67AtPanel_80D16D6, panel_y,
                                       element, spawn_z, spawn_params)
                               .object;
    if (object == NULL) {
        return (SpawnAttackResult_sub_80D16D6){panel_x, element};
    }

    object->PanelX = panel_x;
    object->PanelY = panel_y;
    object->Element = element;
    object->RelatedObject1Ptr = parent;
    object->ExtraWord68 = (uintptr_t)owner_slot;
    *owner_slot = (uintptr_t)object;

    u16 alliance_and_flip = parent->AllianceAndDirectionFlip;
    object->AllianceAndDirectionFlip = alliance_and_flip;

    object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    return (SpawnAttackResult_sub_80D16D6){SPAWNED_OBJECT_HEADER_FLAG_battleObject_spawnType3_0x67AtPanel_80D16D6,
                                           alliance_and_flip};
}

Next battleObject_spawnType3_0x67AtPanel_80D16D6(void) {
    u32 parent = R5;
    SpawnAttackResult_sub_80D16D6 result =
        spawn_type3_object_67(R0, R1, R2, R3, R4, G(BattleObject, parent), G(u32, R6));
    R5 = parent; /* the parent object stays in r5 */
    RETURN_TO_CALLER();
}

/* ── battle_checkPanelIsHoleForAlliance ── */
u32 get_panel_parameters(u32 object, u32 extra);

/* Is the object standing on its alliance's "hole" panel? If so, set the object's
 * Param2 and return 1; otherwise return 0. */
u32 check_panel_is_hole_for_alliance(BattleObject *object) {
    u32 panel_flags = get_panel_parameters(object->PanelX, object->PanelY);

    /* One panel-parameter mask per alliance. It needs a typed declaration of the table before this part
     * can pass that check. */
    u32 alliance = object->Alliance;
    u32 hole_mask = off_80D1724[alliance];

    if ((panel_flags & hole_mask) == 0) {
        return 0;
    }

    object->Param2 = 1;
    return 1;
}

Next battle_checkPanelIsHoleForAlliance(void) {
    R0 = check_panel_is_hole_for_alliance(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_advanceSlideWaypoint_80D172C ── */
/* Each alliance has two waypoint steps; the table holds them as [alliance * 2 + step]. */
enum { STEPS_PER_ALLIANCE = 2 };

/* Turn the object along its two-step path: when it is on the panel of its current
 * step, set the velocity to that step's direction times the speed in ExtraVars+4,
 * then move on to the next step. Each alliance has its own pair of steps. */
void turn_at_waypoint(BattleObject *obj) {
    s32 step = obj->ExtraWord60;
    if (step >= STEPS_PER_ALLIANCE) {
        return;
    }

    u32 alliance = obj->Alliance;
    u32 entry = alliance * STEPS_PER_ALLIANCE + step;

    /* unk_00/unk_01: panel column and row; unk_02/unk_03: signed direction */
    u32 panelX = byte_80D1774[entry].unk_00;
    u32 panelY = byte_80D1774[entry].unk_01;
    s32 dirX = byte_80D1774[entry].unk_02;
    s32 dirY = byte_80D1774[entry].unk_03;

    if (panelX != obj->PanelX || panelY != obj->PanelY) {
        return;
    }

    u32 speed = obj->ExtraWord64;
    obj->XVelocity = dirX * speed;
    obj->YVelocity = dirY * speed;
    obj->ExtraWord60 = obj->ExtraWord60 + 1;
}

/* battleObject_advanceSlideWaypoint_80D172C(r5 = battle object) */
Next battleObject_advanceSlideWaypoint_80D172C(void) {
    turn_at_waypoint(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnSlidePanelRegion ── */
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

/* Collision parameters of the slide panel region */
#define SLIDE_PANEL_REGION_PARAMS 0x405FF01
#define SLIDE_PANEL_REGION_FLAGS  0x1000

/* Spawn the collision region of a slide panel on the object's current panel,
 * using the object's element. */
CollisionRegionResult spawn_slide_panel_region(BattleObject *object, u32 damage, u32 region_colors) {
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    u32 element = object->Element;

    return spawn_collision_region_impl(panel_x, panel_y, element, 0, SLIDE_PANEL_REGION_PARAMS, object, damage,
                                       region_colors);
}

/* battle_spawnSlidePanelRegion(r5 = battle object); r4 to r7 are preserved.
 * The spawn routine also stores two values that its typed arguments do not
 * cover (0 and the region flags), so they are loaded here before the call. */
Next battle_spawnSlidePanelRegion(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R6 = 0, R7 = SLIDE_PANEL_REGION_FLAGS;
    R2 = spawn_slide_panel_region(G(BattleObject, R5), R6, R7).panel_y;
    R4 = saved_r4, R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── t3_0x68_80D17A4 ── */
/* the handlers of off_80D17BC (typed functions, called directly) */
InitResult init_object_sub_80D17C8(BattleObject *obj);
CollisionStepResult_sub_80D1860 update_collision_object_sub_80D1860(u32 r4, BattleObject *object, u32 r7, u32 r8);
u32 release_battle_object_object_genericDestroy(BattleObject *object);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void step_paused_sprite(BattleObject *obj);
/* generated wrapper: object_updateSpritePaused calls its typed function step_paused_sprite directly (C values, no guest registers) */
static inline u32 call_object_updateSpritePaused_t3_0x68_80D17A4(BattleObject *obj) {
    step_paused_sprite(obj);
    return (u32)(uintptr_t)obj;
}

/* Per-frame update of a type 3 object (index 0x68): dispatch on its current state
 * (battleObject_initTimedCollisionSprite_80D17C8, battle_updateTimedPanelObject_80D1860 or object_genericDestroy), then update its sprite
 * with the paused-aware sprite update. Returns the object address the sprite update leaves behind.
 * The object is passed both as a struct pointer (for field access) and as its guest address
 * (for the sprite update call). */
static u32 update_type3_object_68(BattleObject *object, BattleObject *object_addr, u32 arg8, u32 arg4, u32 arg7) {
    /* CurState is a byte offset into the table of word-sized handler pointers. */
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_object_sub_80D17C8(object);
        break;
    case CUR_STATE_UPDATE:
        update_collision_object_sub_80D1860(arg4, object, arg7, arg8);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_object_genericDestroy(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf73cb500) */
        break;
    }
    return call_object_updateSpritePaused_t3_0x68_80D17A4(object_addr);
}

/* t3_0x68_80D17A4(r5 = battle object) -> r5 */
Next t3_0x68_80D17A4(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    R5 = update_type3_object_68(G(BattleObject, R5), G(BattleObject, R5), R8, R4, R7);
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_initTimedCollisionSprite_80D17C8 ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
FrontDirection front_direction_of(BattleObject *obj);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_status_effect(u8 status, BattleObject *object);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 present_collision_data(BattleObject *battle_object);

enum {
    /* Animation flags value that sprite_load takes for this object's sprite */
    SPRITE_LOAD_MODE_sub_80D17C8 = 0x80,
    SPRITE_CATEGORY_sub_80D17C8 = 0x10,
    SPRITE_INDEX_sub_80D17C8 = 0x51,

    /* collision setup of this object */
    COLLISION_SELF_TYPE_sub_80D17C8 = 0x16,
    COLLISION_TARGET_TYPE_sub_80D17C8 = 5,
    COLLISION_HIT_MODIFIER_sub_80D17C8 = 1,
    COLLISION_STATUS_BASE_sub_80D17C8 = 0x10,
    COLLISION_HIT_EFFECT_sub_80D17C8 = 3
};

/* One panel-sized nudge unit along X per facing direction (8.0 in 16.16 fixed point) */
#define X_NUDGE (8 << 16)

/* A value with only the sign bit set: stands for a negative, nonzero flag result */
#define NEGATIVE_FLAG_VALUE_sub_80D17C8 0x80000000u

/* Init state of a battle object: place it on its panel, set up its sprite and
 * collision, then switch it to the update state. Frees the object if no
 * collision data can be allocated. */
InitResult init_object_sub_80D17C8(BattleObject *obj) {
    set_coordinates_from_panels(obj);

    /* height depends on the variant (Param1) */
    obj->Z16 = dword_80D1854[obj->Param1];

    /* start slightly behind the panel center, relative to the facing direction */
    u32 front = front_direction_of(obj).facing_multiplier;
    u32 x_offset = (0 - front) * X_NUDGE;
    obj->XCoord = obj->XCoord + x_offset;

    load_object_sprite_sprite_load(SPRITE_LOAD_MODE_sub_80D17C8, SPRITE_CATEGORY_sub_80D17C8, SPRITE_INDEX_sub_80D17C8,
                                   (ObjectHeader *)obj);
    set_sprite_no_shadow((ObjectHeader *)obj);
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    u8 anim = dword_80D185C[obj->Param1];
    obj->CurAnim = anim;
    obj->CurAnimCopy = anim;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, anim);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_palette(0, (ObjectHeader *)obj);
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    CollisionData *collision = create_collision_data(obj).data;
    if (collision == NULL) {
        UnscalableResult freed = release_battle_object_memory(obj);
        u32 flag_sum = freed.flags_a + freed.flags_b;
        u32 nz_value = flag_sum == 0 ? 0 : ((s32)flag_sum < 0 ? NEGATIVE_FLAG_VALUE_sub_80D17C8 : 1);
        return (InitResult){freed.value, nz_value};
    }

    u32 frozen_self_flags = COLLISION_TARGET_TYPE_sub_80D17C8;
    setup_collision_data_reporting_frozen_flags(collision, obj, obj, COLLISION_SELF_TYPE_sub_80D17C8,
                                                COLLISION_TARGET_TYPE_sub_80D17C8, COLLISION_HIT_MODIFIER_sub_80D17C8,
                                                &frozen_self_flags);
    set_collision_status_effect(COLLISION_STATUS_BASE_sub_80D17C8, obj);
    set_collision_hit_effect(obj, COLLISION_HIT_EFFECT_sub_80D17C8);
    present_collision_data(obj);

    /* Param2 is the object's lifetime */
    obj->Timer = obj->Param2;
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    return (InitResult){CUR_STATE_UPDATE, CUR_STATE_UPDATE};
}

Next battleObject_initTimedCollisionSprite_80D17C8(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    init_object_sub_80D17C8(G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battle_updateTimedPanelObject_80D1860 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

BattleOverResult check_battle_over(void);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline u32 call_battle_isBattleOver_sub_80D1860(void) {
    return check_battle_over().result;
}

u32 battle_time_stop_flag(void);
typedef struct {
    u32 value;
    bool z;
} call_battle_isTimeStop_result_sub_80D1860;
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline call_battle_isTimeStop_result_sub_80D1860 call_battle_isTimeStop_sub_80D1860(void) {
    u32 result = battle_time_stop_flag();
    return (call_battle_isTimeStop_result_sub_80D1860){4, result == 0};
}

highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline u32 call_object_highlightPanel_sub_80D1860(u32 panel, u32 arg1) {
    return highlight_panel(panel, arg1).highlighted;
}

#define RELATED_ACTION_KEEP_ACTIVE 0xB

/* Drop the object's collision region and move it to the destroy state. */
static void destroy_collision_object_sub_80D1860(BattleObject *object) {
    clear_collision_region_object_clearCollisionRegion(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Update a hit-region object: it stays active while its related object is in action 0xB,
 * the battle is running and its timer has not run out (the timer is frozen in time stop).
 * No caller uses the returned value. */
CollisionStepResult_sub_80D1860 update_collision_object_sub_80D1860(u32 unused_first, BattleObject *object,
                                                                    u32 unused_second, u32 unused_third) {
    CollisionStepResult_sub_80D1860 result = {0};

    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if (call_battle_isBattleOver_sub_80D1860() != 0) {
        destroy_collision_object_sub_80D1860(object);
        return result;
    }

    /* something already collided with the region: clear it for this frame */
    CollisionData *collisionData = object->CollisionDataPtr;
    if (collisionData->FlagsFromCollision != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
    }

    BattleObject *related = object->RelatedObject1Ptr;
    if (related->CurAction != RELATED_ACTION_KEEP_ACTIVE) {
        destroy_collision_object_sub_80D1860(object);
        return result;
    }

    call_battle_isTimeStop_result_sub_80D1860 timeStop = call_battle_isTimeStop_sub_80D1860();

    if (timeStop.z) {
        /* time is running: count down and highlight the panel */
        u32 timer = object->Timer;
        object->Timer = timer - 1;
        if (timer <= 1) {
            destroy_collision_object_sub_80D1860(object);
            return result;
        }
        u32 panelX = object->PanelX;
        u32 panelY = object->PanelY;
        call_object_highlightPanel_sub_80D1860(panelX, panelY);
    }

    present_collision_data(object);
    return result;
}

Next battle_updateTimedPanelObject_80D1860(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    u32 savedLr = LR;
    update_collision_object_sub_80D1860(R4, G(BattleObject, R5), R7, R8);
    R4 = savedR4;
    R6 = savedR6;
    LR = savedLr;
    RETURN_TO_CALLER();
}

/* ── ai_spawnPanelAttackEffect ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Type-3 object index of the panel attack effect */
#define PANEL_ATTACK_EFFECT_OBJECT 0x68
/* Object header flag bit set on every spawned effect */
#define PANEL_ATTACK_EFFECT_FLAG 0x10

/* Spawn a panel attack effect at (panelX, panelY) with the given element and damage
 * word, owned by `parent` and facing the same way. spawnArg3 and spawnArg4 are
 * forwarded to the spawner.
 * Returns the new object (or 0) followed by three values left for the caller: the
 * flag bit, the new header flags and the alliance/flip halfword, or the panel
 * coordinates and element when no object slot was free. */
PanelAttackEffect spawn_panel_attack_effect(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                            BattleObject *parent, u32 damage) {
    SpawnedBattleObject spawned = spawn_type3(PANEL_ATTACK_EFFECT_OBJECT, panelY, element, spawnArg3, spawnArg4);

    if (spawned.object == NULL) {
        /* no free object slot */
        return (PanelAttackEffect){(uintptr_t)spawned.object, panelX, panelY, element};
    }

    BattleObject *effect = spawned.object;
    effect->PanelX = panelX;
    effect->PanelY = panelY;
    effect->Element = element;
    effect->RelatedObject1Ptr = parent;
    effect->DamageAndStaminaDamageCounterDisabler = damage;

    u32 allianceAndFlip = parent->AllianceAndDirectionFlip;
    effect->AllianceAndDirectionFlip = allianceAndFlip;

    u32 headerFlags = effect->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    effect->Flags = headerFlags;

    return (PanelAttackEffect){(uintptr_t)spawned.object, PANEL_ATTACK_EFFECT_FLAG, headerFlags, allianceAndFlip};
}

Next ai_spawnPanelAttackEffect(void) {
    u32 parent = R5;
    PanelAttackEffect effect = spawn_panel_attack_effect(R0, R1, R2, R3, R4, G(BattleObject, parent), R6);
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── t3_0xc3_80DD940 ── */
/* Per-frame update of a type-3 object: run the handler for its current state
 * (the first two are its own routines, the third is the generic destroy), then
 * update its sprite. */

void init_object_80DD970(BattleObject *object);
struct timed_attack_result update_timed_attack_sub_80DDA08(u32 r4, BattleObject *obj, u32 r7, u32 r8);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
void step_paused_sprite(BattleObject *obj);
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);

static void update_object_80DD940(BattleObject *obj, u32 palette_record, u32 last_value, u32 attack_param,
                                  u32 attack_object_word, u32 collision_word) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        init_object_80DD970(obj);
        break;
    case CUR_STATE_UPDATE:
        update_timed_attack_sub_80DDA08(attack_param, obj, attack_object_word, collision_word);
        break;
    case CUR_STATE_DESTROY: {
        UnscalableResult released = destroy_and_report_slot_release(obj);

        /* the paused sprite step receives what the destroy left behind */
        palette_record = released.flag_word;
        last_value = released.offset_or_mask;
        break;
    }
    default:
        break; /* past the end of the handler table: out of domain */
    }

    /* Param3 picks which sprite update the object uses */
    if (obj->Param3 != 0) {
        /* comparing Param3 with zero leaves carry set and overflow clear */
        step_paused_sprite(obj);
    } else {
        update_sprite_timestop_object_updateSpriteTimestop((ObjectHeader *)obj, (ObjectHeader *)obj, obj);
    }
}

Next t3_0xc3_80DD940(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6;
    update_object_80DD940(G(BattleObject, R5), R2, R3, R4, R7, R8);
    R5 = object;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteAndCollision_80DD970 ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
FrontDirection front_direction_of(BattleObject *obj);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_status_effect(u8 status, BattleObject *object);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 present_collision_data(BattleObject *battle_object);

enum {
    BACK_SHIFT_PIXELS = 8,
    OBJECT_SPRITE_LOAD_FLAGS_battleObject_initSpriteAndCollision_80DD970 = 0x80,
    OBJECT_SPRITE_CATEGORY_battleObject_initSpriteAndCollision_80DD970 = 0x10,
    OBJECT_SPRITE_INDEX_battleObject_initSpriteAndCollision_80DD970 = 0x51,
    OBJECT_SPRITE_PALETTE_battleObject_initSpriteAndCollision_80DD970 = 0,
    COLLISION_SELF_TYPE_battleObject_initSpriteAndCollision_80DD970 = 0x16,
    COLLISION_TARGET_TYPE_battleObject_initSpriteAndCollision_80DD970 = 5,
    COLLISION_HIT_MODIFIER_battleObject_initSpriteAndCollision_80DD970 = 1,
    COLLISION_STATUS_EFFECT_BASE = 0x10,
    COLLISION_HIT_EFFECT_battleObject_initSpriteAndCollision_80DD970 = 0xC
};

/* Initialise this battle object: place it on its panel (shifted half a tile-step behind
 * its facing direction), set up its sprite and collision, then switch it to the update state.
 * If no collision data can be allocated, the object is freed instead. */
void init_object_80DD970(BattleObject *object) {
    set_coordinates_from_panels(object);

    /* Height depends on the variant (Param1). */
    object->Z16 = dword_80DD9FC[object->Param1];

    /* Offset X by 8 pixels (16.16 fixed point) opposite to the facing direction. */
    u32 front = front_direction_of(object).facing_multiplier;
    u32 xOffset = (0 - front) * (BACK_SHIFT_PIXELS << 16);
    object->XCoord = object->XCoord + xOffset;

    load_object_sprite_sprite_load(OBJECT_SPRITE_LOAD_FLAGS_battleObject_initSpriteAndCollision_80DD970,
                                   OBJECT_SPRITE_CATEGORY_battleObject_initSpriteAndCollision_80DD970,
                                   OBJECT_SPRITE_INDEX_battleObject_initSpriteAndCollision_80DD970,
                                   (ObjectHeader *)object);
    set_sprite_no_shadow((ObjectHeader *)object);
    object->Flags = object->Flags | OBJECT_FLAG_VISIBLE;

    /* The starting animation also depends on the variant. */
    u8 anim = dword_80DDA04[object->Param1];
    object->CurAnim = anim;
    object->CurAnimCopy = anim;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, anim);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    set_sprite_palette(OBJECT_SPRITE_PALETTE_battleObject_initSpriteAndCollision_80DD970, (ObjectHeader *)object);
    set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);

    CollisionData *collision = create_collision_data(object).data;
    if (collision == NULL) {
        release_battle_object_memory(object);
        return;
    }

    u32 frozenSelfFlags = COLLISION_TARGET_TYPE_battleObject_initSpriteAndCollision_80DD970;
    CollisionSetupResult setup = setup_collision_data_reporting_frozen_flags(
        collision, object, object, COLLISION_SELF_TYPE_battleObject_initSpriteAndCollision_80DD970,
        COLLISION_TARGET_TYPE_battleObject_initSpriteAndCollision_80DD970,
        COLLISION_HIT_MODIFIER_battleObject_initSpriteAndCollision_80DD970, &frozenSelfFlags);
    set_collision_status_effect(COLLISION_STATUS_EFFECT_BASE, object);
    set_collision_hit_effect(object, COLLISION_HIT_EFFECT_battleObject_initSpriteAndCollision_80DD970);
    present_collision_data(object);

    object->Timer = object->Param2;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

Next battleObject_initSpriteAndCollision_80DD970(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    init_object_80DD970(G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateTimedCollision_80DDA08 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);

/* Remove the attack's collision region and put the object into the destroy state. */
static void destroy_attack(BattleObject *obj) {
    clear_collision_region_object_clearCollisionRegion(obj);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Per-frame update of a timed attack object: handle its collision and count its timer down.
 * It is destroyed when the battle ends, when the timer runs out, or (Param3 set) when the
 * related object leaves the step-toward action. With Param3 set, the timer also freezes
 * during time stop. The returned record is left zeroed: the outcome is all in the object. */
struct timed_attack_result update_timed_attack_sub_80DDA08(u32 unused_attack_param, BattleObject *obj,
                                                           u32 unused_object_word, u32 unused_collision_word) {
    struct timed_attack_result result = {0};

    remove_collision_data_object_removeCollisionData(obj);
    spawn_collision_effect(obj);

    BattleOverResult battle = check_battle_over();
    if (battle.result != 0) {
        destroy_attack(obj);
        return result;
    }

    CollisionData *collision = obj->CollisionDataPtr;
    if (collision->FlagsFromCollision != 0) {
        clear_collision_region_object_clearCollisionRegion(obj);
    }

    if (obj->Param3 != 0) {
        BattleObject *owner = obj->RelatedObject1Ptr;
        if (owner->CurAction != CUR_ACTION_STEP_TOWARD) {
            destroy_attack(obj);
            return result;
        }
    }

    if (obj->Param3 != 0) {
        if (battle_time_stop_flag() != 0) {
            return result;
        }
    }

    u32 timer = obj->Timer;
    obj->Timer = timer - 1;
    if (timer <= 1) {
        destroy_attack(obj);
        return result;
    }

    present_collision_data(obj);
    return result;
}

Next battleObject_updateTimedCollision_80DDA08(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_lr = LR;
    update_timed_attack_sub_80DDA08(R4, G(BattleObject, R5), R7, R8);
    R4 = saved_r4;
    R6 = saved_r6;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battle_spawnType195Object ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    RAY_HIT_OBJECT_INDEX = 0xC3, /* type-3 object that this function spawns */
};

/* The three values left behind for the caller. */

/* Spawn type-3 object 0xC3 on the given panel as a child of `parent`.
 * The new object takes the parent's alliance and facing.
 * If no object slot is free, the panel coordinates and element are handed back unchanged. */
Type195Regs spawn_type195_object(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams, BattleObject *parent,
                                 u32 damage) {
    SpawnedBattleObject spawned = spawn_type3(RAY_HIT_OBJECT_INDEX, panelY, element, spawnZ, spawnParams);

    if (spawned.object == NULL) {
        return (Type195Regs){panelX, panelY, element};
    }

    BattleObject *object = spawned.object;

    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    object->RelatedObject1Ptr = parent;
    object->DamageAndStaminaDamageCounterDisabler = damage;

    u32 allianceAndFlip = parent->AllianceAndDirectionFlip;
    object->AllianceAndDirectionFlip = allianceAndFlip;

    u32 headerFlags = object->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    object->Flags = headerFlags;

    return (Type195Regs){OBJECT_FLAG_UPDATE_DURING_TIMESTOP, headerFlags, allianceAndFlip};
}

Next battle_spawnType195Object(void) {
    BattleObject *parent = G(BattleObject, R5);
    Type195Regs regs = spawn_type195_object(R0, R1, R2, R3, R4, parent, R6);
    R2 = regs.panel_y_or_header_flags;
    R5 = (u32)(uintptr_t)parent; /* the parent stays the current object */
    RETURN_TO_CALLER();
}
