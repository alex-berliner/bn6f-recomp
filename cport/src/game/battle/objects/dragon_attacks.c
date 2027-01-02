/*
 * battle/objects/dragon_attacks.c
 * The attacks of the dragon chips.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── t3_0xc8_80DE13C ── */
void init_jumping_object(u32 r4, BattleObject *obj);
void run_object_action(BattleObject *object, u32 slide_old_x);
void destroy_basic_object(BattleObject *object);
void step_paused_sprite(BattleObject *obj);

/* Per-frame update of this type-3 battle object: run the routine for its current
 * state (init, run action, destroy), then advance its sprite unless paused.
 * The values besides the object are handed through to the routines that use them. */
static void update_t3_object_0xc8(BattleObject *object, u32 init_value, u32 slide_old_x, bool carry, bool overflow) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        init_jumping_object(init_value, object);
        break;
    case CUR_STATE_UPDATE:
        run_object_action(object, slide_old_x);
        break;
    case CUR_STATE_DESTROY:
        destroy_basic_object(object);
        break;
    default:
        break; /* past the end of the handler table: out of domain */
    }
    step_paused_sprite(object);
}

/* t3_0xc8_80DE13C(r5 = battle object); the other output registers are those left
 * by the state routine and the sprite update. */
Next t3_0xc8_80DE13C(void) {
    u32 saved_r4 = R4, saved_r5 = R5;
    update_t3_object_0xc8(G(BattleObject, R5), R4, R2, CARRY_FLAG(), OVERFLOW_FLAG());
    R4 = saved_r4, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── object_destroyBasic ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 release_battle_object_object_genericDestroy(BattleObject *object);
/* generated wrapper: object_genericDestroy calls its typed function release_battle_object_object_genericDestroy directly (C values, no guest registers) */
static inline void call_object_genericDestroy_object_destroyBasic(BattleObject *object) {
    release_battle_object_object_genericDestroy(object);
}

/* Destroy a battle object that needs no type-specific cleanup. */
void destroy_basic_object(BattleObject *object) {
    call_object_genericDestroy_object_destroyBasic(object);
}

/* object_destroyBasic(r5 = object); registers and flags are left as object_genericDestroy sets them */
Next object_destroyBasic(void) {
    destroy_basic_object(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_initSpriteAndStartJump_80DE168 ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void set_coordinates_from_panels(BattleObject *battleObject);
JumpMotion init_variant_jump_motion(BattleObject *obj);
void run_object_action(BattleObject *object, u32 slide_old_x);

enum {
    SPRITE_LOAD_FLAGS_battleObject_initSpriteAndStartJump_80DE168 = 0x80,
    JUMPING_OBJECT_SPRITE_CATEGORY = 4,
    JUMPING_OBJECT_SPRITE_INDEX = 0x10,
    JUMPING_OBJECT_SPAWN_ANIMATION = 7,
    PALETTES_PER_VARIANT_battleObject_initSpriteAndStartJump_80DE168 = 3,
    SPAWN_Z_DROP = 0x24,
};

/* Initialise a battle object: load its sprite, pick the animation and palette,
 * place it on its panel, start its jump motion and run its first update.
 * Returns the object that was set up. */
static BattleObject *spawn_jumping_object(BattleObject *obj) {
    ObjectHeader *header = (ObjectHeader *)obj;

    load_object_sprite_sprite_load(SPRITE_LOAD_FLAGS_battleObject_initSpriteAndStartJump_80DE168,
                                   JUMPING_OBJECT_SPRITE_CATEGORY, JUMPING_OBJECT_SPRITE_INDEX, header);
    set_sprite_no_shadow(header);

    obj->Flags &= ~OBJECT_FLAG_VISIBLE;

    obj->CurAnim = JUMPING_OBJECT_SPAWN_ANIMATION;
    obj->CurAnimCopy = JUMPING_OBJECT_SPAWN_ANIMATION;
    set_sprite_animation_sprite_setAnimation(header, JUMPING_OBJECT_SPAWN_ANIMATION);
    load_sprite_animation_data_sprite_loadAnimationData(header);

    /* Param1 selects the colour variant. */
    set_sprite_palette(PALETTES_PER_VARIANT_battleObject_initSpriteAndStartJump_80DE168 * obj->Param1, header);

    /* Face the same way as the object, then snap to its panel. */
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);
    set_coordinates_from_panels(obj);

    /* Z16 is the integer part of the height. */
    obj->Z16 -= SPAWN_Z_DROP;

    u32 jump_speed = init_variant_jump_motion(obj).speed;

    /* State = update, with action, phase and phase-initialised all cleared. */
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;

    run_object_action(obj, jump_speed);
    return obj;
}

void init_jumping_object(u32 init_value, BattleObject *obj) {
    spawn_jumping_object(obj);
}

Next battleObject_initSpriteAndStartJump_80DE168(void) {
    u32 saved_r4 = R4, saved_r7 = R7, return_addr = LR;
    BattleObject *object = spawn_jumping_object(G(BattleObject, R5));
    R4 = saved_r4;
    R5 = (u32)(uintptr_t)object;
    R7 = saved_r7;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_objectRunAction ── */
BattleOverResult check_battle_over(void);
u32 battle_time_stop_flag(void);
DelayTickStatus tick_effect_spawn_delay(BattleObject *obj, u32 *work_value);
MoveStepTickResult object_move_step_tick(BattleObject *obj);
CountedMovementStep step_counted_movement(BattleObject *object, u32 *legLength);
u32 step_slide_movement(BattleObject *object, u32 *delta_y, u32 *old_x, u32 *old_y, bool *carry, bool *overflow);

/* CurAction is a byte offset into the table of action handlers. */
enum { ACTION_SPAWN_DELAY = 0, ACTION_MOVE_STEP = 4, ACTION_COUNTED_MOVEMENT = 8, ACTION_SLIDE_MOVEMENT = 12 };

/* Run one frame of a battle object's current action.
 * If the battle-over check returns nonzero, the object is switched to its destroy state instead.
 * During time stop, nothing happens. */
void run_object_action(BattleObject *object, u32 slide_old_x) {
    BattleOverResult battle = check_battle_over();
    if (battle.result != 0) {
        /* Writes the state and clears the action, phase and phase-initialized bytes. */
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }

    if (battle_time_stop_flag() != 0) {
        return;
    }

    u32 action = object->CurAction;
    /* The handlers receive these as working values; nothing here reads them afterwards. */
    u32 handler = off_80DE1E0[action / sizeof(*off_80DE1E0)];
    u32 battle_state_address = (uintptr_t)battle.battleState;
    bool carry, overflow;

    switch (action) {
    case ACTION_SPAWN_DELAY:
        tick_effect_spawn_delay(object, &handler);
        break;
    case ACTION_MOVE_STEP:
        object_move_step_tick(object);
        break;
    case ACTION_COUNTED_MOVEMENT:
        step_counted_movement(object, &battle_state_address);
        break;
    case ACTION_SLIDE_MOVEMENT:
        step_slide_movement(object, &handler, &slide_old_x, &battle_state_address, &carry, &overflow);
        break;
    default:
        /* past the end of the handler table: never happens */
        break;
    }
}

/* battle_objectRunAction(r5 = battle object) */
Next battle_objectRunAction(void) {
    u32 saved_r4 = R4, saved_r7 = R7, return_addr = LR;
    run_object_action(G(BattleObject, R5), R2);
    R4 = saved_r4;
    R7 = saved_r7;
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_tickTimer60ThenSpawnEffectSetAction4_80DE1F4 ── */
void spawn_ground_effect(u32 enabled, BattleObject *object);

enum {
    DELAY_DONE_FLAG = 0x02, /* object flag bit set when the delay runs out */
    ACTION_AFTER_DELAY = 4
};

/* What the delay tick leaves for its caller besides the work value. */

/* Count down the object's delay timer. When it runs out, set a flag bit on the
 * object, spawn the ground effect and move the object on to action 4, phase 0.
 * work_value gets the remaining time while waiting. When the delay runs out it
 * gets the flag bit before the spawn, and the spawn may then overwrite it. */
DelayTickStatus tick_effect_spawn_delay(BattleObject *obj, u32 *work_value) {
    u32 timer = obj->ExtraByte60 - 1;

    obj->ExtraByte60 = timer;
    *work_value = timer;
    if (timer != 0) {
        return (DelayTickStatus){offsetof(BattleObject, ExtraByte60), timer};
    }

    obj->Flags |= DELAY_DONE_FLAG;
    *work_value = DELAY_DONE_FLAG;
    spawn_ground_effect(1, obj);

    obj->CurAction = ACTION_AFTER_DELAY;
    obj->CurPhase = 0;
    return (DelayTickStatus){0, 0};
}

/* battle_tickTimer60ThenSpawnEffectSetAction4_80DE1F4(r5 = battle object) */
Next battle_tickTimer60ThenSpawnEffectSetAction4_80DE1F4(void) {
    u32 saved_r4 = R4;
    DelayTickStatus status = tick_effect_spawn_delay(G(BattleObject, R5), &R1);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── object_moveStepTick ── */
ObjectPanelUpdate update_object_panels(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
MoveDelayCompare calc_move_delay(BattleObject *object);

enum {
    STOP_ROW_SPAN = 3,                  /* the move ends on this row for direction 0, on row 0 for direction 1 */
    MOVE_DELAY_object_moveStepTick = 4, /* the value object_calcMoveDelay leaves for its caller */
};

/* Advance the object's position by its step speed, update its panels, and when the step finishes,
 * either stop the move or start the move delay. */
MoveStepTickResult object_move_step_tick(BattleObject *obj) {
    u32 direction, stop_row, panel_row;

    /* position += speed */
    obj->YCoord = obj->YCoord + obj->YVelocity;

    update_object_panels(obj);
    update_collision_panels_object_updateCollisionPanels(obj);

    direction = obj->ExtraByte62;
    stop_row = (direction ^ 1) * STOP_ROW_SPAN;
    panel_row = obj->PanelY;

    if (stop_row != panel_row) {
        /* step not finished yet */
        return (MoveStepTickResult){stop_row, panel_row, stop_row - panel_row, stop_row, panel_row};
    }

    if (direction != 1) {
        /* move ended: clear flag, remember final coordinate, wait out the delay */
        obj->ExtraByte65 = 0;
        obj->ExtraWord68 = obj->YCoord;
        obj->CurAction = CUR_ACTION_DELAY_WAIT;
        return (MoveStepTickResult){CUR_ACTION_DELAY_WAIT, 0, CUR_ACTION_DELAY_WAIT, direction, 1};
    }

    /* start the move delay */
    MoveDelayCompare compare = calc_move_delay(obj);
    obj->CurAction = CUR_ACTION_WAIT_TIMER;
    obj->CurPhase = 0;
    return (MoveStepTickResult){0, MOVE_DELAY_object_moveStepTick, 0, compare.lhs, compare.rhs};
}

/* object_moveStepTick(r5 = object) */
Next object_moveStepTick(void) {
    u32 return_addr = LR, saved_r4 = R4, saved_r6 = R6;
    MoveStepTickResult res = object_move_step_tick(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6, LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── object_updateCountedMovement ── */
void update_sine_bob(BattleObject *obj);
ObjectPanelUpdate update_object_panels(BattleObject *obj);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);

enum { ACTION_AFTER_MOVEMENT = 4 };

/* What one step of counted movement leaves for its caller */

/* Move the object for one frame. When the leg is over, turn around, snap X to
 * the current panel and move on to the next action.
 * The leg length is stored before any call, so that a callee may overwrite it. */
CountedMovementStep step_counted_movement(BattleObject *object, u32 *legLength) {
    CountedMovementStep step;
    u8 frames = ++object->ExtraByte60;
    u8 duration = object->ExtraByte63;

    *legLength = duration;

    if (frames != duration) {
        object->XCoord += object->XVelocity;
        update_sine_bob(object);

        ObjectPanelUpdate update = update_object_panels(object);
        step.columnOrAction = update.panel.column;
        step.rowOrFrames = update.panel.row;
        step.zOrOrigin = update.z;
        step.flagValue = update.panel.row;
        step.addend = update.panel.row;
        step.addedTo = 0;
    } else {
        object->ExtraByte62 ^= 1;
        object->YVelocity = -object->YVelocity;

        PanelPos_object_getCoordinatesForPanels position = panel_to_screen_coords(object->PanelX, object->PanelY);
        object->XCoord = position.x;
        object->ExtraByte60 = 0;
        object->CurAction = ACTION_AFTER_MOVEMENT;

        step.columnOrAction = ACTION_AFTER_MOVEMENT;
        step.rowOrFrames = 0;
        step.zOrOrigin = position.y - position.yOffset;
        step.flagValue = ACTION_AFTER_MOVEMENT;
        step.addend = position.yOffset;
        step.addedTo = position.y - position.yOffset;
    }
    return step;
}

/* object_updateCountedMovement(r5 = object); the leg length goes straight to r3 */
Next object_updateCountedMovement(void) {
    CountedMovementStep step = step_counted_movement(G(BattleObject, R5), &R3);
    RETURN_TO_CALLER();
}

/* ── battle_stepSlideMovement ── */
ObjectPanelUpdate update_object_panels(BattleObject *obj);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
void spawn_ground_effect(u32 enabled, BattleObject *object);

enum {
    SLIDE_PANEL_STEP_LIMIT = 2, /* the collision update's last step test compares against this */
    SLIDE_OBJECT_FLAG_CLEARED_WHEN_OVER = 0x02,
    SLIDE_STATE_FINISHED = 8 /* state: finished, with action and phase reset to 0 */
};

/* Advance a sliding battle object by one frame. When no steps are left,
 * run the arrival routine once, then put the object in its finished state.
 * Returns the step's direction code while moving, else the finished state.
 * delta_y, old_x and old_y describe the panel step and are left alone where
 * there is none to report; carry and overflow are the final condition flags. */
u32 step_slide_movement(BattleObject *object, u32 *delta_y, u32 *old_x, u32 *old_y, bool *carry, bool *overflow) {
    if (object->ExtraByte60 != 0) {
        object->ExtraByte60--;
        object->YCoord += object->YVelocity;

        /* Move the object's panel and collision to the new position. */
        update_object_panels(object);
        CollisionPanelsResult collision = update_collision_panels_object_updateCollisionPanels(object);

        u32 step_size = collision.step_size;
        *delta_y = collision.delta_y;
        *old_x = collision.old_x;
        *old_y = collision.old_y;
        *carry = step_size >= SLIDE_PANEL_STEP_LIMIT;
        *overflow =
            (((step_size ^ SLIDE_PANEL_STEP_LIMIT) & (step_size ^ (step_size - SLIDE_PANEL_STEP_LIMIT))) >> 31) != 0;
        return collision.direction;
    }

    if (object->CurPhase == 0) {
        object->CurPhase = 1;
        spawn_ground_effect(object->ExtraByte62, object);
    }

    object->Flags &= ~SLIDE_OBJECT_FLAG_CLEARED_WHEN_OVER;
    object->CurStateActionPhaseAndPhaseInitialized = SLIDE_STATE_FINISHED;

    /* flags of comparing the empty step count with 0 */
    *carry = true;
    *overflow = false;
    *delta_y = SLIDE_OBJECT_FLAG_CLEARED_WHEN_OVER;
    return SLIDE_STATE_FINISHED;
}

Next battle_stepSlideMovement(void) {
    u32 saved_r4 = R4;
    bool carry, overflow;
    step_slide_movement(G(BattleObject, R5), &R1, &R2, &R3, &carry, &overflow);
    R4 = saved_r4;
    cpu.c = carry;
    cpu.v = overflow;
    RETURN_TO_CALLER();
}

/* ── battle_spawnObject200AtPanel ── */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);

enum { SPAWN_OBJECT_INDEX_200 = 0xC8 };

/* Spawn type-3 object 200 on panel (panelX, panelY), on the parent's side and facing
 * the same way. `param` is stored as a byte in the new object's extra variables.
 * spawnArg2 and spawnArg4 are only passed through to the spawner.
 * Returns the parent, which stays the current object for the caller. */
BattleObject *spawn_object200_at_panel(u32 panelX, u32 panelY, u32 spawnArg2, u32 param, u32 spawnArg4,
                                       BattleObject *parent) {
    SpawnedBattleObject spawned = spawn_type3(SPAWN_OBJECT_INDEX_200, panelY, spawnArg2, param, spawnArg4);

    if (spawned.object != NULL) {
        BattleObject *child = spawned.object;

        child->PanelX = panelX;
        child->PanelY = panelY;
        child->ExtraByte60 = param;
        child->AllianceAndDirectionFlip = parent->AllianceAndDirectionFlip;
    }
    return parent;
}

/* battle_spawnObject200AtPanel(r0 = panel X, r1 = panel Y, r2, r3 = param, r4,
 * r5 = parent object) -> r5 = parent object */
Next battle_spawnObject200AtPanel(void) {
    R5 = (u32)(uintptr_t)spawn_object200_at_panel(R0, R1, R2, R3, R4, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initVariantJumpMotion ── */
FrontDirection front_direction_of(BattleObject *obj);

enum {
    /* 40 pixels in 16.16 fixed point: the distance covered by the jump */
    JUMP_DISTANCE = 0x280000,
    /* total amount spread evenly over the frames of the jump */
    JUMP_PHASE_TOTAL = 0x80
};

/* Set up an object's jump from its variant (Param1): the Y velocity comes from a
 * table, the X velocity is that speed toward the object's front, and the duration
 * and per-frame step are derived from the speed. */
JumpMotion init_variant_jump_motion(BattleObject *obj) {
    JumpMotion motion;
    u32 variant = obj->Param1;
    u32 speed = byte_80DE3DC[variant];
    u32 frames;

    obj->YVelocity = speed;
    obj->XVelocity = front_direction_of(obj).facing_multiplier * speed;

    frames = bios_divide(JUMP_DISTANCE, speed).quotient;
    obj->ExtraByte63 = frames;
    if (frames != 0) {
        obj->ExtraByte64 = bios_divide(JUMP_PHASE_TOTAL, frames).quotient;
    }

    obj->ExtraByte62 = 0;
    obj->ExtraByte61 = 0;

    motion.speed = speed;
    motion.noFrames = frames == 0;
    return motion;
}

/* battle_initVariantJumpMotion(r5 = battle object) -> r2, flags c and v */
Next battle_initVariantJumpMotion(void) {
    JumpMotion motion = init_variant_jump_motion(G(BattleObject, R5));
    R2 = motion.speed;
    /* original flags: C set only when the frame count is zero, V always clear */
    SET_FLAGS_CMP(motion.noFrames, 1);
    RETURN_TO_CALLER();
}

/* ── object_updateSineBob ── */

#define BOB_AMPLITUDE 12

/* Advance the object's bob phase and set its Y to the base Y offset by a sine wave. */
void update_sine_bob(BattleObject *obj) {
    /* The stored phase wraps at a byte, but this update's table lookup uses the unwrapped sum. */
    u32 phase = obj->ExtraByte65 + obj->ExtraByte64;
    obj->ExtraByte65 = phase;

    u32 sine = math_sinTable[phase];
    u32 offset = (sine * BOB_AMPLITUDE) << 8;

    /* byte_80DE384 holds the words {1, -1}: bob in the normal or mirrored direction */
    u32 sign = byte_80DE384[obj->ExtraByte62];

    obj->YCoord = obj->ExtraWord68 + offset * sign;
}

/* object_updateSineBob(r5 = object); r5-r7 are left unchanged */
Next object_updateSineBob(void) {
    update_sine_bob(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_spawnEffect2AtGroundIfEnabled_80DE38C ── */
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

enum {
    GROUND_EFFECT_PARAM = 2, /* low byte of the spawn parameter for this effect */
    EFFECT_FACING_SHIFT = 8, /* the facing sits above the low byte */
    GROUND_HEIGHT = 0
};

/* If enabled, spawn effect 2 on the ground below the battle object (same X and Y, Z = 0).
 * Bits 8 and up of the effect parameter hold the object's facing: alliance XOR direction flip.
 * X and Y are full 32-bit coordinates (the members name their low halves). */
void spawn_ground_effect(u32 enabled, BattleObject *object) {
    if (enabled == 0) {
        return;
    }

    u32 facing = object->Alliance ^ object->DirectionFlip;
    u32 x = *(u32 *)&object->X;
    u32 y = *(u32 *)&object->YFraction;

    spawn_effect_object_0(x, y, GROUND_HEIGHT, GROUND_EFFECT_PARAM | (facing << EFFECT_FACING_SHIFT));
}

/* battleObject_spawnEffect2AtGroundIfEnabled_80DE38C(r0 = enabled, r5 = battle object); r4 is preserved for the caller. */
Next battleObject_spawnEffect2AtGroundIfEnabled_80DE38C(void) {
    u32 saved_r4 = R4;
    spawn_ground_effect(R0, G(BattleObject, R5));
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── object_calcMoveDelay ── */

/* BIOS Div (svc 6): returns num / den */
static u32 bios_div_object_calcMoveDelay(u32 num, u32 den) {
    return bios_divide(num, den).quotient;
}

/* Set the object's move delay to distance / |Y velocity| */
MoveDelayCompare calc_move_delay(BattleObject *object) {
    u32 distanceIndex = object->ExtraByte62;
    u32 distance = byte_80DE3D0[distanceIndex];
    u32 speed = object->YVelocity;
    MoveDelayCompare compare = {speed, 0}; /* cmp speed, #0 */

    if ((s32)speed < 0) {
        compare.lhs = 0; /* neg speed (0 - speed) */
        compare.rhs = speed;
        speed = 0u - speed;
    }

    object->ExtraByte60 = bios_div_object_calcMoveDelay(distance, speed);
    return compare;
}

/* object_calcMoveDelay(r5 = battle object) */
Next object_calcMoveDelay(void) {
    MoveDelayCompare compare = calc_move_delay(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── t3_0xc9_80DE404 ── */
void step_paused_sprite(BattleObject *obj);
u32 spawn_variant(BattleObject *obj);
void update_collision_object(BattleObject *object);
void destroy_object_sub_80DE428(BattleObject *object);

/* Per-frame update of a battle object: run the handler for its current state
 * (spawn, collision update or final destroy), then update its sprite while
 * respecting the pause. The values besides the object are handed on to the
 * handlers and the sprite update, which take them as they stood on entry. */
static void update_battle_object_t3_0xc9_80DE404(BattleObject *object, bool carry, bool overflow) {
    switch (object->CurState) {
    case CUR_STATE_INITIALIZE:
        spawn_variant(object);
        break;
    case CUR_STATE_UPDATE:
        update_collision_object(object);
        break;
    case CUR_STATE_DESTROY:
        destroy_object_sub_80DE428(object);
        break;
    default: /* past the end of the table: out of domain */
        break;
    }

    step_paused_sprite(object);
}

/* t3_0xc9_80DE404(r5 = battle object); the object address stays in r5. */
Next t3_0xc9_80DE404(void) {
    u32 object = R5, saved_r4 = R4;
    update_battle_object_t3_0xc9_80DE404(G(BattleObject, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    R5 = object;
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battleObject_finalDestroy_80DE428 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 release_battle_object_object_genericDestroy(BattleObject *object);
/* generated wrapper: object_genericDestroy calls its typed function release_battle_object_object_genericDestroy directly (C values, no guest registers) */
static inline void call_object_genericDestroy_sub_80DE428(BattleObject *object) {
    release_battle_object_object_genericDestroy(object);
}

/* Destroy the battle object (r5 points to it) using the generic object teardown. */
void destroy_object_sub_80DE428(BattleObject *object) {
    call_object_genericDestroy_sub_80DE428(object);
}

/* battleObject_finalDestroy_80DE428(r5 = object); r0-r3, r5-r7 and the flags are as object_genericDestroy leaves them */
Next battleObject_finalDestroy_80DE428(void) {
    destroy_object_sub_80DE428(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── spawn_battleObjectVariant ── */
u32 load_object_sprite_sprite_load(u32 flags2, u32 category, u32 index, ObjectHeader *object);
SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
AnimLoadResult load_sprite_animation_data_sprite_loadAnimationData(ObjectHeader *object);
u32 set_sprite_palette(u32 palette, ObjectHeader *header);
ObjectFlip read_object_flip(BattleObject *obj);
SpriteFlipResult set_sprite_flip_sprite_setFlip(u32 flipMode, u32 object);
void set_coordinates_from_panels(BattleObject *battleObject);
CollisionAlloc create_collision_data(BattleObject *object);
UnscalableResult release_battle_object_memory(BattleObject *obj);
CollisionSetupResult setup_collision_data_reporting_frozen_flags(CollisionData *out_ptr, BattleObject *parent_addr,
                                                                 BattleObject *parent_ptr, u32 table_self,
                                                                 u32 table_target, u32 hit_modifier,
                                                                 u32 *frozen_self_flags);
u32 set_collision_hit_effect(BattleObject *battle_object, u8 hit_effect);
u32 present_collision_data(BattleObject *battle_object);
void init_panel_motion(BattleObject *obj);
u32 spawn_variant_children(BattleObject *parent);
void spawn_effect_at_object_pos(u32 enabled, BattleObject *object);
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
void update_collision_object(BattleObject *object);

enum {
    VARIANT_SPRITE_LOAD_FLAGS_spawn_battleObjectVariant = 0x80,
    VARIANT_SPRITE_CATEGORY_spawn_battleObjectVariant = 4,
    VARIANT_SPRITE_INDEX_spawn_battleObjectVariant = 0x10,
    VARIANT_PALETTES_PER_PARAM = 3,
    VARIANT_HEIGHT_DROP = 0x24,
    VARIANT_SELF_COLLISION_TYPE = 4,
    VARIANT_TARGET_COLLISION_TYPE = 5,
    VARIANT_SPAWN_SOUND = 0xF7,
    VARIANT_SPAWN_SOUND_PARAM = 0
};

/* Spawn setup for a battle object variant (Param1 picks palette, collision type and hit effect). Loads
 * its sprite, creates its collision data, spawns its children and a spawn effect, then switches it to
 * the update state. Frees the object if no collision data is available.
 * savedWord, callerWord, workAddr, spareValue and scratchValue are only handed on to the collision update.
 * Returns the address of the new collision data, or 0 if there was none. */
static u32 set_up_variant(BattleObject *obj) {
    load_object_sprite_sprite_load(VARIANT_SPRITE_LOAD_FLAGS_spawn_battleObjectVariant,
                                   VARIANT_SPRITE_CATEGORY_spawn_battleObjectVariant,
                                   VARIANT_SPRITE_INDEX_spawn_battleObjectVariant, (ObjectHeader *)obj);
    set_sprite_no_shadow((ObjectHeader *)obj);
    obj->Flags |= OBJECT_FLAG_VISIBLE;

    obj->CurAnim = CUR_ANIM_SETTLE;
    obj->CurAnimCopy = BATTLE_OBJ_ANIM_VARIANT_SPAWN;
    set_sprite_animation_sprite_setAnimation((ObjectHeader *)obj, BATTLE_OBJ_ANIM_VARIANT_SPAWN);
    load_sprite_animation_data_sprite_loadAnimationData((ObjectHeader *)obj);

    set_sprite_palette(VARIANT_PALETTES_PER_PARAM * obj->Param1, (ObjectHeader *)obj);
    set_sprite_flip_sprite_setFlip(read_object_flip(obj).flipped, (uintptr_t)obj);
    set_coordinates_from_panels(obj);
    obj->Z16 -= VARIANT_HEIGHT_DROP;

    CollisionData *collision = create_collision_data(obj).data;
    if (collision == NULL) {
        release_battle_object_memory(obj);
        return 0;
    }

    u32 frozenSelfFlags = VARIANT_TARGET_COLLISION_TYPE;
    setup_collision_data_reporting_frozen_flags(collision, obj, obj, VARIANT_SELF_COLLISION_TYPE,
                                                VARIANT_TARGET_COLLISION_TYPE, byte_80DE4C8[obj->Param1],
                                                &frozenSelfFlags);
    collision->Region = 1;

    set_collision_hit_effect(obj, byte_80DE4DC[obj->Param1]);
    present_collision_data(obj);

    init_panel_motion(obj);
    spawn_variant_children(obj);

    spawn_effect_at_object_pos(1, obj);
    play_sound_effect(VARIANT_SPAWN_SOUND, VARIANT_SPAWN_SOUND_PARAM);

    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_UPDATE;
    /* presenting leaves the new collision data as the current one for the update */
    update_collision_object(obj);
    return (uintptr_t)collision;
}

/* Variant spawn setup for callers that have no values of their own to hand on to the collision update.
 * The collision data address passed in is not needed: the update works on the newly created data. */
u32 spawn_variant(BattleObject *obj) {
    return set_up_variant(obj);
}

/* spawn_battleObjectVariant(r5 = object) */
Next spawn_battleObjectVariant(void) {
    u32 savedR4 = R4;
    set_up_variant(G(BattleObject, R5));
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── object_updateCollisions ── */
VerticalMoveResult move_object_vertically(BattleObject *object, u32 saved_context, u32 *panel_result);
CollisionPanelsResult update_travel_leg(BattleObject *obj);
u32 fall_land_and_destroy(BattleObject *obj);
void remove_collision_data_object_removeCollisionData(BattleObject *object);
void spawn_collision_effect(BattleObject *object);
BattleOverResult check_battle_over(void);
u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
u32 battle_time_stop_flag(void);
u32 present_collision_data(BattleObject *battle_object);
HighlightRegionLeftovers highlight_collision_region(BattleObject *object);

enum { ROLLER_REGION_ENDING_HITS = 0xFF800000 }; /* collision flags of hits that end its collision region */

/* CurAction values (byte offsets into the handler table) */
enum { ROLLER_MOVE_TO_END_ROW = 0, ROLLER_SINE_LEG = 4, ROLLER_FALL = 8 };

static void run_roller_action(BattleObject *object) {
    switch (object->CurAction) {
    case ROLLER_MOVE_TO_END_ROW: {
        u32 panel_result;
        move_object_vertically(object, 0, &panel_result);
        break;
    }
    case ROLLER_SINE_LEG:
        update_travel_leg(object);
        break;
    case ROLLER_FALL:
        fall_land_and_destroy(object);
        break;
    default: /* past the handler table */
        break;
    }
}

/* Per-frame update of a moving object: take its collision off the panels, run its current action (not during
 * time stop), put the collision back and highlight its panels. Certain hits take its collision region away;
 * the end of the battle destroys it. */
void update_collision_object(BattleObject *object) {
    remove_collision_data_object_removeCollisionData(object);
    spawn_collision_effect(object);

    if (check_battle_over().result != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
        object->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;
        return;
    }
    if ((object->CollisionDataPtr->FlagsFromCollision & ROLLER_REGION_ENDING_HITS) != 0) {
        clear_collision_region_object_clearCollisionRegion(object);
    }
    if (battle_time_stop_flag() == 0) {
        run_roller_action(object);
    }
    present_collision_data(object);
    highlight_collision_region(object);
}

/* object_updateCollisions(r5 = battle object) */
Next object_updateCollisions(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    update_collision_object(G(BattleObject, R5));
    R4 = saved_r4, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_objectMoveYUntilEndRow_80DE544 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline u32 call_object_setPanelsFromCoordinates_sub_80DE544(BattleObject *obj) {
    return set_panels_from_object(obj);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline void call_object_updateCollisionPanels_sub_80DE544(BattleObject *object) {
    update_collision_panels_object_updateCollisionPanels(object);
}

u32 update_occupied_panel(BattleObject *object);
/* generated wrapper: object_updateOccupiedPanel calls its typed function update_occupied_panel directly (C values, no guest registers) */
static inline void call_object_updateOccupiedPanel_sub_80DE544(BattleObject *object) {
    update_occupied_panel(object);
}

SpeedSignCompare calc_const_div_speed_timer(BattleObject *object);
typedef struct {
    u32 value;
    bool c;
    bool v;
} call_battle_calcConstDivSpeedTimer_result;
/* generated wrapper: battle_calcConstDivSpeedTimer calls its typed function calc_const_div_speed_timer directly (C values, no guest registers) */
static inline call_battle_calcConstDivSpeedTimer_result call_battle_calcConstDivSpeedTimer(BattleObject *object) {
    SpeedSignCompare result = calc_const_div_speed_timer(object);
    return (call_battle_calcConstDivSpeedTimer_result){
        0x62, (u32)result.lhs >= (u32)result.rhs,
        ((((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs - (u32)result.rhs))) >> 31) != 0};
}

enum { LAST_PANEL_ROW_STEP = 3 };

static const u32 signed_min_bits = 0x80000000u;
static const u32 signed_max_bits = 0x7FFFFFFFu;
static const u32 unsigned_max_bits = 0xFFFFFFFFu;

/* Pick two addends whose sum sets the requested carry and overflow. */
static void encode_carry_overflow_sub_80DE544(VerticalMoveResult *result, bool carry, bool overflow) {
    if (carry) {
        result->add_lhs = overflow ? signed_min_bits : unsigned_max_bits;
        result->add_rhs = overflow ? signed_min_bits : 1;
    } else {
        result->add_lhs = overflow ? signed_max_bits : 0;
        result->add_rhs = overflow ? 1 : 0;
    }
}

/* Move vertically until the object reaches the end row for its direction. */
VerticalMoveResult move_object_vertically(BattleObject *object, u32 saved_context, u32 *panel_result) {
    object->YCoord += object->YVelocity;

    *panel_result = call_object_setPanelsFromCoordinates_sub_80DE544(object);
    call_object_updateCollisionPanels_sub_80DE544(object);
    call_object_updateOccupiedPanel_sub_80DE544(object);

    u32 end_row = (object->ExtraByte64 ^ 1) * LAST_PANEL_ROW_STEP;
    u32 panel_y = object->PanelY;

    if (end_row != panel_y) {
        VerticalMoveResult result = {end_row, panel_y, saved_context};
        result.nz_value = end_row - panel_y;
        encode_carry_overflow_sub_80DE544(&result, end_row >= panel_y, false);
        return result;
    }

    u32 going_up = object->ExtraByte64;
    if (going_up != 1) {
        /* Save the bottom position and reset the animation timer. */
        object->ExtraByte67 = 0;
        object->ExtraWord68 = object->YCoord;
        object->CurAction = CUR_ACTION_WAIT_ANIM;

        VerticalMoveResult result = {CUR_ACTION_WAIT_ANIM, 0, saved_context};
        result.nz_value = CUR_ACTION_WAIT_ANIM;
        encode_carry_overflow_sub_80DE544(&result, going_up >= 1, false);
        return result;
    }

    /* At the top, calculate the delay from the vertical speed. */
    call_battle_calcConstDivSpeedTimer_result timer = call_battle_calcConstDivSpeedTimer(object);
    object->CurAction = CUR_ACTION_DELAY_WAIT;
    object->CurPhase = 0;

    VerticalMoveResult result = {0, timer.value, saved_context};
    result.nz_value = 0;
    encode_carry_overflow_sub_80DE544(&result, timer.c, timer.v);
    return result;
}

Next battle_objectMoveYUntilEndRow_80DE544(void) {
    u32 saved_r5 = R5;
    u32 panel_result;
    VerticalMoveResult result = move_object_vertically(G(BattleObject, R5), R4, &panel_result);
    R1 = result.r1;
    R4 = result.r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── battle_objectTickSineMoveLeg_80DE594 ── */
u32 get_fifth_of_max(s32 value, s32 max);
void apply_sine_wave_y(BattleObject *object);
u32 set_panels_from_object(BattleObject *obj);
u32 update_occupied_panel(BattleObject *object);
PanelPos_object_getCoordinatesForPanels panel_to_screen_coords(u32 column, u32 row);
CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);

/* Advance one frame of a back-and-forth leg: animate and move the object while
 * the leg is running; at its end, turn around, snap to the panel and go back to
 * action 0. Either way, refresh the collision panels.
 * Object-specific fields of this attack object:
 *   ExtraByte62: frames spent on the current leg
 *   ExtraByte64: travel direction, 0 or 1, flipped at the end of each leg
 *   ExtraByte65: length of a leg in frames */
CollisionPanelsResult update_travel_leg(BattleObject *obj) {
    u32 timer = obj->ExtraByte62 + 1;
    obj->ExtraByte62 = timer;
    u32 duration = obj->ExtraByte65;

    if (timer != duration) {
        u32 step = get_fifth_of_max(timer, duration);

        /* Per direction: a base animation, then count up (+1) or down (-1) from it. */
        u32 direction = obj->ExtraByte64;
        u32 base_anim = dword_80DE608[direction];
        u32 anim_sign = byte_80DE610[direction];
        obj->CurAnim = step * anim_sign + base_anim;

        u32 x_velocity = obj->XVelocity;
        obj->XCoord = obj->XCoord + x_velocity;

        apply_sine_wave_y(obj);
        set_panels_from_object(obj);
        update_occupied_panel(obj);
    } else {
        /* Turn around for the next leg. */
        obj->ExtraByte64 ^= 1;
        obj->YVelocity = 0 - obj->YVelocity;

        u32 panel_x = obj->PanelX;
        u32 panel_y = obj->PanelY;
        obj->XCoord = panel_to_screen_coords(panel_x, panel_y).x;

        obj->ExtraByte62 = 0;
        obj->CurAction = 0;
    }

    return update_collision_panels_object_updateCollisionPanels(obj);
}

/* battle_objectTickSineMoveLeg_80DE594(r5 = battle object, r7 = its collision data) */
Next battle_objectTickSineMoveLeg_80DE594(void) {
    u32 saved_r5 = R5, return_addr = LR, caller_r4 = R4, caller_r6 = R6;
    CollisionPanelsResult panels = update_travel_leg(G(BattleObject, R5));
    R1 = (R1 & ~panels.done_mask) | panels.delta_y, R4 = caller_r4;
    R6 = caller_r6, LR = return_addr, R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── object_fallLandAndDestroy ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_panels_from_object(BattleObject *obj);
/* generated wrapper: object_setPanelsFromCoordinates calls its typed function set_panels_from_object directly (C values, no guest registers) */
static inline void call_object_setPanelsFromCoordinates_object_fallLandAndDestroy(BattleObject *obj) {
    set_panels_from_object(obj);
}

CollisionPanelsResult update_collision_panels_object_updateCollisionPanels(BattleObject *object);
/* generated wrapper: object_updateCollisionPanels calls its typed function update_collision_panels_object_updateCollisionPanels directly (C values, no guest registers) */
static inline void call_object_updateCollisionPanels_object_fallLandAndDestroy(BattleObject *object) {
    update_collision_panels_object_updateCollisionPanels(object);
}

u32 update_occupied_panel(BattleObject *object);
void spawn_effect_at_object_pos(u32 enabled, BattleObject *object);

u32 clear_collision_region_object_clearCollisionRegion(BattleObject *battle_object);
/* generated wrapper: object_clearCollisionRegion calls its typed function clear_collision_region_object_clearCollisionRegion directly (C values, no guest registers) */
static inline void call_object_clearCollisionRegion_object_fallLandAndDestroy(BattleObject *battle_object) {
    clear_collision_region_object_clearCollisionRegion(battle_object);
}

#define FALL_FLAG_VISIBLE 0x02 /* visibility bit in the object header flags */

/* Move a falling object for one frame. Once the fall timer has run out, spawn
 * the landing effect (once), then remove the object from the field.
 * While falling, returns the value left by the occupied panel update; on
 * landing, returns the visibility bit that was cleared. */
u32 fall_land_and_destroy(BattleObject *obj) {
    u8 framesLeft = obj->ExtraByte62;

    if (framesLeft != 0) {
        /* still falling */
        obj->ExtraByte62 = framesLeft - 1;
        obj->YCoord = obj->YCoord + obj->YVelocity;
        call_object_setPanelsFromCoordinates_object_fallLandAndDestroy(obj);
        call_object_updateCollisionPanels_object_fallLandAndDestroy(obj);

        return update_occupied_panel(obj);
    }

    /* landed: the effect is only spawned the first time through */
    if (obj->CurPhase == 0) {
        obj->CurPhase = 1;
        spawn_effect_at_object_pos(obj->ExtraByte64, obj);
    }

    call_object_clearCollisionRegion_object_fallLandAndDestroy(obj);
    obj->Flags = obj->Flags & ~OBJECT_FLAG_VISIBLE;
    obj->CurStateActionPhaseAndPhaseInitialized = CUR_STATE_DESTROY;

    return FALL_FLAG_VISIBLE;
}

/* object_fallLandAndDestroy(r5 = object, r7) */
Next object_fallLandAndDestroy(void) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    R1 = fall_land_and_destroy(G(BattleObject, R5));
    R4 = savedR4;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── object_spawnAttackProjectile ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpawnedBattleObject spawn_type3(u32 index, u32 x, u32 y, u32 z, u32 params);
/* generated wrapper: object_spawnType3 calls its typed function spawn_type3 directly (C values, no guest registers) */
static inline BattleObject *call_object_spawnType3_object_spawnAttackProjectile(u32 index, u32 x, u32 y, u32 z,
                                                                                u32 params) {
    return G(BattleObject, spawn_type3(index, x, y, z, params).object);
}

/* Object type 3 index of the attack projectile spawned here. */
#define ATTACK_PROJECTILE_ID 0xC9

/* Spawn an attack projectile for `owner` on panel (panelX, panelY) with the given element.
 * If an object slot was free, the projectile also takes the damage word and the owner's
 * alliance and facing. spawnArg3 and spawnArg4 are only forwarded to the spawner. */
AttackProjectileResult spawn_attack_projectile(u32 panelX, u32 panelY, u32 element, u32 spawnArg3, u32 spawnArg4,
                                               BattleObject *owner, u32 damage) {
    AttackProjectileResult result = {panelX, element};

    BattleObject *projectile = call_object_spawnType3_object_spawnAttackProjectile(ATTACK_PROJECTILE_ID, panelY,
                                                                                   element, spawnArg3, spawnArg4);

    if (projectile != NULL) {
        projectile->PanelX = panelX;
        projectile->PanelY = panelY;
        projectile->Element = element;
        projectile->DamageAndStaminaDamageCounterDisabler = damage;

        result.elementOrFlip = owner->AllianceAndDirectionFlip;
        projectile->AllianceAndDirectionFlip = result.elementOrFlip;
    }
    return result;
}

/* object_spawnAttackProjectile(r0 = panel X, r1 = panel Y, r2 = element, r3, r4 = spawner args,
 * r5 = owner object, r6 = damage word) */
Next object_spawnAttackProjectile(void) {
    u32 ownerAddr = R5;
    AttackProjectileResult result = spawn_attack_projectile(R0, R1, R2, R3, R4, G(BattleObject, ownerAddr), R6);
    R1 = result.panelX;
    R3 = result.elementOrFlip;
    R5 = ownerAddr;
    RETURN_TO_CALLER();
}

/* ── object_initPanelMotion ── */
FrontDirection front_direction_of(BattleObject *obj);

enum {
    PANEL_WIDTH_PIXELS_16_16 = 0x280000, /* 40 pixels in 16.16 fixed point */
    PANEL_PROGRESS_UNIT = 0x80
};

/* Start an object moving panel by panel in the direction it faces.
 * Param1 selects the speed. */
void init_panel_motion(BattleObject *obj) {
    u32 panel_x = obj->PanelX;
    u32 panel_y = obj->PanelY;
    obj->ExtraByte60 = panel_x; /* starting panel */
    obj->ExtraByte61 = panel_y;

    u32 speed_index = obj->Param1;
    u32 speed = byte_80DE3DC[speed_index];

    /* Y velocity gets the raw speed; X velocity is signed by facing direction. */
    obj->YVelocity = speed;
    u32 facing = front_direction_of(obj).facing_multiplier;
    obj->XVelocity = facing * speed;

    u32 frames_per_panel = bios_divide(PANEL_WIDTH_PIXELS_16_16, speed).quotient;
    obj->ExtraByte65 = frames_per_panel;
    if (frames_per_panel != 0) {
        u32 progress_per_frame = bios_divide(PANEL_PROGRESS_UNIT, frames_per_panel).quotient;
        obj->ExtraByte66 = progress_per_frame;
    }

    obj->ExtraByte64 = 0;
    obj->ExtraByte62 = 0;
    obj->ExtraByte63 = 0;
}

/* object_initPanelMotion(r5 = battle object) */
Next object_initPanelMotion(void) {
    init_panel_motion(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_sineWaveYMotion ── */

#define SINE_WAVE_AMPLITUDE 12

/* Bob the object up and down: advance its wave angle and set Y to its
 * base height plus a sine offset. */
void apply_sine_wave_y(BattleObject *object) {
    /* The table is indexed with the sum before it is cut to a byte for storage. */
    u32 angle = object->ExtraByte67 + object->ExtraByte66;
    object->ExtraByte67 = angle;

    u32 sine = math_sinTable[angle];
    u32 direction = byte_80DE704[object->ExtraByte64]; /* +1 or -1 */
    u32 offset = ((sine * SINE_WAVE_AMPLITUDE) << 8) * direction;

    u32 base_y = object->ExtraWord68;
    object->YCoord = base_y + offset;
}

/* object_sineWaveYMotion(r5 = battle object) */
Next object_sineWaveYMotion(void) {
    apply_sine_wave_y(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_spawnEffectAtObjectPos ── */
BattleObject *spawn_effect_object_0(u32 x, u32 y, u32 z, u32 params);

#define SPAWN_EFFECT_ID 2 /* effect type passed to the EffectObject spawner */

/* Spawn effect #2 on the floor under a battle object, mirrored to match the way
 * the object faces. Does nothing when `enabled` is zero. */
void spawn_effect_at_object_pos(u32 enabled, BattleObject *object) {
    if (enabled == 0) {
        return;
    }

    /* Facing = side of the field, inverted if the object is direction-flipped. */
    u32 flip = object->Alliance ^ object->DirectionFlip;
    u32 x = object->XCoord;
    u32 y = object->YCoord;

    /* The object's height is ignored: the effect is always placed at Z = 0.
     * The last argument packs the effect ID (low byte) and the flip (next byte). */
    spawn_effect_object_0(x, y, 0, SPAWN_EFFECT_ID | (flip << 8));
}

/* battle_spawnEffectAtObjectPos(r0 = enabled, r5 = battle object)
 * r2, r3, C and V are left as the spawner (if called) leaves them. */
Next battle_spawnEffectAtObjectPos(void) {
    u32 savedR4 = R4; /* the spawner takes an argument in r4, which callers expect to keep */
    u32 savedR5 = R5; /* callers keep their current object across the spawn */
    spawn_effect_at_object_pos(R0, G(BattleObject, R5));
    R4 = savedR4;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── object_updateOccupiedPanel ── */
u32 set_collision_region_object_setCollisionRegion(BattleObject *object, u8 region);
void change_solid_panel_by_param(s32 panelX, s32 panelY, BattleObject *object);

enum {
    OCCUPYING_COLLISION_REGION = 1 /* collision region set after claiming a new panel */
};

/* When the object has moved to a new panel, give the old panel its solid type back, remember the new one and rebuild
 * the object's collision region. Returns the object's row if it has not moved, or else its collision data address. */
u32 update_occupied_panel(BattleObject *object) {
    u8 old_x = object->ExtraByte60;
    u8 old_y = object->ExtraByte61;
    if (object->PanelX == old_x && object->PanelY == old_y) {
        return old_y;
    }
    change_solid_panel_by_param(old_x, old_y, object);
    object->ExtraByte60 = object->PanelX;
    object->ExtraByte61 = object->PanelY;
    return set_collision_region_object_setCollisionRegion(object, OCCUPYING_COLLISION_REGION);
}

/* object_updateOccupiedPanel(r5 = battle object) -> r1 */
Next object_updateOccupiedPanel(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    R1 = update_occupied_panel(G(BattleObject, R5));
    R4 = saved_r4, R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── object_changeSolidPanelType ── */
u32 object_panelSolidBits(u32 object, u32 position);
u32 set_panel_type_object_setPanelType(u32 panel_x, u32 panel_y, u32 type);

enum { FIELD_LAST_COLUMN_object_changeSolidPanelType = 6, FIELD_LAST_ROW = 3, NO_PANEL_CHANGE = 0xFF };

/* If the panel at (panelX, panelY) is on the field and solid, turn it into the panel type selected by
 * the object's Param1. */
void change_solid_panel_by_param(s32 panelX, s32 panelY, BattleObject *object) {
    /* the field is 6 x 3 panels, numbered from 1 */
    if (panelX <= 0 || panelX > FIELD_LAST_COLUMN_object_changeSolidPanelType) {
        return;
    }
    if (panelY <= 0 || panelY > FIELD_LAST_ROW) {
        return;
    }

    if (object_panelSolidBits(panelX, panelY) == 0) {
        return;
    }

    /* table of new panel types, indexed by Param1; 0xFF means leave the panel alone */
    const u8 *typeTable = dword_80DE79C;
    u32 panelType = typeTable[object->Param1];
    if (panelType == NO_PANEL_CHANGE) {
        return;
    }

    set_panel_type_object_setPanelType(panelX, panelY, panelType);
}

Next object_changeSolidPanelType(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    change_solid_panel_by_param((s32)R0, (s32)R1, G(BattleObject, R5));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_calcConstDivSpeedTimer ── */
/* battle_calcConstDivSpeedTimer: work out how many frames a battle object needs to cover
 * a fixed distance at its current Y speed (distance / |Y velocity|). */

enum {
    SPEED_TIMER_OFFSET = 0x62, /* object byte that receives the frame count */
};

/* The operands of the last CMP/NEG, which callers see in the C and V flags. */

SpeedSignCompare calc_const_div_speed_timer(BattleObject *object) {
    u32 distance_index = object->ExtraByte64;
    u32 distance = byte_80DE7C0[distance_index];
    u32 speed = object->YVelocity;
    SpeedSignCompare sign_check = {speed, 0};

    if ((s32)speed < 0) {
        /* moving in the negative direction: negate (0 - velocity) to get the speed */
        sign_check.lhs = 0;
        sign_check.rhs = speed;
        speed = 0 - speed;
    }

    object->ExtraByte62 = bios_divide(distance, speed).quotient;
    return sign_check;
}

/* battle_calcConstDivSpeedTimer(r5 = battle object) */
Next battle_calcConstDivSpeedTimer(void) {
    SpeedSignCompare sign_check = calc_const_div_speed_timer(G(BattleObject, R5));
    R1 = SPEED_TIMER_OFFSET;
    SET_FLAGS_CMP(sign_check.lhs, sign_check.rhs);
    RETURN_TO_CALLER();
}

/* ── spawn_battleObjectVariantChildren ── */
BattleObject *spawn_object200_at_panel(u32 panelX, u32 panelY, u32 spawnArg2, u32 param, u32 spawnArg4,
                                       BattleObject *parent);

#define VARIANT_CHILD_COUNT 4

/* Spawn the four child objects of a battle object at the parent's panel.
 * byte_80DE3F4 holds four child types for each variant (the parent's Param1).
 * Returns the final child index, which is left as an output of the function. */
u32 spawn_variant_children(BattleObject *parent) {
    const u8 *childTypes = &byte_80DE3F4[parent->Param1 * VARIANT_CHILD_COUNT];
    u32 child;

    for (child = 0; child != VARIANT_CHILD_COUNT; child++) {
        u32 type = childTypes[child];
        u32 panelX = parent->PanelX;
        u32 panelY = parent->PanelY;
        u32 variant = parent->Param1;

        /* the next iteration reads from the object the spawn hands back as parent */
        parent = spawn_object200_at_panel(panelX, panelY, child, type, variant, parent);
    }
    return child;
}

/* spawn_battleObjectVariantChildren(r5 = parent object) -> r2; r4 and r5 are preserved */
Next spawn_battleObjectVariantChildren(void) {
    u32 savedR4 = R4;
    BattleObject *parent = G(BattleObject, R5);
    R2 = spawn_variant_children(parent);
    R4 = savedR4;
    R5 = (u32)(uintptr_t)parent;
    RETURN_TO_CALLER();
}
