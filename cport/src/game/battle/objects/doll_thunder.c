/*
 * battle/objects/doll_thunder.c
 * The DolThdr lightning.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── dollThunderObject_80D5740 ── */
void doll_thunder_object_init(BattleObject *obj);
u32 doll_thunder_update_dollThunderObject_update_80D5806(BattleObject *obj);
u32 release_battle_object_object_genericDestroy(BattleObject *object);
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);

/* Per-frame routine of the Doll Thunder object: run the handler for its current
 * state (init, update or destroy), then advance its sprite. */
static void doll_thunder_object_main(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        doll_thunder_object_init(object);
        break;
    case CUR_STATE_UPDATE:
        doll_thunder_update_dollThunderObject_update_80D5806(object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_object_genericDestroy(object);
        break;
    default:
        /* no other state exists: past the end of the handler table */
        break;
    }
    update_object_sprite_object_updateSprite(object);
}

/* dollThunderObject_80D5740(r5 = battle object) */
Next dollThunderObject_80D5740(void) {
    u32 object = R5;

    doll_thunder_object_main(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── dollThunderObject_init_80D5764 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline void call_sprite_load_dollThunderObject_init_80D5764(u32 flags2, u32 category, u32 index,
                                                                   ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_dollThunderObject_init_80D5764(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_dollThunderObject_init_80D5764(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_dollThunderObject_init_80D5764(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_dollThunderObject_init_80D5764(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_dollThunderObject_init_80D5764(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_dollThunderObject_init_80D5764(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_dollThunderObject_init_80D5764(
    BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b);
typedef struct {
    u32 x;
    u32 y;
} call_getBattleArmPositionMaybe_8018810_result_dollThunderObject_init_80D5764;
/* generated wrapper: getBattleArmPositionMaybe_8018810 calls its typed function get_battle_arm_position directly (C values, no guest registers) */
static inline call_getBattleArmPositionMaybe_8018810_result_dollThunderObject_init_80D5764
call_getBattleArmPositionMaybe_8018810_dollThunderObject_init_80D5764(u32 r0, u32 pose, u32 facing_a, u32 facing_b) {
    ArmPosition_getBattleArmPositionMaybe_8018810 result = get_battle_arm_position((s32)r0, pose, facing_a, facing_b);
    return (call_getBattleArmPositionMaybe_8018810_result_dollThunderObject_init_80D5764){result.x, result.y};
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_dollThunderObject_init_80D5764(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

enum {
    DOLL_THUNDER_SPRITE_LOAD_FLAGS = 0x80,
    DOLL_THUNDER_SPRITE_CATEGORY = 0x10,
    DOLL_THUNDER_SPRITE_INDEX = 0x12,
    DOLL_THUNDER_ARM_POSE = 0x1D,      /* arm attachment point of the owner */
    DOLL_THUNDER_X_SHIFT_PIXELS = 0x28 /* distance from the arm, along the facing direction */
};

/* Set up the Doll Thunder attack object: load its sprite, place it at the arm of the
 * object that spawned it, then move on to the update state. */
void doll_thunder_object_init(BattleObject *obj) {
    call_sprite_load_dollThunderObject_init_80D5764(DOLL_THUNDER_SPRITE_LOAD_FLAGS, DOLL_THUNDER_SPRITE_CATEGORY,
                                                    DOLL_THUNDER_SPRITE_INDEX, (ObjectHeader *)obj);
    call_sprite_noShadow_dollThunderObject_init_80D5764((ObjectHeader *)obj);

    obj->Flags |= OBJECT_FLAG_VISIBLE;
    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    call_sprite_setAnimation_dollThunderObject_init_80D5764(0, (ObjectHeader *)obj);
    call_sprite_loadAnimationData_dollThunderObject_init_80D5764((ObjectHeader *)obj);
    u32 flip = call_object_getFlip_dollThunderObject_init_80D5764(obj);
    call_sprite_setFlip_dollThunderObject_init_80D5764(flip, (uintptr_t)obj);
    call_sprite_setPalette_dollThunderObject_init_80D5764(0, (ObjectHeader *)obj);

    obj->Timer = obj->Param2;
    call_object_setCoordinatesFromPanels_dollThunderObject_init_80D5764(obj);

    /* Offset from the panel position to the owner's arm (whole pixels, stored as 16.16). */
    BattleObject *owner = obj->RelatedObject1Ptr;
    u32 name_id = owner->NameID;
    u32 alliance = obj->Alliance;
    u32 direction_flip = obj->DirectionFlip;
    call_getBattleArmPositionMaybe_8018810_result_dollThunderObject_init_80D5764 arm =
        call_getBattleArmPositionMaybe_8018810_dollThunderObject_init_80D5764(name_id, DOLL_THUNDER_ARM_POSE, alliance,
                                                                              direction_flip);
    obj->XCoord += arm.x << 16;
    obj->ZCoord += arm.y << 16;

    if (obj->Param1 != 0) {
        /* Register this object in the slot given by ExtraVars, take one pixel off its Y
         * and Z, and shift it forward. */
        *obj->ExtraWords60 = (uintptr_t)obj;
        obj->Y16--;
        obj->Z16--;

        u32 front = call_object_getFrontDirection_dollThunderObject_init_80D5764(obj);
        obj->XCoord += (DOLL_THUNDER_X_SHIFT_PIXELS * front) << 16;
    } else {
        /* Otherwise shift it backward. */
        u32 front = call_object_getFrontDirection_dollThunderObject_init_80D5764(obj);
        obj->XCoord -= (DOLL_THUNDER_X_SHIFT_PIXELS * front) << 16;
    }

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* dollThunderObject_init_80D5764(r5 = object) */
Next dollThunderObject_init_80D5764(void) {
    doll_thunder_object_init(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── dollThunderObject_update_80D5806 ── */
void sweep_columns_ahead(BattleObject *obj);

enum { THUNDER_LINKED_OBJECT_COUNT = 5 };

/* Set the timer of every existing linked object to 1, so that each one runs out next. */
static void expire_linked_objects(BattleObject *obj) {
    /* The linked objects are consecutive pointers in ExtraVars, starting at this one. */
    BattleObject **slot = &obj->ExtraObject64;

    for (u32 i = 0; i < THUNDER_LINKED_OBJECT_COUNT; i++, slot++) {
        BattleObject *linked = *slot;
        if (linked != NULL) {
            linked->Timer = 1;
        }
    }
}

/* Per-frame update of the DollThunder attack object.
 * It is destroyed when its timer runs out. If Param1 is set, it is also destroyed
 * early once the shared word in ExtraVars becomes zero, taking its linked objects with it.
 * Returns the object. */
u32 doll_thunder_update_dollThunderObject_update_80D5806(BattleObject *obj) {
    sweep_columns_ahead(obj);

    s32 time_left = obj->Timer - 1;
    obj->Timer = time_left;

    if (time_left > 0) {
        if (obj->Param1 == 0) {
            return (uintptr_t)obj;
        }
        /* The first word of ExtraVars points to the shared "keep going" word. */
        if (*(u32 *)obj->ExtraBytes60 != 0) {
            return (uintptr_t)obj;
        }
        expire_linked_objects(obj);
    }

    /* Clear the shared word before destroying the object. */
    if (obj->Param1 != 0) {
        *(u32 *)obj->ExtraBytes60 = 0;
    }

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return (uintptr_t)obj;
}

/* dollThunderObject_update_80D5806(r5 = battle object) -> r5 */
Next dollThunderObject_update_80D5806(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    R5 = doll_thunder_update_dollThunderObject_update_80D5806(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── dollThunderObject_markPanelRow_80D584E ── */
FrontDirection front_direction_of(BattleObject *obj);
void spawn_timed_object_on_row(u32 panelX, BattleObject *caller, u32 r7);

enum {
    FIELD_LAST_COLUMN = 6,
};

/* Once the timer reaches Param2, spawn a timed object on every column of the row from the
 * object's own panel to the edge of the field in the direction it faces. */
void sweep_columns_ahead(BattleObject *obj) {
    if (obj->Timer != obj->Param2) {
        return;
    }

    s32 direction = front_direction_of(obj).facing_multiplier;
    s32 column = obj->PanelX;
    u32 *column_word = &obj->ExtraWord64; /* one word per visited column in the object */

    do {
        spawn_timed_object_on_row(column, obj, (uintptr_t)column_word);
        column_word++;
        column += direction;
    } while (column != 0 && column <= FIELD_LAST_COLUMN);
}

/* dollThunderObject_markPanelRow_80D584E(r5 = battle object) -> r5 unchanged */
Next dollThunderObject_markPanelRow_80D584E(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7; /* the spawn can leave these different */
    sweep_columns_ahead(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnOnRowWithTimer_80D5874 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    BattleObject *object;
    BattleObject *caller;
    u32 relatedObject;
} call_sub_80D69E2_result;
BattleObject *spawn_object_8b(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams, BattleObject *parent,
                              u32 damage, BattleObject *relatedObject);
/* generated wrapper: battle_spawnType3Object8BAtPanel_80D69E2 calls its typed function spawn_object_8b directly (C values, no guest registers) */
static inline call_sub_80D69E2_result call_sub_80D69E2(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, BattleObject *r5, u32 r6,
                                                       u32 r7) {
    BattleObject *result = spawn_object_8b(r0, r1, r2, r3, r4, (BattleObject *)(r5), r6, G(BattleObject, r7));
    return (call_sub_80D69E2_result){result, (BattleObject *)(r5), r7};
}

enum {
    SPAWN_HEIGHT_battleObject_spawnOnRowWithTimer_80D5874 = 16 << 16 /* 16.0 in 16.16 fixed point */
};

/* Spawn an object (via battle_spawnType3Object8BAtPanel_80D69E2) at column panelX on the caller's row, with the
 * caller's element and damage. The caller's Param2 becomes the new object's timer. */
void spawn_timed_object_on_row(u32 panelX, BattleObject *caller, u32 relatedObject) {
    u32 panelY = caller->PanelY;
    u32 element = caller->Element;
    u32 damage = caller->DamageAndStaminaDamageCounterDisabler;

    call_sub_80D69E2_result spawn =
        call_sub_80D69E2(panelX, panelY, element, SPAWN_HEIGHT_battleObject_spawnOnRowWithTimer_80D5874, 0, caller,
                         damage, relatedObject);

    /* there is no object if none could be spawned */
    if (spawn.object != NULL) {
        spawn.object->Timer = spawn.caller->Param2;
    }
}

/* battleObject_spawnOnRowWithTimer_80D5874(r0 = panel X, r5 = calling object, r7) */
Next battleObject_spawnOnRowWithTimer_80D5874(void) {
    u32 panelX = R0, savedR4 = R4, savedR6 = R6;
    spawn_timed_object_on_row(panelX, G(BattleObject, R5), R7);
    R0 = panelX;
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── spawnDollThunderObject_80D5890 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

/* Type-3 object index of the Doll Thunder attack object. */
#define DOLL_THUNDER_OBJECT_INDEX 0x82

/* Spawn the Doll Thunder object on a panel, owned by `parent`.
 * The object takes the parent's alliance and facing, plus the given damage word
 * and extra vars word.
 * The spawner is handed panel Y, element, `spawn_z` and `spawn_params` as its
 * x, y, z and params arguments.
 * Returns the parent's alliance/flip halfword if the object was spawned, else
 * the element unchanged.
 * The spawner's result type still holds the new object as a number, so the
 * conversion to a BattleObject pointer stays until that field is typed. */
u32 spawn_doll_thunder(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params, BattleObject *parent,
                       u32 damage, u32 extra_vars) {
    SpawnedBattleObject spawned = spawn_type3(DOLL_THUNDER_OBJECT_INDEX, panel_y, element, spawn_z, spawn_params);

    if (spawned.object == NULL) { /* no free object slot */
        return element;
    }

    BattleObject *object = spawned.object;

    object->PanelX = panel_x;
    object->PanelY = panel_y;
    object->Element = element;

    u32 alliance_and_flip = parent->AllianceAndDirectionFlip;
    object->AllianceAndDirectionFlip = alliance_and_flip;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->RelatedObject1Ptr = parent;
    object->ExtraWord60 = extra_vars;
    return alliance_and_flip;
}

/* spawnDollThunderObject_80D5890(r0 = panel X, r1 = panel Y, r2 = element,
 * r3, r4 = passed to the spawner, r5 = parent object, r6 = damage, r7 = extra vars)
 * -> r1 = panel X, r2 = panel Y, r3; r5 stays the parent. */
Next spawnDollThunderObject_80D5890(void) {
    u32 panel_x = R0, panel_y = R1, parent = R5;
    R3 = spawn_doll_thunder(panel_x, panel_y, R2, R3, R4, G(BattleObject, parent), R6, R7);
    R1 = panel_x;
    R2 = panel_y;
    R5 = parent; /* the spawner leaves the new object in r5 */
    RETURN_TO_CALLER();
}
