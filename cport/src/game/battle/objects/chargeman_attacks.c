/*
 * battle/objects/chargeman_attacks.c
 * Attack objects of ChargeMan, used by the enemy and by the chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x86_80D5D54 ── */
/* the handlers of off_80D5D6C (typed functions, called directly) */
void init_spawn_sprite(BattleObject *obj);
void lobbed_bomb_step(BattleObject *bomb);
void destroy_object_sub_80D5EA8(BattleObject *object);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void step_paused_sprite(BattleObject *obj);
/* generated wrapper: object_updateSpritePaused calls its typed function step_paused_sprite directly (C values, no guest registers) */
static inline u32 call_object_updateSpritePaused_t3_0x86_80D5D54(BattleObject *obj) {
    step_paused_sprite(obj);
    return (u32)(uintptr_t)obj;
}

/* Per-frame update of the lobbed bomb object: run the current state
 * (e_initSpawnSprite, battle_lobbedBombStep or battleObject_destroyWithGenericTeardown_80D5EA8), then update its sprite.
 * Returns the object address as the sprite update leaves it. */
static u32 update_lobbed_bomb(BattleObject *object, BattleObject *object_addr) {
    /* CurState is a byte offset into the handler table (0, 4, 8). */
    u32 state_offset = object->CurState;

    switch (state_offset) {
    case CUR_STATE_INITIALIZE:
        init_spawn_sprite(object);
        break;
    case CUR_STATE_UPDATE:
        lobbed_bomb_step(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_object_sub_80D5EA8(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf738b500) */
        break;
    }
    return call_object_updateSpritePaused_t3_0x86_80D5D54(object_addr);
}

/* t3_0x86_80D5D54(object = bomb object) -> object */
Next t3_0x86_80D5D54(void) {
    u32 saved_r4 = R4;
    R5 = update_lobbed_bomb(G(BattleObject, R5), G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── e_initSpawnSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_e_initSpawnSprite(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_e_initSpawnSprite(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline u32 call_sprite_load_e_initSpawnSprite(u32 flags2, u32 category, u32 index, ObjectHeader *r5) {
    load_object_sprite_sprite_load(flags2, category, index, (ObjectHeader *)(r5));
    return (u32)(uintptr_t)((ObjectHeader *)(r5));
}

ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
/* generated wrapper: sprite_hasShadow calls its typed function set_sprite_shadow_flags directly (C values, no guest registers) */
static inline void call_sprite_hasShadow_e_initSpawnSprite(ObjectHeader *object) {
    set_sprite_shadow_flags(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_e_initSpawnSprite(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline u32 call_sprite_loadAnimationData_e_initSpawnSprite(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
    return (u32)(uintptr_t)object;
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_e_initSpawnSprite(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_e_initSpawnSprite(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_e_initSpawnSprite(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

/* Sprite loaded for the spawned object (sprite_load arguments) */
enum {
    SPAWN_SPRITE_LOAD_MODE = 0x80,
    SPAWN_SPRITE_CATEGORY = 0x10,
    SPAWN_SPRITE_INDEX = 0x55,
};

enum {
    SPAWN_FRONT_OFFSET_X = 0xA, /* shift toward the direction the object faces */
    SPAWN_HEIGHT = 0x30,
};

/* Initial state of the object: place it just in front of its panel, above the ground, set up its
 * sprite and move on to the update state. */
void init_spawn_sprite(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    call_object_setCoordinatesFromPanels_e_initSpawnSprite(obj);

    u32 x_offset = call_object_getFrontDirection_e_initSpawnSprite(obj) * SPAWN_FRONT_OFFSET_X;
    obj->X16 += x_offset;
    obj->Z16 = SPAWN_HEIGHT;

    call_sprite_load_e_initSpawnSprite(SPAWN_SPRITE_LOAD_MODE, SPAWN_SPRITE_CATEGORY, SPAWN_SPRITE_INDEX,
                                       (ObjectHeader *)obj);
    call_sprite_hasShadow_e_initSpawnSprite(header);

    header->Flags |= OBJECT_FLAG_VISIBLE;

    /* start on animation 0 */
    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    call_sprite_setAnimation_e_initSpawnSprite(0, header);
    call_sprite_loadAnimationData_e_initSpawnSprite((ObjectHeader *)obj);

    call_sprite_setPalette_e_initSpawnSprite(0, header);
    call_sprite_setFlip_e_initSpawnSprite(call_object_getFlip_e_initSpawnSprite(obj), (uintptr_t)obj);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

Next e_initSpawnSprite(void) {
    init_spawn_sprite(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_lobbedBombStep ── */
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
LobbedBombResult lobbed_bomb_update(BattleObject *obj);

/* Action handlers of the lobbed bomb, as byte offsets into its handler table. */
enum { ACTION_UPDATE = 0 };

/* Per-frame step of a lobbed bomb: destroy it when the battle-over check says so,
 * freeze it during time stop, otherwise run its current action. */
void lobbed_bomb_step(BattleObject *bomb) {
    if (check_battle_over().result != 0) {
        /* Writing the whole word also resets action, phase and phase-initialized. */
        bomb->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    if (battle_time_stop_flag() != 0) {
        return;
    }

    switch (bomb->CurAction) {
    case ACTION_UPDATE:
        lobbed_bomb_update(bomb);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }
}

/* battle_lobbedBombStep(r5 = bomb object) */
Next battle_lobbedBombStep(void) {
    u32 saved_r4 = R4;
    lobbed_bomb_step(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_lobbedBombUpdate ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
ThrowSpeeds get_throw_speeds(Rec_get_throw_speeds_start_ptr *start_ptr, u32 target_x, u32 target_y, u32 target_z,
                             u32 duration, u32 gravity);
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
void spawn_bomb_landing_blast(BattleObject *bomb);
highlight_result highlight_panel(u32 panel, u32 arg1);
ObjectPanelUpdate update_object_panels(BattleObject *obj);

#define BOMB_FLIGHT_FRAMES                          45
#define BOMB_GRAVITY                                0xFFFFC000u /* added to the Z velocity every frame (-0x4000) */
#define HIGHLIGHT_BLINK_BIT_battle_lobbedBombUpdate 4           /* frame counter bit that hides the target highlight */

/* First frame: aim the bomb at its target panel and start the flight timer. */
static LobbedBombResult launch_bomb(BattleObject *obj) {
    obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;

    PanelPos_object_getCoordinatesForPanels target = panel_to_screen_coords(obj->FuturePanelX, obj->FuturePanelY);
    /* the start position is the object's X, Y, Z triple */
    ThrowSpeeds speeds = get_throw_speeds((Rec_get_throw_speeds_start_ptr *)&obj->XCoord, target.x, target.y, 0,
                                          BOMB_FLIGHT_FRAMES, BOMB_GRAVITY);

    obj->XVelocity = speeds.x;
    obj->YVelocity = speeds.y;
    obj->ZVelocity = speeds.z;
    obj->Timer = BOMB_FLIGHT_FRAMES;
    obj->Timer2 = 0;

    /* three leftover values, then the final flags: zero result, carry and overflow clear */
    return (LobbedBombResult){0, speeds.y, speeds.z, 0, 0, 0};
}

/* Flight is over: explode if the panel can be hit, then destroy the bomb. */
static LobbedBombResult land_bomb(BattleObject *obj) {
    PanelLookup_object_getPanelParameters panel = find_panel_parameters(obj->PanelX, obj->PanelY);
    u32 hitMask = byte_80D5EA0[obj->Alliance];

    if (panel.flags & hitMask) {
        play_sound_effect(SOUND_HIT_BOMB_1, A_byte_80D5EA0);
        spawn_effect_object_0(obj->XCoord, obj->YCoord, obj->ZCoord, 0);
        spawn_bomb_landing_blast(obj);
    }

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    obj->Timer2 = 0;

    return (LobbedBombResult){0, hitMask, A_byte_80D5EA0, 0, 0, 0};
}

/* In flight: blink the target panel, move along the arc and apply gravity. */
static LobbedBombResult fly_bomb(BattleObject *obj) {
    u32 elapsed = ++obj->Timer2;

    /* highlight for 4 frames out of every 8 */
    if ((elapsed & HIGHLIGHT_BLINK_BIT_battle_lobbedBombUpdate) == 0) {
        highlight_panel(obj->FuturePanelX, obj->FuturePanelY);
    }

    obj->XCoord += obj->XVelocity;
    obj->YCoord += obj->YVelocity;
    obj->ZCoord += obj->ZVelocity;
    obj->ZVelocity += BOMB_GRAVITY;

    ObjectPanelUpdate moved = update_object_panels(obj);

    /* negative and zero follow the new panel row; carry and overflow are clear */
    return (LobbedBombResult){moved.panel.column, moved.panel.row, moved.z, moved.panel.row, 0, 0};
}

/* Per-frame update of a lobbed bomb object. */
LobbedBombResult lobbed_bomb_update(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        return launch_bomb(obj);
    }

    if (obj->Timer-- == 0) {
        return land_bomb(obj);
    }

    return fly_bomb(obj);
}

/* battle_lobbedBombUpdate(r5 = bomb object); r4, r6 and r7 are preserved */
Next battle_lobbedBombUpdate(void) {
    u32 object = R5;
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    LobbedBombResult result = lobbed_bomb_update(G(BattleObject, R5));
    R0 = result.r0, R1 = result.r1, R2 = result.r2, R4 = savedR4, R6 = savedR6, R7 = savedR7;
    SET_FLAGS_ADD(result.addA, result.addB); /* carry and overflow */
    SET_FLAGS_NZ(result.flagValue);          /* then negative and zero */
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_destroyWithGenericTeardown_80D5EA8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 release_battle_object_object_genericDestroy(BattleObject *object);
/* generated wrapper: object_genericDestroy calls its typed function release_battle_object_object_genericDestroy directly (C values, no guest registers) */
static inline void call_object_genericDestroy_sub_80D5EA8(BattleObject *object) {
    release_battle_object_object_genericDestroy(object);
}

/* Destroy the current battle object (r5) using the generic object teardown. */
void destroy_object_sub_80D5EA8(BattleObject *object) {
    call_object_genericDestroy_sub_80D5EA8(object);
}

/* battleObject_destroyWithGenericTeardown_80D5EA8(r5 = battle object); registers and flags are left as the teardown sets them */
Next battleObject_destroyWithGenericTeardown_80D5EA8(void) {
    destroy_object_sub_80D5EA8(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnChildAtTargetPanel_80D5EB0 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    CHILD_ATTACK_OBJECT_INDEX = 0x86 /* type-3 object spawned by this attack */
};

/* Spawn the child attack object on behalf of `parent`, aimed at the given panel. The new object
 * starts on the parent's panel, with the parent's alliance and facing. */
SpawnChildResult_sub_80D5EB0 spawn_object_86(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                             BattleObject *parent, u32 damage) {
    SpawnChildResult_sub_80D5EB0 unspawned = {panel_x, panel_y, element, (uintptr_t)parent};

    /* the spawn coordinates passed on are the target panel row and the element */
    SpawnedBattleObject spawned = spawn_type3(CHILD_ATTACK_OBJECT_INDEX, panel_y, element, spawn_z, spawn_params);
    BattleObject *child = spawned.object;
    if (child == NULL) {
        return unspawned;
    }

    /* target panel */
    child->FuturePanelX = panel_x;
    child->FuturePanelY = panel_y;

    /* starting panel: the parent's */
    child->PanelX = parent->PanelX;
    child->PanelY = parent->PanelY;

    child->Element = element;
    child->DamageAndStaminaDamageCounterDisabler = damage;

    u32 alliance_and_flip = parent->AllianceAndDirectionFlip;
    child->AllianceAndDirectionFlip = alliance_and_flip;

    u32 flags = child->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    child->Flags = flags;

    /* leaves behind the flag bit it set, the child's new flags and the copied alliance/facing */
    return (SpawnChildResult_sub_80D5EB0){OBJECT_FLAG_UPDATE_DURING_TIMESTOP, flags, alliance_and_flip,
                                          (uintptr_t)parent};
}

Next aiAttack_spawnChildAtTargetPanel_80D5EB0(void) {
    SpawnChildResult_sub_80D5EB0 result = spawn_object_86(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R2 = result.r2;
    R3 = result.r3;
    R5 = result.r5;
    RETURN_TO_CALLER();
}

/* ── battle_spawnBombLandingBlast ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    BattleObject *object;
    u32 panel_y, element, spawn_options, template_address;
    bool carry, overflow;
} call_object_spawnCollisionRegion_result_battle_spawnBombLandingBlast;

CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_battle_spawnBombLandingBlast
call_object_spawnCollisionRegion_battle_spawnBombLandingBlast(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5,
                                                              u32 r6, u32 r7) {
    CollisionRegionResult region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result_battle_spawnBombLandingBlast){
        region.object,      region.panel_x, region.panel_y, region.element, (u32)(uintptr_t)region.template_object,
        region.flag_b != 0, false};
}

enum { BOMB_BLAST_TIMER = 5, BOMB_BLAST_REGION_SETTINGS = 0x0A050101, BOMB_BLAST_REGION_COLORS = 3 };

/* Leave a lingering hitbox on the panel where the bomb lands. */
void spawn_bomb_landing_blast(BattleObject *bomb) {
    u32 panel_x = bomb->PanelX;
    u32 panel_y = bomb->PanelY;
    u32 element = bomb->Element;
    u32 damage = bomb->DamageAndStaminaDamageCounterDisabler;

    call_object_spawnCollisionRegion_result_battle_spawnBombLandingBlast region =
        call_object_spawnCollisionRegion_battle_spawnBombLandingBlast(
            panel_x, panel_y, element, 0, BOMB_BLAST_REGION_SETTINGS, bomb, damage, BOMB_BLAST_REGION_COLORS);

    if (region.object == NULL) {
        return;
    }

    region.object->Timer = BOMB_BLAST_TIMER;
}

/* battle_spawnBombLandingBlast(r5 = bomb object) */
Next battle_spawnBombLandingBlast(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    spawn_bomb_landing_blast(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── t3_0x87_80D5F08 ── */
/* the handlers of off_80D5F20 (typed functions, called directly) */
void init_spawn_state(BattleObject *self, ObjectHeader *header);
void step_dying(BattleObject *obj);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void step_paused_sprite(BattleObject *obj);
/* generated wrapper: object_updateSpritePaused calls its typed function step_paused_sprite directly (C values, no guest registers) */
static inline u32 call_object_updateSpritePaused_t3_0x87_80D5F08(BattleObject *obj) {
    step_paused_sprite(obj);
    return (u32)(uintptr_t)obj;
}

/* Per-frame update of a type 3 battle object (index 0x87): run the handler for
 * its current state (spawn init, dying or destroy), then update its sprite.
 * Returns the object as the sprite update leaves it. */
static u32 update_t3_0x87(BattleObject *obj) {
    /* The current state is used directly as a byte offset into the table of handlers. */
    u32 state_offset = obj->CurState;
    /* Table of state handler addresses (A_off_80D5F20) */

    switch (state_offset) {
    case CUR_STATE_INITIALIZE:
        init_spawn_state(obj, (ObjectHeader *)obj);
        break;
    case CUR_STATE_UPDATE:
        step_dying(obj);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf738b500) */
        break;
    }
    return call_object_updateSpritePaused_t3_0x87_80D5F08(obj);
}

/* t3_0x87_80D5F08(r5 = battle object) -> r5 */
Next t3_0x87_80D5F08(void) {
    R5 = update_t3_0x87(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_initSpawnState ── */
/* Values used to set up the spawned object's sprite and collision box. */
enum {
    /* sprite_load arguments: load flags, sprite category and sprite index */
    SPAWN_SPRITE_LOAD_FLAGS_object_initSpawnState = 0x80,
    SPAWN_SPRITE_CATEGORY_object_initSpawnState = 0x10,
    SPAWN_SPRITE_INDEX_object_initSpawnState = 0x54,

    /* object_setupCollisionData arguments and the hit effect */
    SPAWN_SELF_COLLISION_TYPE_object_initSpawnState = 0x13,
    SPAWN_TARGET_COLLISION_TYPE_object_initSpawnState = 0x14,
    SPAWN_HIT_MODIFIER_object_initSpawnState = 3,
    SPAWN_HIT_EFFECT_object_initSpawnState = 9
};

void set_coordinates_from_panels(BattleObject *battleObject);
void rise_object(BattleObject *object_addr);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
RenderBlindResult render_blind_for_object(BattleObject *obj_addr);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);

/* First-frame setup of a battle object: place it on its panel, load its sprite and
 * set up collision. The object is freed if no collision data slot is available;
 * otherwise it moves on to the update state. */
void init_spawn_state(BattleObject *self, ObjectHeader *header) {
    /* Position on the panel grid, starting from zero height. */
    set_coordinates_from_panels(self);
    self->Z16 = 0;
    rise_object(self);

    /* Sprite setup. */
    load_object_sprite_sprite_load(SPAWN_SPRITE_LOAD_FLAGS_object_initSpawnState,
                                   SPAWN_SPRITE_CATEGORY_object_initSpawnState,
                                   SPAWN_SPRITE_INDEX_object_initSpawnState, header);
    set_sprite_shadow_flags(header);
    self->Flags |= OBJECT_FLAG_VISIBLE;
    self->CurAnim = 0;
    self->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(0, header);

    u32 facing = read_object_flip(self).flipped;
    set_sprite_flip_sprite_setFlip(facing, (uintptr_t)self);
    render_blind_for_object(self);

    /* Collision setup. */
    CollisionData *collision = create_collision_data(self).data;
    if (collision == NULL) {
        release_battle_object_memory(self);
        return;
    }

    u32 frozen_self_flags = SPAWN_TARGET_COLLISION_TYPE_object_initSpawnState;
    setup_collision_data_reporting_frozen_flags(collision, self, self, SPAWN_SELF_COLLISION_TYPE_object_initSpawnState,
                                                SPAWN_TARGET_COLLISION_TYPE_object_initSpawnState,
                                                SPAWN_HIT_MODIFIER_object_initSpawnState, &frozen_self_flags);
    set_collision_hit_effect(self, SPAWN_HIT_EFFECT_object_initSpawnState);
    clear_collision_region_object_clearCollisionRegion(self);
    present_collision_data(self);

    self->Param3 = 0;
    self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

Next object_initSpawnState(void) {
    u32 object = R5;
    init_spawn_state(G(BattleObject, object), G(ObjectHeader, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_stepDying ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
RenderBlindResult render_blind_for_object(BattleObject *obj_addr);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SlideStep advance_slide_object_actionSlideForward(BattleObject *obj, u32 *collision_data_out,
                                                  CollisionPanelsResult *panels);
WaitResult_sub_80D6098 wait_then_change_action_sub_80D6098(BattleObject *obj, u32 carried_value);
u32 hop_sideways(BattleObject *obj);
u32 phase_teleport_and_advance_to_action8(BattleObject *obj, u32 delta_y);

enum {
    /* byte offsets of the dying actions in their handler table */
    DYING_ACTION_SLIDE_FORWARD = 0,
    DYING_ACTION_COUNTDOWN = 4,
    DYING_ACTION_HOP_SIDEWAYS = 8,
    DYING_ACTION_PHASE_TELEPORT = 0xC,

    /* battle flag bit that the time-stop test leaves as the carried value */

    LAST_HIT_EFFECT_Z = 0x100000,
    LAST_HIT_EFFECT_PARAMS = 0x12
};

/* Drop the object's collision region and mark it for destruction. */
static void destroy_dying_object(BattleObject *obj) {
    clear_collision_region_object_clearCollisionRegion(obj);
    obj->CurState = CUR_STATE_DESTROY;
}

/* Run the movement action (slide, countdown, hop, phase teleport) selected by the object's
 * current action. Returns the value handed on to the collision presentation. */
static u32 run_dying_action(BattleObject *obj) {
    u32 action = obj->CurAction; /* byte offset into the table */
    u32 carried = off_80D6004[action / sizeof(*off_80D6004)];

    switch (action) {
    case DYING_ACTION_SLIDE_FORWARD:
        advance_slide_object_actionSlideForward(obj, &carried, &(CollisionPanelsResult){0});
        break;
    case DYING_ACTION_COUNTDOWN: {
        WaitResult_sub_80D6098 countdown;
        countdown = wait_then_change_action_sub_80D6098(obj, carried);
        carried = countdown.phase_or_carried;
        break;
    }
    case DYING_ACTION_HOP_SIDEWAYS:
        carried = hop_sideways(obj);
        break;
    case DYING_ACTION_PHASE_TELEPORT:
        phase_teleport_and_advance_to_action8(obj, carried);
        break;
    default:
        break; /* past the table: no such action */
    }
    return carried;
}

/* Per-frame handler of a dying battle object.
 * If the battle-over check returns nonzero, it is destroyed straight away.
 * While its related object is in action 0xA, it keeps moving and presenting collision.
 * Otherwise it spawns an effect at its position and is destroyed. */
void step_dying(BattleObject *obj) {
    remove_collision_data_object_removeCollisionData(obj);
    spawn_collision_effect(obj);

    if (check_battle_over().result != 0) {
        destroy_dying_object(obj);
        return;
    }

    render_blind_for_object(obj);

    if (obj->RelatedObject1Ptr->CurAction != CUR_ACTION_STEP_TOWARD) {
        spawn_effect_object_0(obj->XCoord, obj->YCoord, LAST_HIT_EFFECT_Z, LAST_HIT_EFFECT_PARAMS);
        destroy_dying_object(obj);
        return;
    }

    u32 hitFlags = obj->CollisionDataPtr->FlagsFromCollision;

    /* hit by this alliance's blocking flags: stop occupying the panel */
    if (byte_80D6018[obj->Alliance] & hitFlags) {
        clear_collision_region_object_clearCollisionRegion(obj);
    }

    /* the movement only advances outside of time stop */
    if (battle_time_stop_flag() == 0) {
        run_dying_action(obj);
    }

    present_collision_data(obj);
}

Next object_stepDying(void) {
    u32 savedR4 = R4;
    u32 object = R5;
    step_dying(G(BattleObject, R5));
    R4 = savedR4;
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_actionSlideForward ── */
u32 set_panels_from_object(BattleObject *obj);
FrontDirection front_direction_of(BattleObject *obj);
struct PanelXStep get_panel_x_step_dir_and_quot(BattleObject *obj, u32 target_panel_x, u32 speed);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);

/* Slide speed passed to object_getPanelXStepDirAndQuot, indexed by Param1. */
#define SLIDE_SPEED_TABLE byte_80D6088

enum {
    SLIDE_PANEL_DISTANCE = 2,   /* number of panels the slide covers */
    SLIDE_COLLISION_REGION = 1, /* collision region set on entering a new panel */
    ACTION_AFTER_SLIDE = 4      /* CurAction to switch to once the slide is over */
};

/* First frame of the slide: work out the X velocity and duration needed to
 * move two panels in the direction the object is facing. */
static void start_slide_object_actionSlideForward(BattleObject *obj) {
    obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;

    u32 facing = front_direction_of(obj).facing_multiplier;
    u32 target_panel_x = facing * SLIDE_PANEL_DISTANCE + obj->PanelX;
    u32 speed = SLIDE_SPEED_TABLE[obj->Param1];

    struct PanelXStep x_step = get_panel_x_step_dir_and_quot(obj, target_panel_x, speed);
    obj->XVelocity = x_step.step;
    obj->Timer = x_step.quotient;
}

/* Slide the object one frame forward, keeping its panel and collision data up
 * to date. When the timer runs out, move on to the next action.
 * collision_data_out is written only when the object enters a new panel. */
SlideStep advance_slide_object_actionSlideForward(BattleObject *obj, u32 *collision_data_out,
                                                  CollisionPanelsResult *panels) {
    if (obj->CurPhase == 0) {
        start_slide_object_actionSlideForward(obj);
    }

    u32 velocity = obj->XVelocity;
    obj->XCoord = obj->XCoord + velocity;

    u32 old_panel_x = obj->PanelX;
    CollisionData *collision = obj->CollisionDataPtr;
    if (collision->FlagsFromCollision != 0) {
        clear_collision_region_object_clearCollisionRegion(obj);
    }

    set_panels_from_object(obj);
    *panels = update_collision_panels_object_updateCollisionPanels(obj);
    *collision_data_out = panels->delta_y;
    if (obj->PanelX != old_panel_x) {
        *collision_data_out = set_collision_region_object_setCollisionRegion(obj, SLIDE_COLLISION_REGION);
    }

    SlideStep result;
    result.timer_before = obj->Timer;
    result.last_value = result.timer_before - 1;
    obj->Timer = result.last_value;

    if ((s32)result.last_value < 0) {
        /* slide finished */
        obj->CurAction = ACTION_AFTER_SLIDE;
        obj->CurPhaseAndPhaseInitialized = 0;
        result.last_value = 0;
    }
    return result;
}

/* object_actionSlideForward(r5 = battle object) */
Next object_actionSlideForward(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    advance_slide_object_actionSlideForward(G(BattleObject, R5), &R1, &panels);
    R4 = caller_r4, R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battleObject_countdownDeathDelay_80D6098 ── */
enum {
    PHASE_COUNTDOWN = 4,              /* CurPhase once the wait timer has been loaded */
    ACTION_AFTER_WAIT_sub_80D6098 = 8 /* CurAction entered when the timer runs out */
};

/* Wait for the number of frames given in ExtraVars, then switch the object to its next action.
 * The first call only loads the timer and hands back the new phase; later calls hand back
 * carried_value unchanged. The result holds, in order: the last value worked on, the value
 * handed back to the caller, and the value the zero/negative test applies to. */
WaitResult_sub_80D6098 wait_then_change_action_sub_80D6098(BattleObject *obj, u32 carried_value) {
    if (obj->CurPhase == 0) {
        u32 duration;

        obj->CurPhase = PHASE_COUNTDOWN;
        duration = obj->ExtraWord60;
        obj->Timer = duration;

        return (WaitResult_sub_80D6098){duration, PHASE_COUNTDOWN, PHASE_COUNTDOWN};
    }

    u32 timer = obj->Timer;
    u32 remaining = timer - 1;

    obj->Timer = remaining;

    if (timer == 0) {
        /* time is up: start the next action from its first phase */
        obj->CurAction = ACTION_AFTER_WAIT_sub_80D6098;
        obj->CurPhaseAndPhaseInitialized = 0;
        return (WaitResult_sub_80D6098){0, carried_value, 0};
    }

    return (WaitResult_sub_80D6098){remaining, carried_value, remaining};
}

/* battleObject_countdownDeathDelay_80D6098(r5 = battle object) -> r1 */
Next battleObject_countdownDeathDelay_80D6098(void) {
    WaitResult_sub_80D6098 result = wait_then_change_action_sub_80D6098(G(BattleObject, R5), R1);
    R1 = result.phase_or_carried;
    RETURN_TO_CALLER();
}

/* ── object_hopSidewaysAction ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void rise_object(BattleObject *object_addr);
/* generated wrapper: object_riseStep calls its typed function rise_object directly (C values, no guest registers) */
static inline void call_object_riseStep(BattleObject *object_addr) {
    rise_object(object_addr);
}

u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_object_hopSidewaysAction(BattleObject *obj) {
    set_panels_from_object(obj);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline void call_object_updateCollisionPanels_object_hopSidewaysAction(BattleObject *object) {
    update_collision_panels_object_updateCollisionPanels(object);
}

struct PanelXStep get_panel_x_step_dir_and_quot(BattleObject *obj, u32 target_panel_x, u32 speed);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);

/* Number of sideways hops before the object is destroyed. */
#define HOP_LIMIT 5

/* First frame of a hop: start rising and set up the horizontal glide to the target column. */
static void begin_sideways_hop(BattleObject *obj) {
    obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
    obj->Z16 = 0;
    call_object_riseStep(obj);

    u32 target_column = dword_80D6160[obj->Alliance];
    u32 hop_speed = byte_80D614C[obj->Param1];
    struct PanelXStep glide = get_panel_x_step_dir_and_quot(obj, target_column, hop_speed);

    obj->XVelocity = glide.step;
    obj->Timer = glide.quotient; /* hop duration in frames */
}

/* Glide sideways, keeping panel and collision data in step with the position.
 * When the hop ends, go to action 0xC for another one, or destroy after the last.
 * Returns the value left over from the last collision or panel call, which the
 * original hands back to its caller. */
u32 hop_sideways(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        begin_sideways_hop(obj);
    }

    obj->XCoord += obj->XVelocity;

    u32 old_panel_x = obj->PanelX;
    CollisionData *collision = obj->CollisionDataPtr;
    if (collision->FlagsFromCollision != 0) {
        clear_collision_region_object_clearCollisionRegion(obj);
    }

    call_object_setPanelsFromCoordinates_object_hopSidewaysAction(obj);
    call_object_updateCollisionPanels_object_hopSidewaysAction(obj);

    call_object_isValidPanel_result_object_isCurrentPanelValid panel_check = check_current_panel(obj);
    u32 leftover = panel_check.resultY;
    if (panel_check.resultX == 0) {
        clear_collision_region_object_clearCollisionRegion(obj);
        leftover = 0;
    } else if (obj->PanelX != old_panel_x) {
        leftover = set_collision_region_object_setCollisionRegion(obj, 1);
    }

    if (obj->Timer-- != 0) {
        return leftover;
    }

    u32 hops = obj->Param3 + 1;
    obj->Param3 = hops;
    if (hops < HOP_LIMIT) {
        obj->Z16 = BATTLE_OBJ_Z16_INACTIVE;
        obj->CurAction = CUR_ACTION_WAIT_TIMER;
        obj->CurPhaseAndPhaseInitialized = 0;
        return leftover;
    }

    clear_collision_region_object_clearCollisionRegion(obj);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return 0;
}

/* object_hopSidewaysAction(r5 = battle object) */
Next object_hopSidewaysAction(void) {
    u32 saved_r4 = R4; /* a callee changes r4; the caller's value must survive */
    R1 = hop_sideways(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── object_phaseTeleportAndAdvanceToAction8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_object_phaseTeleportAndAdvanceToAction8(
    BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* Teleport phase: on the first frame, move the object to its panel and start the
 * advance timer. Later frames count the timer down and switch to the next action when it expires.
 * Returns the row change of the panel move on the first frame, else delta_y as passed in. */
u32 phase_teleport_and_advance_to_action8(BattleObject *obj, u32 delta_y) {
    if (obj->CurPhase == 0) {
        /* First frame: enter the waiting phase and snap to the panel. */
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;

        /* Column comes from a per-alliance table; row comes from the related object's panel. */
        u8 panel_x = off_80D61A4[obj->Alliance];
        u8 panel_y = obj->RelatedObject1Ptr->PanelY;
        obj->PanelX = panel_x;
        obj->PanelY = panel_y;

        call_object_setCoordinatesFromPanels_object_phaseTeleportAndAdvanceToAction8(obj);
        CollisionPanelsResult collision = update_collision_panels_object_updateCollisionPanels(obj);

        /* Start the advance timer. */
        obj->Timer = BATTLE_OBJECT_TIMER_STEP_WAIT;
        return collision.delta_y;
    }

    /* Later frames: count the timer down. */
    s32 time_left = obj->Timer - 1;
    obj->Timer = time_left;

    if (time_left <= 0) {
        /* Timer expired: switch to the next action and reset the phase. */
        obj->CurAction = CUR_ACTION_DELAY_WAIT;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
    return delta_y;
}

Next object_phaseTeleportAndAdvanceToAction8(void) {
    R1 = phase_teleport_and_advance_to_action8(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── ai_spawnSpreadStrikeObject_80D61A8 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SPAWNED_OBJECT_INDEX_sub_80D61A8 = 0x87, /* type-3 object spawned by this function */
    SPAWNED_OBJECT_FLAG_sub_80D61A8 = 0x10   /* object header flag set on the new object */
};

/* Spawn type-3 object 0x87 as a child of `parent`, placed on (panelX, panelY) with the given
 * element, damage word and extra variable. The child takes the parent's alliance and facing.
 * Does nothing more if no object slot is free. */
struct sub_80D61A8_regs spawn_child_object_87(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                              BattleObject *parent, u32 damage, u32 extraVar) {
    /* the spawner gets the panel Y, element and the caller's two spawn arguments unchanged */
    SpawnedBattleObject spawned = spawn_type3(SPAWNED_OBJECT_INDEX_sub_80D61A8, panelY, element, spawnZ, spawnParams);

    if (spawned.object == NULL) {
        struct sub_80D61A8_regs unchanged = {panelX, panelY, element};
        return unchanged;
    }

    /* the spawner's object result is still a u32 */
    BattleObject *child = spawned.object;

    child->PanelX = panelX;
    child->PanelY = panelY;
    child->Element = element;
    child->RelatedObject1Ptr = parent;
    child->DamageAndStaminaDamageCounterDisabler = damage;
    child->ExtraWord60 = extraVar;

    u32 allianceAndFlip = parent->AllianceAndDirectionFlip;
    child->AllianceAndDirectionFlip = allianceAndFlip;

    u32 headerFlags = child->Flags | SPAWNED_OBJECT_FLAG_sub_80D61A8;
    child->Flags = headerFlags;

    struct sub_80D61A8_regs leftovers = {SPAWNED_OBJECT_FLAG_sub_80D61A8, headerFlags, allianceAndFlip};
    return leftovers;
}

/* ai_spawnSpreadStrikeObject_80D61A8(r0 = panel X, r1 = panel Y, r2 = element, r3/r4 = spawner arguments,
 *             r5 = parent object, r6 = damage word, r7 = extra variable) */
Next ai_spawnSpreadStrikeObject_80D61A8(void) {
    u32 parent = R5;
    struct sub_80D61A8_regs regs = spawn_child_object_87(R0, R1, R2, R3, R4, G(BattleObject, parent), R6, R7);
    R3 = regs.r3;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── object_getPanelXStepDirAndQuot ── */
/* Direction (signed X step) and the quotient of the distance by the step speed. */

/* One battle panel is 40 pixels wide. */
#define PANEL_WIDTH_PIXELS 0x28u

/* BIOS Div (svc 6): returns numerator / denominator, signed. */
static u32 bios_divide_object_getPanelXStepDirAndQuot(u32 numerator, u32 denominator) {
    return bios_divide(numerator, denominator).quotient;
}

/* For an object moving from its current panel column to target_panel_x at `speed`:
 * the step is `speed` signed to point toward the target, and the quotient is
 * the distance (40 pixels per panel, 16.16 fixed point) divided by the speed. */
struct PanelXStep get_panel_x_step_dir_and_quot(BattleObject *obj, u32 target_panel_x, u32 speed) {
    s32 panels_past_target = obj->PanelX - target_panel_x;
    struct PanelXStep result;
    u32 panel_distance;

    /* Step left (negative) if the object is at or right of the target, else right. */
    if (panels_past_target >= 0) {
        result.step = 0 - speed;
        panel_distance = panels_past_target;
    } else {
        result.step = speed;
        panel_distance = 0 - (u32)panels_past_target;
    }

    result.quotient = bios_divide_object_getPanelXStepDirAndQuot((PANEL_WIDTH_PIXELS << 16) * panel_distance, speed);
    return result;
}

/* object_getPanelXStepDirAndQuot(r0 = target panel X, r1 = speed, r5 = object)
 * -> r0 = signed step, r1 = distance / speed */
Next object_getPanelXStepDirAndQuot(void) {
    struct PanelXStep result = get_panel_x_step_dir_and_quot(G(BattleObject, R5), R0, R1);
    R0 = result.step;
    R1 = result.quotient;
    RETURN_TO_CALLER();
}

/* ── object_riseStep ── */
/* Move a battle object's Y and Z coordinates down by the same step (Param2 + 1).
 * Both are lowered together, which in game terms is the object rising. */
void rise_object(BattleObject *object) {
    u32 step = object->Param2 + 1;

    object->Z16 = object->Z16 - step;
    object->Y16 = object->Y16 - step;
}

/* object_riseStep(r5 = battle object) */
Next object_riseStep(void) {
    rise_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t3_0x88_80D622C ── */
/* the handlers of off_80D6244 (typed functions, called directly) */
void init_spawned_object_object_spawnInit(BattleObject *obj);
void update_sliding_object(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
void step_paused_sprite(BattleObject *obj);

/* Per-frame update of battle object type 3 #0x88: dispatch on CurState through
 * the table { object_spawnInit, battleObject_updateSlidingHit_80D62E8, object_genericDestroy }, then
 * update the object's sprite (paused-aware). */
static void update_t3_0x88(BattleObject *object, bool carry, bool overflow) {
    u32 state = object->CurState; /* byte offset into the table */

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_spawned_object_object_spawnInit(object);
        break;
    case CUR_STATE_UPDATE:
        update_sliding_object(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* out of domain: the index is outside the table */
        break;
    }
    step_paused_sprite(object);
}

Next t3_0x88_80D622C(void) {
    u32 object = R5;
    update_t3_0x88(G(BattleObject, object), CARRY_FLAG(), OVERFLOW_FLAG());
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_spawnInit ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
RenderBlindResult render_blind_for_object(BattleObject *obj_addr);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);

enum {
    SPAWN_SPRITE_LOAD_FLAGS_object_spawnInit = 0x80,
    SPAWN_SPRITE_CATEGORY_object_spawnInit = 0x10,
    SPAWN_SPRITE_INDEX_object_spawnInit = 0x54,
    SPAWN_SELF_COLLISION_TYPE = 0x13,
    SPAWN_TARGET_COLLISION_TYPE = 0x14,
    SPAWN_HIT_MODIFIER = 3,
    SPAWN_HIT_EFFECT_object_spawnInit = 6,
    HP_ENTRIES_PER_VARIANT = 4
};

/* Spawn setup of a battle object: position it, load its sprite, create its
 * collision data and set its HP. Frees the object if no collision data is left. */
void init_spawned_object_object_spawnInit(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    set_coordinates_from_panels(obj);

    /* Param3 lowers Z from zero and shifts Y by the same amount */
    obj->Z16 = 0;
    u32 height = obj->Param3;
    obj->Z16 = obj->Z16 - height;
    obj->Y16 = obj->Y16 - height;

    /* load and set up the sprite */
    load_object_sprite_sprite_load(SPAWN_SPRITE_LOAD_FLAGS_object_spawnInit, SPAWN_SPRITE_CATEGORY_object_spawnInit,
                                   SPAWN_SPRITE_INDEX_object_spawnInit, header);
    set_sprite_shadow_flags(header);
    obj->Flags = obj->Flags | OBJECT_FLAG_VISIBLE;

    u32 anim = dword_80D62E4[obj->Param2];
    obj->CurAnim = anim;
    obj->CurAnimCopy = anim;
    set_sprite_animation_sprite_setAnimation(header, anim);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(0, header);
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    render_blind_for_object(obj);

    CollisionData *collision = create_collision_data(obj).data;
    if (collision == NULL) {
        /* no collision data available: give the object back */
        release_battle_object_memory(obj);
        return;
    }

    u32 frozen_self_flags = SPAWN_TARGET_COLLISION_TYPE;
    setup_collision_data_reporting_frozen_flags(collision, obj, obj, SPAWN_SELF_COLLISION_TYPE,
                                                SPAWN_TARGET_COLLISION_TYPE, SPAWN_HIT_MODIFIER, &frozen_self_flags);
    set_collision_hit_effect(obj, SPAWN_HIT_EFFECT_object_spawnInit);
    clear_collision_region_object_clearCollisionRegion(obj);
    present_collision_data(obj);

    /* HP table: one row per Param2 variant, one entry per Param1 */
    u32 hp = byte_80D6214[obj->Param2 * HP_ENTRIES_PER_VARIANT + obj->Param1];
    obj->HP = hp;
    obj->MaxHP = hp;

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* object_spawnInit(r5 = battle object) */
Next object_spawnInit(void) {
    u32 object = R5;
    init_spawned_object_object_spawnInit(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateSlidingHit_80D62E8 ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
DamageOutcome basic_handle_battle_object_damage(u32 kind, u32 spawnArg2, BattleObject *object);
u32 burst_on_panel(BattleObject *obj, u32 soundArg);
RenderBlindResult render_blind_for_object(BattleObject *obj_addr);
void spawn_effect_over_object(BattleObject *object);
u32 battle_time_stop_flag(void);
SlideXStep slide_object_x(BattleObject *obj);
u32 present_collision_data(BattleObject *battle_object);

enum { SLIDER_OWNER_ACTION = 0xC }; /* the related object's action during which it slides */

static void end_slider(BattleObject *slider) {
    clear_collision_region_object_clearCollisionRegion(slider);
    slider->CurState = CUR_STATE_DESTROY;
}

/* Per-frame update of an object that slides over the field while its related object attacks: apply its
 * damage, slide on (not during time stop) and put its collision back. A hit of its opponent's side takes
 * its collision region away. It bursts when its HP run out, goes with an effect when the attack of the
 * related object is over, and vanishes at the end of the battle. */
void update_sliding_object(BattleObject *slider) {
    remove_collision_data_object_removeCollisionData(slider);
    spawn_collision_effect(slider);

    if (check_battle_over().result != 0) {
        end_slider(slider);
        return;
    }
    if ((s32)basic_handle_battle_object_damage(0, 0, slider).result < 0) {
        burst_on_panel(slider, 0);
        end_slider(slider);
        return;
    }
    render_blind_for_object(slider);
    if (slider->RelatedObject1Ptr->CurAction != SLIDER_OWNER_ACTION) {
        spawn_effect_over_object(slider);
        end_slider(slider);
        return;
    }

    if ((slider->CollisionDataPtr->FlagsFromCollision & byte_80D635C[slider->Alliance]) != 0) {
        clear_collision_region_object_clearCollisionRegion(slider);
    }
    if (battle_time_stop_flag() == 0 && slider->CurAction == 0) { /* the handler table has one entry */
        slide_object_x(slider);
    }
    present_collision_data(slider);
}

/* battleObject_updateSlidingHit_80D62E8(r5 = battle object) */
Next battleObject_updateSlidingHit_80D62E8(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    update_sliding_object(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_slideXUpdate ── */
u32 set_panels_from_object(BattleObject *obj);
PanelMoveX plan_panel_move_x(u32 targetPanelX, u32 speed, BattleObject *object);
u32 is_object_panel_flagged_or_off_grid(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
void spawn_effect_over_object(BattleObject *object);

enum { SLIDE_COLLISION_REGION_battle_slideXUpdate = 1 };

/* What one update of the slide leaves for its caller. */

/* First frame: pick the horizontal velocity and lifetime of the slide. */
static void slide_x_init(BattleObject *obj) {
    obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;

    u32 alliance = obj->Alliance;
    u32 target_panel_x = dword_80D63F8[alliance];
    u32 speed_index = obj->Param1;
    u32 speed = byte_80D63E4[speed_index];

    PanelMoveX move = plan_panel_move_x(target_panel_x, speed, obj);
    obj->XVelocity = move.velocityX;
    obj->Timer = move.frames;
}

/* Slide a battle object sideways, moving its collision region with it. The object
 * is destroyed when its timer runs out or its panel check comes back zero. */
SlideXStep slide_object_x(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        slide_x_init(obj);
    }

    obj->XCoord += obj->XVelocity;

    if (is_object_panel_flagged_or_off_grid(obj) != 0) {
        u32 old_panel_x = obj->PanelX;
        u32 second_value;

        if (obj->CollisionDataPtr->FlagsFromCollision != 0) {
            clear_collision_region_object_clearCollisionRegion(obj);
        }

        set_panels_from_object(obj);
        update_collision_panels_object_updateCollisionPanels(obj);

        call_object_isValidPanel_result_object_isCurrentPanelValid panel = check_current_panel(obj);
        second_value = panel.resultY;
        if (panel.resultX == 0) {
            clear_collision_region_object_clearCollisionRegion(obj);
            second_value = 0;
        } else if (obj->PanelX != old_panel_x) {
            /* entered a new column */
            second_value =
                set_collision_region_object_setCollisionRegion(obj, SLIDE_COLLISION_REGION_battle_slideXUpdate);
        }

        /* tick the lifetime */
        u32 timer = obj->Timer;
        obj->Timer = timer - 1;
        if (timer != 0) {
            return (SlideXStep){timer - 1, second_value, true, false};
        }
    } else {
        spawn_effect_over_object(obj);
    }

    clear_collision_region_object_clearCollisionRegion(obj);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return (SlideXStep){CUR_STATE_DESTROY, 0, false, false};
}

Next battle_slideXUpdate(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, return_address = LR;
    R1 = slide_object_x(G(BattleObject, R5)).second_value;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── aiAttack_spawnChildAttackAtPanel_80D63FC ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    CHILD_ATTACK_SPAWN_INDEX = 0x88, /* type-3 object spawned as the child attack */
    CHILD_ATTACK_OBJECT_FLAG = 0x10  /* header flag set on the spawned child */
};

/* What the spawn leaves for the caller: the target panel if nothing was spawned,
 * else the flag bit that was set and the child's resulting header flags. */

/* Spawn a child attack object on behalf of `parent`, at the given panel with the given
 * element. It inherits the parent's alliance and facing direction. Nothing is set up
 * if no object could be spawned. */
ChildAttackSpawnValues spawn_child_attack_at_panel_80D63FC(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z,
                                                           u32 spawn_params, u32 damage, BattleObject *parent) {
    SpawnedBattleObject spawn = spawn_type3(CHILD_ATTACK_SPAWN_INDEX, panel_y, element, spawn_z, spawn_params);

    if (spawn.object == NULL) {
        return (ChildAttackSpawnValues){panel_x, panel_y};
    }

    BattleObject *child = spawn.object;
    child->PanelX = panel_x;
    child->PanelY = panel_y;
    child->Element = element;
    child->RelatedObject1Ptr = parent;
    child->DamageAndStaminaDamageCounterDisabler = damage;
    child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;

    u32 flags = child->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    child->Flags = flags;

    return (ChildAttackSpawnValues){CHILD_ATTACK_OBJECT_FLAG, flags};
}

/* aiAttack_spawnChildAttackAtPanel_80D63FC(r0 = panel X, r1 = panel Y, r2 = element, r3, r4, r5 = parent object,
 * r6 = damage) -> r1, r2, r5 */
Next aiAttack_spawnChildAttackAtPanel_80D63FC(void) {
    u32 parent = R5;
    ChildAttackSpawnValues out = spawn_child_attack_at_panel_80D63FC(R0, R1, R2, R3, R4, R6, G(BattleObject, parent));
    R1 = out.panel_x_or_flag_bit;
    R2 = out.panel_y_or_flags;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battle_slideXComputeVelocity_80D6424 ── */
/* Width of one battle panel in pixels, as 16.16 fixed point. */
#define PANEL_WIDTH_FIXED_sub_80D6424 (0x28u << 16)

/* BIOS Div (svc 6): signed quotient of numerator / denominator. */
static u32 bios_div_sub_80D6424(u32 numerator, u32 denominator) {
    return bios_divide(numerator, denominator).quotient;
}

/* Plan a horizontal move from the object's panel column to targetPanelX at the
 * given speed (16.16 fixed-point pixels per frame). */
PanelMoveX plan_panel_move_x(u32 targetPanelX, u32 speed, BattleObject *object) {
    PanelMoveX move;
    s32 columnOffset = object->PanelX - targetPanelX;
    u32 distance;

    /* Move left if the object is at or right of the target, otherwise right. */
    move.velocityX = columnOffset < 0 ? speed : 0u - speed;

    distance = columnOffset < 0 ? 0u - columnOffset : columnOffset;
    move.frames = bios_div_sub_80D6424(PANEL_WIDTH_FIXED_sub_80D6424 * distance, speed);
    return move;
}

/* battle_slideXComputeVelocity_80D6424(r0 = target panel X, r1 = speed, r5 = battle object)
 *   -> r0 = X velocity, r1 = travel frames */
Next battle_slideXComputeVelocity_80D6424(void) {
    PanelMoveX move = plan_panel_move_x(R0, R1, G(BattleObject, R5));
    R0 = move.velocityX;
    R1 = move.frames;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnHitAndEffectsOnPanels_80D644E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80D644E(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_sub_80D644E;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_sub_80D644E call_object_getCoordinatesForPanels_sub_80D644E(
    u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_sub_80D644E){result.x, result.y};
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_sub_80D644E(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

enum {
    BURST_VARIANT_WITH_RING = 2, /* only this Param2 variant hits the surrounding panels */
    RING_PANEL_COUNT = 8,
    BURST_EFFECT_PARAMS = 0,
    BURST_REGION_ELEMENT = 1,
    BURST_REGION_SPAWN_ARG = 0,
    BURST_REGION_PARAMS = 0x48050101,
    BURST_REGION_HIT_ARG = 3 /* second value the region spawner takes besides the damage */
};

/* Damage of the ring's collision regions, chosen by Param1. */
static u32 burst_region_damage(const BattleObject *obj) {
    return byte_80D64EC[obj->Param1];
}

/* Spawn the burst effect on a panel, at the object's height. */
static void spawn_burst_effect(BattleObject *obj, u32 panelX, u32 panelY) {
    call_object_getCoordinatesForPanels_result_sub_80D644E pos =
        call_object_getCoordinatesForPanels_sub_80D644E(panelX, panelY);

    spawn_effect_object_0(pos.x, pos.y, obj->ZCoord, BURST_EFFECT_PARAMS);
}

/* Play the burst's sound and show it on the object's panel. The ring variant then also
 * attacks every valid panel around it, each with its own effect. */
u32 burst_on_panel(BattleObject *obj, u32 soundArg) {
    u32 result;
    u32 i;

    call_PlaySoundEffect_sub_80D644E(off_80D6500[obj->Param2], soundArg);

    spawn_burst_effect(obj, obj->PanelX, obj->PanelY);

    result = obj->Param2;
    if (result != BURST_VARIANT_WITH_RING) {
        return result;
    }

    for (i = 0; i < RING_PANEL_COUNT; i++) {
        /* signed (dx, dy) pairs for the eight neighbouring panels */
        const Rec_byte_80D64D0 *offset = &byte_80D64D0[i];
        u32 panelX = obj->PanelX + offset->unk_00;
        u32 dy = offset->unk_01;
        u32 panelY = obj->PanelY + dy;

        if (call_object_isValidPanel_sub_80D644E(panelX, panelY) == 0) {
            continue;
        }

        spawn_collision_region_impl(panelX, panelY, BURST_REGION_ELEMENT, BURST_REGION_SPAWN_ARG, BURST_REGION_PARAMS,
                                    obj, burst_region_damage(obj), BURST_REGION_HIT_ARG);

        spawn_burst_effect(obj, panelX, panelY);
    }

    return result;
}

/* battleObject_spawnHitAndEffectsOnPanels_80D644E(r5 = object, r2 = sound argument) */
Next battleObject_spawnHitAndEffectsOnPanels_80D644E(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7; /* the callees leave these changed */
    burst_on_panel(G(BattleObject, R5), R2);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_isPanelFlaggedOrOffGrid ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPosition_convertXYToPanelXY_800E258 position_to_panel(s32 x, s32 y);
typedef struct {
    u32 column;
    u32 row;
} call_convertXYToPanelXY_800E258_result_object_isPanelFlaggedOrOffGrid;
/* generated wrapper: convertXYToPanelXY_800E258 calls its typed function position_to_panel directly (C values, no guest registers) */
static inline call_convertXYToPanelXY_800E258_result_object_isPanelFlaggedOrOffGrid
call_convertXYToPanelXY_800E258_object_isPanelFlaggedOrOffGrid(u32 r0, u32 r1) {
    PanelPosition_convertXYToPanelXY_800E258 result = position_to_panel((s32)r0, (s32)r1);
    return (call_convertXYToPanelXY_800E258_result_object_isPanelFlaggedOrOffGrid){result.column, result.row};
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_object_isPanelFlaggedOrOffGrid(u32 object, u32 aux, u32 wanted_set,
                                                                                  u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_object_isPanelFlaggedOrOffGrid(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

/* Check the panel under a battle object.
 * Returns the panel X if the panel matches the flag parameters (nonzero check result),
 * otherwise 1 if the panel is off the grid, and 0 if it is not. */
u32 is_object_panel_flagged_or_off_grid(BattleObject *object) {
    call_convertXYToPanelXY_800E258_result_object_isPanelFlaggedOrOffGrid panel =
        call_convertXYToPanelXY_800E258_object_isPanelFlaggedOrOffGrid(object->XCoord, object->YCoord);
    u32 required_flags = dword_80D653C;
    u32 forbidden_flags = dword_80D6540;
    u32 flagged = call_object_checkPanelParameters_object_isPanelFlaggedOrOffGrid(panel.column, panel.row,
                                                                                  required_flags, forbidden_flags);

    /* the original restores r0 (panel X) after testing the check result */
    if (flagged != 0) {
        return panel.column;
    }

    return call_object_isValidPanel_object_isPanelFlaggedOrOffGrid(panel.column, panel.row) == 0;
}

/* object_isPanelFlaggedOrOffGrid(r5 = battle object) -> r0 */
Next object_isPanelFlaggedOrOffGrid(void) {
    R0 = is_object_panel_flagged_or_off_grid(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnEffectAtPosition_80D6544 ── */
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum {
    SPAWNED_EFFECT_ID = 0x12,
    SPAWNED_EFFECT_HEIGHT = 0x100000 /* 16 pixels (16.16 fixed point) */
};

/* Spawn effect object 0x12 at this battle object's X/Y position, raised 16 pixels. */
void spawn_effect_over_object(BattleObject *object) {
    u32 x = object->XCoord;
    u32 y = object->YCoord;

    spawn_effect_object_0(x, y, SPAWNED_EFFECT_HEIGHT, SPAWNED_EFFECT_ID);
}

/* battleObject_spawnEffectAtPosition_80D6544(r5 = battle object); the caller's r4 and r5 are kept */
Next battleObject_spawnEffectAtPosition_80D6544(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    spawn_effect_over_object(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── t3_0xac_80DAE94 ── */
/* the handlers of off_80DAEB8 (typed functions, called directly) */
void init_emerging_object(BattleObject *obj);
void step_wait_for_related_action(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* the sprite updates */
void step_paused_sprite(BattleObject *obj);
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow);

/* Per-frame update of a type-3 battle object: step its state machine, then advance
 * its sprite. A nonzero Param1 means the sprite keeps animating during time stop. */
static void update_t3_object(BattleObject *obj, u32 entry_palette_record, u32 entry_last_value) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE: /* state init emerge sprite */
        init_emerging_object(obj);
        break;
    case CUR_STATE_UPDATE:
        step_wait_for_related_action(obj);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default: /* out of domain: not an entry of the handler table */
        break;
    }

    /* The sprite update starts with the carry and overflow of the Param1 == 0 test. */
    if (obj->Param1 == 0) {
        step_paused_sprite(obj);
    } else {
        advance_sprite_timestop((ObjectHeader *)obj, (ObjectHeader *)obj, obj, entry_palette_record, entry_last_value,
                                true, false);
    }
}

/* t3_0xac_80DAE94(r5 = object); r5 stays the object */
Next t3_0xac_80DAE94(void) {
    u32 object_addr = R5;
    update_t3_object(G(BattleObject, R5), R2, R3);
    R5 = object_addr;
    RETURN_TO_CALLER();
}

/* ── battleObject_initEmergeSprite_80DAEC4 ── */
/* Arguments of the sprite load for the emerging object. */
enum {
    EMERGE_SPRITE_LOAD_FLAGS = 0x80,
    EMERGE_SPRITE_CATEGORY = 0x10,
    EMERGE_SPRITE_INDEX = 0x54,
};

/* Starting actions: paused on the panel when Param1 is 0, otherwise animating. */
enum {
    EMERGE_ACTION_ANIMATE = 0,
    EMERGE_ACTION_PAUSED = 4,
};

void set_coordinates_from_panels(BattleObject *battleObject);
void sink_object_by_param2(BattleObject *object_addr);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
RenderBlindResult render_blind_for_object(BattleObject *obj_addr);

/* Set up a newly spawned battle object: place it on its panel, sink it, load its sprite and
 * enter the update state. Param1 picks the starting action. */
void init_emerging_object(BattleObject *obj) {
    set_coordinates_from_panels(obj);
    obj->Z16 = 0;
    sink_object_by_param2(obj);

    ObjectHeader *header = (ObjectHeader *)obj;
    load_object_sprite_sprite_load(EMERGE_SPRITE_LOAD_FLAGS, EMERGE_SPRITE_CATEGORY, EMERGE_SPRITE_INDEX, header);
    set_sprite_no_shadow(header);
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* start on animation 0 with palette 0, facing the object's side */
    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(0, header);
    u32 facing = read_object_flip(obj).flipped;
    set_sprite_flip_sprite_setFlip(facing, (uintptr_t)obj);
    render_blind_for_object(obj);

    u8 startPaused = obj->Param1 == 0;
    obj->CurState = CUR_STATE_UPDATE;
    obj->CurAction = startPaused ? EMERGE_ACTION_PAUSED : EMERGE_ACTION_ANIMATE;
    obj->CurPhaseAndPhaseInitialized = 0;
}

Next battleObject_initEmergeSprite_80DAEC4(void) {
    init_emerging_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objStepWaitForRelatedAction ── */
BattleOverResult check_battle_over(void);
RenderBlindResult render_blind_for_object(BattleObject *obj_addr);
u32 battle_time_stop_flag(void);
void spawn_effect_at_object_battle_spawnEffect0AtSelf(BattleObject *object);
WaitResult_object_waitThenEndAction wait_then_end_action(BattleObject *object, u32 incomingValue);
LungeUpdateResult update_front_lunge(BattleObject *object);

enum {
    ANY_RELATED_ACTION = 0xFF,  /* Param4: do not check the related object's action */
    ACTION_STEP_WAIT = 0,       /* CurAction: wait, then end the action */
    ACTION_STEP_FRONT_LUNGE = 4 /* CurAction: front lunge dash */
};

/* Destroy the object, leaving an effect where it was. */
static void destroy_with_effect(BattleObject *object) {
    spawn_effect_at_object_battle_spawnEffect0AtSelf(object);
    object->CurState = CUR_STATE_DESTROY;
}

/* Battle object step that runs its action only while the related object is in the action
 * given by Param4 (0xFF = any). The object is destroyed if the battle ends or the related
 * object leaves that action. With Param1 clear, it also pauses during time stop. */
void step_wait_for_related_action(BattleObject *object) {
    if (check_battle_over().result != 0) {
        destroy_with_effect(object);
        return;
    }

    render_blind_for_object(object);

    u32 relatedAction = object->RelatedObject1Ptr->CurAction;
    u32 requiredAction = object->Param4;
    if (requiredAction != ANY_RELATED_ACTION && relatedAction != requiredAction) {
        destroy_with_effect(object);
        return;
    }

    bool runsDuringTimeStop = object->Param1 != 0;
    if (!runsDuringTimeStop && battle_time_stop_flag() != 0) {
        return;
    }

    u32 actionOffset = object->CurAction;
    u32 handler = off_80DAF6C[actionOffset / sizeof(*off_80DAF6C)];
    switch (actionOffset) {
    case ACTION_STEP_WAIT:
        wait_then_end_action(object, handler);
        break;
    case ACTION_STEP_FRONT_LUNGE:
        update_front_lunge(object);
        break;
    default: /* past the end of the table: never happens */
        break;
    }
}

/* battle_objStepWaitForRelatedAction(r5 = battle object) */
Next battle_objStepWaitForRelatedAction(void) {
    u32 object = R5;
    step_wait_for_related_action(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── object_waitThenEndAction ── */
/* Phase value set once the wait timer has been started. */
#define WAIT_PHASE_COUNTING_object_waitThenEndAction 4
/* Action the object switches to when the wait is over. */
#define ACTION_AFTER_WAIT_object_waitThenEndAction 4

/* Wait for Param3 frames, then end the current action.
 * The first call only starts the timer; each later call counts it down by one. */
WaitResult_object_waitThenEndAction wait_then_end_action(BattleObject *object, u32 incomingValue) {
    WaitResult_object_waitThenEndAction result;

    if (object->CurPhase == 0) {
        u32 waitFrames;

        /* first frame: mark the phase as counting and start the timer */
        object->CurPhase = WAIT_PHASE_COUNTING_object_waitThenEndAction;
        waitFrames = object->Param3;
        object->Timer = waitFrames;

        result.framesLeft = waitFrames;
        result.phaseOrIncoming = WAIT_PHASE_COUNTING_object_waitThenEndAction;
        result.nzValue = WAIT_PHASE_COUNTING_object_waitThenEndAction;
    } else {
        u32 remaining = object->Timer - 1;

        object->Timer = remaining;

        if ((s32)remaining <= 0) {
            /* time is up: switch action and restart its phase state */
            object->CurAction = ACTION_AFTER_WAIT_object_waitThenEndAction;
            object->CurPhaseAndPhaseInitialized = 0;
            remaining = 0;
        }

        result.framesLeft = remaining;
        result.phaseOrIncoming = incomingValue;
        result.nzValue = remaining;
    }

    return result;
}

/* object_waitThenEndAction(battle object in R5, incoming value in R1) */
Next object_waitThenEndAction(void) {
    WaitResult_object_waitThenEndAction result = wait_then_end_action(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_stepFrontLungeDash_80DAF98 ── */
PanelPosition_convertXYToPanelXY_800E258 position_to_panel(s32 x, s32 y);
typedef struct {
    u32 column;
    u32 row;
} call_convertXYToPanelXY_800E258_result_sub_80DAF98;
/* generated wrapper: convertXYToPanelXY_800E258 calls its typed function position_to_panel directly (C values, no guest registers) */
static inline call_convertXYToPanelXY_800E258_result_sub_80DAF98 call_convertXYToPanelXY_800E258_sub_80DAF98(u32 r0,
                                                                                                             u32 r1) {
    PanelPosition_convertXYToPanelXY_800E258 result = position_to_panel((s32)r0, (s32)r1);
    return (call_convertXYToPanelXY_800E258_result_sub_80DAF98){result.column, result.row};
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_sub_80DAF98(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_sub_80DAF98(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_sub_80DAF98(BattleObject *obj) {
    set_panels_from_object(obj);
}

FrontLunge start_front_lunge(BattleObject *object);
void spawn_collision_region_at_object(BattleObject *object);
void spawn_effect_at_object_battle_spawnEffect0AtSelf(BattleObject *object);

/* Update of a front-lunging attack object: start the lunge, then slide along X each frame
 * until the timer runs out, it leaves the field or it reaches a panel that stops it.
 * No caller reads the returned record, so it is left empty. */
LungeUpdateResult update_front_lunge(BattleObject *object) {
    const LungeUpdateResult no_result = {0};

    if (object->CurPhase == 0) {
        object->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        start_front_lunge(object);
        return no_result;
    }

    u32 old_panel_x = object->PanelX;

    /* move horizontally and find the panel now underneath */
    object->XCoord = object->XVelocity + object->XCoord;
    call_convertXYToPanelXY_800E258_result_sub_80DAF98 panel =
        call_convertXYToPanelXY_800E258_sub_80DAF98(object->XCoord, object->YCoord);

    bool blocked = false;
    if (call_object_isValidPanel_sub_80DAF98(panel.column, panel.row) != 0) {
        /* Param1 selects the pair of panel conditions the object may pass over */
        const Rec_byte_80DB004 *params = &byte_80DB004[object->Param1];
        blocked =
            call_object_checkPanelParameters_sub_80DAF98(panel.column, panel.row, params->unk_00, params->unk_04) == 0;
    }

    if (blocked) {
        /* hit something it cannot pass: leave an effect and destroy the object */
        spawn_effect_at_object_battle_spawnEffect0AtSelf(object);
    } else {
        call_object_setPanelsFromCoordinates_sub_80DAF98(object);

        /* entering a new column places a new hit region there */
        if (object->PanelX != old_panel_x) {
            spawn_collision_region_at_object(object);
        }

        s32 remaining = object->Timer - 1;
        object->Timer = remaining;
        if (remaining > 0) {
            return no_result;
        }
    }

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return no_result;
}

/* battleObject_stepFrontLungeDash_80DAF98(r5 = battle object) */
Next battleObject_stepFrontLungeDash_80DAF98(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    update_front_lunge(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedChildObject ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

#define LINKED_CHILD_OBJECT_ID 0xAC

/* Spawn a type-3 object linked to `parent`, facing the same way and on the same side.
 * panelY, element, spawnArg3 and spawnArg4 are handed to the spawn unchanged; the first
 * two double as the child's panel Y and element. The child also takes the caller's
 * damage word and extra vars word. */
LinkedChildResult spawn_linked_child_object(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                            BattleObject *parent, u32 damageWord, u32 extraVars) {
    SpawnedBattleObject spawned = spawn_type3(LINKED_CHILD_OBJECT_ID, panelY, element, spawnArg3, spawnArg4);
    LinkedChildResult result = {(uintptr_t)spawned.object, (uintptr_t)parent};

    if (spawned.object != NULL) {
        BattleObject *child = spawned.object;

        child->PanelX = panelX;
        child->PanelY = panelY;
        child->Element = element;
        child->RelatedObject1Ptr = parent;
        child->DamageAndStaminaDamageCounterDisabler = damageWord;
        child->ExtraWord60 = extraVars;
        child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        child->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    }
    return result;
}

/* battle_spawnLinkedChildObject(r0 = panel X, r1 = panel Y, r2 = element, r3, r4 = spawn args,
 *                               r5 = parent object, r6 = damage word, r7 = extra vars)
 * -> r0 = child or 0 */
Next battle_spawnLinkedChildObject(void) {
    LinkedChildResult result = spawn_linked_child_object(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, R7);
    R0 = result.child;
    R5 = result.parent;
    RETURN_TO_CALLER();
}

/* ── battle_spawnEffect0AndSetObjectState8_80DB03E ── */
/*
 * battle_spawnEffect0AndSetObjectState8_80DB03E: Proposed name: battleObject_playRemovalEffectSetState8_80DB03E. Plays the self effect at the
 * object's position and sets its state byte to 8, which looks like a removal or exit step.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it gregar, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080DB03E-080DB04C
 * THUMB, bn6f asm31.s:82093). Contract: inputs r0 lr; outputs r1 r2 r3 r4 r5 r6 r7 lr.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80DB03E_typed) */
static Next L_battle_spawnEffect0AndSetObjectState8_80DB03E(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R5 = r5;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r5 = R5, lr = LR;
    /* 080DB03E: push {r5,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r5);
        ST32(a + 4, lr);
    }
    /* 080DB040: mov r5, r0 */
    r5 = r0;
    /* 080DB042: bl battle_spawnEffect0AtSelf */
    {
        R5 = r5;
        LR = (u32)0x80DB046 | 1u;
        CALL_LEAF(battle_spawnEffect0AtSelf, 0x80DB046);
        lr = LR;
        RET_ASSERT(0x80DB046);
    }
    /* 080DB046: mov r0, #8 */
    r0 = 8;
    /* 080DB048: strb r0, [r5,#8] */
    ST8(r5 + 8, r0);
    /* 080DB04A: pop {r5,pc} */
    {
        u32 a = SP;
        r5 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (gregar); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_80DB03E_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_battle_spawnEffect0AndSetObjectState8_80DB03E);
    LR = return_address;
}

/*
 * battle_spawnEffect0AndSetObjectState8_80DB03E(r0 = a0) -> nothing. The other results its contract lists (r1 r2 r3 r4 r5 r6 r7 lr) stay in the
 * guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_spawnEffect0AndSetObjectState8_80DB03E(void) {
    sub_80DB03E_typed(R0);
    return DONE;
}

/* ── object_startFrontLunge ── */
FrontDirection front_direction_of(BattleObject *obj);

#define PANEL_WIDTH_FIXED_object_startFrontLunge (0x28 << 16) /* one panel is 40 pixels, in 16.16 fixed point */

enum {
    ALLIANCE_0_LUNGE_END_COLUMN = 7, /* just past the right end of the field */
    ALLIANCE_1_LUNGE_END_COLUMN = 0  /* just past the left end of the field */
};

/* Start a forward lunge: move at the speed held in ExtraVars toward the front,
 * and time it to reach the column just off the opposing end of the field. */
FrontLunge start_front_lunge(BattleObject *object) {
    FrontLunge lunge;
    u32 facing = front_direction_of(object).facing_multiplier;
    u32 speed = object->ExtraWord60;
    s32 targetColumn;
    s32 columns;

    object->XVelocity = facing * speed;

    /* each side lunges toward the opposing end of the field */
    targetColumn = (object->Alliance == 0) ? ALLIANCE_0_LUNGE_END_COLUMN : ALLIANCE_1_LUNGE_END_COLUMN;
    columns = targetColumn - object->PanelX;
    if (columns < 0) {
        columns = -columns;
    }

    lunge.distance = columns * PANEL_WIDTH_FIXED_object_startFrontLunge;
    lunge.frames = bios_divide(lunge.distance, speed).quotient;
    object->Timer = lunge.frames;
    return lunge;
}

/* object_startFrontLunge(r5 = object) */
Next object_startFrontLunge(void) {
    FrontLunge lunge = start_front_lunge(G(BattleObject, R5));
    R0 = lunge.frames;
    R2 = PANEL_WIDTH_FIXED_object_startFrontLunge;
    SET_FLAGS_ADD(lunge.distance, 0); /* N/Z from the distance, C and V clear */
    RETURN_TO_CALLER();
}

/* ── object_spawnCollisionRegionAtBattleObject ── */
DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

/* generated wrapper: object_spawnDimmingCollisionRegion calls its typed function spawn_dimming_region directly (C values, no guest registers) */
static inline void call_object_spawnDimmingCollisionRegion_object_spawnCollisionRegionAtBattleObject(
    u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4, BattleObject *spawn_arg5,
    u32 spawn_arg6, u32 spawn_arg7) {
    spawn_dimming_region(spawn_arg0, spawn_arg1, spawn_arg2, spawn_arg3, spawn_arg4, spawn_arg5, spawn_arg6,
                         spawn_arg7);
}

/* Packed collision-region settings passed to both spawn routines */
#define COLLISION_REGION_SETTINGS 0x6050A01

/* Spawn a collision region on the panel of a battle object, using the object's
 * element. A nonzero Param1 selects the dimming (time-stop) variant, which is
 * given the object's damage and its own colour word from the ROM. The normal
 * variant takes both of those from what the entry point loads beforehand. */
void spawn_collision_region_at_object(BattleObject *object) {
    bool dimming = object->Param1 != 0;

    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    u32 element = object->Element;

    u32 damage = object->DamageAndStaminaDamageCounterDisabler;
    if (!dimming) {
        spawn_collision_region_impl(panel_x, panel_y, element, 0, COLLISION_REGION_SETTINGS, object, damage,
                                    dword_80DB0B4);
    } else {
        u32 region_colors = dword_80DB0B8;
        call_object_spawnDimmingCollisionRegion_object_spawnCollisionRegionAtBattleObject(
            panel_x, panel_y, element, 0, COLLISION_REGION_SETTINGS, object, damage, region_colors);
    }
}

/* object_spawnCollisionRegionAtBattleObject(r5 = battle object) */
Next object_spawnCollisionRegionAtBattleObject(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7; /* the callees leave these changed */
    spawn_collision_region_at_object(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_sinkObjectByParam2 ── */
/* Lower the battle object's Z and Y positions by Param2 + 1 units. */
static void sink_battle_object(BattleObject *object) {
    u32 amount = object->Param2 + 1;

    object->Z16 -= amount;
    object->Y16 -= amount;
}

/* register form: Existing cross-file callers pass a guest address as u32,
 * so this exported interface must convert it to a BattleObject pointer. */
void sink_object_by_param2(BattleObject *object_addr) {
    sink_battle_object(object_addr);
}

/* battle_sinkObjectByParam2(r5 = battle object) */
Next battle_sinkObjectByParam2(void) {
    sink_battle_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnEffect0AtSelf ── */
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum {
    SELF_EFFECT_Z = 16 << 16, /* height of the spawned effect: 16.0 in 16.16 fixed point */
    SELF_EFFECT_PARAMS = 0x12 /* effect parameters: effect #0x12 */
};

/* Spawn effect #0x12 (a type-1 EffectObject) at this battle object's X/Y position,
 * at a fixed height. */
void spawn_effect_at_object_battle_spawnEffect0AtSelf(BattleObject *object) {
    u32 x = object->XCoord;
    u32 y = object->YCoord;

    spawn_effect_object_0(x, y, SELF_EFFECT_Z, SELF_EFFECT_PARAMS);
}

/* battle_spawnEffect0AtSelf(r5 = battle object); r4 and r5 are preserved */
Next battle_spawnEffect0AtSelf(void) {
    u32 saved_r4 = R4;
    u32 object = R5;
    spawn_effect_at_object_battle_spawnEffect0AtSelf(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = object;
    RETURN_TO_CALLER();
}
