/*
 * battle/objects/protoman_attacks.c
 * Attack objects of ProtoMan, used by the enemy and by the chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x6b_80D1B48 ── */
void spawn_init_collision(BattleObject *object);
void wait_hit_or_timeout(BattleObject *object_addr);
u32 release_battle_object_object_genericDestroy(BattleObject *object);

/* Runs the handler for the state of battle object type 3, index 0x6B: give it its collision, wait for a
 * hit or the end of its time, or destroy it. */
static u32 run_object_state_t3_0x6b(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        spawn_init_collision(object);
        break;
    case CUR_STATE_UPDATE:
        wait_hit_or_timeout(object);
        break;
    case CUR_STATE_DESTROY:
        return release_battle_object_object_genericDestroy(object);
    default: /* past the handler table */
        break;
    }
    return (uintptr_t)object;
}

/* t3_0x6b_80D1B48(r5 = battle object) */
Next t3_0x6b_80D1B48(void) {
    R5 = run_object_state_t3_0x6b(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnInitCollision ── */
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
u32 present_collision_data(BattleObject *battle_object);
void wait_hit_or_timeout(BattleObject *object_addr);

enum { HIT_WAITER_TARGET_TYPE = 0x18, HIT_WAITER_REGION = 2 };

/* Gives a freshly spawned object its collision data and runs its first update. Without free collision data
 * the object is freed. */
void spawn_init_collision(BattleObject *object) {
    CollisionData *collision = create_collision_data(object).data;
    if (collision == NULL) {
        release_battle_object_memory(object);
        return;
    }
    setup_collision_data(collision, object, object, 0, HIT_WAITER_TARGET_TYPE, 0);
    object->Element = 0;
    set_collision_region_object_setCollisionRegion(object, HIT_WAITER_REGION);
    present_collision_data(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    wait_hit_or_timeout(object);
}

/* battle_spawnInitCollision(r5 = battle object) */
Next battle_spawnInitCollision(void) {
    u32 saved_r4 = R4;
    spawn_init_collision(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_waitHitOrTimeoutUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleOverResult check_battle_over(void);
typedef struct {
    u32 result;
    u32 lastByte;
} call_battle_isBattleOver_result_battle_waitHitOrTimeoutUpdate;
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline call_battle_isBattleOver_result_battle_waitHitOrTimeoutUpdate
call_battle_isBattleOver_battle_waitHitOrTimeoutUpdate(void) {
    BattleOverResult result = check_battle_over();
    return (call_battle_isBattleOver_result_battle_waitHitOrTimeoutUpdate){result.result, result.lastByte};
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_battle_waitHitOrTimeoutUpdate(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

void remove_collision_data_object_removeCollisionData(BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);

enum {
    HIT_FLAG_IGNORED = 0x4000 /* a collision with this flag set does not count as a hit */
};

/* Per-frame wait of a hit-detecting battle object: it lasts until it hits something
 * or its timer (Param1) runs out, then removes its collision region and destroys itself.
 * A qualifying hit also writes the active flag to the header flags of the related object. */
void wait_hit_or_timeout(BattleObject *object_addr) {
    /* the exported interface takes the battle object as an address */
    BattleObject *self = object_addr;

    remove_collision_data_object_removeCollisionData(self);

    if (--self->Param1 != 0) {
        CollisionData *collision = self->CollisionDataPtr;
        u32 hit_flags = collision->FlagsFromCollision;
        bool hit_target = false;

        if (hit_flags != 0) {
            /* which hit flags count depends on the object's side */
            u32 alliance = self->Alliance;
            u32 target_mask = byte_80D1BE8[alliance];
            hit_target = (hit_flags & target_mask) != 0 && (hit_flags & HIT_FLAG_IGNORED) == 0;
        }

        if (!hit_target) {
            /* keep waiting: put the collision region back unless the battle has ended */
            call_battle_isBattleOver_result_battle_waitHitOrTimeoutUpdate battle =
                call_battle_isBattleOver_battle_waitHitOrTimeoutUpdate();
            if (battle.result == 0) {
                present_collision_data(self);
            }
            return;
        }

        self->RelatedObject1Ptr->Flags = OBJECT_FLAG_ACTIVE;
    }

    call_object_clearCollisionRegion_battle_waitHitOrTimeoutUpdate(self);
    self->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battle_waitHitOrTimeoutUpdate(r5 = battle object); r5 and r8 are left as the callees leave them */
Next battle_waitHitOrTimeoutUpdate(void) {
    u32 saved_aux = R4;
    u32 return_address = LR;
    wait_hit_or_timeout(G(BattleObject, R5));
    R4 = saved_aux;
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnGuardObject_80D1BF4 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum { GUARD_OBJECT_TYPE3_INDEX = 0x6B };

/* Spawn the type-3 guard object from `parent`, linked to `relatedObject`. The new
 * object copies the parent's alliance, facing direction and panel position. */
SpawnChildResult_sub_80D1BF4 spawn_child_object_sub_80D1BF4(BattleObject *relatedObject, u32 param, u32 spawnY,
                                                            u32 spawnZ, u32 spawnParams, BattleObject *parent) {
    SpawnedBattleObject spawned = spawn_type3(GUARD_OBJECT_TYPE3_INDEX, param, spawnY, spawnZ, spawnParams);

    BattleObject *child = spawned.object;
    /* stays as the spawn left it when there is no new object */
    u32 leftover = spawned.z_or_pool_end;

    if (child != NULL) {
        child->RelatedObject1Ptr = relatedObject;
        child->Param1 = param;
        child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        leftover = parent->PanelXY;
        child->PanelXY = leftover;
    }
    return (SpawnChildResult_sub_80D1BF4){(uintptr_t)relatedObject, param, leftover, (uintptr_t)parent};
}

/* battleObject_spawnGuardObject_80D1BF4(r0 = related object, r1 = param, r2, r3, r4, r5 = parent) -> r1, r2, r3, r5 */
Next battleObject_spawnGuardObject_80D1BF4(void) {
    SpawnChildResult_sub_80D1BF4 result =
        spawn_child_object_sub_80D1BF4(G(BattleObject, R0), R1, R2, R3, R4, G(BattleObject, R5));
    R1 = result.relatedObject;
    R2 = result.param;
    R3 = result.next_spawn_z;
    R5 = result.parent;
    RETURN_TO_CALLER();
}
