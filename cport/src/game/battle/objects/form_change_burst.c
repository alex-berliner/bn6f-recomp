/*
 * battle/objects/form_change_burst.c
 * The falling burst of pieces when a form ends.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x1d_80C7D78 ── */
void init_panel_object_sub_80C7D98(BattleObject *obj, u32 r8);
void update_object_until_hit(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

/* Per-frame update of object type 3, index 0x1D: place the object on its current panel,
 * then update it until it hits something, then destroy it.
 * The caller's values are handed through to the state handlers that take them. */
static void update_t3_object_0x1d(BattleObject *object, u32 caller_collision) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_panel_object_sub_80C7D98(object, caller_collision);
        break;
    case CUR_STATE_UPDATE:
        update_object_until_hit(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default:
        break; /* past the end of the handler table: does not occur */
    }
}

/* t3_0x1d_80C7D78(r5 = battle object) */
Next t3_0x1d_80C7D78(void) {
    update_t3_object_0x1d(G(BattleObject, R5), R8);
    RETURN_TO_CALLER();
}

/* ── battleObject_initOnCurrentPanel_80C7D98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleOverResult check_battle_over(void);
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline bool call_battle_isBattleOver_sub_80C7D98(void) {
    BattleOverResult result = check_battle_over();
    return result.lastByte == 0;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_sub_80C7D98;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_sub_80C7D98 call_object_getCoordinatesForPanels_sub_80C7D98(
    u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_sub_80C7D98){result.x, result.y};
}

call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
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
u32 present_collision_data(BattleObject *battle_object);
void update_object_until_hit(BattleObject *object);

enum {
    START_HEIGHT_battleObject_initOnCurrentPanel_80C7D98 = 0x68 << 16, /* 16.16 height above the panel */
    SPRITE_LOAD_FLAGS_battleObject_initOnCurrentPanel_80C7D98 = 0x80,
    OBJECT_SPRITE_CATEGORY_battleObject_initOnCurrentPanel_80C7D98 = 0x10,
    OBJECT_SPRITE_INDEX_battleObject_initOnCurrentPanel_80C7D98 = 5,
    SELF_COLLISION_TYPE_battleObject_initOnCurrentPanel_80C7D98 = 0x15,
    TARGET_COLLISION_TYPE_battleObject_initOnCurrentPanel_80C7D98 = 5,
    COLLISION_HIT_MODIFIER_battleObject_initOnCurrentPanel_80C7D98 = 1
};

/* Init state of a battle object that starts high above its panel: place it,
 * load its sprite, give it collision data, bump the owner's counter (if any)
 * and run the first update. The object is freed instead if the battle is over,
 * its panel is invalid, or no collision data is available.
 * The two update work values are handed on to the first update. */
static void init_panel_object(BattleObject *obj) {
    if (!call_battle_isBattleOver_sub_80C7D98() || check_current_panel(obj).resultX == 0) {
        release_battle_object_memory(obj);
        return;
    }

    /* Start centred on the current panel, high above it. */
    call_object_getCoordinatesForPanels_result_sub_80C7D98 coords =
        call_object_getCoordinatesForPanels_sub_80C7D98(obj->PanelX, obj->PanelY);
    obj->XCoord = coords.x;
    obj->YCoord = coords.y;
    obj->ZCoord = START_HEIGHT_battleObject_initOnCurrentPanel_80C7D98;
    obj->Flags |= OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE;

    /* Sprite: first animation, facing according to the object's side. */
    ObjectHeader *header = (ObjectHeader *)obj;
    load_object_sprite_sprite_load(SPRITE_LOAD_FLAGS_battleObject_initOnCurrentPanel_80C7D98,
                                   OBJECT_SPRITE_CATEGORY_battleObject_initOnCurrentPanel_80C7D98,
                                   OBJECT_SPRITE_INDEX_battleObject_initOnCurrentPanel_80C7D98, header);
    set_sprite_shadow_flags(header);
    obj->CurAnim = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);
    obj->ZVelocity = 0;

    CollisionData *collision = create_collision_data(obj).data;
    if (collision == NULL) {
        release_battle_object_memory(obj);
        return;
    }
    /* The frozen-flags value starts out equal to the target collision type. */
    u32 frozen_self_flags = TARGET_COLLISION_TYPE_battleObject_initOnCurrentPanel_80C7D98;
    setup_collision_data_reporting_frozen_flags(
        collision, obj, obj, SELF_COLLISION_TYPE_battleObject_initOnCurrentPanel_80C7D98,
        TARGET_COLLISION_TYPE_battleObject_initOnCurrentPanel_80C7D98,
        COLLISION_HIT_MODIFIER_battleObject_initOnCurrentPanel_80C7D98, &frozen_self_flags);
    set_collision_hit_effect(obj, 0);
    clear_collision_region_object_clearCollisionRegion(obj);
    present_collision_data(obj);

    /* ExtraVars, when set, points to a counter of live objects to increment. */
    u32 *counter = obj->ExtraWords60;
    if (counter != NULL) {
        ++*counter;
    }

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    /* The first update works on the collision data just presented. */
    update_object_until_hit(obj);
}

/* Entry for C callers, which have no update work values to hand on. The
 * caller's collision value is not needed: the object's own data replaces it. */
void init_panel_object_sub_80C7D98(BattleObject *obj, u32 caller_collision) {
    init_panel_object(obj);
}

/* battleObject_initOnCurrentPanel_80C7D98(r5 = object, r4, r7) */
Next battleObject_initOnCurrentPanel_80C7D98(void) {
    init_panel_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_80C7E24 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
void spawn_random_particle_burst(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
void update_falling_object_object_updateFalling(BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* Per-frame update of a falling object: take its collision off the panels, let it fall, advance its sprite and
 * put the collision back. A hit bursts it into particles and lowers its owner's count of such objects (the
 * word at ExtraWords60). */
void update_object_until_hit(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if (object->CollisionDataPtr->FlagsFromCollision != 0) {
        spawn_random_particle_burst(object);
        clear_collision_region_object_clearCollisionRegion(object);
        u32 *owner_count = object->ExtraWords60;
        if (owner_count != NULL) {
            (*owner_count)--;
        }
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }
    if (object->CurAction == 0) { /* the handler table has one entry */
        update_falling_object_object_updateFalling(object);
    }
    update_object_sprite_object_updateSprite(object);
    present_collision_data(object);
}

/* sub_80C7E24(r5 = battle object) */
Next sub_80C7E24(void) {
    update_object_until_hit(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_updateFalling ── */
u32 check_current_panel_solid(BattleObject *obj);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_object_updateFalling(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

typedef struct {
    bool z, n;
} call_object_isCurrentPanelSolid_result_object_updateFalling;
/* generated wrapper: object_isCurrentPanelSolid calls its typed function check_current_panel_solid directly (C values, no guest registers) */
static inline call_object_isCurrentPanelSolid_result_object_updateFalling
call_object_isCurrentPanelSolid_object_updateFalling(BattleObject *r5) {
    u32 value0 = check_current_panel_solid(r5);
    return (call_object_isCurrentPanelSolid_result_object_updateFalling){value0 == 0, (s32)(value0) < 0};
}

void spawn_random_particle_burst(BattleObject *object);
/* generated wrapper: battle_spawnRandomParticleBurstAtObject calls its typed function spawn_random_particle_burst directly (C values, no guest registers) */
static inline void call_battle_spawnRandomParticleBurstAtObject(BattleObject *object) {
    spawn_random_particle_burst(object);
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_object_updateFalling(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

/* Added to the Z velocity every frame of the fall */
#define FALL_GRAVITY 0x2000
/* An object still in the first phase below this height starts the next phase instead of falling */
#define FALL_MIN_START_HEIGHT 0x1E
/* Effect spawned where an object lands on a panel that is not solid */
#define NON_SOLID_LANDING_EFFECT 0x14

/* Make an object fall. When it reaches the ground it bursts (solid panel) or spawns
 * an effect (otherwise), drops its collision and moves to the destroy state. */
void update_falling_object_object_updateFalling(BattleObject *object) {
    if (object->CurPhase == 0 && object->Z16 < FALL_MIN_START_HEIGHT) {
        call_object_setCollisionRegion_object_updateFalling(1, object);
        object->CurPhaseAndPhaseInitialized = BATTLE_OBJ_PHASE_TEARDOWN;
        return;
    }

    /* accelerate downwards */
    u32 velocity = object->ZVelocity + FALL_GRAVITY;
    object->ZVelocity = velocity;

    u32 height = object->ZCoord;
    object->ZCoord = height - velocity;
    if ((s32)height > (s32)velocity) {
        return; /* still in the air */
    }

    /* landed */
    if (!call_object_isCurrentPanelSolid_object_updateFalling(object).z) {
        call_battle_spawnRandomParticleBurstAtObject(object);
    } else {
        u32 x = object->XCoord;
        u32 y = object->YCoord;
        u32 z = object->ZCoord;
        spawn_effect_object_0(x, y, z, NON_SOLID_LANDING_EFFECT);
    }

    call_object_clearCollisionRegion_object_updateFalling(object);

    /* tell the owner's counter, if any, that this object is gone */
    u32 *counter = object->ExtraWords60;
    if (counter != 0) {
        *counter = *counter - 1;
    }

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* object_updateFalling(r5 = battle object) */
Next object_updateFalling(void) {
    u32 object = R5;
    update_falling_object_object_updateFalling(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_spawnRandomParticleBurstAtObject ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_GetRNG(void) {
    return advance_rng_GetRNG().result;
}

u32 spawn_velocity_particle(u32 angle, u32 x, u32 y, u32 z, u32 params, u32 xVelocity, u32 zVelocity);
/* generated wrapper: battle_spawnVelocityParticle calls its typed function spawn_velocity_particle directly (C values, no guest registers) */
static inline u32 call_battle_spawnVelocityParticle(u32 angle, u32 x, u32 y, u32 z, u32 params, u32 xVelocity,
                                                    u32 zVelocity) {
    return spawn_velocity_particle(angle, x, y, z, params, xVelocity, zVelocity);
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_spawnRandomParticleBurstAtObject(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    BURST_PARTICLE_COUNT = 2,
    BURST_PARTICLE_ANGLE = 2,
    BURST_VARIANT_MASK = 3, /* random variant of each particle: 1 to 4 */
    BURST_SOUND_EFFECT = 0xD9
};

/* Spawn two particles at the object's X/Y, each with its own velocity pair from
 * the table at dword_80C7F00 and a random variant from 1 to 4, then play the
 * burst sound. */
void spawn_random_particle_burst(BattleObject *object) {
    const Rec_dword_80C7F00 *velocity_entry = dword_80C7F00;
    u32 last_spawn_result = 0;

    for (s32 i = 0; i < BURST_PARTICLE_COUNT; i++) {
        u32 variant = (call_GetRNG() & BURST_VARIANT_MASK) + 1;
        u32 x = object->XCoord;
        u32 y = object->YCoord;
        u32 z_velocity = velocity_entry->unk_04;
        u32 x_velocity = velocity_entry->unk_00;

        last_spawn_result =
            call_battle_spawnVelocityParticle(BURST_PARTICLE_ANGLE, x, y, 0, variant, x_velocity, z_velocity);
        velocity_entry++;
    }

    /* the sound parameter is whatever the last particle spawn returned alongside it */
    call_PlaySoundEffect_battle_spawnRandomParticleBurstAtObject(BURST_SOUND_EFFECT, last_spawn_result);
}

/* battle_spawnRandomParticleBurstAtObject(r5 = battle object) */
Next battle_spawnRandomParticleBurstAtObject(void) {
    spawn_random_particle_burst(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnType3OnPanel_80C7F20 ── */
#define SPAWNED_OBJECT_INDEX_sub_80C7F20 0x1D

SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Spawn type-3 battle object 0x1D on panel (panel_x, panel_y) with the given element
 * and damage word. It inherits the parent's alliance and facing direction.
 * spawn_z and spawn_params are only passed through to the spawn.
 * Does nothing more if no object slot could be allocated. */
void spawn_type3_object_1d(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params, BattleObject *parent,
                           u32 damage, u32 extra_vars) {
    SpawnedBattleObject spawned =
        spawn_type3(SPAWNED_OBJECT_INDEX_sub_80C7F20, panel_y, element, spawn_z, spawn_params);
    if (spawned.object == NULL) {
        return;
    }

    BattleObject *object = spawned.object;
    object->PanelX = panel_x;
    object->PanelY = panel_y;
    object->Element = element;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    object->ExtraWord60 = extra_vars;
}

/* battleObject_spawnType3OnPanel_80C7F20(r0 = panel x, r1 = panel y, r2 = element, r3, r4, r5 = parent object,
 *             r6 = damage, r7 = extra vars) -> r3 = element, r4 as at entry, r5 = parent */
Next battleObject_spawnType3OnPanel_80C7F20(void) {
    u32 element = R2;
    u32 parent = R5;
    spawn_type3_object_1d(R0, R1, element, R3, R4, G(BattleObject, parent), R6, R7);
    R3 = element;
    R5 = parent;
    RETURN_TO_CALLER();
}
