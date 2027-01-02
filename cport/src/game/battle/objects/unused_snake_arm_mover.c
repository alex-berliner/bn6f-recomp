/*
 * battle/objects/unused_snake_arm_mover.c
 * UNSURE: A forward moving snake arm hit; nothing was seen to use it.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x28_80C8FFC ── */
struct updateSprite_out update_object_sprite_object_updateSprite(BattleObject *obj);
void init_snake_arm_mover(BattleObject *obj);
void moving_object_hit_step(BattleObject *object, u32 *objectAddrOut);
void follow_owner_arm(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

/* CurState is a byte offset into the state handler table */
enum {
    STATE_INIT_t3_0x28_80C8FFC = 0,
    STATE_MOVE_AND_HIT = 4,
    STATE_FOLLOW_OWNER = 8,
    STATE_DESTROY_t3_0x28_80C8FFC = 12
};

/* The two words the Snake-Arm initializer hands back, under names for their use here */

/* Runs the handler for the object's current state, then updates its sprite. */
static void run_battle_object_state(BattleObject *obj, u32 object_address) {
    switch (obj->CurState) {
    case STATE_INIT_t3_0x28_80C8FFC:
        init_snake_arm_mover(obj);
        break;
    case STATE_MOVE_AND_HIT:
        moving_object_hit_step(obj, &object_address);
        break;
    case STATE_FOLLOW_OWNER:
        follow_owner_arm(obj);
        break;
    case STATE_DESTROY_t3_0x28_80C8FFC:
        destroy_and_report_slot_release(obj);
        break;
    default:
        break; /* past the end of the table: out of domain */
    }
    update_object_sprite_object_updateSprite(obj);
}

/* t3_0x28_80C8FFC: r5 = battle object; runs its state handler, then object_updateSprite */
Next t3_0x28_80C8FFC(void) {
    u32 object = R5;
    run_battle_object_state(G(BattleObject, object), object);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── battleObject_initSnakeArmMover_80C9024 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
void set_coordinates_from_panels(BattleObject *battleObject_addr);
FrontDirection front_direction_of(BattleObject *obj);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
u32 present_collision_data(BattleObject *battle_object);

enum {
    SNAKE_ARM_SPRITE_LOAD_FLAGS = 0x80,
    SNAKE_ARM_SPRITE_CATEGORY = 0x14,
    SNAKE_ARM_SPRITE_INDEX = 5,
    SNAKE_ARM_ANIMATION = 0xB,
    SNAKE_ARM_ELEMENT = 5,
    SNAKE_ARM_SELF_COLLISION_TYPE = 4,
    SNAKE_ARM_TARGET_COLLISION_TYPE = 5
};

/* Snake-arm mover init: loads the arm sprite and its animation, sets it up at its
 * panel position, then creates and presents its collision data. If collision
 * creation fails, the object is freed and its state is left unchanged. */
void init_snake_arm_mover(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    /* Load the arm sprite, start its animation without a shadow and run one frame. */
    load_object_sprite_sprite_load(SNAKE_ARM_SPRITE_LOAD_FLAGS, SNAKE_ARM_SPRITE_CATEGORY, SNAKE_ARM_SPRITE_INDEX,
                                   header);
    obj->CurAnim = SNAKE_ARM_ANIMATION;
    set_sprite_animation_sprite_setAnimation(header, SNAKE_ARM_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    sprite_update_frame(header);

    /* Place the object on its panel and copy its front direction into the x velocity. */
    set_coordinates_from_panels(obj);
    obj->XVelocity = front_direction_of(obj).facing_multiplier;
    obj->Element = SNAKE_ARM_ELEMENT;

    /* If collision data could not be created, free the object and stop. */
    CollisionData *collision = create_collision_data(obj).data;
    if (collision == NULL) {
        release_battle_object_memory(obj);
        return;
    }

    /* Set up and present the collision data, then switch to the update state. */
    setup_collision_data(collision, obj, obj, SNAKE_ARM_SELF_COLLISION_TYPE, SNAKE_ARM_TARGET_COLLISION_TYPE, 0);
    present_collision_data(obj);
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battleObject_initSnakeArmMover_80C9024: r5, r8 -> r8 */
Next battleObject_initSnakeArmMover_80C9024(void) {
    u32 saved_r4 = R4;
    u32 saved_lr = LR;
    init_snake_arm_mover(G(BattleObject, R5));
    R4 = saved_r4;
    LR = saved_lr;
    RETURN_TO_CALLER();
}

/* ── battleObject_movingObjectHitStep_80C9074 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleOverResult check_battle_over(void);

void set_coordinates_from_panels(BattleObject *battleObject);

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
typedef struct {
    u32 isValid;
    u32 panelInfo;
} call_object_isCurrentPanelValid_result_battleObject_movingObjectHitStep_80C9074;
/* generated wrapper: object_isCurrentPanelValid calls its typed function check_current_panel directly (C values, no guest registers) */
static inline call_object_isCurrentPanelValid_result_battleObject_movingObjectHitStep_80C9074
call_object_isCurrentPanelValid_battleObject_movingObjectHitStep_80C9074(BattleObject *battleObject) {
    call_object_isValidPanel_result_object_isCurrentPanelValid result = check_current_panel(battleObject);
    return (call_object_isCurrentPanelValid_result_battleObject_movingObjectHitStep_80C9074){result.resultX,
                                                                                             result.resultY};
}

void remove_collision_data_object_removeCollisionData(BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 link_object_to_panel(BattleObject *obj);

/* Hit-resolution state for a moving object (names inferred from field use). */
#define CUR_STATE_RESET         0xC
#define SOUND_MOVING_OBJECT_HIT 0xBD
#define ANIM_DESTROY            0x0B
#define DESTROY_TIMER_FRAMES    0xB4

/* Common exit: drop the header's collision bit and return the object to the reset state. */
static void reset_moving_object(BattleObject *object) {
    object->Flags &= ~OBJECT_FLAG_VISIBLE; /* header bit 1, dropped when the object resets */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_RESET;
}

/* Collision hit: play the hit sound, clear the collision region, and if
 * the panel link accepts the hit, switch the object to its destroy state.
 * Returns false when the hit is rejected, so the caller resets the object.
 * *linkedObjectAddr receives the address of the object that was linked from. */
static bool apply_collision_hit(BattleObject *object, u32 *linkedObjectAddr) {
    play_sound_effect(SOUND_MOVING_OBJECT_HIT, 0);
    clear_collision_region_object_clearCollisionRegion(object);

    u32 linked = link_object_to_panel(object);
    *linkedObjectAddr = (uintptr_t)object;
    if (linked == 0) {
        return false;
    }

    object->CurAnim = ANIM_DESTROY;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_NONE;
    object->Timer = DESTROY_TIMER_FRAMES;
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return true;
}

/* Per-frame step for a moving object that may have hit something.
 * *objectAddrOut is updated only on the path that links the object to its panel. */
void moving_object_hit_step(BattleObject *object, u32 *objectAddrOut) {
    remove_collision_data_object_removeCollisionData(object);

    u32 hitFlags = object->CollisionDataPtr->FlagsFromCollision;

    if (hitFlags != 0) {
        if (!apply_collision_hit(object, objectAddrOut)) {
            reset_moving_object(object);
        }
        return;
    }

    /* Battle over: the object does not move any further. */
    if (check_battle_over().lastByte != 0) {
        reset_moving_object(object);
        return;
    }

    /* Advance the object one step along its panel grid. */
    u32 velocity = object->XVelocity;
    object->PanelX += velocity;

    set_coordinates_from_panels(object);
    update_collision_panels_object_updateCollisionPanels(object);

    call_object_isCurrentPanelValid_result_battleObject_movingObjectHitStep_80C9074 panel =
        call_object_isCurrentPanelValid_battleObject_movingObjectHitStep_80C9074(object);
    if (panel.isValid == 0) {
        reset_moving_object(object);
        return;
    }

    /* The panel is valid: present the collision data (panel info as left by the panel check). */
    present_collision_data(object);
}

Next battleObject_movingObjectHitStep_80C9074(void) {
    u32 saved_r4 = R4;
    u32 objectAddr = R5;
    moving_object_hit_step(G(BattleObject, R5), &objectAddr);
    R4 = saved_r4;
    R5 = objectAddr;
    RETURN_TO_CALLER();
}

/* ── battleObject_followPartnerArmStep_80C90DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_order_matches(BattleObject *object_addr);
/* generated wrapper: checkBattleOrderMatch_802CE30 calls its typed function battle_order_matches directly (C values, no guest registers) */
static inline bool call_checkBattleOrderMatch_802CE30(BattleObject *object_addr) {
    u32 result = battle_order_matches(object_addr);
    return result == 0;
}

ArmPositionValues lookup_arm_position(u32 arm_id, u32 unchanged_unk_04);

IndexedBytePair get_indexed_signed_byte_pair(u32 r0, u32 r1, u32 index, u32 saved_r4);
typedef struct {
    u32 dx, dz, row_entry, saved_value;
} call_getIndexedSignedBytePair_8018842_result;
/* generated wrapper: getIndexedSignedBytePair_8018842 calls its typed function get_indexed_signed_byte_pair directly and names its results */
static inline call_getIndexedSignedBytePair_8018842_result call_getIndexedSignedBytePair_8018842(u32 point_table,
                                                                                                 u32 point_slot,
                                                                                                 u32 index,
                                                                                                 u32 saved_value) {
    IndexedBytePair pair = get_indexed_signed_byte_pair(point_table, point_slot, index, saved_value);
    return (call_getIndexedSignedBytePair_8018842_result){pair.first, pair.second, pair.table_offset, pair.kept_value};
}

FrontDirection front_direction_of(BattleObject *obj);
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline u32 call_object_getFrontDirection_sub_80C90DC(BattleObject *obj) {
    return front_direction_of(obj).facing_multiplier;
}

void detach_from_alliance_slot(BattleObject *battle_object_addr);
/* generated wrapper: battleObject_DetachFromAllianceSlot_802CDE6 calls its typed function detach_from_alliance_slot directly (C values, no guest registers) */
static inline void call_battleObject_DetachFromAllianceSlot_802CDE6(BattleObject *battle_object_addr) {
    detach_from_alliance_slot(battle_object_addr);
}

#define OBJECT_FLAG_VISIBLE 0x02
#define ARM_POINT_INDEX     0x1B
#define STATE_FINISHED      0x0C

/* order of the three words of a position */
enum { AXIS_X_battleObject_followPartnerArmStep_80C90DC, AXIS_Y_battleObject_followPartnerArmStep_80C90DC, AXIS_Z };

typedef struct {
    u32 x, z; /* arm offset in 16.16 fixed point */
} ArmOffset;

/* Look up where the owner's arm is, relative to the owner. */
static ArmOffset lookup_arm_offset(BattleObject *owner) {
    ArmPositionValues arm = lookup_arm_position(owner->NameID, (uintptr_t)owner);
    call_getIndexedSignedBytePair_8018842_result point =
        call_getIndexedSignedBytePair_8018842(arm.x, arm.y, ARM_POINT_INDEX, arm.unk_04);
    ArmOffset offset;

    offset.x = point.dx << 16;
    offset.z = point.dz << 16;
    return offset;
}

/* Remove the object from its alliance slot, hide it and move it to its final state. */
static void finish_attached_object(BattleObject *object) {
    call_battleObject_DetachFromAllianceSlot_802CDE6(object);
    (object)->Flags &= ~OBJECT_FLAG_VISIBLE;
    object->CurStateActionPhaseAndPhaseInitialized = STATE_FINISHED;
}

/* Keep an effect object on its owner's arm until its timer runs out. */
void follow_owner_arm(BattleObject *object) {
    BattleObject *owner = object->RelatedObject1Ptr;

    /* Mirror the owner's visibility. */
    u32 owner_visible = (owner)->Flags & OBJECT_FLAG_VISIBLE;
    u32 own_flags = (object)->Flags & ~OBJECT_FLAG_VISIBLE;
    (object)->Flags = own_flags | owner_visible;

    if (call_checkBattleOrderMatch_802CE30(object)) {
        finish_attached_object(object);
        return;
    }

    ArmOffset arm = lookup_arm_offset(owner);
    u32 facing = call_object_getFrontDirection_sub_80C90DC(object);
    u32 offset_x = arm.x * (0 - facing);

    /* A position is three full 16.16 words (x, y, z) starting at X;
     * all 32 bits of each must be copied, including the whole-pixel half.
     * The arm lookup hands the owner back as the anchor for actor name ids,
     * which are the ids an owner of this effect is expected to have. */
    const u32 *anchor_position = (const u32 *)&owner->X;
    u32 x = anchor_position[AXIS_X_battleObject_followPartnerArmStep_80C90DC];
    u32 y = anchor_position[AXIS_Y_battleObject_followPartnerArmStep_80C90DC];
    u32 z = anchor_position[AXIS_Z];

    /* Place the effect at the owner, shifted by the arm offset. */
    u32 *position = (u32 *)&object->X;
    position[AXIS_X_battleObject_followPartnerArmStep_80C90DC] = x + offset_x;
    position[AXIS_Y_battleObject_followPartnerArmStep_80C90DC] = y;
    position[AXIS_Z] = z + arm.z;

    if (--object->Timer == 0) {
        finish_attached_object(object);
    }
}

/* battleObject_followPartnerArmStep_80C90DC(r5 = battle object) */
Next battleObject_followPartnerArmStep_80C90DC(void) {
    follow_owner_arm(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sub_80C913C ── */
u32 get_panel_parameters(u32 object, u32 extra);

BattleEntryScan find_battle_entry(u32 panel_x, u32 panel_y, u32 table_index);
/* generated wrapper: battle_findStateEntryByTagBytes_800AE54 calls its typed function find_battle_entry directly (C values, no guest registers) */
static inline BattleObject *call_sub_800AE54(u32 panel_x, u32 panel_y, u32 table_index) {
    return find_battle_entry(panel_x, panel_y, table_index).found;
}

enum { PANEL_OBJECT_LINK_MASK = 0x600000 };

/* Link the object to an opposing object on the same panel. */
u32 link_object_to_panel(BattleObject *obj) {
    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;
    u32 panel_flags = get_panel_parameters(panel_x, panel_y);

    if ((panel_flags & PANEL_OBJECT_LINK_MASK) == 0) {
        return 0;
    }

    u32 opposing_alliance = 1u - obj->Alliance;
    BattleObject *linked = call_sub_800AE54(panel_x, panel_y, opposing_alliance);
    if (linked == 0) {
        return 0;
    }

    obj->RelatedObject1Ptr = (BattleObject *)(uintptr_t)linked;

    /* Select the opposing alliance's slot using the current alliance. */
    Rec_dword_203CFB0 *slot = dword_203CFB0;
    if (obj->Alliance == 0) {
        ++slot;
    }

    slot->unk_08 = (uintptr_t)linked;
    slot->unk_04 = (uintptr_t)obj;
    slot->unk_00 = 0;

    return (uintptr_t)linked;
}

/* sub_80C913C(r5 = battle object) -> r0 */
Next sub_80C913C(void) {
    R0 = link_object_to_panel(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_allocChildObject_80C9184 ── */
AppendedBattleObject spawn_type3_at_list_end(u32 index, u32 x, u32 y, u32 z, u32 params);

enum { BUSTER_SHOT_OBJECT_INDEX = 0x28 };

/* Spawn a type 3 object of index 0x28 on the panel, with the given damage and the side and direction of the source.
 * The result is what the original leaves behind: that side and direction, or the panel X when nothing was spawned. */
ChildSpawnLeftovers spawn_and_copy_panel(u32 panel_x, u32 panel_y, u32 spawn_y, u32 spawn_z, u32 spawn_params,
                                         u32 damage, BattleObject *source) {
    AppendedBattleObject spawned =
        spawn_type3_at_list_end(BUSTER_SHOT_OBJECT_INDEX, panel_y, spawn_y, spawn_z, spawn_params);
    BattleObject *object = spawned.object;

    if (object == NULL) {
        return (ChildSpawnLeftovers){panel_x, spawned.z_or_pool_end};
    }
    object->PanelX = panel_x;
    object->PanelY = panel_y;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->AllianceAndDirectionFlip = source->AllianceAndDirectionFlip;
    return (ChildSpawnLeftovers){source->AllianceAndDirectionFlip, spawned.z_or_pool_end};
}

/* battle_allocChildObject_80C9184(r0 = panel X, r1 = panel Y, r2..r4 = spawn args, r5 = source object, r6 = damage) -> r1, r3 */
Next battle_allocChildObject_80C9184(void) {
    ChildSpawnLeftovers left = spawn_and_copy_panel(R0, R1, R2, R3, R4, R6, G(BattleObject, R5));
    R1 = left.alliance_or_panel_x;
    R3 = left.z_or_pool_end;
    RETURN_TO_CALLER();
}
