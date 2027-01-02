/*
 * battle/objects/dustman_attacks.c
 * Attack objects of DustMan, used by the enemy and by the chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x83_80D58B4 ── */
/* the handlers of off_80D58CC (typed functions, called directly) */
void init_battle_sprite_battle_initSprite(BattleObject *object);
void update_object_frame(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void step_paused_sprite(BattleObject *obj);
/* generated wrapper: object_updateSpritePaused calls its typed function step_paused_sprite directly (C values, no guest registers) */
static inline u32 call_object_updateSpritePaused_t3_0x83_80D58B4(BattleObject *obj) {
    step_paused_sprite(obj);
    return (u32)(uintptr_t)obj;
}

/* Per-frame update of battle object type 0x83: run the handler for the
 * current state (init sprite, frame update or destroy), then update the sprite
 * with the paused-aware routine. Returns the object address the sprite update
 * leaves behind. */
static u32 update_t3_object_0x83(BattleObject *obj, BattleObject *obj_addr) {
    /* CurState is a byte offset into the table of word-sized handler pointers */
    u32 state = obj->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_battle_sprite_battle_initSprite(obj);
        break;
    case CUR_STATE_UPDATE:
        update_object_frame(obj);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf738b500) */
        break;
    }
    return call_object_updateSpritePaused_t3_0x83_80D58B4(obj_addr);
}

Next t3_0x83_80D58B4(void) {
    R5 = update_t3_object_0x83(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_initSprite(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_initSprite(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline void call_sprite_load_battle_initSprite(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battle_initSprite(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battle_initSprite(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_battle_initSprite(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battle_initSprite(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battle_initSprite(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_battle_initSprite(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

enum {
    SPRITE_FORWARD_STEP = 0x12 << 16, /* X offset toward the facing direction (16.16 fixed point) */
    SPRITE_LOAD_FLAGS = 0x80,
    SPRITE_CATEGORY_battle_initSprite = 8,
    SPRITE_INDEX_battle_initSprite = 0xA,
    INITIAL_ANIMATION_battle_initSprite = 0x19
};

/* Place a new battle object on its panel, load and set up its sprite,
 * then advance the object to its update state. */
void init_battle_sprite_battle_initSprite(BattleObject *object) {
    u32 x_offset;
    u32 flip;

    call_object_setCoordinatesFromPanels_battle_initSprite(object);
    object->Z16 = 0;

    /* nudge the object toward the side it is facing */
    x_offset = call_object_getFrontDirection_battle_initSprite(object) * SPRITE_FORWARD_STEP;
    object->XCoord = x_offset + object->XCoord;

    call_sprite_load_battle_initSprite(SPRITE_LOAD_FLAGS, SPRITE_CATEGORY_battle_initSprite,
                                       SPRITE_INDEX_battle_initSprite, (ObjectHeader *)object);
    call_sprite_noShadow_battle_initSprite((ObjectHeader *)object);
    object->Flags = object->Flags | OBJECT_FLAG_VISIBLE;

    object->CurAnim = INITIAL_ANIMATION_battle_initSprite;
    object->CurAnimCopy = INITIAL_ANIMATION_battle_initSprite;
    call_sprite_setAnimation_battle_initSprite(INITIAL_ANIMATION_battle_initSprite, (ObjectHeader *)object);
    call_sprite_loadAnimationData_battle_initSprite((ObjectHeader *)object);
    call_sprite_setPalette_battle_initSprite(0, (ObjectHeader *)object);

    flip = call_object_getFlip_battle_initSprite(object);
    call_sprite_setFlip_battle_initSprite(flip, (uintptr_t)object);

    /* also resets the action, phase and phase-initialized bytes */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battle_initSprite(r5 = battle object) */
Next battle_initSprite(void) {
    init_battle_sprite_battle_initSprite(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_frameUpdate ── */
/* CurAction of this object is a byte offset into its two-entry action handler table. */
enum {
    ACTION_FLIGHT = 0,
    ACTION_LANDING_IMPACT = 4,
};

BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
void update_flight(BattleObject *object);
void update_landing_impact(BattleObject *object);

/* Per-frame update of a battle object: once the battle is over the object is marked for
 * destruction. Otherwise, unless time is stopped, the handler for its current action runs. */
void update_object_frame(BattleObject *object) {
    /* a nonzero battle-over check destroys the object */
    if (check_battle_over().result != 0) {
        object->CurState = CUR_STATE_DESTROY;
        return;
    }

    /* the object is frozen while time is stopped */
    if (battle_time_stop_flag() != 0) {
        return;
    }

    switch (object->CurAction) {
    case ACTION_FLIGHT:
        update_flight(object);
        break;
    case ACTION_LANDING_IMPACT:
        update_landing_impact(object);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
}

/* object_frameUpdate: the battle object is passed in R5 */
Next object_frameUpdate(void) {
    update_object_frame(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectUpdateFlight ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_velocity_toward_panel(BattleObject *object);
/* generated wrapper: object_setVelocityTowardPanel calls its typed function set_velocity_toward_panel directly (C values, no guest registers) */
static inline void call_object_setVelocityTowardPanel(BattleObject *object) {
    set_velocity_toward_panel(object);
}

u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_battle_objectUpdateFlight(BattleObject *obj) {
    set_panels_from_object(obj);
}

enum {
    FLIGHT_PHASE_MOVING = 4, /* CurPhase once the velocity has been set */
    FLIGHT_DONE_ACTION = 4   /* CurAction to switch to when the flight ends */
};

/* Move a battle object in flight toward its target panel for one frame.
 * The first frame sets the velocity. Each frame counts the timer down, and
 * when it runs out the object moves on to its next action. */
void update_flight(BattleObject *object) {
    if (object->CurPhase == 0) {
        object->CurPhase = FLIGHT_PHASE_MOVING;
        call_object_setVelocityTowardPanel(object);
    }

    s32 timeLeft = object->Timer - 1;
    object->Timer = timeLeft;

    if (timeLeft > 0) {
        /* advance the position, then work out which panel it is over */
        object->XCoord = object->XVelocity + object->XCoord;
        object->YCoord = object->YVelocity + object->YCoord;
        call_object_setPanelsFromCoordinates_battle_objectUpdateFlight(object);
    } else {
        object->CurAction = FLIGHT_DONE_ACTION;
        object->CurPhase = 0;
    }
}

/* battle_objectUpdateFlight(r5 = battle object) */
Next battle_objectUpdateFlight(void) {
    update_flight(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_landingImpactState ── */
void spawn_landing_impact_region(BattleObject *object);
u32 check_current_panel_solid(BattleObject *obj);
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
CrackPanelResult crack_panel_object_crackPanel(u32 x, u32 y);

enum {
    LANDING_IMPACT_ANIM = 0x1A,
    LANDING_IMPACT_DURATION = 0x1E, /* frames the state lasts */
    LANDING_IMPACT_HIT_TIME = 0x19, /* timer value on which the impact lands */
    LANDING_IMPACT_SHAKE_STRENGTH = 2,
    LANDING_IMPACT_SHAKE_FRAMES = 0x14,
    LANDING_IMPACT_SOUND = 0xC0
};

/* Landing impact state of a battle object: play the landing animation, then
 * five frames in, hit the region and, if the object is on a solid panel, shake
 * the screen, play the thud and crack the panel. Destroys the object when the
 * timer runs out. */
void update_landing_impact(BattleObject *object) {
    if (object->PhaseInitialized == 0) {
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        object->CurAnim = LANDING_IMPACT_ANIM;
        object->Timer = LANDING_IMPACT_DURATION;
        return;
    }

    s32 timer = object->Timer - 1;
    object->Timer = timer;

    if (timer != LANDING_IMPACT_HIT_TIME) {
        if (timer <= 0) {
            object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        }
        return;
    }

    spawn_landing_impact_region(object);
    if (check_current_panel_solid(object) == 0) {
        return;
    }

    /* the sound call's second argument is what the camera shake call returns */
    u32 sound_param = camera_initShakeEffect(LANDING_IMPACT_SHAKE_STRENGTH, LANDING_IMPACT_SHAKE_FRAMES);
    play_sound_effect(LANDING_IMPACT_SOUND, sound_param);

    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    crack_panel_object_crackPanel(panel_x, panel_y);
}

/* object_landingImpactState(r5 = battle object) */
Next object_landingImpactState(void) {
    update_landing_impact(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnType3AsType83 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

#define SPAWN_AS_TYPE83_INDEX 0x83

/* Spawn type-3 object #0x83 for `parent`, placed on the given panel with the
 * given element and damage word, facing the same way and on the same side as its parent.
 * Returns the parent, so the caller's current object pointer is kept. */
u32 spawn_type3_as_type83(u32 panelX, u32 panelY, u32 element, u32 z, u32 spawnParams, BattleObject *parent,
                          u32 damage) {
    /* The spawn routine's coordinates receive the panel Y, the element and the extra value, in that order. */
    SpawnedBattleObject spawned = spawn_type3(SPAWN_AS_TYPE83_INDEX, panelY, element, z, spawnParams);

    if (spawned.object != NULL) { /* 0 means no free object slot */
        BattleObject *object = spawned.object;

        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->RelatedObject1Ptr = parent;
        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    }
    return (uintptr_t)parent;
}

/* battle_spawnType3AsType83(r0 = panel X, r1 = panel Y, r2 = element, r3, r4 = spawn args,
 * r5 = parent object, r6 = damage word) -> r5 = parent */
Next battle_spawnType3AsType83(void) {
    R5 = spawn_type3_as_type83(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── object_setVelocityTowardPanel ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);

/* +1 if the target lies ahead of the current coordinate, otherwise -1. */
static u32 direction_toward(u32 current, u32 target) {
    if ((s32)current < (s32)target) {
        return 1;
    }
    return -1;
}

static u32 distance_between(u32 current, u32 target) {
    u32 delta = current - target;
    if ((s32)delta < 0) {
        delta = 0 - delta;
    }
    return delta;
}

/* Aim the object at panel (Param2, Param3): set its X/Y velocity and set Timer to
 * the number of frames the trip takes. Param1 selects the speed. */
void set_velocity_toward_panel(BattleObject *object) {
    PanelPos_object_getCoordinatesForPanels target = panel_to_screen_coords(object->Param2, object->Param3);
    u32 speed = byte_80D5A8C[object->Param1];

    if (object->PanelX != object->Param2) {
        /* Different column: move at full speed in X, and pace Y to arrive at the same time. */
        u32 x_direction = direction_toward(object->XCoord, target.x);
        object->XVelocity = x_direction * speed;

        u32 x_distance = distance_between(object->XCoord, target.x);
        object->Timer = bios_divide(x_distance, speed).quotient;

        u32 y = object->YCoord;
        u32 y_direction = direction_toward(y, target.y);
        u32 y_distance = distance_between(y, target.y);
        u32 y_speed = bios_divide(y_distance, object->Timer).quotient;
        object->YVelocity = y_speed * y_direction;
    } else {
        /* Same column: move straight along Y at full speed. */
        object->XVelocity = 0;

        u32 y_direction = direction_toward(object->YCoord, target.y);
        object->YVelocity = y_direction * speed;

        u32 y_distance = distance_between(object->YCoord, target.y);
        object->Timer = bios_divide(y_distance, speed).quotient;
    }
}

/* object_setVelocityTowardPanel(r5 = battle object) */
Next object_setVelocityTowardPanel(void) {
    set_velocity_toward_panel(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_landingImpactSpawnRegion ── */
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

/* Collision settings used for the landing impact's hit region */
#define LANDING_IMPACT_REGION_PARAMS 0x15050A01
#define LANDING_IMPACT_REGION_FLAGS  3

/* Spawn the collision region for an object's landing impact on the panel it
 * occupies, using the object's element. The region also takes the object's
 * damage word and the landing impact flags, which the adapter hands over.
 * Returns the object, which the spawn leaves in place. */
void spawn_landing_impact_region(BattleObject *object) {
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    u32 element = object->Element;

    spawn_collision_region_impl(panel_x, panel_y, element, 0, LANDING_IMPACT_REGION_PARAMS, object,
                                object->DamageAndStaminaDamageCounterDisabler, LANDING_IMPACT_REGION_FLAGS);
}

/* object_landingImpactSpawnRegion(r5 = object) */
Next object_landingImpactSpawnRegion(void) {
    spawn_landing_impact_region(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t3_0x84_80D5ABC ── */
/* the handlers of off_80D5AD4 (typed functions, called directly) */
void spawn_moving_projectile(BattleObject *obj);
void object_collision_update(BattleObject *self);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void step_paused_sprite(BattleObject *obj);
/* generated wrapper: object_updateSpritePaused calls its typed function step_paused_sprite directly (C values, no guest registers) */
static inline u32 call_object_updateSpritePaused_t3_0x84_80D5ABC(BattleObject *obj) {
    step_paused_sprite(obj);
    return (u32)(uintptr_t)obj;
}

/* Per-frame update of a moving projectile object (type 3, #0x84).
 * object_addr is the same object as a guest address, for the sprite update call.
 * Returns the object address as the sprite update leaves it. */
static u32 update_moving_projectile_t3_0x84_80D5ABC(BattleObject *object, BattleObject *object_addr) {
    /* CurState is already a byte offset into the handler table (0, 4, 8). */
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        spawn_moving_projectile(object);
        break;
    case CUR_STATE_UPDATE:
        object_collision_update(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf738b500) */
        break;
    }
    return call_object_updateSpritePaused_t3_0x84_80D5ABC(object_addr);
}

/* t3_0x84_80D5ABC(r5 = battle object) -> r5 */
Next t3_0x84_80D5ABC(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    R5 = update_moving_projectile_t3_0x84_80D5ABC(G(BattleObject, R5), G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_spawnMovingProjectile_80D5AE0 ── */
u32 present_collision_data(BattleObject *battle_object);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
FrontDirection front_direction_of(BattleObject *obj);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 distance_to_target_column(BattleObject *object);

enum {
    PROJECTILE_HEIGHT = 25,
    SPAWN_AHEAD_PIXELS = 15,
    PROJECTILE_SPRITE_LOAD_FLAGS = 0x80,
    PROJECTILE_SPRITE_CATEGORY_battle_spawnMovingProjectile_80D5AE0 = 0xC,
    PROJECTILE_SPRITE_INDEX_battle_spawnMovingProjectile_80D5AE0 = 0x33,
    PROJECTILE_SELF_COLLISION_TYPE = 6,
    PROJECTILE_TARGET_COLLISION_TYPE = 5,
    PROJECTILE_HIT_MODIFIER = 1,
    PROJECTILE_HIT_EFFECT_battle_spawnMovingProjectile_80D5AE0 = 6
};

/* Set up a newly spawned projectile that flies horizontally across the field:
 * place it just ahead of its panel, load its sprite and collision, and give it
 * a forward velocity and a timer. If no collision data can be allocated, the
 * object is freed instead. */
void spawn_moving_projectile(BattleObject *obj) {
    set_coordinates_from_panels(obj);
    obj->Z16 = PROJECTILE_HEIGHT;

    /* Start some pixels (16.16 fixed point) in front of the panel centre. */
    u32 spawn_direction = front_direction_of(obj).facing_multiplier;
    u32 x_offset = (spawn_direction << 16) * SPAWN_AHEAD_PIXELS;
    obj->XCoord = obj->XCoord + x_offset;

    load_object_sprite_sprite_load(PROJECTILE_SPRITE_LOAD_FLAGS,
                                   PROJECTILE_SPRITE_CATEGORY_battle_spawnMovingProjectile_80D5AE0,
                                   PROJECTILE_SPRITE_INDEX_battle_spawnMovingProjectile_80D5AE0, (ObjectHeader *)obj);
    set_sprite_shadow_flags((ObjectHeader *)obj);
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, 0);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_palette(obj->Alliance ^ 1, (ObjectHeader *)obj);
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    CollisionData *collision = create_collision_data(obj).data;
    if (collision == NULL) {
        release_battle_object_memory(obj);
        return;
    }

    setup_collision_data(collision, obj, obj, PROJECTILE_SELF_COLLISION_TYPE, PROJECTILE_TARGET_COLLISION_TYPE,
                         PROJECTILE_HIT_MODIFIER);
    set_collision_hit_effect(obj, PROJECTILE_HIT_EFFECT_battle_spawnMovingProjectile_80D5AE0);
    present_collision_data(obj);

    /* Param1 selects the speed; the sign follows the facing direction. */
    u32 direction = front_direction_of(obj).facing_multiplier;
    u32 speed = byte_80D5B74[obj->Param1];
    obj->ExtraWord60 = speed;
    obj->XVelocity = direction * speed;

    obj->Timer = distance_to_target_column(obj);

    /* Writes state, action, phase and phase-initialized in one word. */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battle_spawnMovingProjectile_80D5AE0(r5 = battle object, r8) */
Next battle_spawnMovingProjectile_80D5AE0(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    spawn_moving_projectile(G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── object_collisionUpdate ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
CollisionPanelsResult apply_x_velocity_and_expire(BattleObject *obj, u32 *regionValue);

enum {
    ACTION_SLIDE_AND_EXPIRE = 0, /* byte offset into the action handler table */
    TIME_STOP_COLLISION_FLAGS_object_collisionUpdate = 4
};

/* Per-frame collision update for a battle object: drop last frame's collision data,
 * spawn any hit effect, then either run the object's action and present its
 * collision data again, or destroy the object if the battle-over check says so. */
void object_collision_update(BattleObject *self) {
    remove_collision_data_object_removeCollisionData(self);
    spawn_collision_effect(self);

    if (check_battle_over().result != 0) {
        clear_collision_region_object_clearCollisionRegion(self);
        self->CurState = CUR_STATE_DESTROY;
        return;
    }

    if (self->CollisionDataPtr->FlagsFromCollision != 0) {
        clear_collision_region_object_clearCollisionRegion(self);
    }

    /* The object's action is frozen during time stop. */
    u32 collisionFlags = TIME_STOP_COLLISION_FLAGS_object_collisionUpdate;
    if (battle_time_stop_flag() == 0) {
        u32 curAction = self->CurAction;
        /* The handler's table word is the starting value that the handler may replace. */
        collisionFlags = off_80D5BC8[curAction / sizeof(*off_80D5BC8)];
        switch (curAction) {
        case ACTION_SLIDE_AND_EXPIRE:
            apply_x_velocity_and_expire(self, &collisionFlags);
            break;
        default: /* past the end of the table: out of domain */
            break;
        }
    }

    present_collision_data(self);
}

/* object_collisionUpdate(r5 = battle object) */
Next object_collisionUpdate(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    object_collision_update(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_applyXVelocityAndExpire ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_object_applyXVelocityAndExpire(BattleObject *obj) {
    set_panels_from_object(obj);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

enum {
    MOVING_COLLISION_REGION = 1 /* region set again on entering a new column */
};

/* Move the object horizontally by its X velocity, refresh its panel position and
 * collision, and count down its lifetime. When the timer runs out, remove its
 * collision region and switch the object to the destroy state.
 * regionValue receives what a region change leaves behind for the caller: the
 * collision data value after setting the region, 0 after clearing it. It is not
 * written when the region is left alone. */
CollisionPanelsResult apply_x_velocity_and_expire(BattleObject *obj, u32 *regionValue) {
    u8 previousPanelX = obj->PanelX;

    u32 newX = obj->XVelocity + obj->XCoord;
    obj->XCoord = newX;
    call_object_setPanelsFromCoordinates_object_applyXVelocityAndExpire(obj);
    CollisionPanelsResult panels = update_collision_panels_object_updateCollisionPanels(obj);
    *regionValue = panels.delta_y;

    s32 timeLeft = obj->Timer - 1;
    obj->Timer = timeLeft;

    if (timeLeft <= 0) {
        clear_collision_region_object_clearCollisionRegion(obj);
        *regionValue = 0;
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    } else if (obj->PanelX != previousPanelX) {
        /* Entered a new column: set up the collision region again */
        *regionValue = set_collision_region_object_setCollisionRegion(obj, MOVING_COLLISION_REGION);
    }

    return panels;
}

/* object_applyXVelocityAndExpire(r5 = battle object) -> r1 */
Next object_applyXVelocityAndExpire(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    CollisionPanelsResult panels = apply_x_velocity_and_expire(G(BattleObject, R5), &R1);
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnType3Obj84AtPanel_80D5C00 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    CHILD_OBJECT_TYPE3_INDEX_battleObject_spawnType3Obj84AtPanel_80D5C00 = 0x84,
    CHILD_OBJECT_SPAWN_FLAG = 0x10 /* bit set in the new object's header flags */
};

/* The three values handed back to the caller: the panel and element it asked
 * for, or, after a successful spawn, the last values used to set up the child. */
/* Spawn type-3 object 0x84 at the given panel with the given element, copying
 * the damage and the parent's alliance and direction flip into it. If no object
 * slot is free, nothing is written. */
ChildSpawnValues80D5C00 spawn_child_object_80D5C00(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                                   BattleObject *parent, u32 damage) {
    BattleObject *child = spawn_type3(CHILD_OBJECT_TYPE3_INDEX_battleObject_spawnType3Obj84AtPanel_80D5C00, panelY,
                                      element, spawnZ, spawnParams)
                              .object;
    ChildSpawnValues80D5C00 values = {panelX, panelY, element};

    if (child != NULL) {
        u32 alliance, flags;

        child->PanelX = panelX;
        child->PanelY = panelY;
        child->Element = element;
        child->DamageAndStaminaDamageCounterDisabler = damage;

        /* alliance and direction flip, copied together */
        alliance = parent->AllianceAndDirectionFlip;
        child->AllianceAndDirectionFlip = alliance;

        flags = child->Flags | CHILD_OBJECT_SPAWN_FLAG;
        child->Flags = flags;

        values.panelXOrFlagBit = CHILD_OBJECT_SPAWN_FLAG;
        values.panelYOrFlags = flags;
        values.elementOrAlliance = alliance;
    }
    return values;
}

/* battleObject_spawnType3Obj84AtPanel_80D5C00(r0 = panel X, r1 = panel Y, r2 = element, r3, r4, r5 = parent object,
 * r6 = damage) -> r1, r2, r3, r5 (r7 is left as object_spawnType3 sets it) */
Next battleObject_spawnType3Obj84AtPanel_80D5C00(void) {
    u32 parent = R5;
    ChildSpawnValues80D5C00 values = spawn_child_object_80D5C00(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R1 = values.panelXOrFlagBit;
    R2 = values.panelYOrFlags;
    R3 = values.elementOrAlliance;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battle_calcDistanceToTargetColumn ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);

enum {
    ALLIANCE_0_TARGET_COLUMN = 7,
    OTHER_ALLIANCE_TARGET_COLUMN = 0,
};

/* Horizontal distance from the object to the target column on its own row,
 * divided by the value in the object's ExtraVars (e.g. a speed or frame count).
 * The target is column 7 for alliance 0, and column 0 for the other side. */
u32 distance_to_target_column(BattleObject *object) {
    u32 target_column = ALLIANCE_0_TARGET_COLUMN;
    if (object->Alliance != 0) {
        target_column = OTHER_ALLIANCE_TARGET_COLUMN;
    }

    u32 panel_y = object->PanelY;
    u32 target_x = panel_to_screen_coords(target_column, panel_y).x;

    s32 distance = target_x - object->XCoord;
    if (distance < 0) {
        distance = 0u - distance;
    }

    return bios_divide(distance, object->ExtraWord60).quotient;
}

/* battle_calcDistanceToTargetColumn(r5 = battle object) -> r0 */
Next battle_calcDistanceToTargetColumn(void) {
    R0 = distance_to_target_column(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t3_0xb0_80DB6A4 ── */
u32 init_object_appearance(BattleObject *obj);
void update_falling_object_sub_80DB726(BattleObject *obj);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
void step_paused_sprite(BattleObject *obj);
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);

/* Per-frame update of a battle object: run the handler for its current state
 * (init appearance, falling update, or destroy), then update its sprite.
 * Param1 selects the sprite update: 0 = pause-aware, otherwise timestop-aware. */
static void update_object_t3_0xb0_80DB6A4(BattleObject *obj) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        init_object_appearance(obj);
        break;
    case CUR_STATE_UPDATE: /* state fall and shatter */
        update_falling_object_sub_80DB726(obj);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default:
        break; /* past the handler table: out of domain */
    }

    if (obj->Param1 == 0) {
        /* the leftover values and flags only shape scratch results, which nothing here reads */
        step_paused_sprite(obj);
    } else {
        update_sprite_timestop_object_updateSpriteTimestop((ObjectHeader *)obj, (ObjectHeader *)obj, obj);
    }
}

/* t3_0xb0_80DB6A4(r5 = battle object) -> r5 */
Next t3_0xb0_80DB6A4(void) {
    u32 object = R5;
    update_object_t3_0xb0_80DB6A4(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_initAppearance ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
FrontDirection front_direction_of(BattleObject *obj);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);

enum {
    APPEARANCE_SPRITE_LOAD_MODE = 0x80,
    APPEARANCE_SPRITE_CATEGORY = 8,
    APPEARANCE_SPRITE_INDEX = 0xA,
    APPEARANCE_ANIMATION = 0x19,
};

/* How far the object is shifted from its panel centre, toward the side it faces. */
#define APPEARANCE_FRONT_OFFSET_X (0x12u << 16)

/* Place a battle object on its panel, load and set up its sprite, and move it
 * to the update state. Returns the object pointer. */
u32 init_object_appearance(BattleObject *obj) {
    u32 front;

    /* Stand on the ground, slightly in front of the panel centre. */
    set_coordinates_from_panels(obj);
    obj->Z16 = 0;
    front = front_direction_of(obj).facing_multiplier;
    obj->XCoord += front * APPEARANCE_FRONT_OFFSET_X;

    load_object_sprite_sprite_load(APPEARANCE_SPRITE_LOAD_MODE, APPEARANCE_SPRITE_CATEGORY, APPEARANCE_SPRITE_INDEX,
                                   (ObjectHeader *)obj);
    set_sprite_shadow_flags((ObjectHeader *)obj);
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* Start the animation, with the default palette and the object's facing. */
    obj->CurAnim = APPEARANCE_ANIMATION;
    obj->CurAnimCopy = APPEARANCE_ANIMATION;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, APPEARANCE_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_palette(0, (ObjectHeader *)obj);
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    /* Also resets the action, phase and phase-initialized bytes. */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    return (uintptr_t)obj;
}

/* object_initAppearance(r5 = battle object) -> r5 */
Next object_initAppearance(void) {
    R5 = init_object_appearance(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_tickFallingShatterAction_80DB726 ── */
/* the handlers of off_80DB754 (typed functions, called directly) */
void step_move_to_panel(BattleObject *obj);
void obj_fall_and_shatter(BattleObject *obj);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleOverResult check_battle_over(void);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline u32 call_battle_isBattleOver_sub_80DB726(void) {
    return check_battle_over().result;
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_sub_80DB726(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

/* Selectors of off_80DB754 (a byte offset; the ROM words, in order: 0x080db75d, 0x080db7b3). */
enum {
    RUN_BATTLE_STEP_MOVE_TO_PANEL = 0,
    RUN_BATTLE_OBJ_FALL_AND_SHATTER = 4,
};

/* Per-frame update of a battle object that steps to a panel, then falls and shatters.
 * It is destroyed once the battle is over. During time stop it only acts if Param1 is nonzero. */
void update_falling_object_sub_80DB726(BattleObject *obj) {
    if (call_battle_isBattleOver_sub_80DB726() != 0) {
        obj->CurState = CUR_STATE_DESTROY;
        return;
    }

    /* isTimeStop leaves Z clear while time is stopped */
    if (obj->Param1 == 0 && !call_battle_isTimeStop_sub_80DB726()) {
        return;
    }

    /* CurAction is a byte offset into the table:
     * battle_stepMoveToPanel, battle_objFallAndShatter */
    u32 action = obj->CurAction;
    switch (action) {
    case RUN_BATTLE_STEP_MOVE_TO_PANEL:
        step_move_to_panel(obj);
        break;
    case RUN_BATTLE_OBJ_FALL_AND_SHATTER:
        obj_fall_and_shatter(obj);
        break;
    default: /* out of domain: byte offset 8 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x7aa8b500) */
        break;
    }
}

/* battleObject_tickFallingShatterAction_80DB726(r5 = battle object) */
Next battleObject_tickFallingShatterAction_80DB726(void) {
    update_falling_object_sub_80DB726(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stepMoveToPanel ── */
void begin_front_charge(BattleObject *object);
u32 object_on_panel_with_alliance_flag(BattleObject *object);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
bool is_value_in_range_inclusive(s32 boundA, s32 boundB, s32 value);
u32 set_panels_from_object(BattleObject *obj);

enum {
    MOVE_DONE_ACTION = 4, /* CurAction the object takes once the move is over */
    MOVE_PHASE_MOVING = 4 /* CurPhase while the object is sliding */
};

/* Leave the move: switch to the follow-up action, starting at its first phase. */
static void end_move_to_panel(BattleObject *obj) {
    obj->CurAction = MOVE_DONE_ACTION;
    obj->CurPhase = 0;
}

/* One frame of a front charge: slide the object along X until its timer runs out,
 * or until it reaches the center of a panel flagged for its alliance. */
void step_move_to_panel(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        /* first frame: start the charge, unless already on such a panel */
        obj->CurPhase = MOVE_PHASE_MOVING;
        begin_front_charge(obj);

        if (object_on_panel_with_alliance_flag(obj) != 0) {
            end_move_to_panel(obj);
            return;
        }
    }

    u32 timer = obj->Timer;
    obj->Timer = timer - 1;
    if (timer <= 1) {
        end_move_to_panel(obj);
        return;
    }

    u32 centerX = panel_to_screen_coords(obj->PanelX, obj->PanelY).x;

    u32 velocityX = obj->XVelocity;
    u32 oldX = obj->XCoord;
    u32 newX = velocityX + oldX;
    obj->XCoord = newX;

    /* did this step reach the current panel's center (not counting starting on it)? */
    if (centerX != oldX && is_value_in_range_inclusive(newX, oldX, centerX) &&
        object_on_panel_with_alliance_flag(obj) != 0) {
        end_move_to_panel(obj);
        return;
    }

    /* keep moving: update the panel position from the new coordinates */
    set_panels_from_object(obj);
}

/* battle_stepMoveToPanel(r5 = battle object) */
Next battle_stepMoveToPanel(void) {
    step_move_to_panel(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objFallAndShatter ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 solid;
} call_object_isCurrentPanelSolid_result_battle_objFallAndShatter;
u32 check_current_panel_solid(BattleObject *obj);
/* generated wrapper: object_isCurrentPanelSolid calls its typed function check_current_panel_solid directly (C values, no guest registers) */
static inline call_object_isCurrentPanelSolid_result_battle_objFallAndShatter
call_object_isCurrentPanelSolid_battle_objFallAndShatter(BattleObject *r5) {
    u32 result = check_current_panel_solid(r5);
    return (call_object_isCurrentPanelSolid_result_battle_objFallAndShatter){result};
}

void spawn_timeless_collision_region(BattleObject *object, BattleObject *object_addr);
u32 camera_initShakeEffect(u16 magnitude, u16 duration);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
CrackPanelResult crack_panel_object_crackPanel(u32 x, u32 y);

enum {
    FALL_ANIM = 0x1A,
    FALL_FRAMES_battle_objFallAndShatter = 0x1E,
    IMPACT_TIMER = 0x19,
    SHAKE_STRENGTH = 2,
    SHAKE_FRAMES = 0x14,
    SOUND_SHATTER = 0xC0
};

/* Falling object that shatters on landing: starts the fall animation, cracks the panel
 * it lands on when the timer reaches the impact frame, and is destroyed once the timer runs out. */
void obj_fall_and_shatter(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        obj->CurAnim = FALL_ANIM;
        obj->Timer = FALL_FRAMES_battle_objFallAndShatter;
        return;
    }

    /* signed, so a timer that was already 0 counts as expired */
    s32 timer = obj->Timer - 1;
    obj->Timer = timer;

    if (timer == IMPACT_TIMER) {
        spawn_timeless_collision_region(obj, obj);

        /* no impact effects over a hole */
        if (call_object_isCurrentPanelSolid_battle_objFallAndShatter(obj).solid == 0) {
            return;
        }

        u32 sound_param = camera_initShakeEffect(SHAKE_STRENGTH, SHAKE_FRAMES);
        play_sound_effect(SOUND_SHATTER, sound_param);
        crack_panel_object_crackPanel(obj->PanelX, obj->PanelY);
    } else if (timer <= 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

/* battle_objFallAndShatter(r5 = battle object) */
Next battle_objFallAndShatter(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    obj_fall_and_shatter(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_spawnLinkedCopy ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Object type-3 index of the linked copy, and the header flag set on it. */
enum { LINKED_COPY_OBJECT_INDEX = 0xB0, LINKED_COPY_HEADER_FLAG = 0x10 };

/* Spawn a type-3 object linked to `parent`, placed on the given panel with the
 * given element and damage word, sharing the parent's alliance and facing.
 * The spawn height and parameters are passed on to the object spawner. */
LinkedCopyResult spawn_linked_copy(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                   BattleObject *parent, u32 damage) {
    /* The result is, in order: the panel column, the element and the parent's
     * address. The first two are replaced when a copy is set up. */
    LinkedCopyResult result = {panel_x, element, (uintptr_t)parent};
    SpawnedBattleObject spawned = spawn_type3(LINKED_COPY_OBJECT_INDEX, panel_y, element, spawn_z, spawn_params);

    if (spawned.object != NULL) {
        BattleObject *copy = spawned.object;
        u32 alliance_and_flip;

        copy->PanelX = panel_x;
        copy->PanelY = panel_y;
        copy->Element = element;
        copy->RelatedObject1Ptr = parent;
        copy->DamageAndStaminaDamageCounterDisabler = damage;

        alliance_and_flip = parent->AllianceAndDirectionFlip;
        copy->AllianceAndDirectionFlip = alliance_and_flip;

        copy->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

        result = (LinkedCopyResult){LINKED_COPY_HEADER_FLAG, alliance_and_flip, (uintptr_t)parent};
    }
    return result;
}

/* object_spawnLinkedCopy(r0 = panel x, r1 = panel y, r2 = element, r3, r4 = spawn args,
 * r5 = parent object, r6 = damage word) */
Next object_spawnLinkedCopy(void) {
    LinkedCopyResult result = spawn_linked_copy(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R1 = result.panel_x_or_header_flag;
    R3 = result.element_or_facing;
    R5 = result.parent;
    RETURN_TO_CALLER();
}

/* ── battle_beginFrontCharge ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);

/* Horizontal speed of a front charge: 6 pixels per frame, in 16.16 fixed point. */
#define FRONT_CHARGE_SPEED 0x60000

enum { FIRST_PANEL_COLUMN_battle_beginFrontCharge = 1, LAST_PANEL_COLUMN_battle_beginFrontCharge = 6 };

/* Start a charge towards the far end of the row: set the object's X velocity in
 * the direction it faces, and set its timer to the number of frames it takes to
 * reach the last column. If it already stands there, it does not move. */
void begin_front_charge(BattleObject *object) {
    u32 direction = front_direction_of(object).facing_multiplier;
    object->XVelocity = direction * FRONT_CHARGE_SPEED;

    /* Alliance 0 charges to the last column, the other side to the first. */
    u32 targetPanelX =
        object->Alliance == 0 ? LAST_PANEL_COLUMN_battle_beginFrontCharge : FIRST_PANEL_COLUMN_battle_beginFrontCharge;

    if (targetPanelX == object->PanelX) {
        object->XVelocity = 0;
        object->Timer = 0;
        return;
    }

    /* Only the X coordinate of the target panel matters, so any row will do. */
    u32 targetX = panel_to_screen_coords(targetPanelX, 1).x;
    s32 distance = targetX - object->XCoord;
    if (distance < 0) {
        distance = -distance;
    }

    object->Timer = bios_divide(distance, FRONT_CHARGE_SPEED).quotient;
}

/* battle_beginFrontCharge(r5 = battle object) */
Next battle_beginFrontCharge(void) {
    begin_front_charge(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_onPanelWithAllianceFlag ── */
u32 get_panel_parameters(u32 object, u32 extra);

/* Test whether the panel under a battle object has any of the panel flags
 * that apply to the object's alliance.
 * Returns 1 if it does, else 0. */
u32 object_on_panel_with_alliance_flag(BattleObject *object) {
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    u32 panel_flags = get_panel_parameters(panel_x, panel_y);

    /* one flag mask per alliance */
    u32 alliance = object->Alliance;
    /* ROM table of panel flag masks, indexed by alliance */
    u32 alliance_mask = byte_80DB888[alliance];

    return (panel_flags & alliance_mask) != 0;
}

/* object_onPanelWithAllianceFlag(r5 = battle object) -> r0 */
Next object_onPanelWithAllianceFlag(void) {
    R0 = object_on_panel_with_alliance_flag(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnTimelessCollisionRegion ── */
DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

/* Hit parameters this region is always spawned with. */
#define TIMELESS_REGION_PARAMS 0x15050A01
#define TIMELESS_REGION_FLAGS  3

/* Spawn a collision region on the object's panel, using its element and damage.
 * A nonzero Param1 selects the dimming variant of the region. */
void spawn_timeless_collision_region(BattleObject *object, BattleObject *object_addr) {
    u8 useDimmingRegion = object->Param1;
    u8 panelX = object->PanelX;
    u8 panelY = object->PanelY;
    u8 element = object->Element;
    u32 damage = object->DamageAndStaminaDamageCounterDisabler;

    if (useDimmingRegion) {
        spawn_dimming_region(panelX, panelY, element, 0, TIMELESS_REGION_PARAMS, object_addr, damage,
                             TIMELESS_REGION_FLAGS);
    } else {
        spawn_collision_region_impl(panelX, panelY, element, 0, TIMELESS_REGION_PARAMS, object, damage,
                                    TIMELESS_REGION_FLAGS);
    }
}

/* battle_spawnTimelessCollisionRegion(battle object) -> battle object */
Next battle_spawnTimelessCollisionRegion(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    spawn_timeless_collision_region(G(BattleObject, R5), G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── t3_0xb3_80DBB40 ── */
void init_arm_position_object(BattleObject *obj, ArmPositionValues arm);
ArmPositionValues find_arm_position(BattleObject *obj, u32 unchanged_shadow_setting);
void run_collision_step(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow);

/* Per-frame update of an object at the arm of its owner: run the handler of its current state, then advance the
 * sprite (not during time stop). The arm position takes over the shadow setting of the caller. */
static void update_object_state_t3_0xb3_80DBB40(BattleObject *object, u32 shadow_setting) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_arm_position_object(object, find_arm_position(object, shadow_setting));
        break;
    case CUR_STATE_UPDATE:
        run_collision_step(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* past the handler table */
        break;
    }
    ObjectHeader *header = (ObjectHeader *)object;
    advance_sprite_timestop(header, header, object, 0, 0, false, false);
}

/* t3_0xb3_80DBB40(r5 = battle object) */
Next t3_0xb3_80DBB40(void) {
    u32 saved_r4 = R4;
    update_object_state_t3_0xb3_80DBB40(G(BattleObject, R5), R4);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_initArmPositionObject ── */
ArmPositionValues lookup_arm_position(u32 arm_id, u32 unchanged_unk_04);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void set_sprite_cur_frame_flag(ObjectHeader *object);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void set_coordinates_from_panels(BattleObject *battleObject);
FrontDirection front_direction_of(BattleObject *obj);
CollisionAlloc create_collision_data(BattleObject *object);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 present_collision_data(BattleObject *battle_object);
UnscalableResult release_battle_object_memory(BattleObject *obj);

enum {
    ARM_NOT_FOUND = 0xFF, /* lookup result for an arm id without a sprite */
    ARM_SPRITE_LOAD_FLAGS_battle_initArmPositionObject = 0x80,
    ARM_ID_CUR_FRAME_FIRST = 0xD8, /* these two arms set the frame flag instead of flipping */
    ARM_ID_CUR_FRAME_SECOND = 0xD9,
    ARM_FRONT_OFFSET_X = 0x12 << 16, /* 0x12 pixels in 16.16 fixed point */
    ARM_HEIGHT_Z = 0x10,             /* Z16 of a placed arm; not a dash step here */
    ARM_COLLISION_SELF_TYPE = 6,
    ARM_COLLISION_TARGET_TYPE = 5,
    ARM_COLLISION_HIT_MODIFIER = 3,
    ARM_HIT_EFFECT = 0xA
};

/* Look up the sprite, animation, palette and shadow setting of this object's arm. */
ArmPositionValues find_arm_position(BattleObject *obj, u32 unchanged_shadow_setting) {
    return lookup_arm_position(obj->ExtraWord60, unchanged_shadow_setting);
}

/* battle_initArmPositionObject (080DBB64): set up an arm-position object from
 * its looked-up arm record. If there is no such arm or no collision data can be
 * created, the object's memory is freed instead.
 *
 * Not reproduced: the original's 0x14-byte stack scratch buffer (its values are
 * just held in the record here). */
void init_arm_position_object(BattleObject *obj, ArmPositionValues arm) {
    ObjectHeader *header = (ObjectHeader *)obj;

    if (arm.x == ARM_NOT_FOUND) {
        release_battle_object_memory(obj);
        return;
    }

    /* The first two lookup values select the sprite. */
    load_object_sprite_sprite_load(ARM_SPRITE_LOAD_FLAGS_battle_initArmPositionObject, arm.x, arm.y, header);

    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* The shadow setting comes from the lookup result. */
    if (arm.unk_04 != 0) {
        set_sprite_shadow_flags(header);
    } else {
        set_sprite_no_shadow(header);
    }

    /* Record the animation, then start it. */
    obj->CurAnim = arm.unk_02;
    obj->CurAnimCopy = arm.unk_02;
    set_sprite_animation_sprite_setAnimation(header, arm.unk_02);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(arm.unk_03, header);

    /* Two arm types use the frame flag; the others are flipped by alliance. */
    u32 arm_id = obj->ExtraWord60;
    if (arm_id == ARM_ID_CUR_FRAME_FIRST || arm_id == ARM_ID_CUR_FRAME_SECOND) {
        set_sprite_cur_frame_flag(header);
    } else {
        set_sprite_flip_sprite_setFlip(obj->Alliance, (uintptr_t)obj);
    }

    set_coordinates_from_panels(obj);

    /* Move X toward the object's front. */
    obj->XCoord += front_direction_of(obj).facing_multiplier * ARM_FRONT_OFFSET_X;

    obj->Z16 = ARM_HEIGHT_Z;

    /* Create collision data; if that fails, free the object. */
    CollisionData *collision = create_collision_data(obj).data;
    if (collision == NULL) {
        release_battle_object_memory(obj);
        return;
    }

    u32 frozen_self_flags = ARM_COLLISION_TARGET_TYPE;
    setup_collision_data_reporting_frozen_flags(collision, obj, obj, ARM_COLLISION_SELF_TYPE, ARM_COLLISION_TARGET_TYPE,
                                                ARM_COLLISION_HIT_MODIFIER, &frozen_self_flags);
    set_collision_hit_effect(obj, ARM_HIT_EFFECT);
    present_collision_data(obj);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

Next battle_initArmPositionObject(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    ArmPositionValues arm = find_arm_position(G(BattleObject, R5), R4);
    R4 = arm.unk_04; /* handlers reached from the callees read the shadow setting here */
    init_arm_position_object(G(BattleObject, R5), arm);
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickActiveOrDestroy_80DBC0A ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 present_collision_data(BattleObject *battle_object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_object_step_sub_80DBC48(BattleObject *obj);

/* battleObject_tickActiveOrDestroy_80DBC0A: per-frame collision update for a battle object.
 * Removes its collision data and spawns the collision effect. If the battle-over check returns
 * nonzero, or the collision data reports a flag, the object is destroyed. Otherwise its current
 * action handler runs and its collision data is presented. */

enum {
    ACTION_TRAVEL = 0 /* byte offset of the handler in the action table: horizontal travel */
};

/* Clears the object's collision region and marks it as destroyed. */
static void destroy_object_sub_80DBC0A(BattleObject *object) {
    clear_collision_region_object_clearCollisionRegion(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

void run_collision_step(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    /* Destroy the object when the battle-over check returns nonzero. */
    if (check_battle_over().result != 0) {
        destroy_object_sub_80DBC0A(object);
        return;
    }

    /* Destroy the object if its collision data reports a flag. */
    if (object->CollisionDataPtr->FlagsFromCollision != 0) {
        destroy_object_sub_80DBC0A(object);
        return;
    }

    /* Run the handler for the current action. */
    switch (object->CurAction) {
    case ACTION_TRAVEL:
        battle_object_step_sub_80DBC48(object);
        break;
    default: /* outside the action table: does not occur */
        break;
    }

    present_collision_data(object);
}

Next battleObject_tickActiveOrDestroy_80DBC0A(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    u32 returnAddress = LR;
    run_collision_step(G(BattleObject, R5));
    LR = returnAddress;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickHorizontalTravel_80DBC48 ── */
TravelTiming init_horizontal_travel(BattleObject *obj);
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* battleObject_tickHorizontalTravel_80DBC48: 080DBC48-080DBC90 THUMB, bn6f asm31.s:83851
 * Per-frame step of a battle object: on the first frame switch to the travel phase, count the
 * timer down and self-destruct when it runs out. Otherwise advance X and refresh its panels. */

enum {
    /* The object moves while its timer runs, so the shared "wait" phase name does not apply. */
    PHASE_TRAVEL = 4
};

/* Clears the collision region, then marks the object for destruction. */
static void self_destruct(BattleObject *obj) {
    clear_collision_region_object_clearCollisionRegion(obj);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Returns the value the original leaves for its caller: the panel check's second result when the
 * panel is valid, 0 after any path that clears the collision region. */
u32 battle_object_step_sub_80DBC48(BattleObject *obj) {
    /* First frame: enter the travel phase and set up the horizontal path. */
    if (obj->CurPhase == 0) {
        obj->CurPhase = PHASE_TRAVEL;
        init_horizontal_travel(obj);
    }

    /* Count the timer down. The new value is read as a signed number, so 0 or 1 is expired. */
    s32 timeLeft = obj->Timer - 1;
    obj->Timer = timeLeft;
    if (timeLeft <= 0) {
        self_destruct(obj);
        return 0;
    }

    /* Still alive: move along X by the velocity and refresh the panels under the object. */
    obj->XCoord += obj->XVelocity;
    set_panels_from_object(obj);
    update_collision_panels_object_updateCollisionPanels(obj);

    /* Collision flags are set: destroy the object. */
    CollisionData *collisionData = obj->CollisionDataPtr;
    if (collisionData->FlagsFromCollision != 0) {
        self_destruct(obj);
        return 0;
    }

    /* The panel is still valid: keep the object and leave the collision region alone. */
    call_object_isValidPanel_result_object_isCurrentPanelValid panelCheck = check_current_panel(obj);
    if (panelCheck.resultX != 0) {
        return panelCheck.resultY;
    }

    /* The panel is not valid: clear the collision region but keep the object alive. */
    clear_collision_region_object_clearCollisionRegion(obj);
    return 0;
}

Next battleObject_tickHorizontalTravel_80DBC48(void) {
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    R1 = battle_object_step_sub_80DBC48(G(BattleObject, R5));
    R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObjectB3 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SPAWN_B3_OBJECT_INDEX = 0xB3 /* type-3 battle object index that this function spawns */
};

/* Spawn a type-0xB3 object at a panel and copy its links and alliance from the related object.
 * panel_x, panel_y and element are stored into the new object, as are damage_word and extra_word.
 * related is the object that caused the spawn. spawn_z and spawn_params are passed to the spawner.
 * Returns the new object's header flags, or panel_y if nothing was spawned. */
u32 spawn_object_b3(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params, BattleObject *related,
                    u32 damage_word, u32 extra_word) {
    SpawnedBattleObject spawned = spawn_type3(SPAWN_B3_OBJECT_INDEX, panel_y, element, spawn_z, spawn_params);
    if (spawned.object == NULL) {
        return panel_y;
    }

    /* Place the new object and link it to the related object. */
    BattleObject *new_obj = spawned.object;
    new_obj->PanelX = panel_x;
    new_obj->PanelY = panel_y;
    new_obj->Element = element;
    new_obj->RelatedObject1Ptr = related;
    new_obj->DamageAndStaminaDamageCounterDisabler = damage_word;
    new_obj->ExtraWord60 = extra_word;

    /* Copy the alliance and direction-flip halfword from the related object. */
    new_obj->AllianceAndDirectionFlip = related->AllianceAndDirectionFlip;

    /* Keep the new object updating during time stop. */
    ObjectHeader *header = (ObjectHeader *)new_obj;
    u32 flags = header->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    header->Flags = flags;

    return flags;
}

Next battle_spawnObjectB3(void) {
    u32 spawn_params = R4;
    u32 related = R5;
    R2 = spawn_object_b3(R0, R1, R2, R3, spawn_params, G(BattleObject, related), R6, R7);
    R4 = spawn_params;
    R5 = related;
    RETURN_TO_CALLER();
}

/* ── battleObject_initHorizontalTravel_80DBCBA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battleObject_initHorizontalTravel_80DBCBA(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline u32 call_object_getCoordinatesForPanels_battleObject_initHorizontalTravel_80DBCBA(u32 column, u32 row) {
    return panel_to_screen_coords(column, row).x;
}

/* Hop speed: 6.0 pixels per frame in 16.16 fixed point. */
#define HORIZONTAL_TRAVEL_SPEED 0x60000

/* Target column of a hop to the right: one past the last field column. */
enum { RIGHT_EDGE_COLUMN = 7 };

/* Start a horizontal hop: set the x velocity toward the object's facing
 * direction, then compute how many frames the hop takes to reach the
 * target column's x position. */
TravelTiming init_horizontal_travel(BattleObject *obj) {
    /* Velocity is the facing direction (+1 or -1) times the hop speed. */
    u32 facing = call_object_getFrontDirection_battleObject_initHorizontalTravel_80DBCBA(obj);
    u32 velocity = facing * HORIZONTAL_TRAVEL_SPEED;
    obj->XVelocity = velocity;

    /* Alliance 0 travels toward column 7; the other side travels toward column 0. */
    u8 alliance = obj->Alliance;
    u32 target_column = 0;
    if (alliance == 0) {
        target_column = RIGHT_EDGE_COLUMN;
    }
    u32 target_x = call_object_getCoordinatesForPanels_battleObject_initHorizontalTravel_80DBCBA(target_column, 1);

    /* Distance to the target x, as an absolute value. */
    u32 current_x = obj->XCoord;
    u32 distance = target_x - current_x;
    if ((s32)distance < 0) {
        distance = 0u - distance;
    }

    /* Frames needed at the hop speed (truncating division, like the BIOS Div). */
    s32 frames = (s32)distance / HORIZONTAL_TRAVEL_SPEED;
    obj->Timer = frames;

    TravelTiming timing;
    timing.frames = frames;
    if (frames < 0) {
        timing.abs_frames = 0 - frames;
    } else {
        timing.abs_frames = frames;
    }
    return timing;
}

Next battleObject_initHorizontalTravel_80DBCBA(void) {
    TravelTiming timing = init_horizontal_travel(G(BattleObject, R5));
    RETURN_TO_CALLER();
}
