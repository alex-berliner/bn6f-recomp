/*
 * battle/objects/groundman_attacks.c
 * Attack objects of GroundMan, used by the enemy and by the chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x7e_80D5028 ── */
/* the handlers of off_80D5044 (typed functions, called directly) */
void setup_blind_effect_object(BattleObject *obj);
void update_linked_collision(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
RenderBlindResult render_blind_for_object(BattleObject *obj_addr);
void step_paused_sprite(BattleObject *obj);

/* Per-frame update of a type-0x7E battle object: run its current state
 * (init, active or destroy), then apply blind rendering and update its sprite.
 * Returns the object as the blind rendering step hands it back. */
static BattleObject *update_object_type_7e(BattleObject *obj) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        setup_blind_effect_object(obj);
        break;
    case CUR_STATE_UPDATE:
        update_linked_collision(obj);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default: /* out of domain: not an entry of the handler table */
        break;
    }

    RenderBlindResult blind = render_blind_for_object(obj);
    step_paused_sprite(blind.object);
    return blind.object;
}

/* t3_0x7e_80D5028(r5 = battle object) -> r5 */
Next t3_0x7e_80D5028(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    R5 = (u32)(uintptr_t)update_object_type_7e(G(BattleObject, R5));
    R6 = saved_r6;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_setupBlindEffectObject_80D5050 ── */
/* The blind effect's sprite, animation and collision settings */
enum {
    BLIND_SPRITE_LOAD_FLAGS = 0x80,
    BLIND_SPRITE_CATEGORY = 0x10,
    BLIND_SPRITE_ID = 0x4E, /* sprite: blind effect */
    BLIND_ANIM_ID = 0xF,    /* animation: blind effect */
    BLIND_SPRITE_PALETTE = 0,
    BLIND_SELF_COLLISION_TYPE = 0x13,
    BLIND_TARGET_COLLISION_TYPE = 0x14,
    BLIND_HIT_MODIFIER = 3,
    BLIND_HIT_EFFECT = 0xFF,
};

void set_coordinates_from_panels(BattleObject *battleObject);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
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
void clear_extra_self_ref(BattleObject *object_addr);
UnscalableResult release_battle_object_memory(BattleObject *obj);

/* Clear the object's self-reference and free its battle object slot */
static void free_battle_object_sub_80D5050(BattleObject *obj) {
    clear_extra_self_ref(obj);
    release_battle_object_memory(obj);
}

/* Set up a newly spawned blind effect object: place it on its panel, load its sprite and
 * give it collision. If no collision slot is available, the object is freed instead. */
void setup_blind_effect_object(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    set_coordinates_from_panels(obj);

    /* Zero the height, then nudge both Y and Z back by one pixel */
    obj->Z16 = 0;
    obj->Y16--;
    obj->Z16--;

    /* Load the sprite and start its animation */
    load_object_sprite_sprite_load(BLIND_SPRITE_LOAD_FLAGS, BLIND_SPRITE_CATEGORY, BLIND_SPRITE_ID, header);
    set_sprite_no_shadow(header);
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    obj->CurAnim = BLIND_ANIM_ID;
    obj->CurAnimCopy = BLIND_ANIM_ID;
    set_sprite_animation_sprite_setAnimation(header, BLIND_ANIM_ID);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(BLIND_SPRITE_PALETTE, header);
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);

    /* Give the object a collision slot; if none is free, free the object instead */
    CollisionData *collision_slot = create_collision_data(obj).data;
    if (collision_slot == NULL) {
        free_battle_object_sub_80D5050(obj);
        return;
    }

    setup_collision_data(collision_slot, obj, obj, BLIND_SELF_COLLISION_TYPE, BLIND_TARGET_COLLISION_TYPE,
                         BLIND_HIT_MODIFIER);
    set_collision_hit_effect(obj, BLIND_HIT_EFFECT);
    present_collision_data(obj);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battleObject_setupBlindEffectObject_80D5050: sets up a blind effect battle object. The object address
 * stays as it was. */
Next battleObject_setupBlindEffectObject_80D5050(void) {
    u32 saved_r4 = R4;
    u32 return_address = LR;
    setup_blind_effect_object(G(BattleObject, R5));
    R4 = saved_r4;
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── t3_0x7e_updateCollisionWhileRelatedInAction0B_80D50C6 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 present_collision_data(BattleObject *battle_object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
void clear_extra_self_ref(BattleObject *object_addr);

enum {
    /* Action of the related object during which this object's collision stays live. */
    RELATED_ACTION_KEEP_COLLISION = 0xB,
};

/* Per-frame collision upkeep for a battle object.
 * While the battle is running, the object's phase is not yet initialized and its
 * related object is in the expected action, the collision data is presented for
 * this frame. Otherwise the collision region is cleared and the object is set to
 * be destroyed. */
void update_linked_collision(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if (check_battle_over().result == 0 && object->PhaseInitialized == 0) {
        BattleObject *related = object->RelatedObject1Ptr;

        if (related->CurAction == RELATED_ACTION_KEEP_COLLISION) {
            present_collision_data(object);
            return;
        }
    }

    clear_collision_region_object_clearCollisionRegion(object);
    clear_extra_self_ref(object);
    object->CurState = CUR_STATE_DESTROY;
}

/* t3_0x7e_updateCollisionWhileRelatedInAction0B_80D50C6(r5 = battle object) */
Next t3_0x7e_updateCollisionWhileRelatedInAction0B_80D50C6(void) {
    u32 saved_r4 = R4;
    u32 saved_r6 = R6;
    update_linked_collision(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── ai_spawnPatternAttackEntity_80D50FC ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    PATTERN_ATTACK_OBJECT_INDEX = 0x7E, /* type-3 object spawned for a pattern attack */
};

/* Spawn the pattern attack's type-3 object as a child of `parent` at the given panel,
 * taking the parent's alliance and facing. The new object is also written to
 * `ownerSlot`. Nothing is set up if the spawn fails.
 * Returns `parent`. */
BattleObject *spawn_child_object_80D50FC(u32 panelX, u32 panelY, u32 element, u32 spawnZ, u32 spawnParams,
                                         BattleObject *parent, u32 damage, BattleObject **ownerSlot) {
    SpawnedBattleObject spawned = spawn_type3(PATTERN_ATTACK_OBJECT_INDEX, panelY, element, spawnZ, spawnParams);
    BattleObject *child = spawned.object;

    if (child != NULL) {
        child->PanelX = panelX;
        child->PanelY = panelY;
        child->Element = element;
        child->RelatedObject1Ptr = parent;
        child->DamageAndStaminaDamageCounterDisabler = damage;
        child->ExtraWord60 = (uintptr_t)ownerSlot;
        *ownerSlot = child;
        child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
        child->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    }
    return parent;
}

/* ai_spawnPatternAttackEntity_80D50FC(r0 = panel X, r1 = panel Y, r2 = element, r3, r4 = spawn arguments,
 *             r5 = parent object, r6 = damage, r7 = slot for the child pointer) -> r5 = parent */
Next ai_spawnPatternAttackEntity_80D50FC(void) {
    R5 = (u32)(uintptr_t)spawn_child_object_80D50FC(R0, R1, R2, R3, R4, G(BattleObject, R5), R6, G(BattleObject *, R7));
    RETURN_TO_CALLER();
}

/* ── battle_clearExtraSelfRef ── */
/* Clear the reference to this object held in the word its ExtraVars field points to.
 * The word is left alone if it refers to something else. */
void clear_extra_self_ref(BattleObject *object) {
    BattleObject **ref = (BattleObject **)object->ExtraBytes60;

    if (*ref == object) {
        *ref = NULL;
    }
}

/* battle_clearExtraSelfRef(r5 = battle object) */
Next battle_clearExtraSelfRef(void) {
    clear_extra_self_ref(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t3_0x7f_80D5138 ── */
RenderBlindResult render_blind_for_object(BattleObject *obj_addr);
void step_paused_sprite(BattleObject *obj);
void init_sideways_mover(BattleObject *object);
void linger_during_owner_deletion(u32 *collision_flags, u32 caller_value, BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);

/* CurState is a byte offset into the table of state handlers. */
enum {
    STATE_LINGER = 4,
};

/* Per-frame update of a sideways mover object: run the handler for its current
 * state (init, linger while the owner is being deleted, destroy), then apply
 * blindness rendering and advance its sprite while paused.
 * The linger handler reads the collision flags through their pointer when it
 * needs them, so they must be the live value, not a copy.
 * Returns the object as the blindness rendering hands it back. */
static BattleObject *update_sideways_mover(BattleObject *object, u32 *collision_flags, u32 linger_argument) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_sideways_mover(object);
        break;
    case CUR_STATE_UPDATE:
        /* the linger handler receives its own table entry as the initial collision flags */
        *collision_flags = off_80D5154[STATE_LINGER / sizeof(*off_80D5154)];
        linger_during_owner_deletion(collision_flags, linger_argument, object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* no other state exists */
        break;
    }

    RenderBlindResult blind = render_blind_for_object(object);
    step_paused_sprite(blind.object);
    return blind.object;
}

/* t3_0x7f_80D5138(r5 = battle object) -> r5 */
Next t3_0x7f_80D5138(void) {
    R5 = (u32)(uintptr_t)update_sideways_mover(G(BattleObject, R5), &R1, R4);
    RETURN_TO_CALLER();
}

/* ── e_initSidewaysMover ── */
void set_coordinates_from_panels(BattleObject *battleObject);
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
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);
FrontDirection front_direction_of(BattleObject *obj);
void spawn_elemental_collision_region(u32 panel_x, u32 panel_y, BattleObject *object_addr, BattleObject *object);
u32 clear_extra_vars_self_ref(BattleObject *object_addr);
UnscalableResult release_battle_object_memory(BattleObject *obj);

enum {
    SIDEWAYS_MOVER_Z = 0x14,
    SIDEWAYS_MOVER_ANIM = 0x17,
    SIDEWAYS_MOVER_SPEED = 0x49000, /* X velocity per unit of front direction */
    SIDEWAYS_MOVER_HP = 0xFF,
    SIDEWAYS_MOVER_HIT_EFFECT = 0xA,
    SIDEWAYS_MOVER_SPRITE_LOAD_FLAGS = 0x80,
    SIDEWAYS_MOVER_SPRITE_CATEGORY = 8,
    SIDEWAYS_MOVER_SPRITE_INDEX = 9,
    SIDEWAYS_MOVER_COLLISION_SELF_FLAGS = 0x29,
    SIDEWAYS_MOVER_COLLISION_TARGET_FLAGS = 0x14,
    SIDEWAYS_MOVER_COLLISION_KIND = 3,
};

/* Set up a mover object: its sprite, its collision data, and a sideways velocity
 * in the direction it faces. If no collision data can be allocated, the object
 * is freed instead. */
void init_sideways_mover(BattleObject *object) {
    set_coordinates_from_panels(object);
    object->Z16 = SIDEWAYS_MOVER_Z;

    /* Sprite setup */
    load_object_sprite_sprite_load(SIDEWAYS_MOVER_SPRITE_LOAD_FLAGS, SIDEWAYS_MOVER_SPRITE_CATEGORY,
                                   SIDEWAYS_MOVER_SPRITE_INDEX, (ObjectHeader *)object);
    set_sprite_shadow_flags((ObjectHeader *)object);
    object->Flags |= OBJECT_FLAG_VISIBLE;
    object->CurAnim = SIDEWAYS_MOVER_ANIM;
    object->CurAnimCopy = SIDEWAYS_MOVER_ANIM;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, SIDEWAYS_MOVER_ANIM);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    set_sprite_palette(0, (ObjectHeader *)object);
    u32 flip = read_object_flip(object).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)object);

    CollisionData *collision = create_collision_data(object).data;
    if (collision == NULL) {
        clear_extra_vars_self_ref(object);
        release_battle_object_memory(object);
        return;
    }

    /* Collision setup */
    setup_collision_data(collision, object, object, SIDEWAYS_MOVER_COLLISION_SELF_FLAGS,
                         SIDEWAYS_MOVER_COLLISION_TARGET_FLAGS, SIDEWAYS_MOVER_COLLISION_KIND);
    set_collision_hit_effect(object, SIDEWAYS_MOVER_HIT_EFFECT);
    clear_collision_region_object_clearCollisionRegion(object);
    present_collision_data(object);

    /* Movement and health */
    u32 direction = front_direction_of(object).facing_multiplier;
    object->XVelocity = direction * SIDEWAYS_MOVER_SPEED;
    object->HP = SIDEWAYS_MOVER_HP;
    object->MaxHP = SIDEWAYS_MOVER_HP;

    spawn_elemental_collision_region(object->PanelX, object->PanelY, object, object);

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* e_initSidewaysMover(r5 = object, r8 = collision presentation context) -> r5, r8 */
Next e_initSidewaysMover(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    init_sideways_mover(G(BattleObject, object));
    R4 = saved_r4;
    R5 = object;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── object_lingerDuringOwnerDeletion ── */
CollisionRemoval take_collision_off_panels(CollisionData *collision, u32 entry_table_value);
CollisionEffectOutcome try_spawn_collision_effect(BattleObject *object, u32 *mask_or_list_out, u32 *slot_mask_out,
                                                  u32 *data_or_z_out);
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 clear_extra_vars_self_ref(BattleObject *object);
u32 sub_80D5240_update(u32 r2, u32 r3, u32 saved_r4, BattleObject *object);
u32 move_by_x_velocity_and_cull(BattleObject *object);

enum {
    /* CurAction is a byte offset into the handler table */
    ACTION_SPAWN_HIT_AND_COUNT_DOWN = 0,
    ACTION_MOVE_BY_X_VELOCITY = 4,
    /* the battle flag mask that the time stop query leaves behind */
    TIME_STOP_FLAG_MASK_object_lingerDuringOwnerDeletion = 4
};

/* Keep an attack object alive while its owner is in the deletion action (0xB).
 * It is destroyed once the battle ends, its phase has been initialized, or the owner
 * leaves that action. Time stop freezes its movement but it is still presented.
 * The hit spawning action takes the value that the two collision calls leave behind.
 * collision_flags is the working value that the action may overwrite before the
 * object is presented. */
void linger_during_owner_deletion(u32 *collision_flags, u32 caller_value, BattleObject *object) {
    u32 effect_mask, effect_z;
    u32 spawn_y = take_collision_off_panels(object->CollisionDataPtr, 0).mask;
    try_spawn_collision_effect(object, &effect_mask, &spawn_y, &effect_z);

    BattleOverResult battle = check_battle_over();

    if (battle.result == 0 && object->PhaseInitialized == 0) {
        BattleObject *owner = object->RelatedObject1Ptr;

        if (owner->CurAction == CUR_ACTION_FOLLOW_OWNER) {
            u32 time_stopped = battle_time_stop_flag();
            *collision_flags = TIME_STOP_FLAG_MASK_object_lingerDuringOwnerDeletion;

            if (!time_stopped) {
                switch (object->CurAction) {
                case ACTION_SPAWN_HIT_AND_COUNT_DOWN:
                    /* the handler's address stands as the flags unless the handler changes them */
                    *collision_flags = off_80D5230[ACTION_SPAWN_HIT_AND_COUNT_DOWN];
                    sub_80D5240_update(spawn_y, (uintptr_t)battle.battleState, caller_value, object);
                    break;
                case ACTION_MOVE_BY_X_VELOCITY:
                    *collision_flags = move_by_x_velocity_and_cull(object);
                    break;
                default: /* no such action in the table */
                    break;
                }
            }

            present_collision_data(object);
            return;
        }
    }

    clear_collision_region_object_clearCollisionRegion(object);
    clear_extra_vars_self_ref(object);
    object->CurState = CUR_STATE_DESTROY;
}

Next object_lingerDuringOwnerDeletion(void) {
    u32 saved_r4 = R4;
    linger_during_owner_deletion(&R1, R4, G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── object_spawnLinkedHitThenCountdown_80D5240 ── */
/* callees */
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
SpawnResult_sub_80D4C0A spawn_attack_child(AIAttackVars *attack_vars, u32 element_mask, u32 pos_y, u32 pos_z,
                                           u32 spawn_params, BattleObject *parent);

enum { HIT_COLLISION_REGION = 1, HIT_ELEMENT_MASK = 0xFF, HIT_SPAWN_PARAMS = 1, AFTER_COUNTDOWN_ANIM = 0x18 };

/* Phase 0 sets the collision region, spawns the linked hit object and starts the timer; later calls
 * count the timer down and, once it expires, set the wait-for-animation action with a new animation.
 * The spawn position is only forwarded to the hit object.
 * Returns the spawn's result; on the countdown path it holds the object and the passed-in leftover value. */
static SpawnResult_sub_80D4C0A spawn_hit_then_countdown(u32 pos_y, u32 pos_z, u32 action_handler,
                                                        BattleObject *object) {
    SpawnResult_sub_80D4C0A result = {0, action_handler, 0, object, 0};

    if (object->CurPhase == 0) {
        object->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        set_collision_region_object_setCollisionRegion(object, HIT_COLLISION_REGION);

        /* the attack variables start at the object's state bytes */
        result = spawn_attack_child((AIAttackVars *)&object->CurState, HIT_ELEMENT_MASK, pos_y, pos_z, HIT_SPAWN_PARAMS,
                                    object);

        /* the spawn hands the parent back, which is used as the object from here on */
        result.parent->Timer = result.parent->Param2 + 1;
        return result;
    }

    s32 timer = object->Timer - 1;
    object->Timer = timer;
    if (timer <= 0) {
        object->CurAnim = AFTER_COUNTDOWN_ANIM;
        object->CurAction = CUR_ACTION_WAIT_ANIM;
        object->CurPhase = 0;
    }
    return result;
}

/* Runs one step of the spawn-then-countdown sequence. Returns saved_value unchanged. */
u32 sub_80D5240_update(u32 pos_y, u32 pos_z, u32 saved_value, BattleObject *object) {
    spawn_hit_then_countdown(pos_y, pos_z, 0, object);
    return saved_value;
}

Next object_spawnLinkedHitThenCountdown_80D5240(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    SpawnResult_sub_80D4C0A result = spawn_hit_then_countdown(R2, R3, R1, G(BattleObject, R5));
    R1 = result.attack_address_or_hit_flag;
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── object_moveByXVelocityAndCull ── */
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
u32 clear_extra_vars_self_ref(BattleObject *object);

/* Move the object by its X velocity, refresh its panel and collision data, and
 * destroy it once it has left the field. Returns the second value left by the
 * last of the panel check, region setup or teardown. */
u32 move_by_x_velocity_and_cull(BattleObject *object) {
    u8 oldPanelX = object->PanelX;

    object->XCoord += object->XVelocity;
    set_panels_from_object(object);
    update_collision_panels_object_updateCollisionPanels(object);

    /* something was hit: drop the current collision region */
    if (object->CollisionDataPtr->FlagsFromCollision != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
    }

    call_object_isValidPanel_result_object_isCurrentPanelValid panelCheck = check_current_panel(object);
    if (panelCheck.resultX != 0) {
        /* entered a new panel: set up the collision region again */
        if (object->PanelX != oldPanelX) {
            return set_collision_region_object_setCollisionRegion(object, 1);
        }
        return panelCheck.resultY;
    }

    /* off the field: remove the object */
    clear_collision_region_object_clearCollisionRegion(object);
    u32 teardownResult = clear_extra_vars_self_ref(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return teardownResult;
}

/* object_moveByXVelocityAndCull(r5 = battle object) -> r1 */
Next object_moveByXVelocityAndCull(void) {
    u32 saved_r4 = R4, saved_r6 = R6, return_addr = LR;
    R1 = move_by_x_velocity_and_cull(G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_spawnType3FromSourceObject ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SOURCE_SPAWNED_OBJECT_INDEX = 0x7F, /* type-3 object spawned for a source object */
};

/* Spawn type-3 object 0x7F on behalf of a source battle object, giving it the
 * panel, element, damage word and facing it needs. The new object's address is
 * also written to *ownerSlot. Does nothing more if no object slot is free. */
void spawn_type3_from_source(u32 panelX, u32 panelY, u32 element, u32 extraParam, u32 spawnParams, BattleObject *source,
                             u32 damage, u32 *ownerSlot) {
    /* the spawner takes panel Y, element and the extra parameter as its coordinates */
    SpawnedBattleObject spawned = spawn_type3(SOURCE_SPAWNED_OBJECT_INDEX, panelY, element, extraParam, spawnParams);

    if (spawned.object == NULL) {
        return;
    }

    BattleObject *object = spawned.object;

    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    object->RelatedObject1Ptr = source;
    object->DamageAndStaminaDamageCounterDisabler = damage;
    object->ExtraWord60 = (uintptr_t)ownerSlot;
    *ownerSlot = (uintptr_t)spawned.object;
    object->AllianceAndDirectionFlip = source->AllianceAndDirectionFlip;
    object->ExtraWord64 = extraParam;
    object->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
}

/* battle_spawnType3FromSourceObject(r0 = panel X, r1 = panel Y, r2 = element,
 * r3 = extra parameter, r4 = spawner argument, r5 = source object,
 * r6 = damage word, r7 = owner's object slot) */
Next battle_spawnType3FromSourceObject(void) {
    u32 extraParam = R3;
    BattleObject *source = G(BattleObject, R5);
    spawn_type3_from_source(R0, R1, R2, extraParam, R4, source, R6, G(u32, R7));
    R3 = extraParam;
    R5 = (u32)(uintptr_t)source;
    RETURN_TO_CALLER();
}

/* ── object_spawnRegionIfPanelFlagged_80D52FA ── */
/*
 * object_spawnRegionIfPanelFlagged_80D52FA: Proposed name: object_spawnRegionIfPanelFlagged_80D52FA. Looks up
 * the panel in front of the object, using its facing direction plus the offset at 0x12 and the row at 0x13. If
 * that panel's status flags include the bit mask chosen from a two-entry table by the byte at 0x16, it spawns
 * an elemental collision region.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080D52FA-080D532C
 * THUMB, bn6f asm31.s:68646). Contract: inputs r5 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is object_spawnRegionIfPanelFlagged_80D52FA_typed) */
static Next L_object_spawnRegionIfPanelFlagged_80D52FA(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R1 = r1;                                                                                                       \
        R2 = r2;                                                                                                       \
        cpu.nz = nz;                                                                                                   \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        r2 = R2;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
        nz = cpu.nz;                                                                                                   \
        c = cpu.c;                                                                                                     \
        v = cpu.v;                                                                                                     \
    } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 080D52FA: push {lr} */
    {
        u32 a = SP - 4;
        SP = a;
        ST32(a, lr);
    }
    /* 080D52FC: bl object_getFrontDirection // () -> int */
    {
        SYNC_SNAP(R2, R5) LR = (u32)0x80D5300 | 1u;
        CALL_DIRECT(object_getFrontDirection);
        SYNC_CHECK(0x80D5300, R2, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80D5300);
    }
    /* 080D5300: ldrb r1, [r5,#0x12] */
    r1 = LD8(r5 + 0x12);
    /* 080D5302: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 080D5304: ldrb r1, [r5,#0x13] */
    r1 = LD8(r5 + 0x13);
    /* 080D5306: push {r0,r1} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r0);
        ST32(a + 4, r1);
    }
    /* 080D5308: bl object_getPanelParameters */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5) LR = (u32)0x80D530C | 1u;
        CALL_LEAF(object_getPanelParameters, 0x80D530C);
        SYNC_CHECK(0x80D530C, R5);
        r0 = R0;
        lr = LR;
        RET_ASSERT(0x80D530C);
    }
    /* 080D530C: ldrb r1, [r5,#0x16] */
    r1 = LD8(r5 + 0x16);
    /* 080D530E: lsl r1, r1, #2 */
    r1 = (r1 << 2);
    /* 080D5310: ldr r2, off_80D5320 // =byte_80D5324 */
    r2 = A_byte_80D5324;
    /* 080D5312: ldr r1, [r2,r1] */
    r1 = LD32(r2 + r1);
    /* 080D5314: tst r0, r1 */
    nz = r0 & r1;
    /* 080D5316: pop {r0,r1} */
    {
        u32 a = SP;
        r0 = LD32(a);
        r1 = LD32(a + 4);
        SP = a + 8;
    }
    /* 080D5318: beq locret_80D531E */
    if (COND_EQ) {
        goto L_080D531E;
    }
    /* 080D531A: bl e_spawnElementalCollisionRegion */
    {
        R0 = r0;
        R1 = r1;
        SYNC_SNAP(R5) LR = (u32)0x80D531E | 1u;
        CALL_LEAF(e_spawnElementalCollisionRegion, 0x80D531E);
        SYNC_CHECK(0x80D531E, R5);
        lr = LR;
        RET_ASSERT(0x80D531E);
    }
L_080D531E:;
    /* 080D531E: pop {pc} */
    {
        u32 a = SP;
        u32 t = LD32(a);
        SP = a + 4;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void object_spawnRegionIfPanelFlagged_80D52FA_typed(u32 a5) {
    R5 = a5;
    u32 return_address = LR;
    run(L_object_spawnRegionIfPanelFlagged_80D52FA);
    LR = return_address;
}

/*
 * object_spawnRegionIfPanelFlagged_80D52FA(r5 = a5) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next object_spawnRegionIfPanelFlagged_80D52FA(void) {
    object_spawnRegionIfPanelFlagged_80D52FA_typed(R5);
    return DONE;
}

/* ── e_spawnElementalCollisionRegion ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 new_object;
    u32 spawn_flags;
    u32 spawn_value;
    u32 spawn_extra;
    bool carry;
    bool overflow;
} call_object_spawnCollisionRegion_result_e_spawnElementalCollisionRegion;
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_r3, u32 spawn_r4,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);
/* generated wrapper: object_spawnCollisionRegion calls its typed function spawn_collision_region_impl directly (C values, no guest registers) */
static inline call_object_spawnCollisionRegion_result_e_spawnElementalCollisionRegion
call_object_spawnCollisionRegion_e_spawnElementalCollisionRegion(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4,
                                                                 BattleObject *r5, u32 r6, u32 r7) {
    CollisionRegionResult region = spawn_collision_region_impl(r0, r1, r2, r3, r4, r5, r6, r7);
    return (call_object_spawnCollisionRegion_result_e_spawnElementalCollisionRegion){
        region.panel_x,     region.panel_y, region.element, (u32)(uintptr_t)region.template_object,
        region.flag_b != 0, false};
}

/* Fixed settings word handed to object_spawnCollisionRegion in r4. */
#define ELEMENTAL_REGION_PARAMS 0x605FF01

/* Spawn a collision region at the given panel that carries the element of the
 * battle object creating it. The last three arguments of the spawn call are zero.
 * object_addr is the guest address of the object, passed on to the spawn call;
 * object is the same object, read for its element. */
void spawn_elemental_collision_region(u32 panel_x, u32 panel_y, BattleObject *object_addr, BattleObject *object) {
    u32 element = object->Element;

    call_object_spawnCollisionRegion_e_spawnElementalCollisionRegion(panel_x, panel_y, element, 0,
                                                                     ELEMENTAL_REGION_PARAMS, object_addr, 0, 0);
}

/* e_spawnElementalCollisionRegion(r0 = panel X, r1 = panel Y, r5 = battle object) */
Next e_spawnElementalCollisionRegion(void) {
    /* The spawn call takes arguments in r4, r6 and r7, which the caller expects back. */
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    spawn_elemental_collision_region(R0, R1, G(BattleObject, R5), G(BattleObject, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── e_clearExtraVarsSelfRef ── */
/* If the first word of the object's extra vars still refers back to the object
 * itself, clear that reference. Returns the extra vars address. */
u32 clear_extra_vars_self_ref(BattleObject *object) {
    u32 *extra_vars = object->ExtraWords60;

    if (*extra_vars == object) {
        *extra_vars = 0;
    }

    return (uintptr_t)extra_vars;
}

/* e_clearExtraVarsSelfRef(r5 = battle object) -> r1 = its extra vars */
Next e_clearExtraVarsSelfRef(void) {
    R1 = clear_extra_vars_self_ref(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t3_0x80_80D535C ── */
/* the handlers of off_80D5380 (typed functions, called directly) */
void init_airborne_object(BattleObject *object);
void update_collision_object_sub_80D53F4(BattleObject *object, const DebrisVelocity *debris_velocities);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
/* the sprite updates */
void step_paused_sprite(BattleObject *obj);
SpriteTimestopOutcome advance_sprite_timestop(ObjectHeader *objectAddr, const ObjectHeader *header, BattleObject *obj,
                                              u32 palette_record, u32 last_value, bool carry, bool overflow);

/* Per-frame update of a battle object: run its state logic (init, update or destroy),
 * then advance its sprite. A zero Param2 selects the sprite update that keeps running
 * while the object is paused, otherwise the one that respects time stop. */
static void update_battle_object_t3_0x80_80D535C(BattleObject *obj) {
    switch (obj->CurState) {
    case CUR_STATE_INITIALIZE:
        init_airborne_object(obj);
        break;
    case CUR_STATE_UPDATE:
        update_collision_object_sub_80D53F4(obj, byte_80D5550);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(obj);
        break;
    default: /* out of domain: not an entry of the handler table */
        break;
    }

    /* The sprite updates' leftover values and flags are not used by this function's callers. */
    if (obj->Param2 == 0) {
        step_paused_sprite(obj);
    } else {
        advance_sprite_timestop((ObjectHeader *)obj, (ObjectHeader *)obj, obj, 0, 0, false, false);
    }
}

/* t3_0x80_80D535C(r5 = battle object) -> r5 = the same object */
Next t3_0x80_80D535C(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6;
    update_battle_object_t3_0x80_80D535C(G(BattleObject, R5));
    R5 = object;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteAndCollision_80D538C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject_addr);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_sub_80D538C(BattleObject *battleObject_addr) {
    set_coordinates_from_panels(battleObject_addr);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline void call_sprite_load_sub_80D538C(u32 flags2, u32 category, u32 index, ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sub_80D538C(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_80D538C(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_sub_80D538C(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sub_80D538C(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_sub_80D538C(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline void call_sprite_setFlip_sub_80D538C(u32 flipMode, u32 object) {
    set_sprite_flip_sprite_setFlip(flipMode, object);
}

CollisionAlloc create_collision_data(BattleObject *object);
/* generated wrapper: object_createCollisionData calls its typed function create_collision_data directly (C values, no guest registers) */
static inline CollisionData *call_object_createCollisionData_sub_80D538C(BattleObject *object) {
    return create_collision_data(object).data;
}

UnscalableResult release_battle_object_memory(BattleObject *obj);
/* generated wrapper: object_freeMemory calls its typed function release_battle_object_memory directly (C values, no guest registers) */
static inline void call_object_freeMemory_sub_80D538C(BattleObject *obj) {
    release_battle_object_memory(obj);
}

CollisionSetupResult setup_collision_data(CollisionData *out_ptr, BattleObject *parent_addr, BattleObject *parent_ptr,
                                          u32 table_self, u32 table_target, u32 hit_modifier);
/* generated wrapper: object_setupCollisionData calls its typed function setup_collision_data directly (C values, no guest registers) */
static inline void call_object_setupCollisionData_sub_80D538C(CollisionData *r0, u32 table_self, u32 table_target,
                                                              u32 hit_modifier, BattleObject *r5) {
    setup_collision_data(r0, r5, r5, table_self, table_target, hit_modifier);
}

u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
/* generated wrapper: object_setCollisionHitEffect calls its typed function set_collision_hit_effect directly (C values, no guest registers) */
static inline void call_object_setCollisionHitEffect_sub_80D538C(u32 hit_effect, BattleObject *battle_object) {
    set_collision_hit_effect(battle_object, (u8)hit_effect);
}

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_clearCollisionRegion_sub_80D538C(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
    return 0;
}

u32 present_collision_data(BattleObject *battle_object);

enum {
    AIRBORNE_START_Z = 0xA00000, /* height above the floor at spawn */
    AIRBORNE_SPRITE_LOAD_FLAGS = 0x80,
    AIRBORNE_SPRITE_CATEGORY = 0x10,
    AIRBORNE_SPRITE_INDEX = 5,
    AIRBORNE_SELF_COLLISION_TYPE = 0x15,
    AIRBORNE_TARGET_COLLISION_TYPE = 5,
    AIRBORNE_HIT_MODIFIER = 3,
    AIRBORNE_HIT_EFFECT = 0xA
};

/* Initialise state of a battle object: place it on its panel high above the floor,
 * load its sprite and set up its collision. The object frees itself if no
 * collision data slot is available; otherwise it moves on to the update state. */
void init_airborne_object(BattleObject *object) {
    call_object_setCoordinatesFromPanels_sub_80D538C(object);
    object->ZCoord = AIRBORNE_START_Z;

    /* load the sprite (no shadow), mark it visible and start animation 0 */
    call_sprite_load_sub_80D538C(AIRBORNE_SPRITE_LOAD_FLAGS, AIRBORNE_SPRITE_CATEGORY, AIRBORNE_SPRITE_INDEX,
                                 (ObjectHeader *)object);
    call_sprite_noShadow_sub_80D538C((ObjectHeader *)object);
    object->Flags = object->Flags | OBJECT_FLAG_VISIBLE;
    object->CurAnim = 0;
    object->CurAnimCopy = 0;
    call_sprite_setAnimation_sub_80D538C(0, (ObjectHeader *)object);
    call_sprite_loadAnimationData_sub_80D538C((ObjectHeader *)object);
    call_sprite_setPalette_sub_80D538C(0, (ObjectHeader *)object);
    call_sprite_setFlip_sub_80D538C(call_object_getFlip_sub_80D538C(object), (uintptr_t)object);

    CollisionData *collisionData = call_object_createCollisionData_sub_80D538C(object);
    if (collisionData == 0) {
        call_object_freeMemory_sub_80D538C(object);
        return;
    }

    call_object_setupCollisionData_sub_80D538C(collisionData, AIRBORNE_SELF_COLLISION_TYPE,
                                               AIRBORNE_TARGET_COLLISION_TYPE, AIRBORNE_HIT_MODIFIER, object);
    call_object_setCollisionHitEffect_sub_80D538C(AIRBORNE_HIT_EFFECT, object);
    call_object_clearCollisionRegion_sub_80D538C(object);
    present_collision_data(object);

    /* also resets the action, phase and phase-initialized bytes */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battleObject_initSpriteAndCollision_80D538C(r5 = battle object) */
Next battleObject_initSpriteAndCollision_80D538C(void) {
    u32 saved_r4 = R4;
    init_airborne_object(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateWorkingState_80D53F4 ── */
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 spawn_debris_burst(BattleObject *object, const DebrisVelocity *velocities);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 update_panel_highlight(BattleObject *obj, u32 result_value);
u32 fall_to_ground(BattleObject *obj, BattleObject *obj_addr);
void shatter_battle_object(BattleObject *object);

enum {
    /* CurAction values: byte offsets into the handler table off_80D543C */
    ACTION_PANEL_HIGHLIGHT = 0,
    ACTION_FALL_TO_GROUND = 4,
    ACTION_SHATTER = 8,
};

/* Per-frame update of a battle object with collision: refresh its collision, run the current
 * action and present the collision again, or destroy the object if the battle-over check
 * returns nonzero. */
void update_collision_object_sub_80D53F4(BattleObject *object, const DebrisVelocity *debris_velocities) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if (check_battle_over().result != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    /* Burst into debris if anything has collided with the object. */
    CollisionData *collision = object->CollisionDataPtr;
    if (collision->FlagsFromCollision != 0) {
        spawn_debris_burst(object, debris_velocities);
    }

    bool run_action = object->Param2 == 1;
    if (!run_action) {
        /* Otherwise the action is frozen during time stop. */
        run_action = battle_time_stop_flag() == 0;
    }

    if (run_action) {
        u32 action = object->CurAction;
        u32 handler = off_80D543C[action / sizeof(*off_80D543C)];
        switch (action) {
        case ACTION_PANEL_HIGHLIGHT:
            update_panel_highlight(object, handler);
            break;
        case ACTION_FALL_TO_GROUND:
            fall_to_ground(object, object);
            break;
        case ACTION_SHATTER:
            shatter_battle_object(object);
            break;
        default: /* past the end of the table: does not occur */
            break;
        }
    }

    present_collision_data(object);
}

Next battleObject_updateWorkingState_80D53F4(void) {
    u32 object = R5, saved_r4 = R4, saved_r6 = R6;
    update_collision_object_sub_80D53F4(G(BattleObject, R5), G(DebrisVelocity, A_byte_80D5550));
    R5 = object;
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_updatePanelHighlight ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline u32 call_object_highlightPanel_object_updatePanelHighlight(u32 panel, u32 arg1) {
    return highlight_panel(panel, arg1).highlighted;
}

/* Value of CurPhase once the highlight has been set up. */
#define PANEL_HIGHLIGHT_RUNNING 4
/* CurAction the object switches to when the highlight time runs out. */
#define PANEL_HIGHLIGHT_NEXT_ACTION 4
/* Bit of the blink counter that selects the unlit half of the blink: the highlight is re-asserted while it is clear. */
#define PANEL_BLINK_PHASE_BIT 4

/* Blink the highlight on the object's panel for Param1 frames, then move to the next action.
 * Returns the value the adapter passes back: the phase value on the setup frame, the result of
 * object_highlightPanel on lit frames, and result_value unchanged otherwise. */
u32 update_panel_highlight(BattleObject *obj, u32 result_value) {
    if (obj->CurPhase == 0) {
        /* First frame: start the countdown and reset the blink counter. */
        obj->CurPhase = PANEL_HIGHLIGHT_RUNNING;
        obj->Timer = obj->Param1;
        obj->Timer2 = 0;
        return PANEL_HIGHLIGHT_RUNNING;
    }

    u32 blink_counter = obj->Timer2 + 1;
    obj->Timer2 = blink_counter;

    /* The panel is lit for 4 frames, then unlit for 4. */
    if ((blink_counter & PANEL_BLINK_PHASE_BIT) == 0) {
        u32 panel_x = obj->PanelX;
        u32 panel_y = obj->PanelY;
        result_value = call_object_highlightPanel_object_updatePanelHighlight(panel_x, panel_y);
    }

    s32 frames_left = obj->Timer - 1;
    obj->Timer = frames_left;
    if (frames_left <= 0) {
        obj->CurAction = PANEL_HIGHLIGHT_NEXT_ACTION;
        /* Clears both CurPhase and PhaseInitialized. */
        obj->CurPhaseAndPhaseInitialized = 0;
    }
    return result_value;
}

/* Entry point: the battle object comes in from the caller; the result goes back to the caller. */
Next object_updatePanelHighlight(void) {
    R1 = update_panel_highlight(G(BattleObject, R5), R1);
    RETURN_TO_CALLER();
}

/* ── battle_stateFallToGround ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
/* generated wrapper: sprite_hasShadow calls its typed function set_sprite_shadow_flags directly (C values, no guest registers) */
static inline u32 call_sprite_hasShadow_battle_stateFallToGround(ObjectHeader *object) {
    return set_sprite_shadow_flags(object).mask;
}

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_setCollisionRegion_battle_stateFallToGround(u32 region, BattleObject *object) {
    return set_collision_region_object_setCollisionRegion(object, (u8)region);
}

/* Frames the object spends falling before it lands. */
#define FALL_FRAMES 0x19
/* Value subtracted from Z each frame while falling (the ROM word at 0x080D5574). */
#define FALL_Z_VELOCITY 0x65000

/* Battle object state: drop from the air to the ground.
 * Phase 0 turns on the shadow and sets the fall speed and timer. Later phases lower Z each
 * frame; when the timer runs out the object is put on the ground, gets collision region 1
 * and switches to action 8.
 * Returns the callee's leftover value while starting or landing, and the fall speed while
 * still in the air. */
u32 fall_to_ground(BattleObject *obj, BattleObject *obj_addr) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        u32 shadow_leftover = call_sprite_hasShadow_battle_stateFallToGround(((ObjectHeader *)obj_addr));
        obj->ZVelocity = FALL_Z_VELOCITY;
        obj->Timer = FALL_FRAMES;
        return shadow_leftover;
    }

    /* The height is a whole fixed-point word starting at Z. */
    u32 *height = (u32 *)&obj->Z;
    u32 z_velocity = obj->ZVelocity;
    *height -= z_velocity;

    s32 time_left = obj->Timer - 1;
    obj->Timer = time_left;
    if (time_left > 0) {
        return z_velocity;
    }

    /* Landed. */
    *height = 0;
    u32 collision_data = call_object_setCollisionRegion_battle_stateFallToGround(1, obj_addr);
    obj->CurAction = CUR_ACTION_DELAY_WAIT;
    obj->CurPhaseAndPhaseInitialized = 0;
    return collision_data;
}

/* battle_stateFallToGround(r5 = battle object) -> r1 */
Next battle_stateFallToGround(void) {
    R1 = fall_to_ground(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_breakPanelAndDestroy_80D54C0 ── */
u32 check_current_panel_solid(BattleObject *obj);
CrackPanelResult crack_panel_object_crackPanel(u32 x, u32 y);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
u32 spawn_debris_burst(BattleObject *object, const DebrisVelocity *velocities);
enum { SOUND_BATTLE_OBJECT_SHATTER = 0xD9 };

/* Shatter a battle object and mark it for destruction. On a solid panel it bursts into debris, and cracks the panel if
 * Param3 is set. The shatter sound plays unless Param4 is set. */
void shatter_battle_object(BattleObject *object) {
    if (check_current_panel_solid(object) != 0) {
        spawn_debris_burst(object, byte_80D5550);
        if (object->Param3 != 0) {
            crack_panel_object_crackPanel(object->PanelX, object->PanelY);
        }
    }
    if (object->Param4 == 0) {
        play_sound_effect(SOUND_BATTLE_OBJECT_SHATTER, 0);
    }
    clear_collision_region_object_clearCollisionRegion(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

/* battleObject_breakPanelAndDestroy_80D54C0(r5 = battle object) */
Next battleObject_breakPanelAndDestroy_80D54C0(void) {
    shatter_battle_object(G(BattleObject, R5));
    R1 = 0; /* clearing the collision region leaves it */
    RETURN_TO_CALLER();
}

/* ── object_spawnAttackObject ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

#define ATTACK_OBJECT_INDEX 0x80 /* object index of the attack object */

/* Spawn an attack object belonging to `parent` at (panelX, panelY).
 * arg3 and arg4 are passed straight on to the type 3 spawn. The damage word is
 * the one the caller of this function holds. */
AttackSpawnResult_object_spawnAttackObject spawn_attack_object_object_spawnAttackObject(u32 panelX, u32 panelY,
                                                                                        u32 element, u32 arg3, u32 arg4,
                                                                                        BattleObject *parent,
                                                                                        u32 damage) {
    SpawnedBattleObject spawned = spawn_type3(ATTACK_OBJECT_INDEX, panelY, element, arg3, arg4);
    BattleObject *object = spawned.object;

    if (object == NULL) {
        return (AttackSpawnResult_object_spawnAttackObject){panelY, element, 0};
    }

    object->PanelX = panelX;
    object->PanelY = panelY;
    object->Element = element;
    object->DamageAndStaminaDamageCounterDisabler = damage;

    /* The attack fights on the same side and faces the same way as its parent. */
    u32 allianceAndFlip = parent->AllianceAndDirectionFlip;
    object->AllianceAndDirectionFlip = allianceAndFlip;

    u32 headerFlags = object->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    object->Flags = headerFlags;

    return (AttackSpawnResult_object_spawnAttackObject){headerFlags, allianceAndFlip, headerFlags};
}

Next object_spawnAttackObject(void) {
    u32 parent = R5;
    spawn_attack_object_object_spawnAttackObject(R0, R1, R2, R3, R4, G(BattleObject, parent), R6);
    R5 = parent; /* the spawn may leave the new object in r5 */
    RETURN_TO_CALLER();
}

/* ── battle_spawnDebrisBurst ── */
PositiveRngResult step_positive_rng(void);
u32 spawn_velocity_particle(u32 angle, u32 x, u32 y, u32 z, u32 params, u32 xVelocity, u32 zVelocity);

enum { DEBRIS_PARTICLE_COUNT = 2, DEBRIS_VELOCITY_COUNT = 4, DEBRIS_PARTICLE_ANGLE = 2 };

/* One velocity preset of the debris table, layout as this function uses it. */

/* Launch two particles from the object's position using consecutive velocity presets,
 * starting at a random one and wrapping at the end. Returns the last spawn's result. */
u32 spawn_debris_burst(BattleObject *object, const DebrisVelocity *velocities) {
    u32 first_velocity = step_positive_rng().value & (DEBRIS_VELOCITY_COUNT - 1);
    u32 spawn_result = 0;

    for (u32 i = 0; i < DEBRIS_PARTICLE_COUNT; i++) {
        const DebrisVelocity *velocity = &velocities[(first_velocity + i) & (DEBRIS_VELOCITY_COUNT - 1)];
        u32 velocity_x = velocity->x;
        u32 velocity_z = velocity->z;
        u32 x, y;

        /* Each position word extends beyond its 16-bit coordinate field. */
        __builtin_memcpy(&x, &object->X, sizeof(x));
        __builtin_memcpy(&y, &object->YFraction, sizeof(y));

        spawn_result = spawn_velocity_particle(DEBRIS_PARTICLE_ANGLE, x, y, 0, i, velocity_x, velocity_z);
    }

    return spawn_result;
}

Next battle_spawnDebrisBurst(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R2 = spawn_debris_burst(G(BattleObject, R5), G(DebrisVelocity, A_byte_80D5550));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}
