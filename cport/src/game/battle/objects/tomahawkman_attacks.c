/*
 * battle/objects/tomahawkman_attacks.c
 * Attack objects of TomahawkMan, used by the enemy and by the chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x3a_80CB284 ── */
/* the handlers of off_80CB29C (typed functions, called directly) */
void init_arcing_projectile(BattleObject *self);
void update_object_action_battle_objectActionUpdate(BattleObject *object);
void destroy_and_clear_owner_backref(BattleObject *object);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* Per-frame update of an arcing projectile object: run the routine for its
 * current state (init / action / destroy), then advance its sprite. */
static void update_arcing_projectile(BattleObject *object) {
    u32 state = object->CurState; /* byte offset into the table */

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_arcing_projectile(object);
        break;
    case CUR_STATE_UPDATE:
        update_object_action_battle_objectActionUpdate(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_clear_owner_backref(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf742b500) */
        break;
    }
    update_object_sprite_object_updateSprite(object);
}

/* t3_0x3a_80CB284(r5 = battle object) */
Next t3_0x3a_80CB284(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6;
    update_arcing_projectile(G(BattleObject, object));
    R5 = object;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_initArcingProjectile ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_object_initArcingProjectile(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline BattleObject *call_sprite_load_object_initArcingProjectile(u32 flags2, u32 category, u32 index,
                                                                         ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
    return ((BattleObject *)object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_object_initArcingProjectile(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_initArcingProjectile(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_object_initArcingProjectile(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_object_initArcingProjectile(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_object_initArcingProjectile(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

CollisionAlloc create_collision_data(BattleObject *object);
/* generated wrapper: object_createCollisionData calls its typed function create_collision_data directly (C values, no guest registers) */
static inline CollisionData *call_object_createCollisionData_object_initArcingProjectile(BattleObject *object) {
    return create_collision_data(object).data;
}

UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_object_initArcingProjectile(BattleObject *obj) {
    release_battle_object_memory(obj);
}

CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
/* generated wrapper: object_setupCollisionData calls its typed function setup_collision_data directly (C values, no guest registers) */
static inline u32 call_object_setupCollisionData_object_initArcingProjectile(CollisionData *r0, u32 table_self,
                                                                             u32 table_target, u32 hit_modifier,
                                                                             BattleObject *r5) {
    return setup_collision_data(r0, r5, r5, table_self, table_target, hit_modifier).status_arg;
}

u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
/* generated wrapper: object_setCollisionHitEffect calls its typed function set_collision_hit_effect directly (C values, no guest registers) */
static inline void call_object_setCollisionHitEffect_object_initArcingProjectile(u32 hit_effect,
                                                                                 BattleObject *battle_object) {
    set_collision_hit_effect(battle_object, (u8)hit_effect);
}

u32 present_collision_data(BattleObject *battle_object);

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_object_initArcingProjectile(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

void calc_arcing_target_coords(BattleObject *object);
/* generated wrapper: object_calcArcingTargetCoords calls its typed function calc_arcing_target_coords directly (C values, no guest registers) */
static inline void call_object_calcArcingTargetCoords(BattleObject *object) {
    calc_arcing_target_coords(object);
}

enum {
    PROJECTILE_SPRITE_LOAD_FLAGS_object_initArcingProjectile = 0x80,
    PROJECTILE_SPRITE_CATEGORY_object_initArcingProjectile = 0x10,
    PROJECTILE_SPRITE_INDEX_object_initArcingProjectile = 0x2B,
    PROJECTILE_COLLISION_SELF_TYPE_object_initArcingProjectile = 7,
    PROJECTILE_COLLISION_TARGET_TYPE_object_initArcingProjectile = 5,
    PROJECTILE_COLLISION_HIT_MODIFIER = 3,
    PROJECTILE_HIT_EFFECT_object_initArcingProjectile = 6,
    PANEL_WIDTH_PIXELS_object_initArcingProjectile = 0x28,
    ARC_INITIAL_Z_VELOCITY = 0x40 << 16
};

/* Set up a freshly spawned arcing projectile: place it on its panel, load its
 * sprite and collision, and compute the arc toward its target panel
 * (Param2 = target column, Param1 = arc variant).
 * The object is freed instead if no collision data can be allocated. */
void init_arcing_projectile(BattleObject *self) {
    call_object_setCoordinatesFromPanels_object_initArcingProjectile(self);
    self->Z16 = 0;

    self = call_sprite_load_object_initArcingProjectile(PROJECTILE_SPRITE_LOAD_FLAGS_object_initArcingProjectile,
                                                        PROJECTILE_SPRITE_CATEGORY_object_initArcingProjectile,
                                                        PROJECTILE_SPRITE_INDEX_object_initArcingProjectile,
                                                        ((ObjectHeader *)self));
    call_sprite_noShadow_object_initArcingProjectile(((ObjectHeader *)self));
    (self)->Flags |= OBJECT_FLAG_VISIBLE;

    self->CurAnim = 0;
    self->CurAnimCopy = 0;
    call_sprite_setAnimation_object_initArcingProjectile(0, ((ObjectHeader *)self));
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)self);
    call_sprite_setPalette_object_initArcingProjectile(0, ((ObjectHeader *)self));
    call_sprite_setFlip_object_initArcingProjectile(call_object_getFlip_object_initArcingProjectile(self),
                                                    (uintptr_t)self);

    CollisionData *collisionData = call_object_createCollisionData_object_initArcingProjectile(self);
    if (collisionData == 0) {
        call_object_freeMemory_object_initArcingProjectile(self);
        return;
    }

    call_object_setupCollisionData_object_initArcingProjectile(
        collisionData, PROJECTILE_COLLISION_SELF_TYPE_object_initArcingProjectile,
        PROJECTILE_COLLISION_TARGET_TYPE_object_initArcingProjectile, PROJECTILE_COLLISION_HIT_MODIFIER, self);
    call_object_setCollisionHitEffect_object_initArcingProjectile(PROJECTILE_HIT_EFFECT_object_initArcingProjectile,
                                                                  self);
    present_collision_data(self);

    /* Horizontal distance to the target column: one panel width per column, halved. */
    u32 direction = call_object_getFrontDirection_object_initArcingProjectile(self);
    u32 panelDelta = self->Param2 - self->PanelX;
    u32 distance = (direction * panelDelta * PANEL_WIDTH_PIXELS_object_initArcingProjectile) >> 1;
    self->ExtraWord64 = distance;

    /* Per-variant arc parameters */
    self->ExtraWord68 = byte_80CB344[self->Param1];
    self->Timer = off_80CB358[self->Param1].unk_00;

    self->Timer2 = BATTLE_OBJ_TIMER2_ARC_FLIGHT;
    self->ZVelocity = ARC_INITIAL_Z_VELOCITY;
    call_object_calcArcingTargetCoords(self);

    self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* object_initArcingProjectile(r5 = battle object, r8); r5/r8 are left as the callees set them */
Next object_initArcingProjectile(void) {
    init_arcing_projectile(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectActionUpdate ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
void update_airborne_object(BattleObject *object);

enum {
    /* CurAction is a byte offset into the action handler table */
    ACTION_AIRBORNE = 0
};

/* Per-frame update of a battle object that is in its "action" state. */
void update_object_action_battle_objectActionUpdate(BattleObject *object) {
    /* Drop last frame's collision data and spawn the effect for any hit it took. */
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    /* Once the battle is over, the object is destroyed. */
    if (check_battle_over().result == 0) {
        /* While time is stopped, only keep the collision data presented. */
        if (battle_time_stop_flag() != 0) {
            present_collision_data(object);
            return;
        }
    } else {
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    /* Run the handler for the current action. */
    switch (object->CurAction) {
    case ACTION_AIRBORNE:
        update_airborne_object(object);
        break;
    default: /* past the end of the action table: out of domain */
        break;
    }
}

Next battle_objectActionUpdate(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    update_object_action_battle_objectActionUpdate(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_objectAirborneUpdate ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
void update_orbit_position(BattleObject *obj);
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
highlight_result highlight_panel(u32 panel, u32 arg1);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);

/* One frame of an airborne battle object: count down its flight timer, apply
 * vertical acceleration, move it, and refresh its panel and collision data.
 * When the timer runs out the object switches to its destroy state. */
void update_airborne_object(BattleObject *object) {
    CollisionData *collision = object->CollisionDataPtr;
    s32 timeLeft;
    u32 zVelocity;
    u32 oldPanelX, oldPanelY;

    /* Something hit the object: remove its collision region and clear the hit flags. */
    if (collision->FlagsFromCollision != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
        collision->FlagsFromCollision = 0;
    }

    timeLeft = object->Timer - 1;
    object->Timer = timeLeft;
    if (timeLeft <= 0) {
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    /* ExtraVars+8 holds the per-frame change in Z velocity. */
    zVelocity = object->ExtraWord68 + object->ZVelocity;
    object->ZVelocity = zVelocity;
    object->Timer2 = zVelocity >> 16;

    oldPanelX = object->PanelX;
    oldPanelY = object->PanelY;

    update_orbit_position(object);
    set_panels_from_object(object);
    update_collision_panels_object_updateCollisionPanels(object);
    highlight_panel(object->PanelX, object->PanelY);

    /* Moved onto a different panel: set the collision region again. */
    if (object->PanelX != oldPanelX || object->PanelY != oldPanelY) {
        set_collision_region_object_setCollisionRegion(object, 1);
    }
}

/* battle_objectAirborneUpdate(r5 = battle object) */
Next battle_objectAirborneUpdate(void) {
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    update_airborne_object(G(BattleObject, R5));
    R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── object_destroyClearOwnerBackref ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 release_battle_object_object_genericDestroy(BattleObject *object);
/* generated wrapper: object_genericDestroy calls its typed function release_battle_object_object_genericDestroy directly (C values, no guest registers) */
static inline void call_object_genericDestroy_object_destroyClearOwnerBackref(BattleObject *object) {
    release_battle_object_object_genericDestroy(object);
}

/* Destroy a battle object, first clearing its owner's pointer back to it.
 * ExtraWord60 holds the address of the owner's slot that references this object;
 * the slot is only cleared if it still points here. */
void destroy_and_clear_owner_backref(BattleObject *object) {
    u32 *owner_slot = object->ExtraWords60;

    if (*owner_slot == object) {
        *owner_slot = 0;
    }

    call_object_genericDestroy_object_destroyClearOwnerBackref(object);
}

/* object_destroyClearOwnerBackref(r5 = object) */
Next object_destroyClearOwnerBackref(void) {
    destroy_and_clear_owner_backref(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnType58Object ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

#define TYPE58_OBJECT_INDEX 0x3A

/* Spawn type-3 object #0x3A for `parent` at the given panel. The new object
 * inherits the parent's alliance and facing, and its address is written back
 * to the owner's slot. Nothing else happens if no object slot was free. */
Type58SpawnResult spawn_type58_object(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                      BattleObject *parent, u32 damage, u32 *ownerSlot) {
    Type58SpawnResult result = {panelX, panelY, element, (uintptr_t)parent};

    SpawnedBattleObject spawn = spawn_type3(TYPE58_OBJECT_INDEX, panelY, element, spawnArg3, spawnArg4);

    if (spawn.object == NULL) {
        return result;
    }

    BattleObject *object = spawn.object;
    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    object->RelatedObject1Ptr = parent;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->ExtraWord60 = (uintptr_t)ownerSlot;
    *ownerSlot = (uintptr_t)spawn.object;

    u16 allianceAndFlip = parent->AllianceAndDirectionFlip;
    object->AllianceAndDirectionFlip = allianceAndFlip;

    /* the alliance and facing word takes the element's place in the result */
    return (Type58SpawnResult){panelX, panelY, allianceAndFlip, (uintptr_t)parent};
}

Next battle_spawnType58Object(void) {
    Type58SpawnResult result = spawn_type58_object(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, G(u32, R7));
    R2 = result.panelY;
    R5 = result.parent;
    RETURN_TO_CALLER();
}

/* ── object_calcArcingTargetCoords ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_object_calcArcingTargetCoords;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_object_calcArcingTargetCoords
call_object_getCoordinatesForPanels_object_calcArcingTargetCoords(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_object_calcArcingTargetCoords){result.x, result.y};
}

#define ARC_PANEL_ROW      2
#define ARC_ENDPOINT_COUNT 2

/* Aim halfway between the current and target columns on the fixed panel row. */
void calc_arcing_target_coords(BattleObject *object) {
    u32 row_y = call_object_getCoordinatesForPanels_object_calcArcingTargetCoords(1, ARC_PANEL_ROW).y;
    object->ExtraWord70 = row_y;

    u32 start_x = call_object_getCoordinatesForPanels_object_calcArcingTargetCoords(object->PanelX, ARC_PANEL_ROW).x;
    u32 end_x = call_object_getCoordinatesForPanels_object_calcArcingTargetCoords(object->Param2, ARC_PANEL_ROW).x;

    /* Signed division rounds the midpoint toward zero like the BIOS Div. */
    s32 mid_x = (s32)(start_x + end_x) / ARC_ENDPOINT_COUNT;
    object->ExtraWord6c = mid_x;
}

/* object_calcArcingTargetCoords(r5 = battle object) */
Next object_calcArcingTargetCoords(void) {
    calc_arcing_target_coords(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_updateOrbitPosition ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
/* generated wrapper: object_getEnemyDirection calls its typed function get_alliance_direction_object_getEnemyDirection directly (C values, no guest registers) */
static inline u32 call_object_getEnemyDirection_object_updateOrbitPosition(BattleObject *object) {
    return get_alliance_direction_object_getEnemyDirection(object).direction;
}

/* Place an orbiting object on its circle around the orbit centre.
 * Timer2's low byte is the angle (256 steps per turn). The horizontal offset
 * is mirrored according to which way the object's enemy lies. */
void update_orbit_position(BattleObject *obj) {
    u32 mirror = 0 - call_object_getEnemyDirection_object_updateOrbitPosition(obj);

    u32 angle = obj->Timer2 & 0xFF;
    u32 *radius_addr = &obj->ExtraWord64;

    u32 sine = (s16)math_sinTable[angle];
    u32 offset_x = ((sine * *radius_addr) << 8) * mirror;
    obj->XCoord = obj->ExtraWord6c + offset_x;

    u32 cosine = math_cosTable[angle];
    u32 offset_y = (cosine * *radius_addr) << 8;
    obj->YCoord = obj->ExtraWord70 + offset_y;
}

/* object_updateOrbitPosition(r5 = battle object); r4 and r6 are left as on entry */
Next object_updateOrbitPosition(void) {
    update_orbit_position(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t3_0x40_80CC0E8 ── */
void init_laser_shot(BattleObject *object, u32 *left_value, u32 *left_mask);
void dispatch_collision_phase(BattleObject *obj);
u32 clear_backref_and_destroy(BattleObject *object);
RenderBlindResult render_blind_for_object(BattleObject *obj_addr);
void step_paused_sprite(BattleObject *obj);

/* t3_0x40_80CC0E8: per-frame update for the laser-shot battle object.
 * Runs the handler for the current state, then the blind-render hook and the
 * (pause-aware) sprite update. Returns the object the blind-render hook leaves. */
static BattleObject *update_laser_shot(BattleObject *obj, u32 left_value, u32 left_mask) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        init_laser_shot(obj, &left_value, &left_mask);
        break;
    case CUR_STATE_UPDATE:
        dispatch_collision_phase(obj);
        break;
    case CUR_STATE_DESTROY:
        clear_backref_and_destroy(obj);
        break;
    default: /* no handler: out of domain */
        break;
    }

    RenderBlindResult blind = render_blind_for_object(obj);
    /* what the sprite update leaves behind is not used here */
    step_paused_sprite(blind.object);
    return blind.object;
}

/* t3_0x40_80CC0E8(r5 = object) -> r5 */
Next t3_0x40_80CC0E8(void) {
    R5 = (u32)(uintptr_t)update_laser_shot(G(BattleObject, R5), R2, R3);
    RETURN_TO_CALLER();
}

/* ── battleObject_initLaserShot_80CC110 ── */
/* typed C functions of the game that this one calls */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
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
    LASER_SHOT_HEIGHT = 0x28, /* Z16 is the shot's height here, not a wait timer */
    LASER_SPRITE_LOAD_FLAGS = 0x80,
    LASER_SPRITE_CATEGORY = 0x10,
    LASER_SPRITE_INDEX = 0x2A,
    LASER_SELF_COLLISION_TYPE = 0xC,
    LASER_TARGET_COLLISION_TYPE = 0xD,
    LASER_HIT_MODIFIER = 3,
    LASER_HIT_EFFECT = 6,
};

/* Initializes a laser shot object: placement, sprite, damage and collision data.
 * The two out-values are what covering the panels (collision bitmap and side filter), or freeing the
 * object, leaves for the caller. */
void init_laser_shot(BattleObject *object, u32 *left_value, u32 *left_mask) {
    ObjectHeader *header = (ObjectHeader *)object;

    set_coordinates_from_panels(object);

    /* Set the shot's height, then nudge Z and Y by one step. */
    object->Z16 = LASER_SHOT_HEIGHT;
    object->ZCoord = object->ZCoord + 1;
    object->YCoord = object->YCoord + 1;

    /* Load the sprite and set it up. */
    load_object_sprite_sprite_load(LASER_SPRITE_LOAD_FLAGS, LASER_SPRITE_CATEGORY, LASER_SPRITE_INDEX, header);
    set_sprite_no_shadow(header);
    object->Flags = object->Flags | OBJECT_FLAG_VISIBLE;
    object->CurAnim = 0;
    object->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);
    set_sprite_palette(0, header);
    set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);

    /* Look up the damage-counter disabler from a table indexed by Param1. */
    {
        u32 table_offset = object->Param1 << 2;
        object->DamageAndStaminaDamageCounterDisabler = byte_80CC0D8[table_offset / sizeof(*byte_80CC0D8)];
    }

    /* Build the collision data. If no slot is free, free the object and stop. */
    {
        CollisionAlloc alloc = create_collision_data(object);
        u32 frozen_self_flags = LASER_TARGET_COLLISION_TYPE;

        if (alloc.data == NULL) {
            UnscalableResult released = release_battle_object_memory(object);

            *left_value = released.flag_word;
            *left_mask = released.offset_or_mask;
            return;
        }

        setup_collision_data_reporting_frozen_flags(alloc.data, object, object, LASER_SELF_COLLISION_TYPE,
                                                    LASER_TARGET_COLLISION_TYPE, LASER_HIT_MODIFIER,
                                                    &frozen_self_flags);
        set_collision_hit_effect(object, LASER_HIT_EFFECT);
        clear_collision_region_object_clearCollisionRegion(object);
        /* no collision flags are passed on after clearing the region */
        u32 walk_row;
        store_hit_and_cover_panels(object, &walk_row, left_value, left_mask);
    }

    /* Finish up: clear Param4, copy the current panel to the future panel,
     * and advance the state machine to its first action phase. */
    {
        u8 panel_x = object->PanelX;
        u8 panel_y = object->PanelY;

        object->Param4 = 0;
        object->FuturePanelX = panel_x;
        object->FuturePanelY = panel_y;
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    }
}

Next battleObject_initLaserShot_80CC110(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    init_laser_shot(G(BattleObject, R5), &R2, &R3);
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── object_dispatchCollisionPhase_80CC1A0 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
u32 battle_object_phase_tick_battle_objectWaitAndAdvancePhase_80CC208(BattleObject *obj, u32 phase_value);
u32 rolling_cannon_phase_dispatch(BattleObject *object, u32 flags_from_collision, u32 damage_context);
u32 update_object_phase_battleObject_dispatchCurPhaseHandler_80CC3B8(BattleObject *object);

/* Current actions, as byte offsets into the phase handler table. */
enum {
    ACTION_WAIT_AND_ADVANCE = 0,
    ACTION_ROLLING_CANNON = 4,
    ACTION_RUN_CUR_PHASE = 8,
};

/* The battle flag bit that the time-stop check leaves behind as the value for the collision refresh. */

/* object_dispatchCollisionPhase_80CC1A0 (080CC1A0): per-frame collision step for a battle object.
 * Removes the object's collision data and spawns the collision effect. If the battle check
 * reports nonzero, the object is destroyed. Otherwise the collision region is cleared when the
 * alliance mask matches the collision flags, the current action's phase handler runs unless time
 * is stopped, and the collision data is presented. */
void dispatch_collision_phase(BattleObject *obj) {
    remove_collision_data_object_removeCollisionData(obj);
    spawn_collision_effect(obj);

    /* Clear the collision region and mark the object for destruction. */
    if (check_battle_over().result != 0) {
        clear_collision_region_object_clearCollisionRegion(obj);
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    /* Clear the collision region if the alliance's mask overlaps the collision flags. */
    CollisionData *collision_data = obj->CollisionDataPtr;
    u32 flags_from_collision = collision_data->FlagsFromCollision;
    u32 alliance_mask = byte_80CC200[obj->Alliance];
    if (alliance_mask & flags_from_collision) {
        clear_collision_region_object_clearCollisionRegion(obj);
        obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_ACTION;
    }

    /* Unless time is stopped, run the phase handler for the current action. What the handler
     * hands back goes on to the collision refresh. */
    u32 time_stopped = battle_time_stop_flag();
    if (time_stopped == 0) {
        u32 action = obj->CurAction;
        u32 handler_address = off_80CC1F0[action / sizeof(*off_80CC1F0)];
        switch (action) {
        case ACTION_WAIT_AND_ADVANCE:
            /* the handler receives its own code address as the phase value */
            battle_object_phase_tick_battle_objectWaitAndAdvancePhase_80CC208(obj, handler_address);
            break;
        case ACTION_ROLLING_CANNON:
            rolling_cannon_phase_dispatch(obj, flags_from_collision, 0);
            break;
        case ACTION_RUN_CUR_PHASE:
            update_object_phase_battleObject_dispatchCurPhaseHandler_80CC3B8(obj);
            break;
        default: /* past the end of the handler table: out of domain */
            break;
        }
    }

    present_collision_data(obj);
}

Next object_dispatchCollisionPhase_80CC1A0(void) {
    u32 object = R5;
    dispatch_collision_phase(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_objectWaitAndAdvancePhase_80CC208 ── */
enum {
    PARAM4_SKIP_WAIT = 2, /* Param4 value that bypasses the phase timer */
    PHASE_ARMED_VALUE = 4 /* phase value handed back on the tick that arms the timer */
};

/* Tick down a battle object's phase timer and advance its action when it hits
 * zero. If Param4 asks to skip the wait, the timer is bypassed: Param4 is
 * cleared and the object immediately goes to the delay-wait action. Otherwise
 * the first tick arms the 120-frame timer; once the count runs out the object
 * switches to the wait-animation action with a fresh phase.
 * Returns the phase value: the caller's value passes through unchanged unless
 * the timer is armed on this tick. */
u32 battle_object_phase_tick_battle_objectWaitAndAdvancePhase_80CC208(BattleObject *obj, u32 phase_value) {
    if (obj->Param4 == PARAM4_SKIP_WAIT) {
        obj->Param4 = 0;
        obj->CurAction = CUR_ACTION_DELAY_WAIT;
        obj->CurPhaseAndPhaseInitialized = 0;
        return phase_value;
    }

    if (obj->PhaseInitialized == 0) {
        phase_value = PHASE_ARMED_VALUE;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        obj->Timer = BATTLE_OBJECT_TIMER_TWO_SECOND_WAIT; /* 120-frame wait */
    }

    /* Decrement and store the new count; the compare is on the full-width
     * result, so a wrap from 0 lands below zero and fires. */
    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer > 0) {
        return phase_value;
    }

    obj->CurAction = CUR_ACTION_WAIT_ANIM;
    obj->CurPhaseAndPhaseInitialized = 0;
    return phase_value;
}

/* battle_objectWaitAndAdvancePhase_80CC208(r5 = battle object, lr) -> r1; flags are clobbered freely. */
Next battle_objectWaitAndAdvancePhase_80CC208(void) {
    R1 = battle_object_phase_tick_battle_objectWaitAndAdvancePhase_80CC208(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_rollingCannonPhaseDispatch ── */
void panel_highlight_update(BattleObject *obj, u32 *result);
u32 rollingCannon_phaseInit(BattleObject *obj, u32 incomingValue);
u32 rollingCannon_checkLanding(BattleObject *obj, u32 damageParam, u32 damageContext);
u32 battle_phaseAppear_impl(BattleObject *obj, u32 passthrough, u32 *object_addr);

/* CurPhase values (byte offsets into the handler table) */
enum { CANNON_SHOW_PANEL = 0, CANNON_DROP = 4, CANNON_LAND = 8, CANNON_ROLL = 0xC };

/* Runs the current phase of the rolling cannon. Returns the collision flags that the phase leaves. */
u32 rolling_cannon_phase_dispatch(BattleObject *object, u32 flags_from_collision, u32 damage_context) {
    u32 left_value = 0;
    u32 left_object; /* not used */

    switch (object->CurPhase) {
    case CANNON_SHOW_PANEL:
        panel_highlight_update(object, &left_value);
        return left_value;
    case CANNON_DROP:
        return rollingCannon_phaseInit(object, left_value);
    case CANNON_LAND:
        return rollingCannon_checkLanding(object, flags_from_collision, damage_context);
    case CANNON_ROLL:
        return battle_phaseAppear_impl(object, left_value, &left_object);
    default: /* past the handler table */
        return 0;
    }
}

/* battleObject_rollingCannonPhaseDispatch(r5 = battle object) -> r1 */
Next battleObject_rollingCannonPhaseDispatch(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    R1 = rolling_cannon_phase_dispatch(G(BattleObject, R5), R2, R4);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_phasePanelHighlight_80CC260 ── */
HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);

enum {
    PHASE_INITIALIZED_MARK = 4,  /* stored once the phase is set up; also the first frame's result */
    HIGHLIGHT_FRAMES = 0x14,     /* starting value of the phase countdown */
    HIGHLIGHT_SKIP_TICK_BIT = 4, /* no highlight on ticks that have this bit set */
    HIGHLIGHT_SHAPE = 8          /* panel region shape that gets highlighted */
};

/* Per-frame update of a battle object's "highlight the panel it stands on" phase.
 *
 * The first frame sets up the animation and timers. Later frames advance the tick
 * counter, highlight the panel region on the selected ticks, and count the phase
 * timer down; once it goes negative the object moves to its teardown phase.
 *
 * The result is set to PHASE_INITIALIZED_MARK when setting up. It is not written on
 * later frames: a highlight tick keeps what the region highlight leaves there, and
 * the other ticks keep the incoming value. */
void panel_highlight_update(BattleObject *obj, u32 *result) {
    if (obj->PhaseInitialized == 0) {
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        obj->CurAnim = 1; /* animation shown during the highlight */
        obj->Timer = HIGHLIGHT_FRAMES;
        obj->Timer2 = 0;
        *result = PHASE_INITIALIZED_MARK;
        return;
    }

    u32 tick = obj->Timer2 + 1;
    obj->Timer2 = tick;

    if ((tick & HIGHLIGHT_SKIP_TICK_BIT) == 0) {
        *result = highlight_panel_region(obj->PanelX, obj->PanelY, HIGHLIGHT_SHAPE, obj->AllianceAndDirectionFlip)
                      .highlighted;
    }

    s32 time_left = obj->Timer - 1;
    obj->Timer = time_left;
    if (time_left < 0) {
        obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
    }
}

/* battle_phasePanelHighlight_80CC260: the object pointer arrives in R5, the result goes back in R1 */
Next battle_phasePanelHighlight_80CC260(void) {
    panel_highlight_update(G(BattleObject, R5), &R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_rollingCannonPhase_Init_80CC29E ── */
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
DamageResult object_apply_damage(u32 r0, u32 r2, BattleObject *r5);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* Rolling-cannon phase init (bn6f 080CC29E). The first frame arms the timer.
 * When the timer runs out the cannon fires: it is placed on its column, given
 * a velocity from the enemy direction and its parameter, and its HP is set
 * from the parameter's table entry. */

enum {
    PHASE_STARTED_battleObject_rollingCannonPhase_Init_80CC29E = 4, /* PhaseInitialized value once the timer is armed */
    PLAYER_CANNON_COLUMN = 2,
    ENEMY_CANNON_COLUMN = 5,
    CANNON_FIRE_SOUND = 0xFF
};

/* Counts the phase timer down by one. True while it is still non-negative. */
static bool rollingCannon_tickTimer(BattleObject *obj) {
    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    return timer >= 0;
}

/* Stops the cannon: release its collision region and move to the next phase. */
static void rollingCannon_stop(BattleObject *obj) {
    clear_collision_region_object_clearCollisionRegion(obj);
    obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_ACTION;
}

/* Fires the cannon once its timer has run out. */
static void rollingCannon_launch(BattleObject *obj) {
    /* Player cannons (alliance 0) sit in column 2, enemy cannons in column 5. */
    u8 alliance = obj->Alliance;
    obj->PanelX = alliance == 0 ? PLAYER_CANNON_COLUMN : ENEMY_CANNON_COLUMN;
    set_coordinates_from_panels(obj);
    obj->Z16 = BATTLE_OBJ_Z16_SPAWN_INIT;
    update_collision_panels_object_updateCollisionPanels(obj);

    u32 facing = get_alliance_direction_object_getEnemyDirection(obj).direction;
    u8 param = obj->Param1;
    u32 speedScale = byte_80CC310[param];
    obj->XVelocity = facing * speedScale;
    obj->CurAnim = CUR_ANIM_SETTLE;
    set_sprite_shadow_flags((ObjectHeader *)obj);
    set_collision_region_object_setCollisionRegion(obj, 1);

    u16 maxHp = byte_80CC0D0[param];
    obj->HP = maxHp;
    obj->MaxHP = maxHp;
    /* The sound parameter is the address of the speed table. */
    play_sound_effect(CANNON_FIRE_SOUND, A_byte_80CC310);
    obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_VANISH;
}

/* Phase init: the first frame arms the timer, later frames count it down
 * and fire the cannon when it expires.
 * The second value the original hands back is the started mark on the arming
 * frame, the incoming value while the timer counts down, and the HP table
 * address after the cannon has fired. */
u32 rollingCannon_phaseInit(BattleObject *obj, u32 incomingValue) {
    if (obj->PhaseInitialized == 0) {
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        obj->CurAnim = 1;
        obj->Timer = BATTLE_OBJECT_TIMER_FIVE_FRAME_DELAY;
        return PHASE_STARTED_battleObject_rollingCannonPhase_Init_80CC29E;
    }
    if (rollingCannon_tickTimer(obj)) {
        return incomingValue;
    }
    rollingCannon_launch(obj);
    return A_byte_80CC0D0;
}

/* Per-frame check while the cannon's shot is travelling (entered at loc_80CC320).
 * Stops the shot when it hits a wall or the panel it lands on is not valid.
 * Returns the panel row from the validity check while the shot keeps going,
 * and 0 once it has stopped. */
u32 rollingCannon_checkLanding(BattleObject *obj, u32 damageParam, u32 damageContext) {
    s32 damageResult = object_apply_damage(0, damageParam, obj).check_result;
    if (damageResult < 0) {
        rollingCannon_stop(obj);
        return 0;
    }

    obj->XCoord = obj->XVelocity + obj->XCoord;
    update_object_panels(obj);
    update_collision_panels_object_updateCollisionPanels(obj);

    u32 collisionFlags = obj->CollisionDataPtr->FlagsFromCollision;
    u8 alliance = obj->Alliance;
    u32 stopMask = byte_80CC364[alliance];
    if ((stopMask & collisionFlags) == 0) {
        call_object_isValidPanel_result_object_isCurrentPanelValid panelCheck = check_current_panel(obj);
        if (panelCheck.resultX != 0) {
            return panelCheck.resultY;
        }
    }
    rollingCannon_stop(obj);
    return 0;
}

Next battleObject_rollingCannonPhase_Init_80CC29E(void) {
    R1 = rollingCannon_phaseInit(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

Next loc_80CC320(void) {
    u32 damageContext = R4;
    R1 = rollingCannon_checkLanding(G(BattleObject, R5), R2, damageContext);
    R4 = damageContext;
    RETURN_TO_CALLER();
}

/* ── battle_phaseAppear ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_phaseAppear(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline u32 call_sprite_noShadow_battle_phaseAppear(ObjectHeader *object) {
    return set_sprite_no_shadow(object).resultFlag;
}

/* battle_phaseAppear: 080CC36C
 * The first call on a battle object sets up its appear phase: moves it to its
 * future panel, sets its Z height, refreshes collision, starts the appear
 * animation and removes its shadow. Later calls count down the appear timer;
 * when it reaches 25 the animation is reset, and when it underflows (was 0) the
 * object's action and phase are cleared.
 * Returns sprite_noShadow's result on the first call, otherwise the value passed
 * in. The object's address is handed back through object_addr. */

enum { APPEAR_Z_ORDER = 0x28, APPEAR_ANIM = 3, APPEAR_TIMER = 0x1E, APPEAR_TIMER_ANIM = 0x19 };

u32 battle_phaseAppear_impl(BattleObject *obj, u32 passthrough, u32 *object_addr) {
    *object_addr = (uintptr_t)obj;

    if (obj->PhaseInitialized != 0) {
        /* Already initialized: count down the appear timer. */
        s32 timer = obj->Timer - 1;
        obj->Timer = timer;

        if (timer == APPEAR_TIMER_ANIM) {
            obj->CurAnim = 0;
        } else if (timer < 0) {
            /* Timer underflowed past zero: end the phase. */
            obj->CurAction = 0;
            obj->CurPhaseAndPhaseInitialized = 0;
        }
        return passthrough;
    }

    /* First appearance: mark initialized, latch the future panel coordinates. */
    obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    obj->PanelX = obj->FuturePanelX;
    obj->PanelY = obj->FuturePanelY;

    call_object_setCoordinatesFromPanels_battle_phaseAppear(obj);

    obj->Z16 = APPEAR_Z_ORDER;
    update_collision_panels_object_updateCollisionPanels(obj);

    obj->CurAnim = APPEAR_ANIM;
    u32 shadow = call_sprite_noShadow_battle_phaseAppear((ObjectHeader *)obj);

    obj->Timer = APPEAR_TIMER;

    return shadow;
}

Next battle_phaseAppear(void) {
    u32 return_addr = LR, saved_data = R4, saved_state = R6, object_addr;
    R1 = battle_phaseAppear_impl(G(BattleObject, R5), R1, &object_addr);
    R4 = saved_data;
    R5 = object_addr;
    R6 = saved_state;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchCurPhaseHandler_80CC3B8 ── */
u32 wait_then_advance_phase_battle_objectPhaseWaitThenAdvance(BattleObject *obj, u32 incoming_value);
u32 battle_phase_anim_wait_update(BattleObject *obj, u32 passed_in);
u32 set_phase_c_unless_related_action_c(BattleObject *obj);
u32 update_timed_anim_action_battleObject_runTimedWaitAnimation_80CC43A(BattleObject *obj, u32 r1);

/* CurPhase values: byte offsets into the phase handler table */
enum {
    PHASE_WAIT_THEN_ADVANCE = 0x0,
    PHASE_ANIM_WAIT = 0x4,
    PHASE_CHECK_RELATED_ACTION = 0x8,
    PHASE_TIMED_WAIT_ANIM = 0xC,
};

/* Dispatch the battle object's current phase. The handler's table entry is loaded and
 * handed on to the handlers that take an incoming value; the handler's result is returned. */
u32 update_object_phase_battleObject_dispatchCurPhaseHandler_80CC3B8(BattleObject *object) {
    u32 phase = object->CurPhase;
    u32 result = off_80CC3CC[phase / sizeof(*off_80CC3CC)];

    switch (phase) {
    case PHASE_WAIT_THEN_ADVANCE:
        result = wait_then_advance_phase_battle_objectPhaseWaitThenAdvance(object, result);
        break;
    case PHASE_ANIM_WAIT:
        result = battle_phase_anim_wait_update(object, result);
        break;
    case PHASE_CHECK_RELATED_ACTION:
        result = set_phase_c_unless_related_action_c(object);
        break;
    case PHASE_TIMED_WAIT_ANIM:
        result = update_timed_anim_action_battleObject_runTimedWaitAnimation_80CC43A(object, result);
        break;
    default: /* past the end of the table: out of domain */
        break;
    }
    return result;
}

/* battleObject_dispatchCurPhaseHandler_80CC3B8(r5 = battle object) -> r1; r5 and r8-r12 are unchanged */
Next battleObject_dispatchCurPhaseHandler_80CC3B8(void) {
    R1 = update_object_phase_battleObject_dispatchCurPhaseHandler_80CC3B8(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectPhaseWaitThenAdvance ── */
/* Phase handler: on the first frame, set animation 4 and start a wait timer. On later
 * frames, count the timer down and move the object to phase 4 once it goes below zero.
 * Returns the PhaseInitialized marker on the initialising frame, else incoming_value unchanged. */
u32 wait_then_advance_phase_battle_objectPhaseWaitThenAdvance(BattleObject *obj, u32 incoming_value) {
    if (obj->PhaseInitialized == 0) {
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        obj->CurAnim = CUR_ANIM_DESPAWN;
        obj->Timer = BATTLE_OBJECT_TIMER_FOURTEEN_FRAME_WAIT;
        return BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer < 0) {
        /* one halfword write: CurPhase = 4, PhaseInitialized = 0 */
        obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
    }
    return incoming_value;
}

/* battle_objectPhaseWaitThenAdvance(r5 = battle object) -> r1 */
Next battle_objectPhaseWaitThenAdvance(void) {
    R1 = wait_then_advance_phase_battle_objectPhaseWaitThenAdvance(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_phaseAnimWaitUpdate ── */
/* Value written to PhaseInitialized on the setup frame. Nonzero, so later frames skip setup. */
enum { ANIM_WAIT_PHASE_INITIALIZED = 4 };

/* Phase handler: play animation 5 for a short wait, then flag the object and
 * move on to phase 8.
 * Returns the "initialized" value on the setup frame, else the value it was given. */
u32 battle_phase_anim_wait_update(BattleObject *obj, u32 passed_in) {
    if (obj->PhaseInitialized == 0) {
        /* First frame: start the animation and the countdown. */
        u32 initialized = ANIM_WAIT_PHASE_INITIALIZED;
        obj->PhaseInitialized = initialized;
        obj->CurAnim = CUR_ANIM_ATTACK_START;
        obj->Timer = BATTLE_OBJECT_TIMER_BRIEF_WAIT;
        return initialized;
    }

    s32 remaining_frames = obj->Timer - 1;
    obj->Timer = remaining_frames;
    if (remaining_frames < 0) {
        /* Countdown finished: the step is no longer active. */
        obj->Z16 = BATTLE_OBJ_Z16_INACTIVE;
        /* Next phase is 8; this also clears PhaseInitialized. */
        obj->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_VANISH;
    }
    return passed_in;
}

/* battle_phaseAnimWaitUpdate(battle object, passed-in value) -> result */
Next battle_phaseAnimWaitUpdate(void) {
    R1 = battle_phase_anim_wait_update(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_setPhaseCUnlessRelatedActionC ── */
/* Switch the object to phase 0xC unless its related object is already in action 0xC.
 * Returns 0xC, the action value compared against (the original leaves it in r1). */
u32 set_phase_c_unless_related_action_c(BattleObject *obj) {
    const u32 target = 0xC;
    BattleObject *related = obj->RelatedObject1Ptr;

    if (related->CurAction != target) {
        /* halfword store: sets the phase and clears the phase-initialized byte */
        obj->CurPhaseAndPhaseInitialized = target;
    }
    return target;
}

/* battle_setPhaseCUnlessRelatedActionC(r5 = battle object) -> r1 */
Next battle_setPhaseCUnlessRelatedActionC(void) {
    R1 = set_phase_c_unless_related_action_c(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_runTimedWaitAnimation_80CC43A ── */
enum {
    /* timer value at which the object goes back to the idle animation */
    WAIT_IDLE_ANIM_TIMER = 25,
    /* value the setup call hands back to the caller */
    WAIT_SETUP_CALL_RESULT = 4
};

/* Two-phase object action: the first call starts the wait animation with its timer; later calls
 * count the timer down, switch back to animation 0 near the end, and reset the action once it runs out.
 * Returns WAIT_SETUP_CALL_RESULT on the setup call, otherwise the incoming value unchanged. */
u32 update_timed_anim_action_battleObject_runTimedWaitAnimation_80CC43A(BattleObject *obj, u32 passthrough) {
    if (obj->PhaseInitialized == 0) {
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        obj->Z16 = BATTLE_OBJ_Z16_TIMED_WAIT;
        obj->CurAnim = CUR_ANIM_ANIM_WAIT;
        obj->Timer = BATTLE_OBJECT_TIMER_HALF_SECOND_WAIT;
        return WAIT_SETUP_CALL_RESULT;
    }

    s32 timer = obj->Timer - 1;
    obj->Timer = timer;

    if (timer == WAIT_IDLE_ANIM_TIMER) {
        obj->CurAnim = 0;
    } else if (timer < 0) {
        obj->CurAction = 0;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
    return passthrough;
}

/* battleObject_runTimedWaitAnimation_80CC43A(r5 = battle object) -> r1 */
Next battleObject_runTimedWaitAnimation_80CC43A(void) {
    R1 = update_timed_anim_action_battleObject_runTimedWaitAnimation_80CC43A(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── object_clearExtraBackrefAndDestroy ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* generated wrapper: object_genericDestroy calls its typed function destroy_and_report_slot_release directly (C values, no guest registers) */
static inline u32 call_object_genericDestroy_object_clearExtraBackrefAndDestroy(BattleObject *object) {
    destroy_and_report_slot_release(object);
    return (u32)(uintptr_t)object;
}

/* Destroy a battle object after removing a stale back-reference:
 * if the object's extra-var slot points back at the object itself, clear it,
 * then hand the object to the generic destroyer (which produces the r5 output). */
u32 clear_backref_and_destroy(BattleObject *object) {
    u32 *extra = object->ExtraWords60;

    if (*extra == object) {
        *extra = 0; /* drop the self back-reference */
    }

    return call_object_genericDestroy_object_clearExtraBackrefAndDestroy(object);
}

/* object_clearExtraBackrefAndDestroy(r5 = object) -> r5 */
Next object_clearExtraBackrefAndDestroy(void) {
    R5 = clear_backref_and_destroy(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedLaserShot ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);
void init_laser_shot(BattleObject *object, u32 *left_value, u32 *left_mask);

enum {
    LASER_SHOT_OBJECT_INDEX = 0x40, /* type 3 object: laser shot */
};

/* Spawns a laser shot object on a panel and links it to its parent object.
 * shot_value and shot_mask end up as what the shot's setup reports; if no object
 * could be spawned they are the panel Y and what the spawn reports. */
void spawn_linked_laser_shot(u32 panel_x, u32 panel_y, u32 y, u32 z, u32 params, BattleObject *related, u32 extra_word,
                             BattleObject **owner_slot, u32 *shot_value, u32 *shot_mask) {
    SpawnedBattleObject spawn;
    BattleObject *object;
    u32 alliance;
    u32 flags;

    spawn = spawn_type3(LASER_SHOT_OBJECT_INDEX, panel_y, y, z, params);
    object = spawn.object;

    if (object == NULL) {
        *shot_value = panel_y;
        *shot_mask = spawn.z_or_pool_end;
        return;
    }

    /* Place the new object on the panel and link it to the related object. */
    object->PanelX = panel_x;
    object->PanelY = panel_y;
    alliance = related->Alliance;
    object->Alliance = alliance;
    object->RelatedObject1Ptr = related;
    object->ExtraWord64 = extra_word;
    object->ExtraWord60 = (uintptr_t)owner_slot;
    *owner_slot = object;

    /* The shot keeps updating during time stop. */
    flags = object->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    object->Flags = flags;

    /* The setup starts from the new flags and the alliance, and may replace both. */
    *shot_value = flags;
    *shot_mask = alliance;
    init_laser_shot(object, shot_value, shot_mask);
}

Next battle_spawnLinkedLaserShot(void) {
    u32 parent = R5, saved_r4 = R4, saved_lr = LR;
    spawn_linked_laser_shot(R0, R1, R2, R3, R4, G(BattleObject, parent), R6, G(BattleObject *, R7), &R2, &R3);
    R4 = saved_r4;
    R5 = parent;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── t3_0x41_80CC4C4 ── */
struct battle_object_init_result init_battle_object_from_panel_sprite(BattleObject *object);
u32 die_or_update_collision(u32 collision_ctx, BattleObject *object, u32 collision_mask, u32 collision_scratch);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
RenderBlindResult render_blind_for_object(BattleObject *obj_addr);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* Run one frame of a battle object: the handler for its current state, then
 * the shared blind-render and sprite-update passes. */
static void battle_object_step_t3_0x41_80CC4C4(BattleObject *obj, u32 collision_ctx, u32 collision_mask,
                                               u32 collision_scratch) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        init_battle_object_from_panel_sprite(obj);
        break;
    case CUR_STATE_UPDATE:
        die_or_update_collision(collision_ctx, obj, collision_mask, collision_scratch);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default:
        break; /* no handler: states past the table are out of domain */
    }

    render_blind_for_object(obj);
    update_object_sprite_object_updateSprite(obj);
}

/* t3_0x41_80CC4C4(r5 = battle object) -> r5 r8 r9 r10 r11 r12 from callees */
Next t3_0x41_80CC4C4(void) {
    u32 object = R5, saved_r6 = R6;
    battle_object_step_t3_0x41_80CC4C4(G(BattleObject, R5), R4, R7, R8);
    R5 = object;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_initFromPanelSpriteAndCollision_80CC4EC ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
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
CollisionWalkCompare store_hit_and_cover_panels(BattleObject *battle_object, u32 *row_out, u32 *bitmap_out,
                                                u32 *filter_out);

enum {
    PANEL_SPRITE_LOAD_FLAGS = 0x80,
    PANEL_SPRITE_CATEGORY = 0x10,
    PANEL_SPRITE_INDEX = 0x29,
    PANEL_COLLISION_SELF_TYPE = 0x29,
    PANEL_COLLISION_HIT_EFFECT = 0xFF,
    STATE_AFTER_INIT = 4
};

/* What setting up a panel object leaves for its caller. */
typedef struct {
    u32 value;             /* collision presentation status, or the release call's first value */
    u32 phaseOrMask;       /* the new state word, or the release call's second value */
    u32 flagOperand;       /* value that gives the final N and Z */
    bool carry;            /* carry of the release call; false when the object stays */
    bool overflow;         /* overflow of the release call; false when the object stays */
    bool keepsCalleeFlags; /* the object stays: the last callee's C and V stand */
} PanelObjectInitReport;

/* Stand a freshly created battle object up on its panel: position it, load
 * the shared panel sprite, restart its animation and attach a collision box.
 * If the collision box cannot be allocated, the object is released again, and
 * only then are the release call's third and fourth values written out. */
static PanelObjectInitReport init_panel_object_reporting(BattleObject *object, u32 *bitmap_or_flag_word,
                                                         u32 *filter_or_offset) {
    PanelObjectInitReport report;

    /* Put the object on its panel: clear its Z height, then step one unit
     * forward in both Z and Y. */
    set_coordinates_from_panels(object);
    object->ZCoord = 0;
    object->ZCoord++;
    object->YCoord++;

    /* Load the standing sprite and hide its automatically drawn shadow. */
    load_object_sprite_sprite_load(PANEL_SPRITE_LOAD_FLAGS, PANEL_SPRITE_CATEGORY, PANEL_SPRITE_INDEX,
                                   (ObjectHeader *)object);
    set_sprite_no_shadow((ObjectHeader *)object);

    /* Show the object and restart its animation from the first one. */
    object->Flags |= OBJECT_FLAG_VISIBLE;
    object->CurAnim = 0;
    object->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, 0);

    /* Pull in the animation frames, run one sprite update, select palette 0
     * and copy the object's horizontal facing onto the sprite. */
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    sprite_update_frame((ObjectHeader *)object);
    set_sprite_palette(0, (ObjectHeader *)object);
    set_sprite_flip_sprite_setFlip(read_object_flip(object).flipped, (uintptr_t)object);

    /* Allocate the collision data; a null pointer means every slot is taken. */
    CollisionData *collision = create_collision_data(object).data;
    if (collision == NULL) {
        /* Nothing else to do: release the object again. */
        UnscalableResult freed = release_battle_object_memory(object);
        u32 sum = freed.flags_a + freed.flags_b;
        report.value = freed.value;
        report.phaseOrMask = freed.mask_or_addr;
        *bitmap_or_flag_word = freed.flag_word;
        *filter_or_offset = freed.offset_or_mask;
        report.flagOperand = sum;
        report.carry = sum < freed.flags_a;
        report.overflow = ((~(freed.flags_a ^ freed.flags_b) & (freed.flags_a ^ sum)) >> 31) != 0;
        report.keepsCalleeFlags = false;
        return report;
    }

    /* Fill in the collision box, give it the standard hit effect and hand it
     * to the battle engine. */
    u32 frozenSelfFlags = 0;
    setup_collision_data_reporting_frozen_flags(collision, object, object, PANEL_COLLISION_SELF_TYPE, 0, 0,
                                                &frozenSelfFlags);
    set_collision_hit_effect(object, PANEL_COLLISION_HIT_EFFECT);
    u32 walk_row; /* the panel walk's row does not survive: the new state word takes its place */
    store_hit_and_cover_panels(object, &walk_row, bitmap_or_flag_word, filter_or_offset);
    report.value = (uintptr_t)object->CollisionDataPtr;

    /* The object is fully live now. */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    report.phaseOrMask = STATE_AFTER_INIT;
    report.flagOperand = STATE_AFTER_INIT;
    report.carry = false;
    report.overflow = false;
    report.keepsCalleeFlags = true;
    return report;
}

struct battle_object_init_result init_battle_object_from_panel_sprite(
    BattleObject *object) { /* not handed on explicitly to any callee */

    u32 bitmap_or_flag_word = 0;
    u32 filter_or_offset = 0;
    PanelObjectInitReport report = init_panel_object_reporting(object, &bitmap_or_flag_word, &filter_or_offset);
    struct battle_object_init_result out;
    out.r1Value = report.phaseOrMask;
    out.flagOperand = report.flagOperand;
    out.bitmap_or_flag_word = bitmap_or_flag_word;
    out.filter_or_offset = filter_or_offset;
    return out;
}

Next battleObject_initFromPanelSpriteAndCollision_80CC4EC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_lr = LR;
    PanelObjectInitReport report = init_panel_object_reporting(G(BattleObject, R5), &R2, &R3);
    R0 = report.value, R1 = report.phaseOrMask;
    SET_FLAGS_NZ(report.flagOperand);
    cpu.c = (report.keepsCalleeFlags & CARRY_FLAG()) | report.carry,
    cpu.v = (report.keepsCalleeFlags & OVERFLOW_FLAG()) | report.overflow;
    R4 = saved_r4, R5 = saved_r5, LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── object_dieOrUpdateCollision_80CC562 ── */
/* Object death / collision-update handler for one battle object.
 *
 * Flow: drop the object's collision data, spawn its death effect, then
 * - battle_isBattleOver returned 0: refresh the object's collision data, or
 * - otherwise: clear the collision region and mark the object destroyed.
 */

void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 present_collision_data(BattleObject *battle_object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* Runs the death/collision update for one object. Returns the caller's
 * collision context unchanged. The collision mask and scratch values are part
 * of the interface other files call, but no step here takes them as arguments. */
u32 die_or_update_collision(u32 collision_ctx, BattleObject *object, u32 collision_mask, u32 collision_scratch) {
    remove_collision_data_object_removeCollisionData(object);

    /* Spawn the death effect. */
    spawn_collision_effect(object);

    BattleOverResult over = check_battle_over();
    if (over.result == 0) {
        /* Battle still running: refresh this object's collision data. */
        present_collision_data(object);
    } else {
        /* Battle finished: drop the collision region and mark the object destroyed. */
        clear_collision_region_object_clearCollisionRegion(object);
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
    return collision_ctx;
}

Next object_dieOrUpdateCollision_80CC562(void) {
    u32 saved_r6 = R6;
    R4 = die_or_update_collision(R4, G(BattleObject, R5), R7, R8);
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_spawnSpecies41ObjectAtPanelWithAlliance ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);
struct battle_object_init_result init_battle_object_from_panel_sprite(BattleObject *object);

/* battle_spawnSpecies41ObjectAtPanelWithAlliance (080CC584):
 * Spawn the laser attack's type-3 object. If a slot was free, place it at the
 * panel (panel_x, panel_y), give it the source object's alliance and set up its
 * panel position, sprite and collision.
 */
enum { LASER_OBJECT_INDEX = 0x41 };

LaserObjectSpawnResult spawn_laser_object_at_panel(u32 panel_x, u32 panel_y, u32 spawn_y, u32 spawn_z, u32 spawn_params,
                                                   BattleObject *alliance_source) {
    LaserObjectSpawnResult result;
    SpawnedBattleObject spawn = spawn_type3(LASER_OBJECT_INDEX, panel_y, spawn_y, spawn_z, spawn_params);

    result.alliance_source = alliance_source;

    if (spawn.object == 0) {
        result.second_value = panel_x;
        result.third_value = panel_y;
        result.fourth_value = spawn.z_or_pool_end;
        result.flag_value = 0;
        result.spawned = false;
        return result;
    }

    BattleObject *object = spawn.object;

    object->PanelX = panel_x;
    object->PanelY = panel_y;
    object->Alliance = alliance_source->Alliance;

    struct battle_object_init_result init = init_battle_object_from_panel_sprite(object);

    result.second_value = init.r1Value;
    result.third_value = init.bitmap_or_flag_word;
    result.fourth_value = init.filter_or_offset;
    result.flag_value = init.flagOperand;
    result.spawned = true;
    return result;
}

Next battle_spawnSpecies41ObjectAtPanelWithAlliance(void) {
    LaserObjectSpawnResult result = spawn_laser_object_at_panel(R0, R1, R2, R3, R4, G(BattleObject, R5));
    R1 = result.second_value;
    R2 = result.third_value, R3 = result.fourth_value;
    R5 = (u32)(uintptr_t)result.alliance_source;
    SET_FLAGS_NZ(result.flag_value);
    cpu.c = CARRY_FLAG() & result.spawned, cpu.v = OVERFLOW_FLAG() & result.spawned;
    RETURN_TO_CALLER();
}

/* ── t3_0x6a_80D1A08 ── */
void init_panel_object_battle_initPanelObject(BattleObject *object);
void update_object_with_collision(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

/* Per-frame update of battle object type 3 #0x6A: run the handler for its
 * current state (init, main update, destroy). */
static void update_t3_0x6a(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_panel_object_battle_initPanelObject(object);
        break;
    case CUR_STATE_UPDATE:
        update_object_with_collision(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* no handler past the end of the table */
        break;
    }
}

/* t3_0x6a_80D1A08(r5 = battle object) */
Next t3_0x6a_80D1A08(void) {
    u32 saved_r4 = R4;
    update_t3_0x6a(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_initPanelObject ── */
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);
void update_object_with_collision(BattleObject *object);

/* Height a panel object starts at (16.16 fixed point). */
#define PANEL_OBJECT_START_Z (0x30 << 16)

/* Hit modifier of the collision data, the same for every panel object. */
#define PANEL_OBJECT_HIT_MODIFIER_battle_initPanelObject 3

/* First-frame setup of a panel object: place it on its panel, give it collision data,
 * move it to the update state and run its first panel hit action. If no collision
 * data can be created, the object is freed. */
void init_panel_object_battle_initPanelObject(BattleObject *object) {
    set_coordinates_from_panels(object);
    object->ZCoord = PANEL_OBJECT_START_Z;

    CollisionData *collision = create_collision_data(object).data;
    if (collision == NULL) {
        release_battle_object_memory(object);
        return;
    }

    u32 self_type = object->Param2;
    u32 target_type = object->Param3;
    u32 frozen_self_flags = target_type;
    setup_collision_data_reporting_frozen_flags(collision, object, object, self_type, target_type,
                                                PANEL_OBJECT_HIT_MODIFIER_battle_initPanelObject, &frozen_self_flags);
    set_collision_hit_effect(object, object->Param4);

    clear_collision_region_object_clearCollisionRegion(object);
    present_collision_data(object);

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    update_object_with_collision(object);
}

/* battle_initPanelObject(r5 = object) */
Next battle_initPanelObject(void) {
    u32 saved_r4 = R4;
    init_panel_object_battle_initPanelObject(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchPanelHitAction_80D1A64 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_hit_effect_at_panel(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_time_stop_flag(void);
u32 wait_timer_then_set_action4(BattleObject *obj, u32 previous_result);
void state_break_panel_hit(BattleObject *obj, BreakPanelResult *panel_break);
u32 present_collision_data(BattleObject *battle_object);

/* CurAction values (byte offsets into the handler table) */
enum { PANEL_HIT_ACTION_WAIT = 0, PANEL_HIT_ACTION_BREAK = 4 };

/* Run the handler of the object's current action. */
static void run_panel_hit_action(BattleObject *object) {
    BreakPanelResult panel_break = {0};
    switch (object->CurAction) {
    case PANEL_HIT_ACTION_WAIT:
        wait_timer_then_set_action4(object, 0);
        break;
    case PANEL_HIT_ACTION_BREAK:
        state_break_panel_hit(object, &panel_break);
        break;
    default: /* past the handler table */
        break;
    }
}

/* Per-frame update of the object while it can hit: refresh its collision, run its current action (not during a time
 * stop), then present the collision data. Once the battle is over, destroy the object. */
void update_object_with_collision(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_hit_effect_at_panel(object);
    if (check_battle_over().result != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    if (object->CollisionDataPtr->FlagsFromCollision != 0) { /* something collided with it this frame */
        clear_collision_region_object_clearCollisionRegion(object);
    }
    if (battle_time_stop_flag() == 0) {
        run_panel_hit_action(object);
    }
    present_collision_data(object);
}

/* battleObject_dispatchPanelHitAction_80D1A64(r5 = battle object) */
Next battleObject_dispatchPanelHitAction_80D1A64(void) {
    u32 object = R5;
    update_object_with_collision(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_waitTimerThenSetAction4 ── */
/* Phase value meaning "the wait timer is counting down". */
enum { PHASE_WAIT_TIMER = 4 };

/* Count down a battle object's wait timer, then switch it to action 4.
 * On the first call (phase 0) the timer is loaded from Param1 and the phase advances to PHASE_WAIT_TIMER.
 * Returns PHASE_WAIT_TIMER if the timer was set up on this call, else previous_result unchanged. */
u32 wait_timer_then_set_action4(BattleObject *obj, u32 previous_result) {
    u32 result = previous_result;

    if (obj->CurPhase == 0) {
        result = PHASE_WAIT_TIMER;
        obj->CurPhase = result;
        obj->Timer = obj->Param1;
    }

    /* signed 32-bit result: a timer of 0 or 1 has expired */
    s32 frames_left = obj->Timer - 1;
    obj->Timer = frames_left;

    if (frames_left <= 0) {
        obj->CurAction = CUR_ACTION_WAIT_ANIM;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
    return result;
}

/* object_waitTimerThenSetAction4(r5 = battle object) -> r1 */
Next object_waitTimerThenSetAction4(void) {
    R1 = wait_timer_then_set_action4(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_stateBreakPanelHit ── */
ObjectFlip read_object_flip(BattleObject *obj);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
BreakPanelResult break_or_crack_panel(u32 x, u32 y);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

enum {
    PANEL_BREAK_PHASE_WAIT = 4,
    PANEL_BREAK_WAIT_FRAMES = 10,
    PANEL_BREAK_EFFECT = 0x34,
    PANEL_BREAK_REGION = 1,
};

/* Battle object state: break the panel under the object with a hit effect,
 * wait a few frames with the collision region active, then destroy the object.
 * panel_break receives the panel break's result on the first frame, is zeroed
 * once the collision region is cleared, and is otherwise left as passed in. */
void state_break_panel_hit(BattleObject *obj, BreakPanelResult *panel_break) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = PANEL_BREAK_PHASE_WAIT;
        set_collision_region_object_setCollisionRegion(obj, PANEL_BREAK_REGION);

        /* effect parameter: facing in the high byte, effect id in the low byte */
        u32 effect = (read_object_flip(obj).flipped << 8) + PANEL_BREAK_EFFECT;
        PanelPos_object_getCoordinatesForPanels pos = panel_to_screen_coords(obj->PanelX, obj->PanelY);
        spawn_effect_object_0(pos.x, pos.y, 0, effect);

        *panel_break = break_or_crack_panel(obj->PanelX, obj->PanelY);
        obj->Timer = PANEL_BREAK_WAIT_FRAMES;
        return;
    }

    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer <= 0) {
        clear_collision_region_object_clearCollisionRegion(obj);
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        *panel_break = (BreakPanelResult){0};
    }
}

/* battle_stateBreakPanelHit(r5 = battle object) */
Next battle_stateBreakPanelHit(void) {
    u32 saved_r4 = R4;
    u32 object = R5; /* the effect spawn can leave r5 different */
    BreakPanelResult panel_break = {.r1 = R1};
    state_break_panel_hit(G(BattleObject, R5), &panel_break);
    R1 = panel_break.r1;
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── ai_spawnType6aPanelStrike ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    TYPE6A_OBJECT_ID = 0x6A,
    TYPE6A_HEADER_FLAG = 0x10 /* header flag set on every strike spawned here */
};

/* Values the original leaves behind. On failure resultPanelX/Y/Element
 * carry the panel X, panel Y and element arguments unchanged; on success they
 * carry the header flag bit, the new header flags and the copied alliance word. */

/* Spawn the type 0x6A (type 3 object) strike on a panel, on the same side and facing
 * as the parent object. If no object slot is free, nothing is written and
 * panelX/panelY/element come back unchanged. */
PanelStrikeResult spawn_type6a_panel_strike(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                            BattleObject *parent, u32 damageWord) {
    SpawnedBattleObject spawned = spawn_type3(TYPE6A_OBJECT_ID, panelY, element, spawnArg3, spawnArg4);

    BattleObject *strike = spawned.object;
    PanelStrikeResult result = {strike, panelX, panelY, element};

    if (strike == NULL) {
        return result;
    }

    strike->PanelX = panelX;
    strike->PanelY = panelY;
    strike->Element = element;
    strike->DamageAndStaminaDamageCounterDisabler = damageWord;

    u32 allianceAndFlip = parent->AllianceAndDirectionFlip;
    strike->AllianceAndDirectionFlip = allianceAndFlip;

    u32 headerFlags = strike->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    strike->Flags = headerFlags;

    result.resultPanelX = TYPE6A_HEADER_FLAG;
    result.resultPanelY = headerFlags;
    result.resultElement = allianceAndFlip;
    return result;
}

Next ai_spawnType6aPanelStrike(void) {
    BattleObject *parentAddr = G(BattleObject, R5);
    PanelStrikeResult out = spawn_type6a_panel_strike(R0, R1, R2, R3, R4, parentAddr, R6);
    R5 = (u32)(uintptr_t)parentAddr;
    RETURN_TO_CALLER();
}
