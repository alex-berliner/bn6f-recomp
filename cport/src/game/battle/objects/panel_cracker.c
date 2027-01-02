/*
 * battle/objects/panel_cracker.c
 * UNSURE: A hit on a panel that also cracks it.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x61_80D0610 ── */
void init_panel_cracker(BattleObject *obj);
void update_timer_object(BattleObject *object);
u32 release_battle_object_object_genericDestroy(BattleObject *object);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* Per-frame update of the panel cracker object: run the handler for its current state
 * (init, timer update or destroy), then update its sprite. */
static void update_panel_cracker_object(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_panel_cracker(object);
        break;
    case CUR_STATE_UPDATE: /* panel cracker state update */
        update_timer_object(object);
        break;
    case CUR_STATE_DESTROY: /* panel cracker state destroy */
        release_battle_object_object_genericDestroy(object);
        break;
    default: /* no handler: outside the state table */
        break;
    }

    update_object_sprite_object_updateSprite(object);
}

/* t3_0x61_80D0610(the battle object is passed in R5) */
Next t3_0x61_80D0610(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    update_panel_cracker_object(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_initPanelCrackerObject ── */
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
FrontDirection front_direction_of(BattleObject *obj);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 set_collision_status_effect(u8 status, BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);
CrackPanelResult crack_panel_object_crackPanel(u32 x, u32 y);
void update_timer_object(BattleObject *object);

enum {
    /* Param1 variants */
    VARIANT_STATUS = 1, /* cracks its panel and inflicts a status effect */
    VARIANT_FIRST_HARMLESS_TO_PANEL = 2,
    VARIANT_LAST_HARMLESS_TO_PANEL = 5,

    /* sprites */
    SPRITE_LOAD_FLAGS_battle_initPanelCrackerObject = 0x80,
    PLAIN_SPRITE_CATEGORY = 0xC,
    PLAIN_SPRITE_INDEX = 0x1C,
    CRACKING_SPRITE_CATEGORY = 0x10,
    CRACKING_SPRITE_INDEX = 0x32,

    /* position offsets */
    FORWARD_SHIFT = 0x80000,
    PARAM4_BACK_STEP = 0x70000,
    DEPTH_AND_HEIGHT_OFFSET = 0x20000,

    /* collision setup */
    SELF_COLLISION_TYPE_battle_initPanelCrackerObject = 4,
    TARGET_COLLISION_TYPE_battle_initPanelCrackerObject = 5,
    STATUS_VARIANT_HIT_MODIFIER = 1,
    DEFAULT_HIT_MODIFIER = 3,
    STATUS_VARIANT_HIT_EFFECT = 3,
    DEFAULT_HIT_EFFECT = 1,
    STATUS_VARIANT_STATUS_EFFECT = 0x12
};

/* Param1 selects the panel cracker variant. Variants 0 and 2-5 use one sprite and
 * leave the panel alone; any other variant uses the other sprite and cracks its panel. */
static bool is_non_cracking_variant(u32 variant) {
    return variant == 0 || (variant >= VARIANT_FIRST_HARMLESS_TO_PANEL && variant <= VARIANT_LAST_HARMLESS_TO_PANEL);
}

/* Load the cracker's sprite and place it on its panel. */
static void setup_panel_cracker_sprite(BattleObject *obj) {
    u32 category = PLAIN_SPRITE_CATEGORY;
    u32 index = PLAIN_SPRITE_INDEX;
    if (!is_non_cracking_variant(obj->Param1)) {
        category = CRACKING_SPRITE_CATEGORY;
        index = CRACKING_SPRITE_INDEX;
    }
    load_object_sprite_sprite_load(SPRITE_LOAD_FLAGS_battle_initPanelCrackerObject, category, index,
                                   (ObjectHeader *)obj);
    set_sprite_no_shadow((ObjectHeader *)obj);
    obj->Flags |= OBJECT_FLAG_VISIBLE;
    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, 0);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_palette(0, (ObjectHeader *)obj);
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);
    obj->Timer = obj->Param2;
    set_coordinates_from_panels(obj);

    u32 variant = obj->Param1;
    if (variant == BATTLE_OBJECT_PARAM1_MOVE || variant == BATTLE_OBJECT_PARAM1_SHOT) {
        /* shift half a step forward, then back by 7 units per Param4 */
        u32 direction = front_direction_of(obj).facing_multiplier;
        u32 x = obj->XCoord + FORWARD_SHIFT * direction;
        x -= obj->Param4 * PARAM4_BACK_STEP * direction;
        obj->XCoord = x;
    }

    obj->YCoord += DEPTH_AND_HEIGHT_OFFSET;
    obj->ZCoord += DEPTH_AND_HEIGHT_OFFSET;
}

/* Initialize a panel cracker: sprite, position and collision, crack the panel for the cracking
 * variants, then run its first timer update. The object is freed if its panel is invalid or no
 * collision data is available. */
void init_panel_cracker(BattleObject *obj) {
    if (check_current_panel(obj).resultX == 0) {
        release_battle_object_memory(obj);
        return;
    }

    setup_panel_cracker_sprite(obj);

    CollisionData *collision = create_collision_data(obj).data;
    if (collision == NULL) {
        release_battle_object_memory(obj);
        return;
    }

    u32 hitModifier = obj->Param1 == VARIANT_STATUS ? STATUS_VARIANT_HIT_MODIFIER : DEFAULT_HIT_MODIFIER;
    u32 frozenSelfFlags = TARGET_COLLISION_TYPE_battle_initPanelCrackerObject;
    setup_collision_data_reporting_frozen_flags(collision, obj, obj, SELF_COLLISION_TYPE_battle_initPanelCrackerObject,
                                                TARGET_COLLISION_TYPE_battle_initPanelCrackerObject, hitModifier,
                                                &frozenSelfFlags);

    u32 variant = obj->Param1;
    set_collision_hit_effect(obj, variant == VARIANT_STATUS ? STATUS_VARIANT_HIT_EFFECT : DEFAULT_HIT_EFFECT);
    if (obj->Param1 == VARIANT_STATUS) {
        set_collision_status_effect(STATUS_VARIANT_STATUS_EFFECT, obj);
    }

    present_collision_data(obj);

    if (!is_non_cracking_variant(obj->Param1)) {
        crack_panel_object_crackPanel(obj->PanelX, obj->PanelY);
    }

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    update_timer_object(obj);
}

/* battle_initPanelCrackerObject(r5 = battle object) */
Next battle_initPanelCrackerObject(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    init_panel_cracker(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_updateTimerObject ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
highlight_result highlight_panel(u32 panel, u32 arg1);
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
void wait_for_related_action(BattleObject *obj);

/* Per-frame update of a timed battle object: handle its collision and count the timer down; while it runs, show the
 * object's panel, else destroy the object. */
void update_timer_object(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);
    if (object->CollisionDataPtr->FlagsFromCollision != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
    }
    s32 frames_left = object->Timer - 1;
    object->Timer = frames_left;
    if (frames_left <= 0) {
        clear_collision_region_object_clearCollisionRegion(object);
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }
    present_collision_data(object);
    wait_for_related_action(object);
    highlight_panel(object->PanelX, object->PanelY);
}

/* battle_updateTimerObject(r5 = battle object) */
Next battle_updateTimerObject(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    update_timer_object(G(BattleObject, R5));
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_waitForRelatedAction ── */
/* Wait for the related object (RelatedObject1) to reach the action that Param1
 * selects from byte_80D0794. While this object's CurAction is 0, a related object
 * in any other action reloads the timer with Param3 and stores Param3 as the new
 * CurAction. When the timer equals Param3, switch to animation 1. */
void wait_for_related_action(BattleObject *obj) {
    if (obj->CurAction == 0) {
        u32 wantedAction = byte_80D0794[obj->Param1];
        BattleObject *related = obj->RelatedObject1Ptr;

        if (related->CurAction != wantedAction) {
            u8 delay = obj->Param3;

            obj->Timer = delay;
            obj->CurAction = delay;
        }
    }

    if (obj->Timer == obj->Param3) {
        obj->CurAnim = 1;
    }
}

/* battle_waitForRelatedAction(r5 = battle object) */
Next battle_waitForRelatedAction(void) {
    wait_for_related_action(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── ai_spawnPanelAttackHit_80D07A0 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    PANEL_ATTACK_HIT_OBJECT_INDEX = 0x61 /* type-3 battle object spawned for a panel attack hit */
};

/* Spawn the panel attack hit object on a panel, with the given element and damage, on behalf of
 * `parent`. The new object takes the parent's alliance and facing.
 * Returns the new object, or 0 if none could be spawned. */
ObjectHeader *spawn_child_attack_object_ai_spawnPanelAttackHit_80D07A0(u32 panel_x, u32 panel_y, u32 element,
                                                                       u32 spawn_z, u32 spawn_params,
                                                                       BattleObject *parent, u32 damage) {
    /* The spawner takes the panel row and the element as its first two position arguments. */
    SpawnedBattleObject spawned = spawn_type3(PANEL_ATTACK_HIT_OBJECT_INDEX, panel_y, element, spawn_z, spawn_params);
    /* pointer field object is still u32: spawn_type3 must return a BattleObject * to drop this G() */
    BattleObject *object = spawned.object;

    if (spawned.object != NULL) {
        object->PanelX = panel_x;
        object->PanelY = panel_y;
        object->Element = element;
        object->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->RelatedObject1Ptr = parent;
    }
    return (ObjectHeader *)object;
}

/* ai_spawnPanelAttackHit_80D07A0(r0 = panel X, r1 = panel Y, r2 = element, r3, r4 = spawner arguments,
 *             r5 = parent object, r6 = damage) -> r0 = new object or 0, r3 = element */
Next ai_spawnPanelAttackHit_80D07A0(void) {
    u32 element = R2;
    BattleObject *parent = G(BattleObject, R5);
    R0 = (u32)(uintptr_t)spawn_child_attack_object_ai_spawnPanelAttackHit_80D07A0(R0, R1, element, R3, R4, parent, R6);
    R3 = element;
    R5 = (u32)(uintptr_t)parent;
    RETURN_TO_CALLER();
}
