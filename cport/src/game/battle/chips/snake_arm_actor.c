/*
 * battle/chips/snake_arm_actor.c
 * The SnakeArm body that a chip sends out.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── snakearmRelatedObject_t1_0x22_80BE4D8 ── */
/* the handlers of off_80BE4EC (typed functions, called directly) */
void init_snakearm_object(BattleObject *obj);
void snake_arm_object_update(BattleObject *obj);
UnscalableResult release_battle_object_memory(BattleObject *obj);
/* Selectors of off_80BE4EC (a byte offset; the ROM words, in order: 0x080be4f9, 0x080be55d, 0x08003459). */
/* Per-frame entry of the snake arm related object: run the handler for its
 * current state (init, update or free). CurState is a byte offset into the
 * table of handler pointers. The object itself stays available to the handler. */
static void snakearm_related_object_run_state(BattleObject *object) {
    u32 state = object->CurState;

    switch (state) {
    case CUR_STATE_INITIALIZE:
        init_snakearm_object(object);
        break;
    case CUR_STATE_UPDATE:
        snake_arm_object_update(object);
        break;
    case CUR_STATE_DESTROY:
        release_battle_object_memory(object);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table (ROM word 0x2080b5f0) */
        break;
    }
}

Next snakearmRelatedObject_t1_0x22_80BE4D8(void) {
    snakearm_related_object_run_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── snakearmRelatedObject_t1_0x22_init_80BE4F8 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
ShadowClearResult clear_shadow_flags(ObjectHeader *object);
u32 sprite_palette_of_object(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
SpriteUpdateResult sprite_update_frame(ObjectHeader *header);
void snake_arm_object_update(BattleObject *obj);

enum { SNAKEARM_SPRITE_LOAD_FLAGS = 0x80, SNAKEARM_SPRITE_CATEGORY = 4, SNAKEARM_SPRITE_INDEX = 0x1A };

/* Set up the snake arm's sprite (no shadow, same palette as its related object),
 * start the animation for its variant, then switch to the update state and run
 * the first update right away. */
void init_snakearm_object(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    load_object_sprite_sprite_load(SNAKEARM_SPRITE_LOAD_FLAGS, SNAKEARM_SPRITE_CATEGORY, SNAKEARM_SPRITE_INDEX, header);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    set_sprite_no_shadow(header);
    clear_shadow_flags(header);

    u32 palette = sprite_palette_of_object(((ObjectHeader *)obj->RelatedObject1Ptr));
    set_sprite_palette(palette, header);

    /* per-variant pointer to the animation index */
    u8 *anim_ptr = off_80BE54C[obj->ExtraByte62];
    u8 anim = *anim_ptr;

    obj->CurAnim = anim;
    obj->ExtraByte61 = anim;
    obj->ExtraByte63 = anim;

    set_sprite_animation_sprite_setAnimation(header, anim);
    load_sprite_animation_data_sprite_loadAnimationData(header);
    sprite_update_frame(header);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    snake_arm_object_update(obj);
}

/* snakearmRelatedObject_t1_0x22_init_80BE4F8(r5 = battle object) */
Next snakearmRelatedObject_t1_0x22_init_80BE4F8(void) {
    u32 kept_r4 = R4, kept_r6 = R6, kept_r7 = R7;
    init_snakearm_object(G(BattleObject, R5));
    R4 = kept_r4;
    R6 = kept_r6;
    R7 = kept_r7;
    RETURN_TO_CALLER();
}

/* ── snakearmRelatedObject_t1_0x22_update_80BE55C ── */
SpriteAlphaResult_sprite_setAlpha copy_look_of_related_object(BattleObject *object);
u32 battle_time_stop_flag(void);
void snakearm_update_wait_and_launch(u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, BattleObject *obj);
void snakearm_update_arc(u32 spawn_arg1, u32 palette_record, u32 spawn_arg3, BattleObject *object);
void snakearm_related_object_update(BattleObject *object, u32 kept_palette_record);
void copy_visibility_of_related_object(BattleObject *object);

/* CurAction values (byte offsets into the handler table) */
enum { SNAKE_PART_WAIT = 0, SNAKE_PART_ARC = 4, SNAKE_PART_STAY = 8 };

/* Per-frame update of a part of SnakeArm: copy the look of its related object, run the current action (not
 * during time stop) and copy its visibility. The actions spawn an object when the related one is defeated; the
 * position is made of leftovers, as in the original. */
void snake_arm_object_update(BattleObject *object) {
    SpriteAlphaResult_sprite_setAlpha alpha = copy_look_of_related_object(object);

    if (battle_time_stop_flag() == 0) {
        u32 spawn_x = off_80BE5C0[object->CurAction / sizeof(*off_80BE5C0)];
        switch (object->CurAction) {
        case SNAKE_PART_WAIT:
            snakearm_update_wait_and_launch(spawn_x, alpha.blendControl, alpha.blendBlock, object);
            break;
        case SNAKE_PART_ARC:
            snakearm_update_arc(spawn_x, alpha.blendControl, alpha.blendBlock, object);
            break;
        case SNAKE_PART_STAY:
            snakearm_related_object_update(object, alpha.blendControl);
            break;
        default: /* past the handler table */
            break;
        }
    }
    copy_visibility_of_related_object(object);
}

/* snakearmRelatedObject_t1_0x22_update_80BE55C(r5 = battle object) */
Next snakearmRelatedObject_t1_0x22_update_80BE55C(void) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    snake_arm_object_update(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── snakearmRelatedObject_t1_0x22_update_0x0_80BE5CC ── */
u32 snakearm_spawn_when_parent_dies(u32 spawnArg1, u32 spawnArg2, u32 spawnArg3, BattleObject *object);
u32 update_snakearm_sprite(BattleObject *object, u32 kept_palette_record);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
BattleCoordStep calculate_battle_coord_step(const u32 *origin, s32 target_x, s32 target_y, s32 target_z, s32 steps);

enum {
    SNAKEARM_ACTION_FLY = 4,
    SNAKEARM_TARGET_HEIGHT = 0, /* the flight ends at ground level */
};

/* Wait out the launch delay, then aim the arm at its target panel and start its flight. */
void snakearm_update_wait_and_launch(u32 spawn_arg1, u32 spawn_arg2, u32 spawn_arg3, BattleObject *obj) {
    if (snakearm_spawn_when_parent_dies(spawn_arg1, spawn_arg2, spawn_arg3, obj) == 0) {
        return;
    }
    if (update_snakearm_sprite(obj, spawn_arg2) == 0) {
        return;
    }

    obj->Flags &= ~OBJECT_FLAG_VISIBLE; /* bit of the object's Flags: off while waiting to launch */

    /* count down the launch delay (ExtraHalf64) */
    if (--obj->ExtraHalf64 != 0) {
        return;
    }

    update_object_panels(obj);

    /* the target panel is in ExtraByte68 (column) and ExtraByte69 (row) */
    PanelPos_object_getCoordinatesForPanels target = panel_to_screen_coords(obj->ExtraByte68, obj->ExtraByte69);

    /* velocity needed to travel from the current position to the target in the parent's flight time */
    BattleCoordStep velocity = calculate_battle_coord_step(&obj->XCoord, target.x, target.y, SNAKEARM_TARGET_HEIGHT,
                                                           obj->RelatedObject1Ptr->ExtraHalf70);
    obj->XVelocity = velocity.dx;
    obj->YVelocity = velocity.dy;
    obj->ZVelocity = velocity.dz;
    obj->ExtraHalf6c = velocity.scale;

    obj->ExtraHalf64 = 0;
    obj->ExtraHalf66 = obj->RelatedObject1Ptr->ExtraHalf70; /* copy of the flight duration */
    obj->ExtraHalf6e = 0;

    obj->Flags |= OBJECT_FLAG_VISIBLE;
    obj->CurAction = SNAKEARM_ACTION_FLY;
    obj->CurPhase = 0;
}

Next snakearmRelatedObject_t1_0x22_update_0x0_80BE5CC(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    snakearm_update_wait_and_launch(R1, R2, R3, G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── snakearmRelatedObject_t1_0x22_update_0x4_80BE648 ── */
u32 snakearm_spawn_when_parent_dies(u32 spawnArg1, u32 spawnArg2, u32 spawnArg3, BattleObject *object);
u32 update_snakearm_sprite(BattleObject *object, u32 kept_palette_record);
u32 set_panels_from_object(BattleObject *obj);

u32 quarter_index(u32 value, u32 total);
/* generated wrapper: snakearmRelated_divideR0By4_StoreIntoR1_SetR0To3If4_8114F52 calls its typed function quarter_index directly (C values, no guest registers) */
static inline u32 call_snakearmRelated_divideR0By4_StoreIntoR1_SetR0To3If4_8114F52(u32 value, u32 total) {
    return quarter_index(value, total);
}

/* The object's extra vars, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x10];
    u32 ArcHeight; /* arc height in the upper halfword */
} SnakearmArcVars;

/* Move the object one frame along its arc, and destroy it when the arc is done. */
void snakearm_update_arc(u32 spawn_arg1, u32 palette_record, u32 spawn_arg3, BattleObject *object) {
    if (snakearm_spawn_when_parent_dies(spawn_arg1, palette_record, spawn_arg3, object) == 0) {
        return;
    }

    if (update_snakearm_sprite(object, palette_record) == 0) {
        return;
    }

    /* horizontal movement */
    object->XCoord += object->XVelocity;

    /* height follows a sine arc; the angle's high byte indexes the sine table */
    u32 sine_index = object->ExtraHalf6e >> 8;
    u32 sine = math_sinTable[sine_index];
    SnakearmArcVars *arc_vars = (SnakearmArcVars *)object->ExtraVars;
    u32 height = arc_vars->ArcHeight >> 16;
    object->ZCoord = (sine * height) << 8;

    set_panels_from_object(object);

    /* pick the animation from how far along the arc the object is */
    u32 timer = object->ExtraHalf64;
    u32 duration = object->ExtraHalf66;
    u32 anim = call_snakearmRelated_divideR0By4_StoreIntoR1_SetR0To3If4_8114F52(timer, duration);
    anim += object->ExtraByte63;       /* base animation number */
    if (anim != object->ExtraByte61) { /* animation last applied */
        object->CurAnim = anim;
        object->ExtraByte61 = anim;
    }

    /* advance the arc angle */
    object->ExtraHalf6e += object->ExtraHalf6c;

    /* count the frame; destroy once the duration is reached */
    u32 next_timer = object->ExtraHalf64 + 1;
    object->ExtraHalf64 = next_timer;
    if (next_timer == object->ExtraHalf66) {
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

Next snakearmRelatedObject_t1_0x22_update_0x4_80BE648(void) {
    u32 object = R5, savedR4 = R4, savedR7 = R7;
    snakearm_update_arc(R1, R2, R3, G(BattleObject, object));
    R4 = savedR4;
    R5 = object;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── snakearmRelatedObject_t1_0x22_update_0x8_80BE6BC ── */
u32 update_snakearm_sprite(BattleObject *object, u32 kept_palette_record);
u32 notify_spawner_if_present(BattleObject *spawner, u32 unchanged_value);

/* Update the snakearm part's sprite, then count down its lifetime. When the timer
 * runs out, notify the object that spawned it and switch the part to its destroy state. */
void snakearm_related_object_update(BattleObject *object, u32 kept_palette_record) {
    update_snakearm_sprite(object, kept_palette_record);

    if (--object->Timer == 0) {
        /* The notifier's pass-through value is not used by this function. */
        notify_spawner_if_present(object->AIDataPtr->SpawnedSourceObjectPtr, 0);
        /* Writes the state byte and clears action, phase and phase-initialized. */
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
    }
}

/* snakearmRelatedObject_t1_0x22_update_0x8_80BE6BC(r5 = battle object) -> r5 unchanged */
Next snakearmRelatedObject_t1_0x22_update_0x8_80BE6BC(void) {
    u32 object = R5;
    snakearm_related_object_update(G(BattleObject, R5), R2);
    R5 = object;
    RETURN_TO_CALLER();
}

/* ── spawnSnakearmRelatedObject_t1_0x22_80BE6D8 ── */
SpawnedBattleObject spawn_type1(u32 index, u32 x, u32 y, u32 z, u32 params);

enum {
    SNAKEARM_PART_OBJECT_INDEX = 0x22, /* type-1 battle object used by Snakearm */
    PARAM_NIBBLE_MASK = 0xF            /* params holds two 4-bit setup values */
};

/* Spawn the type-1 Snakearm object for the parent, place it at the parent's position and hand it
 * its setup values. Does nothing more if no object slot is free.
 * Returns the parent. */
u32 spawn_snakearm_object_spawnSnakearmRelatedObject_t1_0x22_80BE6D8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 params,
                                                                     BattleObject *parent, u32 extraWord) {
    SpawnedBattleObject spawned = spawn_type1(SNAKEARM_PART_OBJECT_INDEX, arg0, arg1, 0, params);

    if (spawned.object == NULL) {
        return (uintptr_t)parent;
    }

    BattleObject *child = spawned.object;

    child->RelatedObject1Ptr = parent;

    /* Start at the parent's position, with Y one unit lower in value. */
    child->XCoord = parent->XCoord;
    child->YCoord = parent->YCoord - 1;
    child->ZCoord = parent->ZCoord;

    /* Same side and facing as the parent (both bytes copied together). */
    child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;

    /* Per-object variables. */
    child->ExtraByte60 = arg2;
    child->ExtraHalf64 = arg3;
    child->ExtraByte62 = params & PARAM_NIBBLE_MASK;        /* low nibble of params */
    child->ExtraByte74 = (params >> 4) & PARAM_NIBBLE_MASK; /* second nibble of params */
    child->ExtraByte68 = arg0;
    child->ExtraByte69 = arg1;
    child->ExtraWord70 = extraWord;

    return (uintptr_t)parent;
}

/* spawnSnakearmRelatedObject_t1_0x22_80BE6D8(r0, r1, r2, r3, r4 = params, r5 = parent, r6)
 * -> r5 = parent (unchanged), r6 and r7 unchanged */
Next spawnSnakearmRelatedObject_t1_0x22_80BE6D8(void) {
    R5 = spawn_snakearm_object_spawnSnakearmRelatedObject_t1_0x22_80BE6D8(R0, R1, R2, R3, R4, G(BattleObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── deadStore8AtOffset8IfNonNull_80BE734 ── */
/*
 * deadStore8AtOffset8IfNonNull_80BE734: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (080BE734-080BE73E
 * THUMB, bn6f asm31.s:15237). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_80BE734_typed) */
static Next L_deadStore8AtOffset8IfNonNull_80BE734(void) {
#define SAVE                                                                                                           \
    do {                                                                                                               \
        R1 = r1;                                                                                                       \
    } while (0)
#define LOAD                                                                                                           \
    do {                                                                                                               \
        r0 = R0;                                                                                                       \
        r1 = R1;                                                                                                       \
        lr = LR;                                                                                                       \
    } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 080BE734: tst r0, r0 */
    if ((r0 & r0) == 0) {
        goto L_080BE73C;
    }
    /* 080BE736: beq locret_80BE73C */
    /* 080BE738: mov r1, #8 */
    r1 = 8;
    /* 080BE73A: str r1, [r0,#8] */
    ST32(r0 + 8, r1);
L_080BE73C:;
    /* 080BE73C: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_80BE734_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_deadStore8AtOffset8IfNonNull_80BE734);
    LR = return_address;
}

/*
 * deadStore8AtOffset8IfNonNull_80BE734(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next deadStore8AtOffset8IfNonNull_80BE734(void) {
    sub_80BE734_typed(R0);
    return DONE;
}

/* ── snakearmRelatedObject_t1_0x22_sub_80BE73E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_isPaused_snakearmRelatedObject_t1_0x22_sub_80BE73E(void) {
    BattlePauseQuery result = query_battle_paused();
    return result.paused == 0;
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_snakearmRelatedObject_t1_0x22_sub_80BE73E(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

SpriteUpdateResult update_battle_object_sprite_UpdateBattleObjectSprite(BattleObject *obj, u32 kept_palette_record,
                                                                        u32 kept_last_value);

/* Collision flags on the related object that stop this object's sprite from updating */
#define SNAKEARM_FREEZE_FLAGS 0x80110C00

/* Advance the sprite of a snake arm object while its related object is alive and
 * free to act, and the battle is neither paused nor in time stop.
 * Returns 1 if the sprite was updated, else 0. */
u32 update_snakearm_sprite(BattleObject *object, u32 kept_palette_record) {
    BattleObject *related;
    CollisionData *collision;

    if (!call_battle_isPaused_snakearmRelatedObject_t1_0x22_sub_80BE73E()) {
        return 0;
    }

    related = object->RelatedObject1Ptr;
    if (related->HP == 0) {
        return 0;
    }

    collision = related->CollisionDataPtr;
    if (collision->ObjectFlags1 & SNAKEARM_FREEZE_FLAGS) {
        return 0;
    }

    if (!call_battle_isTimeStop_snakearmRelatedObject_t1_0x22_sub_80BE73E()) {
        return 0;
    }

    update_battle_object_sprite_UpdateBattleObjectSprite(object, kept_palette_record, (uintptr_t)related);
    return 1;
}

/* snakearmRelatedObject_t1_0x22_sub_80BE73E(r5 = battle object) -> r0 = sprite updated */
Next snakearmRelatedObject_t1_0x22_sub_80BE73E(void) {
    R0 = update_snakearm_sprite(G(BattleObject, R5), R2);
    RETURN_TO_CALLER();
}

/* ── snakearmRelatedObject_t1_0x22_sub_80BE76A ── */
BattleObject *spawn_linked_object_battle_spawnLinkedObject_80E1A6A(u32 arg1, u32 arg2, u32 arg3, u32 arg4,
                                                                   BattleObject *parent, u32 *slot_addr);

enum {
    LINKED_OBJECT_SPAWN_PARAM = 0x10000 /* fourth spawn argument this object passes for its linked object */
};

/* Once the related object's HP is gone, spawn a linked object, start a 0x20-frame
 * timer and switch to action 8. Returns the related object's HP if it is still
 * alive, else 0. */
u32 snakearm_spawn_when_parent_dies(u32 spawnArg1, u32 spawnArg2, u32 spawnArg3, BattleObject *object) {
    BattleObject *relatedObject = object->RelatedObject1Ptr;
    u32 relatedHP = relatedObject->HP;

    if (relatedHP != 0) {
        return relatedHP;
    }

    AIData *aiData = object->AIDataPtr;
    /* the spawn routine records the new object in the AI data's slot */
    BattleObject *owner = spawn_linked_object_battle_spawnLinkedObject_80E1A6A(
        spawnArg1, spawnArg2, spawnArg3, LINKED_OBJECT_SPAWN_PARAM, object, (u32 *)&aiData->SpawnedSourceObjectPtr);

    /* the timer and action go to the object the spawn routine hands back */
    owner->Timer = BATTLE_OBJECT_TIMER_SPAWN_DELAY;
    owner->CurAction = CUR_ACTION_DELAY_WAIT;
    return 0;
}

Next snakearmRelatedObject_t1_0x22_sub_80BE76A(void) {
    u32 object = R5, savedR4 = R4, savedR7 = R7;
    R0 = snakearm_spawn_when_parent_dies(R1, R2, R3, G(BattleObject, object));
    R4 = savedR4;
    R5 = object;
    R7 = savedR7;
    RETURN_TO_CALLER();
}
