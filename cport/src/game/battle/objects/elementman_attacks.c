/*
 * battle/objects/elementman_attacks.c
 * Attack objects of ElementMan, used by the enemy and by the chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x8d_80D6BD4 ── */
u32 init_behind_facing_sprite(BattleObject *obj);
void tick_single_action(BattleObject *object, u32 handler_arg);
void destroy_object_sub_80D6D10(BattleObject *object);
void step_paused_sprite(BattleObject *obj);
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);

/* Per-frame update of battle object type 3, index 0x8d: run the current state
 * (init, single action tick or destroy), then advance its sprite. */
static void update_object_0x8d(BattleObject *object, u32 handler_arg) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_behind_facing_sprite(object);
        break;
    case CUR_STATE_UPDATE:
        tick_single_action(object, handler_arg);
        break;
    case CUR_STATE_DESTROY:
        destroy_object_sub_80D6D10(object);
        break;
    default: /* no such state: past the end of the handler table */
        break;
    }

    /* Param1 selects whether the sprite keeps animating during pause or timestop. */
    if (object->Param1 == 0) {
        /* The zero and false arguments only feed the sprite step's leftover
         * results, which are not used here. */
        step_paused_sprite(object);
    } else {
        ObjectHeader *header = (ObjectHeader *)object;
        update_sprite_timestop_object_updateSpriteTimestop(header, header, object);
    }
}

Next t3_0x8d_80D6BD4(void) {
    u32 object_addr = R5;
    update_object_0x8d(G(BattleObject, R5), R2);
    R5 = object_addr;
    RETURN_TO_CALLER();
}

/* ── battle_initBehindFacingSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_initBehindFacingSprite(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_initBehindFacingSprite(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline BattleObject *call_sprite_load_battle_initBehindFacingSprite(u32 flags2, u32 category, u32 index,
                                                                           ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
    return ((BattleObject *)object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battle_initBehindFacingSprite(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battle_initBehindFacingSprite(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battle_initBehindFacingSprite(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battle_initBehindFacingSprite(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_battle_initBehindFacingSprite(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

/* How far behind its panel the sprite sits, and how high above the ground (16.16 fixed point). */
#define BEHIND_SPRITE_OFFSET 0xC00000

/* Which sprite this object loads. */
enum { BEHIND_SPRITE_LOAD_FLAGS = 0x80, BEHIND_SPRITE_CATEGORY = 0xC, BEHIND_SPRITE_INDEX = 0x31 };

/* Set up the object's sprite: place it behind the way it faces, raised off the ground,
 * load the sprite and advance the object to its update state.
 * Returns the object's address. */
u32 init_behind_facing_sprite(BattleObject *obj) {
    call_object_setCoordinatesFromPanels_battle_initBehindFacingSprite(obj);

    /* shift X opposite to the front direction */
    u32 front = call_object_getFrontDirection_battle_initBehindFacingSprite(obj);
    u32 x_offset = (0 - front) * BEHIND_SPRITE_OFFSET;
    obj->XCoord += x_offset;
    obj->ZCoord = BEHIND_SPRITE_OFFSET;

    obj = call_sprite_load_battle_initBehindFacingSprite(BEHIND_SPRITE_LOAD_FLAGS, BEHIND_SPRITE_CATEGORY,
                                                         BEHIND_SPRITE_INDEX, (ObjectHeader *)obj);
    call_sprite_noShadow_battle_initBehindFacingSprite((ObjectHeader *)obj);
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* start on animation 0 with palette 0, flipped to match the object */
    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    call_sprite_setAnimation_battle_initBehindFacingSprite(0, (ObjectHeader *)obj);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    call_sprite_setPalette_battle_initBehindFacingSprite(0, (ObjectHeader *)obj);
    u32 flip = call_object_getFlip_battle_initBehindFacingSprite(obj);
    call_sprite_setFlip_battle_initBehindFacingSprite(flip, (uintptr_t)obj);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    return (uintptr_t)obj;
}

/* battle_initBehindFacingSprite(r5 = battle object) -> r5 */
Next battle_initBehindFacingSprite(void) {
    R5 = init_behind_facing_sprite(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectTickSingleAction ── */
void sliding_object_update(BattleObject *obj, u32 r2);
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);

enum {
    PARAM1_IGNORES_TIME_STOP = 1,
    ACTION_SLIDE = 0, /* byte offset into the action table */
};

/* Per-frame update of a battle object that has a single action table.
 * When the battle-over check returns nonzero the object is switched to its
 * destroy state. Otherwise its current action runs, except during time stop,
 * which only objects with Param1 == PARAM1_IGNORES_TIME_STOP ignore.
 * handler_arg is handed on unchanged to the action handler. */
void tick_single_action(BattleObject *object, u32 handler_arg) {
    if (check_battle_over().result != 0) {
        /* Word write: also resets the action, phase and phase-initialized bytes. */
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    if (object->Param1 != PARAM1_IGNORES_TIME_STOP && battle_time_stop_flag() != 0) {
        return;
    }

    /* CurAction is a byte offset into the action table. */
    switch (object->CurAction) {
    case ACTION_SLIDE:
        sliding_object_update(object, handler_arg);
        break;
    default: /* past the end of the table: does not occur */
        break;
    }
}

/* battle_objectTickSingleAction(r5 = battle object, r2 = passed to the action handler) */
Next battle_objectTickSingleAction(void) {
    tick_single_action(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_slidingObjectStateUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_slidingObjectStateUpdate(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_slidingObjectStateUpdate(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_battle_slidingObjectStateUpdate(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
u32 spawn_attack_collision_sub_80D6D3E(BattleObject *object);

highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline void call_object_highlightPanel_battle_slidingObjectStateUpdate(u32 panel, u32 arg1) {
    highlight_panel(panel, arg1);
}

enum {
    SLIDE_SPEED = 0xB0000, /* 16.16 fixed point, used for both X and Z velocity */
    SLIDE_DURATION = 0x11, /* frames the object keeps sliding */
    SLIDE_CUR_PHASE_MOVING = 4,
    SLIDE_START_SOUND = 0xC4,
    SLIDE_BLINK_BIT = 4 /* timer bit that turns the panel highlight off */
};

/* Start the slide toward the object's front and play its sound. */
static void start_slide(BattleObject *obj, u32 sound_param) {
    u32 direction;

    obj->CurPhase = SLIDE_CUR_PHASE_MOVING;
    direction = call_object_getFrontDirection_battle_slidingObjectStateUpdate(obj);
    obj->XVelocity = direction * SLIDE_SPEED;
    obj->ZVelocity = SLIDE_SPEED;
    call_PlaySoundEffect_battle_slidingObjectStateUpdate(SLIDE_START_SOUND, sound_param);
    obj->Timer = SLIDE_DURATION;
}

/* When the slide ends, spawn an effect and the attack's collision if the panel
 * under the object matches the mask for its alliance, then mark the object for
 * destruction. */
static void end_slide(BattleObject *obj) {
    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;
    u32 panel_flags = call_object_getPanelParameters_battle_slidingObjectStateUpdate(panel_x, panel_y);
    u32 alliance = obj->Alliance;
    u32 panel_mask = byte_80D6D08[alliance];

    if (panel_flags & panel_mask) {
        spawn_effect_object_0(obj->XCoord, obj->YCoord, obj->ZCoord, 0);
        spawn_attack_collision_sub_80D6D3E(obj);
    }

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Per-frame update of a sliding battle object: set up on the first frame,
 * then move it until its timer runs out. */
void sliding_object_update(BattleObject *obj, u32 sound_param) {
    u32 anim_timer;

    if (obj->CurPhase == 0) {
        start_slide(obj, sound_param);
    } else {
        s32 time_left;

        obj->XCoord = obj->XCoord + obj->XVelocity;
        obj->ZCoord = obj->ZCoord - obj->ZVelocity;

        time_left = obj->Timer - 1;
        obj->Timer = time_left;
        if (time_left <= 0) {
            end_slide(obj);
            return;
        }
    }

    /* Blink the highlight of the panel below: 4 frames on, 4 frames off. */
    anim_timer = obj->Timer2 + 1;
    obj->Timer2 = anim_timer;
    if ((anim_timer & SLIDE_BLINK_BIT) == 0) {
        call_object_highlightPanel_battle_slidingObjectStateUpdate(obj->PanelX, obj->PanelY);
    }
}

/* battle_slidingObjectStateUpdate(r5 = battle object, r2 = passed to the sound call) */
Next battle_slidingObjectStateUpdate(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    sliding_object_update(G(BattleObject, R5), R2);
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_destroyViaGenericDestructor_80D6D10 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 release_battle_object_object_genericDestroy(BattleObject *object);
/* generated wrapper: object_genericDestroy calls its typed function release_battle_object_object_genericDestroy directly (C values, no guest registers) */
static inline void call_object_genericDestroy_sub_80D6D10(BattleObject *object) {
    release_battle_object_object_genericDestroy(object);
}

/* Destroy this battle object; there is no object-specific cleanup. */
void destroy_object_sub_80D6D10(BattleObject *object) {
    call_object_genericDestroy_sub_80D6D10(object);
}

/* battleObject_destroyViaGenericDestructor_80D6D10(r5 = battle object) */
Next battleObject_destroyViaGenericDestructor_80D6D10(void) {
    destroy_object_sub_80D6D10(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject8dAtPanelWithDamage ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

#define OBJECT_8D_TYPE        0x8D
#define OBJECT_8D_HEADER_FLAG 0x10

/* Spawn battle object 0x8D for `owner` and place it on panel (panelX, panelY)
 * with the given element. It takes the given damage word and the owner's
 * alliance and facing. spawnZ and spawnParams go straight to the object spawner.
 *
 * The result holds, in order, three leftover words and the owner. If no object
 * slot is free, the words are panelX, panelY and element. Otherwise they are
 * the leftovers of the setup: the flag bit, the new header flags and the
 * owner's alliance/flip halfword. */
SpawnObject8dResult spawn_object_8d(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                    BattleObject *owner, u32 damage) {
    SpawnedBattleObject spawned = spawn_type3(OBJECT_8D_TYPE, panelY, element, spawnZ, spawnParams);

    if (spawned.object == NULL) {
        return (SpawnObject8dResult){panelX, panelY, element, (uintptr_t)owner};
    }

    BattleObject *object = spawned.object;

    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    object->DamageAndStaminaDamageCounterDisabler = damage;

    u16 allianceAndFlip = owner->AllianceAndDirectionFlip;
    object->AllianceAndDirectionFlip = allianceAndFlip;

    u8 headerFlags = object->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    object->Flags = headerFlags;
    return (SpawnObject8dResult){OBJECT_8D_HEADER_FLAG, headerFlags, allianceAndFlip, (uintptr_t)owner};
}

/* battle_spawnObject8dAtPanelWithDamage(r0 = panel X, r1 = panel Y, r2 = element,
 * r3, r4 = spawner arguments, r5 = owner, r6 = damage) */
Next battle_spawnObject8dAtPanelWithDamage(void) {
    SpawnObject8dResult result = spawn_object_8d(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R5 = result.owner;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObjectCollisionRegions_80D6D3E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 panel_y, element, spawn_flags;
    BattleObject *object;
    bool z, n, c, v;
} call_object_spawnCollisionRegion_result_sub_80D6D3E;

CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_sub_80D6D3E call_object_spawnCollisionRegion_sub_80D6D3E(
    u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5, u32 r6, u32 r7) {
    CollisionRegionResult region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result_sub_80D6D3E){
        region.panel_x, region.panel_y, region.element, region.template_object, true, false, region.flag_b != 0, false};
}

DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);
/* generated wrapper: object_spawnDimmingCollisionRegion calls its typed function spawn_dimming_region directly (C values, no guest registers) */
static inline u32 call_object_spawnDimmingCollisionRegion_sub_80D6D3E(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2,
                                                                      u32 spawn_arg3, u32 spawn_arg4,
                                                                      BattleObject *spawn_arg5, u32 spawn_arg6,
                                                                      u32 spawn_arg7) {
    spawn_dimming_region(spawn_arg0, spawn_arg1, spawn_arg2, spawn_arg3, spawn_arg4, spawn_arg5, spawn_arg6,
                         spawn_arg7);
    return (u32)(uintptr_t)spawn_arg5;
}

#define COLLISION_REGION_PARAMS_sub_80D6D3E 0x0A050101
#define COLLISION_REGION_FLAGS_sub_80D6D3E  3

/* Param1 selects whether to skip the normal collision region.
 * A normal spawn with Z clear also requests a dimming region. */
u32 spawn_attack_collision_sub_80D6D3E(BattleObject *object) {
    if (object->Param1 != 1) {
        u32 panel_x = object->PanelX;
        u32 panel_y = object->PanelY;
        u32 element = object->Element;
        u32 damage = object->DamageAndStaminaDamageCounterDisabler;

        call_object_spawnCollisionRegion_result_sub_80D6D3E region = call_object_spawnCollisionRegion_sub_80D6D3E(
            panel_x, panel_y, element, 0, COLLISION_REGION_PARAMS_sub_80D6D3E, object, damage,
            COLLISION_REGION_FLAGS_sub_80D6D3E);

        object = region.object;
        if (region.z) {
            return (uintptr_t)object;
        }
    }

    /* Read the object's current attack data for the timestop region. */
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    u32 element = object->Element;
    u32 damage = object->DamageAndStaminaDamageCounterDisabler;

    return call_object_spawnDimmingCollisionRegion_sub_80D6D3E(panel_x, panel_y, element, 0,
                                                               COLLISION_REGION_PARAMS_sub_80D6D3E, object, damage,
                                                               COLLISION_REGION_FLAGS_sub_80D6D3E);
}

/* battle_spawnObjectCollisionRegions_80D6D3E(r5 = battle object, preserved) */
Next battle_spawnObjectCollisionRegions_80D6D3E(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    spawn_attack_collision_sub_80D6D3E(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── t3_0x8e_80D6D80 ── */
void step_paused_sprite(BattleObject *obj);
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow);
void init_spawned_battle_object(BattleObject *obj);
void process_collision_frame(BattleObject *object, u32 *present_flags);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

/* CurState is a byte offset into the state handler table off_80D6DA4. */
enum {
    STATE_COLLISION = 4,
};

/* Per-frame update of battle object type 0x8E: run the current state
 * (init, collision frame or destroy), then advance its sprite. */
static void update_type_8e_object(BattleObject *obj, u32 *present_flags) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        init_spawned_battle_object(obj);
        break;
    case CUR_STATE_UPDATE:
        /* The present flags start as the collision step's own handler address.
         * The step works on the caller's word, which the steps it runs can change. */
        *present_flags = off_80D6DA4[STATE_COLLISION / sizeof(off_80D6DA4[0])];
        process_collision_frame(obj, present_flags);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default:
        break; /* past the end of the table: out of domain */
    }

    /* Param3 selects which freeze rule the sprite animation follows.
     * The palette record, last value and carry/overflow arguments only feed
     * results that nothing here uses. */
    if (obj->Param3 == 0) {
        step_paused_sprite(obj);
    } else {
        advance_sprite_timestop((ObjectHeader *)obj, (ObjectHeader *)obj, obj, 0, 0, false, false);
    }
}

/* t3_0x8e_80D6D80(r5 = battle object) -> r5 */
Next t3_0x8e_80D6D80(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6;
    update_type_8e_object(G(BattleObject, R5), &R1);
    R5 = object;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_initSpawnedBattleObject ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
u32 set_collision_status_effect(u8 status, BattleObject *object);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);

enum {
    SPAWN_Z = 8,
    SPAWN_SPRITE_LOAD_MODE_object_initSpawnedBattleObject = 0x80,
    SPAWN_SPRITE_CATEGORY_object_initSpawnedBattleObject = 0x10,
    SPAWN_SPRITE_INDEX_object_initSpawnedBattleObject = 0xF,
    SPAWN_ANIMATION = 1,
    SPAWN_PALETTE = 0,
    SPAWN_COLLISION_SELF_TYPE = 4,
    SPAWN_COLLISION_TARGET_TYPE = 5,
    SPAWN_COLLISION_HIT_MODIFIER = 3,
    SPAWN_COLLISION_STATUS_EFFECT = 0x50,
    SPAWN_COLLISION_HIT_EFFECT = 2
};

/* Set up a freshly spawned battle object: place it on its panel, load its sprite
 * and give it collision data. If no collision data can be allocated, the object
 * is freed instead. */
void init_spawned_battle_object(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;
    CollisionData *collision_data;

    /* Position */
    set_coordinates_from_panels(obj);
    obj->Z16 = SPAWN_Z;

    /* Sprite */
    load_object_sprite_sprite_load(SPAWN_SPRITE_LOAD_MODE_object_initSpawnedBattleObject,
                                   SPAWN_SPRITE_CATEGORY_object_initSpawnedBattleObject,
                                   SPAWN_SPRITE_INDEX_object_initSpawnedBattleObject, header);
    set_sprite_no_shadow(header);
    obj->Flags |= OBJECT_FLAG_VISIBLE;
    obj->CurAnim = SPAWN_ANIMATION;
    obj->CurAnimCopy = SPAWN_ANIMATION;
    set_sprite_animation_sprite_setAnimation(header, SPAWN_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(SPAWN_PALETTE, header);
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    /* Collision */
    collision_data = create_collision_data(obj).data;
    if (collision_data == NULL) {
        release_battle_object_memory(obj);
        return;
    }
    setup_collision_data(collision_data, obj, obj, SPAWN_COLLISION_SELF_TYPE, SPAWN_COLLISION_TARGET_TYPE,
                         SPAWN_COLLISION_HIT_MODIFIER);
    set_collision_status_effect(SPAWN_COLLISION_STATUS_EFFECT, obj);
    set_collision_hit_effect(obj, SPAWN_COLLISION_HIT_EFFECT);
    clear_collision_region_object_clearCollisionRegion(obj);
    present_collision_data(obj);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* object_initSpawnedBattleObject(r5 = object) */
Next object_initSpawnedBattleObject(void) {
    u32 saved_r4 = R4;
    init_spawned_battle_object(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── object_processCollisionFrame ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
void timed_panel_type_tick(BattleObject *obj, u32 *collision_ref_out);

/* Collision actions: byte offsets into the handler table off_80D6E6C. */
enum {
    COLLISION_ACTION_TIMED_PANEL_TYPE = 0,
};

/* Per-frame collision processing for a battle object: drop last frame's collision
 * data, react to any hits, then (unless time is stopped) run the object's collision
 * action and present the new collision data. When the battle is over, the object
 * is cleared and destroyed instead.
 * present_flags is the working slot the action handler (and what it calls) updates;
 * its final value is what gets presented. */
void process_collision_frame(BattleObject *object, u32 *present_flags) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if (check_battle_over().result != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    CollisionData *collision = object->CollisionDataPtr;
    if (collision->FlagsFromCollision != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
        collision->FlagsFromCollision = 0;
    }

    /* Objects with Param3 set keep processing during time stop. */
    if (object->Param3 == 0 && battle_time_stop_flag() != 0) {
        return;
    }

    u32 action = object->CurAction;
    /* The slot starts as the handler's table entry, until the handler replaces it. */
    *present_flags = off_80D6E6C[action / sizeof(*off_80D6E6C)];
    switch (action) {
    case COLLISION_ACTION_TIMED_PANEL_TYPE:
        timed_panel_type_tick(object, present_flags);
        break;
    default: /* past the end of the table: out of domain */
        break;
    }
    present_collision_data(object);
}

Next object_processCollisionFrame(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    u32 saved_r5 = R5;
    process_collision_frame(G(BattleObject, R5), &R1);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_timedPanelTypeTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_object_timedPanelTypeTick(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

u32 set_panel_type_object_setPanelType(u32 panel_x, u32 panel_y, u32 type);

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_object_timedPanelTypeTick(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

#define TIMED_PANEL_PHASE_ACTIVE 4
#define TIMED_PANEL_TYPE         7

/* Per-frame tick of an object that changes the type of its panel for a limited time.
 * First tick: set up the collision region, set the panel type and load the timer from Param2.
 * Later ticks: drop the collision region once something has hit it, count the timer down
 * and destroy the object when it runs out.
 * On later ticks, *collision_ref_out receives the collision data address, or 0 once the
 * region has been cleared, and on the first tick what the panel lookup leaves. */
void timed_panel_type_tick(BattleObject *obj, u32 *collision_ref_out) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = TIMED_PANEL_PHASE_ACTIVE;
        call_object_setCollisionRegion_object_timedPanelTypeTick(1, obj);

        u32 panel_x = obj->PanelX;
        u32 panel_y = obj->PanelY;
        *collision_ref_out = set_panel_type_object_setPanelType(panel_x, panel_y, TIMED_PANEL_TYPE);

        obj->Timer = obj->Param2;
        return;
    }

    CollisionData *collision = obj->CollisionDataPtr;
    u32 collision_ref = (uintptr_t)collision;
    if (collision->FlagsFromCollision != 0) {
        collision_ref = call_object_clearCollisionRegion_object_timedPanelTypeTick(obj);
    }

    s32 time_left = obj->Timer - 1;
    obj->Timer = time_left;
    if (time_left <= 0) {
        collision_ref = call_object_clearCollisionRegion_object_timedPanelTypeTick(obj);
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
    *collision_ref_out = collision_ref;
}

/* object_timedPanelTypeTick(r5 = battle object) -> r1 */
Next object_timedPanelTypeTick(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6;
    timed_panel_type_tick(G(BattleObject, R5), &R1);
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_spawnPanelBreakEffect ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

#define PANEL_BREAK_EFFECT_TYPE3_ID 0x8E
#define PANEL_BREAK_EFFECT_FLAG     0x10 /* object header flag set on the new effect */

/* Spawn the panel-break effect on a panel, on behalf of the object `parent`.
 * The new effect gets the given damage word and takes the parent's alliance and
 * facing. Nothing more happens if no type-3 object could be spawned. `spawnArg3`
 * and `spawnArg4` are handed to the spawner unchanged.
 * The result starts as the panel position, element and parent; after a spawn the
 * first three are the effect flag, the effect's header flags and its alliance. */
PanelBreakEffectRegs spawn_panel_break_effect(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                              BattleObject *parent, u32 damage) {
    SpawnedBattleObject spawned = spawn_type3(PANEL_BREAK_EFFECT_TYPE3_ID, panelY, element, spawnArg3, spawnArg4);
    if (spawned.object == NULL) {
        return (PanelBreakEffectRegs){panelX, panelY, element, parent};
    }

    /* the spawner's result type holds the new object's address as a number */
    BattleObject *effect = spawned.object;
    effect->PanelX = panelX;
    effect->PanelY = panelY;
    effect->Element = element;
    effect->DamageAndStaminaDamageCounterDisabler = damage;

    u32 allianceAndFlip = parent->AllianceAndDirectionFlip;
    effect->AllianceAndDirectionFlip = allianceAndFlip;

    u32 headerFlags = effect->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    effect->Flags = headerFlags;

    return (PanelBreakEffectRegs){PANEL_BREAK_EFFECT_FLAG, headerFlags, allianceAndFlip, parent};
}

/* battle_spawnPanelBreakEffect(r0 = panel X, r1 = panel Y, r2 = element, r5 = parent object, r6 = damage) */
Next battle_spawnPanelBreakEffect(void) {
    PanelBreakEffectRegs regs = spawn_panel_break_effect(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R2 = regs.panel_y_or_header_flags;
    R5 = (u32)(uintptr_t)regs.parent;
    RETURN_TO_CALLER();
}

/* ── t3_0x8f_80D6EE0 ── */
/* the handlers of off_80D6EF8 (typed functions, called directly) */
void init_object_sub_80D6F04(BattleObject *object);
void process_collision_object_processCollision(u32 held_value, BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void step_paused_sprite(BattleObject *obj);
/* generated wrapper: object_updateSpritePaused calls its typed function step_paused_sprite directly (C values, no guest registers) */
static inline u32 call_object_updateSpritePaused_t3_0x8f_80D6EE0(BattleObject *obj) {
    step_paused_sprite(obj);
    return (u32)(uintptr_t)obj;
}

/* Per-frame update of battle object type 3, index 0x8F:
 * dispatch on the object's current state, then update its sprite (paused-aware).
 * The state handlers (init/update, collision processing, destroy) keep the object address unchanged.
 * Returns the object address the sprite update leaves behind. */
static u32 update_object_0x8f(BattleObject *obj, BattleObject *object_addr) {
    u32 state = obj->CurState; /* byte offset into the handler table */

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_object_sub_80D6F04(obj);
        break;
    case CUR_STATE_UPDATE:
        process_collision_object_processCollision(0, obj);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf737b500) */
        break;
    }
    return call_object_updateSpritePaused_t3_0x8f_80D6EE0(object_addr);
}

/* t3_0x8f_80D6EE0(r5 = battle object) -> r5 */
Next t3_0x8f_80D6EE0(void) {
    u32 saved_r4 = R4;
    R5 = update_object_0x8f(G(BattleObject, R5), G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteAndCollisionHp_80D6F04 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80D6F04(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline void call_sprite_load_sub_80D6F04(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
}

ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
/* generated wrapper: sprite_hasShadow calls its typed function set_sprite_shadow_flags directly (C values, no guest registers) */
static inline void call_sprite_hasShadow_sub_80D6F04(ObjectHeader *object) {
    set_sprite_shadow_flags(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80D6F04(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_sub_80D6F04(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sub_80D6F04(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_sub_80D6F04(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_sub_80D6F04(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

CollisionAlloc create_collision_data(BattleObject *object);
/* generated wrapper: object_createCollisionData calls its typed function create_collision_data directly (C values, no guest registers) */
static inline CollisionData *call_object_createCollisionData_sub_80D6F04(BattleObject *object) {
    return create_collision_data(object).data;
}

CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
/* generated wrapper: object_setupCollisionData calls its typed function setup_collision_data directly (C values, no guest registers) */
static inline u32 call_object_setupCollisionData_sub_80D6F04(CollisionData *r0, u32 table_self, u32 table_target,
                                                             u32 hit_modifier, BattleObject *r5) {
    return setup_collision_data(r0, r5, r5, table_self, table_target, hit_modifier).status_arg;
}

u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
/* generated wrapper: object_setCollisionHitEffect calls its typed function set_collision_hit_effect directly (C values, no guest registers) */
static inline void call_object_setCollisionHitEffect_sub_80D6F04(u32 hit_effect, BattleObject *battle_object) {
    set_collision_hit_effect(battle_object, (u8)hit_effect);
}

u32 present_collision_data(BattleObject *battle_object);

UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_sub_80D6F04(BattleObject *obj) {
    release_battle_object_memory(obj);
}

enum {
    OBJECT_SPRITE_LOAD_FLAGS_battleObject_initSpriteAndCollisionHp_80D6F04 = 0x80,
    OBJECT_SPRITE_CATEGORY_battleObject_initSpriteAndCollisionHp_80D6F04 = 8,
    OBJECT_SPRITE_INDEX_battleObject_initSpriteAndCollisionHp_80D6F04 = 0x10,
    SELF_COLLISION_TYPE_battleObject_initSpriteAndCollisionHp_80D6F04 = 0xC,
    TARGET_COLLISION_TYPE_battleObject_initSpriteAndCollisionHp_80D6F04 = 0xD,
    COLLISION_HIT_MODIFIER_battleObject_initSpriteAndCollisionHp_80D6F04 = 3,
    COLLISION_HIT_EFFECT_battleObject_initSpriteAndCollisionHp_80D6F04 = 6
};

/* Spawn setup for this battle object: place it on its panel, load its sprite and
 * collision, and set its HP from Param1. The object is freed if no collision data
 * can be allocated. */
void init_object_sub_80D6F04(BattleObject *object) {
    call_object_setCoordinatesFromPanels_sub_80D6F04(object);
    object->Z16 = 0;

    /* load the sprite */
    call_sprite_load_sub_80D6F04(OBJECT_SPRITE_LOAD_FLAGS_battleObject_initSpriteAndCollisionHp_80D6F04,
                                 OBJECT_SPRITE_CATEGORY_battleObject_initSpriteAndCollisionHp_80D6F04,
                                 OBJECT_SPRITE_INDEX_battleObject_initSpriteAndCollisionHp_80D6F04,
                                 (ObjectHeader *)object);
    call_sprite_hasShadow_sub_80D6F04((ObjectHeader *)object);
    object->Flags = object->Flags | OBJECT_FLAG_VISIBLE;

    /* start its animation, facing according to the object's flip */
    object->CurAnim = CUR_ANIM_PANEL_MOVE;
    object->CurAnimCopy = CUR_ANIM_PANEL_MOVE;
    call_sprite_setAnimation_sub_80D6F04(CUR_ANIM_PANEL_MOVE, (ObjectHeader *)object);
    call_sprite_loadAnimationData_sub_80D6F04((ObjectHeader *)object);
    call_sprite_setPalette_sub_80D6F04(0, (ObjectHeader *)object);
    u32 flip = call_object_getFlip_sub_80D6F04(object);
    call_sprite_setFlip_sub_80D6F04(flip, (uintptr_t)object);

    CollisionData *created = call_object_createCollisionData_sub_80D6F04(object);
    if (created == 0) {
        call_object_freeMemory_sub_80D6F04(object);
        return;
    }

    call_object_setupCollisionData_sub_80D6F04(
        created, SELF_COLLISION_TYPE_battleObject_initSpriteAndCollisionHp_80D6F04,
        TARGET_COLLISION_TYPE_battleObject_initSpriteAndCollisionHp_80D6F04,
        COLLISION_HIT_MODIFIER_battleObject_initSpriteAndCollisionHp_80D6F04, object);
    call_object_setCollisionHitEffect_sub_80D6F04(COLLISION_HIT_EFFECT_battleObject_initSpriteAndCollisionHp_80D6F04,
                                                  object);
    present_collision_data(object);

    /* starting HP comes from a table indexed by Param1 */
    u32 hp = byte_80D6ED8[object->Param1];
    object->HP = hp;
    object->MaxHP = hp;

    /* also resets the action, phase and phase-initialized bytes */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battleObject_initSpriteAndCollisionHp_80D6F04(r5 = battle object) */
Next battleObject_initSpriteAndCollisionHp_80D6F04(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    init_object_sub_80D6F04(G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── object_processCollision ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
DamageResult object_apply_damage(u32 r0, u32 r2, BattleObject *r5);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
u32 wait_after_sound_then_advance(u32 held_value, u32 sound_arg, BattleObject *object);
void set_panel_type_then_destroy(BattleObject *obj, u32 *collisionLeftover);

enum {
    /* CurAction values: byte offsets into the action handler table */
    ACTION_SOUND_THEN_WAIT = 0,
    ACTION_SET_PANEL_TYPE = 4,
    /* the battle flag bit that battle_isTimeStop tests (and leaves behind) */
    TIME_STOP_BATTLE_FLAG_object_processCollision = 4
};

/* End the object's collision: free its collision region and mark it for destruction. */
static void destroy_collision_object(BattleObject *object) {
    clear_collision_region_object_clearCollisionRegion(object);
    object->CurState = CUR_STATE_DESTROY;
}

/* Signed overflow of the subtraction a - b. */
static bool subtraction_overflows(u32 a, u32 b) {
    return (((a ^ b) & (a ^ (a - b))) >> 31) != 0;
}

/* Per-frame collision processing of a battle object: refresh its collision data,
 * apply damage, run the current action's handler (unless time is stopped) and
 * publish the collision data again. The object is destroyed if the battle-over
 * check returns nonzero or applying damage reports a "less than" result. */
void process_collision_object_processCollision(u32 held_value, BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if (check_battle_over().result != 0) {
        destroy_collision_object(object);
        return;
    }

    /* the second argument only reaches PlaySoundEffect: the queued m4a_SongNumStart never reads it */
    DamageResult damage = object_apply_damage(0, 0, object);
    /* signed "less than" on the result, including the overflow left by the damage step */
    bool overflow = subtraction_overflows(damage.flags.a, damage.flags.b);
    if (((s32)damage.check_result < 0) != overflow) {
        destroy_collision_object(object);
        return;
    }

    CollisionData *collision_data = object->CollisionDataPtr;
    u32 hit_flags = collision_data->FlagsFromCollision;
    u32 alliance = object->Alliance;

    /* hit by something that removes this alliance's collision region */
    if ((byte_80D6FD4[alliance] & hit_flags) != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
    }

    u32 time_stop = battle_time_stop_flag();
    u32 present_flags = TIME_STOP_BATTLE_FLAG_object_processCollision;

    if (time_stop == 0) {
        u32 action = object->CurAction;
        u32 handler = off_80D6FC8[action / sizeof(*off_80D6FC8)];

        /* what the handler leaves behind is passed on to the presentation step */
        present_flags = handler;
        switch (action) {
        case ACTION_SOUND_THEN_WAIT:
            present_flags = wait_after_sound_then_advance(handler, hit_flags, object);
            break;
        case ACTION_SET_PANEL_TYPE:
            set_panel_type_then_destroy(object, &present_flags);
            break;
        default: /* no such action in the table */
            break;
        }
    }

    present_collision_data(object);
}

/* object_processCollision(r4, r5 = object) */
Next object_processCollision(void) {
    u32 object = R5, saved_r4 = R4;
    process_collision_object_processCollision(R4, G(BattleObject, R5));
    R5 = object;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_playSoundAndWaitThenAdvance_80D6FDC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 Result;                                                     /* value the sound call leaves for the caller */
    u32 Scratch2, Scratch3, Scratch4, Scratch5, Scratch6, Scratch7; /* sound engine leftovers */
    u32 ToolkitPtr;
    bool carry, overflow;
} call_PlaySoundEffect_result_sub_80D6FDC;
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_80D6FDC(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

#define SFX_PHASE_START           0x181 /* sound played when the wait begins */
#define PHASE_WAITING_sub_80D6FDC 4
#define WAIT_FRAMES_sub_80D6FDC   10
#define NEXT_ACTION_sub_80D6FDC   4

/* First frame: play the sound and start a 10-frame timer.
 * Later frames: count the timer down; once it runs out, switch to action 4.
 * Returns the held value unchanged, except on the first frame (see below). */
u32 wait_after_sound_then_advance(u32 held_value, u32 sound_arg, BattleObject *object) {
    if (object->CurPhase == 0) {
        object->CurPhase = PHASE_WAITING_sub_80D6FDC;
        call_PlaySoundEffect_sub_80D6FDC(SFX_PHASE_START, sound_arg);
        object->Timer = WAIT_FRAMES_sub_80D6FDC;
        /* The original keeps the new phase number in the held value across the sound call. */
        return PHASE_WAITING_sub_80D6FDC;
    }

    s32 timer = object->Timer - 1;
    object->Timer = timer;
    if (timer < 0) {
        object->CurAction = NEXT_ACTION_sub_80D6FDC;
        object->CurPhaseAndPhaseInitialized = 0;
    }
    return held_value;
}

/* battleObject_playSoundAndWaitThenAdvance_80D6FDC(sound argument, battle object) -> held value */
Next battleObject_playSoundAndWaitThenAdvance_80D6FDC(void) {
    R1 = wait_after_sound_then_advance(R1, R2, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_setPanelTypeThenDestroy ── */
u32 set_panel_type_object_setPanelType(u32 panel_x, u32 panel_y, u32 type);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* Panel type that the one-shot attack effect sets under the object. */
enum { PANEL_TYPE_ATTACK_EFFECT = 6 };

/* A one-shot attack effect on a panel.
 * First frame: start the animation, set the object's panel to the attack
 * effect's panel type and load the lifetime from Param2. Later frames: count
 * the lifetime down, then drop the collision region and move the object to
 * its destroy state. lookupLeftover receives what the panel lookup leaves, or the
 * zero that clearing the collision region leaves; the frames between do not write it. */
void set_panel_type_then_destroy(BattleObject *obj, u32 *lookupLeftover) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->CurAnim = CUR_ANIM_DASH;
        *lookupLeftover = set_panel_type_object_setPanelType(obj->PanelX, obj->PanelY, PANEL_TYPE_ATTACK_EFFECT);
        obj->Timer = obj->Param2;
        return;
    }

    s32 timeLeft = obj->Timer - 1;
    obj->Timer = timeLeft;
    if (timeLeft > 0) {
        return;
    }

    clear_collision_region_object_clearCollisionRegion(obj);
    *lookupLeftover = 0;
    obj->CurState = CUR_STATE_DESTROY;
}

/* ai_setPanelTypeThenDestroy(r5 = battle object) -> r1, r5 */
Next ai_setPanelTypeThenDestroy(void) {
    u32 object = R5;
    u32 saved_r4 = R4, saved_r6 = R6;
    set_panel_type_then_destroy(G(BattleObject, R5), &R1);
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── spawnObjectWithPanelElement ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Type 3 object spawned for a panel element effect */
#define PANEL_ELEMENT_OBJECT_ID 0x8F
/* object header flag set on the newly spawned object */
#define PANEL_ELEMENT_OBJECT_FLAG 0x10

/* Spawn the panel element object at (panelX, panelY) with the given element and damage, owned by
 * `parent` and facing the same way / on the same side as it. Does nothing more if no object slot
 * is free. spawnArg3 and spawnArg4 are passed through to the spawner.
 * The result is, in order: the new object's header flag, its alliance and facing, and the parent;
 * on failure the first two are the caller's own panelX and element. */
struct PanelElementSpawnRegs spawn_panel_element_object(u32 panelX, u32 panelY, u32 element, u32 spawnArg3,
                                                        u32 spawnArg4, BattleObject *parent, u32 damage) {
    SpawnedBattleObject spawned = spawn_type3(PANEL_ELEMENT_OBJECT_ID, panelY, element, spawnArg3, spawnArg4);

    if (spawned.object != NULL) {
        BattleObject *object = spawned.object;
        u32 allianceAndFlip;

        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        object->RelatedObject1Ptr = parent;
        object->DamageAndStaminaDamageCounterDisabler = damage;

        allianceAndFlip = parent->AllianceAndDirectionFlip;
        object->AllianceAndDirectionFlip = allianceAndFlip;

        object->Flags |= PANEL_ELEMENT_OBJECT_FLAG;

        return (struct PanelElementSpawnRegs){PANEL_ELEMENT_OBJECT_FLAG, allianceAndFlip, (uintptr_t)parent};
    }
    return (struct PanelElementSpawnRegs){panelX, element, (uintptr_t)parent};
}

Next spawnObjectWithPanelElement(void) {
    struct PanelElementSpawnRegs regs = spawn_panel_element_object(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R5 = regs.r5;
    RETURN_TO_CALLER();
}

/* ── t3_0x90_80D7068 ── */
/* the handlers of off_80D7080 (typed functions, called directly) */
void init_panel_object_sub_80D708C(BattleObject *obj);
void collision_update_tick(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void step_paused_sprite(BattleObject *obj);
/* generated wrapper: object_updateSpritePaused calls its typed function step_paused_sprite directly (C values, no guest registers) */
static inline u32 call_object_updateSpritePaused_t3_0x90_80D7068(BattleObject *obj) {
    step_paused_sprite(obj);
    return (u32)(uintptr_t)obj;
}

/* Per-frame update of battle object type 3 (0x90): run the handler for the current
 * state (init, collision update tick or destroy), then update the sprite.
 * Returns the object address the sprite update leaves behind.
 * obj and object_address are the same object (as a pointer and as a guest address). */
static u32 update_type3_object_90(BattleObject *obj, BattleObject *object_address) {
    /* CurState is a byte offset into the table of handler pointers. */
    u32 state = obj->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_panel_object_sub_80D708C(obj);
        break;
    case CUR_STATE_UPDATE:
        collision_update_tick(obj);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf737b500) */
        break;
    }
    /* the handlers keep the object in place */
    return call_object_updateSpritePaused_t3_0x90_80D7068(object_address);
}

/* t3_0x90_80D7068(r5 = battle object) -> r5 */
Next t3_0x90_80D7068(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    R5 = update_type3_object_90(G(BattleObject, R5), G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteAndCollisionVars_80D708C ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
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
u32 present_collision_data(BattleObject *battle_object);

enum {
    /* arguments of the sprite load for this object */
    OBJECT_SPRITE_LOAD_FLAGS_battleObject_initSpriteAndCollisionVars_80D708C = 0x80,
    OBJECT_SPRITE_CATEGORY_battleObject_initSpriteAndCollisionVars_80D708C = 0x10,
    OBJECT_SPRITE_INDEX_battleObject_initSpriteAndCollisionVars_80D708C = 0x42,

    /* arguments of the collision setup for this object */
    OBJECT_COLLISION_SELF_TYPE = 0x47,
    OBJECT_COLLISION_TARGET_TYPE = 5,
    OBJECT_COLLISION_HIT_MODIFIER = 3,
    OBJECT_COLLISION_HIT_EFFECT = 6,

    /* first extra variable, chosen by the panel row */
    TOP_PANEL_ROW = 1,
    LOWER_ROWS_EXTRA_VALUE = 3
};

/* Initialize a battle object: place it on its panel, set up its sprite and collision,
 * then switch it to the update state. Frees the object if no collision data is available. */
void init_panel_object_sub_80D708C(BattleObject *obj) {
    set_coordinates_from_panels(obj);
    obj->Z16 = 0;

    /* Load the sprite and show its first animation */
    load_object_sprite_sprite_load(OBJECT_SPRITE_LOAD_FLAGS_battleObject_initSpriteAndCollisionVars_80D708C,
                                   OBJECT_SPRITE_CATEGORY_battleObject_initSpriteAndCollisionVars_80D708C,
                                   OBJECT_SPRITE_INDEX_battleObject_initSpriteAndCollisionVars_80D708C,
                                   (ObjectHeader *)obj);
    set_sprite_shadow_flags((ObjectHeader *)obj);
    obj->Flags |= OBJECT_FLAG_VISIBLE;
    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, 0);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_palette(0, (ObjectHeader *)obj);
    u32 flip = read_object_flip(obj).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj);

    CollisionData *collision = create_collision_data(obj).data;
    if (collision == NULL) {
        release_battle_object_memory(obj);
        return;
    }

    setup_collision_data(collision, obj, obj, OBJECT_COLLISION_SELF_TYPE, OBJECT_COLLISION_TARGET_TYPE,
                         OBJECT_COLLISION_HIT_MODIFIER);
    set_collision_hit_effect(obj, OBJECT_COLLISION_HIT_EFFECT);
    present_collision_data(obj);

    /* First extra variable depends on the row: 0 on the top row, otherwise 3 */
    u32 row_value = (obj->PanelY == TOP_PANEL_ROW) ? 0 : LOWER_ROWS_EXTRA_VALUE;
    obj->ExtraWord60 = row_value;
    obj->ExtraWord64 = 0;
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battleObject_initSpriteAndCollisionVars_80D708C(r5 = battle object) */
Next battleObject_initSpriteAndCollisionVars_80D708C(void) {
    u32 saved_r4 = R4;
    init_panel_object_sub_80D708C(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── object_collisionUpdateTick ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
void play_sfx_and_delay_step(BattleObject *object, u32 soundArg);
LinearStepResult move_linear_step(BattleObject *obj, CollisionPanelsResult *panels);

enum {
    /* byte offsets into the step handler table, as held in CurAction */
    STEP_PLAY_SFX_AND_DELAY = 0,
    STEP_MOVE_LINEAR = 4,
};

/* Run the object's current action step.
 * Returns the value the step leaves behind, which present_collision_data takes as its flags:
 * the handler's table entry, updated by the movement step with what it computed. */
static u32 run_step_handler(BattleObject *object, u32 collision_flags) {
    u32 action_offset = object->CurAction;
    u32 present_flags = off_80D7148[action_offset / sizeof(*off_80D7148)];

    switch (action_offset) {
    case STEP_PLAY_SFX_AND_DELAY:
        play_sfx_and_delay_step(object, collision_flags);
        break;
    case STEP_MOVE_LINEAR: {
        CollisionPanelsResult panels = {0};
        LinearStepResult step = move_linear_step(object, &panels);
        present_flags = (present_flags & ~panels.done_mask) | panels.delta_y;
        present_flags = (present_flags & step.keep_mask) | step.value;
        break;
    }
    default: /* past the end of the table: out of domain */
        break;
    }

    return present_flags;
}

/* Per-frame collision update of a battle object. The object is marked for destruction when the
 * battle-over check returns nonzero or it was hit by something that its side's mask says destroys
 * it. Otherwise it runs its current action (unless time is stopped) and registers its collision
 * data again. */
void collision_update_tick(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if (check_battle_over().result == 0) {
        CollisionData *collision = object->CollisionDataPtr;
        u32 hit_flags = collision->FlagsFromCollision;
        u32 alliance = object->Alliance;
        u32 destroy_mask = byte_80D7154[alliance];

        if ((hit_flags & destroy_mask) == 0) {

            /* Time is running, so advance the current action. */
            if (battle_time_stop_flag() == 0) {
                run_step_handler(object, hit_flags);
            }

            present_collision_data(object);
            return;
        }
    }

    clear_collision_region_object_clearCollisionRegion(object);
    object->CurState = CUR_STATE_DESTROY;
}

/* object_collisionUpdateTick(r5 = battle object) */
Next object_collisionUpdateTick(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    collision_update_tick(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_playSfxAndDelayStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    /* PlaySoundEffect's returned registers; this caller does not read them */
    u32 sfxStatus, sfxChannel, sfxSlot, sfxVolume, sfxPan, sfxPitch, sfxParamA, sfxParamB;
    bool carry, overflow;
} call_PlaySoundEffect_result_battle_playSfxAndDelayStep;
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_playSfxAndDelayStep(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    SFX_DELAY_STEP_SOUND = 0xB8,
    SFX_DELAY_STEP_TICKS = 10,
    SFX_DELAY_STEP_PHASE_WAIT = 4,
    SFX_DELAY_STEP_NEXT_ACTION = 4
};

/* Play a sound effect once, wait for the timer to run out, then advance the
 * battle object to its next action. soundArg is only forwarded to PlaySoundEffect. */
void play_sfx_and_delay_step(BattleObject *object, u32 soundArg) {
    if (object->CurPhase == 0) {
        /* first tick: play the sound and start the delay */
        object->CurPhase = SFX_DELAY_STEP_PHASE_WAIT;
        call_PlaySoundEffect_battle_playSfxAndDelayStep(SFX_DELAY_STEP_SOUND, soundArg);
        object->Timer = SFX_DELAY_STEP_TICKS;
        return;
    }

    /* waiting: count down, and finish once the timer drops below zero */
    s32 ticksLeft = object->Timer - 1;
    object->Timer = ticksLeft;
    if (ticksLeft < 0) {
        object->CurAction = SFX_DELAY_STEP_NEXT_ACTION;
        /* reset both the phase and its "initialized" byte for the new action */
        object->CurPhaseAndPhaseInitialized = 0;
    }
}

/* battle_playSfxAndDelayStep(r5 = battle object, r2 = passed to PlaySoundEffect) */
Next battle_playSfxAndDelayStep(void) {
    play_sfx_and_delay_step(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_moveLinearStepHandler ── */
u32 start_movement_leg(BattleObject *obj);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline void call_object_updateCollisionPanels_battle_moveLinearStepHandler(BattleObject *object,
                                                                                  CollisionPanelsResult *panels) {
    *panels = update_collision_panels_object_updateCollisionPanels(object);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_moveLinearStepHandler(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

enum {
    LINEAR_STEP_PHASE_MOVING = 4, /* CurPhase value once the step has been set up */
    LINEAR_STEP_COUNT = 3         /* number of steps before the object is destroyed */
};

/* What the handler hands back: the bits of the callees' leftover value to keep,
 * and the bits to put in on top of them. */

/* Moves a battle object in a straight line, one timed step after another.
 * The first call sets up a step. Later calls apply the velocity each frame.
 * When the timer runs out, the next step is started, or after the third step
 * the object is marked for destruction.
 * The result is the leg setup's value when setting up a step and 0 when
 * destroying the object; while moving, the callees' leftover value is kept. */
LinearStepResult move_linear_step(BattleObject *obj, CollisionPanelsResult *panels) {
    const LinearStepResult keep_leftover = {0xFFFFFFFF, 0};

    if (obj->CurPhase == 0) {
        obj->CurPhase = LINEAR_STEP_PHASE_MOVING;
        return (LinearStepResult){0, start_movement_leg(obj)};
    }

    u32 x = obj->XVelocity + obj->XCoord;
    obj->XCoord = x;
    u32 y = obj->YVelocity + obj->YCoord;
    obj->YCoord = y;

    /* update the panel position and collision to match the new coordinates */
    update_object_panels(obj);
    call_object_updateCollisionPanels_battle_moveLinearStepHandler(obj, panels);

    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer > 0) {
        return keep_leftover;
    }

    u32 stepsDone = obj->ExtraWord64 + 1;
    obj->ExtraWord64 = stepsDone;

    if ((s32)stepsDone < LINEAR_STEP_COUNT) {
        /* snap to the panel and restart from phase 0 to set up the next step */
        call_object_setCoordinatesFromPanels_battle_moveLinearStepHandler(obj);
        obj->CurPhaseAndPhaseInitialized = 0;
        *panels = PANELS_NOT_UPDATED; /* the new position left its own r1 */
        return (LinearStepResult){0, obj->YCoord};
    }

    clear_collision_region_object_clearCollisionRegion(obj);
    obj->CurState = CUR_STATE_DESTROY;
    return (LinearStepResult){0, 0};
}

/* battle_moveLinearStepHandler(r5 = battle object) -> r1 */
Next battle_moveLinearStepHandler(void) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;
    u32 savedR4 = R4, savedR6 = R6; /* the panel/collision callees overwrite these */
    LinearStepResult result = move_linear_step(G(BattleObject, R5), &panels);
    R1 = (R1 & ~panels.done_mask) | panels.delta_y;
    R1 = (R1 & result.keep_mask) | result.value;
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── object_spawnElementPanel ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    ELEMENT_PANEL_TYPE3_INDEX = 0x90,
};

/* Spawn the type 3 "element panel" object at (panel_x, panel_y) on behalf of `parent`.
 * The new object inherits the parent's alliance and facing direction, links back to the
 * parent and gets the given damage word.
 * spawn_z and spawn_params are handed straight to the object spawner.
 * Returns `parent`. */
u32 spawn_element_panel(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params, BattleObject *parent,
                        u32 damage) {
    SpawnedBattleObject spawned = spawn_type3(ELEMENT_PANEL_TYPE3_INDEX, panel_y, element, spawn_z, spawn_params);

    if (spawned.object != NULL) {
        BattleObject *panel = spawned.object;

        panel->PanelX = panel_x;
        panel->PanelY = panel_y;
        panel->Element = element;
        panel->RelatedObject1Ptr = parent;
        panel->DamageAndStaminaDamageCounterDisabler = damage;
        panel->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        panel->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    }
    return (uintptr_t)parent;
}

/* object_spawnElementPanel(r0 = panel X, r1 = panel Y, r2 = element, r3, r4,
 *                          r5 = parent object, r6 = damage) -> r5 = parent object */
Next object_spawnElementPanel(void) {
    R5 = spawn_element_panel(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── battle_startMovementLeg_80D71FE ── */
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);

/* Start the next leg of the object's movement pattern: set how long the leg
 * lasts and its velocity, then advance the step counter.
 * Returns the new Y velocity. */
u32 start_movement_leg(BattleObject *obj) {
    /* speed depends on the object's variant (Param1) */
    u32 speed = byte_80D7248[obj->Param1];

    /* frames for this leg = distance / speed */
    u32 distance = byte_80D725C[obj->ExtraWord64];
    obj->Timer = bios_divide(distance, speed).quotient;

    /* each step has a signed (x, y) direction pair */
    const Rec_byte_80D726C *direction = &byte_80D726C[obj->ExtraWord60];
    u32 x_velocity = direction->unk_00 * speed;
    u32 y_velocity = direction->unk_01 * speed;

    /* mirror X so that it is relative to the side the enemy is on */
    x_velocity *= get_alliance_direction_object_getEnemyDirection(obj).direction;

    obj->XVelocity = x_velocity;
    obj->YVelocity = y_velocity;
    obj->ExtraWord60 = obj->ExtraWord60 + 1;

    return y_velocity;
}

/* battle_startMovementLeg_80D71FE(r5 = battle object) -> r1 = Y velocity */
Next battle_startMovementLeg_80D71FE(void) {
    R1 = start_movement_leg(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t3_0xb8_80DC3F8 ── */
void init_object_sprite_battleObject_initSpriteOnPanel_80DC41C(BattleObject *object);
void tick_break_panel_expire(BattleObject *object_addr, BattleObject *obj);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);

/* Per-frame update of battle object type 3, index 0xB8: run the handler for the
 * current state (init, break-panel expiry tick or destroy), then update the
 * sprite with timestop taken into account.
 * The object comes as its header, as a battle object and as its guest address
 * (for the expiry tick). */
static void update_type3_object_0xb8(ObjectHeader *header, BattleObject *object, BattleObject *object_addr) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_object_sprite_battleObject_initSpriteOnPanel_80DC41C(object);
        break;
    case CUR_STATE_UPDATE:
        tick_break_panel_expire(object_addr, object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default:
        break; /* past the handler table: not a state of this object */
    }

    update_sprite_timestop_object_updateSpriteTimestop(header, header, object);
}

/* t3_0xb8_80DC3F8(r5 = battle object) */
Next t3_0xb8_80DC3F8(void) {
    u32 object_addr = R5;
    update_type3_object_0xb8(G(ObjectHeader, object_addr), G(BattleObject, object_addr), G(BattleObject, object_addr));
    R5 = object_addr;
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteOnPanel_80DC41C ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);

/* Which sprite a battle object loads when it first appears. */
enum { APPEAR_SPRITE_LOAD_FLAGS = 0x80, APPEAR_SPRITE_CATEGORY = 0x14, APPEAR_SPRITE_INDEX = 0x14 };

/* Set up a battle object's sprite when it first appears: place it on its panel, load and show the
 * sprite without a shadow, start animation 0 with the facing flip, then move the object to its update
 * state. */
void init_object_sprite_battleObject_initSpriteOnPanel_80DC41C(BattleObject *object) {
    set_coordinates_from_panels(object);
    object->Z16 = 0;

    load_object_sprite_sprite_load(APPEAR_SPRITE_LOAD_FLAGS, APPEAR_SPRITE_CATEGORY, APPEAR_SPRITE_INDEX,
                                   (ObjectHeader *)object);
    set_sprite_no_shadow((ObjectHeader *)object);
    object->Flags |= OBJECT_FLAG_VISIBLE;

    object->CurAnim = 0;
    object->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, 0);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    set_sprite_palette(0, (ObjectHeader *)object);

    u32 flip = read_object_flip(object).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)object);

    /* Also resets the action, phase and phase-initialized bytes. */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

Next battleObject_initSpriteOnPanel_80DC41C(void) {
    init_object_sprite_battleObject_initSpriteOnPanel_80DC41C(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_breakPanelExpireTick ── */
BattleOverResult check_battle_over(void);
BreakExpireResult update_panel_break_expire(BattleObject *object_addr, BattleObject *object);

/* CurAction values: byte offsets into the original's handler table */
enum {
    ACTION_BREAK_PANEL_EXPIRE = 0,
};

/* Per-frame tick of the break/panel-expire object: if battle_isBattleOver returns
 * nonzero, move the object to the destroy state, else run its current action. */
void tick_break_panel_expire(BattleObject *object_addr, BattleObject *obj) {
    if (check_battle_over().result != 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    switch (obj->CurAction) {
    case ACTION_BREAK_PANEL_EXPIRE:
        update_panel_break_expire(object_addr, obj);
        break;
    default:
        /* past the end of the handler table: out of domain */
        break;
    }
}

Next battle_breakPanelExpireTick(void) {
    tick_break_panel_expire(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_breakPanelExpireUpdate ── */
void spawn_break_panel_region(BattleObject *object, BattleObject *object_addr);
PanelChange break_panel_object_breakPanel_dup2(u32 panel_x, u32 panel_y);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

/* Bit patterns of the signed 32-bit limits and of all-ones, used as subtraction operands. */
static const u32 S32_MIN_BITS = 0x80000000u;
static const u32 S32_MAX_BITS = 0x7FFFFFFFu;
static const u32 U32_ALL_BITS_battle_breakPanelExpireUpdate = 0xFFFFFFFFu;

/* Value returned by the first tick, when the panels are broken. */
enum { PANEL_BREAK_FIRST_TICK_RESULT = 0x10 };

/* Sound effect played when the panels break. */
enum { SOUND_PANEL_BREAK = 0x12E };

static BreakExpireResult result_with_carry_overflow(u32 returnValue, bool carry, bool overflow) {
    BreakExpireResult result;

    result.returnValue = returnValue;
    if (carry) {
        result.cmpLhs = overflow ? S32_MIN_BITS : 1;
        result.cmpRhs = overflow ? 1 : 0;
    } else {
        result.cmpLhs = overflow ? S32_MAX_BITS : 0;
        result.cmpRhs = overflow ? U32_ALL_BITS_battle_breakPanelExpireUpdate : 1;
    }
    return result;
}

/* Panel-breaking effect object: on its first tick it breaks the panels and plays
 * the sound, then waits out a 16-frame timer and destroys itself. */
BreakExpireResult update_panel_break_expire(BattleObject *object_addr, BattleObject *object) {
    BreakExpireResult result;
    u32 timer;

    if (object->CurPhase == 0) {
        object->CurPhase = BATTLE_OBJECT_PHASE_WAIT;

        spawn_break_panel_region(object, object_addr);
        u32 panelX = object->PanelX;
        u32 panelY = object->PanelY;
        break_panel_object_breakPanel_dup2(panelX, panelY);
        /* this function has no sound parameter of its own to hand on */
        SoundQueueFlags sound = play_sound_effect(SOUND_PANEL_BREAK, 0);

        object->Timer = BATTLE_OBJECT_TIMER_SIXTEEN_FRAME_WAIT;

        /* carry and signed overflow of the sound call's closing addition */
        u32 sum = sound.lhs + sound.rhs;
        bool carry = sum < sound.lhs;
        bool overflow = ((~(sound.lhs ^ sound.rhs) & (sound.lhs ^ sum)) >> 31) != 0;
        return result_with_carry_overflow(PANEL_BREAK_FIRST_TICK_RESULT, carry, overflow);
    }

    timer = object->Timer;
    object->Timer = timer - 1;

    result.returnValue = timer - 1;
    result.cmpLhs = timer;
    result.cmpRhs = 1;

    if (timer <= 1) {
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        result.returnValue = CUR_STATE_DESTROY;
    }
    return result;
}

/* battle_breakPanelExpireUpdate: takes the battle object's address */
Next battle_breakPanelExpireUpdate(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    update_panel_break_expire(G(BattleObject, R5), G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnType3ObjectB8_80DC4B8 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SPAWNED_OBJECT_INDEX_battleObject_spawnType3ObjectB8_80DC4B8 = 0xB8 /* type-3 object that this function spawns */
};

/* Spawn type-3 object 0xB8 on the given panel. The new object takes its element and damage word from
 * the caller and its alliance and facing from the parent object. */
void spawn_object_b8(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams, BattleObject *parent,
                     u32 damageWord) {
    SpawnedBattleObject spawn =
        spawn_type3(SPAWNED_OBJECT_INDEX_battleObject_spawnType3ObjectB8_80DC4B8, panelY, element, spawnZ, spawnParams);
    BattleObject *object = spawn.object;

    if (object != NULL) {
        object->PanelX = panelX;
        object->PanelY = panelY;
        object->Element = element;
        /* damage and stamina damage counter disabler */
        object->DamageAndStaminaDamageCounterDisabler = damageWord;
        object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    }
}

/* battleObject_spawnType3ObjectB8_80DC4B8(r0 = panel X, r1 = panel Y, r2 = element, r3, r4, r5 = parent object, r6 = damage word) */
Next battleObject_spawnType3ObjectB8_80DC4B8(void) {
    u32 parent = R5;
    spawn_object_b8(R0, R1, R2, R3, R4, G(BattleObject, parent), R6);
    R5 = parent; /* the spawner returns the new object in r5; restore the parent */
    RETURN_TO_CALLER();
}

/* ── battle_breakPanelSpawnRegion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);
/* generated wrapper: object_spawnDimmingCollisionRegion calls its typed function spawn_dimming_region directly (C values, no guest registers) */
static inline void call_object_spawnDimmingCollisionRegion_battle_breakPanelSpawnRegion(
    u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4, BattleObject *spawn_arg5,
    u32 spawn_arg6, u32 spawn_arg7) {
    spawn_dimming_region(spawn_arg0, spawn_arg1, spawn_arg2, spawn_arg3, spawn_arg4, spawn_arg5, spawn_arg6,
                         spawn_arg7);
}

/* Fixed settings for the panel-breaking collision region (passed in r4 and r7). */
#define BREAK_PANEL_REGION_PARAMS 0x0A050301
#define BREAK_PANEL_REGION_R7     3

/* Spawn a dimming collision region on the object's panel that breaks it,
 * carrying the object's element and damage. The object is passed both as a
 * pointer (for its fields) and as its guest address (for the spawn call). */
void spawn_break_panel_region(BattleObject *object, BattleObject *object_addr) {
    u32 panel_x = object->PanelX;
    u32 panel_y = object->PanelY;
    u32 element = object->Element;
    u32 damage = object->DamageAndStaminaDamageCounterDisabler;

    call_object_spawnDimmingCollisionRegion_battle_breakPanelSpawnRegion(
        panel_x, panel_y, element, 0, BREAK_PANEL_REGION_PARAMS, object_addr, damage, BREAK_PANEL_REGION_R7);
}

/* battle_breakPanelSpawnRegion(r5 = battle object); r4, r6, r7 are preserved,
 * r5 is left as object_spawnDimmingCollisionRegion returns it. */
Next battle_breakPanelSpawnRegion(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    spawn_break_panel_region(G(BattleObject, R5), G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── t3_0xb9_80DC4FC ── */
BattleSpawnResult init_battle_spawn(BattleObject *obj);
BattleSpawnStepResult battle_spawn_step(Rec_battle_spawn_step_obj *obj, u32 spawnAux);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow);

/* Per-frame update of a type 3 object, index 0xB9: run the handler of its current state, then advance the sprite (not
 * during time stop). */
static void update_t3_object_0xb9(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_battle_spawn(object);
        break;
    case CUR_STATE_UPDATE:
        battle_spawn_step((Rec_battle_spawn_step_obj *)object, 0);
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

/* t3_0xb9_80DC4FC(r5 = battle object) */
Next t3_0xb9_80DC4FC(void) {
    update_t3_object_0xb9(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_battleSpawnState ── */
void set_coordinates_from_panels(BattleObject *battleObject);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
BattleOverResult check_battle_over(void);
ObjectUpdateResult_sub_80DC588 update_timed_object_sub_80DC588(BattleObject *object_addr, BattleObject *object,
                                                               u32 spawn_aux1, u32 spawn_aux2);

enum {
    SPAWN_SPRITE_LOAD_FLAGS_object_battleSpawnState = 0x80,
    SPAWN_SPRITE_CATEGORY_object_battleSpawnState = 8,
    SPAWN_SPRITE_INDEX_object_battleSpawnState = 0x10,
    STEP_SPAWN_DIMMING_REGION = 0 /* byte offset into the action table */
};

/* object_battleSpawnState (080DC520) and its second entry loc_80DC562, bn6f. Head: lays out the battle
 * object, starts its spawn animation and palette, copies its facing, and moves it to CUR_STATE_UPDATE. */
BattleSpawnResult init_battle_spawn(BattleObject *obj) {
    set_coordinates_from_panels(obj);
    obj->Z16 = 0;
    load_object_sprite_sprite_load(SPAWN_SPRITE_LOAD_FLAGS_object_battleSpawnState,
                                   SPAWN_SPRITE_CATEGORY_object_battleSpawnState,
                                   SPAWN_SPRITE_INDEX_object_battleSpawnState, (ObjectHeader *)obj);
    set_sprite_no_shadow((ObjectHeader *)obj);

    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* Same animation for both the current and the copied animation id. */
    obj->CurAnim = CUR_ANIM_PANEL_MOVE;
    obj->CurAnimCopy = CUR_ANIM_PANEL_MOVE;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, CUR_ANIM_PANEL_MOVE);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_palette(0, (ObjectHeader *)obj);

    /* Apply the object's flip (facing) to its sprite. */
    ObjectFlip facing = read_object_flip(obj);
    SpriteFlipResult flip = set_sprite_flip_sprite_setFlip(facing.flipped, (uintptr_t)obj);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    return (BattleSpawnResult){CUR_STATE_UPDATE, flip.frame, flip.sprite};
}

/* Shared body of the state: if the battle check returns nonzero, switch the object to CUR_STATE_DESTROY;
 * otherwise run the handler for the object's current action from the action table. */
BattleSpawnStepResult battle_spawn_step(Rec_battle_spawn_step_obj *obj, u32 spawnAux) {
    BattleOverResult check = check_battle_over();
    if (check.result != 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return (BattleSpawnStepResult){CUR_STATE_DESTROY, check.lastByte};
    }

    u32 action = obj->CurAction;
    BattleSpawnStepResult step = {action, check.lastByte};
    switch (action) {
    case STEP_SPAWN_DIMMING_REGION: {
        /* The handler receives its own table entry as its first spawn value. */
        ObjectUpdateResult_sub_80DC588 update = update_timed_object_sub_80DC588(
            (BattleObject *)obj, (BattleObject *)obj, off_80DC584[action / sizeof(*off_80DC584)], spawnAux);
        step.value = update.result_value;
        step.extra = update.spawn_aux1;
        break;
    }
    default:
        break; /* out of domain: the table has one entry */
    }
    return step;
}

/* Entry point: the spawn-state head. */
Next object_battleSpawnState(void) {
    BattleSpawnResult spawn = init_battle_spawn(G(BattleObject, R5));
    R0 = spawn.state;
    R1 = spawn.flipFrame;
    R3 = spawn.sprite;
    RETURN_TO_CALLER();
}

/* Entry point: the shared state body. This code pushes and pops only its own
 * lr, so no caller frame is popped here and RETURN_TO_CALLER is correct.
 * The battle state pointer is left behind as by the battle check; it is set before
 * the call so that whatever the action handler leaves there instead is kept. */
Next loc_80DC562(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    R3 = (u32)(uintptr_t)eToolkit.BattleStatePtr;
    BattleSpawnStepResult step = battle_spawn_step(G(Rec_battle_spawn_step_obj, R5), R2);
    R0 = step.value;
    R1 = step.extra;
    R4 = savedR4, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnDimmingRegionThenDestroy_80DC588 ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
DimmingRegionResult spawn_own_panel_dimming_region_with_element_value(BattleObject *object, BattleObject *object_addr,
                                                                      u32 *element_value);

enum {
    PHASE_WAIT = 4,
    LIFETIME_FRAMES = 30,
    SOUND_OBJECT_APPEAR = 0x181,
};

/* Bit patterns of the most negative and most positive s32 values, and of -1 as a u32. */
#define INT32_MIN_BITS     0x80000000u
#define INT32_MAX_BITS     0x7FFFFFFFu
#define UNSIGNED_MINUS_ONE 0xFFFFFFFFu

/* Operands whose compare (a - b) produces the given carry and overflow flags,
 * used to hand PlaySoundEffect's carry and overflow through to the caller. */
void compare_operands_for(bool carry, bool overflow, ObjectUpdateResult_sub_80DC588 *result) {
    if (carry) {
        result->cmp_a = overflow ? INT32_MIN_BITS : 1;
        result->cmp_b = overflow ? 1 : 0;
    } else {
        result->cmp_a = overflow ? INT32_MAX_BITS : 0;
        result->cmp_b = overflow ? UNSIGNED_MINUS_ONE : 1;
    }
}

/* First frame: spawn the dimming region on the object's panel, play its sound and start the timer.
 * Later frames: count the timer down and destroy the object when it runs out.
 * object_addr is the object's address for the calls; object is the same object.
 * element_value is set from the last spawn_own_panel_dimming_region call; it stays as it is when there is none. */
ObjectUpdateResult_sub_80DC588 update_timed_object_sub_80DC588_with_element_value(BattleObject *object_addr,
                                                                                  BattleObject *object, u32 spawn_aux1,
                                                                                  u32 spawn_aux2, u32 *element_value) {
    ObjectUpdateResult_sub_80DC588 result;

    result.spawn_aux1 = spawn_aux1;
    result.spawn_aux2 = spawn_aux2;

    if (object->CurPhase == 0) {
        object->CurPhase = PHASE_WAIT;

        DimmingRegionResult region =
            spawn_own_panel_dimming_region_with_element_value(object, object_addr, element_value);
        result.spawn_aux1 = region.aux1;
        result.spawn_aux2 = region.aux2;

        SoundQueueFlags sound = play_sound_effect(SOUND_OBJECT_APPEAR, region.aux2);

        object->Timer = LIFETIME_FRAMES;
        result.result_value = LIFETIME_FRAMES;

        /* carry and overflow of the sound call's final addition */
        u32 sum = sound.lhs + sound.rhs;
        bool carry = sum < sound.lhs;
        bool overflow = ((~(sound.lhs ^ sound.rhs) & (sound.lhs ^ sum)) >> 31) != 0;
        compare_operands_for(carry, overflow, &result);
    } else {
        u32 timer = object->Timer;

        result.result_value = timer - 1;
        result.cmp_a = timer;
        result.cmp_b = 1;
        object->Timer = result.result_value;

        if ((s32)result.result_value <= 0) {
            result.result_value = CUR_STATE_DESTROY;
            object->CurStateActionPhaseAndPhaseInitialized = result.result_value;
        }
    }
    return result;
}

/* The same for callers that do not need element_value. */
ObjectUpdateResult_sub_80DC588 update_timed_object_sub_80DC588(BattleObject *object_addr, BattleObject *object,
                                                               u32 spawn_aux1, u32 spawn_aux2) {
    u32 element_value = 0;
    return update_timed_object_sub_80DC588_with_element_value(object_addr, object, spawn_aux1, spawn_aux2,
                                                              &element_value);
}

/* battleObject_spawnDimmingRegionThenDestroy_80DC588(r5 = battle object) */
Next battleObject_spawnDimmingRegionThenDestroy_80DC588(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    ObjectUpdateResult_sub_80DC588 result =
        update_timed_object_sub_80DC588_with_element_value(G(BattleObject, R5), G(BattleObject, R5), R1, R2, &R3);
    R0 = result.result_value;
    R1 = result.spawn_aux1, R2 = result.spawn_aux2;
    R4 = savedR4, R6 = savedR6, R7 = savedR7;
    SET_FLAGS_CMP(result.cmp_a, result.cmp_b);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_spawnElementPanelObject ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    ELEMENT_PANEL_OBJECT_TYPE = 0xB9, /* type 3 object index of the panel object */
};

/* Spawn an elemental panel object at (panelX, panelY), carrying the given element
 * and damage word, on the same side and facing the same way as its parent.
 * spawnArg3 and spawnArg4 are passed straight through to the type 3 spawn.
 * Hands back the new object (or 0) and the parent's address. */
ElementPanelSpawn spawn_element_panel_object(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                             u32 parentAddr, BattleObject *parent, u32 damage) {
    ElementPanelSpawn result;
    SpawnedBattleObject spawned = spawn_type3(ELEMENT_PANEL_OBJECT_TYPE, panelY, element, spawnArg3, spawnArg4);

    result.object = (uintptr_t)spawned.object;
    result.parentAddr = parentAddr;

    if (spawned.object != 0) {
        BattleObject *newObject = spawned.object;

        newObject->PanelX = panelX;
        newObject->PanelY = panelY;
        newObject->Element = element;
        newObject->DamageAndStaminaDamageCounterDisabler = damage;
        newObject->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        newObject->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    }
    return result;
}

/* Adapter: panel X, panel Y, element, the two spawn arguments and the damage
 * come in from the registers; the parent object is the address in the fifth
 * register. Returns the new object or 0. */
Next battle_spawnElementPanelObject(void) {
    ElementPanelSpawn spawn = spawn_element_panel_object(R0, R1, R2, R3, R4, R5, G(BattleObject, R5), R6);
    R0 = spawn.object;
    R5 = spawn.parentAddr;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnDimmingRegionOnPanel_80DC5DA ── */
DimmingRegionSpawn spawn_and_flag_region(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                         BattleObject *template_obj, u32 damage, u32 region_colors);

/* Collision parameters passed to the dimming region spawner. */
#define DIMMING_REGION_PARAMS 0x0A050401

/* Spawn a dimming-attack collision region on the object's own panel,
 * carrying the object's element and damage. object_addr is the object's
 * guest address, which the spawner records as the region's owner.
 * element_value is set from the last spawn_dimming_region call. */
DimmingRegionResult spawn_own_panel_dimming_region_with_element_value(BattleObject *object, BattleObject *object_addr,
                                                                      u32 *element_value) {
    u32 panelX = object->PanelX;
    u32 panelY = object->PanelY;
    u32 element = object->Element;
    /* damage word, including the stamina-damage/counter-disabler bits */
    u32 damage = object->DamageAndStaminaDamageCounterDisabler;

    DimmingRegionSpawn region_spawn =
        spawn_and_flag_region(panelX, panelY, element, 0, DIMMING_REGION_PARAMS, object_addr, damage, 1);
    *element_value = region_spawn.element;
    return region_spawn.region_result;
}

/* The same for callers that do not need element_value. */
DimmingRegionResult spawn_own_panel_dimming_region(BattleObject *object, BattleObject *object_addr) {
    u32 element_value = 0;
    return spawn_own_panel_dimming_region_with_element_value(object, object_addr, &element_value);
}

/* battleObject_spawnDimmingRegionOnPanel_80DC5DA(r5 = battle object); r1 and r2 are what the spawner returns,
 * r3 is the zero passed to it, r4, r6 and r7 keep the caller's values. */
Next battleObject_spawnDimmingRegionOnPanel_80DC5DA(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    R3 = 0;
    DimmingRegionResult result =
        spawn_own_panel_dimming_region_with_element_value(G(BattleObject, R5), G(BattleObject, R5), &R3);
    R1 = result.aux1;
    R2 = result.aux2;
    R4 = savedR4, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}
