/*
 * battle/objects/judgeman_attacks.c
 * Attack objects of JudgeMan, used by the enemy and by the chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x6d_80D2034 ── */
/* the handlers of off_80D204C (typed functions, called directly) */
void init_object_80D2058(BattleObject *obj);
void update_object_hit_collision(u32 damage_saved_value, BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void step_paused_sprite(BattleObject *obj);
/* generated wrapper: object_updateSpritePaused calls its typed function step_paused_sprite directly (C values, no guest registers) */
static inline u32 call_object_updateSpritePaused_t3_0x6d_80D2034(BattleObject *obj) {
    step_paused_sprite(obj);
    return (u32)(uintptr_t)obj;
}

/* Per-frame entry of battle object type 3, index 0x6D: dispatch on the current state
 * (init, hit-collision update, destroy), then advance the sprite while respecting pause.
 * Returns the object address as the sprite update leaves it. */
static u32 update_t3_object_0x6d(BattleObject *object, BattleObject *object_addr) {
    u32 state_offset = object->CurState; /* byte offset into the table */

    switch (state_offset) {
    case CUR_STATE_INITIALIZE:
        init_object_80D2058(object);
        break;
    case CUR_STATE_UPDATE:
        update_object_hit_collision(0, object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf73cb500) */
        break;
    }
    return call_object_updateSpritePaused_t3_0x6d_80D2034(object_addr);
}

Next t3_0x6d_80D2034(void) {
    u32 saved_r4 = R4;
    R5 = update_t3_object_0x6d(G(BattleObject, R5), G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteAndCollision_80D2058 ── */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
CollisionAlloc create_collision_data(BattleObject *object);
CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 present_collision_data(BattleObject *battle_object);
UnscalableResult release_battle_object_memory(BattleObject *obj);

enum {
    SPAWN_SPRITE_LOAD_FLAGS_battleObject_initSpriteAndCollision_80D2058 = 0x80,
    SPAWN_SPRITE_CATEGORY_battleObject_initSpriteAndCollision_80D2058 = 8,
    SPAWN_SPRITE_INDEX_battleObject_initSpriteAndCollision_80D2058 = 0xF,
    SPAWN_ANIMATION_battleObject_initSpriteAndCollision_80D2058 = 0xA,
    SPAWN_COLLISION_SELF_TYPE_battleObject_initSpriteAndCollision_80D2058 = 0xC,
    SPAWN_COLLISION_TARGET_TYPE_battleObject_initSpriteAndCollision_80D2058 = 0xD,
    SPAWN_COLLISION_HIT_MODIFIER_battleObject_initSpriteAndCollision_80D2058 = 3,
    SPAWN_COLLISION_HIT_EFFECT_battleObject_initSpriteAndCollision_80D2058 = 6
};

/* Spawn setup for this battle object: place it on its panel, load its sprite, then create its
 * collision data and set its HP and per-variant value from Param1.
 * If no collision data is available, the object is freed instead. */
void init_object_80D2058(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    set_coordinates_from_panels(obj);
    obj->Z16 = 0;

    /* load the sprite and start its animation */
    load_object_sprite_sprite_load(SPAWN_SPRITE_LOAD_FLAGS_battleObject_initSpriteAndCollision_80D2058,
                                   SPAWN_SPRITE_CATEGORY_battleObject_initSpriteAndCollision_80D2058,
                                   SPAWN_SPRITE_INDEX_battleObject_initSpriteAndCollision_80D2058, header);
    set_sprite_shadow_flags(header);
    obj->Flags |= OBJECT_FLAG_VISIBLE;
    obj->CurAnim = SPAWN_ANIMATION_battleObject_initSpriteAndCollision_80D2058;
    obj->CurAnimCopy = SPAWN_ANIMATION_battleObject_initSpriteAndCollision_80D2058;
    set_sprite_animation_sprite_setAnimation(header, SPAWN_ANIMATION_battleObject_initSpriteAndCollision_80D2058);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(0, header);
    u32 flip = read_object_flip(obj).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj);

    CollisionData *collisionData = create_collision_data(obj).data;
    if (collisionData == NULL) {
        release_battle_object_memory(obj);
        return;
    }

    setup_collision_data(collisionData, obj, obj, SPAWN_COLLISION_SELF_TYPE_battleObject_initSpriteAndCollision_80D2058,
                         SPAWN_COLLISION_TARGET_TYPE_battleObject_initSpriteAndCollision_80D2058,
                         SPAWN_COLLISION_HIT_MODIFIER_battleObject_initSpriteAndCollision_80D2058);
    set_collision_hit_effect(obj, SPAWN_COLLISION_HIT_EFFECT_battleObject_initSpriteAndCollision_80D2058);
    present_collision_data(obj);

    /* HP depends on the variant */
    u32 hp = byte_80D202C[obj->Param1];
    obj->HP = hp;
    obj->MaxHP = hp;

    u32 variantValue = byte_80D20D8[obj->Param1];
    obj->ExtraWord64 = variantValue;

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battleObject_initSpriteAndCollision_80D2058(r5 = battle object) */
Next battleObject_initSpriteAndCollision_80D2058(void) {
    u32 savedR4 = R4;
    init_object_80D2058(G(BattleObject, R5));
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── battle_objectHitCollisionUpdate ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
DamageResult object_apply_damage(u32 r0, u32 r2, BattleObject *r5);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
bool run_wait_then_advance(BattleObject *obj);
u32 update_sweep_object(BattleObject *object);

enum {
    /* byte offsets into the action handler table off_80D2138 */
    ACTION_WAIT_THEN_ADVANCE = 0,
    ACTION_SWEEP_SLIDE = 4,
};

/* Take the object off the collision grid and mark it for destruction. */
static void destroy_hit_object(BattleObject *object) {
    clear_collision_region_object_clearCollisionRegion(object);
    object->CurState = CUR_STATE_DESTROY;
}

/* Per-frame hit handling of a battle object: apply the damage it took, destroy it if
 * battle_isBattleOver reports nonzero, its damage result is negative or it hit something that
 * stops it, and otherwise run its current action (skipped during time stop) and refresh its
 * collision data. */
void update_object_hit_collision(u32 damage_saved_value, BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if (check_battle_over().result != 0) {
        destroy_hit_object(object);
        return;
    }

    DamageResult damage = object_apply_damage(0, 0, object);
    /* signed "less than" against the overflow of the damage routine's last compare */
    u32 left = damage.flags.a;
    u32 right = damage.flags.b;
    bool overflow = (((left ^ right) & (left ^ (left - right))) >> 31) != 0;
    s32 check_result = damage.check_result;
    bool negative = check_result < 0;
    if (negative != overflow) {
        destroy_hit_object(object);
        return;
    }

    CollisionData *collision = object->CollisionDataPtr;
    u32 hit_flags = collision->FlagsFromCollision;
    u32 stop_mask = byte_80D2144[object->Alliance];
    if (stop_mask & hit_flags) {
        destroy_hit_object(object);
        return;
    }

    if (battle_time_stop_flag() != 0) {
        present_collision_data(object);
        return;
    }

    /* presenting receives the handler's address unless the handler produces another value */
    u32 action = object->CurAction;
    switch (action) {
    case ACTION_WAIT_THEN_ADVANCE:
        run_wait_then_advance(object);
        break;
    case ACTION_SWEEP_SLIDE:
        update_sweep_object(object);
        break;
    default: /* past the table: out of domain */
        break;
    }
    present_collision_data(object);
}

/* battle_objectHitCollisionUpdate(r4, r5 = battle object) */
Next battle_objectHitCollisionUpdate(void) {
    u32 object = R5, saved_r4 = R4;
    update_object_hit_collision(R4, G(BattleObject, R5));
    R5 = object;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_objectPlaySoundWaitThenSetAction4_80D214C ── */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

enum { SOUND_WAIT_PHASE = 4, SOUND_WAIT_SOUND = 0x94, SOUND_WAIT_FRAMES = 0x1E, ACTION_AFTER_SOUND_WAIT = 4 };

/* Phase 0: play the sound and start a wait of 30 frames.
 * Later phases: count the timer down; once it runs out, start the next action. True in phase 0. */
bool run_wait_then_advance(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = SOUND_WAIT_PHASE;
        play_sound_effect(SOUND_WAIT_SOUND, 0);
        obj->Timer = SOUND_WAIT_FRAMES;
        return true;
    }

    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;
    if (remaining < 0) {
        obj->CurAction = ACTION_AFTER_SOUND_WAIT;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
    return false;
}

/* battle_objectPlaySoundWaitThenSetAction4_80D214C(r5 = battle object) -> r1 */
Next battle_objectPlaySoundWaitThenSetAction4_80D214C(void) {
    bool started = run_wait_then_advance(G(BattleObject, R5));
    R1 = set_or_kept(started, SOUND_WAIT_PHASE, R1);
    RETURN_TO_CALLER();
}

/* ── battle_sweepSlideStep_80D2176 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void sweep_panel_step(BattleObject *obj);
/* generated wrapper: battle_sweepPanelStep calls its typed function sweep_panel_step directly (C values, no guest registers) */
static inline void call_battle_sweepPanelStep(BattleObject *obj) {
    sweep_panel_step(obj);
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_sub_80D2176;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_sub_80D2176 call_object_getCoordinatesForPanels_sub_80D2176(
    u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_sub_80D2176){result.x, result.y};
}

bool is_value_in_range_inclusive(s32 boundA, s32 boundB, s32 value);
/* generated wrapper: e_isValueInRangeInclusive calls its typed function is_value_in_range_inclusive directly (C values, no guest registers) */
static inline u32 call_e_isValueInRangeInclusive_sub_80D2176(u32 r0, u32 r1, u32 r2) {
    return is_value_in_range_inclusive((s32)r0, (s32)r1, (s32)r2);
}

u32 set_panels_from_object(BattleObject *obj);

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline void call_object_updateCollisionPanels_sub_80D2176(BattleObject *object) {
    update_collision_panels_object_updateCollisionPanels(object);
}

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_sub_80D2176(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_sub_80D2176(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

/* Panel parameter bit that keeps the object alive while it is on that panel. */
#define SWEEP_PANEL_ALIVE_FLAG 0x10
/* Animation used while sweeping. */
#define SWEEP_ANIM 0xB

/* Update a sweeping attack object: move it, trigger the next sweep step when it
 * reaches the target coordinate of its panel, refresh its collision, and destroy
 * it once its panel no longer has the alive flag.
 * Returns the alive flag while the object survives, else the value left over
 * from clearing its collision region. */
u32 update_sweep_object(BattleObject *object) {
    if (object->CurPhase == 0) {
        object->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        object->CurAnim = SWEEP_ANIM;
        object->ExtraWord68 = 0;
        call_battle_sweepPanelStep(object);
    }

    call_object_getCoordinatesForPanels_result_sub_80D2176 center =
        call_object_getCoordinatesForPanels_sub_80D2176(object->PanelX, object->PanelY);
    /* ExtraWord68 selects the axis being watched: nonzero = X, zero = Y */
    bool watch_x = object->ExtraWord68 != 0;
    u32 target = watch_x ? center.x : center.y;

    u32 old_x = object->XCoord;
    u32 new_x = object->XVelocity + old_x;
    object->XCoord = new_x;
    u32 old_y = object->YCoord;
    u32 new_y = object->YVelocity + old_y;
    object->YCoord = new_y;

    watch_x = object->ExtraWord68 != 0;
    u32 old_pos = watch_x ? old_x : old_y;
    u32 new_pos = watch_x ? new_x : new_y;

    /* take another sweep step if the target is between the old position and the new one */
    if (target != old_pos && call_e_isValueInRangeInclusive_sub_80D2176(new_pos, old_pos, target) != 0) {
        call_battle_sweepPanelStep(object);
    }

    set_panels_from_object(object);
    call_object_updateCollisionPanels_sub_80D2176(object);

    u32 panel_params = call_object_getPanelParameters_sub_80D2176(object->PanelX, object->PanelY);
    if (panel_params & SWEEP_PANEL_ALIVE_FLAG) {
        return SWEEP_PANEL_ALIVE_FLAG;
    }

    u32 clear_leftover = call_object_clearCollisionRegion_sub_80D2176(object);
    object->CurState = CUR_STATE_DESTROY;
    return clear_leftover;
}

/* battle_sweepSlideStep_80D2176(r5 = battle object) -> r1, r5 */
Next battle_sweepSlideStep_80D2176(void) {
    u32 saved_r4 = R4; /* callees may overwrite r4-r6, which this function preserves */
    u32 saved_object = R5;
    u32 saved_r6 = R6;
    R1 = update_sweep_object(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_object;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject6dOnPanel ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

#define SPAWN_OBJECT_ID     0x6D
#define SPAWNED_HEADER_FLAG 0x10

/* Spawn type-3 object 0x6D on a panel as a child of `parent`, giving it the
 * parent's alliance and facing direction. Does nothing more if no object slot
 * is free. spawnZ and spawnParams are only passed through to the spawner.
 * The result holds the header flag and the alliance/facing value after a spawn,
 * else the panel X and element; the parent is returned in both cases. */
SpawnObject6dResult spawn_object_6d_on_panel(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                             BattleObject *parent, u32 damage, u32 extraVars) {
    SpawnObject6dResult unchanged = {panelX, element, (uintptr_t)parent};

    SpawnedBattleObject spawned = spawn_type3(SPAWN_OBJECT_ID, panelY, element, spawnZ, spawnParams);
    if (spawned.object == NULL) {
        return unchanged;
    }

    BattleObject *object = spawned.object;
    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    object->RelatedObject1Ptr = parent;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->ExtraWord60 = extraVars;

    u16 allianceAndFlip = parent->AllianceAndDirectionFlip;
    object->AllianceAndDirectionFlip = allianceAndFlip;

    object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    return (SpawnObject6dResult){SPAWNED_HEADER_FLAG, allianceAndFlip, (uintptr_t)parent};
}

Next battle_spawnObject6dOnPanel(void) {
    SpawnObject6dResult result = spawn_object_6d_on_panel(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, R7);
    R5 = result.parent;
    RETURN_TO_CALLER();
}

/* ── battle_sweepPanelStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battle_sweepPanelStep(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battle_sweepPanelStep(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

/* One step of a sweeping attack object: it runs along its row in the direction it faces.
 * Once the target is not behind it (but in a different row), it makes a single vertical step
 * toward the target row, then goes back to moving horizontally. */
void sweep_panel_step(BattleObject *obj) {
    u32 front = call_object_getFrontDirection_battle_sweepPanelStep(obj); /* column step: +1 or -1 */

    /* ExtraWord68: set after a horizontal step, so a turn is allowed */
    if (obj->ExtraWord68 != 0) {
        /* ExtraWord60: the target object */
        BattleObject *target = obj->ExtraObject60;
        s32 columnsAhead = (target->PanelX - obj->PanelX) * front;

        if (columnsAhead >= 0) {
            u32 targetY = target->PanelY;
            u32 panelY = obj->PanelY;

            if (targetY != panelY) {
                u32 speed = obj->ExtraWord64;

                obj->YVelocity = targetY > panelY ? speed : -speed;
                obj->XVelocity = 0;
                call_object_setCoordinatesFromPanels_battle_sweepPanelStep(obj);
                obj->ExtraWord68 = 0;
                return;
            }
        }
    }

    /* Keep sweeping forward along the row */
    u32 direction = call_object_getFrontDirection_battle_sweepPanelStep(obj);
    obj->XVelocity = direction * obj->ExtraWord64;
    obj->YVelocity = 0;
    call_object_setCoordinatesFromPanels_battle_sweepPanelStep(obj);
    obj->ExtraWord68 = 1;
}

/* battle_sweepPanelStep(r5 = battle object) */
Next battle_sweepPanelStep(void) {
    sweep_panel_step(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t3_0x70_80D25D4 ── */
void step_paused_sprite(BattleObject *obj);
void init_parent_linked_enemy(BattleObject *enemy, u32 spawn_params);
void tick_handle_damage_and_dispatch(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

/* Per-frame update of a battle enemy: run its current state (init, tick/damage or
 * destroy), then step its sprite with the pause-aware update. The
 * parameters of what it spawns are leftovers of the caller. */
static void update_stateful_object(BattleObject *object, u32 spawn_params) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_parent_linked_enemy(object, spawn_params);
        break;
    case CUR_STATE_UPDATE:
        tick_handle_damage_and_dispatch(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
    step_paused_sprite(object);
}

/* t3_0x70_80D25D4(r5 = battle object) */
Next t3_0x70_80D25D4(void) {
    update_stateful_object(G(BattleObject, R5), R4);
    RETURN_TO_CALLER();
}

/* ── battle_initParentLinkedEnemy ── */
void set_coordinates_from_panels(BattleObject *battleObject);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
ObjectFlip read_object_flip(BattleObject *obj);
CollisionAlloc create_collision_data(BattleObject *object);
u32 clear_linked_extra_self_ptr(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
CollisionWalkCompare store_hit_and_cover_panels(BattleObject *battle_object, u32 *row_out, u32 *bitmap_out,
                                                u32 *filter_out);
Type4Obj71Spawn spawn_type4_obj71(u32 x, u32 y, u32 z, u32 params, BattleObject *caller_object);

enum {
    LINKED_ENEMY_SPRITE_LOAD_FLAGS = 0x80,
    LINKED_ENEMY_SPRITE_CATEGORY = 8,
    LINKED_ENEMY_SPRITE_INDEX = 0xF,
    LINKED_ENEMY_ANIM = 0xD,
    LINKED_ENEMY_SELF_TYPE = 0x29, /* collision types of itself and its targets */
    LINKED_ENEMY_TARGET_TYPE = 0x14,
    LINKED_ENEMY_HIT_MODIFIER = 3,
    LINKED_ENEMY_HIT_EFFECT = 6,
};

/* Sets up an enemy that belongs to its related object: it takes that object's damage, HP from a table by
 * Param1, and gets a companion object (ExtraWord7c). Without free collision data it breaks the link and
 * frees itself. */
void init_parent_linked_enemy(BattleObject *enemy, u32 spawn_params) {
    ObjectHeader *header = (ObjectHeader *)enemy;

    set_coordinates_from_panels(enemy);
    enemy->Z16 = 0;
    load_object_sprite_sprite_load(LINKED_ENEMY_SPRITE_LOAD_FLAGS, LINKED_ENEMY_SPRITE_CATEGORY,
                                   LINKED_ENEMY_SPRITE_INDEX, header);
    set_sprite_shadow_flags(header);
    enemy->Flags |= OBJECT_FLAG_VISIBLE;
    enemy->CurAnim = LINKED_ENEMY_ANIM;
    enemy->CurAnimCopy = LINKED_ENEMY_ANIM;
    set_sprite_animation_sprite_setAnimation(header, LINKED_ENEMY_ANIM);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(0, header);
    set_sprite_flip_sprite_setFlip(read_object_flip(enemy).flipped, (uintptr_t)enemy);
    enemy->DamageAndStaminaDamageCounterDisabler = enemy->RelatedObject1Ptr->DamageAndStaminaDamageCounterDisabler;

    CollisionData *collision = create_collision_data(enemy).data;
    if (collision == NULL) {
        clear_linked_extra_self_ptr(enemy);
        release_battle_object_memory(enemy);
        return;
    }
    setup_collision_data(collision, enemy, enemy, LINKED_ENEMY_SELF_TYPE, LINKED_ENEMY_TARGET_TYPE,
                         LINKED_ENEMY_HIT_MODIFIER);
    set_collision_hit_effect(enemy, LINKED_ENEMY_HIT_EFFECT);
    clear_collision_region_object_clearCollisionRegion(enemy);
    /* the companion is spawned with what covering the panels leaves behind */
    u32 walk_row, walk_bitmap, walk_filter;
    store_hit_and_cover_panels(enemy, &walk_row, &walk_bitmap, &walk_filter);

    enemy->HP = byte_80D25CC[enemy->Param1];
    enemy->MaxHP = enemy->HP;
    BattleObject *companion =
        spawn_type4_obj71((uintptr_t)byte_80D25CC, walk_bitmap, walk_filter, spawn_params, enemy).spawned.object;
    enemy->ExtraWord7c = (uintptr_t)companion;
    enemy->RelatedObject2Ptr = NULL;
    enemy->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battle_initParentLinkedEnemy(r5 = battle object) */
Next battle_initParentLinkedEnemy(void) {
    init_parent_linked_enemy(G(BattleObject, R5), R4);
    RETURN_TO_CALLER();
}

/* ── object_tickHandleDamageAndDispatch ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
DamageOutcome apply_collision_damage(u32 kind, u32 spawnArg2, BattleObject *object, bool carry, bool overflow,
                                     u32 *lastDataAddress);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
void explode_and_detach(BattleObject *object);
u32 update_panel_element_collision(BattleObject *obj, u32 caller_value);
u32 wait_phase(BattleObject *obj, u32 unchanged_value);
CollisionPanelsResult set_move_panel_and_action(BattleObject *object, u32 *target_row);
u32 anim_sound_phase(BattleObject *obj, u32 previous_result, u32 sound_param);
void update_attack_state(BattleObject *obj, u32 damageArg, u32 *handedBack);

enum {
    /* CurAction values, as byte offsets into the handler table */
    ACTION_PANEL_ELEMENT_COLLISION = 0x0,
    ACTION_WAIT_object_tickHandleDamageAndDispatch = 0x4,
    ACTION_MOVE_PANEL = 0x8,
    ACTION_ANIM_SOUND = 0xC,
    ACTION_ATTACK = 0x10,

    /* the battle flag bit of time stop, handed to the collision refresh while time is stopped */
    TIME_STOP_BATTLE_FLAG_object_tickHandleDamageAndDispatch = 4,
};

/* Blow up the object, detach it and put it in the destroy state. */
static void destroy_object_object_tickHandleDamageAndDispatch(BattleObject *object) {
    explode_and_detach(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* Per-frame update of an object: handle collision and damage, then run the handler for its
 * current action, or destroy it if the battle check returns nonzero, its related object is set,
 * it runs out of HP, or it collided with something that destroys it. */
void tick_handle_damage_and_dispatch(BattleObject *object) {
    CollisionData *collisionData;
    u32 collisionFlags, alliance, destroyMask;
    u32 presentArg;

    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if (check_battle_over().result != 0 || object->RelatedObject2Ptr != 0) {
        destroy_object_object_tickHandleDamageAndDispatch(object);
        return;
    }

    /* Action 0x10 takes no damage here; otherwise a registered hit costs 1 HP. */
    if (object->CurAction != CUR_ACTION_PLAY_ANIM_WAIT) {
        u32 lastDataAddress;
        /* Hit kind 1: the damage handler leaves HP alone. This function chooses no second
         * argument for it (the original passes on what the hit-effect spawn left), so 0 stands in. */
        DamageOutcome damage = apply_collision_damage(1, 0, object, false, false, &lastDataAddress);

        if (damage.result != 0) {
            s32 hp = object->HP - 1;

            object->HP = hp;
            if (hp <= 0) {
                destroy_object_object_tickHandleDamageAndDispatch(object);
                return;
            }
            object->CurAction = CUR_ACTION_WAIT_TIMER;
            object->PhaseInitialized = 0;
        }
    }

    /* Each alliance has its own set of collision flags that destroy the object. */
    collisionData = object->CollisionDataPtr;
    collisionFlags = collisionData->FlagsFromCollision;
    alliance = object->Alliance;
    destroyMask = byte_80D270C[alliance];
    if ((destroyMask & collisionFlags) != 0) {
        destroy_object_object_tickHandleDamageAndDispatch(object);
        return;
    }

    /* The action handler is skipped during time stop. */
    presentArg = TIME_STOP_BATTLE_FLAG_object_tickHandleDamageAndDispatch;
    if (battle_time_stop_flag() == 0) {
        /* CurAction is a byte offset into the handler table. */
        u32 curAction = object->CurAction;
        u32 handlerAddress = off_80D26F4[curAction / sizeof(*off_80D26F4)];

        /* each handler may replace the value handed on to the collision refresh */
        presentArg = handlerAddress;
        switch (curAction) {
        case ACTION_PANEL_ELEMENT_COLLISION:
            presentArg = update_panel_element_collision(object, handlerAddress);
            break;
        case ACTION_WAIT_object_tickHandleDamageAndDispatch:
            presentArg = wait_phase(object, handlerAddress);
            break;
        case ACTION_MOVE_PANEL: {
            u32 targetRow = handlerAddress;
            CollisionPanelsResult panels = set_move_panel_and_action(object, &targetRow);

            presentArg = (targetRow & ~panels.done_mask) | panels.delta_y;
            break;
        }
        case ACTION_ANIM_SOUND:
            presentArg = anim_sound_phase(object, handlerAddress, collisionFlags);
            break;
        case ACTION_ATTACK:
            update_attack_state(object, collisionFlags, &presentArg);
            break;
        default:
            /* past the end of the table: not a valid action */
            break;
        }
    }

    present_collision_data(object);
}

Next object_tickHandleDamageAndDispatch(void) {
    u32 object = R5;
    tick_handle_damage_and_dispatch(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_panelElementCollisionPhase_80D2714 ── */
CollisionRegionResult spawn_element_collision_at_panel(BattleObject *obj, u32 damage, u32 region_colors);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);

enum {
    SOUND_SPAWN_HIT = 0x94,      /* played when the object appears */
    ACTIVE_FRAMES = 0x1e,        /* lifetime of the object in frames */
    ACTIVE_COLLISION_REGION = 1, /* region set on the first countdown frame */
    ACTION_AFTER_LIFETIME = 4    /* action entered once the timer runs out */
};

/* Spawn an element collision on the object's panel, then count down its lifetime.
 * One frame after spawning, set its collision region; when the timer expires,
 * move on to the next action. Returns the value the last collision call leaves
 * for the caller, or the given one unchanged when no collision call is made. */
u32 update_panel_element_collision(BattleObject *obj, u32 caller_value) {
    if (obj->PhaseInitialized == 0) {
        /* PhaseInitialized value once the collision is spawned */
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        CollisionRegionResult spawned;
        spawned = spawn_element_collision_at_panel(obj, 0, 0);
        play_sound_effect(SOUND_SPAWN_HIT, spawned.panel_y);
        obj->Timer = ACTIVE_FRAMES;
        return spawned.panel_x;
    }

    s32 timer = obj->Timer - 1;
    obj->Timer = timer;

    if (timer == ACTIVE_FRAMES - 1) {
        return set_collision_region_object_setCollisionRegion(obj, ACTIVE_COLLISION_REGION);
    }
    if (timer <= 0) {
        obj->CurAction = ACTION_AFTER_LIFETIME;
        obj->PhaseInitialized = 0;
    }
    return caller_value;
}

/* battle_panelElementCollisionPhase_80D2714(r5 = battle object); r1 is only what the collision calls leave behind */
Next battle_panelElementCollisionPhase_80D2714(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7;
    R1 = update_panel_element_collision(G(BattleObject, R5), R1);
    R4 = saved_r4, R5 = object;
    R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_objectWaitPhase ── */
/* Delay, in frames, before the object's action advances, indexed by Param1. */
#define WAIT_FRAMES_TABLE A_dword_80D277C

/* Wait phase of a battle object: the first call starts a timer chosen by Param1;
 * later calls count it down, and when it runs out the object moves to action 8
 * with its phase reset.
 * On the setup call it returns the table address; otherwise the value passed in
 * as unchanged_value is returned unchanged. */
u32 wait_phase(BattleObject *obj, u32 unchanged_value) {
    if (obj->PhaseInitialized == 0) {
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        u8 param = obj->Param1;
        obj->Timer = dword_80D277C[param];
        return WAIT_FRAMES_TABLE;
    }

    s32 time_left = obj->Timer - 1;
    obj->Timer = time_left;
    if (time_left <= 0) {
        obj->CurAction = CUR_ACTION_DELAY_WAIT;
        obj->PhaseInitialized = 0;
    }
    return unchanged_value;
}

/* battle_objectWaitPhase(battle object) -> the value the wait returns */
Next battle_objectWaitPhase(void) {
    R1 = wait_phase(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── object_setMovePanelAndAction ── */
void set_coordinates_from_panels(BattleObject *battleObject);
TargetPanel_sub_80D29BA check_target_panel(BattleObject *object);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

enum {
    MOVE_ACTION = 4 /* CurAction value for the object's move action */
};

/* Move the object to its target panel (if that panel is accepted), then switch it to the move action,
 * starting from that action's first phase.
 * target_row receives the row that was tested. It is stored before the move, because the calls that
 * follow may leave a different value in that same place. */
CollisionPanelsResult set_move_panel_and_action(BattleObject *object, u32 *target_row) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    /* panel_x is 0 if there is no destination */
    TargetPanel_sub_80D29BA destination = check_target_panel(object);
    *target_row = destination.panel_y;

    if (destination.panel_x != 0) {
        object->PanelX = destination.panel_x;
        object->PanelY = destination.panel_y;
        set_coordinates_from_panels(object);
        panels = update_collision_panels_object_updateCollisionPanels(object);
    }

    object->CurAction = MOVE_ACTION;
    object->PhaseInitialized = 0;

    return panels;
}

/* object_setMovePanelAndAction(object = battle object) */
Next object_setMovePanelAndAction(void) {
    u32 object = R5, caller_r4 = R4, caller_r6 = R6;
    CollisionPanelsResult panels = set_move_panel_and_action(G(BattleObject, R5), &R1);
    R1 = (R1 & ~panels.done_mask) | panels.delta_y;
    R4 = caller_r4;
    R5 = object;
    R6 = caller_r6;
    RETURN_TO_CALLER();
}

/* ── battle_objectAnimSoundPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_objectAnimSoundPhase(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    PHASE_RUNNING = 4,
    SOUND_PHASE_ANIM = 0xF,
    SOUND_PHASE_FRAMES = 24,
    SOUND_PHASE_NEXT_ACTION = 0x10,
    PHASE_STEP = 4,
    LAST_PHASE = 8
};

/* Start the animation and sound, then wait for the next action.
 * Only the setup frame replaces the incoming result. */
u32 anim_sound_phase(BattleObject *obj, u32 previous_result, u32 sound_param) {
    if (obj->PhaseInitialized == 0) {
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        obj->CurAnim = SOUND_PHASE_ANIM;
        obj->CurAnimCopy = BATTLE_OBJ_ANIM_NONE; /* Restart the animation. */
        call_PlaySoundEffect_battle_objectAnimSoundPhase(SOUND_UNK_85, sound_param);

        /* Cycle through the three animation phases. */
        u32 next_phase = obj->CurPhase + PHASE_STEP;
        if (next_phase > LAST_PHASE) {
            next_phase = 0;
        }
        obj->CurPhase = next_phase;

        obj->Timer = SOUND_PHASE_FRAMES;
        return PHASE_RUNNING;
    }

    s32 frames_left = obj->Timer - 1;
    obj->Timer = frames_left;
    if (frames_left > 0) {
        return previous_result;
    }

    /* Reset the phase for the next action. */
    obj->Param2 = 0;
    obj->CurAction = SOUND_PHASE_NEXT_ACTION;
    obj->PhaseInitialized = 0;
    return previous_result;
}

/* battle_objectAnimSoundPhase(r5 = battle object, r2 = sound parameter) -> r1 */
Next battle_objectAnimSoundPhase(void) {
    R1 = anim_sound_phase(G(BattleObject, R5), R1, R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_tickPhaseWithDamage_80D27E2 ── */
DamageOutcome basic_handle_battle_object_damage(u32 kind, u32 spawnArg2, BattleObject *object);
u32 explode_detach_and_report_link(BattleObject *object);
void update_charge_phase(BattleObject *obj, u32 sound_r2);
u32 spawn_attached_objects_in_sequence(BattleObject *obj, u32 carriedValue);
void crack_panel_attack_phase(BattleObject *obj, u32 *handedBack);

/* CurPhase values: byte offsets into the phase handler table off_80D2820 */
enum { PHASE_CHARGE = 0, PHASE_ATTACHED_VOLLEY = 4, PHASE_CRACK_PANEL = 8 };

enum {
    HIT_KIND_KEEP_HP = 1 /* the damage handler leaves HP alone; the 1 HP cost is applied here */
};

/* Attack-state update of a battle object: taking a hit costs it 1 HP and destroys it
 * when that was the last one. Otherwise run the current phase (charge, attached volley,
 * crack panel), and switch to action 4 once Param2 is set.
 * handedBack receives the phase handler's address before the handler runs, and whatever
 * the handler leaves there; it is not written when the object is destroyed. */
void update_attack_state(BattleObject *obj, u32 damageArg, u32 *handedBack) {
    DamageOutcome damage = basic_handle_battle_object_damage(HIT_KIND_KEEP_HP, damageArg, obj);

    if (damage.result != 0) {
        s32 hp = obj->HP - 1;
        obj->HP = hp;
        if (hp <= 0) {
            *handedBack = explode_detach_and_report_link(obj);
            obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
            return;
        }
    }

    u32 phase = obj->CurPhase;
    *handedBack = off_80D2820[phase / sizeof(*off_80D2820)];
    switch (phase) {
    case PHASE_CHARGE:
        update_charge_phase(obj, damage.kind_or_palette_mask);
        break;
    case PHASE_ATTACHED_VOLLEY:
        *handedBack = spawn_attached_objects_in_sequence(obj, *handedBack);
        break;
    case PHASE_CRACK_PANEL:
        crack_panel_attack_phase(obj, handedBack);
        break;
    default:
        break; /* past the end of the table: not a valid phase */
    }

    if (obj->Param2 != 0) {
        obj->CurAction = CUR_ACTION_WAIT_ANIM;
        obj->PhaseInitialized = 0;
    }
}

/* battleObject_tickPhaseWithDamage_80D27E2(r5 = battle object, r2 = passed on to the damage handler) */
Next battleObject_tickPhaseWithDamage_80D27E2(void) {
    update_attack_state(G(BattleObject, R5), R2, &R1);
    RETURN_TO_CALLER();
}

/* ── battle_updateChargePhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_phase_variant_stats(BattleObject *obj);
/* generated wrapper: battleObject_lookupPhaseTiming_80D2A14 calls its typed function get_phase_variant_stats directly (C values, no guest registers) */
static inline u32 call_sub_80D2A14_battle_updateChargePhase(BattleObject *obj) {
    return get_phase_variant_stats(obj);
}

FrontDirection front_direction_of(BattleObject *obj);
SpawnType4Result spawn_type4_with_extra_vars(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                             BattleObject *relatedObject, u32 damageCounterDisabler, u32 extraVars);

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_updateChargePhase(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    CHARGE_ANIM = 0x10,
    CHARGE_DURATION = 60, /* frames the charge lasts */
    CHARGE_SOUND = 0x12B,
    CHARGE_SOUND_PERIOD = 16, /* frames between charge sounds */
    CHARGE_EFFECT_ELEMENT = 1,
    CHARGE_EFFECT_Z = 0x3C,
    CHARGE_EFFECT_PARAMS = 0x0100023C /* spawn parameters of the type-4 effect */
};

/* Charge phase of a battle object: on the first frame, start the charge animation and spawn
 * the effect on the panel in front. Every frame, repeat the charge sound periodically and
 * count down; when the charge runs out, set Param2 to signal that it is done.
 * sound_param goes to PlaySoundEffect if nothing was spawned. On the first frame the spawn's
 * result is stored in *spawn; otherwise *spawn is left unchanged. */
static void step_charge_phase(BattleObject *obj, u32 sound_param, SpawnType4Result *spawn) {
    if (obj->PhaseInitialized == 0) {
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
        obj->CurAnim = CHARGE_ANIM;
        obj->ExtraWord68 = 1;

        u32 phase_timing = call_sub_80D2A14_battle_updateChargePhase(obj);
        u32 front_x = front_direction_of(obj).facing_multiplier + obj->PanelX;
        u32 panel_y = obj->PanelY;
        *spawn = spawn_type4_with_extra_vars(front_x, panel_y, CHARGE_EFFECT_ELEMENT, CHARGE_EFFECT_Z,
                                             CHARGE_EFFECT_PARAMS, obj, phase_timing, (uintptr_t)&obj->ExtraWord68);
        /* the spawn hands back its panel row, which the sound call then receives */
        sound_param = panel_y;

        obj->Timer = CHARGE_DURATION;
        obj->Timer2 = 0;
    }

    /* Timer2: countdown to the next charge sound */
    s32 sound_timer = obj->Timer2 - 1;
    obj->Timer2 = sound_timer;
    if (sound_timer <= 0) {
        call_PlaySoundEffect_battle_updateChargePhase(CHARGE_SOUND, sound_param);
        obj->Timer2 = CHARGE_SOUND_PERIOD;
    }

    /* Timer: frames of charge remaining */
    s32 charge_timer = obj->Timer - 1;
    obj->Timer = charge_timer;
    if (charge_timer <= 0) {
        obj->ExtraWord68 = 0;
        obj->Param2 = 1;
    }
}

/* Run one frame of the charge phase, for callers that need no result. */
void update_charge_phase(BattleObject *obj, u32 sound_param) {
    SpawnType4Result spawn = {0};
    step_charge_phase(obj, sound_param, &spawn);
}

/* battle_updateChargePhase(r5 = battle object, r2) -> r1 */
Next battle_updateChargePhase(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;       /* the effect spawn may overwrite these */
    SpawnType4Result spawn = {.spawn_x_or_init_word = R1}; /* kept if nothing is spawned */
    step_charge_phase(G(BattleObject, R5), R2, &spawn);
    R1 = spawn.spawn_x_or_init_word;
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnAttachedVolleyPhase_80D289E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_phase_variant_stats(BattleObject *obj);
/* generated wrapper: battleObject_lookupPhaseTiming_80D2A14 calls its typed function get_phase_variant_stats directly (C values, no guest registers) */
static inline u32 call_sub_80D2A14_sub_80D289E(BattleObject *obj) {
    return get_phase_variant_stats(obj);
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80D289E(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

SpawnAttachedResult spawn_attached_object_spawn_battleObjectAttached(u32 panel_packed, u32 extra_a, u32 extra_b,
                                                                     u32 extra_c, u32 spawn_params,
                                                                     BattleObject *parent, u32 counter_disabler,
                                                                     u32 extra_word);
/* generated wrapper: spawn_battleObjectAttached calls its typed function spawn_attached_object_spawn_battleObjectAttached directly (C values, no guest registers) */
static inline u32 call_spawn_battleObjectAttached(u32 panel_packed, u32 extra_a, u32 extra_b, u32 extra_c,
                                                  u32 spawn_params, BattleObject *parent, u32 counter_disabler,
                                                  u32 extra_word) {
    return spawn_attached_object_spawn_battleObjectAttached(panel_packed, extra_a, extra_b, extra_c, spawn_params,
                                                            parent, counter_disabler, extra_word)
        .r1;
}

enum {
    VOLLEY_PHASE_INITIALIZED = 4,    /* PhaseInitialized mark written on the setup frame */
    VOLLEY_SIZE = 3,                 /* attached objects in one volley */
    VOLLEY_OBJECT_FACTOR = 0xB333,   /* spawn argument; about 0.7 in 16.16 fixed point */
    VOLLEY_OBJECT_SPAWN_PARAMS = 0xA /* spawn parameters used by this volley */
};

/* Spawn three attached objects, one every 60 frames, one panel in front of the attacker.
 * Returns carriedValue unchanged while waiting (the setup mark on the setup frame),
 * or whatever the spawn leaves in its place. */
u32 spawn_attached_objects_in_sequence(BattleObject *obj, u32 carriedValue) {
    if (obj->PhaseInitialized == 0) {
        carriedValue = VOLLEY_PHASE_INITIALIZED;
        obj->PhaseInitialized = carriedValue;
        obj->CurAnim = CUR_ANIM_STEP_BACK;
        obj->Timer2 = 0; /* number of objects spawned */
        obj->Timer = 0;  /* frames until the next spawn */
    }

    s32 framesLeft = obj->Timer - 1;
    obj->Timer = framesLeft;
    if (framesLeft > 0) {
        return carriedValue;
    }

    u32 variant = call_sub_80D2A14_sub_80D289E(obj);

    /* Target panel, packed as x | (y << 4) */
    u32 panelX = call_object_getFrontDirection_sub_80D289E(obj) + obj->PanelX;
    u32 panelPos = panelX | (obj->PanelY << 4);

    /* Each spawn gets its own word slot in the object, starting at ExtraWord70 */
    u32 *spawnSlot = &obj->ExtraWord70 + obj->Timer2;
    u32 param = obj->ExtraWord7c;

    carriedValue =
        call_spawn_battleObjectAttached(panelPos, param, VOLLEY_OBJECT_FACTOR, (uintptr_t)spawnSlot,
                                        VOLLEY_OBJECT_SPAWN_PARAMS, obj, variant, (uintptr_t)&obj->ExtraWord6c);

    obj->Timer = BATTLE_OBJECT_TIMER_ONE_SECOND_WAIT;

    u32 spawnCount = obj->Timer2 + 1;
    obj->Timer2 = spawnCount;
    if (spawnCount == VOLLEY_SIZE) {
        obj->Param2 = 1; /* all three are out */
    }

    return carriedValue;
}

/* battle_spawnAttachedVolleyPhase_80D289E(r5 = battle object) -> r1 */
Next battle_spawnAttachedVolleyPhase_80D289E(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7; /* used as spawn arguments */
    R1 = spawn_attached_objects_in_sequence(G(BattleObject, R5), R1);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_crackPanelAttackPhase ── */
PanelOnGrid panel_on_grid(u32 column, u32 row);
typedef struct {
    u32 valid;
    u32 row;
} call_object_isValidPanel_result_battle_crackPanelAttackPhase;
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline call_object_isValidPanel_result_battle_crackPanelAttackPhase
call_object_isValidPanel_battle_crackPanelAttackPhase(u32 column, u32 row) {
    PanelOnGrid result = panel_on_grid(column, row);
    return (call_object_isValidPanel_result_battle_crackPanelAttackPhase){result.valid, result.row};
}

u32 get_phase_variant_stats(BattleObject *obj);
/* generated wrapper: battleObject_lookupPhaseTiming_80D2A14 calls its typed function get_phase_variant_stats directly (C values, no guest registers) */
static inline u32 call_sub_80D2A14(BattleObject *obj) {
    return get_phase_variant_stats(obj);
}

CrackPanelResult crack_panel_object_crackPanel(u32 x, u32 y);
/* generated wrapper: object_crackPanel calls its typed function crack_panel_object_crackPanel directly (C values, no guest registers) */
static inline u32 call_object_crackPanel_battle_crackPanelAttackPhase(u32 x, u32 y) {
    return crack_panel_object_crackPanel(x, y).panel_flags;
}

HighlightRegionLeftovers highlight_panel_region(u32 panelX, u32 panelY, u32 shape, u32 flipArgs);
SetupCrackPanelEffectResult setup_crack_panel_effect(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                                     BattleObject *sourceObj, u32 damage);

enum {
    /* frames the attack lasts, and the points in the countdown where things happen */
    CRACK_ATTACK_DURATION = 0x3C,
    CRACK_ATTACK_EFFECT_TIME = 0x1E,
    CRACK_ATTACK_CRACK_TIME = 0x14,
    /* bit of the blink counter that hides the highlight while set */
    HIGHLIGHT_BLINK_OFF_BIT_battle_crackPanelAttackPhase = 4,
    /* panel offset list used to highlight the target */
    TARGET_HIGHLIGHT_SHAPE = 4,
    /* arguments of the crack-panel effect */
    CRACK_EFFECT_ELEMENT = 0x10,
    CRACK_EFFECT_SPAWN_Z = 0,
    CRACK_EFFECT_SPAWN_PARAMS = 0x100
};

/* First frame: start the animation, copy the target panel from the extra vars
 * and reset the timers. Returns the target panel's Y. */
static u32 init_crack_panel_attack(BattleObject *obj) {
    obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    obj->CurAnim = CUR_ANIM_PANEL_MOVE;

    BattleObject *extraVars = obj->ExtraObject60;
    u32 panelX = extraVars->PanelX;
    u32 panelY = extraVars->PanelY;
    obj->Param3 = panelX;
    obj->Param4 = panelY;

    obj->Timer = CRACK_ATTACK_DURATION;
    obj->Timer2 = 0;
    return panelY;
}

/* Attack phase that cracks the target panel (Param3, Param4): the panel blinks,
 * an effect spawns on it, then it cracks. Param2 is set once the timer runs out.
 * handedBack is a value the phase hands back to its caller: it is left alone
 * on the paths that produce nothing new. */
void crack_panel_attack_phase(BattleObject *obj, u32 *handedBack) {
    if (obj->PhaseInitialized == 0) {
        *handedBack = init_crack_panel_attack(obj);
        return;
    }

    u32 blinkTimer = obj->Timer2 + 1;
    obj->Timer2 = blinkTimer;
    /* highlight the target for 4 frames out of every 8 */
    if (!(blinkTimer & HIGHLIGHT_BLINK_OFF_BIT_battle_crackPanelAttackPhase)) {
        u32 panelX = obj->Param3;
        u32 panelY = obj->Param4;
        *handedBack =
            highlight_panel_region(panelX, panelY, TARGET_HIGHLIGHT_SHAPE, obj->AllianceAndDirectionFlip).highlighted;
    }

    s32 timer = obj->Timer - 1;
    obj->Timer = timer;

    if (timer == CRACK_ATTACK_EFFECT_TIME) {
        u32 panelX = obj->Param3;
        u32 panelY = obj->Param4;
        call_object_isValidPanel_result_battle_crackPanelAttackPhase panel =
            call_object_isValidPanel_battle_crackPanelAttackPhase(panelX, panelY);
        *handedBack = panel.row;
        if (panel.valid != 0) {
            u32 damage = call_sub_80D2A14(obj);
            panelX = obj->Param3;
            panelY = obj->Param4;
            *handedBack = setup_crack_panel_effect(panelX, panelY, CRACK_EFFECT_ELEMENT, CRACK_EFFECT_SPAWN_Z,
                                                   CRACK_EFFECT_SPAWN_PARAMS, obj, damage)
                              .allianceOrPanelX;
        }
    } else if (timer == CRACK_ATTACK_CRACK_TIME) {
        u32 panelX = obj->Param3;
        u32 panelY = obj->Param4;
        *handedBack = call_object_crackPanel_battle_crackPanelAttackPhase(panelX, panelY);
    } else if (timer <= 0) {
        obj->Param2 = 1;
    }
}

/* battle_crackPanelAttackPhase(r5 = battle object) -> r1; r4 and r6 are preserved */
Next battle_crackPanelAttackPhase(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    crack_panel_attack_phase(G(BattleObject, R5), &R1);
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battle_spawnType70LinkedObject ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum { LINKED_OBJECT_TYPE = 0x70, LINKED_OBJECT_HEADER_FLAG = 0x10 };

/* Spawn type-3 object #0x70 on the given panel and link it to its parent object.
 * The new object is also written to *ownerSlot so the owner can track it.
 * The first two values of the result are the panel column and element when no object
 * slot was free, else the header flag that was set and the inherited alliance and flip. */
LinkedObjectSpawn spawn_type70_linked_object(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                             BattleObject *parent, BattleObject **ownerSlot, u32 extraVar) {
    SpawnedBattleObject spawned = spawn_type3(LINKED_OBJECT_TYPE, panelY, element, spawnArg3, spawnArg4);
    BattleObject *object = spawned.object;

    if (object == NULL) { /* no free object slot */
        return (LinkedObjectSpawn){panelX, element, (uintptr_t)parent};
    }

    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;

    /* Link the new object with its parent and owner. */
    object->RelatedObject1Ptr = parent;
    object->ExtraWord64 = (uintptr_t)ownerSlot;
    *ownerSlot = object;
    object->ExtraWord60 = extraVar;

    /* Same side and facing as the parent. */
    u32 allianceAndFlip = parent->AllianceAndDirectionFlip;
    object->AllianceAndDirectionFlip = allianceAndFlip;

    object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    return (LinkedObjectSpawn){LINKED_OBJECT_HEADER_FLAG, allianceAndFlip, (uintptr_t)parent};
}

Next battle_spawnType70LinkedObject(void) {
    LinkedObjectSpawn result =
        spawn_type70_linked_object(R0, R1, R2, R3, R4, G(BattleObject, R5), G(BattleObject *, R6), R7);
    R5 = result.parent;
    RETURN_TO_CALLER();
}

/* ── object_setWord50To1_80D29B2 ── */
/* Sets the battle object's word in the RelatedObject2Ptr slot to 1.
 * Here the slot holds a plain flag rather than the address of an object,
 * so it is written as a word. Returns the stored value. */
u32 arm_attack_step(BattleObject *object) {
    u32 *flag_word = (u32 *)&object->RelatedObject2Ptr;
    u32 flag_value = 1;

    *flag_word = flag_value;
    return flag_value;
}

Next object_setWord50To1_80D29B2(void) {
    arm_attack_step(G(BattleObject, R0));
    RETURN_TO_CALLER();
}

/* ── battleObject_validateMovePanel_80D29BA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelCheckResult_object_checkPanelParameters check_panel_flags(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear);
/* generated wrapper: object_checkPanelParameters calls its typed function check_panel_flags directly (C values, no guest registers) */
static inline u32 call_object_checkPanelParameters_sub_80D29BA(u32 object, u32 aux, u32 wanted_set, u32 wanted_clear) {
    return check_panel_flags(object, aux, wanted_set, wanted_clear).result;
}

/* The object's extra variables, layout as this function uses it: the row of the target panel. */
typedef struct {
    u8 pad_00[0x13];
    u8 TargetPanelY;
} ValidateMovePanelExtraVars;

/* Test the panel in the object's column, on the row stored in its ExtraVars,
 * against the panel parameters for the object's alliance. */
TargetPanel_sub_80D29BA check_target_panel(BattleObject *object) {
    TargetPanel_sub_80D29BA target;
    target.panel_x = object->PanelX;
    target.panel_y = ((ValidateMovePanelExtraVars *)object->ExtraBytes60)->TargetPanelY;

    /* One 8-byte entry per alliance: required flags, then forbidden flags. */
    const Rec_byte_80D29E4 *params = &byte_80D29E4[object->Alliance];
    u32 required_flags = params->unk_00;
    u32 forbidden_flags = params->unk_04;

    if (call_object_checkPanelParameters_sub_80D29BA(target.panel_x, target.panel_y, required_flags, forbidden_flags) ==
        0) {
        target.panel_x = 0;
    }
    return target;
}

/* battleObject_validateMovePanel_80D29BA(r5 = battle object) -> r0 = panel X or 0, r1 = panel Y */
Next battleObject_validateMovePanel_80D29BA(void) {
    TargetPanel_sub_80D29BA target = check_target_panel(G(BattleObject, R5));
    R0 = target.panel_x;
    R1 = target.panel_y;
    RETURN_TO_CALLER();
}

/* ── object_spawnElementCollisionAtPanel ── */
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

#define ELEMENT_COLLISION_PARAMS 0x605FF01 /* collision setup word passed to the spawner */

/* Spawn a collision region on the panel the battle object stands on,
 * carrying the object's element. The object is also the spawner's template
 * object. The spawner's result is handed on to the caller. */
CollisionRegionResult spawn_element_collision_at_panel(BattleObject *obj, u32 damage, u32 region_colors) {
    return spawn_collision_region_impl(obj->PanelX, obj->PanelY, obj->Element, 0, ELEMENT_COLLISION_PARAMS, obj, damage,
                                       region_colors);
}

/* object_spawnElementCollisionAtPanel(r5 = battle object) -> r1, r2, r5 */
Next object_spawnElementCollisionAtPanel(void) {
    u32 saved_r4 = R4, object = R5, saved_r6 = R6, saved_r7 = R7; /* the original keeps these across the spawn */
    R6 = 0, R7 = 0; /* further spawner inputs, both zero for this collision */
    CollisionRegionResult res = spawn_element_collision_at_panel(G(BattleObject, R5), R6, R7);
    R1 = res.panel_x;
    R2 = res.panel_y;
    R4 = saved_r4, R5 = object;
    R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_lookupPhaseTiming_80D2A14 ── */
/* Look up the packed pair of timing values for a battle object.
 * Low halfword: value chosen by phase + variant (Param1).
 * High halfword: value chosen by variant alone. */
u32 get_phase_variant_stats(BattleObject *obj) {
    u32 phase = obj->CurPhase;
    u32 variant = obj->Param1;

    /* ROM table of phase timings, indexed by phase + variant */
    u32 phase_timing = byte_80D2A34[(phase + variant)];
    /* ROM table of per-variant constants */
    u32 variant_value = byte_80D2A50[variant];

    return phase_timing | (variant_value << 16);
}

/* battleObject_lookupPhaseTiming_80D2A14(battle object in R5) -> R0 = phase timing | variant value << 16 */
Next battleObject_lookupPhaseTiming_80D2A14(void) {
    R0 = get_phase_variant_stats(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_clearLinkedExtraSelfPtr ── */
/* Extra-vars layout as this function uses it: the second word is the address of the owner's
 * "linked extra object" slot. */
typedef struct {
    u8 pad_00[4];
    BattleObject **LinkSlot;
} LinkedExtraVars;

/* Clear the owner's "linked extra object" slot, but only if it still points at this object.
 * Returns the slot's address, which the caller receives as its result. */
u32 clear_linked_extra_self_ptr(BattleObject *object) {
    LinkedExtraVars *extra_vars = (LinkedExtraVars *)object->ExtraVars;
    BattleObject **link_slot = extra_vars->LinkSlot;

    if (*link_slot == object) {
        *link_slot = NULL;
    }

    return (uintptr_t)link_slot;
}

/* battle_clearLinkedExtraSelfPtr(battle object) -> r1 = link slot address */
Next battle_clearLinkedExtraSelfPtr(void) {
    R1 = clear_linked_extra_self_ptr(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_playBombHitAndDetach_80D2A68 ── */
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 clear_linked_extra_self_ptr(BattleObject *object);
void free_battle_object_slot_if_zero(u32 object);

/* A bomb-type object hits: spawn an effect at its position, play the impact
 * sound, then remove its collision region and detach it from its links.
 * Returns what the self-link clearing step returned. */
u32 explode_detach_and_report_link(BattleObject *object) {
    u32 x = object->XCoord;
    u32 y = object->YCoord;
    u32 z = object->ZCoord;

    spawn_effect_object_0(x, y, z, 0);
    /* the sound parameter is the Y coordinate that was set up for the spawn */
    play_sound_effect(SOUND_HIT_BOMB_1, y);

    clear_collision_region_object_clearCollisionRegion(object);
    u32 self_link_result = clear_linked_extra_self_ptr(object);

    object->ExtraWord68 = 0;
    free_battle_object_slot_if_zero(object->ExtraWord7c);

    return self_link_result;
}

void explode_and_detach(BattleObject *object) {
    explode_detach_and_report_link(object);
}

/* battleObject_playBombHitAndDetach_80D2A68(r5 = battle object) -> r1 = result of clearing the self-link */
Next battleObject_playBombHitAndDetach_80D2A68(void) {
    BattleObject *object = G(BattleObject, R5);
    R1 = explode_detach_and_report_link(object);
    R5 = (u32)(uintptr_t)object;
    RETURN_TO_CALLER();
}

/* ── t3_0x94_80D7ACC ── */
/* the handlers of off_80D7AE4 (typed functions, called directly) */
void init_sprite_and_collision_object_initSpriteAndCollision(BattleObject *object);
void update_collision_object_sub_80D7B5C(BattleObject *object, u32 steeringWord);
void destroy_and_bump_counter(BattleObject *object);
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow);

/* Per-frame update of battle object type 3, index 0x94: run the handler for the
 * object's current state (init, main update or destroy), then update its sprite,
 * respecting timestop. */
static void update_t3_0x94(BattleObject *object, u32 steeringWord, u32 palette_record, u32 last_value, bool carry,
                           bool overflow) {
    /* CurState is used directly as a byte offset into the table of word pointers */
    u32 state_offset = object->CurState;

    switch (state_offset) {
    case CUR_STATE_INITIALIZE:
        init_sprite_and_collision_object_initSpriteAndCollision(object);
        break;
    case CUR_STATE_UPDATE:
        update_collision_object_sub_80D7B5C(object, steeringWord);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_bump_counter(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0xf736b500) */
        break;
    }
    advance_sprite_timestop((ObjectHeader *)object, (ObjectHeader *)object, object, palette_record, last_value, carry,
                            overflow);
}

/* t3_0x94_80D7ACC(r5 = battle object) */
Next t3_0x94_80D7ACC(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6;
    update_t3_0x94(G(BattleObject, object), R7, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG());
    R5 = object;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_initSpriteAndCollision ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_object_initSpriteAndCollision(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);

ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
/* generated wrapper: sprite_hasShadow calls its typed function set_sprite_shadow_flags directly (C values, no guest registers) */
static inline void call_sprite_hasShadow_object_initSpriteAndCollision(ObjectHeader *object) {
    set_sprite_shadow_flags(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_initSpriteAndCollision(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_object_initSpriteAndCollision(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_object_initSpriteAndCollision(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_object_initSpriteAndCollision(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_object_initSpriteAndCollision(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

CollisionAlloc create_collision_data(BattleObject *object);
/* generated wrapper: object_createCollisionData calls its typed function create_collision_data directly (C values, no guest registers) */
static inline u32 call_object_createCollisionData_object_initSpriteAndCollision(BattleObject *object) {
    CollisionAlloc result = create_collision_data(object);
    return (u32)(uintptr_t)result.data;
}

CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
/* generated wrapper: object_setupCollisionData calls its typed function setup_collision_data_reporting_frozen_flags directly (C values, no guest registers) */
static inline u32 call_object_setupCollisionData_object_initSpriteAndCollision(u32 out_ptr, u32 table_self,
                                                                               u32 table_target, u32 hit_modifier,
                                                                               BattleObject *r5) {
    u32 frozen_self_flags = table_target;
    CollisionSetupResult result = setup_collision_data_reporting_frozen_flags(
        G(CollisionData, out_ptr), r5, r5, table_self, table_target, hit_modifier, &frozen_self_flags);
    return result.status_arg;
}

u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
/* generated wrapper: object_setCollisionHitEffect calls its typed function set_collision_hit_effect directly (C values, no guest registers) */
static inline void call_object_setCollisionHitEffect_object_initSpriteAndCollision(u32 hit_effect,
                                                                                   BattleObject *battle_object) {
    set_collision_hit_effect(battle_object, (u8)hit_effect);
}

u32 present_collision_data(BattleObject *battle_object);

UnscalableResult release_battle_object_memory(BattleObject *obj);
typedef struct {
    u32 value;
    bool z;
    bool n;
} call_object_freeMemory_result_object_initSpriteAndCollision;
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline call_object_freeMemory_result_object_initSpriteAndCollision
call_object_freeMemory_object_initSpriteAndCollision(BattleObject *obj) {
    UnscalableResult result = release_battle_object_memory(obj);
    return (call_object_freeMemory_result_object_initSpriteAndCollision){
        result.value, (u32)result.flags_a + (u32)result.flags_b == 0,
        (s32)((u32)result.flags_a + (u32)result.flags_b) < 0};
}

enum {
    SPRITE_LOAD_FLAGS_object_initSpriteAndCollision = 0x80,
    SPRITE_CATEGORY_object_initSpriteAndCollision = 8,
    SPRITE_INDEX_object_initSpriteAndCollision = 0xF,
    COLLISION_SELF_TYPE_object_initSpriteAndCollision = 4,
    COLLISION_TARGET_TYPE_object_initSpriteAndCollision = 5,
    COLLISION_HIT_MODIFIER_object_initSpriteAndCollision = 1,
    COLLISION_HIT_EFFECT_object_initSpriteAndCollision = 6
};

/* Set up a battle object's sprite and its collision data. On success the object moves to
 * its update state. If no collision data can be allocated, bump the counter its ExtraVars
 * points to and free the object. */
void init_sprite_and_collision_object_initSpriteAndCollision(BattleObject *object) {
    call_object_setCoordinatesFromPanels_object_initSpriteAndCollision(object);
    object->Z16 = 0;

    load_object_sprite_sprite_load(SPRITE_LOAD_FLAGS_object_initSpriteAndCollision,
                                   SPRITE_CATEGORY_object_initSpriteAndCollision,
                                   SPRITE_INDEX_object_initSpriteAndCollision, (ObjectHeader *)object);
    call_sprite_hasShadow_object_initSpriteAndCollision((ObjectHeader *)object);
    object->Flags = object->Flags | OBJECT_FLAG_VISIBLE;

    object->CurAnim = CUR_ANIM_DELAY;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_SPRITE_COLLISION;
    call_sprite_setAnimation_object_initSpriteAndCollision(BATTLE_OBJ_ANIM_SPRITE_COLLISION, (ObjectHeader *)object);
    call_sprite_loadAnimationData_object_initSpriteAndCollision((ObjectHeader *)object);
    call_sprite_setPalette_object_initSpriteAndCollision(0, (ObjectHeader *)object);
    call_sprite_setFlip_object_initSpriteAndCollision(call_object_getFlip_object_initSpriteAndCollision(object),
                                                      (uintptr_t)object);

    u32 collision = call_object_createCollisionData_object_initSpriteAndCollision(object);
    if (collision != 0) {
        call_object_setupCollisionData_object_initSpriteAndCollision(
            collision, COLLISION_SELF_TYPE_object_initSpriteAndCollision,
            COLLISION_TARGET_TYPE_object_initSpriteAndCollision, COLLISION_HIT_MODIFIER_object_initSpriteAndCollision,
            object);
        call_object_setCollisionHitEffect_object_initSpriteAndCollision(
            COLLISION_HIT_EFFECT_object_initSpriteAndCollision, object);
        present_collision_data(object);

        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    } else {
        u32 *counter = object->ExtraWords60;
        *counter = *counter + 1;

        call_object_freeMemory_object_initSpriteAndCollision(object);
    }
}

/* object_initSpriteAndCollision(r5 = object) */
Next object_initSpriteAndCollision(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    init_sprite_and_collision_object_initSpriteAndCollision(G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickCollisionAndAction_80D7B5C ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 present_collision_data(BattleObject *battle_object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 timed_sfx_action(BattleObject *obj, u32 prev_aux, u32 sound_arg);
u32 update_sliding_object_battleObject_updateMoveToTargetPanel_80D7BE0(BattleObject *obj, u32 steering_word);

/* byte offsets into the action handler table, as CurAction holds them */
enum { ACTION_TIMED_SFX = 0, ACTION_MOVE_TO_TARGET_PANEL = 4 };

/* Destroy the object if the battle check returns nonzero or it hit something that stops its side;
 * otherwise run its current action and present its collision data. */
void update_collision_object_sub_80D7B5C(BattleObject *object, u32 steeringWord) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    bool destroy = check_battle_over().result != 0;
    u32 collisionFlags = 0;

    if (!destroy) {
        collisionFlags = object->CollisionDataPtr->FlagsFromCollision;
        destroy = (byte_80D7BA8[object->Alliance] & collisionFlags) != 0;
    }

    if (destroy) {
        clear_collision_region_object_clearCollisionRegion(object);
        object->CurState = CUR_STATE_DESTROY;
        return;
    }

    u32 actionOffset = object->CurAction;
    u32 handler = off_80D7B9C[actionOffset / sizeof(*off_80D7B9C)];
    /* what the handler leaves here is passed on to the collision presentation */

    switch (actionOffset) {
    case ACTION_TIMED_SFX:
        timed_sfx_action(object, handler, collisionFlags);
        break;
    case ACTION_MOVE_TO_TARGET_PANEL:
        update_sliding_object_battleObject_updateMoveToTargetPanel_80D7BE0(object, steeringWord);
        break;
    default: /* past the end of the table: out of domain */
        break;
    }

    present_collision_data(object);
}

Next battleObject_tickCollisionAndAction_80D7B5C(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    update_collision_object_sub_80D7B5C(G(BattleObject, R5), R7);
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_objectTimedSfxAction ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* the sound engine's working values after the call, in the order it leaves them */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battle_objectTimedSfxAction(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    SFX_ACTION_PHASE_COUNTDOWN = 4, /* CurPhase once the sound has been started */
    SFX_ACTION_NEXT_ACTION = 4,     /* CurAction entered when the timer runs out */
    SFX_ACTION_SOUND = 0x94,
    SFX_ACTION_FRAMES_PER_PARAM = 0xC,
    SFX_ACTION_BASE_FRAMES = 0x1E
};

/* Play a sound effect, wait 30 + 12 * Param1 frames, then move the object to its next action. */
u32 timed_sfx_action(BattleObject *obj, u32 prev_aux, u32 sound_arg) {
    u32 result;
    u32 timer;
    u32 timer_before;
    u32 timer_after;

    result = prev_aux;

    if (obj->CurPhase == 0) {
        /* First frame: start the sound and set the wait time. */
        obj->CurPhase = SFX_ACTION_PHASE_COUNTDOWN;
        call_PlaySoundEffect_battle_objectTimedSfxAction(SFX_ACTION_SOUND, sound_arg);

        timer = obj->Param1 * SFX_ACTION_FRAMES_PER_PARAM + SFX_ACTION_BASE_FRAMES;
        obj->Timer = timer;
        result = SFX_ACTION_FRAMES_PER_PARAM;
        return result;
    }

    timer_before = obj->Timer;
    timer_after = timer_before - 1;
    obj->Timer = timer_after;

    if ((s32)timer_after < 0) {
        /* Time is up: switch action and restart its phase state. */
        obj->CurAction = SFX_ACTION_NEXT_ACTION;
        obj->CurPhaseAndPhaseInitialized = 0;
    }
    return result;
}

/* Adapter: the battle object and the sound argument come in from the caller, the result goes back out. */
Next battle_objectTimedSfxAction(void) {
    u32 result = timed_sfx_action(G(BattleObject, R5), R1, R2);
    R1 = result;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateMoveToTargetPanel_80D7BE0 ── */
FoundPanel find_nearest_panel_ahead(BattleObject *object);
u32 update_homing_movement(BattleObject *obj, u32 saved_r7);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
bool is_value_in_range_inclusive(s32 boundA, s32 boundB, s32 value);
StoredPanelCheck_battle_objectIsOnStoredPanel check_object_on_stored_panel(BattleObject *object);
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

#define PANEL_FLAG_KEEPS_OBJECT 0x10 /* panel parameter bit the object needs to stay alive */

/* Remove the object's collision region and switch it to the destroy state. */
static void destroy_sliding_object(BattleObject *obj) {
    clear_collision_region_object_clearCollisionRegion(obj);
    obj->CurState = CUR_STATE_DESTROY;
}

/* Per-frame update of a sliding battle object. It moves by its velocity, and each time it
 * passes the center of its current panel it picks its next step. It is destroyed on a
 * stored panel, or on a panel without the required flag.
 * Returns 0 if destroyed, else the panel flag that kept the object alive. */
u32 update_sliding_object_battleObject_updateMoveToTargetPanel_80D7BE0(BattleObject *obj, u32 steering_word) {
    /* First frame: set the animation and plan the first step. */
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        obj->CurAnim = CUR_ANIM_WAIT;

        FoundPanel ahead = find_nearest_panel_ahead(obj);
        obj->ExtraWord64 = ahead.x;
        obj->ExtraWord68 = ahead.y;
        steering_word = update_homing_movement(obj, steering_word);
    }

    PanelPos_object_getCoordinatesForPanels center = panel_to_screen_coords(obj->PanelX, obj->PanelY);

    /* Param2 selects the axis of travel: 0 = X, otherwise Y. */
    bool along_y = obj->Param2 != 0;
    u32 panel_center = along_y ? center.y : center.x;

    u32 old_x = obj->XCoord;
    u32 new_x = obj->XVelocity + old_x;
    obj->XCoord = new_x;

    u32 old_y = obj->YCoord;
    u32 new_y = obj->YVelocity + old_y;
    obj->YCoord = new_y;

    u32 old_pos = along_y ? old_y : old_x;
    u32 new_pos = along_y ? new_y : new_x;

    /* Did this frame's movement reach the panel center? */
    if (panel_center != old_pos && is_value_in_range_inclusive(new_pos, old_pos, panel_center)) {
        if (check_object_on_stored_panel(obj).on_panel != 0) {
            destroy_sliding_object(obj);
            return 0;
        }
        update_homing_movement(obj, steering_word);
    }

    set_panels_from_object(obj);
    update_collision_panels_object_updateCollisionPanels(obj);

    u32 panel_params = find_panel_parameters(obj->PanelX, obj->PanelY).flags;
    if ((panel_params & PANEL_FLAG_KEEPS_OBJECT) == 0) {
        destroy_sliding_object(obj);
        return 0;
    }

    return PANEL_FLAG_KEEPS_OBJECT;
}

Next battleObject_updateMoveToTargetPanel_80D7BE0(void) {
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    R1 = update_sliding_object_battleObject_updateMoveToTargetPanel_80D7BE0(G(BattleObject, R5), R7);
    R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── object_destroyAndBumpCounter ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 release_battle_object_object_genericDestroy(BattleObject *object);
/* generated wrapper: object_genericDestroy calls its typed function release_battle_object_object_genericDestroy directly (C values, no guest registers) */
static inline void call_object_genericDestroy_object_destroyAndBumpCounter(BattleObject *object) {
    release_battle_object_object_genericDestroy(object);
}

/* Destroy a battle object and count it: bump the counter that the object's
 * ExtraVars word points to, then run the generic destroy. */
void destroy_and_bump_counter(BattleObject *object) {
    u32 *counter = object->ExtraWords60;

    (*counter)++;
    call_object_genericDestroy_object_destroyAndBumpCounter(object); /* leaves the output registers and flags */
}

/* object_destroyAndBumpCounter(r5 = battle object) */
Next object_destroyAndBumpCounter(void) {
    destroy_and_bump_counter(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnChildOnPanel_80D7C7E ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    PANEL_CHILD_OBJECT_INDEX = 0x94, /* type-3 battle object spawned here */
};

/* Spawn type-3 object 0x94 on a panel, as a child of `parent`, copying the parent's alliance and
 * facing. `parent` is handed back unchanged. */
BattleObject *spawn_child_object_94(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                    BattleObject *parent, u32 damage, u32 *extraVars) {
    /* the spawn takes the panel Y and the element as its first two coordinates */
    SpawnedBattleObject spawn = spawn_type3(PANEL_CHILD_OBJECT_INDEX, panelY, element, spawnZ, spawnParams);

    if (spawn.object != NULL) {
        /* pointer field SpawnedBattleObject.object is still u32 */
        BattleObject *child = spawn.object;

        child->PanelX = panelX;
        child->PanelY = panelY;
        child->Element = element;
        child->RelatedObject1Ptr = parent;
        child->DamageAndStaminaDamageCounterDisabler = damage;
        child->ExtraWord60 = (uintptr_t)extraVars;
        child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        child->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    } else {
        /* no free object slot: bump the counter at the start of the extra vars */
        ++*extraVars;
    }
    return parent;
}

/* battleObject_spawnChildOnPanel_80D7C7E(r0 = panel X, r1 = panel Y, r2 = element, r3, r4 = spawn arguments,
 *             r5 = parent object, r6 = damage, r7 = extra vars) */
Next battleObject_spawnChildOnPanel_80D7C7E(void) {
    BattleObject *out = spawn_child_object_94(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, G(u32, R7));
    R5 = (u32)(uintptr_t)out;
    RETURN_TO_CALLER();
}

/* ── battleObject_setFlipFromXVelocity_80D7CB0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_sub_80D7CB0(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

/* Face the object's sprite along its horizontal movement: unflipped when moving
 * right, flipped when moving left, left as it is when not moving horizontally.
 * object_addr is the object's guest address (the sprite call takes it); obj is
 * the same object viewed through the struct. */
void face_x_velocity(u32 object_addr, BattleObject *obj) {
    s32 x_velocity = obj->XVelocity;

    if (x_velocity > 0) {
        call_sprite_setFlip_sub_80D7CB0(0, object_addr); /* unflipped */
    } else if (x_velocity < 0) {
        call_sprite_setFlip_sub_80D7CB0(1, object_addr); /* flipped */
    }
}

/* battleObject_setFlipFromXVelocity_80D7CB0(r5 = battle object) */
Next battleObject_setFlipFromXVelocity_80D7CB0(void) {
    face_x_velocity(R5, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_findNearestPanelAheadFiltered ── */
FrontDirection front_direction_of(BattleObject *obj);
PanelSearch_object_getFirstPanelInDirectionFiltered find_first_panel_in_direction(u32 panelX, u32 panelY,
                                                                                  u32 requiredFlags, u32 forbiddenFlags,
                                                                                  u32 stepX);
PanelColumnScan scan_panel_column(u32 object, u8 *panel_id_list, u32 param2, u32 param3);

enum {
    FIRST_COLUMN_object_findNearestPanelAheadFiltered = 1,
    LAST_COLUMN = 6,
    COLUMN_BEFORE_FIELD = 0, /* "nothing found" column past the left edge */
    COLUMN_AFTER_FIELD = 7,  /* "nothing found" column past the right edge */
    PANEL_ID_X_MASK = 7,     /* a panel ID is (y << 4) | x */
    PANEL_ID_Y_SHIFT = 4,
    PANEL_LIST_SIZE = 4 /* room for the matches in one column */
};

/* Panel filter for the object's side. */
static u32 panel_filter_for(BattleObject *object) {
    return off_80D7D44[object->Alliance];
}

/* Find the nearest panel ahead of the object that passes its side's filter:
 * first straight along its row, then column by column from its own back edge.
 * If nothing matches, x is the column beyond the far edge of the field and y is
 * the object's row. */
FoundPanel find_nearest_panel_ahead(BattleObject *object) {
    FoundPanel found;
    u8 panelList[PANEL_LIST_SIZE];
    u32 direction = front_direction_of(object).facing_multiplier;

    u32 startX = object->Alliance != 0 ? LAST_COLUMN : FIRST_COLUMN_object_findNearestPanelAheadFiltered;
    u32 startY = object->PanelY;
    PanelSearch_object_getFirstPanelInDirectionFiltered inRow =
        find_first_panel_in_direction(startX, startY, panel_filter_for(object), 0, direction);
    if (inRow.panelX != 0) {
        found.x = inRow.panelX;
        found.y = inRow.panelY;
        return found;
    }

    s32 column = object->Alliance != 0 ? LAST_COLUMN : FIRST_COLUMN_object_findNearestPanelAheadFiltered;
    do {
        if (scan_panel_column(column, panelList, panel_filter_for(object), 0).count != 0) {
            u32 panelId = panelList[0]; /* take the first match */
            found.x = panelId & PANEL_ID_X_MASK;
            found.y = panelId >> PANEL_ID_Y_SHIFT;
            return found;
        }
        column += direction;
    } while (column >= FIRST_COLUMN_object_findNearestPanelAheadFiltered && column <= LAST_COLUMN);

    found.y = object->PanelY;
    found.x = object->Alliance != 0 ? COLUMN_BEFORE_FIELD : COLUMN_AFTER_FIELD;
    return found;
}

/* object_findNearestPanelAheadFiltered(r5 = object) -> r0 = panel X, r1 = panel Y */
Next object_findNearestPanelAheadFiltered(void) {
    u32 savedR4 = R4;
    u32 savedR7 = R7;
    FoundPanel found = find_nearest_panel_ahead(G(BattleObject, R5));
    R4 = savedR4;
    R7 = savedR7;
    R0 = found.x;
    R1 = found.y;
    RETURN_TO_CALLER();
}

/* ── battleObject_steerTowardTargetPanel_80D7D4C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80D7D4C(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

void face_x_velocity(u32 object_addr, BattleObject *obj);
/* generated wrapper: battleObject_setFlipFromXVelocity_80D7CB0 calls its typed function face_x_velocity directly (C values, no guest registers) */
static inline void call_sub_80D7CB0(BattleObject *r5) {
    face_x_velocity((u32)(uintptr_t)r5, r5);
}

/* Movement axis. Param2 remembers the axis the object last steered along. */
enum { AXIS_X = 0, AXIS_Y = 1 };

#define AXIS_COUNT   2
#define HOMING_SPEED 0x24000

/* Head toward the target panel one axis at a time, trying the axis not used last first.
 * If the object is already on the target panel, turn it around instead. */
static void steer_toward_target_panel(BattleObject *obj) {
    u32 axis = obj->Param2 == AXIS_X ? AXIS_Y : AXIS_X;
    bool steered = false;
    int tried;

    for (tried = 0; tried < AXIS_COUNT && !steered; tried++) {
        s32 target, panel;

        if (axis == AXIS_X) {
            target = obj->ExtraWord64;
            panel = obj->PanelX;
        } else {
            target = obj->ExtraWord68;
            panel = obj->PanelY;
        }

        if (target != panel) {
            s32 velocity = target > panel ? HOMING_SPEED : -HOMING_SPEED;

            obj->Param2 = axis;
            if (axis == AXIS_X) {
                obj->XVelocity = velocity;
                obj->YVelocity = 0;
            } else {
                obj->YVelocity = velocity;
                obj->XVelocity = 0;
            }
            steered = true;
        } else {
            axis = axis == AXIS_X ? AXIS_Y : AXIS_X;
        }
    }

    if (!steered) {
        /* Aligned on both axes: reverse direction. */
        obj->XVelocity = 0 - obj->XVelocity;
        obj->YVelocity = 0 - obj->YVelocity;
    }

    call_object_setCoordinatesFromPanels_sub_80D7D4C(obj);
    call_sub_80D7CB0(obj);
}

/* Steers the object and hands back r7 as it was on entry. */
u32 update_homing_movement(BattleObject *obj, u32 saved_r7) {
    steer_toward_target_panel(obj);
    return saved_r7;
}

/* battleObject_steerTowardTargetPanel_80D7D4C(r5 = battle object) -> r7 (unchanged) */
Next battleObject_steerTowardTargetPanel_80D7D4C(void) {
    R7 = update_homing_movement(G(BattleObject, R5), R7);
    RETURN_TO_CALLER();
}

/* ── battle_objectIsOnStoredPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPosition_convertXYToPanelXY_800E258 position_to_panel(s32 x, s32 y);
typedef struct {
    u32 column;
    u32 row;
} call_convertXYToPanelXY_800E258_result_battle_objectIsOnStoredPanel;
/* generated wrapper: convertXYToPanelXY_800E258 calls its typed function position_to_panel directly (C values, no guest registers) */
static inline call_convertXYToPanelXY_800E258_result_battle_objectIsOnStoredPanel
call_convertXYToPanelXY_800E258_battle_objectIsOnStoredPanel(u32 r0, u32 r1) {
    PanelPosition_convertXYToPanelXY_800E258 result = position_to_panel((s32)r0, (s32)r1);
    return (call_convertXYToPanelXY_800E258_result_battle_objectIsOnStoredPanel){result.column, result.row};
}

/* Is the battle object's current position on the panel saved in its ExtraVars? */
StoredPanelCheck_battle_objectIsOnStoredPanel check_object_on_stored_panel(BattleObject *object) {
    StoredPanelCheck_battle_objectIsOnStoredPanel check;
    call_convertXYToPanelXY_800E258_result_battle_objectIsOnStoredPanel panel =
        call_convertXYToPanelXY_800E258_battle_objectIsOnStoredPanel(object->XCoord, object->YCoord);

    check.stored_panel_x = object->ExtraWord64;
    check.stored_panel_y = object->ExtraWord68;
    check.on_panel = panel.column == check.stored_panel_x && panel.row == check.stored_panel_y;
    return check;
}

Next battle_objectIsOnStoredPanel(void) {
    StoredPanelCheck_battle_objectIsOnStoredPanel check = check_object_on_stored_panel(G(BattleObject, R5));
    R0 = check.on_panel;
    RETURN_TO_CALLER();
}
