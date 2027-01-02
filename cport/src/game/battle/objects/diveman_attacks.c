/*
 * battle/objects/diveman_attacks.c
 * Attack objects of DiveMan, used by the enemy and by the chip navi.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0x36_80CAB68 ── */
void set_battle_object_state_update_phase(BattleObject *obj);
u32 battle_object_step(BattleObject *obj, u32 object_address);
u32 destroy_object_unlink_related2(BattleObject *object);

/* One frame of the object: run the handler of its state. Returns the object's address, as the handlers do. */
u32 update_type3_object_36(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        set_battle_object_state_update_phase(object);
        break;
    case CUR_STATE_UPDATE:
        return battle_object_step(object, (uintptr_t)object);
    case CUR_STATE_DESTROY:
        return destroy_object_unlink_related2(object);
    default:
        break;
    }
    return (uintptr_t)object;
}

/* t3_0x36_80CAB68(r5 = battle object) -> r5 */
Next t3_0x36_80CAB68(void) {
    R5 = update_type3_object_36(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_object_SetStateUpdatePhase_80CAB88 ── */
/* Set the battle object's current state to the update phase.
 * Stores CUR_STATE_UPDATE into the object's combined state/phase field. */
void set_battle_object_state_update_phase(BattleObject *obj) {
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* battle_object_SetStateUpdatePhase_80CAB88(battle object = R5) -> nothing (r0, nz clobbered) */
Next battle_object_SetStateUpdatePhase_80CAB88(void) {
    set_battle_object_state_update_phase(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectStepStateFrame_80CAB90 ── */
/* battle_objectStepStateFrame_80CAB90: per-frame step for a battle object.
 * If the battle-over check is nonzero, mark the object for destruction.
 * Otherwise, unless the object's related object is in action 0x0A or 0x0B,
 * or time is stopped, run the handler for the object's current action. */

BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
void step_wait_timer_object_stepWaitTimer(BattleObject *object);
u32 ai_random_move_step(u32 r3, BattleObject *r5);

/* Actions of this object, as byte offsets into its handler table. */
enum { ACTION_WAIT_TIMER_battle_objectStepStateFrame_80CAB90 = 0, ACTION_RANDOM_MOVE = 4 };

/* Returns the object address left after the step: the random move handler
 * supplies its own, every other path keeps the one passed in. */
u32 battle_object_step(BattleObject *obj, u32 object_address) {
    /* Battle-over check: switch the object to its destroy state and stop. */
    BattleOverResult battle_over = check_battle_over();
    if (battle_over.result != 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return object_address;
    }

    /* Skip while the related object is in action 0x0B or 0x0A. */
    BattleObject *related = obj->RelatedObject1Ptr;
    u8 related_action = related->CurAction;
    if (related_action == CUR_ACTION_FOLLOW_OWNER || related_action == CUR_ACTION_STEP_TOWARD) {
        return object_address;
    }

    /* Skip while time is stopped. */
    if (battle_time_stop_flag() != 0) {
        return object_address;
    }

    /* Run the handler for this object's current action. */
    switch (obj->CurAction) {
    case ACTION_WAIT_TIMER_battle_objectStepStateFrame_80CAB90:
        step_wait_timer_object_stepWaitTimer(obj);
        break;
    case ACTION_RANDOM_MOVE:
        /* The handler also takes the battle state pointer left by the battle-over check. */
        return ai_random_move_step((uintptr_t)battle_over.battleState, obj);
    default:
        break; /* no handler: outside the table */
    }
    return object_address;
}

/* Thin adapter: r5 holds the battle object. */
Next battle_objectStepStateFrame_80CAB90(void) {
    u32 object_address = R5;
    R5 = battle_object_step(G(BattleObject, R5), object_address);
    RETURN_TO_CALLER();
}

/* ── object_stepWaitTimer ── */
/* object_stepWaitTimer (080CABD0), bn6f.
 * Wait-phase timer for a battle object. On entry (CurPhase == 0) it starts the
 * wait: phase becomes 4 and the timer is loaded from a per-Param1 table.
 * Otherwise it counts the timer down. When the timer runs past zero, the
 * action advances to 4 and the phase state is cleared. */
void step_wait_timer_object_stepWaitTimer(BattleObject *object) {
    u8 phase = object->CurPhase;

    if (phase == 0) {
        /* Start the wait: enter phase 4 and load the duration from the table. */
        object->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        u8 duration_index = object->Param1;
        u8 duration = dword_80CABFC[duration_index];
        object->Timer = duration;
        return;
    }

    /* Count down. The 16-bit store truncates, but the sign test uses the
     * full 32-bit result, so a timer of 0 counts as expired (-1). */
    s32 timer = object->Timer - 1;
    object->Timer = timer;
    if (timer >= 0) {
        return;
    }

    /* Wait finished: advance the action and clear the phase state. */
    object->CurAction = CUR_ACTION_WAIT_ANIM;
    object->CurPhaseAndPhaseInitialized = 0;
}

/* object_stepWaitTimer: inputs r5 (battle object), lr; no outputs. */
Next object_stepWaitTimer(void) {
    step_wait_timer_object_stepWaitTimer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_aiRandomMoveStep ── */
Out5 sub_80CAC82_impl(BattleObject *r5, u32 r7);
BattleObject *apply_element_attack_mod_if_enabled(u32 mod_enabled, u32 arg_r1, u32 arg_r3, BattleObject *object);

/* One step of the AI's random move.
 * First step: pick the destination panels, keep them in Param3/Param4, apply the
 * element mod and load the wait timer for this type (Param1).
 * Later steps: count the timer down; when it expires, apply the element mod
 * again and end the action.
 * The three picker values are handed through to the panel picker as they were on
 * entry. Returns the address of the battle object, as the element mod leaves it. */
static u32 run_random_move_step(u32 attack_mod_arg, BattleObject *object, u32 picker_value_c) {
    if (object->CurPhase == 0) {
        object->CurPhase = BATTLE_OBJECT_PHASE_WAIT;

        Out5 picked = sub_80CAC82_impl(object, picker_value_c);
        object->Param3 = picked.second_column;
        object->Param4 = picked.second_row;

        object = apply_element_attack_mod_if_enabled(picked.first_column, picked.first_row, picked.second_row, object);

        /* Wait time per type. */
        u8 move_type = object->Param1;
        object->Timer = dword_80CAC40[move_type];
        return (uintptr_t)object;
    }

    /* Timer still running: count down and keep waiting. */
    u16 frames_left = object->Timer;
    object->Timer = frames_left - 1;
    if (frames_left != 0) {
        return (uintptr_t)object;
    }

    /* Timer expired: apply the element mod again and end the action. */
    u8 first_panel = object->Param3;
    u8 second_panel = object->Param4;
    object = apply_element_attack_mod_if_enabled(first_panel, second_panel, attack_mod_arg, object);
    object->CurAction = 0;
    object->CurPhaseAndPhaseInitialized = 0;
    return (uintptr_t)object;
}

/* Entry for direct C callers, which have no picker values to hand through. */
u32 ai_random_move_step(u32 attack_mod_arg, BattleObject *object) {
    return run_random_move_step(attack_mod_arg, object, 0);
}

/* battle_aiRandomMoveStep(r3, r5) -> r5 (the same object as on entry) */
Next battle_aiRandomMoveStep(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    run_random_move_step(R3, G(BattleObject, R5), R7);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_objectDestroyWithRelated2Unlink_80CAC44 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 release_battle_object_object_genericDestroy(BattleObject *object);
/* generated wrapper: object_genericDestroy calls its typed function release_battle_object_object_genericDestroy directly (C values, no guest registers) */
static inline void call_object_genericDestroy_battle_objectDestroyWithRelated2Unlink_80CAC44(BattleObject *object) {
    release_battle_object_object_genericDestroy(object);
}

/* If the related object's back-pointer (its first word) points at this object,
 * clear it, then destroy this object. Returns this object's address. */
u32 destroy_object_unlink_related2(BattleObject *object) {
    BattleObject **back_pointer = (BattleObject **)object->RelatedObject2Ptr;
    if (*back_pointer == object) {
        *back_pointer = NULL;
    }
    call_object_genericDestroy_battle_objectDestroyWithRelated2Unlink_80CAC44(object);
    return (uintptr_t)object;
}

/* battle_objectDestroyWithRelated2Unlink_80CAC44(r5 = object) -> r5 = object */
Next battle_objectDestroyWithRelated2Unlink_80CAC44(void) {
    R5 = destroy_object_unlink_related2(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnLinkedType36Child_80CAC58 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SPAWN_TYPE3_INDEX = 0x36, /* type 3 object that this function spawns */
};

/* Spawn a type 3 object owned by `parent`, and record it in `*owner_slot`.
 * The new object takes the parent's alliance and facing. */
u32 spawn_linked_child_36(u32 extra_vars, u32 x, u32 y, u32 z, u32 params, BattleObject *parent, u32 damage,
                          BattleObject **owner_slot) {
    SpawnedBattleObject spawned = spawn_type3(SPAWN_TYPE3_INDEX, x, y, z, params);
    u32 result = y;
    if (spawned.object == NULL) {
        return result;
    }

    BattleObject *child = spawned.object;
    child->ExtraWord60 = extra_vars;
    child->Element = y;
    child->RelatedObject1Ptr = parent;
    child->DamageAndStaminaDamageCounterDisabler = damage;

    u16 alliance_and_flip = parent->AllianceAndDirectionFlip;
    child->AllianceAndDirectionFlip = alliance_and_flip;

    /* link the new object and its owner's pointer slot to each other */
    child->RelatedObject2Ptr = (BattleObject *)owner_slot;
    *owner_slot = child;

    u8 flags = child->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    child->Flags = flags;

    result = alliance_and_flip;
    return result;
}

/* battleObject_spawnLinkedType36Child_80CAC58(r0 = extra vars, r1, r2 (also element), r3, r4 = spawn arguments,
 *             r5 = parent object, r6 = damage, r7 = owner's object pointer slot) */
Next battleObject_spawnLinkedType36Child_80CAC58(void) {
    u32 parent = R5;
    u32 result = spawn_linked_child_36(R0, R1, R2, R3, R4, G(BattleObject, parent), R6, G(BattleObject *, R7));
    R3 = result;
    R5 = parent;
    RETURN_TO_CALLER();
}

/* ── battle_aiPickMovePanels_80CAC82 ── */
u32 get_panels_in_row_filtered(u32 row, u32 required_flags, u32 forbidden_flags, u8 *panels_out, u32 *second_result);
PositiveRngResult step_positive_rng(void);
s32 scan_panels_filtered(u32 ignore_row, u32 wanted_set, u32 wanted_clear, u8 *panel_list);

enum {
    PANEL_LIST_CAPACITY = 24,                             /* bytes of room for the collected panels */
    PANEL_COLUMN_MASK_battle_aiPickMovePanels_80CAC82 = 7 /* a packed panel is column | row << 4 */
};

/* Look up the panel flag filter pair for an alliance. */
static void get_filter(u32 alliance, u32 *required_flags, u32 *forbidden_flags) {
    const Rec_byte_80CAD04 *filter = &byte_80CAD04[alliance];
    *required_flags = filter->unk_00;
    *forbidden_flags = filter->unk_04;
}

/* Pick two destination panels for an AI object's movement:
 *   first: a random panel passing the alliance's filter in the target's row,
 *   second: a random panel passing the filter with the target's row ignored.
 * Each is (0,0) if there is no candidate. The last argument is handed back unchanged. */
Out5 sub_80CAC82_impl(BattleObject *object, u32 picker_address) {
    u8 panels[PANEL_LIST_CAPACITY];
    u32 required_flags, forbidden_flags;
    u32 second_result;
    u8 target_row = object->ExtraObject60->PanelY; /* pointer field ExtraWord60 is still u32 */

    u32 first_column = 0;
    u32 first_row = 0;
    get_filter(object->Alliance, &required_flags, &forbidden_flags);
    s32 row_count = get_panels_in_row_filtered(target_row, required_flags, forbidden_flags, panels, &second_result);
    if (row_count != 0) {
        u32 random = step_positive_rng().value;
        u8 packed = panels[bios_divide(random, row_count).remainder];
        first_column = packed & PANEL_COLUMN_MASK_battle_aiPickMovePanels_80CAC82;
        first_row = packed >> 4;
    }

    u32 second_column = 0;
    u32 second_row = 0;
    get_filter(object->Alliance, &required_flags, &forbidden_flags);
    s32 other_count = scan_panels_filtered(target_row, required_flags, forbidden_flags, panels);
    if (other_count != 0) {
        u32 random = step_positive_rng().value;
        u8 packed = panels[bios_divide(random, other_count).remainder];
        second_column = packed & PANEL_COLUMN_MASK_battle_aiPickMovePanels_80CAC82;
        second_row = packed >> 4;
    }

    Out5 result = {first_column, first_row, second_column, second_row, picker_address};
    return result;
}

Next battle_aiPickMovePanels_80CAC82(void) {
    Out5 o = sub_80CAC82_impl(G(BattleObject, R5), R7);
    R0 = o.first_column;
    R1 = o.first_row;
    R2 = o.second_column;
    R3 = o.second_row;
    R7 = o.r7;
    RETURN_TO_CALLER();
}

/* ── battle_applyElementAttackModIfEnabled_80CAD14 ── */
BattleObject *init_spawned_panel_object(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                        u32 damage_counter_disabler, BattleObject *template_obj);

/* battle_applyElementAttackModIfEnabled_80CAD14 (0x080CAD14):
 * A panel column of zero disables the modifier and the object is returned unchanged.
 * Otherwise spawn a damage object on the panel with the attacker's element, Param1 and
 * damage-counter disabler, and return the object pointer the spawn routine gives back. */
BattleObject *apply_element_attack_mod_if_enabled(u32 panel_x, u32 panel_y, u32 spawn_z, BattleObject *object) {
    if (panel_x == 0) {
        return object;
    }

    u32 element = object->Element;
    u32 spawn_params = object->Param1;
    u32 damage_counter_disabler = object->DamageAndStaminaDamageCounterDisabler;

    return init_spawned_panel_object(panel_x, panel_y, element, spawn_z, spawn_params, damage_counter_disabler, object);
}

/* battle_applyElementAttackModIfEnabled_80CAD14(r0, r1, r3, r5) -> r5 */
Next battle_applyElementAttackModIfEnabled_80CAD14(void) {
    /* register form: the original ends with r4, r5 and r6 as it was entered with,
     * and the spawn routine can leave them changed, so save them here and restore them after */
    u32 saved_r4 = R4;
    u32 saved_object = R5;
    u32 saved_r6 = R6;
    apply_element_attack_mod_if_enabled(R0, R1, R3, G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_object;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── t3_0x37_80CAD28 ── */
/* Prototype of the typed function behind object_updateSpritePaused. */
void update_paused_object_sprite(BattleObject *obj_addr);

void initRisingShot(BattleObject *object);
void battleObject_updateCollisionAndState(BattleObject *object, u32 effect_arg);
void destroy_object_and_return(BattleObject *object);

/* Run the handler for the projectile's current state, then update the
 * object's sprite while paused. */
static void run_state_handler_then_update_paused(BattleObject *object, u32 effect_arg) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        initRisingShot(object);
        break;
    case CUR_STATE_UPDATE:
        battleObject_updateCollisionAndState(object, effect_arg);
        break;
    case CUR_STATE_DESTROY:
        destroy_object_and_return(object);
        break;
    default: /* past the handler table: out of domain */
        break;
    }
    update_paused_object_sprite(object);
}

/* t3_0x37_80CAD28 (080CAD28-080CAD4C): the object's address is in r5, handler table indexed by CurState.
 * r2 is passed on to the collision update handler. Outputs: r5, as the handlers leave it. */
Next t3_0x37_80CAD28(void) {
    u32 saved_r4 = R4;
    run_state_handler_then_update_paused(G(BattleObject, R5), R2);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_initRisingShot_80CAD4C ── */
void set_coordinates_from_panels(BattleObject *battleObject);
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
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
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);

enum {
    RISE_VELOCITY = 0x10000, /* upward speed: 1.0 pixel per frame (16.16) */
    SHOT_SPRITE_LOAD_FLAGS = 0x80,
    SHOT_SPRITE_CATEGORY = 8,
    SHOT_SPRITE_INDEX = 0xD,
    SHOT_SELF_COLLISION_TYPE = 4,
    SHOT_TARGET_COLLISION_TYPE = 5,
    SHOT_HIT_MODIFIER = 3,
    SHOT_HIT_EFFECT = 2
};

/* Rising-shot object init (bn6f 080CAD4C).
 * Sets up the object's velocity, sprite and collision, then hands it to the update state. */

/* Horizontal speed for a Param1 index. The table is the u32 words at byte_80CADCC.
 * off_80CADC8 holds that address as a constant, so it is used directly. */
static u32 risingShotSpeed(u32 param1) {
    return byte_80CADCC[param1];
}

void initRisingShot(BattleObject *object) {
    u32 direction;
    u32 speed;
    u32 flip;
    CollisionData *collisionData;

    set_coordinates_from_panels(object);
    object->Z16 = BATTLE_OBJ_Z16_INACTIVE;

    /* Launch: horizontal speed = enemy direction * table speed, rising steadily. */
    direction = get_alliance_direction_object_getEnemyDirection(object).direction;
    speed = risingShotSpeed(object->Param1);
    object->XVelocity = direction * speed;
    object->ZVelocity = RISE_VELOCITY;

    /* Sprite: load graphics, add shadow, make visible, play the rising-shot animation. */
    load_object_sprite_sprite_load(SHOT_SPRITE_LOAD_FLAGS, SHOT_SPRITE_CATEGORY, SHOT_SPRITE_INDEX,
                                   (ObjectHeader *)object);
    set_sprite_shadow_flags((ObjectHeader *)object);
    object->Flags |= OBJECT_FLAG_VISIBLE;
    object->CurAnim = CUR_ANIM_RISING_SHOT;
    object->CurAnimCopy = BATTLE_OBJ_ANIM_RISING_SHOT;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)object, CUR_ANIM_RISING_SHOT);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)object);
    set_sprite_palette(0, (ObjectHeader *)object);
    flip = read_object_flip(object).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)object);

    /* Collision: if no collision data could be made, free the object's memory and stop. */
    collisionData = create_collision_data(object).data;
    if (collisionData == NULL) {
        release_battle_object_memory(object);
        return;
    }

    setup_collision_data(collisionData, object, object, SHOT_SELF_COLLISION_TYPE, SHOT_TARGET_COLLISION_TYPE,
                         SHOT_HIT_MODIFIER);
    set_collision_hit_effect(object, SHOT_HIT_EFFECT);
    clear_collision_region_object_clearCollisionRegion(object);
    present_collision_data(object);

    /* Hand the object over to the update state. */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

/* Thin adapter: r5 = object. */
Next battleObject_initRisingShot_80CAD4C(void) {
    u32 saved_r4 = R4;
    initRisingShot(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_updateCollisionAndState_80CADE0 ── */
/* battleObject_updateCollisionAndState_80CADE0: 080CADE0-080CAE28 THUMB, bn6f asm31.s:43118
 *
 * Removes the object's collision data and spawns any hit effect. If the battle-over
 * check or the collision flags are set, clears the collision region and destroys the
 * object. Otherwise runs the object's action handler (unless time is stopped) and
 * then presents its collision data. */

void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 effect_object_update(u32 r1_in, u32 r2_in, BattleObject *object);
u32 battle_applyXMoveAndCheckDestroy(BattleObject *object);

enum {
    /* Action handlers, as byte offsets into off_80CAE20. */
    ACTION_EFFECT_TIMER = 0,
    ACTION_X_MOVE = 4,
};

/* Drop the object's collision region and mark it as destroyed. */
static void clear_collision_and_destroy(BattleObject *object) {
    clear_collision_region_object_clearCollisionRegion(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
}

void battleObject_updateCollisionAndState(BattleObject *object, u32 effect_arg) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    /* The battle-over check reports nonzero: clear and destroy. */
    if (check_battle_over().result != 0) {
        clear_collision_and_destroy(object);
        return;
    }

    /* Collision flags set: clear and destroy. */
    if (object->CollisionDataPtr->FlagsFromCollision != 0) {
        clear_collision_and_destroy(object);
        return;
    }

    /* Run the current action's handler unless time is stopped. */
    if (battle_time_stop_flag() == 0) {
        u32 action = object->CurAction;
        u32 handler = off_80CAE20[action / sizeof(*off_80CAE20)];

        switch (action) {
        case ACTION_EFFECT_TIMER:
            effect_object_update(handler, effect_arg, object);
            break;
        case ACTION_X_MOVE:
            battle_applyXMoveAndCheckDestroy(object);
            break;
        default: /* past the end of the handler table: out of domain */
            break;
        }
    }

    present_collision_data(object);
}

Next battleObject_updateCollisionAndState_80CADE0(void) {
    u32 saved_r4 = R4;
    battleObject_updateCollisionAndState(G(BattleObject, R5), R2);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_runEffectTimerStep_80CAE28 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_sub_80CAE28(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);

u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
/* generated wrapper: object_setCollisionRegion calls its typed function set_collision_region_object_setCollisionRegion directly (C values, no guest registers) */
static inline u32 call_object_setCollisionRegion_sub_80CAE28(u32 region, BattleObject *object) {
    return set_collision_region_object_setCollisionRegion(object, (u8)region);
}

/* battleObject_runEffectTimerStep_80CAE28: per-frame update of an effect object (bn6f 080CAE28-080CAE94).
 * Phase 0 starts the effect: it spawns an effect at the object's position with
 * its flip in the parameter word, plays the start sound, and arms the timer.
 * Later frames count the timer down. At 0x24 the collision region is switched
 * off, at 0 the animation and action advance and an end sound plays, and while
 * the timer is 0x1E..0x23 the Z height is advanced by its velocity.
 * Returns the address of this object's list node after spawning, the collision
 * data pointer or the Z value read before the step, depending on the path;
 * otherwise the carried value unchanged. */
enum {
    SFX_EFFECT_START = 0xEB,
    SFX_EFFECT_END = 0xFF,
    EFFECT_SPAWN_PARAMS_BASE = 0x2C,
    EFFECT_TIMER_START = 0x2A,
    EFFECT_TIMER_COLLISION_OFF = 0x24,
    EFFECT_TIMER_Z_STEP_MIN = 0x1E,
    EFFECT_COLLISION_REGION_OFF = 1,
    EFFECT_ANIM_END = 0x18,
    EFFECT_ACTION_END = 4,
    EFFECT_Z16_START = 0x10,
    OBJECT_LIST_NODE_SIZE = 0x10 /* the list node stands right in front of its object */
};

u32 effect_object_update(u32 handler, u32 sound_param, BattleObject *object) {
    if (object->CurPhase == 0) {
        /* First frame: mark phase 1, spawn the effect and play the start sound. */
        object->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        u32 flip = call_object_getFlip_sub_80CAE28(object);
        u32 params = EFFECT_SPAWN_PARAMS_BASE | (flip << 8);
        u32 x = object->XCoord;
        u32 y = object->YCoord;
        spawn_effect_object_0(x, y, 0, params);
        /* The sound call gets the Y position as its sound parameter. */
        play_sound_effect(SFX_EFFECT_START, y);
        object->Timer = EFFECT_TIMER_START;
        /* A successful spawn leaves the list node of the spawning object. */
        return (uintptr_t)object - OBJECT_LIST_NODE_SIZE;
    }

    /* Later frames: count the timer down. */
    s32 timer = object->Timer - 1;
    object->Timer = timer;

    if (timer == EFFECT_TIMER_COLLISION_OFF) {
        /* Turn off the collision region and set the Z offset. */
        u32 collision_data = call_object_setCollisionRegion_sub_80CAE28(EFFECT_COLLISION_REGION_OFF, object);
        object->Z16 = EFFECT_Z16_START;
        return collision_data;
    }

    if (timer <= 0) {
        /* Timer expired: switch animation and action, play the end sound. */
        object->CurAnim = EFFECT_ANIM_END;
        play_sound_effect(SFX_EFFECT_END, sound_param);
        object->CurAction = EFFECT_ACTION_END;
        object->CurPhaseAndPhaseInitialized = 0;
        return handler;
    }

    if (timer >= EFFECT_TIMER_COLLISION_OFF || timer < EFFECT_TIMER_Z_STEP_MIN) {
        return handler;
    }

    /* Between 0x1E and 0x23: advance Z by its velocity. */
    u32 z = object->ZCoord;
    u32 z_velocity = object->ZVelocity;
    object->ZCoord = z_velocity + z;
    return z;
}

Next battleObject_runEffectTimerStep_80CAE28(void) {
    /* The original preserves r4 and r5; spawning can run register code that changes them. */
    u32 entry_r4 = R4;
    u32 entry_r5 = R5;
    R1 = effect_object_update(R1, R2, G(BattleObject, R5));
    R4 = entry_r4;
    R5 = entry_r5;
    RETURN_TO_CALLER();
}

/* ── battle_applyXMoveAndCheckDestroy_80CAE94 ── */
/* The typed functions of the game functions it calls. */
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
call_object_isValidPanel_result_object_isCurrentPanelValid check_current_panel(BattleObject *battleObject);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);

/* battle_applyXMoveAndCheckDestroy_80CAE94 (0x080CAE94)
 * Moves a battle object by its X velocity, refreshes its collision panels, and
 * destroys it if it collided or is no longer standing on a valid panel.
 * Returns the second result of the current-panel check if the object survives,
 * otherwise zero once its collision region has been cleared. */
u32 battle_applyXMoveAndCheckDestroy(BattleObject *object) {
    u32 x_velocity = object->XVelocity;
    u32 x = object->XCoord;
    object->XCoord = x + x_velocity;

    set_panels_from_object(object);
    update_collision_panels_object_updateCollisionPanels(object);

    CollisionData *collision_data = object->CollisionDataPtr;
    u32 collision_flags = collision_data->FlagsFromCollision;

    /* No collision flags: the object survives if its current panel is still valid. */
    if (collision_flags == 0) {
        call_object_isValidPanel_result_object_isCurrentPanelValid panel = check_current_panel(object);
        if (panel.resultX != 0) {
            return panel.resultY;
        }
    }

    /* Otherwise destroy the object. */
    clear_collision_region_object_clearCollisionRegion(object);
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    return 0;
}

/* Thin adapter: r5 = battle object, returns r1. r4, r5 and r6 are unchanged. */
Next battle_applyXMoveAndCheckDestroy_80CAE94(void) {
    u32 return_addr = LR;
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    R1 = battle_applyXMoveAndCheckDestroy(G(BattleObject, R5));
    R4 = caller_r4;
    R6 = caller_r6;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battleObject_destroyObject_80CAEC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 release_battle_object_object_genericDestroy(BattleObject *object);
/* generated wrapper: object_genericDestroy calls its typed function release_battle_object_object_genericDestroy directly (C values, no guest registers) */
static inline void call_object_genericDestroy_sub_80CAEC0(BattleObject *object) {
    release_battle_object_object_genericDestroy(object);
}

/* Tail-call wrapper: the original pushes lr, calls object_genericDestroy, then returns.
 * object_genericDestroy leaves r5 as it finds it, so it is not written here. */
void destroy_object_and_return(BattleObject *object) {
    call_object_genericDestroy_sub_80CAEC0(object);
}

/* battleObject_destroyObject_80CAEC0(r5 = object) */
Next battleObject_destroyObject_80CAEC0(void) {
    destroy_object_and_return(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnDamageObjectOnPanel_80CAEC8 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    DAMAGE_OBJECT_TYPE_INDEX = 0x37, /* type-3 object kind of the panel damage object */
};

/* battle_spawnDamageObjectOnPanel_80CAEC8: spawn a type-3 damage object and, if that succeeds, initialise it.
 * The new object takes the panel X/Y and element arguments, the damage and
 * stamina damage counter disabler, and the alliance/direction flip copied from
 * the template object. It also gets a header flag set. Returns the template object. */
BattleObject *init_spawned_panel_object(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                        u32 damage_counter_disabler, BattleObject *template_obj) {
    SpawnedBattleObject spawned = spawn_type3(DAMAGE_OBJECT_TYPE_INDEX, panel_y, element, spawn_z, spawn_params);

    if (spawned.object != NULL) { /* a failed spawn leaves nothing to initialise */
        BattleObject *obj = spawned.object;

        obj->PanelX = panel_x;
        obj->PanelY = panel_y;
        obj->Element = element;
        obj->DamageAndStaminaDamageCounterDisabler = damage_counter_disabler;
        obj->AllianceAndDirectionFlip = template_obj->AllianceAndDirectionFlip;
        obj->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    }
    return template_obj;
}

/* battle_spawnDamageObjectOnPanel_80CAEC8(r0 = panel X, r1 = panel Y, r2 = element, r3, r4 = spawn args,
 * r5 = template, r6 = damage counter disabler) -> r5 */
Next battle_spawnDamageObjectOnPanel_80CAEC8(void) {
    R5 = (u32)(uintptr_t)init_spawned_panel_object(R0, R1, R2, R3, R4, R6, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t3_0x38_80CAEF0 ── */
void step_paused_sprite(BattleObject *obj);
void init_ship(BattleObject *obj);
u32 battle_object_update_battle_objectNextTick_80CAF9C(BattleObject *object);
void destroy_object_object_destroyWrapper_80CB078(BattleObject *object);

/* Per-frame update of a battle object: run the handler for its CurState (ship
 * sprite init, tick or destroy), then step its sprite with the paused-sprite
 * update.
 * Returns the current object address as the handler leaves it (only the tick
 * can report one). The sprite is stepped on the same object that was passed to
 * the handler, as the handlers keep it current. */
static u32 battle_object_state_update(BattleObject *object, u32 object_address, bool carry, bool overflow) {
    u32 current_object_address = object_address;

    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_ship(object);
        break;
    case CUR_STATE_UPDATE:
        current_object_address = battle_object_update_battle_objectNextTick_80CAF9C(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_object_object_destroyWrapper_80CB078(object);
        break;
    default:
        /* past the end of the table: not a valid state */
        break;
    }

    step_paused_sprite(object);
    return current_object_address;
}

/* t3_0x38_80CAEF0(r5 = battle object) -> r5 = current object */
Next t3_0x38_80CAEF0(void) {
    u32 saved_r4 = R4;
    R5 = battle_object_state_update(G(BattleObject, R5), R5, CARRY_FLAG(), OVERFLOW_FLAG());
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_initShipSprite_80CAF14 ── */
void set_coordinates_from_panels(BattleObject *battleObject);
FrontDirection front_direction_of(BattleObject *obj);
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);

enum {
    SHIP_FRONT_OFFSET_X = 0x140000, /* X shift toward the facing direction */
    SHIP_ALTITUDE_Z = 0x280000,
    SHIP_SPRITE_LOAD_FLAGS = 0x80,
    SHIP_SPRITE_CATEGORY = 8,
    SHIP_SPRITE_INDEX = 0xD,
    SHIP_IDLE_ANIM = 0x16
};

/* Initialize a battle-ship sprite: X offset toward the front, fixed altitude,
 * sprite load, animation/palette setup, flip propagation, Param1-indexed extra
 * vars, and transition to the update state. */
void init_ship(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    /* Start at the current panel, then shift forward and raise the ship. */
    set_coordinates_from_panels(obj);
    FrontDirection front = front_direction_of(obj);
    obj->XCoord += front.facing_multiplier * SHIP_FRONT_OFFSET_X;
    obj->ZCoord = SHIP_ALTITUDE_Z;

    /* Load ship sprite and disable its shadow. */
    load_object_sprite_sprite_load(SHIP_SPRITE_LOAD_FLAGS, SHIP_SPRITE_CATEGORY, SHIP_SPRITE_INDEX, header);
    set_sprite_no_shadow(header);

    obj->Flags |= OBJECT_FLAG_VISIBLE;

    /* Assign and load the idle animation. */
    obj->CurAnim = SHIP_IDLE_ANIM;
    obj->CurAnimCopy = SHIP_IDLE_ANIM;
    set_sprite_animation_sprite_setAnimation(header, SHIP_IDLE_ANIM);
    load_sprite_animation_data_sprite_loadAnimationData(header);

    /* Default palette, then propagate the object's facing to the sprite. */
    set_sprite_palette(0, header);
    ObjectFlip flip = read_object_flip(obj);
    set_sprite_flip_sprite_setFlip(flip.flipped, (uintptr_t)obj);

    /* Copy the Param1-indexed extra variables from the two ship tables. */
    obj->ExtraWord60 = byte_80CAF78[obj->Param1];
    obj->ExtraWord64 = byte_80CAF8C[obj->Param1];

    /* Transition to the update state. */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

Next battle_initShipSprite_80CAF14(void) {
    init_ship(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objectNextTick_80CAF9C ── */
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
u32 throw_projectile_step(BattleObject *obj);

/* Byte offsets into the object's action handler table. */
enum {
    ACTION_THROW_PROJECTILE = 0,
};

/* battle_objectNextTick_80CAF9C: per-frame battle object update.
 * A nonzero battle-over check marks the object for destruction. Otherwise,
 * unless time is stopped, the handler of the object's current action runs.
 * Returns the object, or what the action handler hands back in its place. */
u32 battle_object_update_battle_objectNextTick_80CAF9C(BattleObject *object) {
    u32 next_object = (uintptr_t)object;

    if (check_battle_over().result != 0) {
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return next_object;
    }

    /* Time stop freezes the object's action. */
    if (battle_time_stop_flag() != 0) {
        return next_object;
    }

    switch (object->CurAction) {
    case ACTION_THROW_PROJECTILE:
        next_object = throw_projectile_step(object);
        break;
    default: /* past the end of the handler table: out of domain */
        break;
    }
    return next_object;
}

/* battle_objectNextTick_80CAF9C: register contract r5 (object) -> r5. */
Next battle_objectNextTick_80CAF9C(void) {
    u32 saved_r4 = R4;
    R5 = battle_object_update_battle_objectNextTick_80CAF9C(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_throwProjectile_80CAFC8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_battleObject_throwProjectile_80CAFC8;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_battleObject_throwProjectile_80CAFC8
call_object_getCoordinatesForPanels_battleObject_throwProjectile_80CAFC8(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_battleObject_throwProjectile_80CAFC8){result.x, result.y};
}

ThrowSpeeds get_throw_speeds(Rec_get_throw_speeds_start_ptr *start_ptr, u32 target_x, u32 target_y, u32 target_z,
                             u32 duration, u32 gravity);

PanelLookup_object_getPanelParameters find_panel_parameters(u32 object, u32 extra);
/* generated wrapper: object_getPanelParameters calls its typed function find_panel_parameters directly (C values, no guest registers) */
static inline u32 call_object_getPanelParameters_battleObject_throwProjectile_80CAFC8(u32 object, u32 extra) {
    return find_panel_parameters(object, extra).flags;
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

u32 spawn_collision_for_object(BattleObject *obj);

highlight_result highlight_panel(u32 panel, u32 arg1);
/* generated wrapper: object_highlightPanel calls its typed function highlight_panel directly (C values, no guest registers) */
static inline void call_object_highlightPanel_battleObject_throwProjectile_80CAFC8(u32 panel, u32 arg1) {
    highlight_panel(panel, arg1);
}

ObjectPanelUpdate update_object_panels(BattleObject *obj);

/* battleObject_throwProjectile_80CAFC8: per-frame update of a thrown object.
 * Frame 0 aims the throw at the target panel and sets the flight velocities.
 * While airborne the object counts down its flight timer, highlights the target
 * panel, moves, and applies gravity. On landing it spawns the hit effect and
 * collision if the landing panel accepts this alliance, then switches to the
 * destroy state. */

/* Frame 0: start the throw. Returns the object pointer. */
static u32 throw_start(BattleObject *obj) {
    obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;

    call_object_getCoordinatesForPanels_result_battleObject_throwProjectile_80CAFC8 target =
        call_object_getCoordinatesForPanels_battleObject_throwProjectile_80CAFC8(obj->FuturePanelX, obj->FuturePanelY);

    /* The throw starts at the object's position. The first ExtraVars word is the
     * flight time and the second is the gravity. */
    ThrowSpeeds speeds = get_throw_speeds((Rec_get_throw_speeds_start_ptr *)&obj->XCoord, target.x, target.y, 0,
                                          obj->ExtraWord60, obj->ExtraWord64);

    obj->XVelocity = speeds.x;
    obj->YVelocity = speeds.y;
    obj->ZVelocity = speeds.z;

    /* Flight time is stored as 16 bits. */
    obj->Timer = obj->ExtraWord60;
    obj->Timer2 = 0;
    return (uintptr_t)obj;
}

/* Landing: spawn the hit effect if the landing panel accepts this alliance, then destroy.
 * Returns the object pointer. */
static u32 throw_land(BattleObject *obj) {
    u32 panel_flags = call_object_getPanelParameters_battleObject_throwProjectile_80CAFC8(obj->PanelX, obj->PanelY);

    /* One mask word per alliance, indexed by alliance * 4. */
    u32 alliance = obj->Alliance;
    u32 hit_mask = byte_80CB070[alliance];

    if (panel_flags & hit_mask) {
        u32 effect_x = obj->XCoord;
        u32 effect_y = obj->YCoord;
        u32 effect_z = obj->ZCoord;
        spawn_effect_object_0(effect_x, effect_y, effect_z, 0);
        spawn_collision_for_object(obj);
    }

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    obj->Timer2 = 0;
    return (uintptr_t)obj;
}

/* Airborne frame: count down the flight timer, blink the target panel, move, apply gravity.
 * Returns the object pointer. */
static u32 throw_flight_frame(BattleObject *obj) {
    s32 timer_left = obj->Timer - 1;
    obj->Timer = timer_left;
    if (timer_left < 0) {
        return throw_land(obj);
    }

    u32 flight_frame = obj->Timer2 + 1;
    obj->Timer2 = flight_frame;

    /* Highlight the target panel for half of every 8-frame cycle. */
    if (((flight_frame >> 2) & 1) == 0) {
        call_object_highlightPanel_battleObject_throwProjectile_80CAFC8(obj->FuturePanelX, obj->FuturePanelY);
    }

    u32 x_velocity = obj->XVelocity;
    obj->XCoord = obj->XCoord + x_velocity;

    u32 y_velocity = obj->YVelocity;
    obj->YCoord = obj->YCoord + y_velocity;

    u32 z_velocity = obj->ZVelocity;
    obj->ZCoord = obj->ZCoord + z_velocity;

    /* Gravity is the second ExtraVars word, added to the vertical velocity each frame. */
    u32 gravity = obj->ExtraWord64;
    obj->ZVelocity = z_velocity + gravity;

    update_object_panels(obj);
    return (uintptr_t)obj;
}

/* Dispatch on the current phase. Returns the object pointer. */
u32 throw_projectile_step(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        return throw_start(obj);
    }
    return throw_flight_frame(obj);
}

/* The original pops r4, r6 and r7 back from its frame, so restore the entry values
 * before returning. */
Next battleObject_throwProjectile_80CAFC8(void) {
    u32 entry_r4 = R4;
    u32 entry_r6 = R6;
    u32 entry_r7 = R7;
    R5 = throw_projectile_step(G(BattleObject, R5));
    R4 = entry_r4;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── object_destroyWrapper_80CB078 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 release_battle_object_object_genericDestroy(BattleObject *object);
/* generated wrapper: object_genericDestroy calls its typed function release_battle_object_object_genericDestroy directly (C values, no guest registers) */
static inline void call_object_genericDestroy_object_destroyWrapper_80CB078(BattleObject *object) {
    release_battle_object_object_genericDestroy(object);
}

/* Destroy the object in r5 by delegating to object_genericDestroy.
 * r5 holds the object on entry and is left as object_genericDestroy leaves it. */
void destroy_object_object_destroyWrapper_80CB078(BattleObject *object) {
    call_object_genericDestroy_object_destroyWrapper_80CB078(object);
}

/* object_destroyWrapper_80CB078: r5 = object */
Next object_destroyWrapper_80CB078(void) {
    destroy_object_object_destroyWrapper_80CB078(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnAndConfigureNextObject_80CB080 ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

/* The values the original leaves in its three output registers, in order. */
/* Object type ID of the next successor object (type 0x38). */
enum { OBJECT_TYPE_NEXT_SUCCESSOR = 0x38 };

/* Spawn a next-successor battle object and configure it: set future panel coords,
 * copy panel position and alliance from the source, set element and damage-disabler,
 * and keep it updating during time stop. */
struct SpawnConfigResult configure_spawned_object(u32 future_x, u32 future_y, u32 element, u32 spawn_z,
                                                  u32 spawn_params, BattleObject *source_obj, u32 damage_disabler) {
    struct SpawnConfigResult res;
    SpawnedBattleObject spawned = spawn_type3(OBJECT_TYPE_NEXT_SUCCESSOR, future_y, element, spawn_z, spawn_params);

    if (spawned.object == 0) {
        /* Spawn failed: the results are the first three arguments */
        res.first_result = future_x;
        res.second_result = future_y;
        res.third_result = element;
        return res;
    }

    BattleObject *new_obj = spawned.object;

    new_obj->FuturePanelX = future_x;
    new_obj->FuturePanelY = future_y;
    new_obj->PanelX = source_obj->PanelX;
    new_obj->PanelY = source_obj->PanelY;
    new_obj->Element = element;
    new_obj->DamageAndStaminaDamageCounterDisabler = damage_disabler;
    u16 alliance = source_obj->AllianceAndDirectionFlip;
    new_obj->AllianceAndDirectionFlip = alliance;

    /* activate the object */
    u8 updated_flags = new_obj->Flags | OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    new_obj->Flags = updated_flags;

    res.first_result = OBJECT_FLAG_UPDATE_DURING_TIMESTOP;
    res.second_result = updated_flags;
    res.third_result = alliance;
    return res;
}

/* Adapter: r0 = future X, r1 = future Y, r2 = element, r3/r4 = further spawn arguments,
 * r5 = source object, r6 = damage disabler. Outputs r1, r2, r3; r5 is kept. */
Next battle_spawnAndConfigureNextObject_80CB080(void) {
    u32 source = R5;
    struct SpawnConfigResult res = configure_spawned_object(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R1 = res.first_result;
    R2 = res.second_result;
    R3 = res.third_result;
    R5 = source;
    RETURN_TO_CALLER();
}

/* ── battle_spawnCollisionForObject_80CB0AE ── */
CollisionRegionResult spawn_collision_region_impl(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                                  BattleObject *template_obj, u32 damage, u32 region_colors);

enum {
    COLLISION_REGION_SPAWN_PARAMS = 0x4050101,                          /* spawn parameters of the region */
    COLLISION_REGION_COLORS_battle_spawnCollisionForObject_80CB0AE = 3, /* region colors argument of the spawn */
    COLLISION_REGION_TIMER_FRAMES = 5                                   /* initial timer of the spawned region */
};

/* Spawn a collision region for a battle object at its panel coordinates, with its element
 * and damage, and set the region's timer if the spawn succeeded.
 * Returns the new region's address, or 0 if the spawn failed. */
u32 spawn_collision_for_object(BattleObject *obj) {
    u8 panel_x = obj->PanelX;
    u8 panel_y = obj->PanelY;
    u8 element = obj->Element;
    u32 damage = obj->DamageAndStaminaDamageCounterDisabler;

    CollisionRegionResult spawned =
        spawn_collision_region_impl(panel_x, panel_y, element, 0, COLLISION_REGION_SPAWN_PARAMS, obj, damage,
                                    COLLISION_REGION_COLORS_battle_spawnCollisionForObject_80CB0AE);
    BattleObject *region = spawned.object;

    if (region != NULL) {
        region->Timer = COLLISION_REGION_TIMER_FRAMES;
    }

    return (uintptr_t)region;
}

/* battle_spawnCollisionForObject_80CB0AE(r5 = battle object) -> region spawn + timer init */
Next battle_spawnCollisionForObject_80CB0AE(void) {
    spawn_collision_for_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t3_0x39_80CB0DC ── */
void step_paused_sprite(BattleObject *obj);
TimestopResult update_sprite_timestop_object_updateSpriteTimestop(ObjectHeader *objectAddr, const ObjectHeader *header,
                                                                  BattleObject *obj);
void init_beast_out_battleObject_beastOutInit_80CB10C(BattleObject *object);
u32 battle_object_update_sub_80CB154(BattleObject *obj, u32 object_address);
void object_destroy_thunk(BattleObject *object);

/* Runs the handler for the object's current state.
 * Returns the object address as the handler leaves it. */
static u32 run_object_state_handler_t3_0x39_80CB0DC(BattleObject *object) {
    u32 object_address = (uintptr_t)object;

    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_beast_out_battleObject_beastOutInit_80CB10C(object);
        break;
    case CUR_STATE_UPDATE:
        object_address = battle_object_update_sub_80CB154(object, object_address);
        break;
    case CUR_STATE_DESTROY:
        object_destroy_thunk(object);
        break;
    default: /* no handler: outside the table */
        break;
    }
    return object_address;
}

/* Runs the object's current-state handler, then updates its sprite: objects with
 * Param1 == 4 use the time-stop update, all others the paused update.
 * The state handlers are taken to stay on the same object, so the sprite update uses it.
 * Returns the object address as the state handler leaves it. */
static u32 run_battle_object_sprite_update(BattleObject *object) {
    u32 object_address = run_object_state_handler_t3_0x39_80CB0DC(object);

    if (object->Param1 == BATTLE_OBJECT_PARAM1_MOVE) {
        update_sprite_timestop_object_updateSpriteTimestop((ObjectHeader *)object, (ObjectHeader *)object, object);
    } else {
        /* the carried-in values only shape leftover results, which are not used here */
        step_paused_sprite(object);
    }
    return object_address;
}

/* Entry used by other files, which do not need the resulting object address. */
void update_battle_object_sprite(BattleObject *object) {
    run_battle_object_sprite_update(object);
}

/* t3_0x39_80CB0DC: 080CB0DC-080CB10C THUMB */
Next t3_0x39_80CB0DC(void) {
    u32 saved_r4 = R4;
    R5 = run_battle_object_sprite_update(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_beastOutInit_80CB10C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_coordinates_from_panels(BattleObject *battleObject);
/* generated wrapper: object_setCoordinatesFromPanels calls its typed function set_coordinates_from_panels directly (C values, no guest registers) */
static inline void call_object_setCoordinatesFromPanels_battleObject_beastOutInit_80CB10C(BattleObject *battleObject) {
    set_coordinates_from_panels(battleObject);
}

u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
/* generated wrapper: sprite_load calls its typed function load_object_sprite_sprite_load directly (C values, no guest registers) */
static inline void call_sprite_load_battleObject_beastOutInit_80CB10C(u32 flags2, u32 category, u32 index,
                                                                      ObjectHeader *object) {
    load_object_sprite_sprite_load(flags2, category, index, object);
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battleObject_beastOutInit_80CB10C(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_beastOutInit_80CB10C(u32 animationIndex,
                                                                              ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
/* generated wrapper: sprite_loadAnimationData calls its typed function load_sprite_animation_data_sprite_loadAnimationData directly (C values, no guest registers) */
static inline void call_sprite_loadAnimationData_battleObject_beastOutInit_80CB10C(ObjectHeader *object) {
    load_sprite_animation_data_sprite_loadAnimationData(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battleObject_beastOutInit_80CB10C(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_battleObject_beastOutInit_80CB10C(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
/* generated wrapper: sprite_setFlip calls its typed function set_sprite_flip_sprite_setFlip directly (C values, no guest registers) */
static inline u32 call_sprite_setFlip_battleObject_beastOutInit_80CB10C(u32 flipMode, u32 object) {
    return set_sprite_flip_sprite_setFlip(flipMode, object).flip;
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_battleObject_beastOutInit_80CB10C(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    BEAST_OUT_SPRITE_LOAD_FLAGS = 0x80,
    BEAST_OUT_SPRITE_CATEGORY = 8,
    BEAST_OUT_SPRITE_INDEX = 0x0D,
    BEAST_OUT_ANIMATION = 0x14,
    BEAST_OUT_SOUND = 0xA7
};

void init_beast_out_battleObject_beastOutInit_80CB10C(BattleObject *object) {
    /* Place the Beast Out sprite at ground level on its panel. */
    call_object_setCoordinatesFromPanels_battleObject_beastOutInit_80CB10C(object);
    object->Z16 = 0;

    call_sprite_load_battleObject_beastOutInit_80CB10C(BEAST_OUT_SPRITE_LOAD_FLAGS, BEAST_OUT_SPRITE_CATEGORY,
                                                       BEAST_OUT_SPRITE_INDEX, (ObjectHeader *)object);
    call_sprite_noShadow_battleObject_beastOutInit_80CB10C((ObjectHeader *)object);
    object->Flags |= OBJECT_FLAG_VISIBLE;

    /* Start the transformation animation facing the object's direction. */
    object->CurAnim = BEAST_OUT_ANIMATION;
    object->CurAnimCopy = BEAST_OUT_ANIMATION;
    call_sprite_setAnimation_battleObject_beastOutInit_80CB10C(BEAST_OUT_ANIMATION, (ObjectHeader *)object);
    call_sprite_loadAnimationData_battleObject_beastOutInit_80CB10C((ObjectHeader *)object);
    call_sprite_setPalette_battleObject_beastOutInit_80CB10C(0, (ObjectHeader *)object);

    u32 facing = call_object_getFlip_battleObject_beastOutInit_80CB10C(object);
    u32 flip = call_sprite_setFlip_battleObject_beastOutInit_80CB10C(facing, (uintptr_t)object);
    call_PlaySoundEffect_battleObject_beastOutInit_80CB10C(BEAST_OUT_SOUND, flip);

    /* Enter the update state and reset the action and phase fields. */
    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
}

Next battleObject_beastOutInit_80CB10C(void) {
    init_beast_out_battleObject_beastOutInit_80CB10C(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_tickActionUnlessFrozen_80CB154 ── */
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
u32 panelEffectAttackPhaseUpdate(BattleObject *obj);

/* byte offsets into the action handler table */
enum { ACTION_PANEL_EFFECT_ATTACK = 0 };

/* Per-frame update for a battle object: set it to the destroy state if the
 * battle-over check returns nonzero, otherwise run the handler for its current
 * action unless it is frozen by time stop.
 * The "move" value of Param1 bypasses the time-stop check.
 * Returns the current object, which the action handler may change. */
u32 battle_object_update_sub_80CB154(BattleObject *obj, u32 object_address) {
    if (check_battle_over().result != 0) {
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return object_address;
    }

    if (obj->Param1 != BATTLE_OBJECT_PARAM1_MOVE) {
        if (battle_time_stop_flag() != 0) { /* time stop: skip action this frame */
            return object_address;
        }
    }

    switch (obj->CurAction) {
    case ACTION_PANEL_EFFECT_ATTACK:
        return panelEffectAttackPhaseUpdate(obj);
    default: /* past the end of the handler table: out of domain */
        break;
    }
    return object_address;
}

/* battleObject_tickActionUnlessFrozen_80CB154(r5 = battle object) -> r5 */
Next battleObject_tickActionUnlessFrozen_80CB154(void) {
    u32 saved_r4 = R4;
    R5 = battle_object_update_sub_80CB154(G(BattleObject, R5), R5);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_panelEffectAttackPhaseUpdate ── */
void spawn_offset_collision_region(u32 offsetScale, u16 timer, BattleObject *object);
void spawn_facing_panel_effect(u32 facing_scale, BattleObject *object);

enum {
    /* Phase timer values at which the later effects fire. */
    REGION_WAVE_TIME = 0xD,
    MID_EFFECT_TIME = 7,

    /* Timer given to each collision region. */
    FIRST_REGION_TIMER = 0x20,
    WAVE_REGION_TIMER = 0xD,

    /* Distance from the object in its facing direction, as a step multiplier. */
    OWN_PANEL = 0,
    ONE_STEP_AHEAD = 1,
    TWO_STEPS_AHEAD = 2
};

/* battle_panelEffectAttackPhaseUpdate: 080CB184-080CB1DA THUMB
 * Attack-phase panel effect of a battle object. Phase 0 starts the effect:
 * it moves to phase 4, spawns a collision region and sets the timer to 0x20.
 * Later, the timer counts down and fires panel effects at fixed values, then
 * the object switches to the DESTROY state once the timer reaches zero.
 * Returns the object's address. */
u32 panelEffectAttackPhaseUpdate(BattleObject *obj) {
    if (obj->CurPhase == 0) {
        /* Start the effect: enter phase 4 and spawn the first collision region. */
        obj->CurPhase = BATTLE_OBJECT_PHASE_WAIT;
        spawn_offset_collision_region(OWN_PANEL, FIRST_REGION_TIMER, obj);
        obj->Timer = BATTLE_OBJECT_TIMER_SPAWN_DELAY;
        return (uintptr_t)obj;
    }

    /* Count the timer down; an expired timer goes negative in the signed copy. */
    s32 timer = obj->Timer - 1;
    obj->Timer = timer;

    if (timer == REGION_WAVE_TIME) {
        /* Two more collision regions, one and two steps ahead. */
        spawn_offset_collision_region(ONE_STEP_AHEAD, WAVE_REGION_TIMER, obj);
        spawn_offset_collision_region(TWO_STEPS_AHEAD, WAVE_REGION_TIMER, obj);
    } else if (timer == MID_EFFECT_TIME) {
        spawn_facing_panel_effect(TWO_STEPS_AHEAD, obj);
    } else if (timer <= 0) {
        /* Timer has run out: final panel effect, then switch to DESTROY. */
        spawn_facing_panel_effect(ONE_STEP_AHEAD, obj);
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        obj->Timer2 = 0;
    }
    return (uintptr_t)obj;
}

/* battle_panelEffectAttackPhaseUpdate(r5 = object) -> r5 */
Next battle_panelEffectAttackPhaseUpdate(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    u32 savedR7 = R7;
    R5 = panelEffectAttackPhaseUpdate(G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_objectDestroyThunk ── */
u32 release_battle_object_object_genericDestroy(BattleObject *object);

/* Class-specific destructor entry point: tear down a battle object through the
 * generic destructor. */
void object_destroy_thunk(BattleObject *object) {
    release_battle_object_object_genericDestroy(object);
}

/* battle_objectDestroyThunk: destroy the object in r5, leaving r5 as it was. */
Next battle_objectDestroyThunk(void) {
    u32 object = R5;
    object_destroy_thunk(G(BattleObject, object));
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── spawnDivemanWaveObject_80CB1E2 ── */
/* Spawning is done by the typed type-3 object spawner. */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    DIVEMAN_WAVE_OBJECT_INDEX = 0x39, /* type-3 object: DivemanWave */
    DIVEMAN_WAVE_HEADER_FLAG = 0x10   /* header flag set on every new wave */
};

/* Spawn a DivemanWave object, set its panel position, element and damage-disabler
 * value, and copy the source object's alliance/direction flags into it.
 * If the spawn failed, nothing is written and the panel x and element are handed
 * back; on success the header flag and the copied alliance/direction are. */
DivemanSpawnRegs spawn_diverman_wave_object(u32 panel_x, u32 panel_y, u32 element, u32 spawn_z, u32 spawn_params,
                                            BattleObject *source_obj, u32 counter_disabler) {
    SpawnedBattleObject spawned = spawn_type3(DIVEMAN_WAVE_OBJECT_INDEX, panel_y, element, spawn_z, spawn_params);

    if (spawned.object == NULL) {
        return (DivemanSpawnRegs){panel_x, element, (uintptr_t)source_obj};
    }

    BattleObject *wave = spawned.object;

    wave->PanelX = panel_x;
    wave->PanelY = panel_y;
    wave->Element = element;
    wave->DamageAndStaminaDamageCounterDisabler = counter_disabler;

    u16 alliance_and_flip = source_obj->AllianceAndDirectionFlip;
    wave->AllianceAndDirectionFlip = alliance_and_flip;

    wave->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    return (DivemanSpawnRegs){DIVEMAN_WAVE_HEADER_FLAG, alliance_and_flip, (uintptr_t)source_obj};
}

/* spawnDivemanWaveObject_80CB1E2(r0 = panel x, r1 = panel y, r2 = element,
 *                                r3, r4 = extra args, r5 = source object,
 *                                r6 = damage counter disabler) */
Next spawnDivemanWaveObject_80CB1E2(void) {
    DivemanSpawnRegs out = spawn_diverman_wave_object(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    R5 = out.r5;
    RETURN_TO_CALLER();
}

/* ── battle_spawnOffsetCollisionRegion ── */
/* Spawn parameters of object_spawnDimmingCollisionRegion as the original passes them:
 * r4 = 0xA050201 (packed spawn parameters), r7 = 3 (spawn mode). */
enum {
    DIMMING_SPAWN_PACKED_PARAMS = 0xA050201,
    DIMMING_SPAWN_MODE = 3,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
/* generated wrapper: object_getEnemyDirection calls its typed function get_alliance_direction_object_getEnemyDirection directly (C values, no guest registers) */
static inline u32 call_object_getEnemyDirection_battle_spawnOffsetCollisionRegion(BattleObject *object) {
    return get_alliance_direction_object_getEnemyDirection(object).direction;
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_battle_spawnOffsetCollisionRegion(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

DimmingRegionResult spawn_dimming_region(u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4,
                                         BattleObject *spawn_arg5, u32 spawn_arg6, u32 spawn_arg7);
/* generated wrapper: object_spawnDimmingCollisionRegion calls its typed function spawn_dimming_region directly (C values, no guest registers) */
static inline BattleObject *call_object_spawnDimmingCollisionRegion_battle_spawnOffsetCollisionRegion(
    u32 spawn_arg0, u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, u32 spawn_arg4, BattleObject *spawn_arg5,
    u32 spawn_arg6, u32 spawn_arg7) {
    DimmingRegionResult result = spawn_dimming_region(spawn_arg0, spawn_arg1, spawn_arg2, spawn_arg3, spawn_arg4,
                                                      spawn_arg5, spawn_arg6, spawn_arg7);
    return ((BattleObject *)result.region);
}

/* battle_spawnOffsetCollisionRegion: spawns a dimming collision region one panel
 * away from the object, offset along the enemy's facing direction. If the target
 * panel is valid and the spawn succeeds, the new region's Timer is set to timer. */
void spawn_offset_collision_region(u32 offsetScale, u16 timer, BattleObject *object) {
    u32 targetX = call_object_getEnemyDirection_battle_spawnOffsetCollisionRegion(object) * offsetScale;
    targetX += object->PanelX;
    u32 targetY = object->PanelY;

    /* Target panel must be valid. */
    if (call_object_isValidPanel_battle_spawnOffsetCollisionRegion(targetX, targetY) == 0) {
        return;
    }

    u32 element = object->Element;
    u32 disabler = object->DamageAndStaminaDamageCounterDisabler;

    /* Spawn the region with the object's element and damage disabler, as the original does. */
    BattleObject *regionAddress = call_object_spawnDimmingCollisionRegion_battle_spawnOffsetCollisionRegion(
        targetX, targetY, element, 0, DIMMING_SPAWN_PACKED_PARAMS, object, disabler, DIMMING_SPAWN_MODE);
    if (regionAddress == 0) {
        return;
    }

    /* The spawn wrapper returns the new region's address as a number; it is a BattleObject. */
    BattleObject *region = (BattleObject *)(uintptr_t)regionAddress;
    region->Timer = timer;
}

/* battle_spawnOffsetCollisionRegion(r0 = offsetScale, r1 = timer, r5 = object) */
Next battle_spawnOffsetCollisionRegion(void) {
    /* The spawn wrapper overwrites r4, r6 and r7 as its inputs. The original
     * restores them (push/pop), and the contract requires them preserved. */
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    u32 savedR7 = R7;
    spawn_offset_collision_region(R0, (u16)R1, G(BattleObject, R5));
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── spawn_facingPanelEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
DirectionResult get_alliance_direction_object_getEnemyDirection(BattleObject *object);
/* generated wrapper: object_getEnemyDirection calls its typed function get_alliance_direction_object_getEnemyDirection directly (C values, no guest registers) */
static inline u32 call_object_getEnemyDirection_spawn_facingPanelEffect(BattleObject *object) {
    return get_alliance_direction_object_getEnemyDirection(object).direction;
}

PanelOnGrid panel_on_grid(u32 column, u32 row);
/* generated wrapper: object_isValidPanel calls its typed function panel_on_grid directly (C values, no guest registers) */
static inline u32 call_object_isValidPanel_spawn_facingPanelEffect(u32 column, u32 row) {
    return panel_on_grid(column, row).valid;
}

ObjectFlip read_object_flip(BattleObject *obj);
/* generated wrapper: object_getFlip calls its typed function read_object_flip directly (C values, no guest registers) */
static inline u32 call_object_getFlip_spawn_facingPanelEffect(BattleObject *obj) {
    return read_object_flip(obj).flipped;
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 screenX;
    u32 screenY;
} call_object_getCoordinatesForPanels_result_spawn_facingPanelEffect;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_spawn_facingPanelEffect
call_object_getCoordinatesForPanels_spawn_facingPanelEffect(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_spawn_facingPanelEffect){result.x, result.y};
}

BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

/* Base flags of the facing-panel effect; the panel's facing goes in the byte above them. */
static const u32 FACING_EFFECT_BASE_FLAGS = 0x2B;

/* spawn_facingPanelEffect: 080CB248-080CB284 THUMB, bn6f asm31.s:43768
 * Spawns the facing-panel effect on the panel in front of the object, but only
 * if that panel is valid. facing_scale multiplies the enemy direction. */
void spawn_facing_panel_effect(u32 facing_scale, BattleObject *object) {
    u32 enemy_direction = call_object_getEnemyDirection_spawn_facingPanelEffect(object);
    u32 panel_x = enemy_direction * facing_scale + object->PanelX;
    u32 panel_y = object->PanelY;

    if (call_object_isValidPanel_spawn_facingPanelEffect(panel_x, panel_y) == 0) {
        return;
    }

    /* Effect flags: facing bits in the high byte, the base flags in the low byte. */
    u32 facing = call_object_getFlip_spawn_facingPanelEffect(object);
    u32 effect_flags = FACING_EFFECT_BASE_FLAGS | (facing << 8);

    call_object_getCoordinatesForPanels_result_spawn_facingPanelEffect coords =
        call_object_getCoordinatesForPanels_spawn_facingPanelEffect(panel_x, panel_y);
    spawn_effect_object_0(coords.screenX, coords.screenY, 0, effect_flags);
}

Next spawn_facingPanelEffect(void) {
    /* The callees may run code that changes these; the original leaves all three as they were. */
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    spawn_facing_panel_effect(R0, G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}
