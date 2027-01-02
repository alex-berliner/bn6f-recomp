/*
 * battle/objects/fire_and_seed_bombs.c
 * The FireBrn flame, the bomb of BombCorn, the Puffy cloud, a timed hit, and the throw of the bomb chips.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x4_80C53C0 ── */
/* the handlers of off_80C53D8 (typed functions, called directly) */
void init_snake_arm_battleObject_initSnakeArm_80C53FA(BattleObject *obj);
void snake_arm_update_battleObject_snakeArmUpdate_80C54E0(BattleObject *battle_object);
void crack_panel_then_destroy(BattleObject *battle_object);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);

/* One frame of battle-object logic: run the per-state handler from
 * the small jump table, then refresh the object's sprite. */
static void battle_object_update(BattleObject *obj) {
    u32 state = obj->CurState;
    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_snake_arm_battleObject_initSnakeArm_80C53FA(obj);
        break;
    case CUR_STATE_UPDATE:
        snake_arm_update_battleObject_snakeArmUpdate_80C54E0(obj);
        break;
    case CUR_STATE_DESTROY:
        crack_panel_then_destroy(obj);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x79a8b500) */
        break;
    }
    /* The palette record, frame data and carry/overflow values only feed results that nothing reads here. */
    update_object_sprite_frame(obj, 0, 0, 0);
}

/* t3_0x4_80C53C0 (r5 = battle object) -> r5 (+ r8–r12 via callees) */
Next t3_0x4_80C53C0(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6;
    u32 saved_r7 = R7;
    battle_object_update(G(BattleObject, object));
    R5 = object;
    R7 = saved_r7;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_destroyWithPanelCrack_80C53E4 ── */
/* Result struct CrackPanelResult comes from the headers. */
CrackPanelResult crack_panel_object_crackPanel(u32 x, u32 y);

/* object_genericDestroy: typed destructor; the argument is the battle object.
 * It leaves the caller's battle object value in place. */
void destroy_battle_object_object_genericDestroy(BattleObject *battleObject);

/* Cracks the panel under the object when Param3 is set, then destroys the object. */
void crack_panel_then_destroy(BattleObject *battle_object) {
    if (battle_object->Param3 != 0) {
        crack_panel_object_crackPanel(battle_object->PanelX, battle_object->PanelY);
    }
    destroy_battle_object_object_genericDestroy(battle_object);
}

/* object_destroyWithPanelCrack_80C53E4(r5 = battle object) -> r5 */
Next object_destroyWithPanelCrack_80C53E4(void) {
    u32 object = R5;
    crack_panel_then_destroy(G(BattleObject, R5));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_initSnakeArm_80C53FA ── */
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
ArmPosition_getBattleArmPositionMaybe_8018810 get_battle_arm_position(s32 id, u32 pose, u32 facing_a, u32 facing_b);
CollisionAlloc create_collision_data(BattleObject *object);
CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 present_collision_data(BattleObject *battle_object);
UnscalableResult release_battle_object_memory(BattleObject *obj);

enum {
    PARAM2_EXTRA_WORD_FLAG = 0x80, /* Param2 bit: preset the extra word */
    SPRITE_LOAD_FLAGS_battleObject_initSnakeArm_80C53FA = 0x80,
    SNAKE_ARM_SPRITE_CATEGORY = 0xC,
    SNAKE_ARM_SPRITE_INDEX = 0xE,
    PARAM4_SHIFT_X = 1,     /* Param4 variant placed by a fixed X shift */
    ARM_SETBACK_X = 0x28,   /* pulled back from the facing direction */
    ARM_ATTACH_SLOT = 0x12, /* attachment slot on the related object */
    SNAKE_ARM_SELF_COLLISION_TYPE = 0xA,
    SNAKE_ARM_TARGET_COLLISION_TYPE = 5,
    SNAKE_ARM_HIT_MODIFIER = 3,
    SNAKE_ARM_COLLISION_REGION = 1,
    SNAKE_ARM_HIT_EFFECT = 1,
};

/* battleObject_initSnakeArm_80C53FA: 080C53FA-080C54E0
 * Sets up a snake arm battle object. If the object has no valid panel,
 * or its collision data cannot be created, the object is freed instead. */
void init_snake_arm_battleObject_initSnakeArm_80C53FA(BattleObject *obj) {
    if (check_current_panel(obj).resultX == 0) {
        release_battle_object_memory(obj);
        return;
    }

    /* A flag bit in Param2 presets the extra word and is then cleared. */
    u8 param2 = obj->Param2;
    if (param2 & PARAM2_EXTRA_WORD_FLAG) {
        obj->Param2 = param2 & ~PARAM2_EXTRA_WORD_FLAG;
        obj->ExtraWord64 = PARAM2_EXTRA_WORD_FLAG;
    }

    /* Load sprite graphics and set up the animation. */
    load_object_sprite_sprite_load(SPRITE_LOAD_FLAGS_battleObject_initSnakeArm_80C53FA, SNAKE_ARM_SPRITE_CATEGORY,
                                   SNAKE_ARM_SPRITE_INDEX, (ObjectHeader *)obj);
    set_sprite_no_shadow((ObjectHeader *)obj);

    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* Pick the animation from the table by Param4. */
    u8 anim = byte_80C54DC[obj->Param4];
    obj->CurAnim = anim;
    obj->CurAnimCopy = anim;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, anim);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    set_sprite_palette(0, (ObjectHeader *)obj);

    u32 flip = read_object_flip(obj).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)obj);
    set_coordinates_from_panels(obj);

    /* Position the arm: one variant moves X by a table offset; otherwise
     * X16 moves back and the arm position comes from the related object. */
    u32 direction = front_direction_of(obj).facing_multiplier;
    u8 param4 = obj->Param4;
    if (param4 == PARAM4_SHIFT_X) {
        u32 scale = byte_80C54D0[param4];
        obj->XCoord += direction * scale;
    } else {
        obj->X16 -= ARM_SETBACK_X * direction;

        BattleObject *related = obj->RelatedObject1Ptr;
        u16 name_id = related->NameID;
        u8 alliance = obj->Alliance;
        u8 dir_flip = obj->DirectionFlip;
        ArmPosition_getBattleArmPositionMaybe_8018810 arm =
            get_battle_arm_position(name_id, ARM_ATTACH_SLOT, alliance, dir_flip);
        u32 arm_x = arm.x;
        u32 arm_z = arm.y;

        obj->XCoord += arm_x << 16;
        obj->ZCoord += arm_z << 16;
    }

    /* Apply the Param2 offset to Y and Z. */
    u32 param2_offset = obj->Param2 << 16;
    obj->YCoord += param2_offset;
    obj->ZCoord += param2_offset;

    /* Create the collision box. Without one, free the object. */
    CollisionData *collision = create_collision_data(obj).data;
    if (collision == NULL) {
        release_battle_object_memory(obj);
        return;
    }
    setup_collision_data(collision, obj, obj, SNAKE_ARM_SELF_COLLISION_TYPE, SNAKE_ARM_TARGET_COLLISION_TYPE,
                         SNAKE_ARM_HIT_MODIFIER);
    collision->Region = SNAKE_ARM_COLLISION_REGION;
    set_collision_hit_effect(obj, SNAKE_ARM_HIT_EFFECT);
    present_collision_data(obj);

    obj->Timer = BATTLE_OBJECT_TIMER_DESPAWN_COUNTDOWN;
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* Entry point: r5 = battle object. */
Next battleObject_initSnakeArm_80C53FA(void) {
    u32 saved_r4 = R4;
    init_snake_arm_battleObject_initSnakeArm_80C53FA(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_snakeArmUpdate_80C54E0 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);
PanelHighlight highlight_panel_with_lookup(u32 column, u32 row, u32 lookupRoutine, u32 checkedIndex);
snake_arm_result snake_arm_update_battleObject_snakeArmUpdate_80C552A(u32 incomingValue, BattleObject *obj);

/* Byte offsets into the action handler table, as selected by CurAction. */
enum { SNAKE_ARM_ACTION_UPDATE = 0 };

/* Snake arm per-frame update. Refreshes the arm's collision; if the battle is over,
 * destroys the arm, otherwise runs the handler for its current action, then presents its collision
 * and highlights its panel. */
void snake_arm_update_battleObject_snakeArmUpdate_80C54E0(BattleObject *battle_object) {
    remove_collision_data_object_removeCollisionData(battle_object);
    spawn_collision_effect(battle_object);

    if (check_battle_over().result != 0) {
        /* Drop the arm's collision and switch the object to its destroy state. */
        clear_collision_region_object_clearCollisionRegion(battle_object);
        battle_object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    /* Clear the old collision region only if the collision data reports one. */
    CollisionData *collision_data = battle_object->CollisionDataPtr;
    if (collision_data->FlagsFromCollision != 0) {
        clear_collision_region_object_clearCollisionRegion(battle_object);
    }

    /* Run the handler for the current action. */
    switch (battle_object->CurAction) {
    case SNAKE_ARM_ACTION_UPDATE:
        /* The handler also takes its own table entry as its first argument. */
        snake_arm_update_battleObject_snakeArmUpdate_80C552A(off_80C551C[0], battle_object);
        break;
    default:
        break; /* the table has no other entries */
    }
    present_collision_data(battle_object);

    highlight_panel_with_lookup(battle_object->PanelX, battle_object->PanelY, 0, 0);
}

/* Thin adapter: the arm object comes in; it and the preserved register are held across the call. */
Next battleObject_snakeArmUpdate_80C54E0(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6;
    u32 saved_r7 = R7;
    snake_arm_update_battleObject_snakeArmUpdate_80C54E0(G(BattleObject, R5));
    R5 = object;
    R7 = saved_r7;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_snakeArmUpdate_80C552A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battleObject_snakeArmUpdate_80C552A(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

spawn_linked_result spawn_linked_object_battleObject_spawnSibling_80C5590(u32 caller_r0, u32 caller_r1,
                                                                          BattleObject *owner);
typedef struct {
    u32 panelX;
    u32 panelY;
    BattleObject *owner;
} call_sub_80C5590_result;
/* generated wrapper: battleObject_spawnSibling_80C5590 calls its typed function spawn_linked_object_battleObject_spawnSibling_80C5590 directly (C values, no guest registers) */
static inline call_sub_80C5590_result call_sub_80C5590(u32 caller_r0, u32 caller_r1, BattleObject *owner) {
    spawn_linked_result result = spawn_linked_object_battleObject_spawnSibling_80C5590(caller_r0, caller_r1, owner);
    return (call_sub_80C5590_result){result.r0, result.r1, result.r5};
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_battleObject_snakeArmUpdate_80C552A(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

enum {
    /* from the shot one row above the arm to the shot one row below it */
    ROWS_FROM_UPPER_TO_LOWER_SHOT = 2
};

/* Snake arm: counts down its firing timer and remaining life. When the timer runs
 * out with shots left, it fires along the front direction; the extra arm also
 * fires one panel above and one below. When life runs out, or the word it watches
 * is zero, it clears its collision and marks itself destroyed. The carried value
 * passes through unchanged when nothing fires and nothing is destroyed. */

snake_arm_result snake_arm_update_battleObject_snakeArmUpdate_80C552A(u32 incomingValue, BattleObject *obj) {
    u32 carriedValue = incomingValue;
    bool destroyNow = false;

    if (*obj->ExtraWords60 == 0) {
        destroyNow = true;
    } else {
        if (--obj->Timer == 0) {
            if (obj->Param2 != 0) {
                u32 front, panelX, panelY;
                call_sub_80C5590_result shot;

                obj->Param2--;

                /* Centre shot at the panel in front of the arm. */
                front = call_object_getFrontDirection_battleObject_snakeArmUpdate_80C552A(obj);
                panelX = obj->PanelX;
                panelY = obj->PanelY;
                shot = call_sub_80C5590(front + panelX, panelY, obj);

                /* Extra arm: one shot above and one below. */
                if (obj->ExtraWord64 != 0) {
                    shot = call_sub_80C5590(shot.panelX, shot.panelY - 1, shot.owner);
                    shot = call_sub_80C5590(shot.panelX, shot.panelY + ROWS_FROM_UPPER_TO_LOWER_SHOT, shot.owner);
                }
                carriedValue = shot.panelY;
            }
        }

        /* Count down the remaining life; zero means the arm is finished. */
        if (--obj->Param1 == 0) {
            destroyNow = true;
        }
    }

    if (destroyNow) {
        carriedValue = call_object_clearCollisionRegion_battleObject_snakeArmUpdate_80C552A(obj);
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }

    return (snake_arm_result){carriedValue, (uintptr_t)obj};
}

/* battleObject_snakeArmUpdate_80C552A: r5 = object, r1 in; returns r1 and r5.
 * register form: the calls above clobber r4, r6 and r7, and the original restores
 * them from its stack frame on return (push/pop), so the adapter saves and
 * reinstates them. */
Next battleObject_snakeArmUpdate_80C552A(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    snake_arm_result res = snake_arm_update_battleObject_snakeArmUpdate_80C552A(R1, G(BattleObject, R5));
    R1 = res.next_collision_accumulator;
    R5 = res.object;
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_spawnType4WithExtraVars ── */
u16 basic_battle_object_initialize(BattleObject *object, u32 panelX, u32 panelY, u32 element,
                                   BattleObject *relatedObject, u32 damageCounterDisabler);
/* generated wrapper: BasicBattleObjectInitialize calls its typed function basic_battle_object_initialize directly (C values, no guest registers) */
static inline u32 call_BasicBattleObjectInitialize_battle_spawnType4WithExtraVars(BattleObject *object, u32 panelX,
                                                                                  u32 panelY, u32 element,
                                                                                  BattleObject *relatedObject,
                                                                                  u32 damageCounterDisabler) {
    return basic_battle_object_initialize(object, panelX, panelY, element, relatedObject, damageCounterDisabler);
}

SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SPAWNED_OBJECT_INDEX_battle_spawnType4WithExtraVars = 4 /* which object this function asks the spawner for */
};

/* Values the caller sees after the spawn: the new object, the three
 * initialization arguments (the first one replaced by the initializer's result
 * when an object was initialized) and the caller's own object. */

/* Spawn a battle object, store the extra-vars pointer in it and run the
 * basic battle object initialization with the caller's three arguments.
 * If no object could be allocated, nothing is initialized and no object is returned. */
SpawnType4Result spawn_type4_with_extra_vars(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                             BattleObject *relatedObject, u32 damageCounterDisabler, u32 extraVars) {
    SpawnedBattleObject spawned =
        spawn_type3(SPAWNED_OBJECT_INDEX_battle_spawnType4WithExtraVars, panelY, element, spawnZ, spawnParams);
    BattleObject *object = spawned.object;
    u32 panelXOrInitResult = panelX;

    if (object != NULL) {
        object->ExtraWord60 = extraVars;
        panelXOrInitResult = call_BasicBattleObjectInitialize_battle_spawnType4WithExtraVars(
            object, panelX, panelY, element, relatedObject, damageCounterDisabler);
    }

    return (SpawnType4Result){object, panelXOrInitResult, panelY, element, relatedObject};
}

/* battle_spawnType4WithExtraVars(r0-r2 = init args, r3/r4 = spawn args, r5, r6, r7)
 *   -> r0 = object, r1, r2, r3, r5 */
Next battle_spawnType4WithExtraVars(void) {
    SpawnType4Result res = spawn_type4_with_extra_vars(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, R7);
    R0 = (u32)(uintptr_t)res.object;
    R1 = res.spawn_x_or_init_word;
    R2 = res.spawn_y;
    R3 = res.element;
    R5 = (u32)(uintptr_t)res.savedR5;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnSibling_80C5590 ── */
SpawnType4Result spawn_type4_with_extra_vars(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                             BattleObject *relatedObject, u32 damageCounterDisabler, u32 extraVars);

/* Spawn a sibling battle object that inherits the owner's params, damage counter
 * disabler, extra vars and element, then give it the same related object as the owner.
 * The panel coordinates are handed back to the caller unchanged. */
spawn_linked_result spawn_linked_object_battleObject_spawnSibling_80C5590(u32 panelX, u32 panelY, BattleObject *owner) {
    u32 params = owner->Params;
    u32 disabler = owner->DamageAndStaminaDamageCounterDisabler;
    u32 extraVars = owner->ExtraWord60;
    u32 element = owner->Element;

    SpawnType4Result spawned =
        spawn_type4_with_extra_vars(panelX, panelY, element, 0, params, owner, disabler, extraVars);

    /* savedR5 is the owner as the spawn routine hands it back. */
    spawned.object->RelatedObject1Ptr = spawned.savedR5->RelatedObject1Ptr;

    spawn_linked_result result = {panelX, panelY, spawned.savedR5};
    return result;
}

/* battleObject_spawnSibling_80C5590: r0, r1 and r5 end as they were on entry. */
Next battleObject_spawnSibling_80C5590(void) {
    u32 ownerAddress = R5;
    spawn_linked_result res = spawn_linked_object_battleObject_spawnSibling_80C5590(R0, R1, G(BattleObject, R5));
    R0 = res.r0;
    R1 = res.r1;
    R5 = ownerAddress;
    RETURN_TO_CALLER();
}

/* ── t3_0x5_80C55B0 ── */
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
void init_beast_out(BattleObject *obj);
void beast_out_update(BattleObject *bomb);
void destroy_with_related_object1(BattleObject *object);

/* Per-frame update of the tossed bomb of Beast Out: run the handler of its current state (a byte offset into the
 * handler table), then advance its sprite. */
static void beast_out_step(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_beast_out(object);
        break;
    case CUR_STATE_UPDATE:
        beast_out_update(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_with_related_object1(object);
        break;
    default: /* past the handler table */
        break;
    }
    update_object_sprite_object_updateSprite(object);
}

/* t3_0x5_80C55B0(r5 = battle object) */
Next t3_0x5_80C55B0(void) {
    beast_out_step(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_t3_0x5_storeRelatedPtrAndDestroy_80C55D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 release_battle_object_object_genericDestroy(BattleObject *object);
/* generated wrapper: object_genericDestroy calls its typed function release_battle_object_object_genericDestroy directly (C values, no guest registers) */
static inline void call_object_genericDestroy(BattleObject *object) {
    release_battle_object_object_genericDestroy(object);
}

/* First word of the related object, layout as this function uses it: it points one byte past the start of a slot. */
typedef struct {
    u8 *SlotPlusOne;
} RelatedSlotLink;

/* The slot named by that link, layout as this function uses it: it holds an object pointer. */
typedef struct {
    BattleObject *Object;
} RelatedObjectSlot;

/* Writes the first related object's address into the slot that object links to, then runs the generic
 * destroy on the owner object. */
void destroy_with_related_object1(BattleObject *object) {
    BattleObject *related = object->RelatedObject1Ptr;
    RelatedSlotLink *link = (RelatedSlotLink *)related;
    RelatedObjectSlot *slot = (RelatedObjectSlot *)(link->SlotPlusOne - 1);
    slot->Object = related;
    call_object_genericDestroy(object);
}

/* battleObject_t3_0x5_storeRelatedPtrAndDestroy_80C55D4(r5 = owner object) */
Next battleObject_t3_0x5_storeRelatedPtrAndDestroy_80C55D4(void) {
    destroy_with_related_object1(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_initBeastOut_80C55E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline BattleObject *call_sprite_load_battleObject_initBeastOut_80C55E4(u32 flags2, u32 category, u32 index,
                                                                               ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
    return ((BattleObject *)object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battleObject_initBeastOut_80C55E4(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_initBeastOut_80C55E4(u32 animationIndex,
                                                                              ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battleObject_initBeastOut_80C55E4(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battleObject_initBeastOut_80C55E4(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_battleObject_initBeastOut_80C55E4(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

ObjectPanelUpdate update_object_panels(BattleObject *obj);

CollisionAlloc create_collision_data(BattleObject *object);
/* generated wrapper: object_createCollisionData calls its typed function create_collision_data directly (C values, no guest registers) */
static inline CollisionData *call_object_createCollisionData_battleObject_initBeastOut_80C55E4(BattleObject *object) {
    return create_collision_data(object).data;
}

UnscalableResult release_battle_object_memory(BattleObject *obj);

CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
/* generated wrapper: object_setupCollisionData calls its typed function setup_collision_data directly (C values, no guest registers) */
static inline void call_object_setupCollisionData_battleObject_initBeastOut_80C55E4(CollisionData *r0, u32 table_self,
                                                                                    u32 table_target, u32 hit_modifier,
                                                                                    BattleObject *r5) {
    setup_collision_data(r0, r5, r5, table_self, table_target, hit_modifier);
}

u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
/* generated wrapper: object_setCollisionHitEffect calls its typed function set_collision_hit_effect directly (C values, no guest registers) */
static inline void call_object_setCollisionHitEffect_battleObject_initBeastOut_80C55E4(u32 hit_effect,
                                                                                       BattleObject *battle_object) {
    set_collision_hit_effect(battle_object, (u8)hit_effect);
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_battleObject_initBeastOut_80C55E4(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

u32 present_collision_data(BattleObject *battle_object);

void beast_out_update(BattleObject *bomb);

enum {
    BEAST_OUT_SPRITE_LOAD_FLAGS = 0x80,
    BEAST_OUT_SPRITE_CATEGORY = 0x10,
    BEAST_OUT_SPRITE_INDEX = 0x1C,
    BEAST_OUT_SELF_COLLISION_TYPE = 4,
    BEAST_OUT_TARGET_COLLISION_TYPE = 5,
    BEAST_OUT_HIT_MODIFIER = 3,
    BEAST_OUT_HIT_EFFECT = 0xFF
};

/* Layout as this function uses it: the word at the start of the related object is followed
 * as an address, and the related object's own address is stored one byte past it. */
typedef struct BeastOutLink BeastOutLink;
typedef struct __attribute__((packed)) {
    u8 unk_00;
    BeastOutLink *Link;
} BeastOutLinkTarget;
struct BeastOutLink {
    BeastOutLinkTarget *Target;
};

/* Sets up a newly spawned beast-out object and runs its first update.
 * Without free collision data it frees itself. */
void init_beast_out(BattleObject *obj) {
    u32 flip;
    CollisionData *collision;
    BeastOutLink *link;

    /* Load the beast-out sprite and give it a shadow-less display. */
    obj = call_sprite_load_battleObject_initBeastOut_80C55E4(BEAST_OUT_SPRITE_LOAD_FLAGS, BEAST_OUT_SPRITE_CATEGORY,
                                                             BEAST_OUT_SPRITE_INDEX, ((ObjectHeader *)obj));
    call_sprite_noShadow_battleObject_initBeastOut_80C55E4(((ObjectHeader *)obj));

    /* Make the object visible and start it on animation 0. */
    obj->Flags |= OBJECT_FLAG_VISIBLE;
    obj->CurAnim = 0;
    obj->CurAnimCopy = 0;
    call_sprite_setAnimation_battleObject_initBeastOut_80C55E4(0, ((ObjectHeader *)obj));
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);
    call_sprite_setPalette_battleObject_initBeastOut_80C55E4(0, ((ObjectHeader *)obj));

    /* Match the sprite's flip to the object's facing and place it on the panels. */
    flip = call_object_getFlip_battleObject_initBeastOut_80C55E4(obj);
    call_sprite_setFlip_battleObject_initBeastOut_80C55E4(flip, (uintptr_t)obj);
    update_object_panels(obj);

    collision = call_object_createCollisionData_battleObject_initBeastOut_80C55E4(obj);
    if (collision == NULL) {
        /* No collision data slot: release the object. */
        release_battle_object_memory(obj);
        return;
    }

    /* Set up and present the collision data for the beast-out. */
    call_object_setupCollisionData_battleObject_initBeastOut_80C55E4(
        collision, BEAST_OUT_SELF_COLLISION_TYPE, BEAST_OUT_TARGET_COLLISION_TYPE, BEAST_OUT_HIT_MODIFIER, obj);
    call_object_setCollisionHitEffect_battleObject_initBeastOut_80C55E4(BEAST_OUT_HIT_EFFECT, obj);
    call_object_clearCollisionRegion_battleObject_initBeastOut_80C55E4(obj);
    present_collision_data(obj);

    /* Link the related object back through the address held in its first word. */
    link = (BeastOutLink *)obj->RelatedObject1Ptr;
    link->Target->Link = link;

    /* Switch to the update state and run the first beast-out update, which
     * works with the new object's collision data. */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    beast_out_update(obj);
}

Next battleObject_initBeastOut_80C55E4(void) {
    init_beast_out(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_beastOutUpdate_80C5654 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_time_stop_flag(void);
TossUpdateReport toss_update(BattleObject *obj);
void update_bomb_fuse(BattleObject *bomb, u32 sound_param, u32 *left_value);
u32 present_collision_data(BattleObject *battle_object);

enum { TOSSED_BOMB_END_EFFECT = 0x14 }; /* effect parameter */

/* CurAction values (byte offsets into the handler table) */
enum { TOSSED_BOMB_FLY = 0, TOSSED_BOMB_BURN_FUSE = 4 };

/* Per-frame update of the tossed bomb: take its collision off the panels, run its current action and put
 * the collision back. Time stop holds the action; a hit takes its collision region away. At the end of the
 * battle it goes with an effect. */
void beast_out_update(BattleObject *bomb) {
    remove_collision_data_object_removeCollisionData(bomb);
    spawn_collision_effect(bomb);

    if (check_battle_over().result != 0) {
        spawn_effect_object_0(bomb->XCoord, bomb->YCoord, bomb->ZCoord, TOSSED_BOMB_END_EFFECT);
        bomb->Flags &= ~OBJECT_FLAG_VISIBLE;
        clear_collision_region_object_clearCollisionRegion(bomb);
        bomb->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    if (battle_time_stop_flag() == 0) {
        if (bomb->CollisionDataPtr->FlagsFromCollision != 0) {
            clear_collision_region_object_clearCollisionRegion(bomb);
        }
        u32 unused_detail;
        switch (bomb->CurAction) {
        case TOSSED_BOMB_FLY:
            toss_update(bomb);
            break;
        case TOSSED_BOMB_BURN_FUSE:
            update_bomb_fuse(bomb, 0, &unused_detail);
            break;
        default: /* past the handler table */
            break;
        }
    }
    present_collision_data(bomb);
}

/* battleObject_beastOutUpdate_80C5654(r5 = battle object) */
Next battleObject_beastOutUpdate_80C5654(void) {
    beast_out_update(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_tossUpdate_80C56B4 ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
ThrowSpeeds get_throw_speeds(Rec_get_throw_speeds_start_ptr *start_ptr, u32 target_x, u32 target_y, u32 target_z,
                             u32 duration, u32 gravity);

void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battleObject_tossUpdate_80C56B4(
    BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

u32 check_current_panel_solid(BattleObject *obj);
SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
ObjectPanelUpdate update_object_panels(BattleObject *obj);

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline CollisionPanelsResult call_object_updateCollisionPanels_battleObject_tossUpdate_80C56B4(
    BattleObject *object) {
    return update_collision_panels_object_updateCollisionPanels(object);
}

PanelHighlight highlight_panel_with_lookup(u32 column, u32 row, u32 lookupRoutine, u32 checkedIndex);

/* battleObject_tossUpdate_80C56B4: per-frame update of a tossed object (bn6f, 0x080C56B4).
 * On the first frame the launch velocities are computed. Each frame the timer counts down:
 * while it is positive the object flies, and once it runs out the object lands. */

enum {
    TOSS_GRAVITY = -0x6000,        /* added to the Z velocity every frame */
    TOSS_EFFECT_KIND = 0x14,       /* effect spawned when the object lands on a free panel */
    TOSS_FLASH_TIMER_BIT = 4,      /* the target panel is highlighted while this timer bit is set */
    TOSS_SETTLED_TIMER_FRAMES = 1, /* both timers of an object stuck on its landing panel */
    TOSS_SETTLED_REGION = 1        /* collision region of an object stuck on its landing panel */
};

/* First frame: compute launch velocities toward the target panel. */
static void toss_launch(BattleObject *obj) {
    PanelPos_object_getCoordinatesForPanels target = panel_to_screen_coords(obj->Param3, obj->Param4);
    ThrowSpeeds speeds = get_throw_speeds((Rec_get_throw_speeds_start_ptr *)&obj->XCoord, target.x, target.y, 0,
                                          obj->Param2, TOSS_GRAVITY);

    obj->XVelocity = speeds.x;
    obj->YVelocity = speeds.y;
    obj->ZVelocity = speeds.z;
    obj->Timer = obj->Param2;
    obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED; /* the launch velocities have been set up */
}

/* One flight step: integrate position and velocity, apply gravity, then re-derive
 * the panels under the object. */
static ObjectPanelUpdate toss_fly(BattleObject *obj) {
    obj->XCoord += obj->XVelocity;
    obj->YCoord += obj->YVelocity;
    obj->ZCoord += obj->ZVelocity;
    obj->ZVelocity += TOSS_GRAVITY;

    return update_object_panels(obj);
}

/* The landing panel is blocked: the object stops where it is and stays as a collision region.
 * Returns what setting the collision region hands back. */
static u32 toss_settle(BattleObject *obj) {
    obj->Timer = TOSS_SETTLED_TIMER_FRAMES;
    obj->Timer2 = TOSS_SETTLED_TIMER_FRAMES;
    obj->Flags &= ~OBJECT_FLAG_VISIBLE;

    u32 region_data = set_collision_region_object_setCollisionRegion(obj, TOSS_SETTLED_REGION);
    obj->CurAction = CUR_ACTION_WAIT_ANIM;
    obj->CurPhaseAndPhaseInitialized = 0;
    return region_data;
}

/* The landing panel is free: spawn the landing effect and destroy the object. */
static u32 toss_explode(BattleObject *obj) {
    SpawnedBattleObject spawn = spawn_effect_object_0_report(obj->XCoord, obj->YCoord, obj->ZCoord, TOSS_EFFECT_KIND);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return spawn.list_head_or_slot_map;
}

/* Timer has run out: snap to the panel grid, then settle or explode. */
static TossUpdateReport toss_land(BattleObject *obj) {
    TossUpdateReport report = {~0u, 0};

    call_object_setCoordinatesFromPanels_battleObject_tossUpdate_80C56B4(obj);
    obj->ZCoord = 0;

    if (check_current_panel_solid(obj) != 0) {
        report.value = toss_settle(obj);
    } else {
        report.value = toss_explode(obj);
    }
    return report;
}

TossUpdateReport toss_update(BattleObject *obj) {
    if (obj->PhaseInitialized == 0) {
        toss_launch(obj);
    }

    /* Count the timer down; a negative result means the flight is over. */
    s32 timer = obj->Timer - 1;
    obj->Timer = timer;
    if (timer < 0) {
        return toss_land(obj);
    }

    ObjectPanelUpdate flight = toss_fly(obj);
    CollisionPanelsResult panels = call_object_updateCollisionPanels_battleObject_tossUpdate_80C56B4(obj);
    TossUpdateReport report = {~0u, (flight.panel.row & ~panels.done_mask) | panels.delta_y};

    /* Flash the target panel while the flash bit of the timer is set. */
    if (obj->Timer & TOSS_FLASH_TIMER_BIT) {
        PanelHighlight flash = highlight_panel_with_lookup(obj->Param3, obj->Param4, 0, 0);
        report.value = flash.highlight.highlighted;
    }

    return report;
}

/* r5 = object. */
Next battleObject_tossUpdate_80C56B4(void) {
    u32 object = R5, entryR4 = R4, entryR6 = R6, entryR7 = R7;
    TossUpdateReport report = toss_update(G(BattleObject, R5));
    R1 = (R1 & ~report.written_mask) | report.value;
    /* callees run register code that can leave these changed; the original keeps them */
    R4 = entryR4;
    R5 = object;
    R6 = entryR6;
    R7 = entryR7;
    RETURN_TO_CALLER();
}

/* ── object_bombFuseUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_object_bombFuseUpdate(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

SpawnedBattleObject spawn_effect_object_0_report(u32 x, u32 y, u32 z, u32 params);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

enum {
    BOMB_FUSE_EFFECT = 0x23,  /* effect spawned periodically on the bomb while its fuse burns */
    BOMB_SOUND_PERIOD = 8,    /* Timer2 reload: frames between fuse sounds */
    BOMB_EFFECT_PERIOD = 0x1A /* Timer reload: frames between fuse effects */
};

/* Count down a halfword timer of the object. Returns true when it ran past zero. */
static bool tick_fuse_timer(u16 *timer) {
    s32 time_left = *timer - 1;

    *timer = time_left;
    return time_left < 0;
}

/* Per-frame update of a lit bomb: replay the fuse sound and the fuse effect on
 * their own timers, and destroy the bomb once its fuse length (Param1) runs out.
 * sound_param is handed on to PlaySoundEffect. left_value receives what the
 * caller gets back: what spawning the effect leaves (see SpawnedBattleObject), 0 when the
 * collision region is cleared, and is otherwise left alone. */
void update_bomb_fuse(BattleObject *bomb, u32 sound_param, u32 *left_value) {
    if (tick_fuse_timer(&bomb->Timer2)) {
        call_PlaySoundEffect_object_bombFuseUpdate(SOUND_HIT_BOMB_1, sound_param);
        bomb->Timer2 = BOMB_SOUND_PERIOD;
    }

    if (tick_fuse_timer(&bomb->Timer)) {
        u32 x = bomb->XCoord;
        u32 y = bomb->YCoord;
        u32 z = bomb->ZCoord;

        *left_value = spawn_effect_object_0_report(x, y, z, BOMB_FUSE_EFFECT).list_head_or_slot_map;
        bomb->Timer = BOMB_EFFECT_PERIOD;
    }

    if (--bomb->Param1 == 0) {
        clear_collision_region_object_clearCollisionRegion(bomb);
        *left_value = 0;
        bomb->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

/* object_bombFuseUpdate(r5 = bomb object, r2 = passed to PlaySoundEffect) -> r1 */
Next object_bombFuseUpdate(void) {
    u32 saved_r5 = R5;
    u32 saved_r4 = R4; /* spawning the fuse effect can change r4; the caller keeps its value */

    update_bomb_fuse(G(BattleObject, R5), R2, &R1);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_spawnType5ObjectFromSource_80C579E ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SOURCE_SPAWN_INDEX = 5,    /* which object this function asks the spawner for */
    SPAWNED_OBJECT_ELEMENT = 4 /* element given to the spawned object */
};

/* Spawn a battle object at the given position with the given parameters and, if
 * one actually appeared, initialize it from the source object:
 *   - copy the source's alliance/direction-flip halfword,
 *   - set its element,
 *   - store the damage/stamina-counter value and the related-object link. */
SpawnType5Result spawn_type5_from_object(u32 x, u32 y, u32 z, u32 params, BattleObject *sourceObject, u32 damage,
                                         BattleObject *relatedObject) {
    SpawnType5Result result;
    SpawnedBattleObject spawned;

    spawned = spawn_type3(SOURCE_SPAWN_INDEX, x, y, z, params);

    result.list_head_or_slot_map = spawned.list_head_or_slot_map;
    result.neighbor_or_slot_mask = spawned.neighbor_or_slot_mask;

    if (spawned.object != 0) {
        BattleObject *object = spawned.object;

        object->AllianceAndDirectionFlip = sourceObject->AllianceAndDirectionFlip;
        object->Element = SPAWNED_OBJECT_ELEMENT;
        object->DamageAndStaminaDamageCounterDisabler = damage;
        object->RelatedObject1Ptr = relatedObject;
        result.list_head_or_slot_map = SPAWNED_OBJECT_ELEMENT;
    }

    return result;
}

Next battle_spawnType5ObjectFromSource_80C579E(void) {
    u32 source = R5;
    SpawnType5Result result = spawn_type5_from_object(R1, R2, R3, R4, G(BattleObject, source), R6, G(BattleObject, R7));
    R1 = result.list_head_or_slot_map;
    R2 = result.neighbor_or_slot_mask;
    R5 = source;
    RETURN_TO_CALLER();
}

/* ── t3_0x6_80C57C0 ── */
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
void init_aura(BattleObject *aura);
void update_or_destroy_aura(BattleObject *object);
u32 destroy_with_related_object_battleObject_t3_0x6_storeRelatedPtrAndDestroy_80C57E4(BattleObject *obj);

/* t3_0x6_80C57C0 -- per-frame update for battle object type 3 (aura/barrier).
 *
 * Runs the handler for the object's current state (init, update or destroy),
 * then the shared sprite update on the same object. The collision values are
 * handed through to the handlers that use them.
 */
static void type3_object_update(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_aura(object);
        break;
    case CUR_STATE_UPDATE:
        update_or_destroy_aura(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_with_related_object_battleObject_t3_0x6_storeRelatedPtrAndDestroy_80C57E4(object);
        break;
    default:
        break; /* past the end of the handler table: not a valid state */
    }

    update_object_sprite_object_updateSprite(object);
}

/* t3_0x6_80C57C0(object = battle object) -> object */
Next t3_0x6_80C57C0(void) {
    u32 object_addr = R5;
    type3_object_update(G(BattleObject, R5));
    R5 = object_addr;
    RETURN_TO_CALLER();
}

/* ── battleObject_t3_0x6_storeRelatedPtrAndDestroy_80C57E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* generated wrapper: object_genericDestroy calls its typed function destroy_and_report_slot_release directly (C values, no guest registers) */
static inline u32 call_object_genericDestroy_sub_80C57E4(BattleObject *object) {
    destroy_and_report_slot_release(object);
    return (u32)(uintptr_t)object;
}

/* Start of the related object, layout as this function uses it: its first word is an address
 * one byte past the word that receives the pointer back to the related object. */
typedef struct {
    u8 *BackRefSlotEnd;
} RelatedObjectLink;

/* Destroy an object: first store the related object's pointer in the word that the related
 * object points to, then run the generic destroy on the object. Returns the object as left
 * by the destroy. */
u32 destroy_with_related_object_battleObject_t3_0x6_storeRelatedPtrAndDestroy_80C57E4(BattleObject *obj) {
    BattleObject *related = obj->RelatedObject1Ptr;
    u8 *slot_end = ((RelatedObjectLink *)related)->BackRefSlotEnd;
    *(BattleObject **)(slot_end - 1) = related;
    return call_object_genericDestroy_sub_80C57E4(obj);
}

/* battleObject_t3_0x6_storeRelatedPtrAndDestroy_80C57E4(r5 = object) -> r5 */
Next battleObject_t3_0x6_storeRelatedPtrAndDestroy_80C57E4(void) {
    R5 = destroy_with_related_object_battleObject_t3_0x6_storeRelatedPtrAndDestroy_80C57E4(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_auraInit_80C57F4 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectPanelUpdate update_object_panels_with_row_magnitude(BattleObject *obj, u32 *row_magnitude);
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
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
void update_or_destroy_aura(BattleObject *object);

enum {
    AURA_SPRITE_LOAD_FLAGS = 0x80,
    AURA_SPRITE_CATEGORY = 0x10,
    AURA_SPRITE_INDEX = 0x17,
    AURA_PALETTES_PER_VARIANT = 4,
    AURA_SELF_COLLISION_TYPE = 10,
    AURA_TARGET_COLLISION_TYPE = 5,
    AURA_HIT_MODIFIER = 3,
    AURA_HIT_EFFECT = 2,
    AURA_INITIAL_TIMER = 15
};

/* Set up an aura: sprite, facing, collision data and animation, then run its first update. */
static void init_aura_with_update_inputs(BattleObject *aura) {
    ObjectHeader *header = (ObjectHeader *)aura;

    load_object_sprite_sprite_load(AURA_SPRITE_LOAD_FLAGS, AURA_SPRITE_CATEGORY, AURA_SPRITE_INDEX, header);
    set_sprite_no_shadow(header);
    aura->Flags |= OBJECT_FLAG_VISIBLE;
    set_sprite_palette(aura->Param1 * AURA_PALETTES_PER_VARIANT, header);

    u32 rowMagnitude = 0;
    update_object_panels_with_row_magnitude(aura, &rowMagnitude);

    /* Reverse the aura on the left side of its reference panel. */
    u32 flip = aura->Alliance ^ aura->DirectionFlip;
    if (aura->PanelX < aura->Param3) {
        flip ^= 1;
    }
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)aura);

    CollisionAlloc collision = create_collision_data(aura);
    if (collision.data == NULL) {
        release_battle_object_memory(aura);
        return;
    }

    u32 frozenSelfFlags = AURA_TARGET_COLLISION_TYPE;
    setup_collision_data_reporting_frozen_flags(collision.data, aura, aura, AURA_SELF_COLLISION_TYPE,
                                                AURA_TARGET_COLLISION_TYPE, AURA_HIT_MODIFIER, &frozenSelfFlags);
    set_collision_hit_effect(aura, AURA_HIT_EFFECT);
    clear_collision_region_object_clearCollisionRegion(aura);
    present_collision_data(aura);

    aura->Timer2 = AURA_INITIAL_TIMER;

    /* Select the animation sequence by distance from the reference panel. */
    s32 distance = aura->PanelX - aura->Param3;
    if (distance < 0) {
        distance = -distance;
    }

    u8 *sequence = distance <= 1 ? byte_80C5A12 : byte_80C5A18;
    aura->ExtraWord60 = (uintptr_t)sequence;

    u8 animation = *sequence;
    aura->CurAnim = animation;
    aura->CurAnimCopy = animation;
    set_sprite_animation_sprite_setAnimation(header, animation);
    load_sprite_animation_data_sprite_loadAnimationData(header);

    /* Run the first update immediately. */
    aura->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    update_or_destroy_aura(aura);
}

/* Initialise an aura for a caller that has no extra values to hand to the first update. */
void init_aura(BattleObject *aura) {
    init_aura_with_update_inputs(aura);
}

Next battleObject_auraInit_80C57F4(void) {
    u32 savedR4 = R4;
    init_aura_with_update_inputs(G(BattleObject, R5));
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── battleObject_auraUpdateOrDestroy_80C5886 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
u32 throw_and_land_tick(BattleObject *object);
u32 blink_timed_despawn(BattleObject *obj_addr, BattleObject *obj, u32 result_in);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

enum { AURA_END_EFFECT = 0x14 }; /* effect parameter */

/* CurAction values (byte offsets into the handler table) */
enum { AURA_THROW_AND_LAND = 0, AURA_BLINK_AWAY = 4 };

/* Per-frame update of a thrown aura: take its collision off the panels, run its current action and put the
 * collision back. Time stop holds the action. A hit destroys it, and so does the end of the battle, which
 * also shows an effect. */
void update_or_destroy_aura(BattleObject *aura) {
    remove_collision_data_object_removeCollisionData(aura);
    spawn_collision_effect(aura);

    if (check_battle_over().result != 0) {
        spawn_effect_object_0(aura->XCoord, aura->YCoord, aura->ZCoord, AURA_END_EFFECT);
    } else if (battle_time_stop_flag() != 0) {
        present_collision_data(aura);
        return;
    } else if (aura->CollisionDataPtr->FlagsFromCollision == 0) {
        switch (aura->CurAction) {
        case AURA_THROW_AND_LAND:
            throw_and_land_tick(aura);
            break;
        case AURA_BLINK_AWAY:
            blink_timed_despawn(aura, aura, 0);
            break;
        default: /* past the handler table */
            break;
        }
        present_collision_data(aura);
        return;
    }

    aura->Flags &= ~OBJECT_FLAG_VISIBLE;
    clear_collision_region_object_clearCollisionRegion(aura);
    aura->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battleObject_auraUpdateOrDestroy_80C5886(r5 = battle object) */
Next battleObject_auraUpdateOrDestroy_80C5886(void) {
    update_or_destroy_aura(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_throwAndLandAction_80C58E0 ── */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
ThrowSpeeds get_throw_speeds(Rec_get_throw_speeds_start_ptr *start_ptr, u32 target_x, u32 target_y, u32 target_z,
                             u32 duration, u32 gravity);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
highlight_result highlight_panel(u32 panel, u32 arg1);

enum {
    THROW_FLIGHT_FRAMES = 0x30,
    THROW_TARGET_HEIGHT = 0xB0000, /* 16.16 fixed point, like the next two */
    THROW_FALL_PER_FRAME = 0x5000,
    LANDED_HEIGHT = 0x30000,
    LANDED_COLLISION_REGION = 1,
    LANDED_ANIM = 5,
    LANDED_ACTION = 4,
    LANDING_SOUND_battleObject_throwAndLandAction_80C58E0 = 0x1D0,
    TARGET_BLINK_BIT = 4 /* the target panel lights up while this bit of the timer is set */
};

/* The frames left at which the flight takes its next animation. */
enum {
    FLIGHT_ANIM_TIME_1 = 0x28,
    FLIGHT_ANIM_TIME_2 = 0x20,
    FLIGHT_ANIM_TIME_3 = 0x18,
    FLIGHT_ANIM_TIME_4 = 0x10,
    FLIGHT_ANIM_TIME_5 = 4
};

/* The places of those animations in the object's animation list (the first is not read here). */
enum { FLIGHT_ANIM_1 = 1, FLIGHT_ANIM_2, FLIGHT_ANIM_3, FLIGHT_ANIM_4, FLIGHT_ANIM_5 };

/* Set the speeds that take the object to its target panel (Param3, Param4) in THROW_FLIGHT_FRAMES. */
static void start_throw_80C58E0(BattleObject *object) {
    PanelPos_object_getCoordinatesForPanels target = panel_to_screen_coords(object->Param3, object->Param4);

    object->Timer = THROW_FLIGHT_FRAMES;
    ThrowSpeeds speeds = get_throw_speeds((Rec_get_throw_speeds_start_ptr *)&object->XCoord, target.x, target.y,
                                          THROW_TARGET_HEIGHT, THROW_FLIGHT_FRAMES, -THROW_FALL_PER_FRAME);
    object->XVelocity = speeds.x;
    object->YVelocity = speeds.y;
    object->ZVelocity = speeds.z;
}

/* Take the animation that belongs to this moment of the flight. */
static void update_flight_anim(BattleObject *object) {
    const u8 *anims = object->ExtraBytes60;

    switch (object->Timer) {
    case FLIGHT_ANIM_TIME_1:
        object->CurAnim = anims[FLIGHT_ANIM_1];
        break;
    case FLIGHT_ANIM_TIME_2:
        object->CurAnim = anims[FLIGHT_ANIM_2];
        break;
    case FLIGHT_ANIM_TIME_3:
        object->CurAnim = anims[FLIGHT_ANIM_3];
        break;
    case FLIGHT_ANIM_TIME_4:
        object->CurAnim = anims[FLIGHT_ANIM_4];
        break;
    case FLIGHT_ANIM_TIME_5:
        object->CurAnim = anims[FLIGHT_ANIM_5];
        break;
    default:
        break;
    }
}

/* Put the object on its target panel, turn its collision on and start the landed action. */
static void land_on_target_panel(BattleObject *object) {
    object->PanelX = object->Param3;
    object->PanelY = object->Param4;
    object->ZCoord = LANDED_HEIGHT;
    set_coordinates_from_panels(object);
    update_collision_panels_object_updateCollisionPanels(object);
    set_collision_region_object_setCollisionRegion(object, LANDED_COLLISION_REGION);
    object->CurAnim = LANDED_ANIM;
    play_sound_effect(LANDING_SOUND_battleObject_throwAndLandAction_80C58E0, 0);
    object->CurAction = LANDED_ACTION;
    object->CurPhaseAndPhaseInitialized = 0;
}

/* One frame of a thrown object: fly in an arc to the target panel, which blinks meanwhile, and land on it.
 * Returns the highlight result if the panel was lit in this frame, else the address of the animation list. */
u32 throw_and_land_tick(BattleObject *object) {
    if (object->CurPhase == 0) {
        object->CurPhase = 1;
        start_throw_80C58E0(object);
    }

    object->XCoord += object->XVelocity;
    object->YCoord += object->YVelocity;
    object->ZCoord += object->ZVelocity;
    object->ZVelocity -= THROW_FALL_PER_FRAME;
    update_flight_anim(object);

    s32 frames_left = object->Timer - 1;
    object->Timer = frames_left;
    if (frames_left < 0) {
        land_on_target_panel(object);
    }

    if (object->Timer & TARGET_BLINK_BIT) {
        return highlight_panel(object->Param3, object->Param4).highlighted;
    }
    return object->ExtraWord60;
}

/* battleObject_throwAndLandAction_80C58E0(r5 = object) -> r1 */
Next battleObject_throwAndLandAction_80C58E0(void) {
    R1 = throw_and_land_tick(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_blinkTimedDespawn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_object_blinkTimedDespawn(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

/* object_blinkTimedDespawn: blink an object during its last frames, then despawn it.
 * Inputs: obj_addr is the object's guest address, obj the same object, result_in the value
 * to return when no path sets a result.
 * Returns: BLINK_WINDOW_RESULT if the blink window ran, the collision call's result if the
 * object was just activated, otherwise result_in. */
#define OBJECT_BLINK_FLAG       0x02u /* bit of oObjectHeader_Flags toggled during blinking */
#define OBJECT_BLINK_START_TIME 0x1Au /* timer value when the despawn countdown begins */
#define OBJECT_BLINK_WINDOW     8     /* blink while timer <= this value */
#define BLINK_WINDOW_RESULT     2u    /* result when the blink window ran */

u32 blink_timed_despawn(BattleObject *obj_addr, BattleObject *obj, u32 result_in) {
    u32 result = result_in;

    /* First call: mark the phase, clear the collision region, start the countdown. */
    if (obj->CurPhase == 0) {
        obj->CurPhase = 1;
        result = call_object_clearCollisionRegion_object_blinkTimedDespawn(obj_addr);
        obj->Timer = OBJECT_BLINK_START_TIME;
    }

    /* Blink: inside the window, the flag bit follows the low bit of the timer. */
    s32 timer = obj->Timer;
    if (timer <= OBJECT_BLINK_WINDOW) {
        u8 flags = obj->Flags;
        flags = flags & ~OBJECT_BLINK_FLAG;
        obj->Flags = flags;

        if ((obj->Timer & BATTLE_OBJECT_TIMER_BRIEF_WAIT) != 0) {
            flags = flags | OBJECT_BLINK_FLAG;
            obj->Flags = flags;
        }
        result = BLINK_WINDOW_RESULT;
    }

    /* Count down; when the timer runs out (was 0), switch the object to its destroy state. */
    s32 remaining = obj->Timer - 1;
    obj->Timer = remaining;
    if (remaining < 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }

    return result;
}

/* Thin adapter: R5 = object address, R1 = passed through as the original leaves it when no path sets it. */
Next object_blinkTimedDespawn(void) {
    R1 = blink_timed_despawn(G(BattleObject, R5), G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnType6Copy_80C59F6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: object_spawnType3 calls its typed function spawn_type3 directly (C values, no guest registers) */
static inline call_object_spawnType3_result_sub_80C59F6 call_object_spawnType3_sub_80C59F6(u32 r0, u32 r1, u32 r2,
                                                                                           u32 r3, u32 r4) {
    SpawnedBattleObject spawn = spawn_type3(r0, r1, r2, r3, r4);
    return (call_object_spawnType3_result_sub_80C59F6){spawn.list_head_or_slot_map, spawn.neighbor_or_slot_mask,
                                                       spawn.z_or_pool_end, spawn.object};
}

/* battleObject_spawnType6Copy_80C59F6: spawn an object. If the spawn succeeds, copy the source object's
 * alliance/direction flip into it, set its element and its damage. Returns what the spawn left, with
 * the copy's element as the second value if the copy was made. */
call_object_spawnType3_result_sub_80C59F6 spawn_copy_of_object(u32 arg1, u32 arg2, u32 arg3, u32 arg4,
                                                               BattleObject *sourceObj, u32 damage) {
    enum {
        SPAWNED_COPY_OBJECT_ID = 6, /* which object the spawner creates */
    };
    const u32 copyElement = 2; /* element ID */

    call_object_spawnType3_result_sub_80C59F6 spawn =
        call_object_spawnType3_sub_80C59F6(SPAWNED_COPY_OBJECT_ID, arg1, arg2, arg3, arg4);

    BattleObject *copy = spawn.object;
    if (copy == NULL) { /* spawn failed: nothing to copy */
        return spawn;
    }

    copy->AllianceAndDirectionFlip = sourceObj->AllianceAndDirectionFlip;
    copy->Element = copyElement;
    copy->DamageAndStaminaDamageCounterDisabler = damage;

    spawn.second = copyElement;
    return spawn;
}

/* battleObject_spawnType6Copy_80C59F6(r1 r2 r3 r4 = spawn args, r5 = source object, r6 = counter value) */
Next battleObject_spawnType6Copy_80C59F6(void) {
    u32 sourceObjAddr = R5;
    call_object_spawnType3_result_sub_80C59F6 spawn =
        spawn_copy_of_object(R1, R2, R3, R4, G(BattleObject, sourceObjAddr), R6);
    R1 = spawn.second, R2 = spawn.third, R3 = spawn.fourth;
    R5 = sourceObjAddr; /* the caller keeps its own object */
    RETURN_TO_CALLER();
}

/* ── t3_0x7_80C5A34 ── */
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
void init_panel_effect(BattleObject *object);
void update_attack_object_battleObject_tickCollisionHitStep_80C5AD4(u32 hit_value, BattleObject *self, u32 hit_context,
                                                                    u32 collision_value);
u32 release_battle_object_object_genericDestroy(BattleObject *object);

/* Per-frame update of a panel effect object: run the handler for its current state
 * (init, active or destroy), then update its sprite. The extra values are what the
 * caller holds and the init and active handlers take. */
static void update_panel_effect(u32 hit_value, BattleObject *object, u32 hit_context, u32 collision_value) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_panel_effect(object);
        break;
    case CUR_STATE_UPDATE:
        update_attack_object_battleObject_tickCollisionHitStep_80C5AD4(hit_value, object, hit_context, collision_value);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_object_genericDestroy(object);
        break;
    default:
        break; /* no handler: not a state of this object */
    }
    update_object_sprite_object_updateSprite(object);
}

/* t3_0x7_80C5A34(r5 = battle object) */
Next t3_0x7_80C5A34(void) {
    u32 entry_r6 = R6;
    u32 saved_r4 = R4;
    update_panel_effect(R4, G(BattleObject, R5), R7, R8);
    R4 = saved_r4;
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── object_spawnPanelEffectInit ── */
/* Typed functions of the game that this part calls. */
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);
void update_attack_object_battleObject_tickCollisionHitStep_80C5AD4(u32 hit_value, BattleObject *self, u32 hit_context,
                                                                    u32 collision_value);

enum {
    SPRITE_LOAD_FLAGS_object_spawnPanelEffectInit = 0x80,
    PANEL_EFFECT_SPRITE_CATEGORY = 0x10,
    PANEL_EFFECT_SPRITE_INDEX = 0x24,
    PANEL_EFFECT_BASE_FRAMES = 0x28,
    PANEL_EFFECT_SELF_COLLISION_TYPE = 0x48,
    PANEL_EFFECT_TARGET_COLLISION_TYPE = 0x2A,
    /* Value handed to the first update when the spawner does not supply its own. */
    PANEL_EFFECT_DEFAULT_TICK_VALUE = 9
};

/* -1.0 in 16.16 fixed point */
#define PANEL_EFFECT_SINK 0xFFFF0000u

/* Initialise the state of a panel effect object: load its sprite, place it on its panel and
 * give it collision data. The object frees itself if its panel is not valid or if no
 * collision data can be allocated. tick_value is passed through to the first update. */
static void spawn_panel_effect_object_spawnPanelEffectInit(BattleObject *object, u32 tick_value) {
    if (check_current_panel(object).resultX == 0) {
        release_battle_object_memory(object);
        return;
    }

    ObjectHeader *header = (ObjectHeader *)object;
    load_object_sprite_sprite_load(SPRITE_LOAD_FLAGS_object_spawnPanelEffectInit, PANEL_EFFECT_SPRITE_CATEGORY,
                                   PANEL_EFFECT_SPRITE_INDEX, header);
    set_sprite_no_shadow(header);
    object->Flags |= OBJECT_FLAG_VISIBLE;

    object->CurAnim = 0;
    object->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(0, header);

    /* Both Param1 and the timer receive the lifetime. */
    u32 timer = object->Param1 + PANEL_EFFECT_BASE_FRAMES;
    object->Param1 = timer;
    object->Timer = timer;

    /* Shift Y by -1.0 and set Z to -1.0. */
    set_coordinates_from_panels(object);
    object->YCoord += PANEL_EFFECT_SINK;
    object->ZCoord = PANEL_EFFECT_SINK;

    CollisionData *collision = create_collision_data(object).data;
    if (collision == NULL) {
        release_battle_object_memory(object);
        return;
    }

    setup_collision_data(collision, object, object, PANEL_EFFECT_SELF_COLLISION_TYPE,
                         PANEL_EFFECT_TARGET_COLLISION_TYPE, 1);
    set_collision_hit_effect(object, 1);
    clear_collision_region_object_clearCollisionRegion(object);
    present_collision_data(object);

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    /* Run the first update right away. It is given this object's collision data, on the
     * assumption that presenting the collision data leaves that as the current one. */
    update_attack_object_battleObject_tickCollisionHitStep_80C5AD4(tick_value, object, (uintptr_t)collision,
                                                                   (uintptr_t)collision);
}

/* Entry for the early half of the spawner, which supplies no first-update value of its own;
 * the default stands in for it. The collision value is not needed here. */
void init_panel_effect(BattleObject *object) {
    spawn_panel_effect_object_spawnPanelEffectInit(object, PANEL_EFFECT_DEFAULT_TICK_VALUE);
}

/* object_spawnPanelEffectInit(r5 = object, r4) */
Next object_spawnPanelEffectInit(void) {
    u32 entry_r6 = R6;
    u32 saved_r4 = R4;
    spawn_panel_effect_object_spawnPanelEffectInit(G(BattleObject, R5), R4);
    R4 = saved_r4;
    R6 = entry_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_tickCollisionHitStep_80C5AD4 ── */
BattleOverResult check_battle_over(void);
PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 update_timed_animation(BattleObject *obj);
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);

#define PANEL_PARAM_HIT_BY_FLAGS   0x1000    /* panel bit: end on any collision flag, not on region */
#define PANEL_PARAM_HIDE_ON_HIT    0x3800000 /* panel bits: hide the object once it has hit */
#define LINGER_FRAMES_AFTER_REGION 3

/* Per-frame update of an attack object: check whether it has hit something, count down its
 * lifetime, and destroy it when the timer runs out or the battle is over.
 * Only the object is needed here; the other parameters are part of the interface the callers use. */
void update_attack_object_battleObject_tickCollisionHitStep_80C5AD4(u32 hit_value, BattleObject *self, u32 hit_context,
                                                                    u32 collision_value) {
    remove_collision_data_object_removeCollisionData(self);
    spawn_collision_effect(self);

    bool destroy = check_battle_over().result != 0;

    if (!destroy) {
        u32 panel = find_panel_parameters(self->PanelX, self->PanelY).flags;
        bool hit = false;

        if (panel & PANEL_PARAM_HIT_BY_FLAGS) {
            CollisionData *collision = self->CollisionDataPtr;
            hit = collision->FlagsFromCollision != 0;
        } else {
            CollisionData *collision = self->CollisionDataPtr;
            if (collision->Region != 0) {
                self->Timer = LINGER_FRAMES_AFTER_REGION;
                hit = true;
            }
        }

        if (hit) {
            clear_collision_region_object_clearCollisionRegion(self);

            u32 hit_panel = find_panel_parameters(self->PanelX, self->PanelY).flags;
            if (hit_panel & PANEL_PARAM_HIDE_ON_HIT) {
                self->Flags &= ~OBJECT_FLAG_VISIBLE;
            }
        }

        /* Count down the lifetime */
        s32 timer = self->Timer - 1;
        self->Timer = timer;
        destroy = timer <= 0;
    }

    if (destroy) {
        clear_collision_region_object_clearCollisionRegion(self);
        self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    } else {
        update_timed_animation(self);
    }

    present_collision_data(self);
}

/* battleObject_tickCollisionHitStep_80C5AD4(r4, r5 = object, r7, r8) */
Next battleObject_tickCollisionHitStep_80C5AD4(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    update_attack_object_battleObject_tickCollisionHitStep_80C5AD4(R4, G(BattleObject, R5), R7, R8);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_advanceTimedAnimStage_80C5B40 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline void call_object_setCollisionRegion_sub_80C5B40(u32 region, BattleObject *object) {
    set_collision_region_object_setCollisionRegion(object, (u8)region);
}

enum {
    REGION_STAGE_LEAD = 0x28, /* the first stage's time is this far below Param1 */
    ANIM_STAGE_GAP = 2,       /* the second stage's time is this far below the first's */
    Y_STAGE_SHIFT = 0x10000   /* added to the Y position word on the first stage */
};

/* Timed stage changes, keyed on the object's timer and its Param1 value:
 *   first stage:  set collision region 1, shift Y, zero Z, use animation 1
 *   second stage: use the settle animation
 *   brief wait:   use animation 1
 * Returns 0 on the first stage, otherwise the second stage's time. */
u32 update_timed_animation(BattleObject *obj) {
    u32 timer = obj->Timer;
    u32 region_time = obj->Param1 - REGION_STAGE_LEAD;
    u32 early_anim_time;

    if (timer == region_time) {
        call_object_setCollisionRegion_sub_80C5B40(1, obj);
        /* The header declares Y and Z as halfwords, but the game updates the
         * whole word starting at each one, so they are accessed as words here. */
        *(u32 *)&obj->YFraction += Y_STAGE_SHIFT;
        *(u32 *)&obj->Z = 0;
        obj->CurAnim = 1;
        return 0;
    }

    early_anim_time = region_time - ANIM_STAGE_GAP;
    if (timer == early_anim_time) {
        obj->CurAnim = CUR_ANIM_SETTLE;
    } else if (timer == BATTLE_OBJECT_TIMER_BRIEF_WAIT) {
        obj->CurAnim = 1;
    }

    return early_anim_time;
}

/* battleObject_advanceTimedAnimStage_80C5B40(r5 = battle object) -> r1 */
Next battleObject_advanceTimedAnimStage_80C5B40(void) {
    R1 = update_timed_animation(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── spawnBattleObjectType3Kind7 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SPAWN_KIND_INDEX = 7, /* which type 3 battle object this function spawns */
};

/* Spawn a type 3 battle object of kind 7, then set its panel, element and damage word.
 * Nothing is written if no object could be spawned. */
void spawn_type3_kind7(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params, u32 damage) {
    SpawnedBattleObject spawned = spawn_type3(SPAWN_KIND_INDEX, panel_y, element, spawn_z, spawn_params);

    if (spawned.object == NULL) {
        return;
    }

    BattleObject *object = spawned.object;
    object->PanelX = panel_x;
    object->PanelY = panel_y;
    object->Element = element;
    object->DamageAndStaminaDamageCounterDisabler = damage;
}

/* spawnBattleObjectType3Kind7(r0 = panel X, r1 = panel Y, r2 = element, r3, r4, r6 = damage word) */
Next spawnBattleObjectType3Kind7(void) {
    u32 caller_r5 = R5; /* callers keep their r5 across the spawn */
    spawn_type3_kind7(R0, R1, R2, R3, R4, R6);
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── t3_0x8_80C5BB0 ── */
void init_snake_arm(BattleObject *object);
void process_collision_event(BattleObject *bomb);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
ObjectSpriteUpdate update_object_sprite_frame(BattleObject *obj, u32 palette_record, u32 frame_data,
                                              u32 carry_overflow);

/* Run the handler of the object's state, then advance its sprite. */
static void update_snake_arm(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_snake_arm(object);
        break;
    case CUR_STATE_UPDATE:
        process_collision_event(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* past the handler table */
        break;
    }
    update_object_sprite_frame(object, 0, 0, 0);
}

/* t3_0x8_80C5BB0(r5 = battle object) */
Next t3_0x8_80C5BB0(void) {
    u32 object = R5;
    update_snake_arm(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_initSnakeArmEvent_80C5BD4 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 present_collision_data(BattleObject *battle_object);
void process_collision_event(BattleObject *obj);

enum {
    SNAKE_ARM_SPRITE_LOAD_FLAGS = 0x80,
    SNAKE_ARM_SPRITE_CATEGORY_battleObject_initSnakeArmEvent_80C5BD4 = 0xC,
    SNAKE_ARM_SPRITE_INDEX_battleObject_initSnakeArmEvent_80C5BD4 = 2,
    SNAKE_ARM_ALTERNATE_VARIANT = 2,
    SNAKE_ARM_ALTERNATE_ANIM = 3,
    SNAKE_ARM_HIT_EFFECT_battleObject_initSnakeArmEvent_80C5BD4 = 0xFF
};

/* Load the snake arm's sprite and pick the animation and palette for its variant.
 * Returns the variant's table entry, which also holds its collision settings. */
static const Rec_byte_80C5BA0 *load_snake_arm_sprite(BattleObject *object) {
    load_object_sprite_sprite_load(
        SNAKE_ARM_SPRITE_LOAD_FLAGS, SNAKE_ARM_SPRITE_CATEGORY_battleObject_initSnakeArmEvent_80C5BD4,
        SNAKE_ARM_SPRITE_INDEX_battleObject_initSnakeArmEvent_80C5BD4, (ObjectHeader *)object);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    set_sprite_shadow_flags((ObjectHeader *)object);
    object->Flags |= OBJECT_FLAG_VISIBLE;

    /* variant 2 uses a different animation */
    u32 anim = 1;
    if (object->Param1 == SNAKE_ARM_ALTERNATE_VARIANT) {
        anim = SNAKE_ARM_ALTERNATE_ANIM;
    }
    object->CurAnim = anim;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;

    const Rec_byte_80C5BA0 *variant = &byte_80C5BA0[object->Param1];
    object->ExtraWord60 = (uintptr_t)variant;
    set_sprite_palette(variant->unk_03, (ObjectHeader *)object);
    return variant;
}

/* Create and present the snake arm's collision data. The object is freed, and
 * false returned, if no collision data is available. */
static bool create_snake_arm_collision(BattleObject *object, const Rec_byte_80C5BA0 *variant) {
    CollisionAlloc collision = create_collision_data(object);
    if (collision.data == NULL) {
        release_battle_object_memory(object);
        return false;
    }

    u32 frozen_self_flags = variant->unk_01;
    setup_collision_data_reporting_frozen_flags(collision.data, object, object, variant->unk_00, variant->unk_01,
                                                variant->unk_02, &frozen_self_flags);
    set_collision_hit_effect(object, SNAKE_ARM_HIT_EFFECT_battleObject_initSnakeArmEvent_80C5BD4);
    present_collision_data(object);
    return true;
}

/* First frame of the snake arm: load its sprite, create its collision data and, if there was room for that, switch to the
 * active state and run its first step. */
void init_snake_arm(BattleObject *object) {
    const Rec_byte_80C5BA0 *variant = load_snake_arm_sprite(object);
    if (!create_snake_arm_collision(object, variant)) {
        return;
    }
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    process_collision_event(object);
}

/* battleObject_initSnakeArmEvent_80C5BD4(r5 = battle object) */
Next battleObject_initSnakeArmEvent_80C5BD4(void) {
    u32 object = R5;
    init_snake_arm(G(BattleObject, object));
    R4 = A_byte_80C5BA0 + G(BattleObject, object)->Param1 * (u32)sizeof(Rec_byte_80C5BA0);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_processCollisionEvent_80C5C40 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
u32 update_bombPanelBomb(BattleObject *obj);
u32 destroy_panel_hit_object(u32 inherited_spawn_params, BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

enum { PANEL_BOMB_END_EFFECT = 0x14 }; /* effect parameter */

/* CurAction values (byte offsets into the handler table) */
enum { PANEL_BOMB_FLY = 0, PANEL_BOMB_BURST = 4 };

/* Per-frame update of a bomb that is thrown at a panel: take its collision off the panels, run its current
 * action and put the collision back. Time stop holds the action. A hit destroys it, and so does the end of
 * the battle, which also shows an effect. */
void process_collision_event(BattleObject *bomb) {
    remove_collision_data_object_removeCollisionData(bomb);
    spawn_collision_effect(bomb);

    if (check_battle_over().result != 0) {
        spawn_effect_object_0(bomb->XCoord, bomb->YCoord, bomb->ZCoord, PANEL_BOMB_END_EFFECT);
    } else if (battle_time_stop_flag() != 0) {
        present_collision_data(bomb);
        return;
    } else if (bomb->CollisionDataPtr->FlagsFromCollision == 0) {
        switch (bomb->CurAction) {
        case PANEL_BOMB_FLY:
            update_bombPanelBomb(bomb);
            break;
        case PANEL_BOMB_BURST:
            destroy_panel_hit_object(0, bomb);
            break;
        default: /* past the handler table */
            break;
        }
        present_collision_data(bomb);
        return;
    }

    bomb->Flags &= ~OBJECT_FLAG_VISIBLE;
    clear_collision_region_object_clearCollisionRegion(bomb);
    bomb->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battle_processCollisionEvent_80C5C40(r5 = battle object) */
Next battle_processCollisionEvent_80C5C40(void) {
    u32 saved_r4 = R4;
    process_collision_event(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateBombPanelBomb_80C5C9C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_battleObject_updateBombPanelBomb_80C5C9C(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

PanelXY_convertBattleObjectXYToPanelXY_800E24C convert_battle_object_to_panel_xy(const BattleObject *obj);
typedef struct {
    u32 panel_x;
    u32 panel_y;
} call_convertBattleObjectXYToPanelXY_800E24C_result;
/* generated wrapper: convertBattleObjectXYToPanelXY_800E24C calls its typed function convert_battle_object_to_panel_xy directly (C values, no guest registers) */
static inline call_convertBattleObjectXYToPanelXY_800E24C_result call_convertBattleObjectXYToPanelXY_800E24C(
    BattleObject *obj) {
    PanelXY_convertBattleObjectXYToPanelXY_800E24C result = convert_battle_object_to_panel_xy(obj);
    return (call_convertBattleObjectXYToPanelXY_800E24C_result){result.panel_x, result.panel_y};
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_battleObject_updateBombPanelBomb_80C5C9C(
    BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

u32 check_current_panel_solid(BattleObject *obj);
PanelEffectsResult panel_effects_values(u32 panelX, u32 panelY, u32 effect, u32 spec, u32 object, u32 listSpawnArg);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

/* Bomb on a panel: each frame it advances along its arc. When the timer runs out
 * it lands on the panel beneath it. If that panel is solid it hits the panel;
 * otherwise it spawns a landing effect and is destroyed. */

enum { BOMB_FLIGHT_FRAMES = 40, BOMB_FLAG_IN_FLIGHT = 2 };

static void bomb_clearInFlightFlag(ObjectHeader *obj) {
    obj->Flags = obj->Flags & ~OBJECT_FLAG_VISIBLE;
}

/* Remove the bomb: clear its collision region, mark it destroyed, clear the in-flight flag.
 * Returns the mask of that flag. */
static u32 bomb_finish(BattleObject *obj) {
    call_object_clearCollisionRegion_battleObject_updateBombPanelBomb_80C5C9C(obj);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    bomb_clearInFlightFlag((ObjectHeader *)obj);
    return BOMB_FLAG_IN_FLIGHT;
}

/* Solid panel: apply the bomb's hit to the panel and play the hit sound.
 * Returns the panel row that the panel effects routine hands back. */
static u32 bomb_hitPanel(BattleObject *obj) {
    u32 param = obj->Param1;
    u32 region = dword_80C5D7C[param];
    CollisionData *collision = obj->CollisionDataPtr;
    collision->Region = region;

    u32 hitEffect = dword_80C5D80[param];
    u32 panelX = collision->PanelX;
    u32 panelY = collision->PanelY;
    u32 alliance = obj->Alliance;

    PanelEffectsResult hit = panel_effects_values(panelX, panelY, hitEffect, region, alliance, 0);
    play_sound_effect(SOUND_HIT_BOMB_1, hit.effectOrRequired);

    obj->CurAction = CUR_ACTION_WAIT_ANIM;
    obj->CurPhaseAndPhaseInitialized = 0;
    return hit.panelY;
}

/* Returns the Y position while still flying, else what the landing step hands back. */
u32 update_bombPanelBomb(BattleObject *obj) {
    u32 x, y, z, vx, vy, vz, zStep;

    /* First frame: launch velocity depends on the facing direction; start the timer. */
    if (obj->PhaseInitialized == 0) {
        u32 facing = call_object_getFrontDirection_battleObject_updateBombPanelBomb_80C5C9C(obj);
        const Rec_byte_80C5D58 *launch = &byte_80C5D58;
        obj->XVelocity = launch->unk_00 * facing;
        obj->YVelocity = launch->unk_04;
        obj->ZVelocity = launch->unk_08;
        obj->Timer = BOMB_FLIGHT_FRAMES;
        obj->PhaseInitialized = BATTLE_OBJECT_PHASE_INITIALIZED;
    }

    /* Advance the position by the step words. The Z velocity is kept for later use. */
    x = obj->XCoord;
    y = obj->YCoord;
    z = obj->ZCoord;
    vx = obj->XVelocity;
    vy = obj->YVelocity;
    vz = obj->ZVelocity;
    zStep = vz + vy;
    obj->XCoord = x + vx;
    obj->YCoord = y;
    obj->ZCoord = z + zStep;
    obj->ZVelocity = zStep;

    /* Count down; keep flying until the timer reaches zero. */
    if (--obj->Timer != 0) {
        return y;
    }

    /* Landing: clear the in-flight flag and convert the position to a panel. */
    bomb_clearInFlightFlag((ObjectHeader *)obj);
    {
        call_convertBattleObjectXYToPanelXY_800E24C_result landing = call_convertBattleObjectXYToPanelXY_800E24C(obj);
        u32 panelX = landing.panel_x;
        u32 panelY = landing.panel_y;
        CollisionData *collision;

        obj->PanelX = panelX;
        obj->PanelY = panelY;
        collision = obj->CollisionDataPtr;
        collision->PanelX = panelX;
        collision->PanelY = panelY;

        /* Off the grid: just remove the bomb. */
        if (call_object_isValidPanel(panelX, panelY) == 0) {
            return bomb_finish(obj);
        }
    }

    /* Solid panel: hit it. */
    if (check_current_panel_solid(obj) != 0) {
        return bomb_hitPanel(obj);
    }

    /* Open panel: spawn a landing effect at the bomb's position, then remove it. */
    x = obj->XCoord;
    y = obj->YCoord;
    z = obj->ZCoord;
    spawn_effect_object_0(x, y, z, 1);
    return bomb_finish(obj);
}

Next battleObject_updateBombPanelBomb_80C5C9C(void) {
    /* register form: the callees run register code that can leave r4 to r7 holding
     * their own values. The original keeps the entry values, so restore them here. */
    u32 entryR4 = R4, entryObject = R5, entryR6 = R6, entryR7 = R7;
    R1 = update_bombPanelBomb(G(BattleObject, R5));
    R4 = entryR4;
    R5 = entryObject;
    R6 = entryR6;
    R7 = entryR7;
    RETURN_TO_CALLER();
}

/* ── battleObject_destroyAndSpawnPanelHit_80C5D84 ── */
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
PanelHitResult spawn_type3_panel_hit(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                     u32 damageCounterDisabler, BattleObject *relatedObj);
u32 spawn_panel_hit(u32 panelX, u32 panelY, u32 element, u32 r3, u32 r4, BattleObject *parent, u32 damage);

/* Spawn parameters of the sword-flavor panel hit. */
#define SWORD_HIT_SPAWN_PARAMS (0x3C << 8)

static u32 spawn_sword_panel_hit(BattleObject *object, u32 damage) {
    return spawn_type3_panel_hit(object->PanelX, object->PanelY, object->Element, 0, SWORD_HIT_SPAWN_PARAMS, damage,
                                 object)
        .panel_x_or_alliance;
}

/* Clears the object's collision region, then for Param1 == 1 or 2 spawns the
 * matching panel hit, and finally marks the object as destroyed. Any other
 * Param1 only clears the collision region. The wind-flavor hit takes the spawn
 * parameters handed in by the caller. Returns the scratch value the spawn
 * leaves behind (0 without a spawn). */
u32 destroy_panel_hit_object(u32 inherited_spawn_params, BattleObject *object) {
    u32 scratch = 0;

    clear_collision_region_object_clearCollisionRegion(object);

    u32 param1 = object->Param1;
    if (param1 == 1) {
        scratch = spawn_sword_panel_hit(object, object->DamageAndStaminaDamageCounterDisabler);
    } else if (param1 == BATTLE_OBJECT_PARAM1_PANEL_BREAK) {
        scratch = spawn_panel_hit(object->PanelX, object->PanelY, object->Element, 0, inherited_spawn_params, object,
                                  object->DamageAndStaminaDamageCounterDisabler);
    }

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return scratch;
}

/* battleObject_destroyAndSpawnPanelHit_80C5D84(r4 = inherited spawn params, r5 = battle object) -> r1 (left behind by the callees), r5 unchanged */
Next battleObject_destroyAndSpawnPanelHit_80C5D84(void) {
    u32 object = R5;
    R1 = destroy_panel_hit_object(R4, G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battle_spawnLinkedObject ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    LINKED_OBJECT_SPAWN_INDEX = 8, /* which type 3 object is spawned as the companion */
};

/* Spawn an elementless companion object and link it back to `related`, giving it the same
 * alliance and facing and the given damage/stamina counter disabler.
 * Returns the spawn's result, which the caller of this function partly sees. */
SpawnedBattleObject spawn_linked_object_battle_spawnLinkedObject(u32 x, u32 y, u32 z, u32 params, BattleObject *related,
                                                                 u32 damage_disabler) {
    SpawnedBattleObject spawn = spawn_type3(LINKED_OBJECT_SPAWN_INDEX, x, y, z, params);

    if (spawn.object != NULL) {
        BattleObject *spawned = spawn.object;

        spawned->Element = 0;
        spawned->AllianceAndDirectionFlip = related->AllianceAndDirectionFlip;
        spawned->DamageAndStaminaDamageCounterDisabler = damage_disabler;
        spawned->RelatedObject1Ptr = related;
    }
    return spawn;
}

/* battle_spawnLinkedObject (080C5DBC): r1-r4 are passed to object_spawnType3,
 * r5 is the object to link to, r6 is the damage/stamina disabler value.
 * Outputs: r3 is left by the spawn call; r5 is restored to its entry value. */
Next battle_spawnLinkedObject(void) {
    u32 related = R5;
    R3 = spawn_linked_object_battle_spawnLinkedObject(R1, R2, R3, R4, G(BattleObject, related), R6).z_or_pool_end;
    R5 = related;
    RETURN_TO_CALLER();
}
