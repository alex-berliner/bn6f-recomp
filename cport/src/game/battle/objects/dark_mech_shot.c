/*
 * battle/objects/dark_mech_shot.c
 * The shot of the enemy DarkMech.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0xc0_80DD0AC ── */
void init_variant_entity(BattleObject *object);
void update_collision_lifecycle(BattleObject *object);
UnscalableResult destroy_and_report_slot_release(BattleObject *object);
void step_paused_sprite(BattleObject *obj);

/* Per-frame entry of a battle object: dispatch on its current state
 * (init, update with collision, destroy), then advance its sprite.
 * The collision values are handed through to the state handlers. */
static void update_variant_object(BattleObject *object) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_variant_entity(object);
        break;
    case CUR_STATE_UPDATE:
        update_collision_lifecycle(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_and_report_slot_release(object);
        break;
    default: /* no such state in the handler table */
        break;
    }

    /* The sprite update's pass-through values and flags are not used by any caller. */
    step_paused_sprite(object);
}

/* t3_0xc0_80DD0AC(r5 = battle object) -> r5 */
Next t3_0xc0_80DD0AC(void) {
    u32 object = R5, saved_r4 = R4;
    update_variant_object(G(BattleObject, object));
    R5 = object;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── object_initVariantEntity ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
ShadowFlagResult set_sprite_shadow_flags(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 set_collision_status_effect(u8 status, BattleObject *object);
u32 present_collision_data(BattleObject *battle_object);
void update_collision_lifecycle(BattleObject *object);

enum {
    VARIANT_SPRITE_LOAD_FLAGS_object_initVariantEntity = 0x80,
    VARIANT_SPRITE_CATEGORY_object_initVariantEntity = 0x10,
    VARIANT_SPRITE_INDEX_object_initVariantEntity = 0x16,
    VARIANT_SPRITE_PALETTE = 1,
    VARIANT_COLLISION_SELF_TYPE = 4,
    VARIANT_COLLISION_TARGET_TYPE = 5,
    VARIANT_COLLISION_HIT_MODIFIER = 1,
    VARIANT_COLLISION_HIT_EFFECT = 3
};

/* First-frame setup of a variant battle object: load its sprite, give it
 * collision data and run the first collision update. The object is freed if
 * no collision data is available. The two handed-on values are only passed
 * through to the collision update. */
static void setup_variant_entity(BattleObject *object) {
    object->Flags |= OBJECT_FLAG_VISIBLE;

    /* Sprite: first animation, palette 1, facing the owner's direction. */
    ObjectHeader *header = (ObjectHeader *)object;
    load_object_sprite_sprite_load(VARIANT_SPRITE_LOAD_FLAGS_object_initVariantEntity,
                                   VARIANT_SPRITE_CATEGORY_object_initVariantEntity,
                                   VARIANT_SPRITE_INDEX_object_initVariantEntity, header);
    set_sprite_shadow_flags(header);
    object->CurAnim = 0;
    object->CurAnimCopy = 0;
    set_sprite_animation_sprite_setAnimation(header, 0);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_palette(VARIANT_SPRITE_PALETTE, header);
    u32 flip = read_object_flip(object).flipped;
    set_sprite_flip_sprite_setFlip(flip, (uintptr_t)object);

    CollisionData *collision = create_collision_data(object).data;
    if (collision == NULL) {
        release_battle_object_memory(object);
        return;
    }

    u32 frozen_self_flags = VARIANT_COLLISION_TARGET_TYPE;
    setup_collision_data_reporting_frozen_flags(collision, object, object, VARIANT_COLLISION_SELF_TYPE,
                                                VARIANT_COLLISION_TARGET_TYPE, VARIANT_COLLISION_HIT_MODIFIER,
                                                &frozen_self_flags);
    set_collision_hit_effect(object, VARIANT_COLLISION_HIT_EFFECT);

    /* The object's variant picks its collision status effect from the table. */
    u32 table_offset = object->ExtraByte64 << 2;
    u32 status_effect = byte_80DD144[table_offset / sizeof(*byte_80DD144)];
    set_collision_status_effect(status_effect, object);

    present_collision_data(object);

    object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    /* The update works on the object's own new collision data. */
    update_collision_lifecycle(object);
}

/* Entry for direct C callers, which have no values to hand on: both are 0.
 * The caller's collision data is not needed: the object gets its own. */
void init_variant_entity(BattleObject *object) {
    setup_variant_entity(object);
}

/* object_initVariantEntity(r5 = object); r5 and r8-r12 are left as the callees set them */
Next object_initVariantEntity(void) {
    u32 saved_r4 = R4;
    setup_variant_entity(G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── object_updateCollisionLifecycle ── */
SlideMovementResult update_slide_movement_battle_updateSlideMovement(BattleObject *object);
CollisionPanelsResult move_object_y_step(BattleObject *object, u32 *panel_x_out);
u32 move_linear_and_check_destroy_flag(BattleObject *obj, ObjectHeader *obj_addr);
u32 battle_time_stop_flag(void);
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 present_collision_data(BattleObject *battle_object);

/* CurAction values (byte offsets into the handler table) */
enum { RUNNER_SLIDE = 0, RUNNER_CHANGE_ROW = 4, RUNNER_LEAVE = 8 };

static void run_runner_action(BattleObject *object) {
    switch (object->CurAction) {
    case RUNNER_SLIDE:
        update_slide_movement_battle_updateSlideMovement(object);
        break;
    case RUNNER_CHANGE_ROW: {
        u32 panel_x;
        move_object_y_step(object, &panel_x);
        break;
    }
    case RUNNER_LEAVE:
        move_linear_and_check_destroy_flag(object, (ObjectHeader *)object);
        break;
    default: /* past the handler table */
        break;
    }
}

/* Per-frame update of a running object, held by time stop: take its collision off the panels, run its current
 * action and put the collision back. A hit or the end of the battle destroys it. */
void update_collision_lifecycle(BattleObject *object) {
    if (battle_time_stop_flag() != 0) {
        return;
    }
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if (check_battle_over().result != 0 || object->CollisionDataPtr->FlagsFromCollision != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
        present_collision_data(object);
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }
    run_runner_action(object);
    present_collision_data(object);
}

/* object_updateCollisionLifecycle(r5 = battle object) */
Next object_updateCollisionLifecycle(void) {
    update_collision_lifecycle(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updateSlideMovement ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
bool is_object_on_border_panel(BattleObject *object, u32 *panel_x_out);
typedef struct {
    u32 result;
    u32 value;
    BattleObject *object;
} call_sub_80DD322_result_battle_updateSlideMovement;
/* generated wrapper: battle_isObjectOnBorderPanel_80DD322 calls its typed function is_object_on_border_panel directly (C values, no guest registers) */
static inline call_sub_80DD322_result_battle_updateSlideMovement call_sub_80DD322_battle_updateSlideMovement(
    BattleObject *object) {
    u32 panel_x;
    bool result = is_object_on_border_panel(object, &panel_x);
    return (call_sub_80DD322_result_battle_updateSlideMovement){result, panel_x, object};
}

u32 check_reached_front_panel(BattleObject *obj, u32 *secondResult);
ObjectPanelUpdate update_object_panels(BattleObject *obj);

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline u32 call_object_updateCollisionPanels_battle_updateSlideMovement(BattleObject *object) {
    return update_collision_panels_object_updateCollisionPanels(object).delta_y;
}

/* Advance a sliding battle object by one frame:
 * - if the object is on a border panel, switch to the delay-wait action and stop vertical motion;
 * - else if the object has reached the front panel, switch to the wait-animation action and,
 *   when the target row is above it, reverse its vertical velocity;
 * - otherwise keep sliding horizontally and refresh its panels and collision. */
SlideMovementResult update_slide_movement_battle_updateSlideMovement(BattleObject *object) {
    call_sub_80DD322_result_battle_updateSlideMovement border = call_sub_80DD322_battle_updateSlideMovement(object);
    object = border.object;
    /* Value handed back to the caller: the panel column, unless a later step replaces it. */
    u32 slide_value = border.value;

    if (border.result != 0) {
        object->CurAction = CUR_ACTION_DELAY_WAIT;
        object->CurPhase = 0;
        object->YVelocity = 0;
    } else if (check_reached_front_panel(object, &slide_value) == 0) {
        object->XCoord += object->XVelocity;

        update_object_panels(object);
        slide_value = call_object_updateCollisionPanels_battle_updateSlideMovement(object);
    } else {
        object->CurAction = CUR_ACTION_WAIT_ANIM;
        BattleObject *slide_target = object->ExtraObject60;
        if (slide_target != NULL) {
            s32 rows_to_target = slide_target->PanelY - object->PanelY;

            slide_value = rows_to_target;
            if (rows_to_target < 0) {
                object->YVelocity = 0u - object->YVelocity;
                slide_value = -1;
            }
        }
    }

    return (SlideMovementResult){slide_value, (uintptr_t)object};
}

/* battle_updateSlideMovement(r5 = battle object) -> r1, r5 */
Next battle_updateSlideMovement(void) {
    SlideMovementResult result = update_slide_movement_battle_updateSlideMovement(G(BattleObject, R5));
    R1 = result.r1;
    R5 = result.object;
    RETURN_TO_CALLER();
}

/* ── battle_objectMoveYStep ── */
bool is_object_on_border_panel(BattleObject *object, u32 *panel_x_out);
u32 set_panels_from_object(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

enum { OBJECT_ACTION_AFTER_Y_STOP = 8 };

/* Move a battle object one step along Y and refresh the panels it occupies.
 * If the object is on a border panel, the movement ends instead: the object
 * switches to the follow-up action (phase 0) and its X velocity is cleared.
 * The border check also reports the object's panel column through panel_x_out. */
CollisionPanelsResult move_object_y_step(BattleObject *object, u32 *panel_x_out) {
    CollisionPanelsResult panels = PANELS_NOT_UPDATED;

    if (is_object_on_border_panel(object, panel_x_out)) {
        object->CurAction = OBJECT_ACTION_AFTER_Y_STOP;
        object->CurPhase = 0;
        object->XVelocity = 0;
        return panels;
    }

    object->YCoord += object->YVelocity;

    set_panels_from_object(object);
    panels = update_collision_panels_object_updateCollisionPanels(object);

    return panels;
}

/* battle_objectMoveYStep(r5 = battle object) -> r1; r4 and r6 are kept for the caller */
Next battle_objectMoveYStep(void) {
    u32 caller_r4 = R4;
    u32 caller_r6 = R6;
    CollisionPanelsResult panels = move_object_y_step(G(BattleObject, R5), &R1);
    R1 = (R1 & ~panels.done_mask) | panels.delta_y;
    R4 = caller_r4;
    R6 = caller_r6;
    RETURN_TO_CALLER();
}

/* ── battle_objectMoveLinearAndCheckDestroyFlag ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
struct sprite_frame_params_sprite_getFrameParameters read_sprite_frame_params(ObjectHeader *object);
/* generated wrapper: sprite_getFrameParameters calls its typed function read_sprite_frame_params directly (C values, no guest registers) */
static inline u32 call_sprite_getFrameParameters_battle_objectMoveLinearAndCheckDestroyFlag(ObjectHeader *object) {
    return read_sprite_frame_params(object).attr_flags;
}

/* Bit of the sprite's frame parameters that marks the end of the animation's life. */
#define FRAME_PARAM_DESTROY_FLAG 0x80

/* Set up the animation on the first frame, move the object by its X/Y velocity,
 * and switch it to the destroy state once its sprite frame carries the destroy flag.
 * obj and obj_addr are the same battle object: the sprite lookup takes its address.
 * Returns the flag mask, which the original leaves behind for its caller. */
u32 move_linear_and_check_destroy_flag(BattleObject *obj, ObjectHeader *obj_addr) {
    if (obj->CurPhase == 0) {
        obj->CurPhase = 1;
        obj->CurAnim = 1;
    }

    /* each coordinate moves as one full word, starting at its 16-bit member */
    *(u32 *)&obj->X += obj->XVelocity;
    *(u32 *)&obj->YFraction += obj->YVelocity;

    if (call_sprite_getFrameParameters_battle_objectMoveLinearAndCheckDestroyFlag(obj_addr) &
        FRAME_PARAM_DESTROY_FLAG) {
        /* one word write: also resets the action, phase and phase-initialized bytes */
        obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }

    return FRAME_PARAM_DESTROY_FLAG;
}

/* battle_objectMoveLinearAndCheckDestroyFlag(r5 = battle object) -> r1 */
Next battle_objectMoveLinearAndCheckDestroyFlag(void) {
    R1 = move_linear_and_check_destroy_flag(G(BattleObject, R5), G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnAdvancingAttacker ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);
ObjectPanelUpdate update_object_panels_with_row_magnitude(BattleObject *obj, u32 *row_magnitude);
FrontDirection front_direction_of(BattleObject *obj);

enum { ADVANCING_ATTACKER_SPAWN_ID = 0xC0, ADVANCING_ATTACKER_ELEMENT = 3 };

/* Spawn the advancing attacker (type-3 object) at the given position and start it moving forward.
 * params: low byte = speed index, upper bits = alliance and direction flip; spawner: stored in the
 * object's first ExtraVars word; damage: damage and stamina damage word.
 * Returns the new attacker's DirectionFlip byte; if no object could be spawned, returns the object
 * list head or slot map that the spawner reported. */
u32 spawn_advancing_attacker(u32 x, u32 y, u32 z, u32 row_magnitude, u32 params, u32 spawner, u32 damage) {
    SpawnedBattleObject spawned = spawn_type3(ADVANCING_ATTACKER_SPAWN_ID, x, y, z, params);
    BattleObject *attacker = spawned.object;
    if (attacker == NULL) {
        return spawned.list_head_or_slot_map;
    }

    attacker->Element = ADVANCING_ATTACKER_ELEMENT;
    attacker->ExtraByte64 = params;
    attacker->AllianceAndDirectionFlip = params >> 8;
    attacker->ExtraWord60 = spawner;
    attacker->DamageAndStaminaDamageCounterDisabler = damage;
    attacker->Flags |= OBJECT_FLAG_UPDATE_DURING_TIMESTOP;

    update_object_panels_with_row_magnitude(attacker, &row_magnitude);

    /* The X velocity points the way the attacker faces; the unsigned speed is
     * kept in the Y velocity field. */
    u32 speedIndex = attacker->ExtraByte64;
    u32 speed = byte_8113DC0[speedIndex];
    FrontDirection front = front_direction_of(attacker);
    attacker->XVelocity = front.facing_multiplier * speed;
    attacker->YVelocity = speed;
    return front.direction_flip;
}

Next battle_spawnAdvancingAttacker(void) {
    R1 = spawn_advancing_attacker(R0, R1, R2, R3, R4, R5, R6);
    RETURN_TO_CALLER();
}

/* ── sub_80DD2B6 ── */
/*
 * sub_80DD2B6: Proposed name: battleObject_resetActionState_80DD2B6. Resets a battle object to its idle action
 * state 8 and clears its related timer or counter fields, unless it is already in that state.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080DD2B6-080DD2E0
 * THUMB, bn6f asm31.s:87145). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80DD2B6_typed) */
static Next L_sub_80DD2B6(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R0 = r0;                                                                                                       \
        R5 = r5;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r5 = R5;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r5 = R5, lr = LR;
    /* 080DD2B6: push {r5,lr} */
    {
        u32 a = SP - 8;
        SP = a;
        ST32(a, r5);
        ST32(a + 4, lr);
    }
    /* 080DD2B8: cmp r0, #0 */
    if (r0 == 0) {
        goto L_080DD2DE;
    }
    /* 080DD2BA: beq locret_80DD2DE */
    /* 080DD2BC: mov r5, r0 */
    r5 = r0;
    /* 080DD2BE: ldrb r0, [r5,#9] */
    r0 = LD8(r5 + 9);
    /* 080DD2C0: cmp r0, #8 */
    if (r0 == 8) {
        goto L_080DD2DE;
    }
    /* 080DD2C2: beq locret_80DD2DE */
    /* 080DD2C4: cmp r0, #4 */
    if (r0 == 4) {
        goto L_080DD2CE;
    }
    /* 080DD2C6: beq loc_80DD2CE */
    /* 080DD2C8: mov r0, #0 */
    r0 = 0;
    /* 080DD2CA: str r0, [r5,#0x44] */
    ST32(r5 + 0x44, r0);
    /* 080DD2CC: b loc_80DD2D2 */
    goto L_080DD2D2;
L_080DD2CE:;
    /* 080DD2CE: mov r0, #0 */
    r0 = 0;
    /* 080DD2D0: str r0, [r5,#0x40] */
    ST32(r5 + 0x40, r0);
L_080DD2D2:;
    /* 080DD2D2: mov r0, #8 */
    r0 = 8;
    /* 080DD2D4: strb r0, [r5,#9] */
    ST8(r5 + 9, r0);
    /* 080DD2D6: mov r0, #0 */
    r0 = 0;
    /* 080DD2D8: strb r0, [r5,#0xa] */
    ST8(r5 + 0xA, r0);
    /* 080DD2DA: mov r0, #8 */
    r0 = 8;
    /* 080DD2DC: str r0, [r5,#8] */
    ST32(r5 + 8, r0);
L_080DD2DE:;
    /* 080DD2DE: pop {r5,pc} */
    {
        u32 a = SP;
        r5 = LD32(a);
        u32 t = LD32(a + 4);
        SP = a + 8;
        RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_80DD2B6_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_sub_80DD2B6);
    LR = return_address;
}

/*
 * sub_80DD2B6(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_80DD2B6(void) {
    sub_80DD2B6_typed(R0);
    return DONE;
}

/* ── battle_checkReachedFrontPanel ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
FrontDirection front_direction_of(BattleObject *obj);
typedef struct {
    u32 facing_multiplier;
    u32 direction_flip;
    bool v;
} call_object_getFrontDirection_result_battle_checkReachedFrontPanel;
/* generated wrapper: object_getFrontDirection calls its typed function front_direction_of directly (C values, no guest registers) */
static inline call_object_getFrontDirection_result_battle_checkReachedFrontPanel
call_object_getFrontDirection_battle_checkReachedFrontPanel(BattleObject *obj) {
    FrontDirection result = front_direction_of(obj);
    return (call_object_getFrontDirection_result_battle_checkReachedFrontPanel){
        result.facing_multiplier, result.direction_flip,
        ((((u32)0 ^ (u32)result.pre_negation) & ((u32)0 ^ ((u32)0 - (u32)result.pre_negation))) >> 31) != 0};
}

PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
typedef struct {
    u32 x;
    u32 y;
} call_object_getCoordinatesForPanels_result_battle_checkReachedFrontPanel;
/* generated wrapper: object_getCoordinatesForPanels calls its typed function panel_to_screen_coords directly (C values, no guest registers) */
static inline call_object_getCoordinatesForPanels_result_battle_checkReachedFrontPanel
call_object_getCoordinatesForPanels_battle_checkReachedFrontPanel(u32 column, u32 row) {
    PanelPos_object_getCoordinatesForPanels result = panel_to_screen_coords(column, row);
    return (call_object_getCoordinatesForPanels_result_battle_checkReachedFrontPanel){result.x, result.y};
}

enum {
    SNAP_DISTANCE = 0x30000 /* 3 pixels in 16.16 fixed point */
};

/* Check whether a moving object has reached the panel column it is heading for.
 * It must be at or past the target column (in its facing direction) and within
 * 3 pixels of its current panel's centre along X. If so, snap it to that centre
 * and return 1; otherwise return 0.
 * secondResult receives the last intermediate value the original leaves behind
 * (direction flip, snap distance or centre Y); it keeps its incoming value if
 * the object has no extra vars. */
u32 check_reached_front_panel(BattleObject *obj, u32 *secondResult) {
    BattleObject *extraVars = obj->ExtraObject60;
    if (extraVars == NULL) {
        return 0;
    }

    u32 targetColumn = extraVars->PanelX;
    u32 columnsPast = obj->PanelX - targetColumn;

    call_object_getFrontDirection_result_battle_checkReachedFrontPanel front =
        call_object_getFrontDirection_battle_checkReachedFrontPanel(obj);
    *secondResult = front.direction_flip;

    /* Negative progress means the target is still ahead. The original's signed
     * less-than test also takes into account the overflow flag left by the
     * direction lookup. */
    u32 progress = front.facing_multiplier * columnsPast;
    if (((s32)progress < 0) != front.v) {
        return 0;
    }

    call_object_getCoordinatesForPanels_result_battle_checkReachedFrontPanel centre =
        call_object_getCoordinatesForPanels_battle_checkReachedFrontPanel(obj->PanelX, obj->PanelY);

    u32 distance = centre.x - obj->XCoord;
    if ((s32)distance <= 0) {
        distance = 0 - distance;
    }

    *secondResult = SNAP_DISTANCE;
    if ((s32)distance > SNAP_DISTANCE) {
        return 0;
    }

    /* Close enough: snap to the panel's centre. */
    centre = call_object_getCoordinatesForPanels_battle_checkReachedFrontPanel(obj->PanelX, obj->PanelY);
    obj->XCoord = centre.x;
    obj->YCoord = centre.y;
    *secondResult = centre.y;
    return 1;
}

/* battle_checkReachedFrontPanel(r5 = battle object) -> r0 = reached, r1 */
Next battle_checkReachedFrontPanel(void) {
    u32 second = R1;
    R0 = check_reached_front_panel(G(BattleObject, R5), &second);
    R1 = second;
    RETURN_TO_CALLER();
}

/* ── battle_isObjectOnBorderPanel_80DD322 ── */
/* Border panels of the field: the column reached by alliance 1 (alliance 0 uses column 0),
 * and the rows just above and below the field. */
#define RIGHT_BORDER_COLUMN 7
#define TOP_BORDER_ROW      0
#define BOTTOM_BORDER_ROW   4

/* Has the object reached an off-field border panel? True when it stands in the border
 * column picked by its alliance (column 0 for alliance 0, column 7 for alliance 1),
 * or in the border row above (0) or below (4) the field.
 * *panel_x_out receives the object's panel X, which the caller reads after the check. */
bool is_object_on_border_panel(BattleObject *object, u32 *panel_x_out) {
    u32 border_column = object->Alliance * RIGHT_BORDER_COLUMN;
    u32 panel_x = object->PanelX;
    u32 panel_y;

    *panel_x_out = panel_x;

    if (panel_x == border_column) {
        return true;
    }

    panel_y = object->PanelY;
    return panel_y == TOP_BORDER_ROW || panel_y == BOTTOM_BORDER_ROW;
}

/* Adapter: the battle object is passed in the first argument register. Returns whether it is
 * on a border panel, and its panel X as the second result. */
Next battle_isObjectOnBorderPanel_80DD322(void) {
    u32 panel_x;

    R0 = is_object_on_border_panel(G(BattleObject, R5), &panel_x);
    R1 = panel_x;
    RETURN_TO_CALLER();
}
