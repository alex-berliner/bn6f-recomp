/*
 * battle/objects/moon_blade.c
 * The MoonBld cut.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x85_80D5C48 ── */
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
void init_idle_hidden_object(BattleObject *obj_addr, BattleObject *obj);
void update_follow_effect(BattleObject *object_addr, BattleObject *object);
u32 release_battle_object_object_genericDestroy(BattleObject *object);

/* Per-frame update of a battle object: run the handler for its current state,
 * then advance its sprite. */
static void update_object_by_state_t3_0x85_80D5C48(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_idle_hidden_object(object, object);
        break;
    case CUR_STATE_UPDATE:
        update_follow_effect(object, object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_object_genericDestroy(object);
        break;
    default:
        break; /* no other state has a handler */
    }
    update_object_sprite_object_updateSprite(object);
}

/* t3_0x85_80D5C48(r5 = battle object) */
Next t3_0x85_80D5C48(void) {
    update_object_by_state_t3_0x85_80D5C48(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_initIdleHidden ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline void call_sprite_load_object_initIdleHidden(u32 r0, u32 r1, u32 r2, BattleObject *r5) {
    load_object_sprite_sprite_load(r0, r1, r2, (ObjectHeader *)(G(ObjectHeader, ((u32)(uintptr_t)r5))));
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_object_initIdleHidden(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_object_initIdleHidden(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_object_initIdleHidden(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_object_initIdleHidden(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

/* Object header flag bit that makes the object's sprite get drawn */

/* Sprite loaded for an idle hidden object (the ID has no name yet) */
#define IDLE_HIDDEN_SPRITE_ID 0x80
/* sprite_load's first and second arguments for this object (no names yet) */
#define IDLE_HIDDEN_LOAD_ARG_FIRST  0x10
#define IDLE_HIDDEN_LOAD_ARG_SECOND 0x3C

/* First-frame setup of an idle object: load its sprite (no shadow, first animation, facing the
 * object's current direction), set its visible flag and move it to the update state. obj_addr is the
 * guest address the callees take; obj is the same object. */
void init_idle_hidden_object(BattleObject *obj_addr, BattleObject *obj) {
    call_sprite_load_object_initIdleHidden(IDLE_HIDDEN_SPRITE_ID, IDLE_HIDDEN_LOAD_ARG_FIRST,
                                           IDLE_HIDDEN_LOAD_ARG_SECOND, obj_addr);
    call_sprite_loadAnimationData_object_initIdleHidden((ObjectHeader *)obj_addr);
    call_sprite_noShadow_object_initIdleHidden(((ObjectHeader *)obj_addr));

    obj->CurAnimAndCurAnimCopy = 0;

    u32 facing = call_object_getFlip_object_initIdleHidden(obj_addr);
    call_sprite_setFlip_object_initIdleHidden(facing, (uintptr_t)obj_addr);

    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* also resets the action, phase and phase-initialized bytes */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

Next object_initIdleHidden(void) {
    init_idle_hidden_object(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_tickHighlightThenDestroy_80D5C9A ── */
void copy_position_from_related_object(BattleObject *object);
void attack_panel_at_offset(u32 offsetIndex, BattleObject *object);

enum {
    EFFECT_ACTIVE_FRAMES = 8, /* the panel attack runs while the timer is below this */
    EFFECT_LAST_FRAME = 9     /* the object is destroyed once the timer passes this */
};

/* Update a short-lived object that stays on its related object's position:
 * attack a panel for the first frames, then destroy it shortly after. */
void update_follow_effect(BattleObject *object_addr, BattleObject *object) {
    u32 timer;

    copy_position_from_related_object(object_addr);

    /* first frame: start the timer */
    if (object->PhaseInitialized == 0) {
        object->Timer = 0;
        object->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* the timer also selects which adjacent panel is attacked */
    if (object->Timer < EFFECT_ACTIVE_FRAMES) {
        attack_panel_at_offset(object->Timer, object_addr);
    }

    timer = object->Timer + 1;
    object->Timer = timer;

    if (timer > EFFECT_LAST_FRAME) {
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

/* Per-frame step for a highlight-then-destroy battle object. */
Next battleObject_tickHighlightThenDestroy_80D5C9A(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    update_follow_effect(G(BattleObject, R5), G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_copyPositionFromRelatedObject ── */
ObjectPanelUpdate update_object_panels(BattleObject *obj);

/* Snap this object to its related object's position, then update which battle panel it is on to match. */
void copy_position_from_related_object(BattleObject *object) {
    const BattleObject *related = object->RelatedObject1Ptr;

    object->XCoord = related->XCoord;
    object->YCoord = related->YCoord;
    object->ZCoord = related->ZCoord;
    update_object_panels(object);
}

/* object_copyPositionFromRelatedObject(r5 = battle object) */
Next object_copyPositionFromRelatedObject(void) {
    copy_position_from_related_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_hitPanelAtOffset_80D5CDC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80D5CDC(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline void call_object_highlightPanel_sub_80D5CDC(u32 panel, u32 arg1) {
    highlight_panel(panel, arg1);
}

typedef struct {
    u32 r1, r2, r3, r5;
} call_object_spawnCollisionRegion_result_sub_80D5CDC;
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_sub_80D5CDC call_object_spawnCollisionRegion_sub_80D5CDC(
    u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5, u32 r6, u32 r7) {
    CollisionRegionResult region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result_sub_80D5CDC){region.panel_x, region.panel_y, region.element,
                                                                 (u32)(uintptr_t)region.template_object};
}

/* Collision region settings (r4) and hit settings (r7); a non-zero Param1 selects the alternate hit settings. */
#define SLASH_COLLISION_PARAMS  0x705FF01
#define SLASH_HIT_FLAGS_DEFAULT 0x1180003
#define SLASH_HIT_FLAGS_PARAM1  3

/* Highlight one panel near the attacking object and spawn a hit region on it.
 * offsetIndex picks a signed (dx, dy) pair from byte_80D5D24; dx is mirrored
 * to follow the direction the object is facing. */
void attack_panel_at_offset(u32 offsetIndex, BattleObject *object) {
    u32 frontDirection = call_object_getFrontDirection_sub_80D5CDC(object);
    const Rec_byte_80D5D24 *offset = &byte_80D5D24[offsetIndex];

    u32 panelX = offset->unk_00 * frontDirection + object->PanelX;
    u32 panelY = offset->unk_01 + object->PanelY;

    call_object_highlightPanel_sub_80D5CDC(panelX, panelY);

    u32 element = object->Element;
    u32 hitFlags = SLASH_HIT_FLAGS_DEFAULT;
    if (object->Param1 != 0) {
        hitFlags = SLASH_HIT_FLAGS_PARAM1;
    }
    u32 damage = object->DamageAndStaminaDamageCounterDisabler;

    call_object_spawnCollisionRegion_sub_80D5CDC(panelX, panelY, element, 0, SLASH_COLLISION_PARAMS, object, damage,
                                                 hitFlags);
}

/* battleObject_hitPanelAtOffset_80D5CDC(r0 = panel offset index, r5 = battle object)
 * r1-r3 are left as object_spawnCollisionRegion returns them. */
Next battleObject_hitPanelAtOffset_80D5CDC(void) {
    /* The spawn call takes arguments in r4, r6 and r7, which this function must preserve. */
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    attack_panel_at_offset(R0, G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── ai_chargeShotSpawnObject_80D5D34 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);
u16 basic_battle_object_initialize(BattleObject *object, u32 panelX, u32 panelY, u32 element,
                                   BattleObject *relatedObject, u32 damageCounterDisabler);

enum {
    CHARGE_SHOT_OBJECT_INDEX = 0x85, /* type 3 battle object spawned by this function */
};

/* Values handed back to the caller: the first setup value (replaced by the initializer's
 * result when an object was spawned) and the element. */

/* Spawn the charge shot's type 3 object and, if a slot was free, run the basic battle object
 * setup on it with the caller's object as its related object. The spawner takes the panel Y
 * and element values as its first two coordinates. */
ChargeShotSpawnResult spawn_object_85(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                      BattleObject *owner, u32 damageCounterDisabler) {
    ChargeShotSpawnResult result = {panelX, element};
    SpawnedBattleObject spawned = spawn_type3(CHARGE_SHOT_OBJECT_INDEX, panelY, element, spawnZ, spawnParams);

    if (spawned.object != 0) {
        result.panelXOrInitResult =
            basic_battle_object_initialize(spawned.object, panelX, panelY, element, owner, damageCounterDisabler);
    }
    return result;
}

/* ai_chargeShotSpawnObject_80D5D34: spawns the charge shot effect object and sets up its base fields */
Next ai_chargeShotSpawnObject_80D5D34(void) {
    u32 callerObject = R5;
    ChargeShotSpawnResult result = spawn_object_85(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R1 = result.panelXOrInitResult;
    R3 = result.element;
    R5 = callerObject;
    RETURN_TO_CALLER();
}
