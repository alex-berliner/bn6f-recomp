/*
 * asm32_811CAEC.c: readable functions of bn6f asm32.s, from 0x0811CAEC, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── battleObject_runFloatingAnim_811CAEC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_getUnk0cPtr(S2008450 *battleObject);
/* generated wrapper: battleObject_getUnk_0cPtr_811CC68 calls its typed function battleObject_getUnk0cPtr directly (C values, no guest registers) */
static inline Rec_update_battle_object_state_record *call_battleObject_getUnk_0cPtr_811CC68_battleObject_runFloatingAnim_811CAEC(S2008450 *battleObject) {
    return G(Rec_update_battle_object_state_record, battleObject_getUnk0cPtr(battleObject));
}

typedef struct { u32 r4, r5, r6, r7; } call_sprite_setScaleParameters_result_battleObject_runFloatingAnim_811CAEC;
/* register form: generated wrapper: sprite_setScaleParameters has no typed C interface yet */
static inline call_sprite_setScaleParameters_result_battleObject_runFloatingAnim_811CAEC call_sprite_setScaleParameters_battleObject_runFloatingAnim_811CAEC(u32 r0, u32 r1, u32 r2, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(sprite_setScaleParameters);
    return (call_sprite_setScaleParameters_result_battleObject_runFloatingAnim_811CAEC){ R4, R5, R6, R7 };
}

SpriteCoords sprite_get_coordinates(BattleObject *sprite);
typedef struct { u32 value; u32 value2; } call_sprite_getCoordinates_result;
/* generated wrapper: sprite_getCoordinates calls its typed function sprite_get_coordinates directly (C values, no guest registers) */
static inline call_sprite_getCoordinates_result call_sprite_getCoordinates(BattleObject *sprite) {
    SpriteCoords result = sprite_get_coordinates(sprite);
    return (call_sprite_getCoordinates_result){ (u32)result.x, (u32)result.y };
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_battleObject_runFloatingAnim_811CAEC(u32 x, u32 y, BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

void add_to_counter_at_0C(u32 amount, S2008450 *object);
/* generated wrapper: counter_addU32_r5Plus0C_811CC60 calls its typed function add_to_counter_at_0C directly (C values, no guest registers) */
static inline void call_counter_addU32_r5Plus0C_811CC60_battleObject_runFloatingAnim_811CAEC(u32 amount, S2008450 *object) {
    add_to_counter_at_0C(amount, object);
}

/* battleObject_runFloatingAnim_811CAEC: one frame of a floating battle-object animation.
 * The first frame copies the animation setup from the object's config table.
 * Each frame then advances the phase, scales the sin/cos offsets by it, shrinks the
 * radius toward 0, moves the sprite, and counts the timer down. When the timer runs
 * out, the animation ends and a counter is bumped. */

#define FLOAT_ANIM_STARTED        0x09  /* u8:  0 until the first frame sets it to 1 */
#define FLOAT_ANIM_TIMER          0x10  /* s32: frames left */
#define FLOAT_ANIM_PHASE          0x14  /* u16: angle accumulator */
#define FLOAT_ANIM_SPEED          0x16  /* u16: added to phase each frame */
#define FLOAT_ANIM_SPEED_ACCEL    0x18  /* u16: added to speed each frame */
#define FLOAT_ANIM_RADIUS         0x1A  /* u16: amplitude, clamped at 0 */
#define FLOAT_ANIM_RADIUS_STEP    0x1C  /* u16: subtracted from radius each frame */
#define FLOAT_ANIM_STEP_ACCEL     0x1E  /* u16: added to radius step each frame */

#define FLOAT_CFG_TIMER           0x02  /* config table offsets */
#define FLOAT_CFG_ANGLE           0x04
#define FLOAT_CFG_SPEED           0x06
#define FLOAT_CFG_SPEED_ACCEL     0x08
#define FLOAT_CFG_RADIUS_STEP     0x0A
#define FLOAT_CFG_STEP_ACCEL      0x0C

#define FLOAT_ANIM_END_COUNTER_VALUE 0x0E  /* passed to the counter when the float ends */

typedef struct {
    u32 done;  /* 1 when the animation ended this frame, else 0 */
    u32 obj;   /* the object pointer after this frame (r5) */
} FloatingAnimResult;

/* First-frame setup: mark the animation started and load its timer, speed and radius step. */
static void float_anim_start(S2008450 *obj) {
    Rec_update_battle_object_state_record *cfg;

    obj->CurAction = 1;
    cfg = call_battleObject_getUnk_0cPtr_811CC68_battleObject_runFloatingAnim_811CAEC(obj);
    obj->FrameTimer = cfg->unk_02;
    obj->TargetPos = cfg->unk_06;
    obj->SpeedStep = cfg->unk_08;
    obj->RadiusStep = cfg->unk_0A;
    obj->RadiusStepAccel = cfg->unk_0C;
}

static FloatingAnimResult battle_object_run_floating_anim(S2008450 *obj) {
    FloatingAnimResult result;
    call_sprite_getCoordinates_result coords;
    Rec_update_battle_object_state_record *cfg; u32 angle, phase, radius, scale;
    u32 sin_offset, cos_offset, x, y;
    u32 timer_before;
    s32 radius_diff;

    if (obj->CurAction == 0)
        float_anim_start(obj);

    /* Look up this frame's sin/cos for the configured angle. */
    cfg = call_battleObject_getUnk_0cPtr_811CC68_battleObject_runFloatingAnim_811CAEC(obj);
    angle = cfg->unk_04;
    sin_offset = (s16)math_sinTable[angle];
    cos_offset = math_cosTable[angle];

    /* Advance the phase, then scale the offsets by it (>> 4). */
    phase = (u32)(u16)obj->TargetPos + (u32)(u16)obj->PosY;
    obj->PosY = phase;
    sin_offset = (s32)(sin_offset * phase) >> 4;
    cos_offset = (s32)(cos_offset * phase) >> 4;

    /* Shrink the radius toward 0 and apply it as the sprite scale. */
    radius_diff = obj->Radius
                - (u32)obj->RadiusStep;
    if (radius_diff < 0)
        radius_diff = 0;
    radius = radius_diff;
    obj->Radius = radius;
    scale = radius >> 8;
    obj = G(S2008450, call_sprite_setScaleParameters_battleObject_runFloatingAnim_811CAEC(0, scale, scale, (u32)(uintptr_t)obj).r5);

    /* Accelerate the speed and the radius step. */
    obj->TargetPos = (u32)(u16)obj->TargetPos + (u32)obj->SpeedStep;
    obj->RadiusStep = (u32)obj->RadiusStep + (u32)obj->RadiusStepAccel;

    /* Place the sprite at its base position plus the swing offsets. */
    coords = call_sprite_getCoordinates(G(BattleObject, obj));
    x = (s32)((coords.value << 16) + sin_offset) >> 16;
    y = (s32)((coords.value2 << 16) + cos_offset) >> 16;
    call_sprite_setCoordinates_battleObject_runFloatingAnim_811CAEC(x, y, G(BattleObject, obj));

    /* Count the timer down. The branch tests the value before the decrement. */
    timer_before = obj->FrameTimer;
    obj->FrameTimer = timer_before - 1;
    if ((s32)timer_before >= 1) {
        result.done = 0;
    } else {
        /* Timer expired: end the animation and notify the counter. */
        obj->CurAction = 0;
        obj->FrameTimer = 0;
        call_counter_addU32_r5Plus0C_811CC60_battleObject_runFloatingAnim_811CAEC(FLOAT_ANIM_END_COUNTER_VALUE, obj);
        result.done = 1;
    }
    result.obj = (u32)(uintptr_t)obj;
    return result;
}

Next battleObject_runFloatingAnim_811CAEC(void) {
    FloatingAnimResult res = battle_object_run_floating_anim(G(S2008450, R5));
    R5 = res.obj;
    SET_FLAGS_NZ(res.done);
    RETURN_TO_CALLER();
}

/* ── timerCountdown_step_811CBA0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_getUnk0cPtr(S2008450 *battleObject);
/* generated wrapper: battleObject_getUnk_0cPtr_811CC68 calls its typed function battleObject_getUnk0cPtr directly (C values, no guest registers) */
static inline Rec_update_battle_object_state_record *call_battleObject_getUnk_0cPtr_811CC68_timerCountdown_step_811CBA0(S2008450 *battleObject) {
    return G(Rec_update_battle_object_state_record, battleObject_getUnk0cPtr(battleObject));
}

void add_to_counter_at_0C(u32 amount, S2008450 *object);
/* generated wrapper: counter_addU32_r5Plus0C_811CC60 calls its typed function add_to_counter_at_0C directly (C values, no guest registers) */
static inline void call_counter_addU32_r5Plus0C_811CC60_timerCountdown_step_811CBA0(u32 amount, S2008450 *object) {
    add_to_counter_at_0C(amount, object);
}

/* Per-object countdown timer. Byte +9 is the "running" flag and word +0x10 is the
 * remaining count. On first use the count is loaded from a halfword in the object's
 * data (via battleObject_getUnk_0cPtr_811CC68). Each step decrements the count. When it
 * runs out, the flag and count are cleared and the counter is advanced by 4.
 * Returns 1 when the timer has expired this step, else 0. */
#define TIMER_ACTIVE_OFFSET 9
#define TIMER_COUNT_OFFSET  0x10
#define TIMER_EXPIRE_COUNTER_AMOUNT 4

static u32 timer_countdown_step(S2008450 *obj) {
    /* First step after reset: start the timer from the object's configured value. */
    if (obj->CurAction == 0) {
        obj->CurAction = 1;
        Rec_update_battle_object_state_record *config = call_battleObject_getUnk_0cPtr_811CC68_timerCountdown_step_811CBA0(obj);
        obj->FrameTimer = config->unk_02;
    }

    /* Count down. The branch tests the value before the decrement: continue while it was >= 1. */
    s32 remaining = obj->FrameTimer;
    obj->FrameTimer = remaining - 1u;
    if (remaining >= 1)
        return 0;

    /* Expired: stop the timer, reset the count, and advance the counter. */
    obj->CurAction = 0;
    obj->FrameTimer = 0;
    call_counter_addU32_r5Plus0C_811CC60_timerCountdown_step_811CBA0(TIMER_EXPIRE_COUNTER_AMOUNT, obj);
    return 1;
}

/* timerCountdown_step_811CBA0: inputs r5 lr; outputs nz; clobbers c v r0 r1 lr; preserved - */
Next timerCountdown_step_811CBA0(void) {
    u32 expired = timer_countdown_step(G(S2008450, R5));
    SET_FLAGS_NZ(expired);
    RETURN_TO_CALLER();
}

/* ── battle_matchTrackedSpriteAndShrink_811CBD0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_getUnk0cPtr(S2008450 *battleObject);
/* generated wrapper: battleObject_getUnk_0cPtr_811CC68 calls its typed function battleObject_getUnk0cPtr directly (C values, no guest registers) */
static inline Rec_update_battle_object_state_record *call_battleObject_getUnk_0cPtr_811CC68_battle_matchTrackedSpriteAndShrink_811CBD0(S2008450 *battleObject) {
    return G(Rec_update_battle_object_state_record, battleObject_getUnk0cPtr(battleObject));
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_battle_matchTrackedSpriteAndShrink_811CBD0(u32 x, u32 y, u32 sprite) {
    set_sprite_coordinates(x, y, G(BattleObject, sprite));
}

u32 set_scale_parameters(u32 affine_arg0, u32 affine_arg1, u32 affine_arg2, ObjectHeader *object);
/* generated wrapper: sprite_setScaleParameters calls its typed function set_scale_parameters directly (C values, no guest registers) */
static inline void call_sprite_setScaleParameters(u32 affine_arg0, u32 affine_arg1, u32 affine_arg2, ObjectHeader *object) {
    set_scale_parameters(affine_arg0, affine_arg1, affine_arg2, object);
}

void add_to_counter_at_0C(u32 amount, S2008450 *object);
/* generated wrapper: counter_addU32_r5Plus0C_811CC60 calls its typed function add_to_counter_at_0C directly (C values, no guest registers) */
static inline void call_counter_addU32_r5Plus0C_811CC60_battle_matchTrackedSpriteAndShrink_811CBD0(u32 amount, S2008450 *object) {
    add_to_counter_at_0C(amount, object);
}

/* Snap this object to the tracked battle object's position, copy its two
 * halfwords into this object, then shrink the sprite by the high byte of the
 * second halfword and bump the counter. Returns 1. */
static u32 match_tracked_sprite_and_shrink(S2008450 *object) {
    /* Position the sprite at the tracked object's signed x/y. */
    Rec_update_battle_object_state_record *tracked = call_battleObject_getUnk_0cPtr_811CC68_battle_matchTrackedSpriteAndShrink_811CBD0(object);
    u32 pos_x = (s16)tracked->unk_02;
    u32 pos_y = (s16)tracked->unk_04;
    call_sprite_setCoordinates_battle_matchTrackedSpriteAndShrink_811CBD0(pos_x, pos_y, (u32)(uintptr_t)object);

    /* Copy the tracked object's halfwords at +6 and +8 into this object's +0x14 and +0x1A. */
    tracked = call_battleObject_getUnk_0cPtr_811CC68_battle_matchTrackedSpriteAndShrink_811CBD0(object);
    u16 field6 = tracked->unk_06;
    u16 field8 = tracked->unk_08;
    object->PosY = field6;
    object->Radius = field8;

    /* Scale by the high byte of the copied value. */
    u32 scale = field8 >> 8;
    call_sprite_setScaleParameters(0, scale, scale, (ObjectHeader *)object);

    /* Advance the counter by 10 for this object. */
    call_counter_addU32_r5Plus0C_811CC60_battle_matchTrackedSpriteAndShrink_811CBD0(0x0A, object);
    return 1;
}

/* battle_matchTrackedSpriteAndShrink_811CBD0: r5 = object -> nz set from r0 = 1 */
Next battle_matchTrackedSpriteAndShrink_811CBD0(void) {
    R0 = match_tracked_sprite_and_shrink(G(S2008450, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── object_setStateHandlerAndReturnOne_811CC02 ── */
/* Typed function the game's state-handler installer is built on. The callee is
 * the typed object_set_state_handler, called directly (no register wrapper). */
u32 object_set_state_handler(BattleObject *object);

/* Installs the object's state handler (object_SetStateHandler_811CC4E), then
 * returns 1. The object is passed in and not modified by this path. */
static u32 set_state_handler_and_return_one(BattleObject *object) {
    object_set_state_handler(object);
    return 1;
}

/* object_setStateHandlerAndReturnOne_811CC02(object) -> 1, flags from that result.
 * The object value is left as it was on entry, so the adapter writes no R5. */
Next object_setStateHandlerAndReturnOne_811CC02(void) {
    R0 = set_state_handler_and_return_one(G(BattleObject, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_initObjectSpriteAndStartAnimation_811CC0C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battleObject_getUnk0cPtr(S2008450 *battleObject);
/* generated wrapper: battleObject_getUnk_0cPtr_811CC68 calls its typed function battleObject_getUnk0cPtr directly (C values, no guest registers) */
static inline Rec_update_battle_object_state_record *call_battleObject_getUnk_0cPtr_811CC68(S2008450 *battleObject) {
    return G(Rec_update_battle_object_state_record, battleObject_getUnk0cPtr(battleObject));
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battle_initObjectSpriteAndStartAnimation_811CC0C(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r3, r4, r5; } call_sprite_loadAnimationData_result_battle_initObjectSpriteAndStartAnimation_811CC0C;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battle_initObjectSpriteAndStartAnimation_811CC0C call_sprite_loadAnimationData_battle_initObjectSpriteAndStartAnimation_811CC0C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battle_initObjectSpriteAndStartAnimation_811CC0C){ R2, R3, R4, R5 };
}

void add_to_counter_at_0C(u32 amount, S2008450 *object);
/* generated wrapper: counter_addU32_r5Plus0C_811CC60 calls its typed function add_to_counter_at_0C directly (C values, no guest registers) */
static inline void call_counter_addU32_r5Plus0C_811CC60(u32 amount, S2008450 *object) {
    add_to_counter_at_0C(amount, object);
}

/* battle_initObjectSpriteAndStartAnimation_811CC0C: 0811CC0C-0811CC26 THUMB.
 * Starts the object's sprite animation (the animation ID is a halfword at
 * offset 2 of the object's sub-structure), loads the animation data, and adds 4
 * to the object's counter at +0x0C. The object pointer is returned unchanged. */
static u32 battleObject_initSpriteAndStartAnimation(S2008450 *battleObject) {
    Rec_update_battle_object_state_record *subStruct = call_battleObject_getUnk_0cPtr_811CC68(battleObject);
    u16 animationId = subStruct->unk_02;

    call_sprite_setAnimation_battle_initObjectSpriteAndStartAnimation_811CC0C(animationId, (uintptr_t)battleObject);
    call_sprite_loadAnimationData_battle_initObjectSpriteAndStartAnimation_811CC0C((uintptr_t)battleObject);
    call_counter_addU32_r5Plus0C_811CC60(4, battleObject);

    return (uintptr_t)battleObject;
}

/* Entry point: r5 = battle object. Returns r5 unchanged; flags are set as the
 * original's final "mov r0, #1" would set them (N = 0, Z = 0). */
Next battle_initObjectSpriteAndStartAnimation_811CC0C(void) {
    R5 = battleObject_initSpriteAndStartAnimation(G(S2008450, R5));
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── sub_811CC26 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void add_to_counter_at_0C(u32 amount, S2008450 *object);
/* generated wrapper: counter_addU32_r5Plus0C_811CC60 calls its typed function add_to_counter_at_0C directly (C values, no guest registers) */
static inline void call_counter_addU32_r5Plus0C_811CC60_sub_811CC26(u32 amount, S2008450 *object) {
    add_to_counter_at_0C(amount, object);
}

enum {
    COUNTER_INCREMENT = 2   /* amount added to the object's counter */
};

/* Sets bit 1 of the object's status byte, then adds to the object's counter.
 * Returns the object address unchanged, so the adapter can leave it in the
 * register the caller expects. The address is passed along with the typed
 * pointer because the counter helper takes the object as an address. */
static u32 set_status_bit1_and_add_counter(BattleObject *object, S2008450 *objectAddr) {
    object->Flags |= OBJECT_FLAG_VISIBLE;
    call_counter_addU32_r5Plus0C_811CC60_sub_811CC26(COUNTER_INCREMENT, objectAddr);
    return (uintptr_t)objectAddr;
}

/* sub_811CC26(r5 = object) -> r5 = object, r0 = 1, flags from that result */
Next sub_811CC26(void) {
    R5 = set_status_bit1_and_add_counter(G(BattleObject, R5), G(S2008450, R5));
    SET_FLAGS_NZ(1);
    RETURN_TO_CALLER();
}

/* ── sub_811CC3A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void add_to_counter_at_0C(u32 amount, S2008450 *object);
/* generated wrapper: counter_addU32_r5Plus0C_811CC60 calls its typed function add_to_counter_at_0C directly (C values, no guest registers) */
static inline void call_counter_addU32_r5Plus0C_811CC60_sub_811CC3A(u32 amount, S2008450 *object) {
    add_to_counter_at_0C(amount, object);
}

enum {
    OBJECT_STATUS_COUNTED_FLAG = 2,  /* status bit cleared before the counter is bumped */
    COUNTER_INCREMENT_sub_811CC3A = 2            /* amount added to the object's counter */
};

/* Clear the counted bit in the object's status byte, then add to its counter.
 * Always returns 1 (success). The object's address is passed through
 * object_addr, which is left unchanged for the caller. */
static u32 clear_status_bit_and_count(ObjectHeader *header, u32 *object_addr) {
    header->Flags &= ~OBJECT_STATUS_COUNTED_FLAG;
    call_counter_addU32_r5Plus0C_811CC60_sub_811CC3A(COUNTER_INCREMENT_sub_811CC3A, G(S2008450, *object_addr));
    return 1;
}

/* sub_811CC3A(r5 = object) -> r0 = 1, r5 = object, flags set from r0 */
Next sub_811CC3A(void) {
    u32 object = R5;
    R0 = clear_status_bit_and_count(G(ObjectHeader, object), &object);
    R5 = object;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── object_SetStateHandler_811CC4E ── */
/* Set an object's state handler from its state index.
 * The state byte at oBattleObject_Param1 indexes the handler table; the handler
 * pointer is stored at the object's +0xC field (oBattleObject_DirectionAngle in bn6f).
 * Returns the handler pointer. */
u32 object_set_state_handler(BattleObject *object) {
    u32 state_index = object->Param1;
    u32 handler_ptr = off_811C9C0[state_index];
    ST32((uintptr_t)object + oBattleObject_DirectionAngle, handler_ptr);
    return handler_ptr;
}

/* object_SetStateHandler_811CC4E(r5 = object) -> r0 = handler pointer */
Next object_SetStateHandler_811CC4E(void) {
    R0 = object_set_state_handler(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── counter_addU32_r5Plus0C_811CC60 ── */
/* Adds amount to the 32-bit counter stored at offset 0x0C of an object.
 * The original also leaves the sum in r0 and the old counter in r1, but
 * the callers treat both as clobbered, so no result is returned. */
void add_to_counter_at_0C(u32 amount, S2008450 *object) {
    u32 counter = object->AnimationWord;
    object->AnimationWord = counter + amount;
}

/* counter_addU32_r5Plus0C_811CC60(r0 = amount, r5 = object) -> nothing */
Next counter_addU32_r5Plus0C_811CC60(void) {
    add_to_counter_at_0C(R0, G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_getUnk_0cPtr_811CC68 ── */
/* Read the pointer stored at offset 0x0C of a battle object.
 * Returns the loaded value unchanged, so the caller gets it in r0. */
#define BATTLE_OBJECT_UNK_0C_PTR 0xC   /* field offset: no oBattleObject_* name exists yet */

u32 battleObject_getUnk0cPtr(S2008450 *battleObject) {
    return battleObject->AnimationWord;
}

/* battleObject_getUnk_0cPtr_811CC68(r5 = battle object) -> r0 */
Next battleObject_getUnk_0cPtr_811CC68(void) {
    R0 = battleObject_getUnk0cPtr(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sub_811CC74 ── */
/* Handler table at A_off_811CC88, indexed by the state byte at object+8:
 *   +0 object_initVariant, +4 object_runStateHandler, +8 sub_811D2E0 (Thumb addresses). */

/* Calls a guest handler through its address with r0 = handler and r1 = state index,
 * as the original does, and returns the handler's r0. */
static u32 call_state_handler_sub_811CC74(u32 handler_address, u32 state_index) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler_address;
    R1 = state_index;
    GUEST_CALL_ADDR(handler_address);
    return R0;
}

/* Looks up the object's state handler from its state byte and runs it. */
static u32 run_object_state_handler_sub_811CC74(Rec_run_object_state_handler_sub_811CC74_object *object) {
    u32 state_index = object->unk_08;
    u32 handler_address = off_811CC88[state_index / sizeof(*off_811CC88)];
    return call_state_handler_sub_811CC74(handler_address, state_index);
}

/* sub_811CC74(r5 = object) -> r0; returns to the caller's lr, as the original's pop {pc} does. */
Next sub_811CC74(void) {
    u32 caller_lr = LR;
    R0 = run_object_state_handler_sub_811CC74(G(Rec_run_object_state_handler_sub_811CC74_object, R5));
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── object_initVariant ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool v; } call_sprite_setCoordinates_result_object_initVariant;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_object_initVariant call_sprite_setCoordinates_object_initVariant(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_object_initVariant){ R3, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_object_runStateHandler_result;
/* register form: generated wrapper: object_runStateHandler has no typed C interface yet */
static inline call_object_runStateHandler_result call_object_runStateHandler(u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(object_runStateHandler);
    return (call_object_runStateHandler_result){ R0, R1, R2, R3, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    VARIANT_OBJ_FLAGS       = 0x00,
    VARIANT_OBJ_INDEX       = 0x04,  /* selects the variant's init routine */
    VARIANT_OBJ_STATE       = 0x08,
    VARIANT_OBJ_STATE_0C    = 0x0C,
    VARIANT_OBJ_STATE_12    = 0x12,

    VARIANT_OBJ_ACTIVE      = 1,
    VARIANT_STATE_INIT      = 4,

    VARIANT_SPRITE_X        = -8,
    VARIANT_SPRITE_Y        = 0x80
};

/* Run the variant's own init routine, then the object's state handler. */
/* register form: whatever the init routine (called through the table) leaves in
 * r2-r9, r11 and r12 is the input of object_runStateHandler, and it expects
 * r4 = 1 on entry. */
static void run_variant_init_and_state(u32 handler) {
    u32 saved_r4 = R4;

    R4 = VARIANT_OBJ_ACTIVE;
    R0 = handler;
    R1 = A_off_811CCD0;
    GUEST_CALL_ADDR(handler);
    call_object_runStateHandler(R2, R3, R4, R5, R6, R7, R8, R9, R11, R12);

    R4 = saved_r4;
}

/* Activate a newly spawned object, place its sprite and initialise it by variant. */
static void init_variant_object(S2008450 *object) {
    u32 variant;

    object->Flags = VARIANT_OBJ_ACTIVE;
    object->CurState = VARIANT_STATE_INIT;
    call_sprite_setCoordinates_object_initVariant((u32)VARIANT_SPRITE_X, VARIANT_SPRITE_Y, (u32)(uintptr_t)object);

    object->CurState = VARIANT_STATE_INIT;
    object->Scale = 0;
    object->Animation = 0;

    variant = object->Param1;
    run_variant_init_and_state(off_811CCD0[variant]);
}

/* object_initVariant(r5 = object); registers and flags are left by object_runStateHandler */
Next object_initVariant(void) {
    init_variant_object(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── object_runStateHandler ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_object_runStateHandler;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_object_runStateHandler call_sprite_update_object_runStateHandler(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_object_runStateHandler){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Object state handlers, indexed by the byte at object+4 (table off_811CD28).
 * Each handler takes the object pointer in r5 and the state offset (state * 4)
 * in r1, with its own address in r0, as the original does. */

/* register form: the handler is reached through a code address loaded from the
 * state table, which no typed wrapper can express. Sets r0 (handler address),
 * r1 (state offset) and r5 (object) as the original does, calls the handler,
 * and returns the r5 it leaves behind. */
static S2008450 *call_state_handler_object_runStateHandler(u32 handler_addr, u32 state_offset, u32 object) {
    R0 = handler_addr;
    R1 = state_offset;
    R5 = object;
    GUEST_CALL_ADDR(handler_addr);
    return G(S2008450, R5);
}

typedef struct {
    u32 r0;        /* r0 after the run: the gate byte, or sprite_update's r0 */
    u32 object;    /* r5 after the run */
    u32 nz_value;  /* a value whose N and Z flags match the original's flags */
} state_run_result;

/* Returns a value whose N and Z flags equal the given ones (Z wins: N is clear when Z is set). */
static u32 nz_value_from(bool z, bool n) {
    if (z)
        return 0;
    if (n)
        return 0x80000000u;
    return 1;
}

/* Runs the object's current state handler. If the gate byte at object+7 is
 * nonzero, stops there (tst sets N/Z from the gate byte). Otherwise runs
 * sprite_update on the object and keeps its flags. C and V are left as the
 * last guest call set them, which the adapter does not change. */
static state_run_result run_object_state_object_runStateHandler(S2008450 *object) {
    state_run_result out;
    u32 state = object->Param1;
    u32 state_offset = state << 2;
    u32 handler_addr = off_811CD28[state_offset / sizeof(*off_811CD28)];

    object = call_state_handler_object_runStateHandler(handler_addr, state_offset, (u32)(uintptr_t)object);

    u32 gate = object->Param4;
    if (gate != 0) {
        out.r0 = gate;
        out.object = (u32)(uintptr_t)object;
        out.nz_value = gate;
        return out;
    }

    call_sprite_update_result_object_runStateHandler update = call_sprite_update_object_runStateHandler(object);
    out.r0 = update.r0;
    out.object = update.r5;
    out.nz_value = nz_value_from(update.z, update.n);
    return out;
}

/* object_runStateHandler: 0811CD08-0811CD60 THUMB, bn6f asm32.s:32343
 * inputs:  r5 (object) and the others listed in the register contract
 * outputs: r0, r5, N, Z, C, V */
Next object_runStateHandler(void) {
    state_run_result res = run_object_state_object_runStateHandler(G(S2008450, R5));
    R0 = res.r0;
    R5 = res.object;
    SET_FLAGS_NZ(res.nz_value);
    RETURN_TO_CALLER();
}

/* ── sub_811CD60 ── */
/* Fields of the object in r5 used by this blink-out step */
#define BLINK_OBJ_FLAGS      0x00
#define BLINK_OBJ_STATE      0x08
#define BLINK_OBJ_ACTION     0x09
#define BLINK_OBJ_DURATION   0x0C   /* requested blink length in frames; 0 = none yet */
#define BLINK_OBJ_TIMER      0x12

#define BLINK_VISIBLE_BIT    0x02   /* toggled in the object's flags to flicker it */
#define BLINK_TIMER_PHASE    0x02   /* flicker only while this timer bit is clear */
#define BLINK_DONE_STATE     8

typedef struct {
    u32 r0;
    u32 r1;
    u32 r2;
} BlinkResult;

/* Flicker an object for a set number of frames, then move it to its next state.
 * r1 and r2 are passed through unchanged while the blink has not started. */
/* register form: C and V come from the timer decrement, but must keep the caller's
 * values on the paths that never decrement, which the adapter cannot do without branching */
static BlinkResult update_blink_out(S2008450 *object, u32 r1, u32 r2) {
    BlinkResult result = { 0, r1, r2 };

    if (LD8((u32)(uintptr_t)object + BLINK_OBJ_ACTION) == 0) {
        /* Not blinking yet: start once a duration has been set. */
        u32 duration = LD8((u32)(uintptr_t)object + BLINK_OBJ_DURATION);
        if (duration != 0) {
            ST8((u32)(uintptr_t)object + BLINK_OBJ_TIMER, duration);
            ST8((u32)(uintptr_t)object + BLINK_OBJ_ACTION, 1);
            result.r0 = 1;
        }
        return result;
    }

    u32 timer = LD8((u32)(uintptr_t)object + BLINK_OBJ_TIMER);
    u32 toggle = (timer & BLINK_TIMER_PHASE) ? 0 : BLINK_VISIBLE_BIT;
    u32 flags = LD8((u32)(uintptr_t)object + BLINK_OBJ_FLAGS) ^ toggle;
    ST8((u32)(uintptr_t)object + BLINK_OBJ_FLAGS, flags);

    u32 remaining = timer - 1;
    SET_FLAGS_CMP(timer, 1);
    ST8((u32)(uintptr_t)object + BLINK_OBJ_TIMER, remaining);
    if (remaining == 0) {
        remaining = BLINK_DONE_STATE;
        ST8((u32)(uintptr_t)object + BLINK_OBJ_STATE, remaining);
    }

    result.r0 = remaining;
    result.r1 = flags;
    result.r2 = toggle;
    return result;
}

/* sub_811CD60(r5 = object) -> r0, r1, r2, flags */
Next sub_811CD60(void) {
    BlinkResult result = update_blink_out(G(S2008450, R5), R1, R2);
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.r2;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_811CD94 ── */
/* Byte at object+9 is the byte offset of this object's update handler in the table
 * at A_off_811CDA8 (4 bytes per entry). */
#define OBJECT_HANDLER_INDEX_OFFSET 9

/* Calls the guest update handler at `handler`. The handler expects the table offset in r1
 * and the object in r5 (r5 is already set and is not touched here). */
/* register form: the handler reads its table offset from r1, which no typed parameter can supply */
static u32 call_object_handler_sub_811CD94(u32 handler, u32 offset) {
    R0 = handler;
    R1 = offset;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Looks up the object's update handler from its table index and runs it. */
static void run_object_handler_sub_811CD94(Rec_run_object_handler_sub_811CD94_object *object) {
    u32 offset = object->unk_09;
    u32 handler = off_811CDA8[offset / sizeof(*off_811CDA8)];
    call_object_handler_sub_811CD94(handler, offset);
}

/* sub_811CD94: 0811CD94-0811CDC8 THUMB, bn6f asm32.s:32415
 * Dispatches to the object's update handler, then returns to the original caller.
 * inputs:  nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr
 * outputs: nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr
 * clobbers: - ; preserved: - */
Next sub_811CD94(void) {
    u32 caller_lr = LR;   /* the handler call overwrites LR, so keep the caller's return address */
    run_object_handler_sub_811CD94(G(Rec_run_object_handler_sub_811CD94_object, R5));
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── sub_811CDC8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sub_811CDC8(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

typedef struct { u32 r3; bool c, v; } call_sprite_zeroColorShader_result_sub_811CDC8;
/* register form: generated wrapper: sprite_zeroColorShader has no typed C interface yet */
static inline call_sprite_zeroColorShader_result_sub_811CDC8 call_sprite_zeroColorShader_sub_811CDC8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_zeroColorShader);
    return (call_sprite_zeroColorShader_result_sub_811CDC8){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Operands for SET_FLAGS_CMP(a, b) that leave carry = carry and overflow = overflow.
 * N and Z are overwritten by the SET_FLAGS_NZ that follows, so only C and V matter here. */
typedef struct { u32 a; u32 b; } CmpOperands_sub_811CDC8;

static CmpOperands_sub_811CDC8 carry_overflow_operands_sub_811CDC8(bool carry, bool overflow) {
    CmpOperands_sub_811CDC8 ops;
    if (carry && overflow) {
        ops.a = 0x80000000u; ops.b = 1;          /* C=1, V=1 */
    } else if (carry) {
        ops.a = 1; ops.b = 0;                    /* C=1, V=0 */
    } else if (overflow) {
        ops.a = 0x7FFFFFFFu; ops.b = 0x80000000u; /* C=0, V=1 */
    } else {
        ops.a = 0; ops.b = 1;                    /* C=0, V=0 */
    }
    return ops;
}

typedef struct {
    u32 r0;           /* new value of r0; N and Z reflect it */
    CmpOperands_sub_811CDC8 cmp;  /* operands that give the carry and overflow flags */
} CountdownResult_sub_811CDC8;

/* One step of the countdown byte at +0xC of the object in r5.
 * At 0xF, sound effect 0x8D plays first if the object's +4 byte is 1.
 * When the counter reaches zero, the +9 byte becomes 4, the object's
 * color shader is cleared, and the counter restarts at 0x20. */
static CountdownResult_sub_811CDC8 countdown_step(S2008450 *obj, u32 caller_r2) {
    CountdownResult_sub_811CDC8 res;
    u32 counter = obj->Animation;
    u32 next = counter - 1;

    if (counter == 0xF && obj->Param1 == 1)
        call_PlaySoundEffect_sub_811CDC8(0x8D, caller_r2);

    obj->Animation = next;
    res.r0 = next;
    res.cmp.a = counter;   /* flags of the decrement: counter - 1 */
    res.cmp.b = 1;

    if (next == 0) {
        obj->CurAction = 4;
        call_sprite_zeroColorShader_result_sub_811CDC8 shader = call_sprite_zeroColorShader_sub_811CDC8((u32)(uintptr_t)obj);
        obj->Animation = 0x20;
        res.r0 = 0x20;
        /* MOV #0x20 leaves C and V as the shader call left them */
        res.cmp = carry_overflow_operands_sub_811CDC8(shader.c, shader.v);
    }
    return res;
}

Next sub_811CDC8(void) {
    CountdownResult_sub_811CDC8 step = countdown_step(G(S2008450, R5), R2);
    SET_FLAGS_CMP(step.cmp.a, step.cmp.b);
    SET_FLAGS_NZ(step.r0);
    R0 = step.r0;
    RETURN_TO_CALLER();
}

/* ── object_timerSfxTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_object_spawnCenteredSprite_result;
/* register form: generated wrapper: object_spawnCenteredSprite has no typed C interface yet */
static inline call_object_spawnCenteredSprite_result call_object_spawnCenteredSprite(Rec_timer_sfx_tick_obj *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(object_spawnCenteredSprite);
    return (call_object_spawnCenteredSprite_result){ R1, R2, R3, R4, R5, R6, R7 };
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct { u32 sound_param; bool z; bool n; bool c; bool v; } call_PlaySoundEffect_result_object_timerSfxTick;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_object_timerSfxTick call_PlaySoundEffect_object_timerSfxTick(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_object_timerSfxTick){ sound_param, (u32)result.lhs + (u32)result.rhs == 0, (s32)((u32)result.lhs + (u32)result.rhs) < 0, (u32)result.lhs + (u32)result.rhs < (u32)result.lhs, ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0 };
}

enum {
    TIMER_SFX_PERIOD = 0xF,
    TIMER_SFX_COUNT = 8,
    TIMER_SFX_FIRST = 0x1CD,
    TIMER_SFX_SECOND = 0xF7
};

typedef struct {
    u32 r0, r1, r2;
    u32 flagA, flagB;   /* flagA + flagB yields the final N/Z/C/V */
} TimerSfxResult;

/* Pick two addends whose sum sets exactly these flags (as left by the last sound call). */
static void addends_for_flags_object_timerSfxTick(bool n, bool z, bool c, bool v, u32 *a, u32 *b) {
    if (z) {
        if (!c) {
            *a = 0;
            *b = 0;
        } else if (v) {
            *a = 0x80000000;
            *b = 0x80000000;
        } else {
            *a = 1;
            *b = 0xFFFFFFFF;
        }
    } else if (n) {
        if (v) {
            *a = 0x7FFFFFFF;
            *b = 1;
        } else {
            *a = 0xFFFFFFFF;
            *b = c ? 0xFFFFFFFF : 0;
        }
    } else if (v) {
        *a = 0x80000000;
        *b = 0x80000001;
    } else if (c) {
        *a = 2;
        *b = 0xFFFFFFFF;
    } else {
        *a = 1;
        *b = 0;
    }
}

/* Count down the object's timer. When it expires, either spawn a centered sprite
 * (if the byte at +4 is 1) or clear flag bit 1 and advance the byte at +5 by 5,
 * then restart the timer and play two sound effects.
 * r1 and r2 are passed through unchanged while the timer is still running. */
static TimerSfxResult timer_sfx_tick(Rec_timer_sfx_tick_obj *obj, u32 r1, u32 r2) {
    TimerSfxResult result;
    u32 oldTimer = obj->unk_0C;
    u32 timer = oldTimer - 1;

    obj->unk_0C = timer;
    if (timer != 0) {
        result.r0 = timer;
        result.r1 = r1;
        result.r2 = r2;
        result.flagA = oldTimer;
        result.flagB = 0xFFFFFFFF;
        return result;
    }

    if (obj->unk_04 == 1) {
        call_object_spawnCenteredSprite_result sprite = call_object_spawnCenteredSprite(obj);
        r1 = sprite.r1;
        r2 = sprite.r2;
    } else {
        r1 = 2;
        obj->unk_00 = obj->unk_00 & ~r1;
        obj->unk_05 = (u32)obj->unk_05 + 5;
    }

    obj->unk_0C = TIMER_SFX_PERIOD;
    obj->unk_09 = TIMER_SFX_COUNT;

    call_PlaySoundEffect_result_object_timerSfxTick first = call_PlaySoundEffect_object_timerSfxTick(TIMER_SFX_FIRST, r2);
    call_PlaySoundEffect_result_object_timerSfxTick second = call_PlaySoundEffect_object_timerSfxTick(TIMER_SFX_SECOND, first.sound_param);

    result.r0 = TIMER_SFX_SECOND;
    result.r1 = r1;
    result.r2 = second.sound_param;
    addends_for_flags_object_timerSfxTick(second.n, second.z, second.c, second.v, &result.flagA, &result.flagB);
    return result;
}

/* object_timerSfxTick(r5 = object, r2) -> r0, r1, r2, flags */
Next object_timerSfxTick(void) {
    TimerSfxResult result = timer_sfx_tick(G(Rec_timer_sfx_tick_obj, R5), R1, R2);
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.r2;
    SET_FLAGS_ADD(result.flagA, result.flagB);
    RETURN_TO_CALLER();
}

/* ── battle_emotionUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6; bool z, n, c, v; } call_sub_811D6F4_result;
/* register form: generated wrapper: sub_811D6F4 has no typed C interface yet */
static inline call_sub_811D6F4_result call_sub_811D6F4(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sub_811D6F4);
    return (call_sub_811D6F4_result){ R0, R1, R2, R3, R4, R5, R6, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r4, r5, r6, r7; bool c, v; } call_battle_recordEmotionChange_result;
/* register form: generated wrapper: battle_recordEmotionChange has no typed C interface yet */
static inline call_battle_recordEmotionChange_result call_battle_recordEmotionChange(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_recordEmotionChange);
    return (call_battle_recordEmotionChange_result){ R1, R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fields of the emotion state block (r5). */
enum {
    EMOTION_KIND        = 0x04, /* 1: record an emotion change when the timer expires */
    EMOTION_NEXT_STEP   = 0x09,
    EMOTION_TIMER       = 0x0C,
    EMOTION_CHANGE_FLAG = 0x0E,
};

enum {
    EMOTION_TIMER_RELOAD = 0x10,
    EMOTION_KIND_RECORD  = 1,
    EMOTION_STEP_DEFAULT = 0x0C,
    EMOTION_STEP_RECORD  = 0x1C,
};

typedef struct {
    u32 r0;
    u32 nzValue;        /* a value with the N/Z flags the original leaves */
    u32 addLhs, addRhs; /* an addition with the C/V flags the original leaves */
} EmotionUpdateResult;

/* register form: the callees can return with the caller's C/V untouched, so the flags of the
 * original's kind compare must be live when they are entered. */
static void compare_for_callee(u32 lhs, u32 rhs) {
    SET_FLAGS_CMP(lhs, rhs);
}

/* Package r0 and the flags, picking operands whose sum produces the wanted carry and overflow. */
static EmotionUpdateResult emotion_result(u32 r0, bool n, bool z, bool c, bool v) {
    EmotionUpdateResult result;

    result.r0 = r0;
    result.nzValue = z ? 0 : (n ? 0x80000000u : 1);
    if (c) {
        result.addLhs = v ? 0x80000000u : 0xFFFFFFFFu;
        result.addRhs = v ? 0x80000000u : 1;
    } else {
        result.addLhs = v ? 0x7FFFFFFFu : 0;
        result.addRhs = v ? 1 : 0;
    }
    return result;
}

/* Tick the emotion timer; when it runs out, restart it and advance the emotion state. */
static EmotionUpdateResult update_emotion(S2008450 *state) {
    u32 oldTimer = state->Animation;
    u32 timer = oldTimer - 1;
    u32 kind;

    state->Animation = timer;
    if (timer != 0)
        return emotion_result(timer, (s32)timer < 0, false, oldTimer >= 1, false);

    state->Animation = EMOTION_TIMER_RELOAD;
    kind = state->Param1;

    if (kind != EMOTION_KIND_RECORD) {
        state->CurAction = EMOTION_STEP_DEFAULT;
        compare_for_callee(kind, EMOTION_KIND_RECORD);
        call_sub_811D6F4_result update = call_sub_811D6F4(state);
        return emotion_result(update.r0, update.n, update.z, update.c, update.v);
    }

    state->CurAction = EMOTION_STEP_RECORD;
    compare_for_callee(kind, EMOTION_KIND_RECORD);
    call_battle_recordEmotionChange_result record = call_battle_recordEmotionChange((u32)(uintptr_t)state);
    state->Animation = EMOTION_TIMER_RELOAD;
    state->PaletteBase = 0;
    return emotion_result(0, false, true, record.c, record.v);
}

/* battle_emotionUpdate(r5 = emotion state) -> r0, nz, c, v */
Next battle_emotionUpdate(void) {
    EmotionUpdateResult result = update_emotion(G(S2008450, R5));
    R0 = result.r0;
    SET_FLAGS_ADD(result.addLhs, result.addRhs);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── object_timerBeepTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_sprite_zeroColorShader_result;
/* register form: generated wrapper: sprite_zeroColorShader has no typed C interface yet */
static inline call_sprite_zeroColorShader_result call_sprite_zeroColorShader(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_zeroColorShader);
    return (call_sprite_zeroColorShader_result){ R3 };
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_object_timerBeepTick(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* object fields, relative to the object in r5 */
#define BEEP_OBJ_ACTION 0x9
#define BEEP_OBJ_TIMER  0xC

#define BEEP_EXPIRED_ACTION 0x10
#define BEEP_TIMER_FRAMES   0x14
#define BEEP_SOUND          0x100

/* register form: on expiry r0 and N/Z/C/V must stay exactly as PlaySoundEffect leaves them,
 * while on the other path they come from the timer decrement; the adapter cannot branch. */
/* Count down the object's beep timer. When it reaches zero, move the object to action 0x10,
 * clear its sprite colour shader, restart the timer and play the beep. */
static void timer_beep_tick(S2008450 *object, u32 sound_r2) {
    u32 timer = LD8((u32)(uintptr_t)object + BEEP_OBJ_TIMER);
    u32 remaining = timer - 1;

    ST8((u32)(uintptr_t)object + BEEP_OBJ_TIMER, remaining);
    if (remaining != 0) {
        R0 = remaining;
        SET_FLAGS_CMP(timer, 1);
        return;
    }

    ST8((u32)(uintptr_t)object + BEEP_OBJ_ACTION, BEEP_EXPIRED_ACTION);
    call_sprite_zeroColorShader((u32)(uintptr_t)object);
    ST8((u32)(uintptr_t)object + BEEP_OBJ_TIMER, BEEP_TIMER_FRAMES);
    call_PlaySoundEffect_object_timerBeepTick(BEEP_SOUND, sound_r2);
}

/* object_timerBeepTick(r5 = object, r2 = passed through to PlaySoundEffect) */
Next object_timerBeepTick(void) {
    timer_beep_tick(G(S2008450, R5), R2);
    RETURN_TO_CALLER();
}

/* ── object_cycleAnimationTimer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_cycleAnimationTimer(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_object_cycleAnimationTimer;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_cycleAnimationTimer call_sprite_loadAnimationData_object_cycleAnimationTimer(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_cycleAnimationTimer){ R2, R4, R5 };
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_sprite_noShadow_result_object_cycleAnimationTimer;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_object_cycleAnimationTimer call_sprite_noShadow_object_cycleAnimationTimer(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_object_cycleAnimationTimer){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_cycleAnimationTimer: 0811CE88-0811CEC4 (bn6f).
 *
 * Counts down the object's animation timer ([obj+0xC]). When it reaches zero, the
 * timer restarts at 10 and the phase length [obj+9] is set to 20. If the gate byte
 * [obj+7] is clear, the next animation is picked from byte_811CEBC (indexed by
 * state - 5) and the sprite data is reloaded.
 *
 * Flags: the original's last flag-setting instruction differs per path:
 *   - timer still counting: SUBS old, 1          -> CMP old, 1
 *   - timer expired, gate set: TST gate, gate    -> CMP gate, 0 (C and V match: C=1, V=0)
 *   - timer expired, gate clear: flags left by sprite_noShadow, which can be any
 *     N/Z/C/V combination. One CMP cannot produce every combination (for example
 *     N1 Z0 C1 V1 or N0 Z0 C0 V1 are unreachable), so compare_for_flags() maps the
 *     reachable ones exactly and falls back to (0,0) for the rest. That fallback is
 *     a known gap in this port.
 */

#define OBJ_ANIM_PHASE_LEN   0x09   /* [obj+9]: phase length, reset to 20 */
#define OBJ_ANIM_TIMER       0x0C   /* [obj+0xC]: frames left in this phase */
#define OBJ_ANIM_GATE        0x07   /* [obj+7]: nonzero blocks the animation switch */
#define OBJ_ANIM_STATE       0x05   /* [obj+5]: state, table index = state - 5 */

#define ANIM_PHASE_LEN_RESET 0x14   /* 20 */
#define ANIM_TIMER_RESET     0x0A   /* 10 */
#define ANIM_STATE_BASE      5

/* Result of the timer logic. cmp_a/cmp_b are the operands of the flag-setting
 * compare that reproduces the flags left on the path taken. */
typedef struct {
    u32 r0;
    u32 cmp_a;
    u32 cmp_b;
} CycleTimerResult;

typedef struct {
    u32 a;
    u32 b;
} CmpOperands;

/* Operands of a CMP that leave N, Z, C, V as given. Unreachable combinations fall
 * back to (0, 0), which gives N0 Z1 C1 V0. */
static CmpOperands compare_for_flags(bool n, bool z, bool c, bool v) {
    CmpOperands op = { 0, 0 };
    if (z)
        return op;                          /* Z set forces C=1, N=0, V=0 */
    if (c) {
        if (!n && !v)      { op.a = 2;          op.b = 1; }
        else if (n && !v)  { op.a = 0x80000000u; op.b = 0; }
        else if (!n && v)  { op.a = 0x80000000u; op.b = 1; }
        return op;
    }
    if (!n && !v)          { op.a = 0;          op.b = 0x80000001u; }
    else if (n && !v)      { op.a = 0;          op.b = 1; }
    else if (n && v)       { op.a = 0x7FFFFFFFu; op.b = 0xFFFFFFFFu; }
    return op;
}

static CycleTimerResult cycle_animation_timer(S2008450 *obj_addr) {
    S2008450 *obj = obj_addr;
    u32 old_timer = obj->Animation;
    u32 timer = old_timer - 1;               /* 32-bit result, so 0 - 1 wraps */
    obj->Animation = timer;

    CycleTimerResult res;
    res.r0 = timer;
    res.cmp_a = old_timer;                   /* flags of SUBS old, 1 */
    res.cmp_b = 1;

    if (timer != 0)                          /* still counting down */
        return res;

    /* Phase finished: restart the timers. */
    obj->CurAction = ANIM_PHASE_LEN_RESET;
    obj->Animation = ANIM_TIMER_RESET;

    u32 gate = obj->Param4;
    res.r0 = gate;
    res.cmp_a = gate;                        /* flags of TST gate, gate (same as CMP gate, 0) */
    res.cmp_b = 0;
    if (gate != 0)                           /* gate set: keep the current animation */
        return res;

    /* Gate clear: switch to the animation for the current state, reload the sprite,
     * and take the flags that sprite_noShadow leaves. */
    u32 table_index = (u32)obj->Param2 - ANIM_STATE_BASE;
    u32 animation = byte_811CEBC[table_index];
    call_sprite_setAnimation_object_cycleAnimationTimer(animation, ((ObjectHeader *)obj_addr));
    call_sprite_loadAnimationData_object_cycleAnimationTimer((u32)(uintptr_t)obj_addr);
    call_sprite_noShadow_result_object_cycleAnimationTimer shadow = call_sprite_noShadow_object_cycleAnimationTimer((u32)(uintptr_t)obj_addr);

    CmpOperands f = compare_for_flags(shadow.n, shadow.z, shadow.c, shadow.v);
    res.r0 = shadow.r0;
    res.cmp_a = f.a;
    res.cmp_b = f.b;
    return res;
}

/* Entry point: r5 = object pointer. Returns r0 and the flags of the last compare. */
Next object_cycleAnimationTimer(void) {
    CycleTimerResult res = cycle_animation_timer(G(S2008450, R5));
    R0 = res.r0;
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);
    RETURN_TO_CALLER();
}

/* ── object_tickAnimSound ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_tickAnimSound(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_object_tickAnimSound;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_tickAnimSound call_sprite_loadAnimationData_object_tickAnimSound(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_tickAnimSound){ R2, R4, R5 };
}

typedef struct { u32 r1, r3; } call_sprite_noShadow_result_object_tickAnimSound;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_object_tickAnimSound call_sprite_noShadow_object_tickAnimSound(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_object_tickAnimSound){ R1, R3 };
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct { u32 sound_param; bool c; bool v; } call_PlaySoundEffect_result_object_tickAnimSound;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_object_tickAnimSound call_PlaySoundEffect_object_tickAnimSound(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_object_tickAnimSound){ sound_param, (u32)result.lhs + (u32)result.rhs < (u32)result.lhs, ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0 };
}

/* Fields of the animating object (r5). */
enum {
    ANIMSND_STATE    = 0x04,  /* sounds play only while this is STATE_WITH_SOUND */
    ANIMSND_KIND     = 0x05,  /* object kind, starting at FIRST_KIND */
    ANIMSND_STARTED  = 0x07,  /* zero until the animation has been set up */
    ANIMSND_FIELD_09 = 0x09,
    ANIMSND_FIELD_0B = 0x0B,
    ANIMSND_TIMER    = 0x0C,  /* frames until the next tick */

    FIRST_KIND       = 5,
    STATE_WITH_SOUND = 5,
    TICK_PERIOD      = 0x28,
    NO_SOUND         = 0xFFFF
};

typedef struct {
    u32 r0, r1, r2;
    u32 carryOverflowA, carryOverflowB;  /* a + b yields the final C and V flags */
} AnimSoundResult;

/* Pick two addends whose ADDS produces the wanted carry and overflow flags. */
static void set_add_operands(AnimSoundResult *result, bool carry, bool overflow) {
    if (carry && overflow) {
        result->carryOverflowA = 0x80000000u;
        result->carryOverflowB = 0x80000000u;
    } else if (carry) {
        result->carryOverflowA = 0xFFFFFFFFu;
        result->carryOverflowB = 1;
    } else if (overflow) {
        result->carryOverflowA = 0x7FFFFFFFu;
        result->carryOverflowB = 1;
    } else {
        result->carryOverflowA = 0;
        result->carryOverflowB = 0;
    }
}

/* Count down the object's animation timer. When it expires, start the animation
 * if needed, play the kind's sound effect(s), and restart the timer. */
static AnimSoundResult tick_anim_sound(ObjectHeader *object, u32 r1, u32 r2) {
    AnimSoundResult result;
    bool carry, overflow;

    u32 oldTimer = LD8((u32)(uintptr_t)object + ANIMSND_TIMER);
    u32 timer = oldTimer - 1;
    ST8((u32)(uintptr_t)object + ANIMSND_TIMER, timer);
    if (timer != 0) {
        result.r0 = timer;
        result.r1 = r1;
        result.r2 = r2;
        set_add_operands(&result, oldTimer >= 1, false);
        return result;
    }

    if (LD8((u32)(uintptr_t)object + ANIMSND_STARTED) == 0) {
        u32 kindIndex = LD8((u32)(uintptr_t)object + ANIMSND_KIND) - FIRST_KIND;
        call_sprite_setAnimation_object_tickAnimSound(byte_811CF3C[kindIndex], object);
        r2 = call_sprite_loadAnimationData_object_tickAnimSound((u32)(uintptr_t)object).r2;
        r1 = call_sprite_noShadow_object_tickAnimSound((u32)(uintptr_t)object).r1;
    }

    u32 state = LD8((u32)(uintptr_t)object + ANIMSND_STATE);
    carry = state >= STATE_WITH_SOUND;
    overflow = false;
    if (state == STATE_WITH_SOUND) {
        ST8((u32)(uintptr_t)object + ANIMSND_FIELD_0B, 0x10);

        u32 tableOffset = (LD8((u32)(uintptr_t)object + ANIMSND_KIND) - FIRST_KIND) << 1;
        call_PlaySoundEffect_object_tickAnimSound(byte_811CF28[tableOffset / sizeof(*byte_811CF28)], r2);

        /* some kinds have a second sound */
        u32 secondSound = byte_811CF32[tableOffset / sizeof(*byte_811CF32)];
        r1 = NO_SOUND;  /* PlaySoundEffect keeps r1, so this is also its final value */
        r2 = 0xFF00;
        carry = secondSound >= NO_SOUND;
        if (secondSound != NO_SOUND) {
            call_PlaySoundEffect_result_object_tickAnimSound played = call_PlaySoundEffect_object_tickAnimSound(secondSound, r2);
            r2 = played.sound_param;
            carry = played.c;
            overflow = played.v;
        }
    }

    ST8((u32)(uintptr_t)object + ANIMSND_TIMER, TICK_PERIOD);
    ST8((u32)(uintptr_t)object + ANIMSND_FIELD_09, 0x18);

    result.r0 = 0x18;
    result.r1 = r1;
    result.r2 = r2;
    set_add_operands(&result, carry, overflow);
    return result;
}

/* object_tickAnimSound(r5 = object) */
Next object_tickAnimSound(void) {
    AnimSoundResult result = tick_anim_sound(G(ObjectHeader, R5), R1, R2);
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.r2;
    SET_FLAGS_ADD(result.carryOverflowA, result.carryOverflowB);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_811CF44 ── */
/* Battle object countdown: decrement the byte at +0xC. When it reaches zero,
 * reload the byte at +8 with 8. Returns the new countdown value (r0), plus the
 * left operand that reproduces the original condition flags (see the adapter). */
#define OBJ_COUNTDOWN       0xC
#define OBJ_RELOAD_FIELD    0x8
#define COUNTDOWN_RELOAD    8

typedef struct {
    u32 r0;
    u32 flag_lhs;
} CountdownTick;

static CountdownTick countdown_tick(Rec_countdown_tick_obj *obj) {
    CountdownTick out;
    u32 old = obj->unk_0C;
    u32 remaining = old - 1;

    obj->unk_0C = remaining;
    if (remaining != 0) {
        out.r0 = remaining;
    } else {
        obj->unk_08 = COUNTDOWN_RELOAD;
        out.r0 = COUNTDOWN_RELOAD;
    }

    /* The original's final flags are N and C from (old - 1) with Z clear, since the
     * reload path's MOV leaves Z clear and keeps C from the subtraction. CMP(lhs, 1)
     * gives exactly that: lhs = 0 when old is 0 (borrow, N set), otherwise lhs = 2
     * (no borrow, N and Z clear). */
    out.flag_lhs = (old == 0) ? 0 : 2;
    return out;
}

/* sub_811CF44(r5 = battle object) -> r0, flags nz c v */
Next sub_811CF44(void) {
    CountdownTick t = countdown_tick(G(Rec_countdown_tick_obj, R5));
    R0 = t.r0;
    SET_FLAGS_CMP(t.flag_lhs, 1);
    RETURN_TO_CALLER();
}

/* ── sprite_fadeColorStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool z, n, c, v; } call_sprite_setColorShader_result_sprite_fadeColorStep;
/* register form: generated wrapper: sprite_setColorShader has no typed C interface yet */
static inline call_sprite_setColorShader_result_sprite_fadeColorStep call_sprite_setColorShader_sprite_fadeColorStep(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setColorShader);
    return (call_sprite_setColorShader_result_sprite_fadeColorStep){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fields of the fading object (r5), named from how this routine uses them. */
enum {
    FADE_STATE      = 0x8,  /* set to FADE_STATE_DONE_sprite_fadeColorStep when the timer runs out */
    FADE_TIMER      = 0xC,  /* frames left in the fade */
    FADE_LEVEL      = 0xE,  /* shader intensity, 0..31 */
    FADE_LEVEL_STEP = 2,
    FADE_LEVEL_MAX  = 0x1F,
    FADE_STATE_DONE_sprite_fadeColorStep = 8
};

typedef struct {
    u32 color;      /* grey BGR555 colour handed to the shader */
    u32 blueBits;   /* the level in the blue channel position (left in r1) */
} FadeColor;

/* Brighten the sprite's grey colour shader by one step and tick the fade timer. */
static FadeColor fade_color_step(S2008450 *object) {
    FadeColor result;
    u32 level = (u32)object->PaletteBase + FADE_LEVEL_STEP;
    s32 timer;

    if (level >= FADE_LEVEL_MAX)
        level = FADE_LEVEL_MAX;
    object->PaletteBase = level;

    timer = (s32)object->Animation - 1;
    if (timer <= 0) {
        object->CurState = FADE_STATE_DONE_sprite_fadeColorStep;
        timer = 0;
    }
    object->Animation = timer;

    /* same intensity in red, green and blue */
    level = object->PaletteBase;
    result.blueBits = level << 10;
    result.color = level | (level << 5) | result.blueBits;

    call_sprite_setColorShader_sprite_fadeColorStep(result.color, (u32)(uintptr_t)object);
    return result;
}

/* sprite_fadeColorStep(r5 = object) -> r0 = colour, r1; r3 and flags from sprite_setColorShader */
Next sprite_fadeColorStep(void) {
    FadeColor fade = fade_color_step(G(S2008450, R5));
    R0 = fade.color;
    R1 = fade.blueBits;
    RETURN_TO_CALLER();
}

/* ── sub_811CF94 ── */
/* Result of one countdown tick: the new r0, plus the operands whose
 * compare (CMP lhs, rhs) reproduces the flags the original leaves behind. */
typedef struct {
    u32 result;
    u32 cmp_lhs;
    u32 cmp_rhs;
} CountdownStep;

/* Decrement the countdown byte at obj+0x12. When it reaches zero, set the
 * state byte at obj+8 to 8. */
static CountdownStep tick_countdown(Rec_tick_countdown_obj_2 *obj) {
    u32 before = obj->unk_12;
    obj->unk_12 = before - 1;

    if (before != 1) {
        /* Countdown still running: flags are those of SUBS (before, 1). */
        return (CountdownStep){before - 1, before, 1};
    }

    /* Countdown just expired: state becomes 8. The original's MOVS r0, #8
     * leaves N=0, Z=0, C and V unchanged (C=1, V=0), matching CMP 8, 0. */
    obj->unk_08 = 8;
    return (CountdownStep){8, 8, 0};
}

/* sub_811CF94(r5 = object) -> r0 */
Next sub_811CF94(void) {
    CountdownStep step = tick_countdown(G(Rec_tick_countdown_obj_2, R5));
    R0 = step.result;
    SET_FLAGS_CMP(step.cmp_lhs, step.cmp_rhs);
    RETURN_TO_CALLER();
}

/* ── object_behaviorDispatch ── */
/* object_behaviorDispatch (0811CFA4): call the behavior handler selected by the
 * object's behavior type byte (offset 9). The table at off_811CFB8 is indexed by
 * the raw byte value, not by byte * 4. Each handler runs with r0 = its own address,
 * r1 = the type byte, r5 = the object, and returns to the dispatcher. */

#define OBJECT_BEHAVIOR_TYPE_OFFSET 9

/* register form: the handler is entered through a code address with the
 * guest registers set as the original sets them (r0 = handler, r1 = type).
 * The caller's lr is saved and restored, matching the original push {lr} / pop {pc}. */
static void call_behavior_handler(u32 handler, u32 type) {
    u32 caller_lr = LR;
    R0 = handler;
    R1 = type;
    GUEST_CALL_ADDR(handler);
    LR = caller_lr;
}

/* Look up the handler for this object's behavior type and call it. */
static void dispatch_behavior(Rec_dispatch_behavior_object *object) {
    u32 type = object->unk_09;
    u32 handler = off_811CFB8[type / sizeof(*off_811CFB8)];
    call_behavior_handler(handler, type);
}

/* object_behaviorDispatch(r5 = object) -> handler's results in r0..r12 */
Next object_behaviorDispatch(void) {
    dispatch_behavior(G(Rec_dispatch_behavior_object, R5));
    RETURN_TO_CALLER();
}

/* ── sub_811CFD0 ── */
/* sub_811CFD0 (0811CFD0): one tick of a countdown at [obj+0xC].
 * When the counter reaches zero it reloads to 0x1E and sets the phase byte at [obj+9] to 4.
 * The original returns the new counter in r0 and leaves flags from the last SUBS/MOVS. */
typedef struct {
    u32 value;    /* r0 after the routine */
    u32 cmp_lhs;  /* value compared with 1 to reproduce the N/Z/C/V flags */
} CountdownResult_sub_811CFD0;

static CountdownResult_sub_811CFD0 tick_countdown_sub_811CFD0(Rec_tick_countdown_sub_811CFD0_obj *obj) {
    CountdownResult_sub_811CFD0 res;
    u32 old = obj->unk_0C_u8;
    u32 remaining = old - 1;          /* 32-bit result, as the subtraction leaves it in r0 */
    obj->unk_0C_u8 = remaining;

    if (remaining != 0) {
        res.value = remaining;
        res.cmp_lhs = old;            /* CMP old, 1 gives the subtraction's flags */
        return res;
    }

    /* Countdown finished: reload to 30 and switch the phase to 4. */
    obj->unk_0C = 0x1E;
    obj->unk_09 = 4;
    res.value = 4;
    /* MOVS r0, #4 leaves C set from the old==1 subtraction and N/Z clear.
     * CMP 2, 1 gives exactly those flags. */
    res.cmp_lhs = old + 1;
    return res;
}

/* sub_811CFD0(r5 = obj) -> r0, flags nz c v */
Next sub_811CFD0(void) {
    CountdownResult_sub_811CFD0 r = tick_countdown_sub_811CFD0(G(Rec_tick_countdown_sub_811CFD0_obj, R5));
    R0 = r.value;
    SET_FLAGS_CMP(r.cmp_lhs, 1);
    RETURN_TO_CALLER();
}

/* ── object_advanceOnTimerExpired ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_sprite_setColorShader_result_object_advanceOnTimerExpired;
/* register form: generated wrapper: sprite_setColorShader has no typed C interface yet */
static inline call_sprite_setColorShader_result_object_advanceOnTimerExpired call_sprite_setColorShader_object_advanceOnTimerExpired(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setColorShader);
    return (call_sprite_setColorShader_result_object_advanceOnTimerExpired){ R3 };
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
typedef struct { bool z; bool n; bool c; bool v; } call_PlaySoundEffect_result_object_advanceOnTimerExpired;
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline call_PlaySoundEffect_result_object_advanceOnTimerExpired call_PlaySoundEffect_object_advanceOnTimerExpired(u32 sound_id, u32 sound_param) {
    SoundQueueFlags result = play_sound_effect(sound_id, sound_param);
    return (call_PlaySoundEffect_result_object_advanceOnTimerExpired){ (u32)result.lhs + (u32)result.rhs == 0, (s32)((u32)result.lhs + (u32)result.rhs) < 0, (u32)result.lhs + (u32)result.rhs < (u32)result.lhs, ((~((u32)result.lhs ^ (u32)result.rhs) & ((u32)result.lhs ^ ((u32)result.lhs + (u32)result.rhs))) >> 31) != 0 };
}

#define SOUND_TIMER_EXPIRED 0x194
#define COLOR_SHADER_EXPIRED 0xFFFF

/* Operands whose ADD reproduces a given set of N, Z, C, V flags. */
typedef struct {
    u32 lhs;
    u32 rhs;
} FlagOperands_object_advanceOnTimerExpired;

/* Indexed by N:Z:C:V. Combinations that arithmetic cannot produce are left as 0 + 0. */
static FlagOperands_object_advanceOnTimerExpired flag_operands_object_advanceOnTimerExpired(bool n, bool z, bool c, bool v) {
    static const FlagOperands_object_advanceOnTimerExpired table[16] = {
        [0x0] = { 1, 0 },
        [0x2] = { 2, 0xFFFFFFFF },
        [0x3] = { 0x80000000, 0x80000001 },
        [0x4] = { 0, 0 },
        [0x6] = { 1, 0xFFFFFFFF },
        [0x7] = { 0x80000000, 0x80000000 },
        [0x8] = { 0x80000000, 0 },
        [0x9] = { 0x40000000, 0x40000000 },
        [0xA] = { 0xFFFFFFFF, 0xFFFFFFFF },
    };
    return table[(n << 3) | (z << 2) | (c << 1) | (v << 0)];
}

/* Count down the object's timer. When it runs out, reset the sprite's color shader,
 * move the object on to its next state and play a sound effect.
 * timeLeft is written only while the timer is still running;
 * stateValue (left behind in r1) is written only when it expires. */
static FlagOperands_object_advanceOnTimerExpired advance_on_timer_expired(S2008450 *object, u32 soundArg, u32 *timeLeft, u32 *stateValue) {
    u32 timer = object->Animation;

    if (timer > 1) {
        object->Animation = timer - 1;
        *timeLeft = timer - 1;
        /* flags of the decrement: positive, nonzero, no borrow, no overflow */
        return flag_operands_object_advanceOnTimerExpired(false, false, true, false);
    }

    call_sprite_setColorShader_object_advanceOnTimerExpired(COLOR_SHADER_EXPIRED, (u32)(uintptr_t)object);
    object->ChipIndex = 0x1F;
    *stateValue = 0x23;
    object->Flags = *stateValue;
    object->ItemCount = 3;      /* restart the timer */
    object->CurAction = 8;

    call_PlaySoundEffect_result_object_advanceOnTimerExpired sound = call_PlaySoundEffect_object_advanceOnTimerExpired(SOUND_TIMER_EXPIRED, soundArg);
    return flag_operands_object_advanceOnTimerExpired(sound.n, sound.z, sound.c, sound.v);
}

/* object_advanceOnTimerExpired(r5 = object, r2 = passed on to PlaySoundEffect) */
Next object_advanceOnTimerExpired(void) {
    FlagOperands_object_advanceOnTimerExpired flags = advance_on_timer_expired(G(S2008450, R5), R2, &R0, &R1);
    SET_FLAGS_ADD(flags.lhs, flags.rhs);
    RETURN_TO_CALLER();
}

/* ── sprite_updateWhiteFlash ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; bool z, n, c, v; } call_sprite_setColorShader_result_sprite_updateWhiteFlash;
/* register form: generated wrapper: sprite_setColorShader has no typed C interface yet */
static inline call_sprite_setColorShader_result_sprite_updateWhiteFlash call_sprite_setColorShader_sprite_updateWhiteFlash(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setColorShader);
    return (call_sprite_setColorShader_result_sprite_updateWhiteFlash){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* White flash effect fields of the object in r5 */
#define FLASH_TIMER      0x0C  /* u16: frames until the next step */
#define FLASH_LEVEL      0x0E  /* u16: brightness, counts down to 0 */
#define FLASH_DONE_STATE 0x09  /* u8: set when the flash has faded out */

#define FLASH_STEP_FRAMES 3
#define FLASH_END_FRAMES  0x3C
#define FLASH_END_STATE   0x0C
#define SHADER_ENABLE     0x8000

typedef struct {
    u32 r0;
    u32 r1;
    u32 flags_lhs;  /* lhs + rhs yields the N/Z/C/V left on return */
    u32 flags_rhs;
} WhiteFlashResult;

/* Choose two operands whose ADDS produces the given N/Z/C/V flags. */
static void flags_as_addition(WhiteFlashResult *out, bool n, bool z, bool c, bool v) {
    if (v) {
        if (c) {
            out->flags_lhs = 0x80000000;
            out->flags_rhs = z ? 0x80000000 : 0x80000001;
        } else {
            out->flags_lhs = 0x40000000;
            out->flags_rhs = 0x40000000;
        }
    } else if (c) {
        out->flags_lhs = 0xFFFFFFFF;
        out->flags_rhs = z ? 1 : n ? 0xFFFFFFFF : 2;
    } else {
        out->flags_lhs = 0;
        out->flags_rhs = z ? 0 : n ? 0x80000000 : 1;
    }
}

/* Advance the sprite's white flash by one frame. When the step timer expires,
 * dim the flash one level and apply it as a gray colour shader. */
static WhiteFlashResult update_white_flash(S2008450 *sprite, u32 r1) {
    WhiteFlashResult result;
    u32 old_timer = sprite->ItemCount;
    u32 timer = old_timer - 1;

    sprite->ItemCount = timer;
    if (timer != 0) {
        result.r0 = timer;
        result.r1 = r1;
        /* flags of the timer decrement: borrow only if the timer was already 0 */
        flags_as_addition(&result, (timer >> 31) != 0, false, old_timer >= 1, false);
        return result;
    }

    u32 level = (u32)sprite->ChipIndex - 1;
    sprite->ChipIndex = level;
    if (level == 0) {
        sprite->CurAction = FLASH_END_STATE;
        sprite->ItemCount = FLASH_END_FRAMES;
    } else {
        sprite->ItemCount = FLASH_STEP_FRAMES;
    }

    /* same intensity in all three 5-bit colour channels */
    u32 intensity = sprite->PaletteBase;
    u32 color = intensity | (intensity << 5) | (intensity << 10) | SHADER_ENABLE;
    call_sprite_setColorShader_result_sprite_updateWhiteFlash shader = call_sprite_setColorShader_sprite_updateWhiteFlash(color, (u32)(uintptr_t)sprite);

    result.r0 = color;
    result.r1 = SHADER_ENABLE;
    flags_as_addition(&result, shader.n, shader.z, shader.c, shader.v);
    return result;
}

/* sprite_updateWhiteFlash(r5 = sprite) -> r0, r1, flags (r3 and lr come from the shader call) */
Next sprite_updateWhiteFlash(void) {
    WhiteFlashResult result = update_white_flash(G(S2008450, R5), R1);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_ADD(result.flags_lhs, result.flags_rhs);
    RETURN_TO_CALLER();
}

/* ── object_animCycleTimerStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_animCycleTimerStep(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_object_animCycleTimerStep;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_animCycleTimerStep call_sprite_loadAnimationData_object_animCycleTimerStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_animCycleTimerStep){ R2, R4, R5 };
}

typedef struct { u32 r1, r3; bool c, v; } call_sprite_noShadow_result_object_animCycleTimerStep;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_object_animCycleTimerStep call_sprite_noShadow_object_animCycleTimerStep(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_object_animCycleTimerStep){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_animCycleTimerStep (0811D058): count down the object's animation cycle timer.
 * When the timer runs out, switch to the next animation (base index + 4), reload the
 * sprite data, clear the shadow, and restart the timer at 0xF with the phase byte at 0x10.
 * Otherwise only the timer is decremented. */

#define OBJ_CYCLE_TIMER       0xC   /* u16: frames left in the current animation cycle */
#define OBJ_ANIM_BASE_INDEX   0x10  /* u8: base animation index */
#define OBJ_CYCLE_PHASE       0x9   /* u8: phase byte, set when a cycle completes */
#define NEXT_ANIM_OFFSET      4     /* the next animation is the base index plus 4 */
#define CYCLE_RELOAD_FRAMES   0xF
#define CYCLE_PHASE_DONE      0x10

/* r0 for the adapter, plus the operands of the CMP the adapter uses to set C and V.
 * N and Z are then set from r0 by SET_FLAGS_NZ. */
typedef struct {
    u32 r0;
    u32 cmp_lhs;
    u32 cmp_rhs;
} CycleStepResult;

/* Chooses CMP operands whose result has the requested carry and overflow flags. */
static void set_cmp_for_carry_overflow(CycleStepResult *res, bool carry, bool overflow) {
    if (carry) {
        res->cmp_lhs = overflow ? 0x80000000u : 1u;
        res->cmp_rhs = overflow ? 1u : 0u;
    } else {
        res->cmp_lhs = overflow ? 0x7FFFFFFFu : 0u;
        res->cmp_rhs = overflow ? 0xFFFFFFFFu : 1u;
    }
}

static CycleStepResult object_anim_cycle_timer_step(ObjectHeader *obj) {
    CycleStepResult res;
    u32 timer = LD16((u32)(uintptr_t)obj + OBJ_CYCLE_TIMER);
    u32 remaining = timer - 1;

    ST16((u32)(uintptr_t)obj + OBJ_CYCLE_TIMER, (u16)remaining);

    /* Timer still running: flags are those of timer - 1, i.e. CMP timer, 1. */
    if (remaining != 0) {
        res.r0 = remaining;
        res.cmp_lhs = timer;
        res.cmp_rhs = 1;
        return res;
    }

    /* Cycle complete: advance the animation and reload the sprite state. */
    call_sprite_setAnimation_object_animCycleTimerStep(NEXT_ANIM_OFFSET + LD8((u32)(uintptr_t)obj + OBJ_ANIM_BASE_INDEX), obj);
    call_sprite_loadAnimationData_object_animCycleTimerStep((u32)(uintptr_t)obj);
    call_sprite_noShadow_result_object_animCycleTimerStep shadow = call_sprite_noShadow_object_animCycleTimerStep((u32)(uintptr_t)obj);

    ST16((u32)(uintptr_t)obj + OBJ_CYCLE_TIMER, CYCLE_RELOAD_FRAMES);
    ST8((u32)(uintptr_t)obj + OBJ_CYCLE_PHASE, CYCLE_PHASE_DONE);

    /* MOVS r0, #0x10 leaves C and V as sprite_noShadow left them, so reproduce them. */
    res.r0 = CYCLE_PHASE_DONE;
    set_cmp_for_carry_overflow(&res, shadow.c, shadow.v);
    return res;
}

Next object_animCycleTimerStep(void) {
    CycleStepResult res = object_anim_cycle_timer_step(G(ObjectHeader, R5));
    SET_FLAGS_CMP(res.cmp_lhs, res.cmp_rhs);
    R0 = res.r0;
    SET_FLAGS_NZ(res.r0);
    RETURN_TO_CALLER();
}

/* ── battleObject_tickTimerThenSwitchAnim_811D080 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_tickTimerThenSwitchAnim_811D080(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battleObject_tickTimerThenSwitchAnim_811D080;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_tickTimerThenSwitchAnim_811D080 call_sprite_loadAnimationData_battleObject_tickTimerThenSwitchAnim_811D080(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_tickTimerThenSwitchAnim_811D080){ R2, R4, R5 };
}

typedef struct { u32 r1, r3; bool c, v; } call_sprite_noShadow_result_battleObject_tickTimerThenSwitchAnim_811D080;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_battleObject_tickTimerThenSwitchAnim_811D080 call_sprite_noShadow_battleObject_tickTimerThenSwitchAnim_811D080(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_battleObject_tickTimerThenSwitchAnim_811D080){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Battle object timer fields (byte offsets into the object) */
#define BOBJ_ANIM_STATE          0x09  /* byte: set to ANIM_STATE_AFTER_SWITCH when the timer runs out */
#define BOBJ_TIMER               0x0C  /* halfword: frames left before the animation switch */
#define BOBJ_ANIM_BASE           0x10  /* byte: base animation index; the new animation is base + 5 */

#define SWITCH_ANIM_OFFSET       5
#define ANIM_STATE_AFTER_SWITCH  0x14
#define TIMER_RELOAD            0x32

/* r0 result plus the compare pair the adapter feeds to SET_FLAGS_CMP. */
typedef struct {
    u32 r0;
    u32 flagsLhs;
    u32 flagsRhs;
} TimerTickResult;

typedef struct {
    u32 lhs;
    u32 rhs;
} ComparePair;

/* Compare pair whose CMP gives N=0, Z=0 and the requested C and V.
 * (C=0, V=1) cannot be produced by any CMP with a positive result; the
 * expired path must never see that combination from sprite_noShadow. */
static ComparePair positive_result_compare(bool c, bool v) {
    ComparePair pair;
    if (c && v) {               /* 0x80000000 - 1 = 0x7FFFFFFF, C=1, V=1 */
        pair.lhs = 0x80000000u;
        pair.rhs = 1;
    } else if (c) {             /* 2 - 1 = 1, C=1, V=0 */
        pair.lhs = 2;
        pair.rhs = 1;
    } else {                    /* 0 - 0x80000001 = 0x7FFFFFFF, C=0, V=0 */
        pair.lhs = 0;
        pair.rhs = 0x80000001u;
    }
    return pair;
}

/* Count the object's timer down. When it runs out, switch the object to its
 * next animation, turn its shadow off and reload the timer. */
static TimerTickResult battleObject_tick_timer(ObjectHeader *object) {
    TimerTickResult result;
    u32 timerBefore = LD16((u32)(uintptr_t)object + BOBJ_TIMER);
    u32 timerAfter = timerBefore - 1;

    ST16((u32)(uintptr_t)object + BOBJ_TIMER, timerAfter);

    if (timerAfter != 0) {
        /* Still counting: flags are those of timerBefore - 1. */
        result.r0 = timerAfter;
        result.flagsLhs = timerBefore;
        result.flagsRhs = 1;
        return result;
    }

    /* Timer expired: switch animation and turn off the shadow. */
    u32 newAnim = SWITCH_ANIM_OFFSET + LD8((u32)(uintptr_t)object + BOBJ_ANIM_BASE);
    call_sprite_setAnimation_battleObject_tickTimerThenSwitchAnim_811D080(newAnim, object);
    call_sprite_loadAnimationData_battleObject_tickTimerThenSwitchAnim_811D080((u32)(uintptr_t)object);
    call_sprite_noShadow_result_battleObject_tickTimerThenSwitchAnim_811D080 shadow = call_sprite_noShadow_battleObject_tickTimerThenSwitchAnim_811D080((u32)(uintptr_t)object);

    ST8((u32)(uintptr_t)object + BOBJ_ANIM_STATE, ANIM_STATE_AFTER_SWITCH);
    ST16((u32)(uintptr_t)object + BOBJ_TIMER, TIMER_RELOAD);

    /* Flags are those of MOV r0, #TIMER_RELOAD (N, Z cleared) plus the C and V
     * left by sprite_noShadow. */
    result.r0 = TIMER_RELOAD;
    ComparePair pair = positive_result_compare(shadow.c, shadow.v);
    result.flagsLhs = pair.lhs;
    result.flagsRhs = pair.rhs;
    return result;
}

/* battleObject_tickTimerThenSwitchAnim_811D080(r5 = object) -> r0, nz c v */
Next battleObject_tickTimerThenSwitchAnim_811D080(void) {
    TimerTickResult result = battleObject_tick_timer(G(ObjectHeader, R5));
    R0 = result.r0;
    SET_FLAGS_CMP(result.flagsLhs, result.flagsRhs);
    RETURN_TO_CALLER();
}

/* ── sub_811D0A8 ── */
/* sub_811D0A8: push {lr} / pop {pc}. The function does nothing but return to its
 * caller, so the typed body is empty. The saved-LR push/pop is not reproduced. */
static void return_immediately_sub_811D0A8(void) {
}

Next sub_811D0A8(void) {
    return_immediately_sub_811D0A8();
    RETURN_TO_CALLER();
}

/* ── sub_811D0AC ── */
/* Call an action handler by address, entering it with r0 = handler and
 * r1 = action offset as the original dispatcher does (register form). */
static void call_action_handler(u32 handler, u32 actionOffset) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = actionOffset;
    GUEST_CALL_ADDR(handler);
}

/* Run the handler for the object's current action. CurAction is already a byte
 * offset into the pointer table (0, 4, 8):
 * object_centerAndArmTimer, sub_811D0EC, sub_811D120. */
static void run_current_action(Rec_run_current_action_object *object) {
    u32 actionOffset = object->CurAction;
    u32 handler = off_811D0C0[actionOffset / sizeof(*off_811D0C0)];

    call_action_handler(handler, actionOffset);
}

/* sub_811D0AC(r5 = object); registers and flags are left as the handler leaves them */
Next sub_811D0AC(void) {
    run_current_action(G(Rec_run_current_action_object, R5));
    RETURN_TO_CALLER();
}

/* ── object_centerAndArmTimer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_sprite_setCoordinates_result_object_centerAndArmTimer;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_object_centerAndArmTimer call_sprite_setCoordinates_object_centerAndArmTimer(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_object_centerAndArmTimer){ R3 };
}

SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_object_centerAndArmTimer(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

/* Centers the object on screen, arms its 16-bit timer to 0x10, sets its state to 4,
 * and plays the log-out sound. Returns SOUND_LOG_OUT_76, the last value of r0 in the original.
 * sound_param is r2, which passes through to PlaySoundEffect unchanged. */
static u32 center_and_arm_timer(u32 sound_param, S2008450 *object) {
    call_sprite_setCoordinates_object_centerAndArmTimer(0x80, 0x80, (u32)(uintptr_t)object);   /* center the sprite at (0x80, 0x80) */
    object->ItemCount = 0x10;                         /* arm the timer */
    object->CurAction = 4;                               /* set state to 4 */
    call_PlaySoundEffect_object_centerAndArmTimer(SOUND_LOG_OUT_76, sound_param);
    return SOUND_LOG_OUT_76;
}

/* object_centerAndArmTimer: 0811D0CC-0811D0EC THUMB, inputs r2 r5, outputs r0 + flags/r1-r10 from PlaySoundEffect. */
Next object_centerAndArmTimer(void) {
    R0 = center_and_arm_timer(R2, G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sub_811D0EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6; } call_initGuiSprite_8002770_result_sub_811D0EC;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_sub_811D0EC call_initGuiSprite_8002770_sub_811D0EC(u32 r0, u32 r1, S2008450 *r5) {
    R0 = r0;
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_sub_811D0EC){ R4, R5, R6 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_811D0EC(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sub_811D0EC;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_811D0EC call_sprite_loadAnimationData_sub_811D0EC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_811D0EC){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_sub_811D0EC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_sub_811D0EC;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_sub_811D0EC call_sprite_setPriority_8002E14_sub_811D0EC(u32 r0, S2008450 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_sub_811D0EC){ R1, R2 };
}

typedef struct { u32 r3; bool c, v; } call_sprite_setSubRecordFieldA_8003060_result_sub_811D0EC;
/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline call_sprite_setSubRecordFieldA_8003060_result_sub_811D0EC call_sprite_setSubRecordFieldA_8003060_sub_811D0EC(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
    return (call_sprite_setSubRecordFieldA_8003060_result_sub_811D0EC){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Sprite countdown byte at +0xC and state byte at +9 of the sprite record (r5). */
#define SPRITE_COUNTDOWN        0xC
#define SPRITE_STATE_sub_811D0EC            0x9
#define COUNTDOWN_RELOAD_sub_811D0EC        0x1E
#define COUNTDOWN_END_STATE     0x8
#define GUI_SPRITE_ID           0x8A

typedef struct {
    u32 lhs;   /* SET_FLAGS_CMP operands that reproduce the flags after this path */
    u32 rhs;
    u32 r0;    /* value of r0 on return */
} CountdownResult_sub_811D0EC;

typedef struct {
    u32 lhs;
    u32 rhs;
} CmpOperands_sub_811D0EC;

/* CMP operands that give N=0, Z=0 with the requested carry and overflow.
 * CMP cannot produce carry clear with overflow set, so that case falls back to
 * carry clear and overflow clear. Verify this combination if it ever appears. */
static CmpOperands_sub_811D0EC cmp_operands_for_flags_sub_811D0EC(bool carry, bool overflow) {
    CmpOperands_sub_811D0EC ops;
    if (carry) {
        if (overflow) {
            ops.lhs = 0x80000000u;
            ops.rhs = 1;
        } else {
            ops.lhs = 2;
            ops.rhs = 1;
        }
    } else {
        ops.lhs = 0;
        ops.rhs = 0x80000001u;
    }
    return ops;
}

/* Decrement the countdown. While it is still running, just report the new value.
 * When it reaches zero, restart the GUI sprite, set up its animation, priority and
 * sub-record, then reload the countdown and set the end state. */
static CountdownResult_sub_811D0EC sprite_countdown_tick(u32 r1, S2008450 *r5_addr) {
    S2008450 *r5 = r5_addr;
    CountdownResult_sub_811D0EC res;
    u32 before = r5->Animation;
    u32 remaining = before - 1;

    r5->Animation = remaining;

    if (remaining != 0) {
        /* Flags as SUBS of the old countdown minus 1. */
        res.r0 = remaining;
        res.lhs = before;
        res.rhs = 1;
        return res;
    }

    call_initGuiSprite_8002770_sub_811D0EC(GUI_SPRITE_ID, r1, r5_addr);
    call_sprite_setAnimation_sub_811D0EC(0, ((ObjectHeader *)r5_addr));
    call_sprite_loadAnimationData_sub_811D0EC((u32)(uintptr_t)r5_addr);
    call_sprite_noShadow_sub_811D0EC((u32)(uintptr_t)r5_addr);
    call_sprite_setPriority_8002E14_sub_811D0EC(2, r5_addr);
    call_sprite_setSubRecordFieldA_8003060_result_sub_811D0EC sub = call_sprite_setSubRecordFieldA_8003060_sub_811D0EC(3, (u32)(uintptr_t)r5_addr);

    r5->Animation = COUNTDOWN_RELOAD_sub_811D0EC;
    r5->CurAction = COUNTDOWN_END_STATE;

    /* The last flag setter here is the MOVS of 8, which gives N=0, Z=0.
     * Carry and overflow come from the sub-record call. */
    {
        CmpOperands_sub_811D0EC ops = cmp_operands_for_flags_sub_811D0EC(sub.c, sub.v);
        res.lhs = ops.lhs;
        res.rhs = ops.rhs;
    }
    res.r0 = COUNTDOWN_END_STATE;
    return res;
}

/* sub_811D0EC(r1, r5) -> r0, flags */
Next sub_811D0EC(void) {
    CountdownResult_sub_811D0EC result = sprite_countdown_tick(R1, G(S2008450, R5));
    R0 = result.r0;
    SET_FLAGS_CMP(result.lhs, result.rhs);
    RETURN_TO_CALLER();
}

/* ── sub_811D120 ── */
/* sub_811D120: 0811D120-0811D124 THUMB. The original pushes LR and pops it into PC,
 * so it does nothing except return to its caller. The saved-register push/pop is
 * not reproduced; RETURN_TO_CALLER() performs the return. */
static void return_to_caller(void) {
    /* Nothing to do: the function is an empty return stub. */
}

/* sub_811D120(lr = return address): no inputs used, no outputs. */
Next sub_811D120(void) {
    return_to_caller();
    RETURN_TO_CALLER();
}

/* ── sub_811D124 ── */
/* Offset in the object (r5) of the current sub-state: a byte offset into the handler table. */
#define SUB_811D124_STATE_OFFSET 9

/* Call a state handler through its code address. The handler is entered with
 * r0 = its own address and r1 = the state offset, as the original leaves them.
 * Its results stay in the registers and flags for our caller. */
static void call_state_handler_sub_811D124(u32 handler, u32 state) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = state;
    GUEST_CALL_ADDR(handler);
}

/* Run the handler for the object's current sub-state. */
static void run_object_state_handler_sub_811D124(Rec_run_object_state_handler_sub_811D124_object *object) {
    u32 state = object->unk_09;
    u32 handler = off_811D138[state / sizeof(*off_811D138)];

    call_state_handler_sub_811D124(handler, state);
}

/* sub_811D124(r5 = object) -> whatever the state handler returns */
Next sub_811D124(void) {
    run_object_state_handler_sub_811D124(G(Rec_run_object_state_handler_sub_811D124_object, R5));
    RETURN_TO_CALLER();
}

/* ── sub_811D148 ── */
/* Reset an object's display-state fields: halfword at +0xC = 0xCF,
 * byte at +9 = 4, byte at +0xA = 0. Returns 0, the value left in r0. */
static u32 reset_object_state(Rec_reset_object_state_obj *obj) {
    obj->unk_0C = 0xCF;
    obj->unk_09 = 4;
    obj->unk_0A = 0;
    return 0;
}

/* sub_811D148(r5 = object) -> r0 = 0, flags set from r0 (MOVS r0, #0: Z set, N clear) */
Next sub_811D148(void) {
    R0 = reset_object_state(G(Rec_reset_object_state_obj, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_811D15C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_811D15C(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sub_811D15C;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_811D15C call_sprite_loadAnimationData_sub_811D15C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_811D15C){ R2, R4, R5 };
}

typedef struct { u32 r1, r3; } call_sprite_noShadow_result_sub_811D15C;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_sub_811D15C call_sprite_noShadow_sub_811D15C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_sub_811D15C){ R1, R3 };
}

typedef struct { u32 r1, r2, r3, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_sub_811D15C;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_811D15C call_PlaySoundEffect_sub_811D15C(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_811D15C){ R1, R2, R3, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Sprite animation timer. Each sprite has a countdown (u16 at +0xC). When it runs out,
 * the sprite moves to the next animation step: table entry index = u8 at +0xA, the
 * table holds (animation id, next timer) halfword pairs. It then reapplies the sprite
 * setup, plays the sound effect unless flag +5 is set, and sets state +9 to 8.
 *
 * Flags: the original's last flag-setting instruction differs per path, so the typed
 * function returns the CMP operands that reproduce it. The sound-effect path takes C/V
 * from PlaySoundEffect, which a single CMP cannot always reproduce; see
 * cmp_operands_for_cv. */

#define SPRITE_TIMER_OFF        0xC   /* u16 countdown */
#define SPRITE_ANIM_INDEX_OFF   0xA   /* u8 index into the animation table */
#define SPRITE_FLAG5_OFF        0x5   /* u8 flag: nonzero suppresses the sound */
#define SPRITE_STATE_OFF        0x9   /* u8 state byte, set to 8 on a step */
#define SFX_STEP_SOUND          0x1C6

typedef struct {
    u32 r0;        /* value left in r0 */
    u32 cmp_lhs;   /* flags are those of CMP cmp_lhs, cmp_rhs */
    u32 cmp_rhs;
} SpriteTimerTick;

/* CMP operands giving N=0, Z=0 with the requested C and V.
 * C=0,V=1 cannot be produced by CMP with N=0; that case is approximated and needs review. */
static void cmp_operands_for_cv(bool c, bool v, u32 *lhs, u32 *rhs) {
    if (c && !v) {
        *lhs = 1;
        *rhs = 0;
    } else if (!c && !v) {
        *lhs = 0;
        *rhs = 0x80000001u;
    } else if (c && v) {
        *lhs = 0x80000000u;
        *rhs = 1;
    } else {
        *lhs = 0;
        *rhs = 0x80000001u;   /* approximation for C=0,V=1 */
    }
}

static SpriteTimerTick sprite_timer_tick(S2008450 *sprite_addr) {
    S2008450 *sprite = sprite_addr;
    SpriteTimerTick res;

    /* Count the timer down; keep ticking while it is nonzero. */
    u32 timer = sprite->ItemCount;
    u32 remaining = timer - 1;
    sprite->ItemCount = remaining;
    if (remaining != 0) {
        res.r0 = remaining;
        res.cmp_lhs = timer;   /* flags of SUBS timer, 1 */
        res.cmp_rhs = 1;
        return res;
    }

    /* Timer expired: read the next animation step from the table. */
    u32 index = sprite->CurPhase;
    u32 anim_table = A_dword_811D198;
    u32 anim_id = LD16(anim_table + index);
    u32 next_timer = LD16(anim_table + index + 2);
    sprite->ItemCount = next_timer;

    call_sprite_setAnimation_sub_811D15C(anim_id, ((ObjectHeader *)sprite_addr));
    call_sprite_loadAnimationData_result_sub_811D15C loaded = call_sprite_loadAnimationData_sub_811D15C((u32)(uintptr_t)sprite_addr);
    call_sprite_noShadow_sub_811D15C((u32)(uintptr_t)sprite_addr);

    u32 flag5 = sprite->Param2;
    if (flag5 != 0) {
        res.cmp_lhs = flag5;   /* flags of CMP flag5, 0 */
        res.cmp_rhs = 0;
    } else {
        call_PlaySoundEffect_result_sub_811D15C sfx = call_PlaySoundEffect_sub_811D15C(SFX_STEP_SOUND, loaded.r2);
        cmp_operands_for_cv(sfx.c, sfx.v, &res.cmp_lhs, &res.cmp_rhs);
    }

    sprite->CurAction = 8;
    res.r0 = 8;
    return res;
}

/* sub_811D15C: r5 = sprite object. Returns r0 and the flags from the typed function. */
Next sub_811D15C(void) {
    SpriteTimerTick tick = sprite_timer_tick(G(S2008450, R5));
    R0 = tick.r0;
    SET_FLAGS_CMP(tick.cmp_lhs, tick.cmp_rhs);
    RETURN_TO_CALLER();
}

/* ── sub_811D19C ── */
/* Countdown timer at [r5+0xC]. While it is still running, store the decremented value.
 * When it reaches zero, reload it to 1, set [r5+9] = 0xC and [r5+0xA] = 1,
 * and return 1 in r0 and 0xC in r1. Otherwise r1 is returned unchanged. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 cmp_a;   /* operands of a CMP that reproduces the flags the original leaves */
    u32 cmp_b;
} TimerTickResult_sub_811D19C;

static TimerTickResult_sub_811D19C tick_countdown_timer(Rec_tick_countdown_timer_obj_2 *obj, u32 r1_in) {
    u32 timer = obj->unk_0C;
    u32 remaining = timer - 1;          /* 32-bit subtract, as the original's SUBS */
    obj->unk_0C = remaining;

    if (remaining != 0) {
        /* Flags from SUBS: same as CMP(timer, 1). */
        return (TimerTickResult_sub_811D19C){ remaining, r1_in, timer, 1 };
    }

    /* Timer expired: restart it at 1 and set the state bytes. */
    obj->unk_0C = 1;
    obj->unk_09 = 0xC;
    obj->unk_0A = 1;
    /* Flags left by MOVS r1,#0xC (NZ from 0xC) with C=1 from the earlier SUBS, V=0.
     * CMP(0xC, 0) produces exactly that. */
    return (TimerTickResult_sub_811D19C){ 1, 0xC, 0xC, 0 };
}

Next sub_811D19C(void) {
    TimerTickResult_sub_811D19C res = tick_countdown_timer(G(Rec_tick_countdown_timer_obj_2, R5), R1);
    R0 = res.r0;
    R1 = res.r1;
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);
    RETURN_TO_CALLER();
}

/* ── sub_811D1B4 ── */
/* sub_811D1B4: does nothing. The original pushes lr and pops it straight back into pc,
 * so control returns to the caller with every register and the stack unchanged.
 * The push/pop scratch write is not reproduced, as the conventions allow. */
static void return_without_effect(void) {
}

/* sub_811D1B4(): no inputs, no outputs, no flags. */
Next sub_811D1B4(void) {
    return_without_effect();
    RETURN_TO_CALLER();
}

/* ── objectDispatch ── */
/* Dispatch table for object states: one Thumb handler address per state.
 * The state byte is used as a byte offset into the table, as in the original code. */

/* Call the state handler through its code address. The handler reads its state
 * argument from r1, so r1 is set to the state before the call.
 * register form: the handler takes its state in r1, and the call goes through a code address. */
static void call_object_handler(u32 handler, u32 state) {
    R1 = state;
    GUEST_CALL_ADDR(handler);
}

/* Read the object's state byte (object + 9), look up its handler and run it. */
static void dispatch_object_state_objectDispatch(Rec_dispatch_object_state_objectDispatch_object *object) {
    u32 state = object->unk_09;
    u32 handler = off_811D1CC[state / sizeof(*off_811D1CC)];
    call_object_handler(handler, state);
}

/* objectDispatch (0811D1B8): r5 = object. Runs the handler for the object's current state.
 * Returns to the caller through the saved LR. */
Next objectDispatch(void) {
    dispatch_object_state_objectDispatch(G(Rec_dispatch_object_state_objectDispatch_object, R5));
    RETURN_TO_CALLER();
}

/* ── sub_811D1DC ── */
/* Look up the 4-byte table row selected by the byte at obj+5, store its low
 * halfword at obj+0xC, and set the state byte at obj+9 to 4.
 * Returns the row offset (index << 2), which the original leaves in r1. */
static u32 set_timer_from_table(Rec_set_timer_from_table_obj *obj) {
    u32 row_offset = (u32)obj->unk_05 << 2;
    u32 value = byte_811D1F4[row_offset / sizeof(*byte_811D1F4)];
    obj->unk_0C = (u16)value;
    obj->unk_09 = 4;
    return row_offset;
}

/* sub_811D1DC(r5 = entry object) -> r0 = 4, r1 = row offset.
 * The original's last flag writes are: C from the LSL #2 (bit 30 of a
 * zero-extended byte, so always 0), then N/Z from MOVS #4 (N = 0, Z = 0).
 * V is never written, so only N, Z and C are set here. */
Next sub_811D1DC(void) {
    R1 = set_timer_from_table(G(Rec_set_timer_from_table_obj, R5));
    R0 = 4;
    SET_FLAGS_NZ(4);
    cpu.c = 0;
    RETURN_TO_CALLER();
}

/* ── sub_811D20C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_811D20C(u32 animationIndex, u32 object) {
    set_sprite_animation_sprite_setAnimation(G(ObjectHeader, object), (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sub_811D20C;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_811D20C call_sprite_loadAnimationData_sub_811D20C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_811D20C){ R2, R4, R5 };
}

typedef struct { u32 r3; bool c, v; } call_sprite_noShadow_result_sub_811D20C;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_sub_811D20C call_sprite_noShadow_sub_811D20C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_sub_811D20C){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fields of the object in r5 */
#define OBJ_FLAGS        0x00
#define OBJ_VARIANT_sub_811D20C      0x05
#define OBJ_STATE_sub_811D20C        0x09
#define OBJ_TIMER        0x0C

#define TIMER_RELOAD_sub_811D20C     10
#define NO_ANIMATION     0xFF
#define FLAGS_WITH_SPRITE 0x23
#define NEXT_STATE       8

/* Count down the object's timer. When it expires, reload it, start the animation
 * chosen by the object's variant (if it has one) and move to state 8.
 * Returns the value left in r1: unchanged while the timer is still running. */
static u32 tick_then_start_variant_animation(u32 object, u32 r1) {
    u16 timer = (u16)(LD16(object + OBJ_TIMER) - 1);
    ST16(object + OBJ_TIMER, timer);
    if (timer != 0)
        return r1;

    ST16(object + OBJ_TIMER, TIMER_RELOAD_sub_811D20C);

    u32 result = A_byte_811D240;
    u8 animation = LD8(A_byte_811D240 + LD8(object + OBJ_VARIANT_sub_811D20C));
    if (animation != NO_ANIMATION) {
        call_sprite_setAnimation_sub_811D20C(animation, object);
        call_sprite_loadAnimationData_sub_811D20C(object);
        call_sprite_noShadow_sub_811D20C(object);
        ST8(object + OBJ_FLAGS, FLAGS_WITH_SPRITE);
        result = FLAGS_WITH_SPRITE;
    }

    ST8(object + OBJ_STATE_sub_811D20C, NEXT_STATE);
    return result;
}

/* sub_811D20C(r5 = object) -> r1; r2-r4 are whatever the sprite routines leave */
Next sub_811D20C(void) {
    R1 = tick_then_start_variant_animation(R5, R1);
    RETURN_TO_CALLER();
}

/* ── object_countdownFinishVariantAnim ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_countdownFinishVariantAnim(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4; ObjectHeader *r5; } call_sprite_loadAnimationData_result_object_countdownFinishVariantAnim;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_countdownFinishVariantAnim call_sprite_loadAnimationData_object_countdownFinishVariantAnim(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_countdownFinishVariantAnim){ R2, R4, G(ObjectHeader, R5) };
}

typedef struct { u32 r1, r3; } call_sprite_noShadow_result_object_countdownFinishVariantAnim;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_object_countdownFinishVariantAnim call_sprite_noShadow_object_countdownFinishVariantAnim(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_object_countdownFinishVariantAnim){ R1, R3 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool z, n, c, v; } call_PlaySoundEffect_result_object_countdownFinishVariantAnim;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_object_countdownFinishVariantAnim call_PlaySoundEffect_object_countdownFinishVariantAnim(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_object_countdownFinishVariantAnim){ R1, R2, R3, R4, R5, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_countdownFinishVariantAnim: 0811D248-0811D2C0 THUMB, bn6f asm32.s:33158
 *
 * Counts down the object's timer. When it reaches zero the object switches to its
 * finished state, picks an animation from a per-variant table, and plays up to two
 * sound effects from per-variant tables (the second one unless it is the 0xFFFF
 * "no sound" entry).
 *
 * Exit flags: taken from the last flag-setting instruction of each path, expressed
 * as CMP(lhs, rhs). Known gap: when the second PlaySoundEffect is called, the
 * original's exit flags are PlaySoundEffect's, which SET_FLAGS_CMP cannot reproduce.
 * The adapter returns a placeholder compare for that path, so flags there will differ.
 */

/* Exit r0 plus the operands of the flag-setting compare the original ends on. */
typedef struct {
    u32 r0;
    u32 cmp_lhs;
    u32 cmp_rhs;
} CountdownExit;

static CountdownExit countdown_finish_variant_anim(S2008450 *obj) {
    /* Tick the countdown: SUBS sets the flags as CMP(old, 1). */
    u32 old_timer = obj->ItemCount;
    u32 timer = old_timer - 1;
    obj->ItemCount = timer;
    if (timer != 0)
        return (CountdownExit){ timer, old_timer, 1 };

    /* Countdown finished: enter the finished state (0x23) and set the animation. */
    obj->Flags = 0x23;
    u32 variant = obj->Param2;
    call_sprite_setAnimation_object_countdownFinishVariantAnim(byte_811D2B8[variant], ((ObjectHeader *)obj));

    call_sprite_loadAnimationData_result_object_countdownFinishVariantAnim anim = call_sprite_loadAnimationData_object_countdownFinishVariantAnim((u32)(uintptr_t)obj);
    obj = (S2008450 *)anim.r5;
    call_sprite_noShadow_object_countdownFinishVariantAnim((u32)(uintptr_t)obj);
    obj->CurAction = 0x0C;

    /* Only object kind 9 plays sounds, and only for variants other than 5. */
    u32 kind = obj->Param1;
    if (kind != 9)
        return (CountdownExit){ kind, kind, 9 };
    variant = obj->Param2;
    if (variant == 5)
        return (CountdownExit){ variant, variant, 5 };

    /* Table entries are 16-bit, indexed by variant * 2. */
    u32 offset = variant << 1;
    u32 first_sound = byte_811D2A4[offset / sizeof(*byte_811D2A4)];
    call_PlaySoundEffect_result_object_countdownFinishVariantAnim first = call_PlaySoundEffect_object_countdownFinishVariantAnim(first_sound, anim.r2);

    /* Second sound plays unless its table entry is 0xFFFF. */
    u32 second_sound = byte_811D2AE[offset / sizeof(*byte_811D2AE)];
    if (second_sound == 0xFFFF)
        return (CountdownExit){ second_sound, second_sound, 0xFFFF };
    call_PlaySoundEffect_object_countdownFinishVariantAnim(second_sound, first.r2);

    /* Placeholder flags: the original's flags here come from PlaySoundEffect. */
    return (CountdownExit){ second_sound, second_sound, 0xFFFF };
}

/* Thin adapter: r5 -> r0 and flags. Other registers are set by the wrapper calls. */
Next object_countdownFinishVariantAnim(void) {
    CountdownExit result = countdown_finish_variant_anim(G(S2008450, R5));
    R0 = result.r0;
    SET_FLAGS_CMP(result.cmp_lhs, result.cmp_rhs);
    RETURN_TO_CALLER();
}

/* ── sub_811D2C0 ── */
/* sub_811D2C0: push {lr} / pop {pc}. Saves LR and returns straight to it, so there is no
 * work to do beyond returning to the caller. The saved-register push and pop are not
 * reproduced. */
static void return_to_saved_lr(void) {
}

/* sub_811D2C0(lr = return address): returns to the caller with no other effect. */
Next sub_811D2C0(void) {
    return_to_saved_lr();
    RETURN_TO_CALLER();
}

/* ── sub_811D2C4 ── */
/* sub_811D2C4: an empty leaf routine. The original pushes LR and pops it straight
 * into PC, which is a plain return to the caller. It changes no registers, flags,
 * or game state. */
static void empty_leaf_routine(void) {
    /* Nothing to do: the return itself is made by the adapter. */
}

Next sub_811D2C4(void) {
    empty_leaf_routine();
    RETURN_TO_CALLER();
}

/* ── object_waitTimerGotoState23 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_object_waitTimerGotoState23;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_object_waitTimerGotoState23 call_sprite_update_object_waitTimerGotoState23(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_object_waitTimerGotoState23){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_waitTimerGotoState23: 0811D2C8-0811D2E0 THUMB, bn6f asm32.s:33231
 * Counts down the object's wait timer (halfword at +0xC). When the timer is already zero,
 * the object switches to state 0x23. Then sprite_update runs, and its result and flags
 * are what the caller sees. */

#define OBJ_STATE_OFFSET            0x0   /* byte: current object state */
#define OBJ_TIMER_OFFSET            0xC   /* halfword: wait timer, frames remaining */
#define OBJ_STATE_WAIT_TIMER_DONE   0x23  /* state entered once the wait timer has run out */

static void object_countWaitTimer(S2008450 *object) {
    u16 timer = object->ItemCount;

    if (timer == 0) {
        object->Flags = OBJ_STATE_WAIT_TIMER_DONE;
    } else {
        object->ItemCount = (u16)(timer - 1);
    }

    /* Registers and flags after this call are those left by sprite_update. */
    call_sprite_update_object_waitTimerGotoState23(object);
}

Next object_waitTimerGotoState23(void) {
    object_countWaitTimer(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sub_811D2E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7; bool z, n, c, v; } call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result;
/* register form: generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A has no typed C interface yet */
static inline call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result call_sprite_clearScaleCounterAndMakeUnscalable_804668A(S2008450 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_clearScaleCounterAndMakeUnscalable_804668A);
    return (call_sprite_clearScaleCounterAndMakeUnscalable_804668A_result){ R0, R1, R2, R3, R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Tail-call the sprite routine, then return to the original caller.
 * The original pushes LR, calls sprite_clearScaleCounterAndMakeUnscalable_804668A,
 * and pops the saved LR into PC. The callee's results (r0-r7, flags) are left as they are. */
static void clear_scale_counter_and_unscalable(S2008450 *spriteR5) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A(spriteR5);
}

/* sub_811D2E0(r5 = sprite, lr = return address) -> r0-r7, flags, lr */
Next sub_811D2E0(void) {
    u32 return_addr = LR;                     /* the bl below overwrites LR, so keep the caller's */
    clear_scale_counter_and_unscalable(G(S2008450, R5));
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── sprite_unscaleActiveEntry ── */
/*
 * sprite_unscaleActiveEntry: For a slot index in the 0x58-byte struct array at 2008450, clears the slot's
 * sprite scale state (making it unscalable) if the slot is active.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0811D2E8-0811D2F8
 * THUMB, bn6f asm32.s:33261). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sprite_unscaleActiveEntry_typed) */
static Next L_sprite_unscaleActiveEntry(void) {
#define SAVE do { R5 = r5; } while (0)
#define LOAD do { r1 = R1; r5 = R5; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r1 = R1, r5 = R5, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0811D2E8: push {r5,lr} */
    { u32 a = SP - 8; SP = a;
      ST32(a, r5);
      ST32(a + 4, lr);
    }
    /* 0811D2EA: bl getStructFrom2008450 */
    {  SYNC_SNAP(R5) LR = (u32)0x811D2EE | 1u; CALL_LEAF(getStructFrom2008450, 0x811D2EE); SYNC_CHECK(0x811D2EE, R5); r1 = R1; lr = LR; nz = cpu.nz; RET_ASSERT(0x811D2EE); }
    /* 0811D2EE: beq locret_811D2F6 */
    if (COND_EQ) goto L_0811D2F6;
    /* 0811D2F0: mov r5, r1 */
    r5 = r1;
    /* 0811D2F2: bl sprite_clearScaleCounterAndMakeUnscalable_804668A */
    { R5 = r5;  LR = (u32)0x811D2F6 | 1u; CALL_LEAF(sprite_clearScaleCounterAndMakeUnscalable_804668A, 0x811D2F6);  lr = LR; RET_ASSERT(0x811D2F6); }
L_0811D2F6:;
    /* 0811D2F6: pop {r5,pc} */
    { u32 a = SP;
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
static void sprite_unscaleActiveEntry_typed(u32 index) {
    R0 = index;
    u32 return_address = LR;
    run(L_sprite_unscaleActiveEntry);
    LR = return_address;
}

/*
 * sprite_unscaleActiveEntry(r0 = index) -> nothing. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next sprite_unscaleActiveEntry(void) {
    sprite_unscaleActiveEntry_typed(R0);
    return DONE;
}

/* ── sub_811D2F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_SWI_LZ77UnCompReadNormalWrite8bit_result;
/* register form: generated wrapper: SWI_LZ77UnCompReadNormalWrite8bit has no typed C interface yet */
static inline call_SWI_LZ77UnCompReadNormalWrite8bit_result call_SWI_LZ77UnCompReadNormalWrite8bit(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SWI_LZ77UnCompReadNormalWrite8bit);
    return (call_SWI_LZ77UnCompReadNormalWrite8bit_result){ R3 };
}

typedef struct { u32 r4, r5, r6; } call_initGuiSprite_8002770_result_sub_811D2F8;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_sub_811D2F8 call_initGuiSprite_8002770_sub_811D2F8(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_sub_811D2F8){ R4, R5, R6 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_sub_811D2F8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sub_811D2F8;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_811D2F8 call_sprite_loadAnimationData_sub_811D2F8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_811D2F8){ R2, R4, R5 };
}

typedef struct { u32 r1; } call_sprite_noShadow_result;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result call_sprite_noShadow_sub_811D2F8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result){ R1 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_sub_811D2F8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_sub_811D2F8;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_sub_811D2F8 call_sprite_setPriority_8002E14_sub_811D2F8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_sub_811D2F8){ R1, R2 };
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_sub_811D2F8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_sub_811D2F8;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_sub_811D2F8 call_sprite_setSubEntryPaletteBank_800304A_sub_811D2F8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_sub_811D2F8){ R2 };
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_sub_811D2F8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 r1, r2, r4; } call_sub_811DC00_result_sub_811D2F8;
/* register form: generated wrapper: sub_811DC00 has no typed C interface yet */
static inline call_sub_811DC00_result_sub_811D2F8 call_sub_811DC00_sub_811D2F8(u32 r1) {
    R1 = r1;
    GUEST_CALL(sub_811DC00);
    return (call_sub_811DC00_result_sub_811D2F8){ R1, R2, R4 };
}

/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline void call_sprite_setCoordinates_sub_811D2F8(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_setFlip_result;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result call_sprite_setFlip(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Bit 31 of a sprite-source table entry marks an LZ77-compressed blob. */
#define SPRITE_SOURCE_LZ77_FLAG 0x80000000u

/* Sets up one battle sprite. The kind byte (+5) selects the source and GUI-id
 * entries, and the variant byte (+6) selects the slot, palette and position entries.
 * The variant offset is kept in a local: the value initGuiSprite returns in r6
 * is not the variant, so it is never read back. */
static void init_battle_sprite(u32 sprite) {
    ST8(sprite, 0x23);

    u32 kind_off = LD8(sprite + 5) << 2;     /* byte offset into the word tables, by kind */
    u32 variant_off = LD8(sprite + 6) << 2;  /* byte offset into the word tables, by variant */

    /* Decompress LZ77 sprite graphics if the source entry is flagged; the GUI
     * sprite then gets the data just past the 4-byte header. Otherwise pass the
     * source table address. */
    u32 source = off_811D3C8[kind_off / sizeof(*off_811D3C8)];
    u32 gui_source;
    if (source & SPRITE_SOURCE_LZ77_FLAG) {
        u32 dest = off_811D3BC[variant_off / sizeof(*off_811D3BC)];
        call_SWI_LZ77UnCompReadNormalWrite8bit(source & ~SPRITE_SOURCE_LZ77_FLAG, dest);
        gui_source = dest + 4;
    } else {
        gui_source = A_off_811D3C8;
    }

    call_initGuiSprite_8002770_result_sub_811D2F8 gui =
        call_initGuiSprite_8002770_sub_811D2F8(byte_811D39C[kind_off / sizeof(*byte_811D39C)], gui_source, sprite);
    sprite = gui.r5;

    call_sprite_setAnimation_sub_811D2F8(byte_811D404[(variant_off >> 2)], sprite);

    call_sprite_loadAnimationData_result_sub_811D2F8 anim = call_sprite_loadAnimationData_sub_811D2F8(sprite);
    sprite = anim.r5;

    call_sprite_noShadow_sub_811D2F8(sprite);
    call_sprite_setPalette_sub_811D2F8(0, sprite);
    call_sprite_setPriority_8002E14_sub_811D2F8(2, sprite);
    call_slotList_storeHalfwordAndClearField_800306C_sub_811D2F8(byte_811D390[variant_off / sizeof(*byte_811D390)], sprite);
    call_sprite_setSubEntryPaletteBank_800304A_sub_811D2F8(byte_811D40B[(variant_off >> 2)], sprite);
    call_sprite_setSubRecordFieldA_8003060_sub_811D2F8(3, sprite);

    /* Position: x comes from the table, y is computed from the table's second halfword. */
    u32 pos_x = byte_811D3FC[variant_off / sizeof(*byte_811D3FC)];
    u32 pos_y = call_sub_811DC00_sub_811D2F8(byte_811D3FC[variant_off / sizeof(*byte_811D3FC) + 1]).r1;
    ST16(sprite + 0x1A, pos_x);
    ST16(sprite + 0x1E, pos_y);
    call_sprite_setCoordinates_sub_811D2F8(pos_x, pos_y, sprite);

    ST16(sprite + 0x14, off_811D3F4[variant_off / sizeof(*off_811D3F4)]);
    ST16(sprite + 0x16, 0);

    /* Flip the sprite horizontally for the non-zero variant. */
    call_sprite_setFlip(variant_off != 0 ? 1 : 0, sprite);
}

Next sub_811D2F8(void) {
    /* The original pops r4-r7 back to their entry values on return. */
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    init_battle_sprite(entry_r5);
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── sub_811D410 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6; } call_initGuiSprite_8002770_result_sub_811D410;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_sub_811D410 call_initGuiSprite_8002770_sub_811D410(u32 r0, u32 r1, S2008450 *r5) {
    R0 = r0;
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_sub_811D410){ R4, R5, R6 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_811D410(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sub_811D410;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_811D410 call_sprite_loadAnimationData_sub_811D410(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_811D410){ R2, R4, R5 };
}

typedef struct { u32 r1; } call_sprite_noShadow_result_sub_811D410;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_sub_811D410 call_sprite_noShadow_sub_811D410(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_sub_811D410){ R1 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_sub_811D410(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_sub_811D410;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_sub_811D410 call_sprite_setPriority_8002E14_sub_811D410(u32 r0, S2008450 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_sub_811D410){ R1, R2 };
}

void slot_store_halfword_and_clear_field(u16 value, u32 slot);
/* generated wrapper: slotList_storeHalfwordAndClearField_800306C calls its typed function slot_store_halfword_and_clear_field directly (C values, no guest registers) */
static inline void call_slotList_storeHalfwordAndClearField_800306C_sub_811D410(u32 value, S2008450 *slot) {
    slot_store_halfword_and_clear_field((u16)value, (u32)(uintptr_t)slot);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_sub_811D410;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_sub_811D410 call_sprite_setSubEntryPaletteBank_800304A_sub_811D410(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_sub_811D410){ R2 };
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_sub_811D410(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 r1, r2, r4; } call_sub_811DC00_result_sub_811D410;
/* register form: generated wrapper: sub_811DC00 has no typed C interface yet */
static inline call_sub_811DC00_result_sub_811D410 call_sub_811DC00_sub_811D410(u32 r1) {
    R1 = r1;
    GUEST_CALL(sub_811DC00);
    return (call_sub_811DC00_result_sub_811D410){ R1, R2, R4 };
}

typedef struct { u32 r3; bool c, v; } call_sprite_setCoordinates_result_sub_811D410;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_sub_811D410 call_sprite_setCoordinates_sub_811D410(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_sub_811D410){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_811D410: sets up the sprite object at r5. Stores 0x23 at the object's
 * first byte, initialises the sprite graphics, animation, palette, priority,
 * slot list, and coordinates, then stores 0x15 at object+0x12.
 * Returns 0x15. The adapter sets N/Z from it; C/V stay as the last callee left them. */
static u32 init_sprite_object(S2008450 *object_addr) {
    S2008450 *object = object_addr;
    object->Flags = 0x23;
    call_initGuiSprite_8002770_sub_811D410(0x8E, 0x23, object_addr);
    call_sprite_setAnimation_sub_811D410(0, ((ObjectHeader *)object_addr));
    call_sprite_loadAnimationData_sub_811D410((u32)(uintptr_t)object_addr);
    call_sprite_noShadow_sub_811D410((u32)(uintptr_t)object_addr);
    call_sprite_setPalette_sub_811D410(0, (u32)(uintptr_t)object_addr);
    call_sprite_setPriority_8002E14_sub_811D410(2, object_addr);
    call_slotList_storeHalfwordAndClearField_800306C_sub_811D410(0x180, object_addr);
    call_sprite_setSubEntryPaletteBank_800304A_sub_811D410(3, (u32)(uintptr_t)object_addr);
    call_sprite_setSubRecordFieldA_8003060_sub_811D410(5, (u32)(uintptr_t)object_addr);

    /* sub_811DC00 takes r1 = 0x70; its r1 result is the x/y argument for setCoordinates */
    call_sub_811DC00_result_sub_811D410 coords = call_sub_811DC00_sub_811D410(0x70);
    call_sprite_setCoordinates_sub_811D410(0x78, coords.r1, (u32)(uintptr_t)object_addr);

    object->Scale = 0x15;
    return 0x15;
}

/* sub_811D410(r5 = sprite object) -> r0 = 0x15, N/Z from r0 */
Next sub_811D410(void) {
    R0 = init_sprite_object(G(S2008450, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── initSpriteVariant ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
/* generated wrapper: initGuiSprite_8002770 calls its typed function init_gui_sprite_initGuiSprite_8002770 directly (C values, no guest registers) */
static inline void call_initGuiSprite_8002770_initSpriteVariant(u32 spriteId, u32 fallbackSprite, u32 object) {
    init_gui_sprite_initGuiSprite_8002770(spriteId, fallbackSprite, object, 0x80);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_initSpriteVariant(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_initSpriteVariant;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_initSpriteVariant call_sprite_loadAnimationData_initSpriteVariant(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_initSpriteVariant){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_initSpriteVariant(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_initSpriteVariant(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r2; } call_sprite_setPriority_8002E14_result_initSpriteVariant;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_initSpriteVariant call_sprite_setPriority_8002E14_initSpriteVariant(u32 r0, ObjectHeader *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_initSpriteVariant){ R2 };
}

void slot_store_halfword_and_clear_field(u16 value, u32 slot);
/* generated wrapper: slotList_storeHalfwordAndClearField_800306C calls its typed function slot_store_halfword_and_clear_field directly (C values, no guest registers) */
static inline void call_slotList_storeHalfwordAndClearField_800306C_initSpriteVariant(u32 value, ObjectHeader *slot) {
    slot_store_halfword_and_clear_field((u16)value, (u32)(uintptr_t)slot);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_initSpriteVariant;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_initSpriteVariant call_sprite_setSubEntryPaletteBank_800304A_initSpriteVariant(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_initSpriteVariant){ R2 };
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_initSpriteVariant(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 r1, r2, r4; } call_sub_811DC00_result;
/* register form: generated wrapper: sub_811DC00 has no typed C interface yet */
static inline call_sub_811DC00_result call_sub_811DC00(u32 r1) {
    R1 = r1;
    GUEST_CALL(sub_811DC00);
    return (call_sub_811DC00_result){ R1, R2, R4 };
}

/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline void call_sprite_setCoordinates_initSpriteVariant(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
}

typedef struct { u32 r3; bool z, n, c, v; } call_sprite_setColorShader_result;
/* register form: generated wrapper: sprite_setColorShader has no typed C interface yet */
static inline call_sprite_setColorShader_result call_sprite_setColorShader(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setColorShader);
    return (call_sprite_setColorShader_result){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    oSpriteVariant_Flags = 0x00,
    oSpriteVariant_Kind = 0x04,     /* 1 selects the first of each pair of settings */
    oSpriteVariant_Index = 0x05,    /* row in the sprite/animation/palette tables */
    oSpriteVariant_0C = 0x0C
};

/* Set up the GUI sprite object for the variant stored in `object`: load its graphics,
 * animation and palette from the per-variant tables, apply the kind-dependent
 * settings, place it and tint it with the 0x7FFF colour shader.
 * Returns the object's kind byte, which the original leaves in r1. */
static u32 init_sprite_variant(ObjectHeader *object) {
    u32 kind;

    object->Flags = 0x23;

    call_initGuiSprite_8002770_initSpriteVariant(
        byte_811D4E8[LD8((u32)(uintptr_t)object + oSpriteVariant_Index)],
        A_byte_811D4E8, (u32)(uintptr_t)object);
    call_sprite_setAnimation_initSpriteVariant(byte_811D51C[LD8((u32)(uintptr_t)object + oSpriteVariant_Index)], object);
    call_sprite_loadAnimationData_initSpriteVariant((u32)(uintptr_t)object);
    call_sprite_noShadow_initSpriteVariant((u32)(uintptr_t)object);
    call_sprite_setPalette_initSpriteVariant(byte_811D526[LD8((u32)(uintptr_t)object + oSpriteVariant_Index)], (u32)(uintptr_t)object);
    call_sprite_setPriority_8002E14_initSpriteVariant(2, object);

    call_slotList_storeHalfwordAndClearField_800306C_initSpriteVariant(
        LD8((u32)(uintptr_t)object + oSpriteVariant_Kind) == 1 ? 0x100 : 0x200, object);
    call_sprite_setSubEntryPaletteBank_800304A_initSpriteVariant(
        LD8((u32)(uintptr_t)object + oSpriteVariant_Kind) == 1 ? 2 : 6, (u32)(uintptr_t)object);
    call_sprite_setSubRecordFieldA_8003060_initSpriteVariant(4, (u32)(uintptr_t)object);

    /* sub_811DC00 adjusts the second coordinate (0x80) before the sprite is placed. */
    call_sub_811DC00_result position = call_sub_811DC00(0x80);
    call_sprite_setCoordinates_initSpriteVariant(0x78, position.r1, (u32)(uintptr_t)object);

    kind = LD8((u32)(uintptr_t)object + oSpriteVariant_Kind);
    ST8((u32)(uintptr_t)object + oSpriteVariant_0C, kind == 1 ? 0x10 : 0x11);

    call_sprite_setColorShader(0x7FFF, (u32)(uintptr_t)object);
    return kind;
}

/* initSpriteVariant(r5 = object). r0, r2, r3 and the N/Z/C/V flags are left as
 * the final callees leave them; r1 is the object's kind byte. */
Next initSpriteVariant(void) {
    R1 = init_sprite_variant(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── object_initIndexedVariantSprite_811D530 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
/* generated wrapper: initGuiSprite_8002770 calls its typed function init_gui_sprite_initGuiSprite_8002770 directly (C values, no guest registers) */
static inline void call_initGuiSprite_8002770_object_initIndexedVariantSprite_811D530(u32 spriteId, u32 fallbackSprite, u32 object) {
    init_gui_sprite_initGuiSprite_8002770(spriteId, fallbackSprite, object, 0x80);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_initIndexedVariantSprite_811D530(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_object_initIndexedVariantSprite_811D530;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_initIndexedVariantSprite_811D530 call_sprite_loadAnimationData_object_initIndexedVariantSprite_811D530(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_initIndexedVariantSprite_811D530){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_object_initIndexedVariantSprite_811D530(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_object_initIndexedVariantSprite_811D530(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r2; } call_sprite_setPriority_8002E14_result_object_initIndexedVariantSprite_811D530;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_object_initIndexedVariantSprite_811D530 call_sprite_setPriority_8002E14_object_initIndexedVariantSprite_811D530(u32 r0, S2008450 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_object_initIndexedVariantSprite_811D530){ R2 };
}

void slot_store_halfword_and_clear_field(u16 value, u32 slot);
/* generated wrapper: slotList_storeHalfwordAndClearField_800306C calls its typed function slot_store_halfword_and_clear_field directly (C values, no guest registers) */
static inline void call_slotList_storeHalfwordAndClearField_800306C_object_initIndexedVariantSprite_811D530(u32 value, S2008450 *slot) {
    slot_store_halfword_and_clear_field((u16)value, (u32)(uintptr_t)slot);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_object_initIndexedVariantSprite_811D530;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_object_initIndexedVariantSprite_811D530 call_sprite_setSubEntryPaletteBank_800304A_object_initIndexedVariantSprite_811D530(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_object_initIndexedVariantSprite_811D530){ R2 };
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_object_initIndexedVariantSprite_811D530(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 r3; bool z, n, c, v; } call_sprite_setCoordinates_result_object_initIndexedVariantSprite_811D530;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_object_initIndexedVariantSprite_811D530 call_sprite_setCoordinates_object_initIndexedVariantSprite_811D530(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_object_initIndexedVariantSprite_811D530){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_initIndexedVariantSprite_811D530: 0811D530-0811D5F8 THUMB, bn6f asm32.s:33504.
 * Marks the object live, then sets up its sprite from the tables indexed by the
 * object's variant byte (offset 5). The variant byte is re-read before each use,
 * as the original does, because the callees may change it. The original leaves
 * r2 = variant * 4 (the offset of the last table lookup), so that is returned. */

#define OBJ_VARIANT_OFFSET 5   /* byte in the object that selects the variant row */

/* Current variant of the object. */
static u32 variant_index(S2008450 *obj) {
    return obj->Param2;
}

/* Set up the sprite for one variant. Returns variant * 4, the value the original leaves in r2. */
static u32 init_indexed_variant_sprite(S2008450 *obj_addr) {
    S2008450 *obj = obj_addr;
    u32 variant;

    obj->Flags = 1;   /* first byte = 1: the object is live */

    variant = variant_index(obj_addr);
    call_initGuiSprite_8002770_object_initIndexedVariantSprite_811D530(byte_811D5B0[variant], A_byte_811D5B0, (u32)(uintptr_t)obj_addr);

    call_sprite_setAnimation_object_initIndexedVariantSprite_811D530(0, ((ObjectHeader *)obj_addr));
    call_sprite_loadAnimationData_object_initIndexedVariantSprite_811D530((u32)(uintptr_t)obj_addr);
    call_sprite_noShadow_object_initIndexedVariantSprite_811D530((u32)(uintptr_t)obj_addr);

    call_sprite_setPalette_object_initIndexedVariantSprite_811D530(byte_811D5F2[variant_index(obj_addr)], (u32)(uintptr_t)obj_addr);
    call_sprite_setPriority_8002E14_object_initIndexedVariantSprite_811D530(3, obj_addr);

    call_slotList_storeHalfwordAndClearField_800306C_object_initIndexedVariantSprite_811D530(
        byte_811D598[variant_index(obj_addr)], obj_addr);
    call_sprite_setSubEntryPaletteBank_800304A_object_initIndexedVariantSprite_811D530(byte_811D5E8[variant_index(obj_addr)], (u32)(uintptr_t)obj_addr);
    call_sprite_setSubRecordFieldA_8003060_object_initIndexedVariantSprite_811D530(byte_811D5ED[variant_index(obj_addr)], (u32)(uintptr_t)obj_addr);

    /* Position: the table holds an (x, y) pair of halfwords per variant. */
    variant = variant_index(obj_addr);
    call_sprite_setCoordinates_object_initIndexedVariantSprite_811D530(byte_811D5D4[variant].unk_00,
                               byte_811D5D4[variant].unk_02,
                               (u32)(uintptr_t)obj_addr);

    return variant * 4;
}

/* Thin adapter. The flags come from the final sprite_setCoordinates call, and r0, r1, r3-r7
 * and lr are left by the callees. Only r2 is written here, from the typed function's result. */
Next object_initIndexedVariantSprite_811D530(void) {
    R2 = init_indexed_variant_sprite(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── object_spawnCenteredSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_SWI_LZ77UnCompReadNormalWrite8bit_result_object_spawnCenteredSprite;
/* register form: generated wrapper: SWI_LZ77UnCompReadNormalWrite8bit has no typed C interface yet */
static inline call_SWI_LZ77UnCompReadNormalWrite8bit_result_object_spawnCenteredSprite call_SWI_LZ77UnCompReadNormalWrite8bit_object_spawnCenteredSprite(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SWI_LZ77UnCompReadNormalWrite8bit);
    return (call_SWI_LZ77UnCompReadNormalWrite8bit_result_object_spawnCenteredSprite){ R3 };
}

typedef struct { u32 r4, r5, r6; } call_initGuiSprite_8002770_result_object_spawnCenteredSprite;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_object_spawnCenteredSprite call_initGuiSprite_8002770_object_spawnCenteredSprite(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_object_spawnCenteredSprite){ R4, R5, R6 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_spawnCenteredSprite(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_object_spawnCenteredSprite;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_spawnCenteredSprite call_sprite_loadAnimationData_object_spawnCenteredSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_spawnCenteredSprite){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_object_spawnCenteredSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r1, r2, r4; } call_sub_811DC00_result_object_spawnCenteredSprite;
/* register form: generated wrapper: sub_811DC00 has no typed C interface yet */
static inline call_sub_811DC00_result_object_spawnCenteredSprite call_sub_811DC00_object_spawnCenteredSprite(u32 r1) {
    R1 = r1;
    GUEST_CALL(sub_811DC00);
    return (call_sub_811DC00_result_object_spawnCenteredSprite){ R1, R2, R4 };
}

typedef struct { u32 r3; } call_sprite_setCoordinates_result_object_spawnCenteredSprite;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_object_spawnCenteredSprite call_sprite_setCoordinates_object_spawnCenteredSprite(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_object_spawnCenteredSprite){ R3 };
}

/* object_spawnCenteredSprite (0x0811D5F8): decompresses the sprite graphics into
 * unk_201AA00, initialises the GUI sprite in slot 0x8F, plays animation 0, and
 * places the sprite at (0x80, 0x80). The object to spawn into arrives in r5. */
static void spawn_centered_sprite(u32 objectRef) {
    const u32 spriteBuffer = A_unk_201AA00;
    BattleObject *obj = G(BattleObject, objectRef);

    /* Decompress the sprite graphics into the buffer. */
    call_SWI_LZ77UnCompReadNormalWrite8bit_object_spawnCenteredSprite(A_comp_82FCA14, spriteBuffer);

    /* Set up the GUI sprite, keeping the object handle it returns. */
    obj = G(BattleObject, call_initGuiSprite_8002770_object_spawnCenteredSprite(0x8F, spriteBuffer + 4, (u32)(uintptr_t)obj).r5);

    /* Select animation 0 and load its frame data. */
    call_sprite_setAnimation_object_spawnCenteredSprite(0, ((ObjectHeader *)obj));
    obj = G(BattleObject, call_sprite_loadAnimationData_object_spawnCenteredSprite((u32)(uintptr_t)obj).r5);

    /* No shadow for this sprite. */
    call_sprite_noShadow_object_spawnCenteredSprite((u32)(uintptr_t)obj);

    /* Place the sprite at the screen centre (0x80, 0x80). The original's r0 is
     * still 0x80 when sprite_setCoordinates is called, so it is passed unchanged. */
    {
        u32 centreY = call_sub_811DC00_object_spawnCenteredSprite(0x80).r1;
        call_sprite_setCoordinates_object_spawnCenteredSprite(0x80, centreY, (u32)(uintptr_t)obj);
    }
}

Next object_spawnCenteredSprite(void) {
    spawn_centered_sprite(R5);
    RETURN_TO_CALLER();
}

/* ── object_updatePosition ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct { u32 flagByte; BattleObject *address; u32 offset; bool z; } call_getStructFrom2008450_result_object_updatePosition;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_object_updatePosition call_getStructFrom2008450_object_updatePosition(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_object_updatePosition){ result.flagByte, G(BattleObject, result.address), result.offset, result.flagByte == 0 };
}

u32 object_move_by_velocity(u32 obj);
/* generated wrapper: object_moveByVelocity calls its typed function object_move_by_velocity directly (C values, no guest registers) */
static inline u32 call_object_moveByVelocity(u32 obj) {
    return object_move_by_velocity(obj);
}

typedef struct { u32 r0, r1, r3; } call_object_syncSpritePosition_result;
/* register form: generated wrapper: object_syncSpritePosition has no typed C interface yet */
static inline call_object_syncSpritePosition_result call_object_syncSpritePosition(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(object_syncSpritePosition);
    return (call_object_syncSpritePosition_result){ R0, R1, R3 };
}

/* object_updatePosition: moves one object by its velocity and resyncs its sprite.
 * r2 = object handle, r3 = passthrough, r5 = caller's value (preserved).
 * If the handle has no struct (Z set), nothing is changed and r0..r2 are the lookup results.
 * Otherwise r1 from the lookup is the object pointer, moveByVelocity's r2 is returned in r2,
 * and syncSpritePosition's r0, r1, r3 are returned. r3 and r5 pass through unchanged on the
 * no-struct path. The original's push/pop of r5/lr is not reproduced. The adapter restores r5
 * on return, since the wrapper calls overwrite it with the object pointer. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r5;
} PositionUpdate;

static PositionUpdate update_position(u32 object_handle, u32 r3_in, u32 r5_in) {
    call_getStructFrom2008450_result_object_updatePosition found = call_getStructFrom2008450_object_updatePosition(object_handle);
    PositionUpdate out = { found.flagByte, (u32)(uintptr_t)found.address, found.offset, r3_in, r5_in };

    if (found.z)                       /* beq: no struct for this handle, nothing to do */
        return out;

    BattleObject *object = found.address;             /* mov r5, r1: the object pointer */
    out.r2 = call_object_moveByVelocity((u32)(uintptr_t)object);

    call_object_syncSpritePosition_result synced = call_object_syncSpritePosition(object);
    out.r0 = synced.r0;
    out.r1 = synced.r1;
    out.r3 = synced.r3;
    return out;
}

/* sub_811D634(r2 = object handle, r3 = passthrough, r5 = preserved) -> r0 r1 r2 r3 r5 */
Next object_updatePosition(void) {
    PositionUpdate r = update_position(R2, R3, R5);
    R0 = r.r0;
    R1 = r.r1;
    R2 = r.r2;
    R3 = r.r3;
    R5 = r.r5;
    RETURN_TO_CALLER();
}

/* ── sub_811D66C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct { u32 flagByte; Rec_getStructFrom2008450_result_sub_811D66C_address *address; bool z; } call_getStructFrom2008450_result_sub_811D66C;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_sub_811D66C call_getStructFrom2008450_sub_811D66C(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_sub_811D66C){ result.flagByte, G(Rec_getStructFrom2008450_result_sub_811D66C_address, result.address), result.flagByte == 0 };
}

/* Results the original leaves in r0, r1 and r3. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r3;
} ScaleStoreResult;

/* The original multiplies the value by 0x32 << 1 (= 100), then divides by that same 100 (BIOS Div). */
#define SCALE_FACTOR 100
/* Offset of the 16-bit scaled-value field in the struct returned by getStructFrom2008450. */
#define SCALED_VALUE_OFFSET 0x14

/* Looks up the struct for `key`. If found, stores the scaled value into it (negated when key != 0)
 * and returns the values the original leaves in r0, r1 and r3. If not found, stores nothing.
 * getStructFrom2008450 does not report r3, so r3 is passed in and returned unchanged on that path. */
static ScaleStoreResult scale_and_store_value(s32 value, u32 key, u32 r3_in) {
    call_getStructFrom2008450_result_sub_811D66C found = call_getStructFrom2008450_sub_811D66C(key);
    ScaleStoreResult out;

    if (found.z) {
        out.r0 = found.flagByte;
        out.r1 = (u32)(uintptr_t)found.address;
        out.r3 = r3_in;
        return out;
    }

    /* Division by the same factor gives back the value, unless the 32-bit product wrapped. */
    s32 scaled = (s32)((u32)value * SCALE_FACTOR);
    s32 quotient = scaled / SCALE_FACTOR;
    s32 remainder = scaled % SCALE_FACTOR;
    u32 magnitude = (quotient < 0) ? (0u - (u32)quotient) : (u32)quotient;

    /* A nonzero key flips the sign of the stored value. */
    bool negate = (key != 0);
    u32 stored = negate ? (0u - (u32)quotient) : (u32)quotient;

    found.address->unk_14 = (u16)stored;

    out.r0 = stored;
    out.r1 = negate ? 0xFFFFFFFFu : (u32)remainder;
    out.r3 = magnitude;
    return out;
}

/* sub_811D66C(r0 = value, r1 = key) -> r0, r1, r3 */
Next sub_811D66C(void) {
    ScaleStoreResult res = scale_and_store_value((s32)R0, R1, R3);
    R0 = res.r0;
    R1 = res.r1;
    R3 = res.r3;
    RETURN_TO_CALLER();
}

/* ── e_setEntryField14Signed ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct { u32 flagByte; Rec_getStructFrom2008450_result_sub_811D66C_address *address; bool z; } call_getStructFrom2008450_result_e_setEntryField14Signed;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_e_setEntryField14Signed call_getStructFrom2008450_e_setEntryField14Signed(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_e_setEntryField14Signed){ result.flagByte, G(Rec_getStructFrom2008450_result_sub_811D66C_address, result.address), result.flagByte == 0 };
}

/* e_setEntryField14Signed: a bool/mode argument selects the sign. If the lookup
 * returns nothing (Z set), nothing is written. Otherwise the scaled value is stored
 * as a halfword at entity+0x14, negated when mode is nonzero.
 * r0 = value, r1 = mode (also passed to getStructFrom2008450), r3 is kept unless
 * the divide path runs. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r3;
} SetEntryField14Result;

static SetEntryField14Result set_entry_field14_signed(u32 value, u32 mode, u32 r3_in) {
    SetEntryField14Result out;
    call_getStructFrom2008450_result_e_setEntryField14Signed lookup = call_getStructFrom2008450_e_setEntryField14Signed(mode);

    /* Lookup returned no entity: the original branches out and leaves r3 alone. */
    if (lookup.z) {
        out.r0 = lookup.flagByte;
        out.r1 = (u32)(uintptr_t)lookup.address;
        out.r3 = r3_in;
        return out;
    }

    Rec_getStructFrom2008450_result_sub_811D66C_address *entity = lookup.address;

    /* value * 100, truncated to 32 bits, then divided by 100 (BIOS Div semantics):
     * quotient -> r0, remainder -> r1, |quotient| -> r3. */
    s32 numerator = (s32)(value * 100u);
    s32 quotient = numerator / 100;
    s32 remainder = numerator % 100;
    u32 magnitude = (u32)(quotient < 0 ? -quotient : quotient);

    /* Negate the result when mode is nonzero. */
    s32 final_value = (mode != 0) ? -quotient : quotient;

    /* Store the low halfword at entity+0x14. */
    entity->unk_14 = (u16)final_value;

    out.r0 = (u32)final_value;
    out.r1 = (mode != 0) ? 0xFFFFFFFFu : (u32)remainder;
    out.r3 = magnitude;
    return out;
}

Next e_setEntryField14Signed(void) {
    SetEntryField14Result r = set_entry_field14_signed(R0, R1, R3);
    R0 = r.r0;
    R1 = r.r1;
    R3 = r.r3;
    RETURN_TO_CALLER();
}

/* ── object_moveByVelocity ── */
/* Object position is 8.8 fixed point: X at +0x18, Y at +0x1C.
 * Velocity is a signed halfword per axis: VX at +0x14, VY at +0x16.
 * Each velocity is shifted left by 8 and added to its position. */
#define OBJ_VEL_X 0x14
#define OBJ_VEL_Y 0x16
#define OBJ_POS_X 0x18
#define OBJ_POS_Y 0x1C

/* Advance one position component by its velocity (signed, 8.8 fixed point). */
static void add_velocity_to_axis(u32 obj, u32 pos_offset, u32 vel_offset) {
    s32 velocity = (s32)LDS16(obj + vel_offset);
    u32 position = LD32(obj + pos_offset);
    ST32(obj + pos_offset, position + ((u32)velocity << 8));
}

/* Move the object by its velocity. Returns the Y velocity offset, which the
 * original leaves in r2. */
u32 object_move_by_velocity(u32 obj) {
    add_velocity_to_axis(obj, OBJ_POS_X, OBJ_VEL_X);
    add_velocity_to_axis(obj, OBJ_POS_Y, OBJ_VEL_Y);
    return OBJ_VEL_Y;
}

/* object_moveByVelocity: 0811D6CC-0811D6E8 THUMB
 * inputs: r5 (object), lr; outputs: r2 */
Next object_moveByVelocity(void) {
    R2 = object_move_by_velocity(R5);
    RETURN_TO_CALLER();
}

/* ── object_syncSpritePosition ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_sprite_setCoordinates_result_object_syncSpritePosition;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_object_syncSpritePosition call_sprite_setCoordinates_object_syncSpritePosition(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_object_syncSpritePosition){ R3 };
}

/* Copy an object's two 16-bit position fields (offsets 0x1A and 0x1E) into the sprite
 * coordinate setter, passing the object itself as the third argument. */
static void sync_sprite_position(u32 object) {
    u32 position_x = LD16(object + 0x1A);
    u32 position_y = LD16(object + 0x1E);
    call_sprite_setCoordinates_object_syncSpritePosition(position_x, position_y, object);
}

/* object_syncSpritePosition: r5 = object. Returns to the caller; r0, r1 and r3 are left as the callee leaves them. */
Next object_syncSpritePosition(void) {
    sync_sprite_position(R5);
    RETURN_TO_CALLER();
}

/* ── sub_811D6F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
/* generated wrapper: initGuiSprite_8002770 calls its typed function init_gui_sprite_initGuiSprite_8002770 directly (C values, no guest registers) */
static inline void call_initGuiSprite_8002770_sub_811D6F4(u32 spriteId, u32 fallbackSprite, u32 object) {
    init_gui_sprite_initGuiSprite_8002770(spriteId, fallbackSprite, object, 0x80);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sub_811D6F4(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sub_811D6F4;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_811D6F4 call_sprite_loadAnimationData_sub_811D6F4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_811D6F4){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_sub_811D6F4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_sub_811D6F4;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_sub_811D6F4 call_sprite_setSubEntryPaletteBank_800304A_sub_811D6F4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_sub_811D6F4){ R2 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_sub_811D6F4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

void slot_store_halfword_and_clear_field(u16 value, u32 slot);
/* generated wrapper: slotList_storeHalfwordAndClearField_800306C calls its typed function slot_store_halfword_and_clear_field directly (C values, no guest registers) */
static inline void call_slotList_storeHalfwordAndClearField_800306C_sub_811D6F4(u32 value, S2008450 *slot) {
    slot_store_halfword_and_clear_field((u16)value, (u32)(uintptr_t)slot);
}

typedef struct { u32 r2; } call_sprite_setPriority_8002E14_result_sub_811D6F4;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_sub_811D6F4 call_sprite_setPriority_8002E14_sub_811D6F4(u32 r0, S2008450 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_sub_811D6F4){ R2 };
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_sub_811D6F4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

/* register form: called through its entry so the guest registers end up as the original leaves them */
static inline u32 call_sub_811DC00_sub_811D6F4(u32 position) {
    R1 = position;
    GUEST_CALL(sub_811DC00);
    return R1;
}

/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline void call_sprite_setCoordinates_sub_811D6F4(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
}

typedef struct { u32 r3; bool z, n, c, v; } call_sprite_setColorShader_result_sub_811D6F4;
/* register form: generated wrapper: sprite_setColorShader has no typed C interface yet */
static inline call_sprite_setColorShader_result_sub_811D6F4 call_sprite_setColorShader_sub_811D6F4(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setColorShader);
    return (call_sprite_setColorShader_result_sub_811D6F4){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Field offsets of the GUI sprite object this routine initializes. */
#define oGuiSprite_Mode       0x00  /* set to 0x23 once the sprite is live */
#define oGuiSprite_Kind       0x05  /* index into the per-kind tables */
#define oGuiSprite_Disabled   0x07  /* set to 1 when the kind's enable entry is 0 */
#define oGuiSprite_Depth      0x0C  /* draw depth, set to 0x10 */

typedef struct {
    bool early_exit;  /* true: the kind is disabled, so nothing was set up */
    u32 nz_result;    /* value whose N and Z flags match the original's final flags */
} GuiSpriteSetup;

/* Encode a callee's N/Z flags as a value that SET_FLAGS_NZ reproduces. */
static u32 nz_from_flags(bool z, bool n) {
    if (z)
        return 0;
    if (n)
        return 0x80000000u;
    return 1;
}

static u8 kind_of(S2008450 *obj) {
    return (u8)obj->Param2;
}

/* Set up the GUI sprite for the object at obj. Returns whether it exited early,
 * and the flag source the adapter needs (see nz_from_flags). */
static GuiSpriteSetup init_gui_sprite(S2008450 *obj) {
    GuiSpriteSetup out = {false, 0};

    obj->Flags = 1;

    u32 enabled = byte_811D7B0[kind_of(obj)];
    if (enabled == 0) {
        obj->Param4 = 1;
        out.early_exit = true;
        out.nz_result = 1;  /* MOV r0,#1 leaves N=0, Z=0 */
        return out;
    }

    call_initGuiSprite_8002770_sub_811D6F4(enabled, 1, (u32)(uintptr_t)obj);
    obj->Flags = 0x23;

    call_sprite_setAnimation_sub_811D6F4(0, ((ObjectHeader *)obj));
    call_sprite_loadAnimationData_sub_811D6F4((u32)(uintptr_t)obj);
    call_sprite_noShadow_sub_811D6F4((u32)(uintptr_t)obj);
    call_sprite_setSubEntryPaletteBank_800304A_sub_811D6F4(4, (u32)(uintptr_t)obj);
    call_sprite_setPalette_sub_811D6F4(byte_811D7C4[kind_of(obj)], (u32)(uintptr_t)obj);
    call_slotList_storeHalfwordAndClearField_800306C_sub_811D6F4(0x1A0, obj);
    call_sprite_setPriority_8002E14_sub_811D6F4(2, obj);
    call_sprite_setSubRecordFieldA_8003060_sub_811D6F4(byte_811D7BA[kind_of(obj)], (u32)(uintptr_t)obj);

    /* Screen position for this kind, from a table of signed halfword pairs. */
    u32 offset = (u32)kind_of(obj) << 2;
    s32 x = (u32)byte_811D788[offset / sizeof(*byte_811D788)] + 0x78;
    s32 y = (u32)byte_811D788[offset / sizeof(*byte_811D788) + 1] + 0x80;
    u32 adjusted = call_sub_811DC00_sub_811D6F4((u32)y);
    call_sprite_setCoordinates_sub_811D6F4((u32)x, adjusted, (u32)(uintptr_t)obj);

    obj->Animation = 0x10;

    call_sprite_setColorShader_result_sub_811D6F4 shade = call_sprite_setColorShader_sub_811D6F4(0x7FFF, (u32)(uintptr_t)obj);
    out.nz_result = nz_from_flags(shade.z, shade.n);
    return out;
}

/* Adapter: on the early exit, the original leaves r0=1, r1=1, r2=&byte_811D7B0;
 * on the normal path those are left by the callees, so they are only written
 * when the early exit ran. */
Next sub_811D6F4(void) {
    GuiSpriteSetup setup = init_gui_sprite(G(S2008450, R5));
    u32 early = 0u - (u32)setup.early_exit;  /* all ones when the early exit ran */
    R0 = (R0 & ~early) | (1u & early);
    R1 = (R1 & ~early) | (1u & early);
    R2 = (R2 & ~early) | (A_byte_811D7B0 & early);
    SET_FLAGS_NZ(setup.nz_result);
    RETURN_TO_CALLER();
}

/* ── object_setupVariantSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6; } call_initGuiSprite_8002770_result_object_setupVariantSprite;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_object_setupVariantSprite call_initGuiSprite_8002770_object_setupVariantSprite(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_object_setupVariantSprite){ R4, R5, R6 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_object_setupVariantSprite(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_object_setupVariantSprite;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_setupVariantSprite call_sprite_loadAnimationData_object_setupVariantSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_setupVariantSprite){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_object_setupVariantSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_object_setupVariantSprite;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_object_setupVariantSprite call_sprite_setSubEntryPaletteBank_800304A_object_setupVariantSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_object_setupVariantSprite){ R2 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_object_setupVariantSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

void slot_store_halfword_and_clear_field(u16 value, u32 slot);
/* generated wrapper: slotList_storeHalfwordAndClearField_800306C calls its typed function slot_store_halfword_and_clear_field directly (C values, no guest registers) */
static inline void call_slotList_storeHalfwordAndClearField_800306C_object_setupVariantSprite(u32 value, u32 slot) {
    slot_store_halfword_and_clear_field((u16)value, slot);
}

typedef struct { u32 r2; } call_sprite_setPriority_8002E14_result_object_setupVariantSprite;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_object_setupVariantSprite call_sprite_setPriority_8002E14_object_setupVariantSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_object_setupVariantSprite){ R2 };
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_object_setupVariantSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 r1, r2, r4; } call_sub_811DC00_result_object_setupVariantSprite;
/* register form: generated wrapper: sub_811DC00 has no typed C interface yet */
static inline call_sub_811DC00_result_object_setupVariantSprite call_sub_811DC00_object_setupVariantSprite(u32 r1) {
    R1 = r1;
    GUEST_CALL(sub_811DC00);
    return (call_sub_811DC00_result_object_setupVariantSprite){ R1, R2, R4 };
}

/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline void call_sprite_setCoordinates_object_setupVariantSprite(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sprite_setFlip_result_object_setupVariantSprite;
/* register form: generated wrapper: sprite_setFlip has no typed C interface yet */
static inline call_sprite_setFlip_result_object_setupVariantSprite call_sprite_setFlip_object_setupVariantSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setFlip);
    return (call_sprite_setFlip_result_object_setupVariantSprite){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_setupVariantSprite: 0811D7D0-0811D894 (THUMB)
 * Builds a battle object's sprite for its variant. A variant with no sprite
 * (table entry 0) only marks the object as disabled.
 * Returns R0..R2 as the original leaves them, and a value whose N and Z flags
 * match the original's. C and V come from the last callee, as in the original. */

/* Object fields, as offsets from the object pointer. */
#define OBJ_STATE         0x00  /* u8: 1 on entry, 0x23 once the sprite is built */
#define OBJ_VARIANT       0x05  /* u8: variant index into the lookup tables */
#define OBJ_POS_INDEX     0x06  /* u8: 0 or 1, picks the position and flip entry */
#define OBJ_DISABLED      0x07  /* u8: set to 1 when the variant has no sprite */
#define OBJ_TABLE_OFFSET  0x14  /* u16: low half of the offset-table word */
#define OBJ_RESET_FIELD   0x16  /* u16: cleared */
#define OBJ_COORD_X       0x1A  /* u16 */
#define OBJ_COORD_Y       0x1E  /* u16 */

#define STATE_BUILT       0x23  /* OBJ_STATE once the sprite exists */

typedef struct {
    u32 r0, r1, r2;     /* R0..R2 as the original leaves them */
    u32 flag_source;    /* value for SET_FLAGS_NZ that gives the same N and Z */
} VariantSpriteResult;

/* A value that SET_FLAGS_NZ turns into the given Z and N flags. */
static u32 flag_source_value(bool z, bool n) {
    if (z)
        return 0;            /* Z set, N clear */
    if (n)
        return 0x80000000u;  /* N set, Z clear */
    return 1;                /* both clear */
}

static VariantSpriteResult setup_variant_sprite(S2008450 *obj) {
    u32 variant;
    u32 table_value;
    u32 pos;
    u32 x;
    u32 y;
    u32 flip_request;
    call_initGuiSprite_8002770_result_object_setupVariantSprite init;
    call_sprite_loadAnimationData_result_object_setupVariantSprite load;
    call_sub_811DC00_result_object_setupVariantSprite coord;
    call_sprite_setFlip_result_object_setupVariantSprite flip;

    obj->Flags = 1;
    variant = obj->Param2;
    table_value = byte_811D884[variant];

    /* No sprite for this variant: mark disabled. The original's MOV r0,#1 leaves
     * N and Z clear. R1 is 1 and R2 is the table address from the start. */
    if (table_value == 0) {
        obj->Param4 = 1;
        return (VariantSpriteResult){1, 1, A_byte_811D884, 1};
    }

    /* Create the sprite. The callees' results give the object pointer and the
     * flip request as the original sees them after the call. */
    init = call_initGuiSprite_8002770_object_setupVariantSprite(table_value, 1, (u32)(uintptr_t)obj);
    obj = G(S2008450, init.r5);
    flip_request = init.r6;
    obj->Flags = STATE_BUILT;

    call_sprite_setAnimation_object_setupVariantSprite(0, ((ObjectHeader *)obj));
    load = call_sprite_loadAnimationData_object_setupVariantSprite((u32)(uintptr_t)obj);
    obj = G(S2008450, load.r5);
    call_sprite_noShadow_object_setupVariantSprite((u32)(uintptr_t)obj);
    call_sprite_setSubEntryPaletteBank_800304A_object_setupVariantSprite(5, (u32)(uintptr_t)obj);
    call_sprite_setPalette_object_setupVariantSprite(byte_811D88E[(u32)obj->Param2], (u32)(uintptr_t)obj);
    call_slotList_storeHalfwordAndClearField_800306C_object_setupVariantSprite(0x1E0, (u32)(uintptr_t)obj);
    call_sprite_setPriority_8002E14_object_setupVariantSprite(2, (u32)(uintptr_t)obj);
    call_sprite_setSubRecordFieldA_8003060_object_setupVariantSprite(
        byte_811D889[(u32)obj->Param2], (u32)(uintptr_t)obj);

    /* Screen position: x from the table, y goes through sub_811DC00. */
    pos = (u32)obj->Param3 << 2;
    x = byte_811D87C[pos / sizeof(*byte_811D87C)];
    y = byte_811D87C[pos / sizeof(*byte_811D87C) + 1];
    coord = call_sub_811DC00_object_setupVariantSprite(y);
    obj->Radius = x;
    obj->RadiusStepAccel = coord.r1;
    call_sprite_setCoordinates_object_setupVariantSprite(x, coord.r1, (u32)(uintptr_t)obj);

    /* Offset word from the table, then clear the reset field. */
    pos = (u32)obj->Param3 << 2;
    obj->PosY = off_811D874[pos / sizeof(*off_811D874)];
    obj->TargetPos = 0;

    /* Flip when the caller's flip request was nonzero. */
    flip = call_sprite_setFlip_object_setupVariantSprite(flip_request != 0 ? 1 : 0, (u32)(uintptr_t)obj);
    return (VariantSpriteResult){
        flip.r0, flip.r1, flip.r2,
        flag_source_value(flip.z, flip.n)
    };
}

/* Thin adapter: R5 = object. */
Next object_setupVariantSprite(void) {
    VariantSpriteResult res = setup_variant_sprite(G(S2008450, R5));
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    SET_FLAGS_NZ(res.flag_source);
    RETURN_TO_CALLER();
}

/* ── gui_initIndexedSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
/* generated wrapper: initGuiSprite_8002770 calls its typed function init_gui_sprite_initGuiSprite_8002770 directly (C values, no guest registers) */
static inline void call_initGuiSprite_8002770_gui_initIndexedSprite(u32 spriteId, u32 fallbackSprite, u32 object) {
    init_gui_sprite_initGuiSprite_8002770(spriteId, fallbackSprite, object, 0x80);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_gui_initIndexedSprite(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_gui_initIndexedSprite;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_gui_initIndexedSprite call_sprite_loadAnimationData_gui_initIndexedSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_gui_initIndexedSprite){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_gui_initIndexedSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_gui_initIndexedSprite;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_gui_initIndexedSprite call_sprite_setSubEntryPaletteBank_800304A_gui_initIndexedSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_gui_initIndexedSprite){ R2 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_gui_initIndexedSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

void slot_store_halfword_and_clear_field(u16 value, u32 slot);
/* generated wrapper: slotList_storeHalfwordAndClearField_800306C calls its typed function slot_store_halfword_and_clear_field directly (C values, no guest registers) */
static inline void call_slotList_storeHalfwordAndClearField_800306C_gui_initIndexedSprite(u32 value, ObjectHeader *slot) {
    slot_store_halfword_and_clear_field((u16)value, (u32)(uintptr_t)slot);
}

typedef struct { u32 r2; } call_sprite_setPriority_8002E14_result_gui_initIndexedSprite;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_gui_initIndexedSprite call_sprite_setPriority_8002E14_gui_initIndexedSprite(u32 r0, ObjectHeader *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_gui_initIndexedSprite){ R2 };
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_gui_initIndexedSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 r3; bool z, n, c, v; } call_sprite_setCoordinates_result_gui_initIndexedSprite;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_gui_initIndexedSprite call_sprite_setCoordinates_gui_initIndexedSprite(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_gui_initIndexedSprite){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fields of the GUI object in r5 that this function touches. */
enum {
    GUI_SPRITE_ACTIVE = 0,  /* set to 1 on entry */
    GUI_SPRITE_INDEX  = 5,  /* which of the five sprites this is */
    GUI_SPRITE_NONE   = 7,  /* set to 1 if the index has no sprite */
};

/* Values the original leaves in r0-r2, plus a value that gives its final N/Z flags. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r2;
    u32 nzValue;
} IndexedSpriteResult;

/* Load and configure the GUI sprite selected by the object's index:
 * graphics, palette, priority and screen position, all from per-index tables. */
static IndexedSpriteResult init_indexed_sprite(ObjectHeader *sprite) {
    IndexedSpriteResult result;
    u32 spriteId, paletteBank, palette, slotValue, fieldA;
    u32 positionOffset, x, y;

    sprite->Flags = 1;

    spriteId = byte_811D940[LD8((u32)(uintptr_t)sprite + GUI_SPRITE_INDEX)];
    if (spriteId == 0) {
        ST8((u32)(uintptr_t)sprite + GUI_SPRITE_NONE, 1);
        result.r0 = 1;
        result.r1 = 1;
        result.r2 = A_byte_811D940;
        result.nzValue = 1;
        return result;
    }

    call_initGuiSprite_8002770_gui_initIndexedSprite(spriteId, 1, (u32)(uintptr_t)sprite);
    call_sprite_setAnimation_gui_initIndexedSprite(0, sprite);
    call_sprite_loadAnimationData_gui_initIndexedSprite((u32)(uintptr_t)sprite);
    call_sprite_noShadow_gui_initIndexedSprite((u32)(uintptr_t)sprite);

    paletteBank = byte_811D945[LD8((u32)(uintptr_t)sprite + GUI_SPRITE_INDEX)];
    call_sprite_setSubEntryPaletteBank_800304A_gui_initIndexedSprite(paletteBank, (u32)(uintptr_t)sprite);

    palette = byte_811D94F[LD8((u32)(uintptr_t)sprite + GUI_SPRITE_INDEX)];
    call_sprite_setPalette_gui_initIndexedSprite(palette, (u32)(uintptr_t)sprite);

    slotValue = off_811D904[LD8((u32)(uintptr_t)sprite + GUI_SPRITE_INDEX)];
    call_slotList_storeHalfwordAndClearField_800306C_gui_initIndexedSprite(slotValue, sprite);

    call_sprite_setPriority_8002E14_gui_initIndexedSprite(3, sprite);

    fieldA = byte_811D94A[LD8((u32)(uintptr_t)sprite + GUI_SPRITE_INDEX)];
    call_sprite_setSubRecordFieldA_8003060_gui_initIndexedSprite(fieldA, (u32)(uintptr_t)sprite);

    /* byte_811D92C holds one (x, y) halfword pair per index */
    positionOffset = LD8((u32)(uintptr_t)sprite + GUI_SPRITE_INDEX) * 4;
    x = byte_811D92C[positionOffset / sizeof(*byte_811D92C)];
    y = byte_811D92C[positionOffset / sizeof(*byte_811D92C) + 1];
    call_sprite_setCoordinates_result_gui_initIndexedSprite placed = call_sprite_setCoordinates_gui_initIndexedSprite(x, y, (u32)(uintptr_t)sprite);

    result.r0 = x;
    result.r1 = y;
    result.r2 = positionOffset;
    /* keep the N/Z flags left by sprite_setCoordinates */
    result.nzValue = placed.z ? 0u : (placed.n ? 0x80000000u : 1u);
    return result;
}

/* gui_initIndexedSprite(r5 = GUI object) */
Next gui_initIndexedSprite(void) {
    IndexedSpriteResult result = init_indexed_sprite(G(ObjectHeader, R5));
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.r2;
    SET_FLAGS_NZ(result.nzValue);  /* C and V are already as the original leaves them */
    RETURN_TO_CALLER();
}

/* ── initObjectGuiSpriteVariant ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
/* generated wrapper: initGuiSprite_8002770 calls its typed function init_gui_sprite_initGuiSprite_8002770 directly (C values, no guest registers) */
static inline void call_initGuiSprite_8002770_initObjectGuiSpriteVariant(u32 spriteId, u32 fallbackSprite, u32 object) {
    init_gui_sprite_initGuiSprite_8002770(spriteId, fallbackSprite, object, 0x80);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_initObjectGuiSpriteVariant(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_initObjectGuiSpriteVariant;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_initObjectGuiSpriteVariant call_sprite_loadAnimationData_initObjectGuiSpriteVariant(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_initObjectGuiSpriteVariant){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_initObjectGuiSpriteVariant(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_initObjectGuiSpriteVariant;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_initObjectGuiSpriteVariant call_sprite_setSubEntryPaletteBank_800304A_initObjectGuiSpriteVariant(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_initObjectGuiSpriteVariant){ R2 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_initObjectGuiSpriteVariant(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

void slot_store_halfword_and_clear_field(u16 value, u32 slot);
/* generated wrapper: slotList_storeHalfwordAndClearField_800306C calls its typed function slot_store_halfword_and_clear_field directly (C values, no guest registers) */
static inline void call_slotList_storeHalfwordAndClearField_800306C_initObjectGuiSpriteVariant(u32 value, ObjectHeader *slot) {
    slot_store_halfword_and_clear_field((u16)value, (u32)(uintptr_t)slot);
}

typedef struct { u32 r2; } call_sprite_setPriority_8002E14_result_initObjectGuiSpriteVariant;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_initObjectGuiSpriteVariant call_sprite_setPriority_8002E14_initObjectGuiSpriteVariant(u32 r0, ObjectHeader *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_initObjectGuiSpriteVariant){ R2 };
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_initObjectGuiSpriteVariant(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 r3; bool c, v; } call_sprite_setCoordinates_result_initObjectGuiSpriteVariant;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_initObjectGuiSpriteVariant call_sprite_setCoordinates_initObjectGuiSpriteVariant(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_initObjectGuiSpriteVariant){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* initObjectGuiSpriteVariant: 0811D954-0811DA00 THUMB, bn6f asm32.s:33991
 * Sets up a battle object's GUI sprite from its variant index (object+5). The
 * variant selects the animation, palette bank, slot list entry, sub-record
 * field and coordinates from small tables. Returns 0x10, the value stored to
 * object+0xC. */
static u32 init_object_gui_sprite_variant(ObjectHeader *object) {
    u32 animation, palette_bank, slot_list, x, y;

    object->Flags = 1;
    call_initGuiSprite_8002770_initObjectGuiSpriteVariant(0x93, A_unk_201AA00 + 4, (u32)(uintptr_t)object);

    /* Animation id for this variant, kept in the object for later use. */
    animation = dword_811D9F4[LD8((u32)(uintptr_t)object + 5)];
    ST8((u32)(uintptr_t)object + 0x10, animation);
    call_sprite_setAnimation_initObjectGuiSpriteVariant(animation, object);
    call_sprite_loadAnimationData_initObjectGuiSpriteVariant((u32)(uintptr_t)object);
    call_sprite_noShadow_initObjectGuiSpriteVariant((u32)(uintptr_t)object);

    /* Palette bank for this variant; palette 0 is loaded. */
    palette_bank = byte_811D9F8[LD8((u32)(uintptr_t)object + 5)];
    call_sprite_setSubEntryPaletteBank_800304A_initObjectGuiSpriteVariant(palette_bank, (u32)(uintptr_t)object);
    call_sprite_setPalette_initObjectGuiSpriteVariant(0, (u32)(uintptr_t)object);

    /* Slot list entry for this variant (table of 32-bit pointers). */
    slot_list = off_811D9BC[LD8((u32)(uintptr_t)object + 5)];
    call_slotList_storeHalfwordAndClearField_800306C_initObjectGuiSpriteVariant(slot_list, object);
    call_sprite_setPriority_8002E14_initObjectGuiSpriteVariant(2, object);

    call_sprite_setSubRecordFieldA_8003060_initObjectGuiSpriteVariant(dword_811D9F0[LD8((u32)(uintptr_t)object + 5)], (u32)(uintptr_t)object);

    /* Fixed start coordinates: x at +0x1A, y at +0x1E. */
    x = word_811D9EC.unk_00;
    y = word_811D9EC.unk_02;
    ST16((u32)(uintptr_t)object + 0x1A, x);
    ST16((u32)(uintptr_t)object + 0x1E, y);
    call_sprite_setCoordinates_initObjectGuiSpriteVariant(x, y, (u32)(uintptr_t)object);

    ST8((u32)(uintptr_t)object + 0xC, 0x10);
    return 0x10;
}

/* Thin adapter: the original leaves r0 = 0x10 and sets N/Z from it. */
Next initObjectGuiSpriteVariant(void) {
    R0 = init_object_gui_sprite_variant(G(ObjectHeader, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_fixedPosGuiSpriteInit_811DA00 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6; } call_initGuiSprite_8002770_result_battle_fixedPosGuiSpriteInit_811DA00;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_battle_fixedPosGuiSpriteInit_811DA00 call_initGuiSprite_8002770_battle_fixedPosGuiSpriteInit_811DA00(u32 r0, u32 r1, S2008450 *r5) {
    R0 = r0;
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_battle_fixedPosGuiSpriteInit_811DA00){ R4, R5, R6 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battle_fixedPosGuiSpriteInit_811DA00(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battle_fixedPosGuiSpriteInit_811DA00;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battle_fixedPosGuiSpriteInit_811DA00 call_sprite_loadAnimationData_battle_fixedPosGuiSpriteInit_811DA00(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battle_fixedPosGuiSpriteInit_811DA00){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_battle_fixedPosGuiSpriteInit_811DA00(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_battle_fixedPosGuiSpriteInit_811DA00;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_battle_fixedPosGuiSpriteInit_811DA00 call_sprite_setSubEntryPaletteBank_800304A_battle_fixedPosGuiSpriteInit_811DA00(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_battle_fixedPosGuiSpriteInit_811DA00){ R2 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_battle_fixedPosGuiSpriteInit_811DA00(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_battle_fixedPosGuiSpriteInit_811DA00(u32 r0, S2008450 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

typedef struct { u32 r2; } call_sprite_setPriority_8002E14_result_battle_fixedPosGuiSpriteInit_811DA00;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_battle_fixedPosGuiSpriteInit_811DA00 call_sprite_setPriority_8002E14_battle_fixedPosGuiSpriteInit_811DA00(u32 r0, S2008450 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_battle_fixedPosGuiSpriteInit_811DA00){ R2 };
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_battle_fixedPosGuiSpriteInit_811DA00(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 r3; bool z, n, c, v; } call_sprite_setCoordinates_result;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result call_sprite_setCoordinates_battle_fixedPosGuiSpriteInit_811DA00(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Object fields used here (offsets from the object in r5). */
#define GUI_OBJ_FLAGS        0x00
#define GUI_OBJ_VARIANT      0x05   /* selects the row in the per-variant tables */

#define GUI_OBJ_ACTIVE       0x01
#define GUI_OBJ_SPRITE_FLAGS 0x23   /* flags once the GUI sprite has been set up */

/* Fixed screen position of the sprite. */
#define GUI_SPRITE_X         0x80
#define GUI_SPRITE_Y         0x90

typedef struct {
    u32 r0;
    u32 r1;
} GuiSpriteInitResult;

/* Activate the object and, if its variant has a sprite, set that sprite up at a
 * fixed screen position. Returns what the original leaves in r0 and r1. */
static GuiSpriteInitResult init_fixed_pos_gui_sprite(S2008450 *obj) {
    GuiSpriteInitResult result;
    u32 variant_offset;
    u32 sprite_id;

    obj->Flags = GUI_OBJ_ACTIVE;

    variant_offset = (u32)obj->Param2 << 2;
    sprite_id = byte_811DA74[variant_offset / sizeof(*byte_811DA74)];
    if (sprite_id == 0) {
        /* no sprite for this variant */
        result.r0 = sprite_id;
        result.r1 = variant_offset;
        return result;
    }

    call_initGuiSprite_8002770_battle_fixedPosGuiSpriteInit_811DA00(sprite_id, variant_offset, obj);
    obj->Flags = GUI_OBJ_SPRITE_FLAGS;

    call_sprite_setAnimation_battle_fixedPosGuiSpriteInit_811DA00(dword_811DA90[obj->Param2], (u32)(uintptr_t)obj);
    call_sprite_loadAnimationData_battle_fixedPosGuiSpriteInit_811DA00((u32)(uintptr_t)obj);
    call_sprite_noShadow_battle_fixedPosGuiSpriteInit_811DA00((u32)(uintptr_t)obj);

    call_sprite_setSubEntryPaletteBank_800304A_battle_fixedPosGuiSpriteInit_811DA00(
        LD8(A_byte_811DA68 + (u32)obj->Param2), (u32)(uintptr_t)obj);
    call_sprite_setPalette_battle_fixedPosGuiSpriteInit_811DA00(0, (u32)(uintptr_t)obj);
    call_slotList_storeHalfwordAndClearField_800306C_battle_fixedPosGuiSpriteInit_811DA00(
        LD32(A_byte_811DA68 + ((u32)obj->Param2 << 2)), obj);
    call_sprite_setPriority_8002E14_battle_fixedPosGuiSpriteInit_811DA00(3, obj);
    call_sprite_setSubRecordFieldA_8003060_battle_fixedPosGuiSpriteInit_811DA00(
        byte_811DA8E[obj->Param2], (u32)(uintptr_t)obj);
    call_sprite_setCoordinates_battle_fixedPosGuiSpriteInit_811DA00(GUI_SPRITE_X, GUI_SPRITE_Y, (u32)(uintptr_t)obj);

    result.r0 = GUI_SPRITE_X;
    result.r1 = GUI_SPRITE_Y;
    return result;
}

/* battle_fixedPosGuiSpriteInit_811DA00(r5 = object) -> r0, r1, flags */
Next battle_fixedPosGuiSpriteInit_811DA00(void) {
    /* Preset the early-exit flags: Z set, N and C clear, V as it was on entry
     * (0x7FFFFFFF + 1 sets V without carry; 0 + 0 clears it). When a sprite is
     * set up, sprite_setCoordinates leaves its own flags instead. */
    u32 overflow = OVERFLOW_FLAG() != 0;
    SET_FLAGS_ADD(overflow * 0x7FFFFFFFu, overflow);
    SET_FLAGS_NZ(0);
    GuiSpriteInitResult result = init_fixed_pos_gui_sprite(G(S2008450, R5));
    R0 = result.r0;
    R1 = result.r1;
    RETURN_TO_CALLER();
}

/* ── sprite_spawnEffect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
/* generated wrapper: initGuiSprite_8002770 calls its typed function init_gui_sprite_initGuiSprite_8002770 directly (C values, no guest registers) */
static inline S2008450 *call_initGuiSprite_8002770_sprite_spawnEffect(u32 spriteId, u32 fallbackSprite, S2008450 *object) {
    init_gui_sprite_initGuiSprite_8002770(spriteId, fallbackSprite, (u32)(uintptr_t)object, 0x80);
    return object;
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sprite_spawnEffect(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sprite_spawnEffect;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sprite_spawnEffect call_sprite_loadAnimationData_sprite_spawnEffect(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sprite_spawnEffect){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sprite_spawnEffect(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_sprite_spawnEffect;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_sprite_spawnEffect call_sprite_setSubEntryPaletteBank_800304A_sprite_spawnEffect(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_sprite_spawnEffect){ R2 };
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_sprite_spawnEffect(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

void slot_store_halfword_and_clear_field(u16 value, u32 slot);
/* generated wrapper: slotList_storeHalfwordAndClearField_800306C calls its typed function slot_store_halfword_and_clear_field directly (C values, no guest registers) */
static inline void call_slotList_storeHalfwordAndClearField_800306C_sprite_spawnEffect(u32 value, S2008450 *slot) {
    slot_store_halfword_and_clear_field((u16)value, (u32)(uintptr_t)slot);
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_sprite_spawnEffect;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_sprite_spawnEffect call_sprite_setPriority_8002E14_sprite_spawnEffect(u32 r0, S2008450 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_sprite_spawnEffect){ R1, R2 };
}

u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
/* generated wrapper: sprite_setSubRecordFieldA_8003060 calls its typed function set_sub_record_field_a_sprite_setSubRecordFieldA_8003060 directly (C values, no guest registers) */
static inline void call_sprite_setSubRecordFieldA_8003060_sprite_spawnEffect(u32 value, ObjectHeader *obj) {
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(obj, (u8)value);
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_sprite_spawnEffect;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sprite_spawnEffect call_PlaySoundEffect_sprite_spawnEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sprite_spawnEffect){ R1, R2, R3, R4, R5, R6, R7, R10 };
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
typedef struct { u32 block; bool z; bool n; bool c; bool v; } call_sprite_setCoordinates_result_sprite_spawnEffect;
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline call_sprite_setCoordinates_result_sprite_spawnEffect call_sprite_setCoordinates_sprite_spawnEffect(u32 x, u32 y, BattleObject *sprite) {
    SpriteBlock result = set_sprite_coordinates(x, y, sprite);
    return (call_sprite_setCoordinates_result_sprite_spawnEffect){ result.block, (u32)result.offset + (u32)(u32)(uintptr_t)sprite == 0, (s32)((u32)result.offset + (u32)(u32)(uintptr_t)sprite) < 0, (u32)result.offset + (u32)(u32)(uintptr_t)sprite < (u32)result.offset, ((~((u32)result.offset ^ (u32)(u32)(uintptr_t)sprite) & ((u32)result.offset ^ ((u32)result.offset + (u32)(u32)(uintptr_t)sprite))) >> 31) != 0 };
}

/* Animation id, sound ids, and sprite placement used by the effect spawner. */
#define EFFECT_SPRITE_ARG   0x96   /* first argument to initGuiSprite */
#define EFFECT_ANIM_ID      0x23   /* byte written to the sprite record at r5 */
#define EFFECT_PALETTE_BANK 6
#define EFFECT_SLOT_ARG     0x320  /* argument to slotList_storeHalfwordAndClearField */
#define EFFECT_PRIORITY     2
#define EFFECT_SOUND_A      0x193  /* played first */
#define EFFECT_SOUND_B      0xF3   /* played second */
#define EFFECT_X            0xC0
#define EFFECT_Y            0x64

/* Final sprite-record pointer, the coordinates left in r0/r1, r3 of the last call
 * (sprite_setCoordinates), and two addends that reproduce that call's flags. */
typedef struct {
    u32 r0, r1;
    u32 r3;
    u32 r5;
    u32 flag_a, flag_b;
} spawn_effect_result;

/* Picks addends a, b so that ADDS a, b yields the given N, Z, C and V. */
static void flag_addends(bool z, bool n, bool c, bool v, u32 *a, u32 *b) {
    if (c && v) {
        *a = 0x80000000u;
        *b = z ? 0x80000000u : 0x80000001u;
    } else if (c) {
        *a = 0xFFFFFFFFu;
        *b = z ? 1u : (n ? 0xFFFFFFFFu : 2u);
    } else if (v) {
        *a = 0x7FFFFFFFu;
        *b = 1u;
    } else {
        *a = z ? 0u : (n ? 0x80000000u : 1u);
        *b = 0u;
    }
}

/* Sets up a new effect sprite in the record at r5 and plays its two sounds.
 * r1_in is passed through to initGuiSprite as the original leaves it. */
static spawn_effect_result spawn_effect(u32 r1_in, S2008450 *r5) {
    spawn_effect_result res;

    /* Initialise the GUI sprite; the sprite record pointer may come back changed. */
    S2008450 *gui =
        call_initGuiSprite_8002770_sprite_spawnEffect(EFFECT_SPRITE_ARG, r1_in, r5);
    r5 = gui;
    r5->Flags = EFFECT_ANIM_ID;

    /* Animation, shadow, palette and slot setup. */
    call_sprite_setAnimation_sprite_spawnEffect(0, ((ObjectHeader *)r5));
    call_sprite_loadAnimationData_result_sprite_spawnEffect anim = call_sprite_loadAnimationData_sprite_spawnEffect((u32)(uintptr_t)r5);
    r5 = G(S2008450, anim.r5);
    call_sprite_noShadow_sprite_spawnEffect(((ObjectHeader *)r5));
    call_sprite_setSubEntryPaletteBank_800304A_sprite_spawnEffect(EFFECT_PALETTE_BANK, (u32)(uintptr_t)r5);
    call_sprite_setPalette_sprite_spawnEffect(0, ((ObjectHeader *)r5));
    call_slotList_storeHalfwordAndClearField_800306C_sprite_spawnEffect(EFFECT_SLOT_ARG, r5);
    call_sprite_setPriority_8002E14_result_sprite_spawnEffect pri =
        call_sprite_setPriority_8002E14_sprite_spawnEffect(EFFECT_PRIORITY, r5);
    call_sprite_setSubRecordFieldA_8003060_sprite_spawnEffect(1, ((ObjectHeader *)r5));

    /* r2 carries the priority call's result into the first sound call. */
    u32 r2 = pri.r2;

    /* Play both sound effects, threading r2 and r5 through each call. */
    call_PlaySoundEffect_result_sprite_spawnEffect snd = call_PlaySoundEffect_sprite_spawnEffect(EFFECT_SOUND_A, r2);
    r5 = G(S2008450, snd.r5);
    r2 = snd.r2;
    snd = call_PlaySoundEffect_sprite_spawnEffect(EFFECT_SOUND_B, r2);
    r5 = G(S2008450, snd.r5);

    /* Place the sprite on screen; its flags are the final flags of the function. */
    call_sprite_setCoordinates_result_sprite_spawnEffect pos =
        call_sprite_setCoordinates_sprite_spawnEffect(EFFECT_X, EFFECT_Y, G(BattleObject, r5));

    res.r0 = EFFECT_X;
    res.r1 = EFFECT_Y;
    res.r3 = pos.block;
    res.r5 = (u32)(uintptr_t)r5;
    flag_addends(pos.z, pos.n, pos.c, pos.v, &res.flag_a, &res.flag_b);
    return res;
}

/* sprite_spawnEffect(r1 = input, r5 = sprite record) -> r0, r1, r3, r5, flags */
Next sprite_spawnEffect(void) {
    spawn_effect_result res = spawn_effect(R1, G(S2008450, R5));
    R0 = res.r0;
    R1 = res.r1;
    R3 = res.r3;
    R5 = res.r5;
    SET_FLAGS_ADD(res.flag_a, res.flag_b);
    RETURN_TO_CALLER();
}

/* ── sub_811DB7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6; } call_initGuiSprite_8002770_result_sub_811DB7C;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_sub_811DB7C call_initGuiSprite_8002770_sub_811DB7C(u32 r0, u32 r1, S2008450 *r5) {
    R0 = r0;
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_sub_811DB7C){ R4, R5, R6 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_sub_811DB7C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_sub_811DB7C;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sub_811DB7C call_sprite_loadAnimationData_sub_811DB7C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sub_811DB7C){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_sub_811DB7C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_sub_811DB7C;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_sub_811DB7C call_sprite_setSubEntryPaletteBank_800304A_sub_811DB7C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_sub_811DB7C){ R2 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_sub_811DB7C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_sub_811DB7C(u32 r0, S2008450 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_sub_811DB7C;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_sub_811DB7C call_sprite_setPriority_8002E14_sub_811DB7C(u32 r0, S2008450 *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_sub_811DB7C){ R1, R2 };
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_sub_811DB7C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 r3; bool z, n, c, v; } call_sprite_setCoordinates_result_sub_811DB7C;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_sub_811DB7C call_sprite_setCoordinates_sub_811DB7C(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_sub_811DB7C){ R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* sub_811DB7C: 0811DB7C-0811DBD0 THUMB, bn6f asm32.s:34233.
 * Sets up a GUI sprite at the given sprite record: stores the active flag byte,
 * then applies animation, palette, priority, and screen-position settings.
 * initArg is the caller's r1, passed through to initGuiSprite. */
enum {
    GUI_SPRITE_INIT_TYPE   = 0x1E,
    GUI_SPRITE_PALETTE_BANK = 0x0C,
    GUI_SPRITE_SLOT_LIST   = 0x3A0,
    GUI_SPRITE_X_sub_811DB7C           = 0x38,
    GUI_SPRITE_Y_sub_811DB7C           = 0x8C,
};

static void setup_gui_sprite(u32 initArg, S2008450 *sprite) {
    call_initGuiSprite_8002770_sub_811DB7C(GUI_SPRITE_INIT_TYPE, initArg, sprite);

    /* Mark the sprite record as active (strb r1, [r5] with r1 = 1). */
    sprite->Flags = 1;

    call_sprite_setAnimation_sub_811DB7C(0, (u32)(uintptr_t)sprite);
    call_sprite_loadAnimationData_sub_811DB7C((u32)(uintptr_t)sprite);
    call_sprite_noShadow_sub_811DB7C((u32)(uintptr_t)sprite);
    call_sprite_setSubEntryPaletteBank_800304A_sub_811DB7C(GUI_SPRITE_PALETTE_BANK, (u32)(uintptr_t)sprite);
    call_sprite_setPalette_sub_811DB7C(0, (u32)(uintptr_t)sprite);
    call_slotList_storeHalfwordAndClearField_800306C_sub_811DB7C(GUI_SPRITE_SLOT_LIST, sprite);
    call_sprite_setPriority_8002E14_sub_811DB7C(2, sprite);
    call_sprite_setSubRecordFieldA_8003060_sub_811DB7C(1, (u32)(uintptr_t)sprite);

    /* sprite_setCoordinates is the last flag-setting call, so the condition
     * flags it leaves are the ones the original returns with. */
    call_sprite_setCoordinates_sub_811DB7C(GUI_SPRITE_X_sub_811DB7C, GUI_SPRITE_Y_sub_811DB7C, (u32)(uintptr_t)sprite);
}

/* sub_811DB7C(r1 = init argument, r5 = sprite record) -> flags and r0..r6 as left by the callees */
Next sub_811DB7C(void) {
    setup_gui_sprite(R1, G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── battle_recordEmotionChange ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7; bool c, v; } call_battle_initEmotionTableEntry_8046670_result_battle_recordEmotionChange;
/* register form: generated wrapper: battle_initEmotionTableEntry_8046670 has no typed C interface yet */
static inline call_battle_initEmotionTableEntry_8046670_result_battle_recordEmotionChange call_battle_initEmotionTableEntry_8046670_battle_recordEmotionChange(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(battle_initEmotionTableEntry_8046670);
    return (call_battle_initEmotionTableEntry_8046670_result_battle_recordEmotionChange){ R0, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_recordEmotionChange: bump the emotion counter at block+5 by 5, replace the
 * low byte of the word at block+4 with 5, and pass both to
 * battle_initEmotionTableEntry (table 0x3A, slot 6). Byte +9 of the entry it
 * returns is set to 0xC. Returns 0xC, which the original leaves in r1. */
static u32 record_emotion_change(S2008450 *block) {
    u8 emotion_count = block->Param2;
    block->Param2 = emotion_count + 5;

    u32 emotion_word = (block->Params & 0xFFFFFF00u) | 5u;
    u32 entry = call_battle_initEmotionTableEntry_8046670_battle_recordEmotionChange(0x3A, 6, emotion_word).r0;
    ST8(entry + 9, 0xC);
    return 0xC;
}

/* battle_recordEmotionChange(r5 = block) -> r1 */
Next battle_recordEmotionChange(void) {
    R1 = record_emotion_change(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── sub_811DBF0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct { Rec_getStructFrom2008450_result_sub_811DBF0_address *address; bool z; } call_getStructFrom2008450_result_sub_811DBF0;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_sub_811DBF0 call_getStructFrom2008450_sub_811DBF0(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_sub_811DBF0){ G(Rec_getStructFrom2008450_result_sub_811DBF0_address, result.address), result.flagByte == 0 };
}

/* Looks up a struct by key. If the lookup finds nothing (Z set), does nothing.
 * Otherwise writes 0x0C to the byte at offset 0x0C of the found struct. */
static void set_struct_state_if_found(u32 key) {
    call_getStructFrom2008450_result_sub_811DBF0 found = call_getStructFrom2008450_sub_811DBF0(key);
    if (found.z)
        return;
    found.address->unk_0C = 0xC;
}

/* sub_811DBF0(r0 = key) -> no results */
Next sub_811DBF0(void) {
    set_struct_state_if_found(R0);
    RETURN_TO_CALLER();
}

/* ── sub_811DC00 ── */
/* sub_811DC00: nudge a position by a table offset while the state code is 4, 8 or 0xC.
 * Returns the (possibly adjusted) position in r1 and the table address, or the
 * loaded table entry when the nudge applies, in r2. r4 is restored by the original's pop. */

NudgeResult nudge_position_for_state(u32 position) {
    NudgeResult out;
    s16 *table = byte_811DC28;
    u8 stateCode = byte_2011E42;

    out.position = position;
    out.scratch = (u32)(uintptr_t)table;

    if (stateCode == 4 || stateCode == 8 || stateCode == 0xC) {
        /* Table is indexed by halfword: byte index * 2. */
        u32 index = byte_2011E46;
        s32 delta = table[index];
        out.scratch = (u32)delta;
        out.position = position + (u32)delta;
    }
    return out;
}

Next sub_811DC00(void) {
    NudgeResult result = nudge_position_for_state(R1);
    R1 = result.position;
    R2 = result.scratch;
    RETURN_TO_CALLER();
}

/* ── sub_811DC34 ── */
/* Byte offset of the object's state. It is already scaled by 4 (0, 4 or 8),
 * so it indexes the handler table directly. */
#define OBJECT_STATE_OFFSET 8

/* Call a state handler through its code address. As in the original, the
 * handler also sees its own address in r0 and the state value in r1. */
static void call_state_handler_sub_811DC34(u32 handler, u32 state) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = state;
    GUEST_CALL_ADDR(handler);
}

/* Run the handler for the object's current state:
 *   0: sub_811DC54
 *   4: sprite_updateIfFlagSet
 *   8: sub_811DC80
 * Whatever the handler leaves in the registers and flags is the result. */
static void run_object_state(Rec_run_object_state_object_4 *object) {
    u32 state = object->unk_08;
    u32 handler = off_811DC48[state / sizeof(*off_811DC48)];

    call_state_handler_sub_811DC34(handler, state);
}

/* sub_811DC34(r5 = object) */
Next sub_811DC34(void) {
    run_object_state(G(Rec_run_object_state_object_4, R5));
    RETURN_TO_CALLER();
}

/* ── sub_811DC54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 sprite_value; bool c, v; } call_sprite_setCoordinates_result_sub_811DC54;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_sub_811DC54 call_sprite_setCoordinates_sub_811DC54(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_sub_811DC54){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 result, scratch1, scratch2, scratch3, object; bool z, n, c, v; } call_sprite_updateIfFlagSet_result;
/* register form: generated wrapper: sprite_updateIfFlagSet has no typed C interface yet */
static inline call_sprite_updateIfFlagSet_result call_sprite_updateIfFlagSet(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_updateIfFlagSet);
    return (call_sprite_updateIfFlagSet_result){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    PLACED_SPRITE_SCREEN_X = 0xB0,
    PLACED_SPRITE_SCREEN_Y = 0x40,
    PLACED_SPRITE_STATE = 4,
};

/* Activate the object, put its sprite at its fixed screen position and update the sprite.
 * The object is left in the placed state. */
static void init_sprite_object_at_fixed_position(BattleObject *object) {
    u32 object_address = (uintptr_t)object;

    object->Flags = OBJECT_FLAG_ACTIVE;
    object->CurState = PLACED_SPRITE_STATE;
    call_sprite_setCoordinates_sub_811DC54(PLACED_SPRITE_SCREEN_X, PLACED_SPRITE_SCREEN_Y, object_address);

    /* The original stores the state again after positioning the sprite. */
    object->CurState = PLACED_SPRITE_STATE;
    call_sprite_updateIfFlagSet(object_address);
}

/* sub_811DC54(r5 = object); remaining registers and flags are as the sprite calls leave them */
Next sub_811DC54(void) {
    init_sprite_object_at_fixed_position(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_updateIfFlagSet ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 result, aux_a, aux_b, aux_c, aux_d, object_out; bool z, n, c, v; } call_sprite_update_result_sprite_updateIfFlagSet;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sprite_updateIfFlagSet call_sprite_update_sprite_updateIfFlagSet(ObjectHeader *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sprite_updateIfFlagSet){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Bit of the object's Flags byte that must be set for it to be updated. */
#define SPRITE_UPDATE_FLAG 2
/* A value with bit 31 set: leaves the N flag set. */
#define NEGATIVE_FLAG_VALUE 0x80000000u

typedef struct {
    u32 value;       /* the flag byte when skipped, sprite_update's result otherwise */
    u32 mask;        /* the flag mask when skipped, sprite_update's second result otherwise */
    u32 flags_value; /* a value whose N and Z flags are the ones to leave behind */
} SpriteUpdateIfFlagSetResult;

/* Run sprite_update on the object only if its update flag is set.
 * When skipped, value is the flag byte, mask is the flag mask, Z is set and C/V are untouched.
 * Otherwise the results and flags are whatever sprite_update leaves. */
static SpriteUpdateIfFlagSetResult update_sprite_if_flagged(ObjectHeader *object) {
    SpriteUpdateIfFlagSetResult result;
    u8 flags = object->Flags;

    if (flags & SPRITE_UPDATE_FLAG) {
        call_sprite_update_result_sprite_updateIfFlagSet updated = call_sprite_update_sprite_updateIfFlagSet(object);

        result.value = updated.result;
        result.mask = updated.aux_a;
        /* rebuild a value that reproduces sprite_update's N and Z flags */
        result.flags_value = updated.n ? NEGATIVE_FLAG_VALUE : (updated.z ? 0 : 1);
    } else {
        result.value = flags;
        result.mask = SPRITE_UPDATE_FLAG;
        result.flags_value = 0;
    }
    return result;
}

/* sprite_updateIfFlagSet(r5 = object) -> r0, r1, flags */
Next sprite_updateIfFlagSet(void) {
    SpriteUpdateIfFlagSetResult result = update_sprite_if_flagged(G(ObjectHeader, R5));
    R0 = result.value;
    R1 = result.mask;
    SET_FLAGS_NZ(result.flags_value);
    RETURN_TO_CALLER();
}

/* ── sub_811DC80 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scale_counter_and_make_unscalable(u32 scale_counter_addr);
/* generated wrapper: sprite_clearScaleCounterAndMakeUnscalable_804668A calls its typed function clear_scale_counter_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811DC80(S2008450 *scale_counter_addr) {
    clear_scale_counter_and_make_unscalable((u32)(uintptr_t)scale_counter_addr);
}

/* Tail-style forwarder: clears the sprite's scale counter and makes it unscalable.
 * The callee leaves its results in r0-r7 and the flags, so nothing else is needed here. */
static void tail_clear_scale_counter_and_make_unscalable(S2008450 *sprite_arg) {
    call_sprite_clearScaleCounterAndMakeUnscalable_804668A_sub_811DC80(sprite_arg);
}

/* sub_811DC80(r5 = sprite) -> r0-r7, flags. The original saves lr, calls the helper and
 * returns to the saved lr, so lr comes back unchanged. */
Next sub_811DC80(void) {
    u32 return_addr = LR;
    tail_clear_scale_counter_and_make_unscalable(G(S2008450, R5));
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_loadEnemySprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct { BattleObject *address; bool z; } call_getStructFrom2008450_result;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result call_getStructFrom2008450(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result){ G(BattleObject, result.address), result.flagByte == 0 };
}

void lz77_uncomp_read_normal_write8(u32 src, u32 dest);
/* generated wrapper: SWI_LZ77UnCompReadNormalWrite8bit calls its typed function lz77_uncomp_read_normal_write8 directly (C values, no guest registers) */
static inline void call_SWI_LZ77UnCompReadNormalWrite8bit_battle_loadEnemySprite(u32 src, u32 dest) {
    lz77_uncomp_read_normal_write8(src, dest);
}

void init_gui_sprite_initGuiSprite_8002770(u32 spriteId, u32 fallbackSprite, u32 object, u8 spriteByte3);
/* generated wrapper: initGuiSprite_8002770 calls its typed function init_gui_sprite_initGuiSprite_8002770 directly (C values, no guest registers) */
static inline void call_initGuiSprite_8002770_battle_loadEnemySprite(u32 spriteId, u32 fallbackSprite, u32 object) {
    init_gui_sprite_initGuiSprite_8002770(spriteId, fallbackSprite, object, 0x80);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battle_loadEnemySprite(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battle_loadEnemySprite;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battle_loadEnemySprite call_sprite_loadAnimationData_battle_loadEnemySprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battle_loadEnemySprite){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_battle_loadEnemySprite(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

u32 set_sprite_palette(u32 palette, ObjectHeader *header);
/* generated wrapper: sprite_setPalette calls its typed function set_sprite_palette directly (C values, no guest registers) */
static inline void call_sprite_setPalette_battle_loadEnemySprite(u32 palette, ObjectHeader *header) {
    set_sprite_palette(palette, header);
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_battle_loadEnemySprite;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_battle_loadEnemySprite call_sprite_setPriority_8002E14_battle_loadEnemySprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_battle_loadEnemySprite){ R1, R2 };
}

void slot_store_halfword_and_clear_field(u16 value, u32 slot);
/* generated wrapper: slotList_storeHalfwordAndClearField_800306C calls its typed function slot_store_halfword_and_clear_field directly (C values, no guest registers) */
static inline void call_slotList_storeHalfwordAndClearField_800306C_battle_loadEnemySprite(u32 value, u32 slot) {
    slot_store_halfword_and_clear_field((u16)value, slot);
}

PaletteBankResult set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(u32 bank, ObjectHeader *object, u32 object_addr);
/* generated wrapper: sprite_setSubEntryPaletteBank_800304A calls its typed function set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A directly (C values, no guest registers) */
static inline void call_sprite_setSubEntryPaletteBank_800304A_battle_loadEnemySprite(u32 bank, ObjectHeader *r5) {
    set_sub_entry_palette_bank_sprite_setSubEntryPaletteBank_800304A(bank, r5, (u32)(uintptr_t)r5);
}

u32 set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(ObjectHeader *obj, u8 value);
/* generated wrapper: sprite_setSubRecordFieldA_8003060 calls its typed function set_sub_record_field_a_sprite_setSubRecordFieldA_8003060 directly (C values, no guest registers) */
static inline void call_sprite_setSubRecordFieldA_8003060_battle_loadEnemySprite(u32 value, ObjectHeader *obj) {
    set_sub_record_field_a_sprite_setSubRecordFieldA_8003060(obj, (u8)value);
}

void set_cursor_pos_from_table(u32 entry, BattleObject *sprite);
/* generated wrapper: sprite_setCursorPosFromCoordTable calls its typed function set_cursor_pos_from_table directly (C values, no guest registers) */
static inline void call_sprite_setCursorPosFromCoordTable(u32 entry, BattleObject *sprite) {
    set_cursor_pos_from_table(entry, sprite);
}

#define GFX_COMPRESSED_FLAG 0x80000000u

/* Set up the battle GUI sprite for an enemy in the given sprite slot.
 * Does nothing further if the slot lookup fails or the enemy has no graphics entry. */
static void load_enemy_sprite(u32 enemyId, u32 slotIndex) {
    call_getStructFrom2008450_result slot = call_getStructFrom2008450(slotIndex);
    if (slot.z)
        return;

    BattleObject *sprite = slot.address;
    sprite->Flags = 1;

    u32 wordOffset = enemyId << 2;
    u32 gfxEntry = byte_811DD94[wordOffset / sizeof(*byte_811DD94)];
    if (gfxEntry == 0)
        return;

    /* Compressed graphics are unpacked to a work buffer, skipping its 4-byte header.
     * Otherwise the original leaves the graphics table address as the second argument. */
    u32 gfxData = A_byte_811DD94;
    if (gfxEntry & GFX_COMPRESSED_FLAG) {
        call_SWI_LZ77UnCompReadNormalWrite8bit_battle_loadEnemySprite(gfxEntry & ~GFX_COMPRESSED_FLAG, A_unk_20212F8);
        gfxData = A_unk_20212F8 + 4;
    }

    call_initGuiSprite_8002770_battle_loadEnemySprite(byte_811DD14[wordOffset / sizeof(*byte_811DD14)], gfxData, (u32)(uintptr_t)sprite);
    sprite->Flags = 0x23;

    /* per-enemy byte tables are indexed by the id recovered from the word offset */
    u32 tableIndex = wordOffset >> 2;

    call_sprite_setAnimation_battle_loadEnemySprite(off_811DE18[tableIndex], ((ObjectHeader *)sprite));
    call_sprite_loadAnimationData_battle_loadEnemySprite((u32)(uintptr_t)sprite);
    call_sprite_noShadow_battle_loadEnemySprite(((ObjectHeader *)sprite));
    call_sprite_setPalette_battle_loadEnemySprite(byte_811DE54[tableIndex], ((ObjectHeader *)sprite));
    call_sprite_setPriority_8002E14_battle_loadEnemySprite(0, (u32)(uintptr_t)sprite);
    call_slotList_storeHalfwordAndClearField_800306C_battle_loadEnemySprite(0x80, (u32)(uintptr_t)sprite);
    call_sprite_setSubEntryPaletteBank_800304A_battle_loadEnemySprite(1, ((ObjectHeader *)sprite));
    call_sprite_setSubRecordFieldA_8003060_battle_loadEnemySprite(byte_811DE36[tableIndex], ((ObjectHeader *)sprite));
    call_sprite_setCursorPosFromCoordTable(tableIndex, sprite);
}

/* battle_loadEnemySprite(r0 = enemy id, r1 = sprite slot index); r4 and r5 are preserved */
Next battle_loadEnemySprite(void) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    load_enemy_sprite(R0, R1);
    R4 = savedR4;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── sprite_setCursorPosFromCoordTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_sprite_setCursorPosFromCoordTable(u32 x, u32 y, BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

/* Table of cursor offsets: 4 bytes per entry, a little-endian s16 x then s16 y.
 * Each entry is offset by (+0xB0, +0x40) to get the screen position. */
void set_cursor_pos_from_table(u32 entry, BattleObject *sprite) {
    Rec_byte_811DE94 *entry_addr = G(Rec_byte_811DE94, A_byte_811DE94 + (entry << 2));
    u32 x = (u32)entry_addr->unk_00 + 0xB0;
    u32 y = (u32)entry_addr->unk_02 + 0x40;
    call_sprite_setCoordinates_sprite_setCursorPosFromCoordTable(x, y, sprite);
}

/* sprite_setCursorPosFromCoordTable(r0 = entry index, r5 = sprite) */
Next sprite_setCursorPosFromCoordTable(void) {
    set_cursor_pos_from_table(R0, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── e_setStructEntryActive ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
StructEntryLookup lookup_struct_entry(u32 index);
typedef struct { u8 *address; bool z; } call_getStructFrom2008450_result_e_setStructEntryActive;
/* generated wrapper: getStructFrom2008450 calls its typed function lookup_struct_entry directly (C values, no guest registers) */
static inline call_getStructFrom2008450_result_e_setStructEntryActive call_getStructFrom2008450_e_setStructEntryActive(u32 index) {
    StructEntryLookup result = lookup_struct_entry(index);
    return (call_getStructFrom2008450_result_e_setStructEntryActive){ G(u8, result.address), result.flagByte == 0 };
}

/* Mark a struct entry as active, if the lookup finds one.
 * getStructFrom2008450 returns the entry's pointer in r1 and sets Z when there is no entry. */
static void set_struct_entry_active(u32 entryIndex) {
    call_getStructFrom2008450_result_e_setStructEntryActive found = call_getStructFrom2008450_e_setStructEntryActive(entryIndex);
    if (found.z)
        return;
    *found.address = 1;
}

/* e_setStructEntryActive(r0 = entry index) */
Next e_setStructEntryActive(void) {
    set_struct_entry_active(R0);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchWeatherCompHandler_811DF1C ── */
/* Call a weather-compensation handler through its code address.
 * The handler receives the selector and a pointer to eWeatherCompState as
 * arguments, and leaves its results in the output registers that the caller
 * reads directly from the register state. */
static void call_weather_handler(u32 handler, u32 selector) {
    /* register form: r1 and r6 are argument registers consumed by the handler
     * reached through a jump-table address; C cannot express these guest ABI args */
    R1 = selector;
    R6 = A_eWeatherCompState;
    GUEST_CALL_ADDR(handler);
}

/* Pick the handler for the object's current state and run it.
 * The state byte is a direct byte offset into the handler table (0, 4 or 8). */
static void dispatch_weather_comp_handler(BattleObject *obj) {
    u32 selector = obj->CurState;
    /* Weather handler jump table, indexed by byte offset */
    u32 handler  = off_811DF30[selector / sizeof(*off_811DF30)];
    call_weather_handler(handler, selector);
}

/* battle_dispatchWeatherCompHandler_811DF1C(r5 = battle object) -> r2,r3,r5,r10,r11 set by handler */
Next battle_dispatchWeatherCompHandler_811DF1C(void) {
    dispatch_weather_comp_handler(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_initNaviRosterEntry_811DF40 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battleObject_initNaviRosterEntry_811DF40(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battleObject_initNaviRosterEntry_811DF40;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_initNaviRosterEntry_811DF40 call_sprite_loadAnimationData_battleObject_initNaviRosterEntry_811DF40(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_initNaviRosterEntry_811DF40){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_battleObject_initNaviRosterEntry_811DF40(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result call_sprite_setSubEntryPaletteBank_800304A(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result){ R2 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_battleObject_initNaviRosterEntry_811DF40(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

typedef struct { u32 r2; } call_sprite_setPriority_8002E14_result;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result call_sprite_setPriority_8002E14(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result){ R2 };
}

/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline void call_sprite_setCoordinates(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
}

typedef struct { u32 r2, r3, r5; } call_sub_811DF94_result;
/* register form: generated wrapper: battle_rosterIconUpdate_811DF94 has no typed C interface yet */
static inline call_sub_811DF94_result call_sub_811DF94(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battle_rosterIconUpdate_811DF94);
    return (call_sub_811DF94_result){ R2, R3, R5 };
}

/* battleObject_initNaviRosterEntry_811DF40 — set up one navi battle object.
 * r5 points at the battle object being initialized, r1 is forwarded to the
 * shared sprite helper at loc_8002774, and r6 selects the roster entry that
 * the final battle_rosterIconUpdate_811DF94 step fills in. The r2/r3/r5 triple that
 * battle_rosterIconUpdate_811DF94 leaves behind is this function's result. */

/* Helper for the one call without a generated wrapper: the shared sprite
 * setup routine at loc_8002774, called here as (0x3B, r1). */
/* register form: direct bl into the game's sprite helper at 0x8002774 */
static void call_spriteHelper_8002774(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(loc_8002774);
}

static call_sub_811DF94_result battleObject_initNaviRosterEntry_body(u32 param1, BattleObject *obj, u32 owner)
{
    obj->Flags = 0x23;                                   /* object kind: navi */

    call_spriteHelper_8002774(0x3B, param1);          /* attach sprite sheet 0x3B */
    call_sprite_setAnimation_battleObject_initNaviRosterEntry_811DF40(0, (u32)(uintptr_t)obj);                 /* animation 0 */
    call_sprite_loadAnimationData_battleObject_initNaviRosterEntry_811DF40((u32)(uintptr_t)obj);
    call_sprite_noShadow_battleObject_initNaviRosterEntry_811DF40((u32)(uintptr_t)obj);
    call_sprite_setSubEntryPaletteBank_800304A(0xB, (u32)(uintptr_t)obj);  /* palette bank 11 */
    call_sprite_setPalette_battleObject_initNaviRosterEntry_811DF40(0, (u32)(uintptr_t)obj);                   /* palette 0 */
    call_sprite_setSubRecordFieldA_8003060(0, (u32)(uintptr_t)obj);
    call_slotList_storeHalfwordAndClearField_800306C(0x270, (u32)(uintptr_t)obj);  /* max value 624 */
    call_sprite_setPriority_8002E14(1, (u32)(uintptr_t)obj);          /* priority 1 */
    call_sprite_setCoordinates(0xD2, 0xA, (u32)(uintptr_t)obj);       /* x = 210, y = 10 */

    obj->CurAction = 0;                                  /* clear flag byte at +9 */
    obj->CurState = 4;                                  /* state byte at +8 = 4 */

    return call_sub_811DF94((u32)(uintptr_t)obj, owner);
}

Next battleObject_initNaviRosterEntry_811DF40(void) {
    call_sub_811DF94_result res = battleObject_initNaviRosterEntry_body(R1, G(BattleObject, R5), R6);
    R2 = res.r2;
    R3 = res.r3;
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── battle_rosterIconUpdate_811DF94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py).
 * The game functions can only be reached through these wrappers, so they stay.
 * update_roster_icon returns the roster entry too, and the adapter writes it back to the output register. */

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 data_block, aux, sprite; } call_sprite_loadAnimationData_result;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result call_sprite_loadAnimationData(u32 sprite) {
    R5 = sprite;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_sub_811DF94(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

void roster_icon_set_shade(ObjectHeader *sprite, BattleObject *obj);
/* generated wrapper: battle_rosterIconSetShade calls its typed function roster_icon_set_shade directly (C values, no guest registers) */
static inline void call_battle_rosterIconSetShade(ObjectHeader *sprite, BattleObject *roster_entry) {
    roster_icon_set_shade(sprite, roster_entry);
}

typedef struct { BattleObject *sprite; } call_sprite_playAltAnimationOnce_result;
BattleObject *play_alt_animation_once(BattleObject *obj, BattleObject *spriteAddr);
/* generated wrapper: sprite_playAltAnimationOnce calls its typed function play_alt_animation_once directly (C values, no guest registers) */
static inline call_sprite_playAltAnimationOnce_result call_sprite_playAltAnimationOnce(BattleObject *sprite) {
    BattleObject *result = play_alt_animation_once(sprite, sprite);
    return (call_sprite_playAltAnimationOnce_result){ result };
}

/* value0..value3 are the post-update values in wrapper order; sprite is the object after the update */
typedef struct { u32 value0, value1, value2, value3, sprite; bool z, n, c, v; } call_sprite_update_result;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result call_sprite_update(BattleObject *sprite) {
    R5 = (u32)(uintptr_t)sprite;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* EVENT_BF2 flag constants (disassembled from "movflag EVENT_BF2"). */
#define FLAG_BF2_GROUP  0xB
#define FLAG_BF2_VALUE  0xF2

/* Roster slot marker written to Param1 when the slot is empty/idle. */
#define ROSTER_SLOT_EMPTY  0xFF

/* Values the update hands back to the entry point. */
typedef struct {
    u32 value2;        /* post-update value, wrapper order */
    u32 value3;        /* post-update value, wrapper order */
    u32 sprite;        /* sprite after the update */
    u32 roster_entry;  /* the roster entry, unchanged */
} roster_icon_update_result;

/*
 * Update a battle roster icon sprite.
 *
 * Reads the animation-state byte of the battle object (PhaseInitialized):
 *   0 → reset to idle: mark roster slot as empty (Param1 = ROSTER_SLOT_EMPTY), set animation 0,
 *       load data, clear shadow, then apply shade.
 *   ≠0 → check EVENT_BF2:
 *         flag set   → play the alternate animation once
 *         flag clear → apply shade
 *
 * Finally, update the sprite and return its post-update values.
 */
static roster_icon_update_result update_roster_icon(BattleObject *sprite, BattleObject *roster_entry, BattleObject *entry) {
    u8 anim_state = entry->PhaseInitialized;

    if (anim_state == 0) {
        entry->Param1 = ROSTER_SLOT_EMPTY;              /* mark roster slot as empty/idle */
        call_sprite_setAnimation(0, ((ObjectHeader *)sprite));            /* animation 0: idle */
        call_sprite_loadAnimationData_result data = call_sprite_loadAnimationData((u32)(uintptr_t)sprite);
        sprite = G(BattleObject, data.sprite);
        call_sprite_noShadow(((ObjectHeader *)sprite));
        call_battle_rosterIconSetShade(((ObjectHeader *)sprite), roster_entry);
    } else {
        bool flag =
            call_TestEventFlagFromImmediate_sub_811DF94(FLAG_BF2_GROUP, FLAG_BF2_VALUE);
        if (flag) {
            /* EVENT_BF2 not set – just shade the icon */
            call_battle_rosterIconSetShade(((ObjectHeader *)sprite), roster_entry);
        } else {
            /* EVENT_BF2 is set – play the alternate (reaction) animation */
            call_sprite_playAltAnimationOnce_result alt = call_sprite_playAltAnimationOnce(sprite);
            sprite = alt.sprite;
        }
    }

    call_sprite_update_result updated = call_sprite_update(sprite);
    return (roster_icon_update_result){ updated.value2, updated.value3, updated.sprite, (uintptr_t)roster_entry };
}

/* battle_rosterIconUpdate_811DF94(r5 = sprite ptr, r6 = roster-entry ptr) -> r2, r3, r5, r6 */
Next battle_rosterIconUpdate_811DF94(void) {
    roster_icon_update_result result = update_roster_icon(G(BattleObject, R5), G(BattleObject, R6), G(BattleObject, R6));
    R2 = result.value2;
    R3 = result.value3;
    R5 = result.sprite;
    R6 = result.roster_entry;
    RETURN_TO_CALLER();
}

/* ── battle_weatherCompMakeSpriteUnscalable_811DFCC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_byte_and_make_unscalable(u8 *ptr);
/* generated wrapper: sprite_clearScaleAndMakeUnscalable_80468E0 calls its typed function clear_byte_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleAndMakeUnscalable_80468E0_battle_weatherCompMakeSpriteUnscalable_811DFCC(u32 ptr) {
    clear_byte_and_make_unscalable(G(u8, ptr));
}

/* Clear the sprite's scale and make it unscalable. The original is a bare tail
 * call: it pushes lr, calls the routine, and pops straight back to the caller, so
 * the callee's results and flags reach the caller unchanged. */
static void clear_sprite_scale_and_make_unscalable(ObjectHeader *sprite) {
    call_sprite_clearScaleAndMakeUnscalable_80468E0_battle_weatherCompMakeSpriteUnscalable_811DFCC((uintptr_t)sprite);
}

/* battle_weatherCompMakeSpriteUnscalable_811DFCC(r5 = sprite) -> r0..r7, nz c v, lr */
Next battle_weatherCompMakeSpriteUnscalable_811DFCC(void) {
    clear_sprite_scale_and_make_unscalable(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── battle_rosterIconSetShade ── */
/* Battle object fields and shade constants used by the roster icon. */
enum {
    SHADE_FULL_LIT = 0xFF,               /* shade index: fully lit */
    SHADE_FULL_LIT_WORD = 0x3F800000,    /* float 1.0 bit pattern written for a lit icon */
    SHADE_BIT_BASE = 0x1D,               /* a shade index clears bit (base - index) */
    FLAG_WORD_BITS = 32                  /* width of the flag word in bits */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
/* generated wrapper: sprite_setUnk0x2c calls its typed function store_script_param directly (C values, no guest registers) */
static inline void call_sprite_setUnk0x2c(u32 script_param, ObjectHeader *header) {
    store_script_param(header, script_param);
}

/* Set the roster icon's shade on a battle object.
 * The shade index is in obj->Param1. Shade SHADE_FULL_LIT writes
 * SHADE_FULL_LIT_WORD over the whole 32-bit flag word. Any other index clears
 * one bit of that word, chosen by the index. Either way the sprite is updated
 * with the new word and the sprite handle. */
void roster_icon_set_shade(ObjectHeader *sprite, BattleObject *obj) {
    u32 shade = obj->Param1;

    if (shade == SHADE_FULL_LIT) {
        obj->TimerAndTimer2 = SHADE_FULL_LIT_WORD;
        call_sprite_setUnk0x2c(SHADE_FULL_LIT_WORD, sprite);
    } else {
        u32 shift = (SHADE_BIT_BASE - shade) & 0xFF;   /* low byte of the shift count */
        u32 mask = (shift < FLAG_WORD_BITS) ? (1u << shift) : 0;
        u32 word = obj->TimerAndTimer2 & ~mask;

        obj->TimerAndTimer2 = word;
        call_sprite_setUnk0x2c(word, sprite);
    }
}

Next battle_rosterIconSetShade(void) {
    roster_icon_set_shade(G(ObjectHeader, R5), G(BattleObject, R6));
    RETURN_TO_CALLER();
}

/* ── sprite_playAltAnimationOnce ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
/* generated wrapper: sprite_setUnk0x2c calls its typed function store_script_param directly (C values, no guest registers) */
static inline void call_sprite_setUnk0x2c_sprite_playAltAnimationOnce(u32 script_param, ObjectHeader *header) {
    store_script_param(header, script_param);
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_sprite_playAltAnimationOnce(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 unusedA, unusedB, sprite; } call_sprite_loadAnimationData_result_sprite_playAltAnimationOnce;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sprite_playAltAnimationOnce call_sprite_loadAnimationData_sprite_playAltAnimationOnce(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sprite_playAltAnimationOnce){ R2, R4, R5 };
}

SpriteNoShadowResult set_sprite_no_shadow(ObjectHeader *object);
/* generated wrapper: sprite_noShadow calls its typed function set_sprite_no_shadow directly (C values, no guest registers) */
static inline void call_sprite_noShadow_sprite_playAltAnimationOnce(ObjectHeader *object) {
    set_sprite_no_shadow(object);
}

/* Play the object's alternate animation exactly once.
 *
 * The object's started counter says how many times the alternate
 * animation has been started; once it is nonzero (already running), do
 * nothing. Otherwise bump the counter and kick off the alternate animation:
 * set the "one-shot" animation state, select animation slot 1, load its
 * graphics data, and clear the shadow. Returns the (possibly updated by
 * loadAnimationData) sprite address, which the callers expect back.
 * obj and spriteAddr are the same object: the typed view and its guest address. */
BattleObject *play_alt_animation_once(BattleObject *obj, BattleObject *spriteAddr) {
    if (obj->CurAction != 0)
        return spriteAddr;                  /* alternate animation already in progress */

    obj->CurAction++;                       /* mark it as started */

    call_sprite_setUnk0x2c_sprite_playAltAnimationOnce(1, ((ObjectHeader *)spriteAddr));      /* enable one-shot animation mode */
    call_sprite_setAnimation_sprite_playAltAnimationOnce(1, ((ObjectHeader *)spriteAddr));    /* select the alternate animation slot */

    call_sprite_loadAnimationData_result_sprite_playAltAnimationOnce loaded = call_sprite_loadAnimationData_sprite_playAltAnimationOnce((u32)(uintptr_t)spriteAddr);
    spriteAddr = G(BattleObject, loaded.sprite);             /* loadAnimationData may update the sprite address */

    call_sprite_noShadow_sprite_playAltAnimationOnce(((ObjectHeader *)spriteAddr));           /* this animation has no shadow sprite */
    return spriteAddr;
}

/* sprite_playAltAnimationOnce(r5 = sprite) -> r5 */
Next sprite_playAltAnimationOnce(void) {
    R5 = (u32)(uintptr_t)play_alt_animation_once(G(BattleObject, R5), G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchObjectState_811E024 ── */
/* Calls the object-state handler at a code address, entering it the way the
 * original does: r0 = handler, r1 = table index, r5 = object, r6 = eStruct2001010.
 * The handler's results stay in its registers for the caller. */
static void call_object_state_handler(u32 handler, u32 index, u32 object) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = index;
    R5 = object;
    R6 = A_eStruct2001010;
    GUEST_CALL_ADDR(handler);
}

/* Picks the handler from the table using the byte at object+8 as a byte offset,
 * then runs it. */
static void dispatch_object_state(Rec_dispatch_object_state_object *object) {
    u32 index = object->unk_08;
    u32 handler = off_811E038[index / sizeof(*off_811E038)];
    call_object_state_handler(handler, index, (uintptr_t)object);
}

/* battle_dispatchObjectState_811E024: r5 = object -> handler runs, returns through lr.
 * Outputs (r2 r3 r5 r10 r11) are whatever the handler leaves. */
Next battle_dispatchObjectState_811E024(void) {
    dispatch_object_state(G(Rec_dispatch_object_state_object, R5));
    RETURN_TO_CALLER();
}

/* ── battle_beastOutInitSprite_811E048 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6; } call_initGuiSprite_8002770_result_battle_beastOutInitSprite_811E048;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_battle_beastOutInitSprite_811E048 call_initGuiSprite_8002770_battle_beastOutInitSprite_811E048(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_battle_beastOutInitSprite_811E048){ R4, R5, R6 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battle_beastOutInitSprite_811E048(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battle_beastOutInitSprite_811E048;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battle_beastOutInitSprite_811E048 call_sprite_loadAnimationData_battle_beastOutInitSprite_811E048(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battle_beastOutInitSprite_811E048){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_battle_beastOutInitSprite_811E048(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_battle_beastOutInitSprite_811E048;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_battle_beastOutInitSprite_811E048 call_sprite_setSubEntryPaletteBank_800304A_battle_beastOutInitSprite_811E048(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_battle_beastOutInitSprite_811E048){ R2 };
}

void slot_store_halfword_and_clear_field(u16 value, u32 slot);
/* generated wrapper: slotList_storeHalfwordAndClearField_800306C calls its typed function slot_store_halfword_and_clear_field directly (C values, no guest registers) */
static inline void call_slotList_storeHalfwordAndClearField_800306C_battle_beastOutInitSprite_811E048(u32 value, u32 slot) {
    slot_store_halfword_and_clear_field((u16)value, slot);
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_battle_beastOutInitSprite_811E048(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_battle_beastOutInitSprite_811E048;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_battle_beastOutInitSprite_811E048 call_sprite_setPriority_8002E14_battle_beastOutInitSprite_811E048(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_battle_beastOutInitSprite_811E048){ R1, R2 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_battle_beastOutInitSprite_811E048(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

void update_sprite_flag_and_place(ObjectHeader *sprite, BattleObject *owner);
/* generated wrapper: sub_811E090 calls its typed function update_sprite_flag_and_place directly (C values, no guest registers) */
static inline void call_sub_811E090(ObjectHeader *sprite, BattleObject *owner) {
    update_sprite_flag_and_place(sprite, owner);
}

/* Sets up the beast-out sprite on a battle object. Writes the object state
 * (0x23) and the shadow-related byte at +8, runs the sprite setup calls, and
 * finishes with sub_811E090. The object pointer changes after initGuiSprite and
 * sprite_loadAnimationData, so the current value is tracked in a local. The
 * final r2/r3/r5 come from the last callee and are left in place by its wrapper. */
static void beast_out_init_sprite(u32 gui_arg, u32 obj, Struct2001010 *aux) {
    /* Set the battle object state to beast-out */
    ST8(obj, 0x23);

    /* Initialize the GUI sprite; it returns updated obj and aux pointers */
    {
        call_initGuiSprite_8002770_result_battle_beastOutInitSprite_811E048 gui =
            call_initGuiSprite_8002770_battle_beastOutInitSprite_811E048(0x31, gui_arg, obj);
        obj = gui.r5;
        aux = G(Struct2001010, gui.r6);
    }

    /* Animation and sprite flags */
    call_sprite_setAnimation_battle_beastOutInitSprite_811E048(0, G(ObjectHeader, obj));
    {
        call_sprite_loadAnimationData_result_battle_beastOutInitSprite_811E048 anim = call_sprite_loadAnimationData_battle_beastOutInitSprite_811E048(obj);
        obj = anim.r5;
    }
    call_sprite_noShadow_battle_beastOutInitSprite_811E048(obj);

    /* Palette, record, and priority setup */
    call_sprite_setSubEntryPaletteBank_800304A_battle_beastOutInitSprite_811E048(0xB, obj);
    call_slotList_storeHalfwordAndClearField_800306C_battle_beastOutInitSprite_811E048(0x298, obj);
    call_sprite_setSubRecordFieldA_8003060_battle_beastOutInitSprite_811E048(0, obj);
    call_sprite_setPriority_8002E14_battle_beastOutInitSprite_811E048(1, obj);
    call_sprite_setPalette_battle_beastOutInitSprite_811E048(0, obj);

    /* Mark the object at +8 and hand off to the follow-up routine */
    ST8(obj + 8, 4);
    call_sub_811E090(G(ObjectHeader, obj), G(BattleObject, aux));
}

/* battle_beastOutInitSprite_811E048: r1 = gui arg, r5 = battle object, r6 = aux */
Next battle_beastOutInitSprite_811E048(void) {
    beast_out_init_sprite(R1, R5, G(Struct2001010, R6));
    RETURN_TO_CALLER();
}

/* ── sub_811E090 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline void call_sprite_setCoordinates_sub_811E090(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
}

typedef struct { u32 value0, value1, value2, value3, value4, value5; bool zero, negative, carry, overflow; } call_sprite_update_result_sub_811E090;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sub_811E090 call_sprite_update_sub_811E090(ObjectHeader *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sub_811E090){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Beast-out sprite position on the battle field. */
enum { BEAST_OUT_SPRITE_X = 0xBC, BEAST_OUT_SPRITE_Y = 0x0A };

/* Set the facing bit in the sprite's flags when the owner's element is zero,
 * clear it otherwise. Then place the sprite at the beast-out position and update it. */
void update_sprite_flag_and_place(ObjectHeader *sprite, BattleObject *owner) {
    const u8 facing_bit = 0x02;
    u8 flags = sprite->Flags;
    u32 sprite_addr = (u32)(uintptr_t)sprite;

    if (owner->Element == 0)
        flags = flags | facing_bit;
    else
        flags = flags & ~facing_bit;

    sprite->Flags = flags;
    call_sprite_setCoordinates_sub_811E090(BEAST_OUT_SPRITE_X, BEAST_OUT_SPRITE_Y, sprite_addr);
    call_sprite_update_sub_811E090(G(ObjectHeader, sprite_addr));
}

/* sub_811E090: the object in the sprite slot and its owner are passed in; the result
 * is whatever sprite_update leaves behind. */
Next sub_811E090(void) {
    update_sprite_flag_and_place(G(ObjectHeader, R5), G(BattleObject, R6));
    RETURN_TO_CALLER();
}

/* ── battle_objectStateClearScaleUnscalable_811E0B2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_byte_and_make_unscalable(u8 *ptr);
/* generated wrapper: sprite_clearScaleAndMakeUnscalable_80468E0 calls its typed function clear_byte_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleAndMakeUnscalable_80468E0_battle_objectStateClearScaleUnscalable_811E0B2(u32 ptr) {
    clear_byte_and_make_unscalable(G(u8, ptr));
}

/* Object state handler: clears the sprite's scale and makes it unscalable.
 * The sprite routine leaves its results in the guest registers, so nothing is returned here. */
static void battle_object_clear_scale_unscalable(ObjectHeader *object_r5) {
    call_sprite_clearScaleAndMakeUnscalable_80468E0_battle_objectStateClearScaleUnscalable_811E0B2((uintptr_t)object_r5);
}

/* battle_objectStateClearScaleUnscalable_811E0B2: tail-forwards to the sprite routine, then returns to the saved caller LR. */
Next battle_objectStateClearScaleUnscalable_811E0B2(void) {
    u32 caller_lr = LR;
    battle_object_clear_scale_unscalable(G(ObjectHeader, R5));
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── battle_gfx_renderLatticeOrSpinner_811E0BA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_battle_gfx_renderLatticeOrSpinner_811E0BA(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

typedef struct { u32 r3; bool c, v; } call_QueueEightWordAlignedGFXTransfer_result_battle_gfx_renderLatticeOrSpinner_811E0BA;
/* register form: generated wrapper: QueueEightWordAlignedGFXTransfer has no typed C interface yet */
static inline call_QueueEightWordAlignedGFXTransfer_result_battle_gfx_renderLatticeOrSpinner_811E0BA call_QueueEightWordAlignedGFXTransfer_battle_gfx_renderLatticeOrSpinner_811E0BA(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
    return (call_QueueEightWordAlignedGFXTransfer_result_battle_gfx_renderLatticeOrSpinner_811E0BA){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fill the 0x140-byte GFX staging buffer at byte_2027200 with either a
 * coloured lattice/spinner strip or a solid "0" flash strip, then queue
 * a DMA transfer to VRAM at 0x6015580.
 *
 * When field_0x10 (tile count) is non-zero, the strip is a sprite made of
 * tile-column entries.  A base palette index is selected by row count
 * (0xC0 / 0xD0 / 0xE0); each iteration covers two adjacent columns and
 * writes the combined nibble (base|alt) when both are in range, or only
 * alt for the trailing odd column.  Entries are laid out with 4-byte
 * stride inside a 0x20-byte row, advancing to the next row every 4 entries.
 *
 * When field_0x10 is zero the strip is a flashing placeholder: field_0x12
 * ticks and from tick 0x20 onward the buffer is filled with 0xEE. */
static void render_lattice_or_spinner(void) {
    /* Zero the staging buffer: 0xA << 5 = 0x140 bytes. */
    call_ZeroFillByWord_battle_gfx_renderLatticeOrSpinner_811E0BA(A_byte_2027200, 0xA << 5);

    u32 tile_count = LD8(A_eStruct2001010 + (A_dword_2001020 - 0x2001010));
    u8 *dst = byte_2027200;

    if (tile_count != 0) {
        /* Sprite / lattice path */
        ST8(A_eStruct2001010 + (A_dword_2001020 + 2 - 0x2001010), 0);

        u32 base_pal;
        if (tile_count >= 0x28)
            base_pal = 0xC0;
        else if (tile_count >= 0x14)
            base_pal = 0xD0;
        else
            base_pal = 0xE0;

        u32 alt_pal = base_pal >> 4;

        /* r6 in the assembly advances by 2 per outer iteration. */
        u32 col = 0;
        while (col < tile_count) {
            u32 color = alt_pal;
            if (col + 1 < tile_count)
                color |= base_pal;

            /* One 8x8 tile column: 8 pixels at stride 4 in the 0x20 row. */
            *dst = color;
            dst[4] = color;
            dst[8] = color;
            dst[12] = color;
            dst[16] = color;
            dst[20] = color;
            dst[24] = color;
            dst[28] = color;

            dst += 1;
            col += 2;
            if ((col & 7) == 0)
                dst += 28;
        }
    } else {
        /* Flash "0" path */
        u32 tick = (LD8(A_eStruct2001010 + (A_dword_2001020 + 2 - 0x2001010)) + 1) & 0xFF;
        ST8(A_eStruct2001010 + (A_dword_2001020 + 2 - 0x2001010), tick);

        if ((tick & 0x3F) >= 0x20) {
            const u32 color = 0xEE;
            u32 row = 0;
            while (row < 0x50) {
                *dst = color;
                dst[4] = color;
                dst[8] = color;
                dst[12] = color;
                dst[16] = color;
                dst[20] = color;
                dst[24] = color;
                dst[28] = color;

                dst += 1;
                row += 2;
                if ((row & 7) == 0)
                    dst += 28;
            }
        }
    }

    /* DMA the staging buffer to VRAM. */
    call_QueueEightWordAlignedGFXTransfer_battle_gfx_renderLatticeOrSpinner_811E0BA(A_byte_2027200, 0x6015580, 0xA << 5);
}

/* battle_gfx_renderLatticeOrSpinner_811E0BA(r4 r5 r6 r7 -> r4 r5 r6 r7) */
Next battle_gfx_renderLatticeOrSpinner_811E0BA(void) {
    render_lattice_or_spinner();
    RETURN_TO_CALLER();
}

/* ── battle_aiState_dispatchStateMachine_811E168 ── */
/* Calls a handler through its code address. The handler is Thumb code
 * (bit 0 set) and returns through LR, which this call clobbers.
 * register form: the call goes through a code address, not a wrapper. */
static void call_state_handler_battle_aiState_dispatchStateMachine_811E168(u32 handler_addr, u32 state) {
    R0 = handler_addr;
    R1 = state;
    GUEST_CALL_ADDR(handler_addr);
}

/* Runs the handler selected by the byte at obj+8 (the AI state).
 * The table at off_811E17C holds Thumb code addresses indexed by the raw byte. */
static void dispatch_ai_state(Rec_dispatch_ai_state_obj *obj) {
    u32 state = obj->unk_08;
    u32 handler = off_811E17C[state / sizeof(*off_811E17C)];
    call_state_handler_battle_aiState_dispatchStateMachine_811E168(handler, state);
}

/* battle_aiState_dispatchStateMachine_811E168(r5 = battle object) */
Next battle_aiState_dispatchStateMachine_811E168(void) {
    u32 return_addr = LR;       /* the original saves LR with push {lr} */
    R6 = A_eStruct2001010;      /* the handler expects r6 to point at eStruct2001010 */
    dispatch_ai_state(G(Rec_dispatch_ai_state_obj, R5));
    LR = return_addr;           /* restore the caller's return address (pop {pc}) */
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSpInit_811E18C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6; } call_initGuiSprite_8002770_result;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result call_initGuiSprite_8002770(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result){ R4, R5, R6 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_beastSpInit_811E18C(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battleObject_beastSpInit_811E18C;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_beastSpInit_811E18C call_sprite_loadAnimationData_battleObject_beastSpInit_811E18C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_beastSpInit_811E18C){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_battleObject_beastSpInit_811E18C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_battleObject_beastSpInit_811E18C;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_battleObject_beastSpInit_811E18C call_sprite_setSubEntryPaletteBank_800304A_battleObject_beastSpInit_811E18C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_battleObject_beastSpInit_811E18C){ R2 };
}

void slot_store_halfword_and_clear_field(u16 value, u32 slot);
/* generated wrapper: slotList_storeHalfwordAndClearField_800306C calls its typed function slot_store_halfword_and_clear_field directly (C values, no guest registers) */
static inline void call_slotList_storeHalfwordAndClearField_800306C_battleObject_beastSpInit_811E18C(u32 value, u32 slot) {
    slot_store_halfword_and_clear_field((u16)value, slot);
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_battleObject_beastSpInit_811E18C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_battleObject_beastSpInit_811E18C;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_battleObject_beastSpInit_811E18C call_sprite_setPriority_8002E14_battleObject_beastSpInit_811E18C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_battleObject_beastSpInit_811E18C){ R1, R2 };
}

typedef struct { u32 r3; } call_sprite_setPalette_result;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result call_sprite_setPalette(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result){ R3 };
}

u32 update_battle_object_sprite_unit(ObjectHeader *object, AIData *ai);
/* generated wrapper: battleObject_setCoordsAndUpdateSprite_811E1D4 calls its typed function update_battle_object_sprite_unit directly (C values, no guest registers) */
static inline void call_battleObject_setCoordsAndUpdateSprite_811E1D4(ObjectHeader *object, AIData *ai) {
    update_battle_object_sprite_unit(object, ai);
}

/* battleObject_beastSpInit_811E18C: set up a beast-SP battle object.
 * Sprite setup calls return their own updated r5/r6, so the typed
 * function tracks them. The final call leaves r2/r3/r5 in place. */
static void init_beast_sp_object(u32 r1, u32 r5, Struct2001010 *r6) {
    ST8(r5, 0x23);

    call_initGuiSprite_8002770_result gui = call_initGuiSprite_8002770(0x32, r1, r5);
    r5 = gui.r5;
    r6 = G(Struct2001010, gui.r6);

    call_sprite_setAnimation_battleObject_beastSpInit_811E18C(0, G(ObjectHeader, r5));

    call_sprite_loadAnimationData_result_battleObject_beastSpInit_811E18C anim = call_sprite_loadAnimationData_battleObject_beastSpInit_811E18C(r5);
    r5 = anim.r5;

    call_sprite_noShadow_battleObject_beastSpInit_811E18C(r5);
    call_sprite_setSubEntryPaletteBank_800304A_battleObject_beastSpInit_811E18C(0xA, r5);
    call_slotList_storeHalfwordAndClearField_800306C_battleObject_beastSpInit_811E18C(0x258, r5);
    call_sprite_setSubRecordFieldA_8003060_battleObject_beastSpInit_811E18C(0, r5);
    call_sprite_setPriority_8002E14_battleObject_beastSpInit_811E18C(1, r5);
    call_sprite_setPalette(0, r5);

    ST8(r5 + 8, 4);

    call_battleObject_setCoordsAndUpdateSprite_811E1D4(G(ObjectHeader, r5), G(AIData, r6));
}

/* Entry point: r2, r3 and r5 are left by the last callee, so nothing is written here. */
Next battleObject_beastSpInit_811E18C(void) {
    init_beast_sp_object(R1, R5, G(Struct2001010, R6));
    RETURN_TO_CALLER();
}

/* ── battleObject_setCoordsAndUpdateSprite_811E1D4 ── */
/* Constants of the battle object sprite update. */
enum {
    OBJECT_FLAG_NO_SUBORDINATE = 0x02,  /* set when the AI data's subordinate slot is zero */
    SPRITE_HOME_X = 0xCC,
    SPRITE_HOME_Y = 0x1E,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { ObjectHeader *unit; } call_battleObject_setSpriteUnk2cFlagsFromAIVersion_811E202_result;
ObjectHeader *clear_sprite_flags_from_ai_version(ObjectHeader *saved_r5);
/* generated wrapper: battleObject_setSpriteUnk2cFlagsFromAIVersion_811E202 calls its typed function clear_sprite_flags_from_ai_version directly (C values, no guest registers) */
static inline call_battleObject_setSpriteUnk2cFlagsFromAIVersion_811E202_result call_battleObject_setSpriteUnk2cFlagsFromAIVersion_811E202(ObjectHeader *unit) {
    ObjectHeader *result = clear_sprite_flags_from_ai_version(unit);
    return (call_battleObject_setSpriteUnk2cFlagsFromAIVersion_811E202_result){ result };
}

/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline void call_sprite_setCoordinates_battleObject_setCoordsAndUpdateSprite_811E1D4(u32 x, u32 y, u32 unit) {
    R0 = x;
    R1 = y;
    R5 = unit;
    GUEST_CALL(sprite_setCoordinates);
}

typedef struct { u32 out0, out1, out2, out3, out4, out5; bool zero, negative, carry, overflow; } call_sprite_update_result_battleObject_setCoordsAndUpdateSprite_811E1D4;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battleObject_setCoordsAndUpdateSprite_811E1D4 call_sprite_update_battleObject_setCoordsAndUpdateSprite_811E1D4(ObjectHeader *unit) {
    R5 = (u32)(uintptr_t)unit;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battleObject_setCoordsAndUpdateSprite_811E1D4){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleObject_setCoordsAndUpdateSprite_811E1D4: 0811E1D4-0811E1FA THUMB, bn6f asm32.s:34030
 *
 * Sets or clears the no-subordinate flag in the object's header, based on the
 * AI data's subordinate slot, then places the sprite at the home position and updates it.
 * The flag is set when the subordinate slot is zero and cleared otherwise.
 * Returns the unit value the sprite calls used; the flags helper can change it. */
u32 update_battle_object_sprite_unit(ObjectHeader *object, AIData *ai) {

    if (ai->AISubordinateSlot == 0)
        object->Flags |= OBJECT_FLAG_NO_SUBORDINATE;
    else
        object->Flags &= ~OBJECT_FLAG_NO_SUBORDINATE;

    /* The flags helper returns the unit value, and the sprite calls use it. */
    BattleObject *unit = (BattleObject *)call_battleObject_setSpriteUnk2cFlagsFromAIVersion_811E202(object).unit;

    call_sprite_setCoordinates_battleObject_setCoordsAndUpdateSprite_811E1D4(SPRITE_HOME_X, SPRITE_HOME_Y, (u32)(uintptr_t)unit);
    call_sprite_update_battleObject_setCoordsAndUpdateSprite_811E1D4((ObjectHeader *)unit);
    return (u32)(uintptr_t)unit;
}

/* Kept for other files: updates the sprite and discards the unit value. */
void battle_object_update_sprite(ObjectHeader *battle_object, AIData *config) {
    update_battle_object_sprite_unit(battle_object, config);
}

/* Entry point: the battle object and the config block are the inputs.
 * The unit value is written to the output register the contract lists (R5),
 * as the flags helper leaves it in the original. */
Next battleObject_setCoordsAndUpdateSprite_811E1D4(void) {
    R5 = update_battle_object_sprite_unit(G(ObjectHeader, R5), G(AIData, R6));
    RETURN_TO_CALLER();
}

/* ── battle_aiStateClearScaleStep_811E1FA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_byte_and_make_unscalable(u8 *ptr);
/* generated wrapper: sprite_clearScaleAndMakeUnscalable_80468E0 calls its typed function clear_byte_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleAndMakeUnscalable_80468E0_battle_aiStateClearScaleStep_811E1FA(u32 ptr) {
    clear_byte_and_make_unscalable(G(u8, ptr));
}

/* battle_aiStateClearScaleStep_811E1FA: 0811E1FA-0811E202 THUMB.
 * Tail-call style wrapper: clears the sprite's scale and makes it unscalable,
 * then returns to the caller. The callee leaves r0-r7 and the flags set, so
 * nothing is written here. */
static void clear_scale_step(ObjectHeader *spriteSlot) {
    call_sprite_clearScaleAndMakeUnscalable_80468E0_battle_aiStateClearScaleStep_811E1FA((uintptr_t)spriteSlot);
}

/* battle_aiStateClearScaleStep_811E1FA(r5 = sprite slot) */
Next battle_aiStateClearScaleStep_811E1FA(void) {
    clear_scale_step(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_setSpriteUnk2cFlagsFromAIVersion_811E202 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; ObjectHeader *r5; u32 r7; } call_battle_getAIDataVersionFields_81418E4_result;
/* register form: generated wrapper: battle_getAIDataVersionFields_81418E4 has no typed C interface yet */
static inline call_battle_getAIDataVersionFields_81418E4_result call_battle_getAIDataVersionFields_81418E4(void) {
    GUEST_CALL(battle_getAIDataVersionFields_81418E4);
    return (call_battle_getAIDataVersionFields_81418E4_result){ R0, R1, R2, G(ObjectHeader, R5), R7 };
}

SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
/* generated wrapper: sprite_setUnk0x2c calls its typed function store_script_param directly (C values, no guest registers) */
static inline void call_sprite_setUnk0x2c_battleObject_setSpriteUnk2cFlagsFromAIVersion_811E202(u32 script_param, ObjectHeader *header) {
    store_script_param(header, script_param);
}

/* Thumb-style logical shift right by a register: only the low byte of the
 * amount counts, and a shift of 32 or more gives 0. */
static u32 lsr_by_reg(u32 value, u32 amount) {
    amount &= 0xFF;
    if (amount >= 32)
        return 0;
    return value >> amount;
}

/* battleObject_setSpriteUnk2cFlagsFromAIVersion_811E202 (0811E202):
 * Clears four sprite flag bits chosen by the two AI data version fields.
 * The flag word starts at 0x1FFFFFF8 (the original loads it into r7 before
 * the getter, and the getter hands r7 back unchanged). Each field is split
 * into v / 10 and v % 10 (the BIOS Div of svc 6, done here as C division
 * with the same truncation). Each part selects one bit: (1 << 28) and
 * (1 << 25) for the first field, (1 << 15) and (1 << 12) for the second.
 * The sprite call gets the getter's r5 result; the caller's r5 is returned
 * unchanged, as the original's pop restores it. */
ObjectHeader *clear_sprite_flags_from_ai_version(ObjectHeader *saved_r5) {
    call_battle_getAIDataVersionFields_81418E4_result info =
        call_battle_getAIDataVersionFields_81418E4();
    u32 flags = 0x1FFFFFF8;
    s32 version_a = info.r0;
    s32 version_b = info.r1;

    flags &= ~lsr_by_reg(1u << 28, version_a / 10);
    flags &= ~lsr_by_reg(1u << 25, version_a % 10);
    flags &= ~lsr_by_reg(1u << 15, version_b / 10);
    flags &= ~lsr_by_reg(1u << 12, version_b % 10);

    call_sprite_setUnk0x2c_battleObject_setSpriteUnk2cFlagsFromAIVersion_811E202(flags, info.r5);
    return saved_r5;
}

Next battleObject_setSpriteUnk2cFlagsFromAIVersion_811E202(void) {
    R5 = (u32)(uintptr_t)clear_sprite_flags_from_ai_version(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchScenarioEffect_811E248 ── */
/* battle_dispatchScenarioEffect_811E248: 0811E248-0811E26C THUMB
 * Calls the effect handler selected by byte 8 of the object (in r5) from the
 * table at off_811E25C. The handler's own return lands back here, then the
 * saved return address is restored so the caller returns normally.
 *
 * Register form: the original does push {lr} / mov lr, pc / bx r0 / pop {pc}.
 * The saved return address must live on the guest stack because the handler
 * overwrites LR, so the save and restore use SP and LR directly.
 */
static void dispatch_scenario_effect(Rec_dispatch_scenario_effect_object *object) {
    /* push {lr}: save the caller's return address on the guest stack */
    SP -= 4;
    ST32(SP, LR);

    /* The original loads the effect state pointer into r6 before the call. */
    R6 = A_eScenarioEffectState2000780;

    /* Look up the handler: table[object->effectIndex] */
    u32 effect_index = LD8((u32)(uintptr_t)object + 8);
    R1 = effect_index;
    u32 handler = LD32(A_off_811E25C + effect_index);
    R0 = handler;

    /* mov lr, pc; bx r0: call the handler; it returns into this routine */
    GUEST_CALL_ADDR(handler);

    /* pop {pc}: restore the caller's return address; the adapter returns to it */
    LR = LD32(SP);
    SP += 4;
}

/* r5 = battle object; r2 r3 r5 r10 r11 are left as the handler leaves them */
Next battle_dispatchScenarioEffect_811E248(void) {
    dispatch_scenario_effect(G(Rec_dispatch_scenario_effect_object, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSp_init_811E26C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battleObject_beastSp_init_811E26C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 leftover_a, leftover_b, object; } call_sprite_loadAnimationData_result_battleObject_beastSp_init_811E26C;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_beastSp_init_811E26C call_sprite_loadAnimationData_battleObject_beastSp_init_811E26C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_beastSp_init_811E26C){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_battleObject_beastSp_init_811E26C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 leftover; } call_sprite_setSubEntryPaletteBank_800304A_result_battleObject_beastSp_init_811E26C;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_battleObject_beastSp_init_811E26C call_sprite_setSubEntryPaletteBank_800304A_battleObject_beastSp_init_811E26C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_battleObject_beastSp_init_811E26C){ R2 };
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_battleObject_beastSp_init_811E26C(u32 r0, BattleObject *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_battleObject_beastSp_init_811E26C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 leftover_a, leftover_b; } call_sprite_setPriority_8002E14_result_battleObject_beastSp_init_811E26C;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_battleObject_beastSp_init_811E26C call_sprite_setPriority_8002E14_battleObject_beastSp_init_811E26C(u32 r0, BattleObject *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_battleObject_beastSp_init_811E26C){ R1, R2 };
}

typedef struct { u32 leftover; } call_sprite_setPalette_result_battleObject_beastSp_init_811E26C;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result_battleObject_beastSp_init_811E26C call_sprite_setPalette_battleObject_beastSp_init_811E26C(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result_battleObject_beastSp_init_811E26C){ R3 };
}

typedef struct { u32 leftover_a, leftover_b, object; } call_battleObject_beastSp_update_811E2B4_result;
/* register form: generated wrapper: battleObject_beastSp_update_811E2B4 has no typed C interface yet */
static inline call_battleObject_beastSp_update_811E2B4_result call_battleObject_beastSp_update_811E2B4(BattleObject *r5, u32 r6) {
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    GUEST_CALL(battleObject_beastSp_update_811E2B4);
    return (call_battleObject_beastSp_update_811E2B4_result){ R2, R3, R5 };
}

/* loc_8002774(a, b) -> void: no typed wrapper and no macro for this label,
 * so call it through its code address (the bl target, 0x08002774 in the disassembly). */
void call_loc_8002774(u32 a, u32 b) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = a;
    R1 = b;
    GUEST_CALL_ADDR(0x8002774);
}

/* Sets up the Beast Out / Cross Fusion player sprite object: sets its flags, copies the
 * animation id, loads the animation data, configures shadow, palette, priority and record
 * fields, then runs the first frame update. Returns the object address the update leaves.
 * object_addr: the battle object, loader_arg: passed through to loc_8002774,
 * owner: passed to the update. */
static u32 init_beastSp(BattleObject *object_addr, u32 loader_arg, u32 owner) {
    BattleObject *sprite_object = object_addr;   /* loading the animation data hands the object back */
    u8 anim;

    object_addr->Flags = (OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20);
    call_loc_8002774(0x33, loader_arg);

    anim = object_addr->Param1;
    object_addr->Param2 = anim;
    call_sprite_setAnimation_battleObject_beastSp_init_811E26C(anim, (u32)(uintptr_t)sprite_object);
    sprite_object = G(BattleObject, call_sprite_loadAnimationData_battleObject_beastSp_init_811E26C((u32)(uintptr_t)sprite_object).object);
    call_sprite_noShadow_battleObject_beastSp_init_811E26C((u32)(uintptr_t)sprite_object);
    call_sprite_setSubEntryPaletteBank_800304A_battleObject_beastSp_init_811E26C(0xB, (u32)(uintptr_t)sprite_object);
    call_slotList_storeHalfwordAndClearField_800306C_battleObject_beastSp_init_811E26C(0x290, sprite_object);
    call_sprite_setSubRecordFieldA_8003060_battleObject_beastSp_init_811E26C(0, (u32)(uintptr_t)sprite_object);
    call_sprite_setPriority_8002E14_battleObject_beastSp_init_811E26C(0, sprite_object);
    call_sprite_setPalette_battleObject_beastSp_init_811E26C(0, (u32)(uintptr_t)sprite_object);
    sprite_object->CurState = CUR_STATE_UPDATE;
    return call_battleObject_beastSp_update_811E2B4(sprite_object, owner).object;
}

Next battleObject_beastSp_init_811E26C(void) {
    R5 = init_beastSp(G(BattleObject, R5), R1, R6);
    RETURN_TO_CALLER();
}

/* ── battleObject_beastSp_update_811E2B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6; } call_battle_getScenarioEffectStateField_81421D0_result;
/* register form: generated wrapper: battle_getScenarioEffectStateField_81421D0 has no typed C interface yet */
static inline call_battle_getScenarioEffectStateField_81421D0_result call_battle_getScenarioEffectStateField_81421D0(void) {
    GUEST_CALL(battle_getScenarioEffectStateField_81421D0);
    return (call_battle_getScenarioEffectStateField_81421D0_result){ R0, R4, R5, R6 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_beastSp_update_811E2B4(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 r3, r4, r5; } call_sprite_loadAnimationData_result_battleObject_beastSp_update_811E2B4;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_beastSp_update_811E2B4 call_sprite_loadAnimationData_battleObject_beastSp_update_811E2B4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_beastSp_update_811E2B4){ R3, R4, R5 };
}

typedef struct { u32 r2; bool z, n; } call_cutscene_checkOriginalCutsceneScriptPos_8036F70_result;
/* register form: generated wrapper: cutscene_checkOriginalCutsceneScriptPos_8036F70 has no typed C interface yet */
static inline call_cutscene_checkOriginalCutsceneScriptPos_8036F70_result call_cutscene_checkOriginalCutsceneScriptPos_8036F70(u32 r0) {
    R0 = r0;
    GUEST_CALL(cutscene_checkOriginalCutsceneScriptPos_8036F70);
    return (call_cutscene_checkOriginalCutsceneScriptPos_8036F70_result){ R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r3; } call_sprite_setCoordinates_result_battleObject_beastSp_update_811E2B4;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_battleObject_beastSp_update_811E2B4 call_sprite_setCoordinates_battleObject_beastSp_update_811E2B4(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_battleObject_beastSp_update_811E2B4){ R3 };
}

typedef struct { u32 r5; } call_battleObject_updateSpriteUnk0x2cFromScenarioFlags_811E314_result;
/* register form: generated wrapper: battleObject_updateSpriteUnk0x2cFromScenarioFlags_811E314 has no typed C interface yet */
static inline call_battleObject_updateSpriteUnk0x2cFromScenarioFlags_811E314_result call_battleObject_updateSpriteUnk0x2cFromScenarioFlags_811E314(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(battleObject_updateSpriteUnk0x2cFromScenarioFlags_811E314);
    return (call_battleObject_updateSpriteUnk0x2cFromScenarioFlags_811E314_result){ R5 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_battleObject_beastSp_update_811E2B4;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battleObject_beastSp_update_811E2B4 call_sprite_update_battleObject_beastSp_update_811E2B4(BattleObject *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battleObject_beastSp_update_811E2B4){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battleObject_beastSp_update_811E2B4 (0x0811E2B4): refresh the beast sprite of a battle object.
 * obj:   the battle object record (r5)
 * owner: the record it belongs to (r6); owner[0xD] selects bit 1 of obj[0]
 * Sets that bit while owner[0xD] is zero and clears it otherwise. If obj[4] is nonzero,
 * the animation index comes from the scenario effect state + 1. When that differs from
 * obj[5], it is stored and the animation is reloaded. Then the sprite is placed (shifted
 * left and down while the cutscene script is not at its original position) and updated. */
static void beast_sp_update(BattleObject *obj, Rec_beast_sp_update_owner *owner) {
    /* Bit 1 of the flags byte follows owner[0xD]. */
    u8 flags = obj->Flags;
    if (owner->unk_0D == 0)
        flags |= 2;
    else
        flags &= ~2u;
    obj->Flags = flags;

    /* Advance the animation when the scenario effect state says it changed. */
    if (obj->Param1 != 0) {
        call_battle_getScenarioEffectStateField_81421D0_result scenario =
            call_battle_getScenarioEffectStateField_81421D0();
        u32 anim = scenario.r0 + 1;
        obj = G(BattleObject, scenario.r5);
        if (anim != obj->Param2) {
            obj->Param2 = anim;
            call_sprite_setAnimation_battleObject_beastSp_update_811E2B4(anim, ((ObjectHeader *)obj));
            obj = G(BattleObject, call_sprite_loadAnimationData_battleObject_beastSp_update_811E2B4((u32)(uintptr_t)obj).r5);
        }
    }

    /* Default position; shifted if the cutscene script is not at its original position. */
    call_cutscene_checkOriginalCutsceneScriptPos_8036F70_result onScript =
        call_cutscene_checkOriginalCutsceneScriptPos_8036F70(A_dword_8089128);
    u32 x = 0xDC;
    u32 y = 0x24;
    if (!onScript.z) {
        x -= 0x14;
        y += 8;
    }

    call_sprite_setCoordinates_battleObject_beastSp_update_811E2B4(x, y, (u32)(uintptr_t)obj);
    obj = G(BattleObject, call_battleObject_updateSpriteUnk0x2cFromScenarioFlags_811E314(obj).r5);
    call_sprite_update_battleObject_beastSp_update_811E2B4(obj);
}

Next battleObject_beastSp_update_811E2B4(void) {
    beast_sp_update(G(BattleObject, R5), G(Rec_beast_sp_update_owner, R6));
    RETURN_TO_CALLER();
}

/* ── battle_scenarioEffectClearScaleStep_811E30C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_byte_and_make_unscalable(u8 *ptr);
/* generated wrapper: sprite_clearScaleAndMakeUnscalable_80468E0 calls its typed function clear_byte_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleAndMakeUnscalable_80468E0_battle_scenarioEffectClearScaleStep_811E30C(u32 ptr) {
    clear_byte_and_make_unscalable(G(u8, ptr));
}

/* Forwards the scenario effect's sprite to the helper that clears its scale and makes it
 * unscalable. The callee leaves its results in the registers and flags, so nothing is
 * written here. */
static void scenario_effect_clear_scale_step(ObjectHeader *sprite) {
    call_sprite_clearScaleAndMakeUnscalable_80468E0_battle_scenarioEffectClearScaleStep_811E30C((uintptr_t)sprite);
}

/* battle_scenarioEffectClearScaleStep_811E30C: r5 = sprite; returns to the caller. */
Next battle_scenarioEffectClearScaleStep_811E30C(void) {
    scenario_effect_clear_scale_step(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_updateSpriteUnk0x2cFromScenarioFlags_811E314 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6, r7; } call_battle_checkScenarioEffectActive_8142190_result;
/* register form: generated wrapper: battle_checkScenarioEffectActive_8142190 has no typed C interface yet */
static inline call_battle_checkScenarioEffectActive_8142190_result call_battle_checkScenarioEffectActive_8142190(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_checkScenarioEffectActive_8142190);
    return (call_battle_checkScenarioEffectActive_8142190_result){ R0, R4, R5, R6, R7 };
}

SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
/* generated wrapper: sprite_setUnk0x2c calls its typed function store_script_param directly (C values, no guest registers) */
static inline void call_sprite_setUnk0x2c_battleObject_updateSpriteUnk0x2cFromScenarioFlags_811E314(u32 script_param, ObjectHeader *header) {
    store_script_param(header, script_param);
}

/* Result of clearing scenario-effect bits: the new flag mask, and the sprite register as the
 * last callee left it (the original passes r5 on to sprite_setUnk0x2c after the calls). */
typedef struct {
    u32 flags;
    BattleObject *sprite;
} scenario_flags_state;

/* Logical shift right by the low byte of `amount`; shifts of 32 or more give 0. */
static u32 lsr_by_low_byte(u32 value, u32 amount) {
    u32 shift = amount & 0xFF;
    return shift >= 32 ? 0 : value >> shift;
}

/* Checks scenario effect `effect`. Its result selects the bit (bit_base >> result) that is
 * cleared from the sprite flag mask. */
static scenario_flags_state clear_effect_bit(scenario_flags_state state, u32 effect, u32 bit_base) {
    call_battle_checkScenarioEffectActive_8142190_result check =
        call_battle_checkScenarioEffectActive_8142190(effect);
    state.flags &= ~lsr_by_low_byte(bit_base, check.r0);
    state.sprite = G(BattleObject, check.r5);
    return state;
}

/* Starts from the full mask 0x0FFFFFFF, clears one bit per scenario effect, and applies the
 * result to the sprite. */
static void update_sprite_unk_0x2c_from_scenario_flags(BattleObject *sprite) {
    scenario_flags_state state = { 0x0FFFFFFF, sprite };
    state = clear_effect_bit(state, 0, 1u << 27);
    state = clear_effect_bit(state, 1, 1u << 20);
    state = clear_effect_bit(state, 2, 1u << 13);
    state = clear_effect_bit(state, 3, 1u << 6);
    call_sprite_setUnk0x2c_battleObject_updateSpriteUnk0x2cFromScenarioFlags_811E314(state.flags, ((ObjectHeader *)state.sprite));
}

/* 0811E314: inputs r5 (sprite); no outputs. */
Next battleObject_updateSpriteUnk0x2cFromScenarioFlags_811E314(void) {
    update_sprite_unk_0x2c_from_scenario_flags(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchCurStateAction_811E360 ── */
/* Call the guest handler at `target` (a Thumb address from the table, bit 0 set).
 * The original passes the target in r0 and branches with lr set to the return point.
 * The handler reads the battle object from r5, which this call leaves untouched. */
static void call_state_handler(u32 target, u32 state) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = target;
    R1 = state;
    R6 = A_eScenarioEffectState2000780;     /* the handlers find their state through r6 */
    GUEST_CALL_ADDR(target);
}

/* Look up the handler for the object's current state and run it.
 * The state is a byte at offset 8. It is used directly as a byte offset into a
 * table of 32-bit handler addresses, so each entry is 4 bytes apart. */
static void dispatch_cur_state_action(Rec_dispatch_cur_state_action_battleObject *battleObject) {
    u8 state = battleObject->unk_08;
    u32 handler = off_811E374[state / sizeof(*off_811E374)];
    call_state_handler(handler, state);
}

/* battleObject_dispatchCurStateAction_811E360: takes the battle object in r5.
 * Outputs (r2 r3 r5 r10 r11) are whatever the handler leaves behind. */
Next battleObject_dispatchCurStateAction_811E360(void) {
    dispatch_cur_state_action(G(Rec_dispatch_cur_state_action_battleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_initCutsceneSprite_811E384 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scratch, object, owner; } call_initGuiSprite_8002770_result_battleObject_initCutsceneSprite_811E384;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_battleObject_initCutsceneSprite_811E384 call_initGuiSprite_8002770_battleObject_initCutsceneSprite_811E384(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_battleObject_initCutsceneSprite_811E384){ R4, R5, R6 };
}

void set_sprite_animation_sprite_setAnimation(ObjectHeader *object, u8 animationIndex);
/* generated wrapper: sprite_setAnimation calls its typed function set_sprite_animation_sprite_setAnimation directly (C values, no guest registers) */
static inline void call_sprite_setAnimation_battleObject_initCutsceneSprite_811E384(u32 animationIndex, ObjectHeader *object) {
    set_sprite_animation_sprite_setAnimation(object, (u8)animationIndex);
}

typedef struct { u32 scratch_a, scratch_b, object; } call_sprite_loadAnimationData_result_battleObject_initCutsceneSprite_811E384;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_initCutsceneSprite_811E384 call_sprite_loadAnimationData_battleObject_initCutsceneSprite_811E384(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_initCutsceneSprite_811E384){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_battleObject_initCutsceneSprite_811E384(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 scratch; } call_sprite_setSubEntryPaletteBank_800304A_result_battleObject_initCutsceneSprite_811E384;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_battleObject_initCutsceneSprite_811E384 call_sprite_setSubEntryPaletteBank_800304A_battleObject_initCutsceneSprite_811E384(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_battleObject_initCutsceneSprite_811E384){ R2 };
}

void slot_store_halfword_and_clear_field(u16 value, u32 slot);
/* generated wrapper: slotList_storeHalfwordAndClearField_800306C calls its typed function slot_store_halfword_and_clear_field directly (C values, no guest registers) */
static inline void call_slotList_storeHalfwordAndClearField_800306C_battleObject_initCutsceneSprite_811E384(u32 value, u32 slot) {
    slot_store_halfword_and_clear_field((u16)value, slot);
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_battleObject_initCutsceneSprite_811E384(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 scratch_a, scratch_b; } call_sprite_setPriority_8002E14_result_battleObject_initCutsceneSprite_811E384;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_battleObject_initCutsceneSprite_811E384 call_sprite_setPriority_8002E14_battleObject_initCutsceneSprite_811E384(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_battleObject_initCutsceneSprite_811E384){ R1, R2 };
}

typedef struct { u32 scratch; } call_sprite_setPalette_result_battleObject_initCutsceneSprite_811E384;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result_battleObject_initCutsceneSprite_811E384 call_sprite_setPalette_battleObject_initCutsceneSprite_811E384(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result_battleObject_initCutsceneSprite_811E384){ R3 };
}

typedef struct { u32 scratch_a, scratch_b, object; } call_battleObject_setCoordsFromCutsceneScript_811E3CC_result;
/* register form: generated wrapper: battleObject_setCoordsFromCutsceneScript_811E3CC has no typed C interface yet */
static inline call_battleObject_setCoordsFromCutsceneScript_811E3CC_result call_battleObject_setCoordsFromCutsceneScript_811E3CC(u32 r5, u32 r6) {
    R5 = r5;
    R6 = r6;
    GUEST_CALL(battleObject_setCoordsFromCutsceneScript_811E3CC);
    return (call_battleObject_setCoordsFromCutsceneScript_811E3CC_result){ R2, R3, R5 };
}

/* Initialize the cutscene sprite for a battle object: set its type byte,
 * load the sprite, its animation and palette, then place it from the cutscene
 * script. Returns the object address as the placement step leaves it. */
static u32 init_cutscene_sprite(u32 sprite_param, BattleObject *object, u32 owner) {
    object->Flags = (OBJECT_FLAG_ACTIVE | OBJECT_FLAG_VISIBLE | OBJECT_FLAG_UNK_20);

    /* Load GUI sprite 0x36; the object and owner it hands back are used from here on. */
    call_initGuiSprite_8002770_result_battleObject_initCutsceneSprite_811E384 gui = call_initGuiSprite_8002770_battleObject_initCutsceneSprite_811E384(0x36, sprite_param, (u32)(uintptr_t)object);
    object = G(BattleObject, gui.object);
    owner = gui.owner;

    call_sprite_setAnimation_battleObject_initCutsceneSprite_811E384(0, ((ObjectHeader *)object));

    call_sprite_loadAnimationData_result_battleObject_initCutsceneSprite_811E384 anim = call_sprite_loadAnimationData_battleObject_initCutsceneSprite_811E384((u32)(uintptr_t)object);
    object = G(BattleObject, anim.object);

    call_sprite_noShadow_battleObject_initCutsceneSprite_811E384((u32)(uintptr_t)object);
    call_sprite_setSubEntryPaletteBank_800304A_battleObject_initCutsceneSprite_811E384(10, (u32)(uintptr_t)object);
    call_slotList_storeHalfwordAndClearField_800306C_battleObject_initCutsceneSprite_811E384(0x280, (u32)(uintptr_t)object);
    call_sprite_setSubRecordFieldA_8003060_battleObject_initCutsceneSprite_811E384(0, (u32)(uintptr_t)object);
    call_sprite_setPriority_8002E14_battleObject_initCutsceneSprite_811E384(0, (u32)(uintptr_t)object);
    call_sprite_setPalette_battleObject_initCutsceneSprite_811E384(0, (u32)(uintptr_t)object);

    object->CurState = CUR_STATE_UPDATE;

    /* Set the sprite's coordinates from the active cutscene script. */
    call_battleObject_setCoordsFromCutsceneScript_811E3CC_result placed = call_battleObject_setCoordsFromCutsceneScript_811E3CC((u32)(uintptr_t)object, owner);
    return placed.object;
}

Next battleObject_initCutsceneSprite_811E384(void) {
    R5 = init_cutscene_sprite(R1, G(BattleObject, R5), R6);
    RETURN_TO_CALLER();
}

/* ── battleObject_setCoordsFromCutsceneScript_811E3CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6; } call_battle_getScenarioEffectStateField_81421D0_result_battleObject_setCoordsFromCutsceneScript_811E3CC;
/* register form: generated wrapper: battle_getScenarioEffectStateField_81421D0 has no typed C interface yet */
static inline call_battle_getScenarioEffectStateField_81421D0_result_battleObject_setCoordsFromCutsceneScript_811E3CC call_battle_getScenarioEffectStateField_81421D0_battleObject_setCoordsFromCutsceneScript_811E3CC(void) {
    GUEST_CALL(battle_getScenarioEffectStateField_81421D0);
    return (call_battle_getScenarioEffectStateField_81421D0_result_battleObject_setCoordsFromCutsceneScript_811E3CC){ R0, R4, R5, R6 };
}

typedef struct { u32 r2; bool z, n; } call_cutscene_checkOriginalCutsceneScriptPos_8036F70_result_battleObject_setCoordsFromCutsceneScript_811E3CC;
/* register form: generated wrapper: cutscene_checkOriginalCutsceneScriptPos_8036F70 has no typed C interface yet */
static inline call_cutscene_checkOriginalCutsceneScriptPos_8036F70_result_battleObject_setCoordsFromCutsceneScript_811E3CC call_cutscene_checkOriginalCutsceneScriptPos_8036F70_battleObject_setCoordsFromCutsceneScript_811E3CC(u32 r0) {
    R0 = r0;
    GUEST_CALL(cutscene_checkOriginalCutsceneScriptPos_8036F70);
    return (call_cutscene_checkOriginalCutsceneScriptPos_8036F70_result_battleObject_setCoordsFromCutsceneScript_811E3CC){ R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline void call_sprite_setCoordinates_battleObject_setCoordsFromCutsceneScript_811E3CC(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_battleObject_setCoordsFromCutsceneScript_811E3CC;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_battleObject_setCoordsFromCutsceneScript_811E3CC call_sprite_update_battleObject_setCoordsFromCutsceneScript_811E3CC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_battleObject_setCoordsFromCutsceneScript_811E3CC){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Battle object flags byte: bit 1 is set when the owner's byte at +0xD is zero. */
#define OBJ_FLAG_FLIPPED 0x02

/* Sprite placement. Y = row * 0x10 + 0xC; when the cutscene position check fails, shift X and Y. */
#define SPRITE_BASE_X 0xDC
#define SPRITE_ROW_HEIGHT 0x10
#define SPRITE_BASE_Y 0xC
#define SPRITE_ALT_X_SHIFT 0x14
#define SPRITE_ALT_Y_SHIFT 8

/* Place a battle object's sprite from its cutscene script position. */
static void set_object_coords_from_cutscene(u8 *object, Rec_set_object_coords_from_cutscene_owner *owner) {
    /* Set bit 1 of the object's flags when the owner's flag byte is zero, clear it otherwise. */
    u8 flags = *object;
    if (owner->unk_0D == 0)
        flags |= OBJ_FLAG_FLIPPED;
    else
        flags &= ~OBJ_FLAG_FLIPPED;
    *object = flags;

    /* The row comes from the scenario effect state. The sprite calls use the r5 that call returns. */
    call_battle_getScenarioEffectStateField_81421D0_result_battleObject_setCoordsFromCutsceneScript_811E3CC effect =
        call_battle_getScenarioEffectStateField_81421D0_battleObject_setCoordsFromCutsceneScript_811E3CC();
    BattleObject *spriteObj = G(BattleObject, effect.r5);
    u32 x = SPRITE_BASE_X;
    u32 y = effect.r0 * SPRITE_ROW_HEIGHT + SPRITE_BASE_Y;

    /* Nudge the sprite when the cutscene script position check fails. */
    call_cutscene_checkOriginalCutsceneScriptPos_8036F70_result_battleObject_setCoordsFromCutsceneScript_811E3CC scriptPos =
        call_cutscene_checkOriginalCutsceneScriptPos_8036F70_battleObject_setCoordsFromCutsceneScript_811E3CC(A_dword_8089128);
    if (!scriptPos.z) {
        x -= SPRITE_ALT_X_SHIFT;
        y += SPRITE_ALT_Y_SHIFT;
    }

    call_sprite_setCoordinates_battleObject_setCoordsFromCutsceneScript_811E3CC(x, y, (u32)(uintptr_t)spriteObj);
    call_sprite_update_battleObject_setCoordsFromCutsceneScript_811E3CC((u32)(uintptr_t)spriteObj);
}

Next battleObject_setCoordsFromCutsceneScript_811E3CC(void) {
    set_object_coords_from_cutscene(G(u8, R5), G(Rec_set_object_coords_from_cutscene_owner, R6));
    RETURN_TO_CALLER();
}

/* ── sprite_clearScenarioEffectScale ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_byte_and_make_unscalable(u8 *ptr);
/* generated wrapper: sprite_clearScaleAndMakeUnscalable_80468E0 calls its typed function clear_byte_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleAndMakeUnscalable_80468E0_sprite_clearScenarioEffectScale(u32 ptr) {
    clear_byte_and_make_unscalable(G(u8, ptr));
}

/* sprite_clearScenarioEffectScale: 0811E40C-0811E418
 * Forwards the sprite (in r5) to sprite_clearScaleAndMakeUnscalable_80468E0.
 * The callee's results (r0-r7 and flags) stay in the guest registers, so nothing is returned here. */
static void clear_scenario_effect_scale(ObjectHeader *sprite) {
    call_sprite_clearScaleAndMakeUnscalable_80468E0_sprite_clearScenarioEffectScale((uintptr_t)sprite);
}

/* sprite_clearScenarioEffectScale(r5 = sprite) -> r0-r7, flags as left by the callee */
Next sprite_clearScenarioEffectScale(void) {
    clear_scenario_effect_scale(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── object_dispatchModeHandler ── */
/* object_dispatchModeHandler: 0811E418-0811E438 THUMB, bn6f asm32.s:35335
 *
 * Calls the handler for the object's current mode. The mode is a byte at
 * object+8, used directly as a byte offset into a table of Thumb handler
 * addresses. The index is not scaled, so only mode 0 reads a whole entry
 * aligned to the table start. The original's push/pop is replaced by saving
 * and restoring the return address around the call. */

#define OBJECT_MODE_OFFSET 8

/* mov lr, pc; bx r0: call the guest code at `address` (Thumb address, bit 0 set),
 * with the address in r0. */
static void call_mode_handler(u32 address) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = address;
    GUEST_CALL_ADDR(address);
}

/* The same call, with the mode in r1 as well, as this dispatcher's handlers receive it. */
static void call_mode_handler_with_mode(u32 address, u32 mode) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = address;
    R1 = mode;
    GUEST_CALL_ADDR(address);
}

/* Look up the handler for the object's mode and run it on the same object. */
static void run_object_mode_handler(Rec_run_object_mode_handler_object *object) {
    u32 mode = object->unk_08;
    u32 handler = off_811E42C[mode / sizeof(*off_811E42C)];
    call_mode_handler_with_mode(handler, mode);
}

Next object_dispatchModeHandler(void) {
    /* The original pushes LR and pops it as the return address, so keep the entry LR. */
    u32 return_addr = LR;
    run_object_mode_handler(G(Rec_run_object_mode_handler_object, R5));
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── object_initSpriteObjA1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6; } call_initGuiSprite_8002770_result_object_initSpriteObjA1;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_object_initSpriteObjA1 call_initGuiSprite_8002770_object_initSpriteObjA1(u32 r0, u32 r1, BattleObject *r5) {
    R0 = r0;
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_object_initSpriteObjA1){ R4, R5, R6 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_object_initSpriteObjA1(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_object_initSpriteObjA1;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_initSpriteObjA1 call_sprite_loadAnimationData_object_initSpriteObjA1(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_initSpriteObjA1){ R2, R4, R5 };
}

typedef struct { u32 r1; } call_sprite_noShadow_result_object_initSpriteObjA1;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_object_initSpriteObjA1 call_sprite_noShadow_object_initSpriteObjA1(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_object_initSpriteObjA1){ R1 };
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_object_initSpriteObjA1(u32 r0, BattleObject *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_object_initSpriteObjA1;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_object_initSpriteObjA1 call_sprite_setSubEntryPaletteBank_800304A_object_initSpriteObjA1(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_object_initSpriteObjA1){ R2 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_object_initSpriteObjA1(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_object_initSpriteObjA1(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline void call_sprite_setPriority_8002E14_object_initSpriteObjA1(u32 r0, BattleObject *r5) {
    R0 = r0;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_setPriority_8002E14);
}

void randomize_lane_spawn_pos(BattleObject *object);
/* generated wrapper: object_randomizeLaneSpawnPos calls its typed function randomize_lane_spawn_pos directly (C values, no guest registers) */
static inline void call_object_randomizeLaneSpawnPos(BattleObject *object) {
    randomize_lane_spawn_pos(object);
}

void object_setRandomStateByte_typed(BattleObject *object);
/* generated wrapper: object_setRandomStateByte calls its typed function object_setRandomStateByte_typed directly (C values, no guest registers) */
static inline void call_object_setRandomStateByte(BattleObject *object) {
    object_setRandomStateByte_typed(object);
}

void update_sprite_obj_a1(ObjectHeader *obj);
/* generated wrapper: object_updateSpriteObjA1 calls its typed function update_sprite_obj_a1 directly (C values, no guest registers) */
static inline void call_object_updateSpriteObjA1(ObjectHeader *obj) {
    update_sprite_obj_a1(obj);
}

/* Set up a sprite object A1: write its type byte, configure its sprite
 * (animation, shadow, palette, priority), randomise its lane and state,
 * store its display fields, then refresh the sprite. r1 is passed through
 * to initGuiSprite unchanged. The final refresh call leaves its result in
 * the guest registers, which is what the original returns. */
static void init_sprite_obj_a1(u32 r1, BattleObject *object) {
    object->Flags = 0x23;                                    /* object type */
    call_initGuiSprite_8002770_object_initSpriteObjA1(0xA1, r1, object);
    call_sprite_setAnimation_object_initSpriteObjA1(1, (u32)(uintptr_t)object);
    call_sprite_loadAnimationData_object_initSpriteObjA1((u32)(uintptr_t)object);
    call_sprite_noShadow_object_initSpriteObjA1((u32)(uintptr_t)object);
    call_slotList_storeHalfwordAndClearField_800306C_object_initSpriteObjA1(0x280, object);  /* literal-pool word 0x280 */
    call_sprite_setSubEntryPaletteBank_800304A_object_initSpriteObjA1(0xC, (u32)(uintptr_t)object);
    call_sprite_setPalette_object_initSpriteObjA1(0, (u32)(uintptr_t)object);
    call_sprite_setSubRecordFieldA_8003060_object_initSpriteObjA1(0, (u32)(uintptr_t)object);
    call_sprite_setPriority_8002E14_object_initSpriteObjA1(2, object);
    call_object_randomizeLaneSpawnPos(object);
    call_object_setRandomStateByte(object);
    object->CurState = 4;
    object->CurAction = 1;
    call_object_updateSpriteObjA1((ObjectHeader *)object);                /* last call: its registers and flags are the result */
}

/* object_initSpriteObjA1: r1 = pass-through argument, r5 = object pointer */
Next object_initSpriteObjA1(void) {
    init_sprite_obj_a1(R1, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_updateSpriteObjA1 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void object_step_color_fade_in(ObjectHeader *object);
/* generated wrapper: object_stepColorFadeIn calls its typed function object_step_color_fade_in directly (C values, no guest registers) */
static inline void call_object_stepColorFadeIn_object_updateSpriteObjA1(ObjectHeader *object) {
    object_step_color_fade_in(object);
}

typedef struct { u32 r7; } call_object_randomizeLaneSpawnPos_result_object_updateSpriteObjA1;
/* register form: generated wrapper: object_randomizeLaneSpawnPos has no typed C interface yet */
static inline call_object_randomizeLaneSpawnPos_result_object_updateSpriteObjA1 call_object_randomizeLaneSpawnPos_object_updateSpriteObjA1(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_randomizeLaneSpawnPos);
    return (call_object_randomizeLaneSpawnPos_result_object_updateSpriteObjA1){ R7 };
}

void object_setRandomStateByte_typed(BattleObject *object);
/* generated wrapper: object_setRandomStateByte calls its typed function object_setRandomStateByte_typed directly (C values, no guest registers) */
static inline void call_object_setRandomStateByte_object_updateSpriteObjA1(u32 object) {
    object_setRandomStateByte_typed(G(BattleObject, object));
}

/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline void call_sprite_setCoordinates_object_updateSpriteObjA1(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_object_updateSpriteObjA1;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_object_updateSpriteObjA1 call_sprite_update_object_updateSpriteObjA1(ObjectHeader *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_object_updateSpriteObjA1){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_updateSpriteObjA1 (0811E490): per-frame update for a falling sprite object.
 * Object fields used (offsets from the object pointer):
 *   +0x07 u8  countdown frames (mode 1)
 *   +0x08 u8  set to 8 when a fading object reaches the floor
 *   +0x09 u8  mode: 1 = countdown, 2 = fading out, otherwise falling
 *   +0x0C s32 16.16 height, decreased by the fall speed each frame
 *   +0x0E u16 screen X
 *   +0x12 u16 screen Y
 *   +0x14 s32 16.16 fall speed, increased by 0x8000 each frame
 *   +0x1C u16 fade timer, cleared when fade-out starts
 */
#define SPRITE_A1_COUNTDOWN     0x07
#define SPRITE_A1_LANDED_STATE  0x08
#define SPRITE_A1_MODE          0x09
#define SPRITE_A1_FALL_HEIGHT   0x0C
#define SPRITE_A1_X             0x0E
#define SPRITE_A1_Y             0x12
#define SPRITE_A1_FALL_SPEED    0x14
#define SPRITE_A1_FADE_TIMER    0x1C

#define SPRITE_A1_MODE_COUNTDOWN  1
#define SPRITE_A1_MODE_FADE_OUT   2

#define FADE_OUT_FRAME_THRESHOLD  0x10   /* global byte_2011E42 must reach this */
#define FALL_SPEED_STEP           0x8000 /* 16.16 fixed point, +0.5 px per frame */
/* The literal at byte_811E504 is bytes 58 FF FF FF, i.e. the s32 value -168,
 * not +0x58. The height is compared against this signed value. */
#define FALL_FLOOR_HEIGHT         ((s32)0xFFFFFF58)

void update_sprite_obj_a1(ObjectHeader *obj) {
    bool update_coords = true;

    /* Late in the stage, start fading this object out. */
    if ((u32)byte_2011E42 >= FADE_OUT_FRAME_THRESHOLD) {
        if (LD8((u32)(uintptr_t)obj + SPRITE_A1_MODE) != SPRITE_A1_MODE_FADE_OUT) {
            ST8((u32)(uintptr_t)obj + SPRITE_A1_MODE, SPRITE_A1_MODE_FADE_OUT);
            ST16((u32)(uintptr_t)obj + SPRITE_A1_FADE_TIMER, 0);
        }
        call_object_stepColorFadeIn_object_updateSpriteObjA1(obj);
    }

    if (LD8((u32)(uintptr_t)obj + SPRITE_A1_MODE) == SPRITE_A1_MODE_COUNTDOWN) {
        /* Countdown mode: tick the timer; when it runs out, go back to idle. */
        u8 remaining = (u8)(LD8((u32)(uintptr_t)obj + SPRITE_A1_COUNTDOWN) - 1);
        ST8((u32)(uintptr_t)obj + SPRITE_A1_COUNTDOWN, remaining);
        if (remaining == 0)
            ST8((u32)(uintptr_t)obj + SPRITE_A1_MODE, 0);
    } else {
        /* Falling: accelerate, then move the height down by the speed. */
        u32 speed = LD32((u32)(uintptr_t)obj + SPRITE_A1_FALL_SPEED) + FALL_SPEED_STEP;
        ST32((u32)(uintptr_t)obj + SPRITE_A1_FALL_SPEED, speed);

        u32 height = LD32((u32)(uintptr_t)obj + SPRITE_A1_FALL_HEIGHT) - speed;
        ST32((u32)(uintptr_t)obj + SPRITE_A1_FALL_HEIGHT, height);

        if (((s32)height >> 16) < FALL_FLOOR_HEIGHT) {
            if (LD8((u32)(uintptr_t)obj + SPRITE_A1_MODE) == SPRITE_A1_MODE_FADE_OUT) {
                /* A fading object that lands is marked and skips the position update. */
                ST8((u32)(uintptr_t)obj + SPRITE_A1_LANDED_STATE, 8);
                update_coords = false;
            } else {
                /* Otherwise pick a new lane position and advance the state. */
                call_object_randomizeLaneSpawnPos_object_updateSpriteObjA1((u32)(uintptr_t)obj);
                call_object_setRandomStateByte_object_updateSpriteObjA1((u32)(uintptr_t)obj);
                ST8((u32)(uintptr_t)obj + SPRITE_A1_MODE, (u8)(LD8((u32)(uintptr_t)obj + SPRITE_A1_MODE) + 1));
            }
        }
    }

    if (update_coords)
        call_sprite_setCoordinates_object_updateSpriteObjA1(LD16((u32)(uintptr_t)obj + SPRITE_A1_X), LD16((u32)(uintptr_t)obj + SPRITE_A1_Y), (u32)(uintptr_t)obj);

    /* sprite_update is the last flag-setting call, so N/Z/C/V and r0-r4 come from it,
     * as in the original. */
    call_sprite_update_object_updateSpriteObjA1(obj);
}

/* object_updateSpriteObjA1: r5 = object -> (no results; flags and r0-r4 from sprite_update) */
Next object_updateSpriteObjA1(void) {
    update_sprite_obj_a1(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── object_stepColorFadeInAndUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void object_step_color_fade_in(ObjectHeader *object);
/* generated wrapper: object_stepColorFadeIn calls its typed function object_step_color_fade_in directly (C values, no guest registers) */
static inline void call_object_stepColorFadeIn(ObjectHeader *object) {
    object_step_color_fade_in(object);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_object_stepColorFadeInAndUpdate;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_object_stepColorFadeInAndUpdate call_sprite_update_object_stepColorFadeInAndUpdate(ObjectHeader *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_object_stepColorFadeInAndUpdate){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_stepColorFadeInAndUpdate: step the object's colour fade-in, then update its sprite.
 * Input: object (r5). The results in r0-r4, r5, and the flags are those left by sprite_update,
 * and the callee's wrapper already sets them, so nothing is returned here. */
static void step_color_fade_in_and_update(ObjectHeader *object) {
    call_object_stepColorFadeIn(object);
    (void)call_sprite_update_object_stepColorFadeInAndUpdate(object);
}

/* object_stepColorFadeInAndUpdate: r5 = object; returns through lr as the original does. */
Next object_stepColorFadeInAndUpdate(void) {
    step_color_fade_in_and_update(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── object_randomizeLaneSpawnPos ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_GetRNG(void) {
    return advance_rng_GetRNG().result;
}

SpriteBlock set_sprite_coordinates(u32 x, u32 y, BattleObject *sprite);
/* generated wrapper: sprite_setCoordinates calls its typed function set_sprite_coordinates directly (C values, no guest registers) */
static inline void call_sprite_setCoordinates_object_randomizeLaneSpawnPos(u32 x, u32 y, BattleObject *sprite) {
    set_sprite_coordinates(x, y, sprite);
}

/* Places a newly spawned object at a random X position within its lane.
 * The lane index is byte 3 of the object. The position is lane * 32, plus a
 * random offset in 0..31, plus 16. Sets fixed values at +0xE and +0x14. */
void randomize_lane_spawn_pos(BattleObject *object) {
    u32 random_offset = call_GetRNG() & 0x1F;
    u8 lane = object->ListIndex;
    u16 spawn_pos = (u16)(lane * 0x20 + random_offset + 0x10);

    ST16((u32)(uintptr_t)object + 0xE, 0x15E);
    object->PanelXY = spawn_pos;
    call_sprite_setCoordinates_object_randomizeLaneSpawnPos(0x15E, spawn_pos, object);
    ST32((u32)(uintptr_t)object + 0x14, 0x180000);
}

/* object_randomizeLaneSpawnPos: 0811E51C-0811E548 THUMB, bn6f asm32.s:35479
 * inputs: r5 | outputs: r7 (left by the GetRNG call) | preserved: r7 */
Next object_randomizeLaneSpawnPos(void) {
    randomize_lane_spawn_pos(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_setRandomStateByte ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RngStep advance_rng_GetRNG(void);
/* generated wrapper: GetRNG calls its typed function advance_rng_GetRNG directly (C values, no guest registers) */
static inline u32 call_GetRNG_object_setRandomStateByte(void) {
    return advance_rng_GetRNG().result;
}

/* Store a random 6-bit value at object+7. Seeds the object's random state byte. */
void object_setRandomStateByte_typed(BattleObject *object) {
    u32 rng = call_GetRNG_object_setRandomStateByte();
    object->Param4 = (u8)(rng & 0x3F);
}

/* object_setRandomStateByte: r5 = object -> (no results) */
Next object_setRandomStateByte(void) {
    object_setRandomStateByte_typed(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_stepColorFadeIn ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_color_shader(u32 color_shader, ObjectHeader *header);
/* generated wrapper: sprite_setColorShader calls its typed function set_color_shader directly (C values, no guest registers) */
static inline void call_sprite_setColorShader_object_stepColorFadeIn(u32 color_shader, ObjectHeader *header) {
    set_color_shader(color_shader, header);
}

/* object+0x1C holds the fade step (0..0x1F). Each frame the object's color is
 * set from the step (the same value packed into three 5-bit channels, plus the
 * 0x8000 flag), then the step advances until it reaches 0x20. */
#define OBJ_FADE_STEP_OFFSET 0x1C
#define FADE_STEP_COUNT      0x20
#define COLOR_SHADER_FLAG    0x8000

void object_step_color_fade_in(ObjectHeader *object) {
    u32 step = LD16((u32)(uintptr_t)object + OBJ_FADE_STEP_OFFSET);
    u32 color = step | (step << 5) | (step << 10) | COLOR_SHADER_FLAG;
    call_sprite_setColorShader_object_stepColorFadeIn(color, object);

    /* Re-read the step after the shader call, then advance it unless it is done. */
    step = LD16((u32)(uintptr_t)object + OBJ_FADE_STEP_OFFSET) + 1;
    if ((s32)step < FADE_STEP_COUNT)
        ST16((u32)(uintptr_t)object + OBJ_FADE_STEP_OFFSET, step);
}

/* object_stepColorFadeIn(r5 = object) */
Next object_stepColorFadeIn(void) {
    object_step_color_fade_in(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchGuiSpriteSubstate_811E57C ── */
static void call_gui_sprite_handler(u32 handler, u32 substate) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = substate;
    GUEST_CALL_ADDR(handler);
}

static void dispatch_gui_sprite_substate(BattleObject *obj) {
    /* The substate is a byte offset into the handler table. */
    u8 substate = obj->CurState;
    /* GUI sprite handler table (three entries) */
    u32 handler = off_811E590[substate / sizeof(*off_811E590)];
    call_gui_sprite_handler(handler, substate);
}

Next battleObject_dispatchGuiSpriteSubstate_811E57C(void) {
    dispatch_gui_sprite_substate(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── initGuiTopRightSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6; } call_initGuiSprite_8002770_result_initGuiTopRightSprite;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_initGuiTopRightSprite call_initGuiSprite_8002770_initGuiTopRightSprite(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_initGuiTopRightSprite){ R4, R5, R6 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_initGuiTopRightSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_initGuiTopRightSprite;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_initGuiTopRightSprite call_sprite_loadAnimationData_initGuiTopRightSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_initGuiTopRightSprite){ R2, R4, R5 };
}

typedef struct { u32 r1; } call_sprite_noShadow_result_initGuiTopRightSprite;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_initGuiTopRightSprite call_sprite_noShadow_initGuiTopRightSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_initGuiTopRightSprite){ R1 };
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_initGuiTopRightSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_initGuiTopRightSprite;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_initGuiTopRightSprite call_sprite_setSubEntryPaletteBank_800304A_initGuiTopRightSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_initGuiTopRightSprite){ R2 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_initGuiTopRightSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_initGuiTopRightSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 r2; } call_sprite_setPriority_8002E14_result_initGuiTopRightSprite;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_initGuiTopRightSprite call_sprite_setPriority_8002E14_initGuiTopRightSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_initGuiTopRightSprite){ R2 };
}

typedef struct { u32 r3; } call_sprite_setCoordinates_result_initGuiTopRightSprite;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_initGuiTopRightSprite call_sprite_setCoordinates_initGuiTopRightSprite(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_initGuiTopRightSprite){ R3 };
}

typedef struct { u32 r2, r3, r5; } call_gui_tickTopRightSprite_811E5EC_result;
/* register form: generated wrapper: gui_tickTopRightSprite_811E5EC has no typed C interface yet */
static inline call_gui_tickTopRightSprite_811E5EC_result call_gui_tickTopRightSprite_811E5EC(u32 r5) {
    R5 = r5;
    GUEST_CALL(gui_tickTopRightSprite_811E5EC);
    return (call_gui_tickTopRightSprite_811E5EC_result){ R2, R3, R5 };
}

static void init_gui_top_right_sprite(u32 initArg, BattleObject *sprite) {
    sprite->Flags = 0x23;
    sprite = G(BattleObject, call_initGuiSprite_8002770_initGuiTopRightSprite(0x3A, initArg, (u32)(uintptr_t)sprite).r5);

    /* Load the initial animation without a shadow. */
    call_sprite_setAnimation_initGuiTopRightSprite(0, (u32)(uintptr_t)sprite);
    sprite = G(BattleObject, call_sprite_loadAnimationData_initGuiTopRightSprite((u32)(uintptr_t)sprite).r5);
    call_sprite_noShadow_initGuiTopRightSprite((u32)(uintptr_t)sprite);

    /* Set up the sprite's graphics, palette and display priority. */
    call_slotList_storeHalfwordAndClearField_800306C_initGuiTopRightSprite(0x280, (u32)(uintptr_t)sprite);
    call_sprite_setSubEntryPaletteBank_800304A_initGuiTopRightSprite(10, (u32)(uintptr_t)sprite);
    call_sprite_setPalette_initGuiTopRightSprite(0, (u32)(uintptr_t)sprite);
    call_sprite_setSubRecordFieldA_8003060_initGuiTopRightSprite(0, (u32)(uintptr_t)sprite);
    call_sprite_setPriority_8002E14_initGuiTopRightSprite(0, (u32)(uintptr_t)sprite);
    call_sprite_setCoordinates_initGuiTopRightSprite(216, 14, (u32)(uintptr_t)sprite);

    /* Enter the active state and run the first update. */
    sprite->CurState = 4;
    call_gui_tickTopRightSprite_811E5EC((u32)(uintptr_t)sprite);
}

Next initGuiTopRightSprite(void) {
    init_gui_top_right_sprite(R1, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── gui_tickTopRightSprite_811E5EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 spriteState; } call_sub_811E600_result;
/* register form: generated wrapper: sub_811E600 has no typed C interface yet */
static inline call_sub_811E600_result call_sub_811E600(u32 spriteState) {
    R5 = spriteState;
    GUEST_CALL(sub_811E600);
    return (call_sub_811E600_result){ R5 };
}

typedef struct {
    u32 result0, result1, result2, result3, result4, spriteState;
    bool isZero, isNegative, carry, overflow;
} call_sprite_update_result_gui_tickTopRightSprite_811E5EC;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_gui_tickTopRightSprite_811E5EC call_sprite_update_gui_tickTopRightSprite_811E5EC(u32 spriteState) {
    R5 = spriteState;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_gui_tickTopRightSprite_811E5EC){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Advance the top-right GUI sprite: refresh its flag mask, then run the
 * sprite update. Returns the sprite state that sprite_update leaves behind. */
u32 tick_top_right_sprite(u32 spriteState) {
    spriteState = call_sub_811E600(spriteState).spriteState;
    return call_sprite_update_gui_tickTopRightSprite_811E5EC(spriteState).spriteState;
}

/* gui_tickTopRightSprite_811E5EC(r5 = sprite state) -> r5 */
Next gui_tickTopRightSprite_811E5EC(void) {
    R5 = tick_top_right_sprite(R5);
    RETURN_TO_CALLER();
}

/* ── battleObject_makeGuiSpriteUnscalable_811E5F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_byte_and_make_unscalable(u8 *ptr);
/* generated wrapper: sprite_clearScaleAndMakeUnscalable_80468E0 calls its typed function clear_byte_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleAndMakeUnscalable_80468E0(u32 ptr) {
    clear_byte_and_make_unscalable(G(u8, ptr));
}

/* Make a GUI sprite unscalable: clears its scale. The callee's results and flags
 * are left in place for the caller, so nothing is returned here. */
static void make_gui_sprite_unscalable(ObjectHeader *sprite) {
    call_sprite_clearScaleAndMakeUnscalable_80468E0((uintptr_t)sprite);
}

/* battleObject_makeGuiSpriteUnscalable_811E5F8(r5 = sprite) -> returns to lr */
Next battleObject_makeGuiSpriteUnscalable_811E5F8(void) {
    make_gui_sprite_unscalable(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── sub_811E600 ── */
/* Bit width of a guest word: a shift by this many or more leaves nothing. */
#define WORD_BIT_COUNT 32

/* Top bit of the sprite event-flag mask; it is shifted down by the count of set flags. */
#define SPRITE_MASK_TOP_BIT 0x20000000u

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 set_count, aux_value; ObjectHeader *sprite_target; u32 flag_mask; } call_e_countSetEventFlags_result;
/* register form: generated wrapper: e_countSetEventFlags has no typed C interface yet */
static inline call_e_countSetEventFlags_result call_e_countSetEventFlags(void) {
    GUEST_CALL(e_countSetEventFlags);
    return (call_e_countSetEventFlags_result){ R0, R1, G(ObjectHeader, R5), R7 };
}

SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
/* generated wrapper: sprite_setUnk0x2c calls its typed function store_script_param directly (C values, no guest registers) */
static inline void call_sprite_setUnk0x2c_sub_811E600(u32 script_param, ObjectHeader *header) {
    store_script_param(header, script_param);
}

/* lsr by register: the shift is the low byte of amount; a shift of a full word or more gives 0 */
static u32 lsr_by_register(u32 value, u32 amount) {
    amount &= 0xFF;
    if (amount >= WORD_BIT_COUNT)
        return 0;
    return value >> amount;
}

/* Clear one event-flag bit in the sprite mask and pass the result to the sprite.
 * The caller's argument is returned unchanged (the original pops it at the end). */
static u32 clear_event_flag_bit_and_update(u32 caller_arg) {
    call_e_countSetEventFlags_result events = call_e_countSetEventFlags();

    /* bit = the top mask bit shifted right by the count of set flags */
    u32 bit = lsr_by_register(SPRITE_MASK_TOP_BIT, events.set_count);

    /* Clear that bit in the flag mask the callee returned */
    u32 mask = events.flag_mask & ~bit;

    /* The sprite receives the callee's sprite target */
    call_sprite_setUnk0x2c_sub_811E600(mask, events.sprite_target);
    return caller_arg;
}

/* sub_811E600(r5 = caller's r5) -> r5 (unchanged) */
Next sub_811E600(void) {
    /* register form: the original loads r7 = 0x3FF00000 before the bl, and the callee's
     * r7 result depends on it. The generated wrapper takes no r7 parameter, so set guest
     * r7 before the call and restore the caller's r7 afterwards (r7 is preserved). */
    u32 caller_r7 = R7;
    R7 = 0x3FF00000;
    R5 = clear_event_flag_bit_and_update(R5);
    R7 = caller_r7;
    RETURN_TO_CALLER();
}

/* ── battleObject_dispatchSpriteInitByMode_811E61C ── */
/* Table of sprite-init handlers, indexed by byte offset (not scaled) from the table base. */
#define SPRITE_HANDLER_TABLE A_off_811E630

/* Call a handler through its code address. The handler gets r0 = target, r1 = index
 * and r5 = object, and leaves its registers as it leaves them. The guest call clobbers
 * LR, so it is saved here and restored afterwards, because the final return uses it.
 * register form: the guest call clobbers LR, which must be restored for the return. */
static void call_handler_entry(u32 target, u32 index, u32 object) {
    u32 return_addr = LR;
    R0 = target;
    R1 = index;
    R5 = object;
    GUEST_CALL_ADDR(target);
    LR = return_addr;
}

/* Look up the handler for this object's selector byte (at offset 8) and run it. */
static void run_object_handler(Rec_run_object_handler_object *object) {
    u32 index = object->unk_08;
    u32 target = LD32(SPRITE_HANDLER_TABLE + index);
    call_handler_entry(target, index, (uintptr_t)object);
}

/* battleObject_dispatchSpriteInitByMode_811E61C: r5 = object -> returns after running its handler.
 * Only the handler's own outputs (r2 r3 r5 r11) remain; r10 stays A_eToolkit. */
Next battleObject_dispatchSpriteInitByMode_811E61C(void) {
    run_object_handler(G(Rec_run_object_handler_object, R5));
    RETURN_TO_CALLER();
}

/* ── object_initSpriteType23 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6; } call_initGuiSprite_8002770_result_object_initSpriteType23;
/* register form: generated wrapper: initGuiSprite_8002770 has no typed C interface yet */
static inline call_initGuiSprite_8002770_result_object_initSpriteType23 call_initGuiSprite_8002770_object_initSpriteType23(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(initGuiSprite_8002770);
    return (call_initGuiSprite_8002770_result_object_initSpriteType23){ R4, R5, R6 };
}

/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_object_initSpriteType23(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_object_initSpriteType23;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_initSpriteType23 call_sprite_loadAnimationData_object_initSpriteType23(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_initSpriteType23){ R2, R4, R5 };
}

typedef struct { u32 r1; } call_sprite_noShadow_result_object_initSpriteType23;
/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline call_sprite_noShadow_result_object_initSpriteType23 call_sprite_noShadow_object_initSpriteType23(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
    return (call_sprite_noShadow_result_object_initSpriteType23){ R1 };
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_object_initSpriteType23(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_object_initSpriteType23;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_object_initSpriteType23 call_sprite_setSubEntryPaletteBank_800304A_object_initSpriteType23(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_object_initSpriteType23){ R2 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_object_initSpriteType23(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_object_initSpriteType23(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 r2; } call_sprite_setPriority_8002E14_result_object_initSpriteType23;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_object_initSpriteType23 call_sprite_setPriority_8002E14_object_initSpriteType23(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_object_initSpriteType23){ R2 };
}

typedef struct { u32 r3; } call_sprite_setCoordinates_result_object_initSpriteType23;
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline call_sprite_setCoordinates_result_object_initSpriteType23 call_sprite_setCoordinates_object_initSpriteType23(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
    return (call_sprite_setCoordinates_result_object_initSpriteType23){ R3 };
}

typedef struct { u32 r2, r3, r5; } call_object_initSpriteType23Tail_result;
/* register form: generated wrapper: object_initSpriteType23Tail has no typed C interface yet */
static inline call_object_initSpriteType23Tail_result call_object_initSpriteType23Tail(u32 r5) {
    R5 = r5;
    GUEST_CALL(object_initSpriteType23Tail);
    return (call_object_initSpriteType23Tail_result){ R2, R3, R5 };
}

/* Object type id stored in the object's first byte. */
#define OBJECT_TYPE_SPRITE23        0x23
/* Halfword passed to the slot list (literal from the original's pool). */
#define SPRITE23_SLOT_HALFWORD      0x2A8
/* Sprite palette bank index. */
#define SPRITE23_PALETTE_BANK       0x0B
/* Screen position of the sprite. */
#define SPRITE23_X                  0xDC
#define SPRITE23_Y                  0x2C
/* Initial GUI sprite id passed to initGuiSprite. */
#define SPRITE23_GUI_ID             0x39

/* Set up a type-23 object: type id, GUI sprite, animation, palette, priority,
 * position, then hand off to the tail setup. Callees may return an updated
 * object pointer, so the local is refreshed after those calls. */
static void init_sprite_type23(u32 gui_arg, BattleObject *object) {
    object->Flags = OBJECT_TYPE_SPRITE23;

    object = G(BattleObject, call_initGuiSprite_8002770_object_initSpriteType23(SPRITE23_GUI_ID, gui_arg, (u32)(uintptr_t)object).r5);
    call_sprite_setAnimation_object_initSpriteType23(0, (u32)(uintptr_t)object);
    object = G(BattleObject, call_sprite_loadAnimationData_object_initSpriteType23((u32)(uintptr_t)object).r5);
    call_sprite_noShadow_object_initSpriteType23((u32)(uintptr_t)object);
    call_slotList_storeHalfwordAndClearField_800306C_object_initSpriteType23(SPRITE23_SLOT_HALFWORD, (u32)(uintptr_t)object);
    call_sprite_setSubEntryPaletteBank_800304A_object_initSpriteType23(SPRITE23_PALETTE_BANK, (u32)(uintptr_t)object);
    call_sprite_setPalette_object_initSpriteType23(0, (u32)(uintptr_t)object);
    call_sprite_setSubRecordFieldA_8003060_object_initSpriteType23(0, (u32)(uintptr_t)object);
    call_sprite_setPriority_8002E14_object_initSpriteType23(0, (u32)(uintptr_t)object);
    call_sprite_setCoordinates_object_initSpriteType23(SPRITE23_X, SPRITE23_Y, (u32)(uintptr_t)object);
    object->CurState = 4;
    call_object_initSpriteType23Tail((u32)(uintptr_t)object);
}

/* object_initSpriteType23(r1 = gui arg, r5 = object) */
Next object_initSpriteType23(void) {
    init_sprite_type23(R1, G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── object_initSpriteType23Tail ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 object_addr; } call_sprite_setMaskFromCrowLessonFlag_811E6A0_result;
/* register form: generated wrapper: sprite_setMaskFromCrowLessonFlag_811E6A0 has no typed C interface yet */
static inline call_sprite_setMaskFromCrowLessonFlag_811E6A0_result call_sprite_setMaskFromCrowLessonFlag_811E6A0(u32 object_addr) {
    R5 = object_addr;
    GUEST_CALL(sprite_setMaskFromCrowLessonFlag_811E6A0);
    return (call_sprite_setMaskFromCrowLessonFlag_811E6A0_result){ R5 };
}

typedef struct { u32 out0, out1, out2, out3, out4, object_addr; bool zero, negative, carry, overflow; } call_sprite_update_result_object_initSpriteType23Tail;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_object_initSpriteType23Tail call_sprite_update_object_initSpriteType23Tail(u32 object_addr) {
    R5 = object_addr;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_object_initSpriteType23Tail){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* object_initSpriteType23Tail: 0811E68C-0811E698
 * Calls sprite_setMaskFromCrowLessonFlag_811E6A0(object), then sprite_update(object).
 * Returns the object pointer that sprite_update leaves behind. The extra results
 * from sprite_update stay in the registers from the wrapper call. */
u32 init_sprite_type23_tail(u32 object_addr) {
    u32 masked_object = call_sprite_setMaskFromCrowLessonFlag_811E6A0(object_addr).object_addr;
    return call_sprite_update_object_initSpriteType23Tail(masked_object).object_addr;
}

/* object_initSpriteType23Tail(object, link register) -> object, plus sprite_update's extra results.
 * The calls overwrite the link register, so the entry value is saved first and
 * restored before returning, as the original's pop {pc} does. The link register
 * is a clobber, so writing it here is allowed. */
Next object_initSpriteType23Tail(void) {
    u32 return_addr = LR;
    R5 = init_sprite_type23_tail(R5);
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── sub_811E698 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_byte_and_make_unscalable(u8 *ptr);
/* generated wrapper: sprite_clearScaleAndMakeUnscalable_80468E0 calls its typed function clear_byte_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleAndMakeUnscalable_80468E0_sub_811E698(u32 ptr) {
    clear_byte_and_make_unscalable(G(u8, ptr));
}

/* sprite_clearScaleAndMakeUnscalable_80468E0 does the work. This function only
 * forwards the sprite argument to it; the callee's r0-r7 and flags are kept. */
static void forward_clear_scale_and_unscalable(ObjectHeader *sprite) {
    call_sprite_clearScaleAndMakeUnscalable_80468E0_sub_811E698((uintptr_t)sprite);
}

/* sub_811E698(r5 = sprite) -> r0-r7, flags (tail call to sprite_clearScaleAndMakeUnscalable_80468E0) */
Next sub_811E698(void) {
    u32 return_lr = LR;
    forward_clear_scale_and_unscalable(G(ObjectHeader, R5));
    LR = return_lr;
    RETURN_TO_CALLER();
}

/* ── sprite_setMaskFromCrowLessonFlag_811E6A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 lessonFlag; ObjectHeader *object; } call_ow_crowLessonFlagCheck_result;
/* register form: generated wrapper: ow_crowLessonFlagCheck has no typed C interface yet */
static inline call_ow_crowLessonFlagCheck_result call_ow_crowLessonFlagCheck(void) {
    GUEST_CALL(ow_crowLessonFlagCheck);
    return (call_ow_crowLessonFlagCheck_result){ R0, G(ObjectHeader, R5) };
}

SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
/* generated wrapper: sprite_setUnk0x2c calls its typed function store_script_param directly (C values, no guest registers) */
static inline void call_sprite_setUnk0x2c_sprite_setMaskFromCrowLessonFlag_811E6A0(u32 script_param, ObjectHeader *header) {
    store_script_param(header, script_param);
}

/* Look up the sprite mask byte for the crow lesson flag and pass it to
 * sprite_setUnk0x2c, shifted into the top byte. The object returned by the
 * lesson check is handed through unchanged, as the original does. */
static void set_mask_from_crow_lesson_flag(void) {
    call_ow_crowLessonFlagCheck_result lesson = call_ow_crowLessonFlagCheck();
    /* ROM table of sprite mask bytes indexed by the lesson flag */
    u8 spriteMask = byte_811E6B8[lesson.lessonFlag];
    call_sprite_setUnk0x2c_sprite_setMaskFromCrowLessonFlag_811E6A0(spriteMask << 24, lesson.object);
}

/* sprite_setMaskFromCrowLessonFlag_811E6A0: no inputs; the object register is
 * left as sprite_setUnk0x2c leaves it. */
Next sprite_setMaskFromCrowLessonFlag_811E6A0(void) {
    set_mask_from_crow_lesson_flag();
    RETURN_TO_CALLER();
}

/* ── e_dispatchByState ── */
/* Call the state handler at the given Thumb code address.
 * As at the original's bx r0, the handler address goes in r0, the state byte
 * in r1 and eStruct2001010 in r6.
 * The handler's own results are left in r2 r3 r5 r10 r11 for the caller. */
static void call_state_handler_e_dispatchByState(u32 handler, u32 state) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = state;
    R6 = A_eStruct2001010;
    GUEST_CALL_ADDR(handler);
}

/* Pick the handler for this object's state byte and call it.
 * The state is used as a raw byte offset into the handler table, not scaled
 * to word entries, exactly as the original does. */
static void dispatch_by_state(BattleObject *object) {
    u8 state = object->CurState;
    /* ROM table of state handler addresses, indexed by the raw state byte */
    u32 handler = off_811E6D4[state / sizeof(*off_811E6D4)];
    call_state_handler_e_dispatchByState(handler, state);
}

/* e_dispatchByState: dispatches on the object's state. Returns to the caller
 * through the handler, so the handler's results are the function's results. */
Next e_dispatchByState(void) {
    dispatch_by_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── initObjectSpriteType35 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_initObjectSpriteType35(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_initObjectSpriteType35;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_initObjectSpriteType35 call_sprite_loadAnimationData_initObjectSpriteType35(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_initObjectSpriteType35){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_initObjectSpriteType35(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_initObjectSpriteType35;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_initObjectSpriteType35 call_sprite_setSubEntryPaletteBank_800304A_initObjectSpriteType35(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_initObjectSpriteType35){ R2 };
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_initObjectSpriteType35(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_initObjectSpriteType35(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_initObjectSpriteType35;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_initObjectSpriteType35 call_sprite_setPriority_8002E14_initObjectSpriteType35(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_initObjectSpriteType35){ R1, R2 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_initObjectSpriteType35(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r2, r3, r5; } call_sprite_resetToCenter_result;
/* register form: generated wrapper: sprite_resetToCenter has no typed C interface yet */
static inline call_sprite_resetToCenter_result call_sprite_resetToCenter(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_resetToCenter);
    return (call_sprite_resetToCenter_result){ R2, R3, R5 };
}

typedef struct {
    u32 r2;
    u32 r3;
    u32 r5;
} SpriteInitResult;

/* register form: loc_8002774 has no generated wrapper, so call it by name with r0/r5 set */
static void call_loc_8002774_initObjectSpriteType35(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(loc_8002774);
}

/* Initialize an object sprite of type 0x23: set up animation, palette,
 * priority and no shadow, then recenter it. */
static SpriteInitResult init_object_sprite_type_35(u32 obj) {
    SpriteInitResult out;
    call_sprite_resetToCenter_result center;

    ST8(obj, 0x23);                                     /* object type */
    call_loc_8002774_initObjectSpriteType35(0x63, obj);
    call_sprite_setAnimation_initObjectSpriteType35(0, obj);
    call_sprite_loadAnimationData_initObjectSpriteType35(obj);
    call_sprite_noShadow_initObjectSpriteType35(obj);
    call_sprite_setSubEntryPaletteBank_800304A_initObjectSpriteType35(0xB, obj);
    call_slotList_storeHalfwordAndClearField_800306C_initObjectSpriteType35(0x1F0, obj);
    call_sprite_setSubRecordFieldA_8003060_initObjectSpriteType35(0, obj);
    call_sprite_setPriority_8002E14_initObjectSpriteType35(0, obj);
    call_sprite_setPalette_initObjectSpriteType35(0, obj);
    ST8(obj + 8, 4);
    center = call_sprite_resetToCenter(obj);

    out.r2 = center.r2;
    out.r3 = center.r3;
    out.r5 = center.r5;
    return out;
}

/* initObjectSpriteType35(r5 = object sprite) -> r2, r3, r5 */
Next initObjectSpriteType35(void) {
    SpriteInitResult res = init_object_sprite_type_35(R5);
    R2 = res.r2;
    R3 = res.r3;
    R5 = res.r5;
    RETURN_TO_CALLER();
}

/* ── sprite_resetToCenter ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline void call_sprite_setCoordinates_sprite_resetToCenter(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_sprite_resetToCenter;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sprite_resetToCenter call_sprite_update_sprite_resetToCenter(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sprite_resetToCenter){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Screen position a sprite is reset to (both axes). */
#define SPRITE_CENTER_X 0x78
#define SPRITE_CENTER_Y 0x78

/* Move the sprite to the centre position, then update it so the change takes effect.
 * `sprite` is the object pointer the sprite routines expect in r5. */
static void reset_sprite_to_center(BattleObject *sprite) {
    call_sprite_setCoordinates_sprite_resetToCenter(SPRITE_CENTER_X, SPRITE_CENTER_Y, (u32)(uintptr_t)sprite);
    call_sprite_update_sprite_resetToCenter((u32)(uintptr_t)sprite);
}

/* sprite_resetToCenter(r5 = sprite object); r2, r3 and r5 are left as sprite_update leaves them */
Next sprite_resetToCenter(void) {
    reset_sprite_to_center(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_clearScale ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_byte_and_make_unscalable(u8 *ptr);
/* generated wrapper: sprite_clearScaleAndMakeUnscalable_80468E0 calls its typed function clear_byte_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleAndMakeUnscalable_80468E0_sprite_clearScale(u32 ptr) {
    clear_byte_and_make_unscalable(G(u8, ptr));
}

/* sprite_clearScale (0811E73C): clear a sprite's scale by calling
 * sprite_clearScaleAndMakeUnscalable_80468E0. The original is a plain tail
 * call (push lr / bl / pop pc), so the callee's registers and flags are
 * returned as it leaves them. */
static void clear_sprite_scale(ObjectHeader *sprite) {
    call_sprite_clearScaleAndMakeUnscalable_80468E0_sprite_clearScale((uintptr_t)sprite);
}

/* sprite_clearScale(r5 = sprite) -> r0-r7, lr, nz c v as left by the callee */
Next sprite_clearScale(void) {
    clear_sprite_scale(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_buildGaugeTiles ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_sprite_buildGaugeTiles(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

LevelLookup lookup_level_threshold(void);
/* generated wrapper: sub_8144010 calls its typed function lookup_level_threshold directly (C values, no guest registers) */
static inline u32 call_sub_8144010(void) {
    return lookup_level_threshold().level;
}

GfxQueueResult queue_gfx_transfer_QueueWordAlignedGFXTransfer(u32 src, u32 dest, u32 size, u32 copy_type);
/* generated wrapper: QueueWordAlignedGFXTransfer calls its typed function queue_gfx_transfer_QueueWordAlignedGFXTransfer directly (C values, no guest registers) */
static inline void call_QueueWordAlignedGFXTransfer(u32 src, u32 dest, u32 size) {
    queue_gfx_transfer_QueueWordAlignedGFXTransfer(src, dest, size, 3);
}

enum {
    GAUGE_MASK_BITS = 32,       /* bits in one gauge word */
    GAUGE_PIXELS_PER_ROW = 8,   /* fill pixels covered by one full gauge row */
};

/* Mask with every bit set; shifting it right keeps the top bits of a partial row. */
static const u32 GAUGE_ALL_ONES_MASK = 0xFFFFFFFFu;

/* Keeps the top bits of a partial gauge row: 32 - 4*filled low bits are shifted
 * out, so a mask of ones is shifted right by that amount (0 once it reaches 32). */
static u32 gauge_partial_mask(s32 filled_pixels) {
    u32 shift = (GAUGE_MASK_BITS - (filled_pixels << 2)) & 0xFF;
    if (shift >= GAUGE_MASK_BITS)
        return 0;
    return GAUGE_ALL_ONES_MASK >> shift;
}

/* Rebuilds the 0x340-byte gauge tile buffer from the fill-pattern table and
 * queues it for VRAM. Returns saved_r5 unchanged: the original restores r5
 * from the stack, and the call to sub_8144010 may have changed it. */
static u32 build_gauge_tiles(u32 saved_r5) {
    enum {
        GAUGE_ROWS = 13,
        GAUGE_ROW_BYTES = 0x40,
        GAUGE_ROW_WORDS = GAUGE_ROW_BYTES / 4,
        GAUGE_WORDS_PER_ROW = 10,
        GAUGE_TILE_BYTES = 0x340,
        GAUGE_VRAM_DEST = 0x6014180,
    };

    u32 buffer = A_unk_2027000;
    call_ZeroFillByWord_sprite_buildGaugeTiles(buffer, GAUGE_TILE_BYTES);

    /* Pixels still to fill: once this drops below a full row, the last row is partial. */
    s32 remaining = call_sub_8144010();

    for (u32 row = 0; row < GAUGE_ROWS; row++) {
        u32 pattern = byte_811E7A0[row];

        if (remaining < GAUGE_PIXELS_PER_ROW) {
            pattern &= gauge_partial_mask(remaining);
            remaining = 0;
        } else {
            remaining -= GAUGE_PIXELS_PER_ROW;
        }

        for (u32 col = 0; col < GAUGE_WORDS_PER_ROW; col++)
            unk_2027000[row * GAUGE_ROW_WORDS + col] = pattern;
    }

    call_QueueWordAlignedGFXTransfer(buffer, GAUGE_VRAM_DEST, GAUGE_TILE_BYTES);
    return saved_r5;
}

/* sprite_buildGaugeTiles: r5 is the only output; the typed function returns it unchanged. */
Next sprite_buildGaugeTiles(void) {
    R5 = build_gauge_tiles(R5);
    RETURN_TO_CALLER();
}

/* ── sprite_dispatchUpdate ── */
/* sprite_dispatchUpdate: 0811E7D4-0811E7F8 THUMB.
 * Looks up a handler in off_811E7E8 by the byte at object+8 and calls it.
 * The handler gets r0 = its table entry, r1 = the index, r6 = eStruct2001010,
 * and r5 = the object. Whatever the handler leaves in r5/r2/r3/r10/r11 stays there. */

/* Calls the guest routine at `handler`, with r0 = handler, r1 = index, r6 = struct base. */
static void call_sprite_handler(u32 handler, u32 index, u32 struct_base) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = index;
    R6 = struct_base;
    GUEST_CALL_ADDR(handler);
}

static void dispatch_sprite_update(S2008450 *object) {
    /* The byte at +8 selects one of three handlers in the table. */
    u32 index = object->CurState;
    u32 handler = off_811E7E8[index / sizeof(*off_811E7E8)];
    call_sprite_handler(handler, index, A_eStruct2001010);
}

Next sprite_dispatchUpdate(void) {
    dispatch_sprite_update(G(S2008450, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_initType23CenteredSprite_811E7F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_battleObject_initType23CenteredSprite_811E7F8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_battleObject_initType23CenteredSprite_811E7F8;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_battleObject_initType23CenteredSprite_811E7F8 call_sprite_loadAnimationData_battleObject_initType23CenteredSprite_811E7F8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_battleObject_initType23CenteredSprite_811E7F8){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_battleObject_initType23CenteredSprite_811E7F8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_battleObject_initType23CenteredSprite_811E7F8;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_battleObject_initType23CenteredSprite_811E7F8 call_sprite_setSubEntryPaletteBank_800304A_battleObject_initType23CenteredSprite_811E7F8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_battleObject_initType23CenteredSprite_811E7F8){ R2 };
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_battleObject_initType23CenteredSprite_811E7F8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_battleObject_initType23CenteredSprite_811E7F8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_battleObject_initType23CenteredSprite_811E7F8;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_battleObject_initType23CenteredSprite_811E7F8 call_sprite_setPriority_8002E14_battleObject_initType23CenteredSprite_811E7F8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_battleObject_initType23CenteredSprite_811E7F8){ R1, R2 };
}

/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline void call_sprite_setPalette_battleObject_initType23CenteredSprite_811E7F8(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
}

typedef struct { u32 r2, r3, r5; } call_sprite_updateAtCenter_result;
/* register form: generated wrapper: sprite_updateAtCenter has no typed C interface yet */
static inline call_sprite_updateAtCenter_result call_sprite_updateAtCenter(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_updateAtCenter);
    return (call_sprite_updateAtCenter_result){ R2, R3, R5 };
}

/* loc_8002774 has no typed wrapper, so it is called through its code address
 * (register form: the typed wrappers cannot reach it). It takes a1 in r0 and
 * a2 in r1. The original preserves r4 and r6-r12 across the call, so save
 * them here and write them back afterwards. */
static void call_loc_8002774_battleObject_initType23CenteredSprite_811E7F8(u32 a1, u32 a2) {
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7, saved_r8 = R8;
    u32 saved_r9 = R9, saved_r10 = R10, saved_r11 = R11, saved_r12 = R12;

    R0 = a1;
    R1 = a2;
    GUEST_CALL_ADDR(0x08002775u);   /* loc_8002774, THUMB address (bit 0 set) */

    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    R9 = saved_r9;
    R10 = saved_r10;
    R11 = saved_r11;
    R12 = saved_r12;
}

/* Set up a type-23 battle object with a centred sprite: mark the object type,
 * pick the animation and palette, drop the shadow, then place the sprite at
 * the object's centre. The second argument is the caller's r1, passed through
 * to loc_8002774 unchanged. */
static void init_type23_centered_sprite(u32 obj, u32 second_arg) {
    ST8(obj, 0x23);                                  /* object type */
    call_loc_8002774_battleObject_initType23CenteredSprite_811E7F8(0x64, second_arg);
    call_sprite_setAnimation_battleObject_initType23CenteredSprite_811E7F8(0, obj);
    /* The callee returns r5 as it leaves it, so use that value from here on. */
    obj = call_sprite_loadAnimationData_battleObject_initType23CenteredSprite_811E7F8(obj).r5;
    call_sprite_noShadow_battleObject_initType23CenteredSprite_811E7F8(obj);
    call_sprite_setSubEntryPaletteBank_800304A_battleObject_initType23CenteredSprite_811E7F8(0xB, obj);
    call_slotList_storeHalfwordAndClearField_800306C_battleObject_initType23CenteredSprite_811E7F8(0x230, obj);
    call_sprite_setSubRecordFieldA_8003060_battleObject_initType23CenteredSprite_811E7F8(0, obj);
    call_sprite_setPriority_8002E14_battleObject_initType23CenteredSprite_811E7F8(0, obj);
    call_sprite_setPalette_battleObject_initType23CenteredSprite_811E7F8(0, obj);
    ST8(obj + 8, 4);                                 /* object flag */
    call_sprite_updateAtCenter(obj);                 /* leaves r2, r3, r5 for the caller */
}

/* battleObject_initType23CenteredSprite_811E7F8: r1, r5 in; r2, r3, r5 out (left by the callee). */
Next battleObject_initType23CenteredSprite_811E7F8(void) {
    init_type23_centered_sprite(R5, R1);
    RETURN_TO_CALLER();
}

/* ── sprite_updateAtCenter ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline void call_sprite_setCoordinates_sprite_updateAtCenter(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
}

typedef struct { u32 r0, r1, r2, r3, r4, r5; bool z, n, c, v; } call_sprite_update_result_sprite_updateAtCenter;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sprite_updateAtCenter call_sprite_update_sprite_updateAtCenter(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sprite_updateAtCenter){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define SPRITE_CENTER_X_sprite_updateAtCenter 0x78
#define SPRITE_CENTER_Y_sprite_updateAtCenter 0x78

/* Place the object's sprite at (120, 120) and run its sprite update.
 * `object` is the address of the object that owns the sprite (r5). */
static void update_sprite_at_center(BattleObject *object) {
    call_sprite_setCoordinates_sprite_updateAtCenter(SPRITE_CENTER_X_sprite_updateAtCenter, SPRITE_CENTER_Y_sprite_updateAtCenter, (u32)(uintptr_t)object);
    call_sprite_update_sprite_updateAtCenter((u32)(uintptr_t)object);
}

/* sprite_updateAtCenter(r5 = object) */
Next sprite_updateAtCenter(void) {
    update_sprite_at_center(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_clearScaleModeStep_811E850 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_byte_and_make_unscalable(u8 *ptr);
/* generated wrapper: sprite_clearScaleAndMakeUnscalable_80468E0 calls its typed function clear_byte_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleAndMakeUnscalable_80468E0_sprite_clearScaleModeStep_811E850(u32 ptr) {
    clear_byte_and_make_unscalable(G(u8, ptr));
}

/* Clears the scale mode of a sprite and makes it unscalable. Only the callee's
 * registers and flags are the result, so this just forwards the call. */
static void clear_sprite_scale_mode(ObjectHeader *sprite) {
    call_sprite_clearScaleAndMakeUnscalable_80468E0_sprite_clearScaleModeStep_811E850((uintptr_t)sprite);
}

/* sprite_clearScaleModeStep_811E850(r5 = sprite) -> r0..r7, nz, c, v, lr as the callee leaves them */
Next sprite_clearScaleModeStep_811E850(void) {
    clear_sprite_scale_mode(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── object_dispatchKind23Sprite65_811E858 ── */
/* Offset of the object's current-state byte: a byte index into the handler table (0, 4, 8). */
enum { SPRITE65_STATE_OFFSET = 8 };

/* register form: calls a state handler through its code address. The handler takes the
 * object in r5 (already there) and its work struct in r6; r0 and r1 hold the handler
 * address and state, as at the original call site. */
static void call_sprite65_handler(u32 handler, u32 state, u32 work) {
    R0 = handler;
    R1 = state;
    R6 = work;
    GUEST_CALL_ADDR(handler);
}

/* Per-frame update of kind 0x23 sprite object 0x65: run the handler for its current state
 * (init sprite, step and set position, or sprite_clearScaleModeStep_811E8D8). */
static void update_sprite65(Rec_update_sprite65_object *object) {
    u32 state = object->unk_08;
    u32 handler = off_811E86C[state / sizeof(*off_811E86C)];

    call_sprite65_handler(handler, state, A_eStruct2001010);
}

Next object_dispatchKind23Sprite65_811E858(void) {
    update_sprite65(G(Rec_update_sprite65_object, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_initObjectSprite ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_sprite_initObjectSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4; ObjectHeader *r5; } call_sprite_loadAnimationData_result_sprite_initObjectSprite;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_sprite_initObjectSprite call_sprite_loadAnimationData_sprite_initObjectSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_sprite_initObjectSprite){ R2, R4, G(ObjectHeader, R5) };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_sprite_initObjectSprite(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_sprite_initObjectSprite;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_sprite_initObjectSprite call_sprite_setSubEntryPaletteBank_800304A_sprite_initObjectSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_sprite_initObjectSprite){ R2 };
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_sprite_initObjectSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_sprite_initObjectSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_sprite_initObjectSprite;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_sprite_initObjectSprite call_sprite_setPriority_8002E14_sprite_initObjectSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_sprite_initObjectSprite){ R1, R2 };
}

typedef struct { u32 r3; bool c, v; } call_sprite_setPalette_result_sprite_initObjectSprite;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result_sprite_initObjectSprite call_sprite_setPalette_sprite_initObjectSprite(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result_sprite_initObjectSprite){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r5; } call_sprite_stepSetPos22462_result;
/* register form: generated wrapper: sprite_stepSetPos22462 has no typed C interface yet */
static inline call_sprite_stepSetPos22462_result call_sprite_stepSetPos22462(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_stepSetPos22462);
    return (call_sprite_stepSetPos22462_result){ R2, R3, R5 };
}

/* Calls loc_8002774(a1 = r0, a2 = r1). It has no generated wrapper, so it is entered
 * through a code address. The callee's register use is unknown, so r4-r12 are saved on
 * entry and written back after the call.
 * register form: a raw call through a code address; the callee's registers must be restored by hand. */
static void call_loc_8002774_sprite_initObjectSprite(u32 a1, u32 a2) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 saved_r8 = R8, saved_r9 = R9, saved_r10 = R10, saved_r11 = R11, saved_r12 = R12;

    R0 = a1;
    R1 = a2;
    GUEST_CALL_ADDR(0x8002774);

    R4 = saved_r4;   R5 = saved_r5;   R6 = saved_r6;   R7 = saved_r7;
    R8 = saved_r8;   R9 = saved_r9;   R10 = saved_r10; R11 = saved_r11;
    R12 = saved_r12;
}

/* Initialise a new object sprite at `sprite` (r5). `r1` is passed on to loc_8002774.
 * Returns the sprite pointer from the final call (its r5 output).
 * r2 and r3 are left by the final call. */
static u32 init_object_sprite(u32 r1, u32 sprite) {
    ST8(sprite, 0x23);
    call_loc_8002774_sprite_initObjectSprite(0x65, r1);

    call_sprite_setAnimation_sprite_initObjectSprite(0, sprite);
    /* The loader may update the sprite pointer, so later calls use the returned r5. */
    sprite = (u32)(uintptr_t)call_sprite_loadAnimationData_sprite_initObjectSprite(sprite).r5;
    call_sprite_noShadow_sprite_initObjectSprite(sprite);

    call_sprite_setSubEntryPaletteBank_800304A_sprite_initObjectSprite(0xF, sprite);
    call_slotList_storeHalfwordAndClearField_800306C_sprite_initObjectSprite(0x290, sprite);
    call_sprite_setSubRecordFieldA_8003060_sprite_initObjectSprite(0, sprite);
    call_sprite_setPriority_8002E14_sprite_initObjectSprite(0, sprite);
    call_sprite_setPalette_sprite_initObjectSprite(0, sprite);

    ST8(sprite + 8, 4);

    return call_sprite_stepSetPos22462(sprite).r5;
}

/* sprite_initObjectSprite: r1 r5 -> r2 r3 r5 */
Next sprite_initObjectSprite(void) {
    R5 = init_object_sprite(R1, R5);
    RETURN_TO_CALLER();
}

/* ── sprite_stepSetPos22462 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 object; } call_sound_applyBiasWithSpriteFade_result;
/* register form: generated wrapper: sound_applyBiasWithSpriteFade has no typed C interface yet */
static inline call_sound_applyBiasWithSpriteFade_result call_sound_applyBiasWithSpriteFade(u32 object) {
    R5 = object;
    GUEST_CALL(sound_applyBiasWithSpriteFade);
    return (call_sound_applyBiasWithSpriteFade_result){ R5 };
}

/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline void call_sprite_setCoordinates_sprite_stepSetPos22462(u32 x, u32 y, u32 object) {
    R0 = x;
    R1 = y;
    R5 = object;
    GUEST_CALL(sprite_setCoordinates);
}

typedef struct { u32 value0, value1, value2, value3, value4, object; bool z, n, c, v; } call_sprite_update_result_sprite_stepSetPos22462;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sprite_stepSetPos22462 call_sprite_update_sprite_stepSetPos22462(u32 object) {
    R5 = object;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sprite_stepSetPos22462){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Screen position the sprite is placed at on every step. */
#define SPRITE_22462_X 0xE0
#define SPRITE_22462_Y 0x3E

/* One step of the sprite: apply the sound bias with sprite fade, pin the sprite
 * to its fixed screen position, then advance its animation.
 * The callees' leftover results are not used here. */
static void step_sprite_at_fixed_position(u32 object) {
    u32 sprite_object = call_sound_applyBiasWithSpriteFade(object).object;

    call_sprite_setCoordinates_sprite_stepSetPos22462(SPRITE_22462_X, SPRITE_22462_Y, sprite_object);
    call_sprite_update_sprite_stepSetPos22462(sprite_object);
}

/* sprite_stepSetPos22462(r5 = object) -> r2, r3, r5 (as left by the callees) */
Next sprite_stepSetPos22462(void) {
    step_sprite_at_fixed_position(R5);
    RETURN_TO_CALLER();
}

/* ── sprite_clearScaleModeStep_811E8D8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_byte_and_make_unscalable(u8 *ptr);
/* generated wrapper: sprite_clearScaleAndMakeUnscalable_80468E0 calls its typed function clear_byte_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleAndMakeUnscalable_80468E0_sprite_clearScaleModeStep_811E8D8(u32 ptr) {
    clear_byte_and_make_unscalable(G(u8, ptr));
}

/* sprite_clearScaleModeStep_811E8D8: 0811E8D8-0811E8E0 THUMB, bn6f asm32.s:36043
 *
 * Clears the sprite's scale mode by delegating to sprite_clearScaleAndMakeUnscalable_80468E0.
 * The original does `push {lr}; bl ...; pop {pc}`. The pop returns to the caller's lr saved
 * at entry, while lr itself keeps the value the callee left. Registers and flags come from
 * the callee's wrapper call, so the adapter only passes r5 and returns to the saved address.
 */

/* Runs the clear and returns the caller's return address, which the original pops into PC. */
static u32 clear_scale_mode_step(ObjectHeader *r5, u32 caller_lr) {
    call_sprite_clearScaleAndMakeUnscalable_80468E0_sprite_clearScaleModeStep_811E8D8((u32)(uintptr_t)r5);
    return caller_lr;
}

/* r5 -> callee; the caller's lr is returned to the caller. */
Next sprite_clearScaleModeStep_811E8D8(void) {
    LR = clear_scale_mode_step(G(ObjectHeader, R5), LR);
    RETURN_TO_CALLER();
}

/* ── sound_applyBiasWithSpriteFade ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 countdownShare; ObjectHeader *object; } call_groundmanMinigame_getCountdownScaled40_8143F90_result_sound_applyBiasWithSpriteFade;
/* register form: generated wrapper: groundmanMinigame_getCountdownScaled40_8143F90 has no typed C interface yet */
static inline call_groundmanMinigame_getCountdownScaled40_8143F90_result_sound_applyBiasWithSpriteFade call_groundmanMinigame_getCountdownScaled40_8143F90_sound_applyBiasWithSpriteFade(void) {
    GUEST_CALL(groundmanMinigame_getCountdownScaled40_8143F90);
    return (call_groundmanMinigame_getCountdownScaled40_8143F90_result_sound_applyBiasWithSpriteFade){ R0, G(ObjectHeader, R5) };
}

SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
/* generated wrapper: sprite_setUnk0x2c calls its typed function store_script_param directly (C values, no guest registers) */
static inline void call_sprite_setUnk0x2c_sound_applyBiasWithSpriteFade(u32 script_param, ObjectHeader *header) {
    store_script_param(header, script_param);
}

enum {
    COUNTDOWN_UNITS_PER_FADE_STEP = 8   /* whole units of countdown (out of 40) sharing one table entry */
};

/* Pick the fade value for the time left in the Groundman minigame and apply it to
 * the current object's sprite. The countdown share is 16.16 fixed point, so only
 * its whole part selects the table entry, which is read as a 32-bit word. */
static void apply_sprite_fade_bias(void) {
    call_groundmanMinigame_getCountdownScaled40_8143F90_result_sound_applyBiasWithSpriteFade countdown =
        call_groundmanMinigame_getCountdownScaled40_8143F90_sound_applyBiasWithSpriteFade();

    u32 fadeStep = (countdown.countdownShare >> 16) / COUNTDOWN_UNITS_PER_FADE_STEP;
    u32 fadeValue = byte_811E8FC[fadeStep];   /* Fade value table has no typed declaration */

    call_sprite_setUnk0x2c_sound_applyBiasWithSpriteFade(fadeValue, countdown.object);
}

/* sound_applyBiasWithSpriteFade: no arguments, no results. r5 is left by the sprite call. */
Next sound_applyBiasWithSpriteFade(void) {
    apply_sprite_fade_bias();
    RETURN_TO_CALLER();
}

/* ── object_initKind23Variant ── */
/* object_initKind23Variant: 0811E914-0811E938 THUMB, bn6f asm32.s:35672 */

/* One-call helper: calls a variant handler through its code address.
 * Passes r0 = handler, r1 = variant index, r6 = eStruct2001010. */
void call_variant_handler(u32 handler, u32 variant, u32 struct_ptr) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = variant;
    R6 = struct_ptr;
    GUEST_CALL_ADDR(handler);
}

/* Pick the handler for the object's variant byte and run it.
 * The table is indexed by the raw byte, not scaled by the entry size. */
static void init_kind23_variant(BattleObject *object) {
    u32 variant = object->CurState;
    /* Variant handler table in ROM, indexed by the raw variant byte */
    u32 handler = off_811E928[variant / sizeof(*off_811E928)];
    call_variant_handler(handler, variant, A_eStruct2001010);
}

/* Thin adapter. The handler call overwrites LR, so save the caller's return
 * address first and restore it before returning (the original's pop {pc}). */
Next object_initKind23Variant(void) {
    u32 return_addr = LR;
    init_kind23_variant(G(BattleObject, R5));
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── object_initKind23Entity ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_object_initKind23Entity(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4, r5; } call_sprite_loadAnimationData_result_object_initKind23Entity;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_initKind23Entity call_sprite_loadAnimationData_object_initKind23Entity(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_initKind23Entity){ R2, R4, R5 };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_object_initKind23Entity(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_object_initKind23Entity;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_object_initKind23Entity call_sprite_setSubEntryPaletteBank_800304A_object_initKind23Entity(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_object_initKind23Entity){ R2 };
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_object_initKind23Entity(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_object_initKind23Entity(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_object_initKind23Entity;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_object_initKind23Entity call_sprite_setPriority_8002E14_object_initKind23Entity(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_object_initKind23Entity){ R1, R2 };
}

typedef struct { u32 r3; bool c, v; } call_sprite_setPalette_result_object_initKind23Entity;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result_object_initKind23Entity call_sprite_setPalette_object_initKind23Entity(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result_object_initKind23Entity){ R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3, r5; } call_groundmanMinigame_placeCountdownMarker_811E980_result;
/* register form: generated wrapper: groundmanMinigame_placeCountdownMarker_811E980 has no typed C interface yet */
static inline call_groundmanMinigame_placeCountdownMarker_811E980_result call_groundmanMinigame_placeCountdownMarker_811E980(u32 r5) {
    R5 = r5;
    GUEST_CALL(groundmanMinigame_placeCountdownMarker_811E980);
    return (call_groundmanMinigame_placeCountdownMarker_811E980_result){ R2, R3, R5 };
}

/* loc_8002774 has no generated wrapper, so call it through its code address.
 * The callee may clobber r4 and r6-r12, which the original preserves
 * (push/pop), so save them here and restore them after the call. */
static void call_loc_8002774_object_initKind23Entity(u32 a1, u32 a2) { /* register form: calls through a guest code address (noted by the tool) */
    u32 keep4 = R4, keep6 = R6, keep7 = R7, keep8 = R8, keep9 = R9;
    u32 keep10 = R10, keep11 = R11, keep12 = R12;

    R0 = a1;
    R1 = a2;
    GUEST_CALL_ADDR(0x08002774);   /* loc_8002774 */

    R4 = keep4;
    R6 = keep6;
    R7 = keep7;
    R8 = keep8;
    R9 = keep9;
    R10 = keep10;
    R11 = keep11;
    R12 = keep12;
}

/* Set up a kind-23 entity: tag it, load its sprite animation and palette
 * state, then place its countdown marker. The last callee leaves r2, r3 and
 * r5 as the original does, so nothing is returned here. */
static void init_kind23_entity(u32 entity, u32 a2) {
    ST8(entity, 0x23);                                          /* entity kind tag */
    call_loc_8002774_object_initKind23Entity(0x66, a2);
    call_sprite_setAnimation_object_initKind23Entity(0, entity);
    call_sprite_loadAnimationData_object_initKind23Entity(entity);
    call_sprite_noShadow_object_initKind23Entity(entity);
    call_sprite_setSubEntryPaletteBank_800304A_object_initKind23Entity(0xF, entity);
    call_slotList_storeHalfwordAndClearField_800306C_object_initKind23Entity(0x2A8, entity);
    call_sprite_setSubRecordFieldA_8003060_object_initKind23Entity(0, entity);
    call_sprite_setPriority_8002E14_object_initKind23Entity(0, entity);
    call_sprite_setPalette_object_initKind23Entity(0, entity);
    ST8(entity + 8, 4);                                         /* state field at +8 */
    call_groundmanMinigame_placeCountdownMarker_811E980(entity);
}

/* object_initKind23Entity(r1 = a2, r5 = entity) -> r2 r3 r5 (left by the last callee) */
Next object_initKind23Entity(void) {
    init_kind23_entity(R5, R1);
    RETURN_TO_CALLER();
}

/* ── groundmanMinigame_placeCountdownMarker_811E980 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scaled_countdown; BattleObject *marker_object; } call_groundmanMinigame_getCountdownScaled40_8143F90_result;
/* register form: generated wrapper: groundmanMinigame_getCountdownScaled40_8143F90 has no typed C interface yet */
static inline call_groundmanMinigame_getCountdownScaled40_8143F90_result call_groundmanMinigame_getCountdownScaled40_8143F90(void) {
    GUEST_CALL(groundmanMinigame_getCountdownScaled40_8143F90);
    return (call_groundmanMinigame_getCountdownScaled40_8143F90_result){ R0, G(BattleObject, R5) };
}

/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline void call_sprite_setCoordinates_groundmanMinigame_placeCountdownMarker_811E980(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
}

typedef struct { u32 ret_word0, ret_word1, ret_word2, ret_word3, ret_word4, ret_word5; bool zero, negative, carry, overflow; } call_sprite_update_result_groundmanMinigame_placeCountdownMarker_811E980;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_groundmanMinigame_placeCountdownMarker_811E980 call_sprite_update_groundmanMinigame_placeCountdownMarker_811E980(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_groundmanMinigame_placeCountdownMarker_811E980){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    COUNTDOWN_MARKER_X = 0xE0,      /* screen x of the marker */
    COUNTDOWN_MARKER_BASE_Y = 0x42, /* screen y when the scaled countdown is 0 */
};

/* Position the Groundman minigame's countdown marker and animate it.
 * The marker rises by the integer part (upper halfword) of the scaled countdown. */
static void place_countdown_marker(void) {
    /* the scaled countdown is 16.16 fixed point; the marker object is the sprite to move */
    call_groundmanMinigame_getCountdownScaled40_8143F90_result countdown =
        call_groundmanMinigame_getCountdownScaled40_8143F90();
    u32 rise = countdown.scaled_countdown >> 16;

    call_sprite_setCoordinates_groundmanMinigame_placeCountdownMarker_811E980(COUNTDOWN_MARKER_X, COUNTDOWN_MARKER_BASE_Y - rise, (u32)(uintptr_t)countdown.marker_object);
    call_sprite_update_groundmanMinigame_placeCountdownMarker_811E980((u32)(uintptr_t)countdown.marker_object);
}

/* groundmanMinigame_placeCountdownMarker_811E980(r10) -> r2, r3, r5 (as left by the callees) */
Next groundmanMinigame_placeCountdownMarker_811E980(void) {
    place_countdown_marker();
    RETURN_TO_CALLER();
}

/* ── sub_811E998 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_byte_and_make_unscalable(u8 *ptr);
/* generated wrapper: sprite_clearScaleAndMakeUnscalable_80468E0 calls its typed function clear_byte_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleAndMakeUnscalable_80468E0_sub_811E998(u32 ptr) {
    clear_byte_and_make_unscalable(G(u8, ptr));
}

/* Forwards to the sprite scale-clear routine. Its results (r0-r7 and the flags)
 * are exactly what the callee leaves behind, so nothing is rewritten here. */
static void sprite_forward_clear_scale(ObjectHeader *r5_arg) {
    call_sprite_clearScaleAndMakeUnscalable_80468E0_sub_811E998((uintptr_t)r5_arg);
}

/* sub_811E998(r5 = sprite, lr = return) -> whatever the callee leaves in r0-r7 and the flags */
Next sub_811E998(void) {
    sprite_forward_clear_scale(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── object_dispatchKind23Sprite67_811E9A0 ── */
/* Call a handler whose code address was read from the dispatch table.
 * The original's bx r0 passes the handler address in r0 and the table index
 * in r1, with r6 = eStruct2001010. Register form: the target is a run-time
 * table entry, so the call goes through GUEST_CALL_ADDR with the guest
 * registers set here. */
static void call_handler_at(u32 handler, u32 index) {
    R0 = handler;
    R1 = index;
    R6 = A_eStruct2001010;
    GUEST_CALL_ADDR(handler);
}

/* The byte at +8 of the object selects an entry of the handler table.
 * The index is a raw byte offset (ldr r0, [r0, r1]), not a word index. */
static void dispatch_object_kind23(Rec_dispatch_object_kind23_object *object) {
    u32 index = object->unk_08;
    u32 handler = off_811E9B4[index / sizeof(*off_811E9B4)];
    call_handler_at(handler, index);
}

/* object_dispatchKind23Sprite67_811E9A0 (0811E9A0): r5 = object.
 * The handler leaves its own results in r2 r3 r5 r10 r11. The original's
 * push {lr} / pop {pc} return to the caller, so the entry LR is saved
 * before the handler runs and restored for the return. */
Next object_dispatchKind23Sprite67_811E9A0(void) {
    u32 return_address = LR;
    dispatch_object_kind23(G(Rec_dispatch_object_kind23_object, R5));
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── object_initType23 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: sprite_setAnimation has no typed C interface yet */
static inline void call_sprite_setAnimation_object_initType23(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setAnimation);
}

typedef struct { u32 r2, r4; ObjectHeader *r5; } call_sprite_loadAnimationData_result_object_initType23;
/* register form: generated wrapper: sprite_loadAnimationData has no typed C interface yet */
static inline call_sprite_loadAnimationData_result_object_initType23 call_sprite_loadAnimationData_object_initType23(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_loadAnimationData);
    return (call_sprite_loadAnimationData_result_object_initType23){ R2, R4, G(ObjectHeader, R5) };
}

/* register form: generated wrapper: sprite_noShadow has no typed C interface yet */
static inline void call_sprite_noShadow_object_initType23(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_noShadow);
}

typedef struct { u32 r2; } call_sprite_setSubEntryPaletteBank_800304A_result_object_initType23;
/* register form: generated wrapper: sprite_setSubEntryPaletteBank_800304A has no typed C interface yet */
static inline call_sprite_setSubEntryPaletteBank_800304A_result_object_initType23 call_sprite_setSubEntryPaletteBank_800304A_object_initType23(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubEntryPaletteBank_800304A);
    return (call_sprite_setSubEntryPaletteBank_800304A_result_object_initType23){ R2 };
}

/* register form: generated wrapper: slotList_storeHalfwordAndClearField_800306C has no typed C interface yet */
static inline void call_slotList_storeHalfwordAndClearField_800306C_object_initType23(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(slotList_storeHalfwordAndClearField_800306C);
}

/* register form: generated wrapper: sprite_setSubRecordFieldA_8003060 has no typed C interface yet */
static inline void call_sprite_setSubRecordFieldA_8003060_object_initType23(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setSubRecordFieldA_8003060);
}

typedef struct { u32 r1, r2; } call_sprite_setPriority_8002E14_result_object_initType23;
/* register form: generated wrapper: sprite_setPriority_8002E14 has no typed C interface yet */
static inline call_sprite_setPriority_8002E14_result_object_initType23 call_sprite_setPriority_8002E14_object_initType23(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPriority_8002E14);
    return (call_sprite_setPriority_8002E14_result_object_initType23){ R1, R2 };
}

typedef struct { u32 r3; } call_sprite_setPalette_result_object_initType23;
/* register form: generated wrapper: sprite_setPalette has no typed C interface yet */
static inline call_sprite_setPalette_result_object_initType23 call_sprite_setPalette_object_initType23(u32 r0, u32 r5) {
    R0 = r0;
    R5 = r5;
    GUEST_CALL(sprite_setPalette);
    return (call_sprite_setPalette_result_object_initType23){ R3 };
}

typedef struct { u32 r2, r3, r5; } call_sprite_updateDigitMaskAtFixedPos_811EA0C_result;
/* register form: generated wrapper: sprite_updateDigitMaskAtFixedPos_811EA0C has no typed C interface yet */
static inline call_sprite_updateDigitMaskAtFixedPos_811EA0C_result call_sprite_updateDigitMaskAtFixedPos_811EA0C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_updateDigitMaskAtFixedPos_811EA0C);
    return (call_sprite_updateDigitMaskAtFixedPos_811EA0C_result){ R2, R3, R5 };
}

/* Call the routine at 0x08002774 (original: bl loc_8002774) with r0 = value; r1 passes through.
 * No wrapper exists for it, so the tool cannot see what it does to the preserved registers.
 * Save r4-r12 on entry and restore them before returning, as the original leaves them. */
static void call_loc_8002774_object_initType23(u32 value) { /* register form: calls through a guest code address (noted by the tool) */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 saved_r8 = R8, saved_r9 = R9, saved_r10 = R10, saved_r11 = R11, saved_r12 = R12;

    R0 = value;
    GUEST_CALL_ADDR(0x08002774);

    R4 = saved_r4;   R5 = saved_r5;   R6 = saved_r6;   R7 = saved_r7;
    R8 = saved_r8;   R9 = saved_r9;   R10 = saved_r10; R11 = saved_r11;
    R12 = saved_r12;
}

/* Set up a type-0x23 sprite object: type byte, animation, palette, shadow and priority.
 * Each wrapper call leaves its own r2/r3/r5 results in the guest registers, so the
 * adapter only passes the object pointer in. */
static void init_type23_object(u32 object) {
    ST8(object, 0x23);
    call_loc_8002774_object_initType23(0x67);
    call_sprite_setAnimation_object_initType23(0, object);
    object = (u32)(uintptr_t)call_sprite_loadAnimationData_object_initType23(object).r5;   /* may move the object pointer */
    call_sprite_noShadow_object_initType23(object);
    call_sprite_setSubEntryPaletteBank_800304A_object_initType23(0xF, object);
    call_slotList_storeHalfwordAndClearField_800306C_object_initType23(0x250, object);
    call_sprite_setSubRecordFieldA_8003060_object_initType23(0, object);
    call_sprite_setPriority_8002E14_object_initType23(0, object);
    call_sprite_setPalette_object_initType23(0, object);
    ST8(object + 8, 4);
    call_sprite_updateDigitMaskAtFixedPos_811EA0C(object);
}

/* object_initType23(r1 r5 r10 lr) -> r2 r3 r5 */
Next object_initType23(void) {
    init_type23_object(R5);
    RETURN_TO_CALLER();
}

/* ── sprite_updateDigitMaskAtFixedPos_811EA0C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 sprite; } call_sprite_storeDigitBitmask_result;
/* register form: generated wrapper: sprite_storeDigitBitmask has no typed C interface yet */
static inline call_sprite_storeDigitBitmask_result call_sprite_storeDigitBitmask(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_storeDigitBitmask);
    return (call_sprite_storeDigitBitmask_result){ R5 };
}

/* register form: generated wrapper: sprite_setCoordinates has no typed C interface yet */
static inline void call_sprite_setCoordinates_sprite_updateDigitMaskAtFixedPos_811EA0C(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(sprite_setCoordinates);
}

typedef struct { u32 out0, out1, out2, out3, out4, out5; bool z, n, c, v; } call_sprite_update_result_sprite_updateDigitMaskAtFixedPos_811EA0C;
/* register form: generated wrapper: sprite_update has no typed C interface yet */
static inline call_sprite_update_result_sprite_updateDigitMaskAtFixedPos_811EA0C call_sprite_update_sprite_updateDigitMaskAtFixedPos_811EA0C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sprite_update);
    return (call_sprite_update_result_sprite_updateDigitMaskAtFixedPos_811EA0C){ R0, R1, R2, R3, R4, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Fixed screen position of the digit sprite. */
#define DIGIT_SPRITE_X 0xCE
#define DIGIT_SPRITE_Y 0x0C

/* Refresh the digit mask of the sprite object, pin it at its fixed screen
 * position and update the sprite. */
static void update_digit_mask_at_fixed_pos(u32 object) {
    u32 sprite_object = call_sprite_storeDigitBitmask(object).sprite;

    call_sprite_setCoordinates_sprite_updateDigitMaskAtFixedPos_811EA0C(DIGIT_SPRITE_X, DIGIT_SPRITE_Y, sprite_object);
    call_sprite_update_sprite_updateDigitMaskAtFixedPos_811EA0C(sprite_object); /* its return values are not needed here */
}

/* sprite_updateDigitMaskAtFixedPos_811EA0C(r5 = object) -> r2, r3, r5 (as left by sprite_update) */
Next sprite_updateDigitMaskAtFixedPos_811EA0C(void) {
    update_digit_mask_at_fixed_pos(R5);
    RETURN_TO_CALLER();
}

/* ── object_clearSpriteScaleStep_811EA20 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_byte_and_make_unscalable(u8 *ptr);
/* generated wrapper: sprite_clearScaleAndMakeUnscalable_80468E0 calls its typed function clear_byte_and_make_unscalable directly (C values, no guest registers) */
static inline void call_sprite_clearScaleAndMakeUnscalable_80468E0_object_clearSpriteScaleStep_811EA20(u32 ptr) {
    clear_byte_and_make_unscalable(G(u8, ptr));
}

/* object_clearSpriteScaleStep_811EA20: clears the scale of a sprite and makes it unscalable.
 * The wrapper leaves r0-r7 and the flags as the callee sets them, so nothing is returned here. */
static void clear_sprite_scale_step(ObjectHeader *sprite_r5) {
    call_sprite_clearScaleAndMakeUnscalable_80468E0_object_clearSpriteScaleStep_811EA20((uintptr_t)sprite_r5);
}

/* object_clearSpriteScaleStep_811EA20(r5 = sprite) -> r0-r7, nz, c, v as left by the callee */
Next object_clearSpriteScaleStep_811EA20(void) {
    clear_sprite_scale_step(G(ObjectHeader, R5));
    RETURN_TO_CALLER();
}

/* ── sprite_storeDigitBitmask ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; ObjectHeader *r5; u32 r7; } call_countSetEventFlags_result;
/* register form: generated wrapper: countSetEventFlags has no typed C interface yet */
static inline call_countSetEventFlags_result call_countSetEventFlags(void) {
    GUEST_CALL(countSetEventFlags);
    return (call_countSetEventFlags_result){ R0, R1, R3, G(ObjectHeader, R5), R7 };
}

SpriteSlot store_script_param(ObjectHeader *header, u32 script_param);
/* generated wrapper: sprite_setUnk0x2c calls its typed function store_script_param directly (C values, no guest registers) */
static inline void call_sprite_setUnk0x2c_sprite_storeDigitBitmask(u32 script_param, ObjectHeader *header) {
    store_script_param(header, script_param);
}

/* Quotient and remainder of a division by ten, as the BIOS Div call returns them
 * (signed, truncating toward zero). */
typedef struct {
    s32 quotient;
    s32 remainder;
} DivMod10;

static DivMod10 div_mod_10(s32 value) {
    DivMod10 result;
    result.quotient = value / 10;
    result.remainder = value % 10;
    return result;
}

/* top_bit shifted right by amount, using the low byte of amount as a
 * register-specified LSR: shifts of 32 or more leave nothing. */
static u32 shifted_bit(u32 top_bit, s32 amount) {
    u32 shift = amount & 0xFF;
    if (shift >= 32)
        return 0;
    return top_bit >> shift;
}

/* Clears from mask the bit for the tens digit of value and the bit for its ones digit. */
static u32 clear_digit_bits(u32 mask, s32 value, u32 tens_bit, u32 ones_bit) {
    DivMod10 split = div_mod_10(value);
    mask &= ~shifted_bit(tens_bit, split.quotient);
    mask &= ~shifted_bit(ones_bit, split.remainder);
    return mask;
}

/* Builds the digit bitmask from the event-flag count and passes it to sprite_setUnk0x2c.
 * The second call's r5 is taken from countSetEventFlags' result, as the original
 * passes whatever r5 that call left behind. */
static void store_digit_bitmask(void) {
    call_countSetEventFlags_result count = call_countSetEventFlags();
    u32 mask = 0x1FFFFFFF;
    mask = clear_digit_bits(mask, count.r0, 1u << 28, 1u << 23);
    mask = clear_digit_bits(mask, count.r1, 1u << 13, 1u << 8);
    call_sprite_setUnk0x2c_sprite_storeDigitBitmask(mask, count.r5);
}

Next sprite_storeDigitBitmask(void) {
    store_digit_bitmask();
    RETURN_TO_CALLER();
}

/* ── TestPETMenuDataFlag ── */
/* Results of TestPETMenuDataFlag: the flags byte read from ePETMenuData, the
 * base address it was read from, and the masked test result that sets N/Z. */

/* Test the PET menu data flags byte against a mask (the original's ldrb + tst).
 * The mask is not modified; the caller branches on the N/Z result. */
PetMenuFlagTest test_pet_menu_flag(u32 mask) {
    PetMenuFlagTest t;
    t.base = A_ePETMenuData;
    /* The flags byte is at ePETMenuData + 5, which is the label eFlags200DF25. */
    t.flagByte = eFlags200DF25;
    t.result = t.flagByte & mask;
    return t;
}

/* TestPETMenuDataFlag(r0 = mask) -> nz; r1 = flags byte, r2 = ePETMenuData */
Next TestPETMenuDataFlag(void) {
    PetMenuFlagTest t = test_pet_menu_flag(R0);
    R1 = t.flagByte;
    R2 = t.base;
    SET_FLAGS_NZ(t.result);
    RETURN_TO_CALLER();
}

/* ── SetPETMenuDataFlag ── */
enum { PET_MENU_DATA_FLAGS_INDEX = 5 };

/* Mark the selected PET menu options as available. */
void set_pet_menu_data_flags(u32 flag_mask) {
    ePETMenuData[PET_MENU_DATA_FLAGS_INDEX] |= flag_mask;
}

/* SetPETMenuDataFlag(r0 = flag mask) -> no results */
Next SetPETMenuDataFlag(void) {
    set_pet_menu_data_flags(R0);
    RETURN_TO_CALLER();
}

/* ── ClearPETMenuDataFlag ── */
/* The flags byte sits past the 4 entries that the ePETMenuData declaration covers,
 * so it is indexed from the start of the PET menu data block. */
enum { PET_MENU_FLAGS_INDEX = A_eFlags200DF25 - A_ePETMenuData };

/* ClearPETMenuDataFlag: clear the bits in `clear_mask` from the PET menu flags byte.
 * Returns the ePETMenuData base address (the original leaves it in r2). */
u32 clear_pet_menu_data_flag(u32 clear_mask) {
    ePETMenuData[PET_MENU_FLAGS_INDEX] &= ~clear_mask;
    return A_ePETMenuData;
}

/* ClearPETMenuDataFlag(r0 = clear mask) -> r2 = ePETMenuData */
Next ClearPETMenuDataFlag(void) {
    R2 = clear_pet_menu_data_flag(R0);
    RETURN_TO_CALLER();
}

/* ── pet_ClearMenuData_811EC00 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_pet_ClearMenuData_811EC00(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Size in bytes of the PET menu data block at ePETMenuData. */
enum { PET_MENU_DATA_SIZE = 0x18 };

/* Zero the PET menu data block at ePETMenuData. */
void clear_pet_menu_data(void) {
    call_ZeroFillByWord_pet_ClearMenuData_811EC00(A_ePETMenuData, PET_MENU_DATA_SIZE);
}

/* pet_ClearMenuData_811EC00: 0811EC00-0811EC10 THUMB, bn6f asm32.s:35385
 *   inputs:  lr
 *   outputs: -
 *   clobbers (unused by callers): nz c v r0 r1 r4 lr
 *   preserved: r2 r3 */
Next pet_ClearMenuData_811EC00(void) {
    clear_pet_menu_data();
    RETURN_TO_CALLER();
}

/* ── pet_initMenu_811EC10 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_pet_initMenu_811EC10(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

void set_pet_menu_data_flags(u32 flag_mask);
/* generated wrapper: SetPETMenuDataFlag calls its typed function set_pet_menu_data_flags directly (C values, no guest registers) */
static inline void call_SetPETMenuDataFlag(u32 flag_mask) {
    set_pet_menu_data_flags(flag_mask);
}

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
typedef struct { u32 index; u32 byte; } call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_pet_initMenu_811EC10;
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_pet_initMenu_811EC10 call_battleObject_advanceAnimTableBy0xFF_8120CC8_pet_initMenu_811EC10(u32 index, u8 *table) {
    anim_table_read_result result = read_anim_table_byte(index, table);
    return (call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_pet_initMenu_811EC10){ result.index, result.byte };
}

void reset_entity_records(void);
/* generated wrapper: battle_resetEStructRecords_8046664 calls its typed function reset_entity_records directly (C values, no guest registers) */
static inline void call_battle_resetEStructRecords_8046664(void) {
    reset_entity_records();
}

/* pet_initMenu_811EC10: clears the PET submenu buffer and the PET menu data,
 * raises the menu-data flag, sets up the menu's animation table and resets
 * the E-structure records. Input: toolkit (r10). No outputs of its own; r5 is
 * left as battle_resetEStructRecords_8046664 leaves it. */
void init_pet_menu_pet_initMenu_811EC10(Toolkit *toolkit) {
    u32 menu = A_ePETMenuData;

    call_ZeroFillByWord_pet_initMenu_811EC10((uintptr_t)toolkit->SubmenuPtr, 0x80);
    call_ZeroFillByWord_pet_initMenu_811EC10(menu, 0x18);
    call_SetPETMenuDataFlag(1);

    ST16(menu + (A_word_200DF30 - 0x200DF20), 0xFFE0);

    call_battleObject_advanceAnimTableBy0xFF_8120CC8_result_pet_initMenu_811EC10 anim =
        call_battleObject_advanceAnimTableBy0xFF_8120CC8_pet_initMenu_811EC10(0, byte_811EBDA);
    ST8(menu + (A_byte_200DF2A - 0x200DF20), anim.index);
    ST8(menu + (A_byte_200DF2B - 0x200DF20), anim.byte);

    call_battle_resetEStructRecords_8046664();
}

/* pet_initMenu_811EC10 (r10 = toolkit) */
Next pet_initMenu_811EC10(void) {
    init_pet_menu_pet_initMenu_811EC10(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── mapName_runSequence_811EC50 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void build_and_queue_gfx_list(void);
/* generated wrapper: queueGFXTransfersFromTable_811EC68 calls its typed function build_and_queue_gfx_list directly (C values, no guest registers) */
static inline void call_queueGFXTransfersFromTable_811EC68(void) {
    build_and_queue_gfx_list();
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_ow_renderMapNameHudGfx_result;
/* register form: generated wrapper: ow_renderMapNameHudGfx has no typed C interface yet */
static inline call_ow_renderMapNameHudGfx_result call_ow_renderMapNameHudGfx(void) {
    GUEST_CALL(ow_renderMapNameHudGfx);
    return (call_ow_renderMapNameHudGfx_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_updateMapNameDisplay_811F014_result;
/* register form: generated wrapper: updateMapNameDisplay_811F014 has no typed C interface yet */
static inline call_updateMapNameDisplay_811F014_result call_updateMapNameDisplay_811F014(void) {
    GUEST_CALL(updateMapNameDisplay_811F014);
    return (call_updateMapNameDisplay_811F014_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_drawMapNamesScreen_811F050_result;
/* register form: generated wrapper: drawMapNamesScreen_811F050 has no typed C interface yet */
static inline call_drawMapNamesScreen_811F050_result call_drawMapNamesScreen_811F050(void) {
    GUEST_CALL(drawMapNamesScreen_811F050);
    return (call_drawMapNamesScreen_811F050_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_drawCurrentMapName_811F08C_result;
/* register form: generated wrapper: drawCurrentMapName_811F08C has no typed C interface yet */
static inline call_drawCurrentMapName_811F08C_result call_drawCurrentMapName_811F08C(void) {
    GUEST_CALL(drawCurrentMapName_811F08C);
    return (call_drawCurrentMapName_811F08C_result){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Map-name screen per-frame update: queue the map-name GFX transfers, then run
 * the HUD, display, screen, and current-name draw steps in order. Each step
 * leaves its registers as they are for the next, so nothing is passed along. */
void run_map_name_sequence(void) {
    call_queueGFXTransfersFromTable_811EC68();
    call_ow_renderMapNameHudGfx();
    call_updateMapNameDisplay_811F014();
    call_drawMapNamesScreen_811F050();
    call_drawCurrentMapName_811F08C();
}

/* 0811EC50: bl queueGFXTransfersFromTable_811EC68 ... bl drawCurrentMapName_811F08C */
Next mapName_runSequence_811EC50(void) {
    run_map_name_sequence();
    RETURN_TO_CALLER();
}

/* ── queueGFXTransfersFromTable_811EC68 ── */
/* Build a list of GFX resource records into the staging buffer at eDecompInitRefsBuffer and queue
 * them for DMA. The source is a table of triples whose first word is run through
 * getKeyedTableEntry_811FB84 to produce the "packed" header; then the trailing table at off_811ECB4 is
 * copied verbatim until a NULL terminator. Finally QueueGFXTransfersInList is called. */

/* register form: calls getKeyedTableEntry_811FB84 outside this file, which has no typed C interface yet */
static u32 derive_packed_size(u32 src, u32 size) {
    R0 = src;
    R1 = size;
    GUEST_CALL(getKeyedTableEntry_811FB84);
    return R0;
}

void queue_gfx_transfers_in_list_QueueGFXTransfersInList(u32 *list);
/* generated wrapper: QueueGFXTransfersInList calls its typed function queue_gfx_transfers_in_list_QueueGFXTransfersInList directly (C values, no guest registers) */
static inline void call_queue_gfx_transfers_in_list(u32 *dataRefs) {
    queue_gfx_transfers_in_list_QueueGFXTransfersInList(dataRefs);
}

void build_and_queue_gfx_list(void) {
    /* Source records live at the table whose pointer is stored at A_off_811ECFC.
     * Each record is 4 words: { src, size, dest, size }. We produce a 4-word staging
     * entry per record: { derive(src,size), dest, size, src }. The loop runs while
     * srcOff < 0x20 (i.e. exactly two records). */
    u32 srcBase = A_off_811ECFC;   /* r5 in the first loop */
    u32 staging = A_eDecompInitRefsBuffer;   /* r4 (output buffer) */
    u32 srcOff = 0;                /* r7 in the first loop */
    u32 dstOff = 0;                /* r6 */

    while (srcOff < 0x20) {
        u32 src = LD32(srcBase + srcOff);
        srcOff += 4;
        u32 size = LD32(srcBase + srcOff);
        srcOff += 4;

        ST32(staging + dstOff, derive_packed_size(src, size));
        dstOff += 4;

        /* Copy the remaining two words (dest, src) verbatim. */
        for (u32 i = 0; i < 2; i++) {
            ST32(staging + dstOff, LD32(srcBase + srcOff));
            dstOff += 4;
            srcOff += 4;
        }
    }

    /* Append the trailing table at A_off_811ECB4 until a NULL word is seen. */
    {
        u32 tailBase = A_off_811ECB4;
        u32 tailOff = 0;
        u32 word;
        do {
            word = LD32(tailBase + tailOff);
            ST32(staging + dstOff, word);
            tailOff += 4;
            dstOff += 4;
        } while (word != 0);
    }

    /* Kick off the DMA transfers described by the staging buffer. */
    call_queue_gfx_transfers_in_list((u32 *)staging);
}

Next queueGFXTransfersFromTable_811EC68(void) {
    build_and_queue_gfx_list();
    /* The last flag-setting instruction in the original is `tst r0, r0` with r0 == 0
     * (the NULL terminator), so Z is set. The lifter lists nz as clobbered and the
     * required outputs are c/v, which the body never modifies; we still set nz to
     * match the original tail's TST behaviour. */
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── ho_811ED1C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    /* callee leftovers at exit; the caller ignores them */
    u32 scan_index_a, scan_index_b, entity_ptr, entity_type, handler_arg, entity_index,
        entity_count, entity_end, toolkit_ptr, handler_result, frame_scratch;
} call_entity_runAllUpdateHandlers_80465BC_result;
/* register form: generated wrapper: entity_runAllUpdateHandlers_80465BC has no typed C interface yet */
static inline call_entity_runAllUpdateHandlers_80465BC_result call_entity_runAllUpdateHandlers_80465BC(void) {
    GUEST_CALL(entity_runAllUpdateHandlers_80465BC);
    return (call_entity_runAllUpdateHandlers_80465BC_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct {
    /* callee leftovers at exit; the caller ignores them */
    u32 sprite_scan_a, sprite_scan_b, estruct_ptr, flags_byte, tile_arg, record_index,
        record_count, record_end, toolkit_ptr, sprite_result, sprite_scratch;
} call_battle_updateEStructSprites_80465F8_result;
/* register form: generated wrapper: battle_updateEStructSprites_80465F8 has no typed C interface yet */
static inline call_battle_updateEStructSprites_80465F8_result call_battle_updateEStructSprites_80465F8(void) {
    GUEST_CALL(battle_updateEStructSprites_80465F8);
    return (call_battle_updateEStructSprites_80465F8_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 anim_result; } call_sub_811F508_result;
/* register form: generated wrapper: battleObject_drawAndAdvanceAnimRow_811F508 has no typed C interface yet */
static inline call_sub_811F508_result call_sub_811F508(u32 menu_data) {
    R5 = menu_data;
    GUEST_CALL(battleObject_drawAndAdvanceAnimRow_811F508);
    return (call_sub_811F508_result){ R7 };
}

/* ho_811ED1C: 0811ED1C-0811ED58 THUMB, bn6f asm32.s:35529.
 * Runs the current PET menu state's handler, then the per-frame entity
 * update, sprite update and battleObject_drawAndAdvanceAnimRow_811F508. Returns battleObject_drawAndAdvanceAnimRow_811F508's result. */

/* Jump-table lookup: the state byte is used as a byte offset into the table,
 * as the original's `ldr r0, [r0, r1]` does. */
static u32 pet_state_handler(u32 state) {
    return jt_811ED3C[state / sizeof(*jt_811ED3C)];
}

/* register form: the handler is entered through a code address, with the
 * state byte in r1 and the ePETMenuData pointer in r5, as the original sets them */
static void run_pet_state_handler(u32 handler, u32 state, u32 menu_data) {
    R5 = menu_data;
    GUEST_CALL_ADDR(handler);
}

u32 pet_menu_frame(void) {
    u32 menu_data = A_ePETMenuData;
    u32 state = ePETMenuData[0];

    run_pet_state_handler(pet_state_handler(state), state, menu_data);
    call_entity_runAllUpdateHandlers_80465BC();
    call_battle_updateEStructSprites_80465F8();
    return call_sub_811F508(menu_data).anim_result;
}

/* Thin adapter. The original's pop restores the entry value of the saved register. */
Next ho_811ED1C(void) {
    GameState *entry_value = G(GameState, R5);
    R7 = pet_menu_frame();
    R5 = (u32)(uintptr_t)entry_value;
    RETURN_TO_CALLER();
}

/* ── startScreen_naviSelectTick_811ED58 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_LoadGFXAnim_result;
/* register form: generated wrapper: LoadGFXAnim has no typed C interface yet */
static inline call_LoadGFXAnim_result call_LoadGFXAnim_startScreen_naviSelectTick_811ED58(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnim);
    return (call_LoadGFXAnim_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r4, r5, r6, r7; } call_battle_spawnEStructRecordsFromTable_80465A0_result;
/* register form: generated wrapper: battle_spawnEStructRecordsFromTable_80465A0 has no typed C interface yet */
static inline call_battle_spawnEStructRecordsFromTable_80465A0_result call_battle_spawnEStructRecordsFromTable_80465A0(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
    return (call_battle_spawnEStructRecordsFromTable_80465A0_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r5, r7; } call_startScreen_queueFourCornerArrows_811F1B8_result_startScreen_naviSelectTick_811ED58;
/* register form: generated wrapper: startScreen_queueFourCornerArrows_811F1B8 has no typed C interface yet */
static inline call_startScreen_queueFourCornerArrows_811F1B8_result_startScreen_naviSelectTick_811ED58 call_startScreen_queueFourCornerArrows_811F1B8_startScreen_naviSelectTick_811ED58(void) {
    GUEST_CALL(startScreen_queueFourCornerArrows_811F1B8);
    return (call_startScreen_queueFourCornerArrows_811F1B8_result_startScreen_naviSelectTick_811ED58){ R5, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_replaySpriteFrames_811F24C_result;
/* register form: generated wrapper: replaySpriteFrames_811F24C has no typed C interface yet */
static inline call_replaySpriteFrames_811F24C_result call_replaySpriteFrames_811F24C(Rec_replaySpriteFrames_811F24C_5 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(replaySpriteFrames_811F24C);
    return (call_replaySpriteFrames_811F24C_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r5, r7; } call_battle_updateCursorPulsate_811F0C8_result_startScreen_naviSelectTick_811ED58;
/* register form: generated wrapper: battle_updateCursorPulsate_811F0C8 has no typed C interface yet */
static inline call_battle_updateCursorPulsate_811F0C8_result_startScreen_naviSelectTick_811ED58 call_battle_updateCursorPulsate_811F0C8_startScreen_naviSelectTick_811ED58(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_updateCursorPulsate_811F0C8);
    return (call_battle_updateCursorPulsate_811F0C8_result_startScreen_naviSelectTick_811ED58){ R5, R7 };
}

void pet_comm_save_init(Rec_pet_comm_save_init_state_addr *state_addr);
/* generated wrapper: petCommSaveInit_811F11C calls its typed function pet_comm_save_init directly (C values, no guest registers) */
static inline void call_petCommSaveInit_811F11C(Rec_pet_comm_save_init_state_addr *state_addr) {
    pet_comm_save_init(state_addr);
}

typedef struct { u32 r4, r5, r6, r7; } call_CopyBackgroundTiles_PET_811EF70_result;
/* register form: generated wrapper: CopyBackgroundTiles_PET_811EF70 has no typed C interface yet */
static inline call_CopyBackgroundTiles_PET_811EF70_result call_CopyBackgroundTiles_PET_811EF70_startScreen_naviSelectTick_811ED58(u32 r5) {
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles_PET_811EF70);
    return (call_CopyBackgroundTiles_PET_811EF70_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_CopyBackgroundTiles_onNaviSelect_811F54C_result;
/* register form: generated wrapper: CopyBackgroundTiles_onNaviSelect_811F54C has no typed C interface yet */
static inline call_CopyBackgroundTiles_onNaviSelect_811F54C_result call_CopyBackgroundTiles_onNaviSelect_811F54C_startScreen_naviSelectTick_811ED58(u32 r5) {
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles_onNaviSelect_811F54C);
    return (call_CopyBackgroundTiles_onNaviSelect_811F54C_result){ R4, R5, R6, R7 };
}

/* Screen struct offsets used by the navi select screen (relative to r5). */
#define NAVI_SEL_PHASE_OFS        0x00   /* u8: set to 4 when the intro starts */
#define NAVI_SEL_FLAG_09_OFS      0x09   /* u8: cleared when the intro starts */
#define NAVI_SEL_SUBPHASE_0D_OFS  0x0D   /* u8: set to 2 when the intro starts */
#define NAVI_SEL_FLAG_0E_OFS      0x0E   /* u8: cleared when the intro starts */
#define NAVI_SEL_TIMER_OFS        0x10   /* s16: timer, advanced by 4 each tick */

/* One tick of the navi select screen. `state` is the screen struct (r5).
 * Calls that return r5 can change it, so the current pointer is tracked
 * from their results. */
static void navi_select_tick(u32 state) {
    /* Advance the timer. The sign test uses the unwrapped 32-bit sum,
     * but the stored value is 16 bits, so the rest of the tick re-reads it. */
    s32 timer = LDS16(state + NAVI_SEL_TIMER_OFS) + 4;
    ST16(state + NAVI_SEL_TIMER_OFS, timer);

    if (timer >= 0) {
        /* Timer has run out: load the intro animations and reset the screen state. */
        state = call_LoadGFXAnim_startScreen_naviSelectTick_811ED58(A_byte_811EA68).r5;
        state = call_LoadGFXAnim_startScreen_naviSelectTick_811ED58(A_byte_811EAB8).r5;
        ST16(state + NAVI_SEL_TIMER_OFS, 0);
        ST8(state + NAVI_SEL_FLAG_09_OFS, 0);
        ST8(state + NAVI_SEL_FLAG_0E_OFS, 0);
        ST8(state + NAVI_SEL_SUBPHASE_0D_OFS, 2);
        ST8(state + NAVI_SEL_PHASE_OFS, 4);

        /* Spawn the records, then the corner arrows, then the sprite replay. */
        state = call_battle_spawnEStructRecordsFromTable_80465A0(A_byte_811EB78).r5;
        state = call_startScreen_queueFourCornerArrows_811F1B8_startScreen_naviSelectTick_811ED58().r5;
        state = call_replaySpriteFrames_811F24C(G(Rec_replaySpriteFrames_811F24C_5, state)).r5;
    }

    /* Per-frame work runs whether or not the intro just started. */
    state = call_battle_updateCursorPulsate_811F0C8_startScreen_naviSelectTick_811ED58(state).r5;
    call_petCommSaveInit_811F11C(G(Rec_pet_comm_save_init_state_addr, state));
    state = call_CopyBackgroundTiles_PET_811EF70_startScreen_naviSelectTick_811ED58(state).r5;

    /* Re-read the timer from memory; draw the navi select layer once it is non-negative. */
    if ((s32)LDS16(state + NAVI_SEL_TIMER_OFS) >= 0)
        call_CopyBackgroundTiles_onNaviSelect_811F54C_startScreen_naviSelectTick_811ED58(state);
}

/* startScreen_naviSelectTick_811ED58: r5 = screen state, returns through LR. */
Next startScreen_naviSelectTick_811ED58(void) {
    navi_select_tick(R5);
    RETURN_TO_CALLER();
}

/* ── pet_updateNaviSelectScreen_811EDB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_CopyBackgroundTiles_PET_811EF70_result_pet_updateNaviSelectScreen_811EDB4;
/* register form: generated wrapper: CopyBackgroundTiles_PET_811EF70 has no typed C interface yet */
static inline call_CopyBackgroundTiles_PET_811EF70_result_pet_updateNaviSelectScreen_811EDB4 call_CopyBackgroundTiles_PET_811EF70_pet_updateNaviSelectScreen_811EDB4(u32 r5) {
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles_PET_811EF70);
    return (call_CopyBackgroundTiles_PET_811EF70_result_pet_updateNaviSelectScreen_811EDB4){ R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; } call_CopyBackgroundTiles_onNaviSelect_811F54C_result_pet_updateNaviSelectScreen_811EDB4;
/* register form: generated wrapper: CopyBackgroundTiles_onNaviSelect_811F54C has no typed C interface yet */
static inline call_CopyBackgroundTiles_onNaviSelect_811F54C_result_pet_updateNaviSelectScreen_811EDB4 call_CopyBackgroundTiles_onNaviSelect_811F54C_pet_updateNaviSelectScreen_811EDB4(u32 r5) {
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles_onNaviSelect_811F54C);
    return (call_CopyBackgroundTiles_onNaviSelect_811F54C_result_pet_updateNaviSelectScreen_811EDB4){ R4, R5, R6, R7 };
}

typedef struct { u32 r2, r4, r5, r6, r7; } call_replaySpriteFrames_811F24C_result_pet_updateNaviSelectScreen_811EDB4;
/* register form: generated wrapper: replaySpriteFrames_811F24C has no typed C interface yet */
static inline call_replaySpriteFrames_811F24C_result_pet_updateNaviSelectScreen_811EDB4 call_replaySpriteFrames_811F24C_pet_updateNaviSelectScreen_811EDB4(Rec_replaySpriteFrames_811F24C_5 *r5) {
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(replaySpriteFrames_811F24C);
    return (call_replaySpriteFrames_811F24C_result_pet_updateNaviSelectScreen_811EDB4){ R2, R4, R5, R6, R7 };
}

typedef struct { u32 r4, r5, r6, r7; bool z, n; } call_IsGFXAnimActive_result;
/* register form: generated wrapper: IsGFXAnimActive has no typed C interface yet */
static inline call_IsGFXAnimActive_result call_IsGFXAnimActive(u32 r0) {
    R0 = r0;
    GUEST_CALL(IsGFXAnimActive);
    return (call_IsGFXAnimActive_result){ R4, R5, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

u32 screen_fade_active_flag(void);
/* generated wrapper: IsScreenFadeActive calls its typed function screen_fade_active_flag directly (C values, no guest registers) */
static inline bool call_IsScreenFadeActive(void) {
    u32 result = screen_fade_active_flag();
    return (u32)result == (u32)1;
}

u32 read_pressed_buttons(void);
/* generated wrapper: IsButtonPressed calls its typed function read_pressed_buttons directly (C values, no guest registers) */
static inline bool call_IsButtonPressed(u32 r0) {
    u32 result = read_pressed_buttons();
    return (r0 & result) == 0;
}

typedef struct { u32 r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_LoadGFXAnim_result_pet_updateNaviSelectScreen_811EDB4;
/* register form: generated wrapper: LoadGFXAnim has no typed C interface yet */
static inline call_LoadGFXAnim_result_pet_updateNaviSelectScreen_811EDB4 call_LoadGFXAnim_pet_updateNaviSelectScreen_811EDB4(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnim);
    return (call_LoadGFXAnim_result_pet_updateNaviSelectScreen_811EDB4){ R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_pet_updateNaviSelectScreen_811EDB4(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; Toolkit *r10; } call_PlaySoundEffect_result_pet_updateNaviSelectScreen_811EDB4;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_pet_updateNaviSelectScreen_811EDB4 call_PlaySoundEffect_pet_updateNaviSelectScreen_811EDB4(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_pet_updateNaviSelectScreen_811EDB4){ R2, R3, R4, R5, R6, R7, G(Toolkit, R10) };
}

typedef struct { u32 r0, r4, r5, r6, r7, r10; } call_menu_moveCursorUpDown_811FA22_result;
/* register form: generated wrapper: menu_moveCursorUpDown_811FA22 has no typed C interface yet */
static inline call_menu_moveCursorUpDown_811FA22_result call_menu_moveCursorUpDown_811FA22(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(menu_moveCursorUpDown_811FA22);
    return (call_menu_moveCursorUpDown_811FA22_result){ R0, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r5, r7; } call_startScreen_queueFourCornerArrows_811F1B8_result_pet_updateNaviSelectScreen_811EDB4;
/* register form: generated wrapper: startScreen_queueFourCornerArrows_811F1B8 has no typed C interface yet */
static inline call_startScreen_queueFourCornerArrows_811F1B8_result_pet_updateNaviSelectScreen_811EDB4 call_startScreen_queueFourCornerArrows_811F1B8_pet_updateNaviSelectScreen_811EDB4(void) {
    GUEST_CALL(startScreen_queueFourCornerArrows_811F1B8);
    return (call_startScreen_queueFourCornerArrows_811F1B8_result_pet_updateNaviSelectScreen_811EDB4){ R5, R7 };
}

typedef struct { Rec_pet_comm_save_init_state_addr *r5; u32 r7; } call_battle_updateCursorPulsate_811F0C8_result_pet_updateNaviSelectScreen_811EDB4;
/* register form: generated wrapper: battle_updateCursorPulsate_811F0C8 has no typed C interface yet */
static inline call_battle_updateCursorPulsate_811F0C8_result_pet_updateNaviSelectScreen_811EDB4 call_battle_updateCursorPulsate_811F0C8_pet_updateNaviSelectScreen_811EDB4(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_updateCursorPulsate_811F0C8);
    return (call_battle_updateCursorPulsate_811F0C8_result_pet_updateNaviSelectScreen_811EDB4){ G(Rec_pet_comm_save_init_state_addr, R5), R7 };
}

void pet_comm_save_init(Rec_pet_comm_save_init_state_addr *state_addr);
/* generated wrapper: petCommSaveInit_811F11C calls its typed function pet_comm_save_init directly (C values, no guest registers) */
static inline void call_petCommSaveInit_811F11C_pet_updateNaviSelectScreen_811EDB4(Rec_pet_comm_save_init_state_addr *state_addr) {
    pet_comm_save_init(state_addr);
}

/* Navi-select screen: one frame of input and drawing. Inputs: r5 = screen state, r10 = toolkit.
 * Wrapper results carry registers that later wrapper calls take as inputs (r2, r4, r6, r7,
 * toolkit) and the state pointer, so those are threaded through local variables. */

/* Shared tail of every path: queue the corner arrows, pulse the cursor, save-init. */
static void navi_select_finish(void) {
    call_startScreen_queueFourCornerArrows_811F1B8_result_pet_updateNaviSelectScreen_811EDB4 arrows = call_startScreen_queueFourCornerArrows_811F1B8_pet_updateNaviSelectScreen_811EDB4();
    call_battle_updateCursorPulsate_811F0C8_result_pet_updateNaviSelectScreen_811EDB4 pulse = call_battle_updateCursorPulsate_811F0C8_pet_updateNaviSelectScreen_811EDB4(arrows.r5);
    call_petCommSaveInit_811F11C_pet_updateNaviSelectScreen_811EDB4(pulse.r5);
}

/* Start leaving the navi-select screen: set state 8, mark exit, load both GFX animations.
 * Returns the state pointer as the last animation left it. */
static u32 navi_select_open(Rec_navi_select_open_menu *menu) {
    menu->unk_00 = 8;
    menu->unk_0D = 1;
    call_LoadGFXAnim_pet_updateNaviSelectScreen_811EDB4(A_byte_811EB04);
    call_LoadGFXAnim_result_pet_updateNaviSelectScreen_811EDB4 second = call_LoadGFXAnim_pet_updateNaviSelectScreen_811EDB4(A_byte_811EB5C);
    return second.r5;
}

static void navi_select_update(u32 menu, Toolkit *toolkit) {
    u32 r2 = 0, r4 = 0, r6 = 0, r7 = 0;

    /* Redraw background tiles and sprite frames for this screen. */
    call_CopyBackgroundTiles_PET_811EF70_result_pet_updateNaviSelectScreen_811EDB4 pet = call_CopyBackgroundTiles_PET_811EF70_pet_updateNaviSelectScreen_811EDB4(menu);
    menu = pet.r5; r4 = pet.r4; r6 = pet.r6; r7 = pet.r7;
    call_CopyBackgroundTiles_onNaviSelect_811F54C_result_pet_updateNaviSelectScreen_811EDB4 navi_bg = call_CopyBackgroundTiles_onNaviSelect_811F54C_pet_updateNaviSelectScreen_811EDB4(menu);
    menu = navi_bg.r5; r4 = navi_bg.r4; r6 = navi_bg.r6; r7 = navi_bg.r7;
    call_replaySpriteFrames_811F24C_result_pet_updateNaviSelectScreen_811EDB4 sprites = call_replaySpriteFrames_811F24C_pet_updateNaviSelectScreen_811EDB4(G(Rec_replaySpriteFrames_811F24C_5, menu));
    menu = sprites.r5; r2 = sprites.r2; r4 = sprites.r4; r6 = sprites.r6; r7 = sprites.r7;

    /* Input is only handled once the GFX animation 0x10 has finished. */
    call_IsGFXAnimActive_result anim = call_IsGFXAnimActive(0x10);
    menu = anim.r5; r4 = anim.r4; r6 = anim.r6; r7 = anim.r7;
    if (anim.z) {
        if (LD8(menu + 9) != 0) {
            /* Countdown still running: tick it down and skip input this frame. */
            ST8(menu + 9, LD8(menu + 9) - 1);
        } else {
            bool fade = call_IsScreenFadeActive();
            if (!fade) {
                bool cursor_input = false;   /* true when the cursor needs handling below */

                bool start_b = call_IsButtonPressed(JOYPAD_START | JOYPAD_B);
                if (!start_b) {
                    /* START or B: leave the screen. */
                    menu = navi_select_open(G(Rec_navi_select_open_menu, menu));
                } else {
                    bool a_btn = call_IsButtonPressed(JOYPAD_A);
                    if (a_btn) {
                        /* A not pressed: only cursor movement can happen. */
                        cursor_input = true;
                    } else if (LD8(menu + 4) >= 8) {
                        /* A on a non-selectable entry: leave the screen. */
                        menu = navi_select_open(G(Rec_navi_select_open_menu, menu));
                    } else {
                        /* A on a valid entry: confirm the selection. */
                        bool flag = call_TestEventFlagFromImmediate_pet_updateNaviSelectScreen_811EDB4(0x17, 6);  /* EVENT_PET_COMM_SAVE_DISABLED */
                        u32 cursor = LD8(menu + 4);
                        bool cant_jack_in = !flag && (cursor == 6 || cursor == 7);
                        if (cant_jack_in) {
                            call_PlaySoundEffect_result_pet_updateNaviSelectScreen_811EDB4 snd = call_PlaySoundEffect_pet_updateNaviSelectScreen_811EDB4(SOUND_CANT_JACK_IN, r2);
                            r2 = snd.r2; menu = snd.r5; r4 = snd.r4; r6 = snd.r6; r7 = snd.r7; toolkit = snd.r10;
                            cursor_input = true;
                        } else {
                            call_PlaySoundEffect_result_pet_updateNaviSelectScreen_811EDB4 snd = call_PlaySoundEffect_pet_updateNaviSelectScreen_811EDB4(SOUND_MENU_SELECT, r2);
                            r2 = snd.r2; menu = snd.r5; r4 = snd.r4; r6 = snd.r6; r7 = snd.r7; toolkit = snd.r10;
                            ST8(menu, 0x10);
                            ST8(menu + 1, 4);
                        }
                    }
                }

                if (cursor_input) {
                    if (LD8(menu + 4) >= 8) {
                        /* Bottom row: a vertical press moves to the top row. */
                        bool dul = call_IsButtonPressed(JOYPAD_DOWN | JOYPAD_UP | JOYPAD_LEFT);
                        if (!dul) {
                            call_PlaySoundEffect_result_pet_updateNaviSelectScreen_811EDB4 snd = call_PlaySoundEffect_pet_updateNaviSelectScreen_811EDB4(SOUND_MENU_CUR_MOVE, r2);
                            r2 = snd.r2; menu = snd.r5; r4 = snd.r4; r6 = snd.r6; r7 = snd.r7; toolkit = snd.r10;
                            ST8(menu + 4, LD8(menu + 3));
                            ST8(menu + 9, 3);
                        }
                    } else {
                        bool right = call_IsButtonPressed(JOYPAD_RIGHT);
                        if (!right) {
                            /* RIGHT: jump to the bottom row and remember the old cursor. */
                            call_PlaySoundEffect_result_pet_updateNaviSelectScreen_811EDB4 snd = call_PlaySoundEffect_pet_updateNaviSelectScreen_811EDB4(SOUND_MENU_CUR_MOVE, r2);
                            r2 = snd.r2; menu = snd.r5; r4 = snd.r4; r6 = snd.r6; r7 = snd.r7; toolkit = snd.r10;
                            ST8(menu + 3, LD8(menu + 4));
                            ST8(menu + 4, 8);
                            ST8(menu + 6, 0);
                            ST8(menu + 7, 0);
                        } else {
                            /* Otherwise let the menu move the cursor up or down. */
                            u32 joypad_held = G(Joypad, G(Toolkit, toolkit)->JoypadPtr)->LowSensitivityHeld;
                            call_menu_moveCursorUpDown_811FA22_result moved =
                                call_menu_moveCursorUpDown_811FA22(joypad_held, 8, 1, LD8(menu + 4), r4, menu, r6, r7);
                            menu = moved.r5;
                            ST8(menu + 4, moved.r0);
                        }
                    }
                }
            }
        }
    }

    navi_select_finish();
}

Next pet_updateNaviSelectScreen_811EDB4(void) {
    navi_select_update(R5, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battle_state_tick_811EE98 ── */
/* Floor value for the battle countdown (loaded as a 32-bit constant 0xFFFFFFE0 = -32). */
#define COUNTDOWN_FLOOR (-32)

/* register form: calls IsGFXAnimActive outside this file, which has no typed C interface yet */
static bool gfx_anim_active(u32 anim_id) {
    R0 = anim_id;
    GUEST_CALL(IsGFXAnimActive);
    return !ZERO_FLAG();  /* Z set => anim not active */
}

/* register form: calls battle_updateCursorPulsate_811F0C8 outside this file, which has no typed C interface yet */
static void call_sub_811F0C8_sub_811EE98(void) {
    GUEST_CALL(battle_updateCursorPulsate_811F0C8);
}

/* register form: calls petCommSaveInit_811F11C outside this file, which has no typed C interface yet */
static void call_sub_811F11C_sub_811EE98(void) {
    GUEST_CALL(petCommSaveInit_811F11C);
}

/* register form: calls CopyBackgroundTiles_PET_811EF70 outside this file, which has no typed C interface yet */
static void call_copy_bg_pet(void) {
    GUEST_CALL(CopyBackgroundTiles_PET_811EF70);
}

/* register form: calls CopyBackgroundTiles_onNaviSelect_811F54C outside this file, which has no typed C interface yet */
static void call_copy_bg_navi_select(void) {
    GUEST_CALL(CopyBackgroundTiles_onNaviSelect_811F54C);
}

/* Decrement the battle countdown by 4 each tick.  If it reaches the floor (-32),
 * clamp it and—provided the PET animation (0x10) is no longer playing—flag the
 * state byte at [state] = 0xC (timeout / defeat).  Then refresh background tiles. */
static void process_battle_state_tick(Rec_process_battle_state_tick_state *state) {
    s32 countdown = (u32)(s16)state->unk_10 - 4;
    state->unk_10 = countdown;

    if (countdown <= COUNTDOWN_FLOOR) {
        state->unk_10 = COUNTDOWN_FLOOR;
        if (!gfx_anim_active(0x10)) {
            state->unk_00 = 0xC;
        }
    }

    call_sub_811F0C8_sub_811EE98();
    call_sub_811F11C_sub_811EE98();
    call_copy_bg_pet();
    call_copy_bg_navi_select();
}

/* battle_state_tick_811EE98(r5 = battle state ptr) -> void
 * Output r0-r3 / nz / c / v are left by CopyBackgroundTiles_onNaviSelect via GUEST_CALL. */
Next battle_state_tick_811EE98(void) {
    process_battle_state_tick(G(Rec_process_battle_state_tick_state, R5));
    RETURN_TO_CALLER();
}

/* ── pet_initNavCustMenuSubscreen_811EED0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void copy_init_data_blocks(void);
/* generated wrapper: copyMemory_8001850 calls its typed function copy_init_data_blocks directly (C values, no guest registers) */
static inline void call_copyMemory_8001850(void) {
    copy_init_data_blocks();
}

typedef struct { u32 r3, r5, r7; } call_gfxTransfer_8033978_result;
/* register form: generated wrapper: gfxTransfer_8033978 has no typed C interface yet */
static inline call_gfxTransfer_8033978_result call_gfxTransfer_8033978(void) {
    GUEST_CALL(gfxTransfer_8033978);
    return (call_gfxTransfer_8033978_result){ R3, R5, R7 };
}

u32 clear_pet_menu_data_flag(u32 clear_mask);
/* generated wrapper: ClearPETMenuDataFlag calls its typed function clear_pet_menu_data_flag directly (C values, no guest registers) */
static inline u32 call_ClearPETMenuDataFlag(u32 clear_mask) {
    return clear_pet_menu_data_flag(clear_mask);
}

typedef struct { u32 r2, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result_pet_initNavCustMenuSubscreen_811EED0;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_pet_initNavCustMenuSubscreen_811EED0 call_PlaySoundEffect_pet_initNavCustMenuSubscreen_811EED0(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_pet_initNavCustMenuSubscreen_811EED0){ R2, R4, R5, R6, R7, R10 };
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline void call_GetCurPETNavi_pet_initNavCustMenuSubscreen_811EED0(void) {
    read_cur_pet_navi();
}

typedef struct { u32 r5, r7; } call_battle_updateCursorPulsate_811F0C8_result_pet_initNavCustMenuSubscreen_811EED0;
/* register form: generated wrapper: battle_updateCursorPulsate_811F0C8 has no typed C interface yet */
static inline call_battle_updateCursorPulsate_811F0C8_result_pet_initNavCustMenuSubscreen_811EED0 call_battle_updateCursorPulsate_811F0C8_pet_initNavCustMenuSubscreen_811EED0(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_updateCursorPulsate_811F0C8);
    return (call_battle_updateCursorPulsate_811F0C8_result_pet_initNavCustMenuSubscreen_811EED0){ R5, R7 };
}

void pet_comm_save_init(Rec_pet_comm_save_init_state_addr *state_addr);
/* generated wrapper: petCommSaveInit_811F11C calls its typed function pet_comm_save_init directly (C values, no guest registers) */
static inline void call_petCommSaveInit_811F11C_pet_initNavCustMenuSubscreen_811EED0(Rec_pet_comm_save_init_state_addr *state_addr) {
    pet_comm_save_init(state_addr);
}

typedef struct { u32 r4, r5, r6, r7; } call_CopyBackgroundTiles_PET_811EF70_result_pet_initNavCustMenuSubscreen_811EED0;
/* register form: generated wrapper: CopyBackgroundTiles_PET_811EF70 has no typed C interface yet */
static inline call_CopyBackgroundTiles_PET_811EF70_result_pet_initNavCustMenuSubscreen_811EED0 call_CopyBackgroundTiles_PET_811EF70_pet_initNavCustMenuSubscreen_811EED0(u32 r5) {
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles_PET_811EF70);
    return (call_CopyBackgroundTiles_PET_811EF70_result_pet_initNavCustMenuSubscreen_811EED0){ R4, R5, R6, R7 };
}

/* Sets up the PET nav-cust menu subscreen: reload graphics, play the unselect
 * sound, mark the menu object, then refresh its cursor and background.
 * The object pointer is kept in r5 and returned by most callees, so it is
 * tracked through each call. The final r5 and r7 are left by the last call. */
static void init_nav_cust_menu_subscreen(void) {
    u32 menu;

    call_copyMemory_8001850();

    menu = call_gfxTransfer_8033978().r5;

    /* ClearPETMenuDataFlag's r2 result is the r2 input of PlaySoundEffect. */
    u32 cleared = call_ClearPETMenuDataFlag(1);
    menu = call_PlaySoundEffect_pet_initNavCustMenuSubscreen_811EED0(SOUND_UNSELECT_7C, cleared).r5;

    bool flag =
        call_TestEventFlagFromImmediate(1, EVENT_163);
    if (!flag) {
        /* Both branches of the original rejoin at the same label, so the
         * navi value is unused; the call is kept for its side effects. */
        call_GetCurPETNavi_pet_initNavCustMenuSubscreen_811EED0();
    }

    ST8(menu + 1, 8);

    menu = call_battle_updateCursorPulsate_811F0C8_pet_initNavCustMenuSubscreen_811EED0(menu).r5;
    call_petCommSaveInit_811F11C_pet_initNavCustMenuSubscreen_811EED0(G(Rec_pet_comm_save_init_state_addr, menu));
    call_CopyBackgroundTiles_PET_811EF70_pet_initNavCustMenuSubscreen_811EED0(menu);
}

Next pet_initNavCustMenuSubscreen_811EED0(void) {
    init_nav_cust_menu_subscreen();
    RETURN_TO_CALLER();
}

/* ── naviSelect_SetupBackgrounds_811EF0C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 state_addr; u32 second; } call_startScreen_queueFourCornerArrows_811F1B8_result;
/* register form: generated wrapper: startScreen_queueFourCornerArrows_811F1B8 has no typed C interface yet */
static inline call_startScreen_queueFourCornerArrows_811F1B8_result call_startScreen_queueFourCornerArrows_811F1B8(void) {
    GUEST_CALL(startScreen_queueFourCornerArrows_811F1B8);
    return (call_startScreen_queueFourCornerArrows_811F1B8_result){ R5, R7 };
}

typedef struct { u32 state_addr; u32 second; } call_sub_811F214_result;
/* register form: generated wrapper: naviSelect_queueFixedOamEntries_811F214 has no typed C interface yet */
static inline call_sub_811F214_result call_sub_811F214_naviSelect_SetupBackgrounds_811EF0C(void) {
    GUEST_CALL(naviSelect_queueFixedOamEntries_811F214);
    return (call_sub_811F214_result){ R5, R7 };
}

typedef struct { Rec_pet_comm_save_init_state_addr *state_addr; u32 second; } call_battle_updateCursorPulsate_811F0C8_result;
/* register form: generated wrapper: battle_updateCursorPulsate_811F0C8 has no typed C interface yet */
static inline call_battle_updateCursorPulsate_811F0C8_result call_battle_updateCursorPulsate_811F0C8(u32 state_addr) {
    R5 = state_addr;
    GUEST_CALL(battle_updateCursorPulsate_811F0C8);
    return (call_battle_updateCursorPulsate_811F0C8_result){ G(Rec_pet_comm_save_init_state_addr, R5), R7 };
}

void pet_comm_save_init(Rec_pet_comm_save_init_state_addr *state_addr);
/* generated wrapper: petCommSaveInit_811F11C calls its typed function pet_comm_save_init directly (C values, no guest registers) */
static inline void call_petCommSaveInit_811F11C_naviSelect_SetupBackgrounds_811EF0C(Rec_pet_comm_save_init_state_addr *state_addr) {
    pet_comm_save_init(state_addr);
}

typedef struct { u32 first; u32 state_addr; u32 third; u32 second; } call_CopyBackgroundTiles_PET_811EF70_result_naviSelect_SetupBackgrounds_811EF0C;
/* register form: generated wrapper: CopyBackgroundTiles_PET_811EF70 has no typed C interface yet */
static inline call_CopyBackgroundTiles_PET_811EF70_result_naviSelect_SetupBackgrounds_811EF0C call_CopyBackgroundTiles_PET_811EF70_naviSelect_SetupBackgrounds_811EF0C(u32 state_addr) {
    R5 = state_addr;
    GUEST_CALL(CopyBackgroundTiles_PET_811EF70);
    return (call_CopyBackgroundTiles_PET_811EF70_result_naviSelect_SetupBackgrounds_811EF0C){ R4, R5, R6, R7 };
}

typedef struct { u32 first; u32 state_addr; u32 third; u32 second; } call_CopyBackgroundTiles_onNaviSelect_811F54C_result_naviSelect_SetupBackgrounds_811EF0C;
/* register form: generated wrapper: CopyBackgroundTiles_onNaviSelect_811F54C has no typed C interface yet */
static inline call_CopyBackgroundTiles_onNaviSelect_811F54C_result_naviSelect_SetupBackgrounds_811EF0C call_CopyBackgroundTiles_onNaviSelect_811F54C_naviSelect_SetupBackgrounds_811EF0C(u32 state_addr) {
    R5 = state_addr;
    GUEST_CALL(CopyBackgroundTiles_onNaviSelect_811F54C);
    return (call_CopyBackgroundTiles_onNaviSelect_811F54C_result_naviSelect_SetupBackgrounds_811EF0C){ R4, R5, R6, R7 };
}

/* Sets up the Navi select background state. The final state address and second
 * value come from the last tile copy; each earlier state address result is passed
 * on as the next step's state address input. */
typedef struct {
    u32 state_addr;
    u32 second;
} NaviSelectBgResult;

static NaviSelectBgResult naviSelect_setupBackgrounds(void) {
    /* Its outputs are overwritten by the next call, so they are discarded. */
    call_startScreen_queueFourCornerArrows_811F1B8();

    call_sub_811F214_result cursor = call_sub_811F214_naviSelect_SetupBackgrounds_811EF0C();
    call_battle_updateCursorPulsate_811F0C8_result pulsate =
        call_battle_updateCursorPulsate_811F0C8(cursor.state_addr);

    /* Returns nothing; the state address passes through unchanged. */
    call_petCommSaveInit_811F11C_naviSelect_SetupBackgrounds_811EF0C(pulsate.state_addr);

    call_CopyBackgroundTiles_PET_811EF70_result_naviSelect_SetupBackgrounds_811EF0C petTiles =
        call_CopyBackgroundTiles_PET_811EF70_naviSelect_SetupBackgrounds_811EF0C((u32)(uintptr_t)pulsate.state_addr);
    call_CopyBackgroundTiles_onNaviSelect_811F54C_result_naviSelect_SetupBackgrounds_811EF0C navi =
        call_CopyBackgroundTiles_onNaviSelect_811F54C_naviSelect_SetupBackgrounds_811EF0C(petTiles.state_addr);

    NaviSelectBgResult result = { navi.state_addr, navi.second };
    return result;
}

/* naviSelect_SetupBackgrounds_811EF0C: 0811EF0C-0811EF28 THUMB
 *   inputs:  r5 r10 lr
 *   outputs: r5 r7 */
Next naviSelect_SetupBackgrounds_811EF0C(void) {
    NaviSelectBgResult result = naviSelect_setupBackgrounds();
    R5 = result.state_addr;
    R7 = result.second;
    RETURN_TO_CALLER();
}

/* ── initPetSelectScreen_811EF28 ── */
/* register form: calls battle_resetEStructRecords_8046664 outside this file, which has no typed C interface yet */
static void call_sub_8046664_sub_811EF28(void) {
    GUEST_CALL(battle_resetEStructRecords_8046664);
}

/* register form: calls battle_spawnEStructRecordsFromTable_80465A0 outside this file, which has no typed C interface yet */
static void call_sub_80465A0_sub_811EF28(void *a1) {
    R0 = (u32)a1;
    GUEST_CALL(battle_spawnEStructRecordsFromTable_80465A0);
}

/* register form: calls LoadGFXAnim outside this file, which has no typed C interface yet */
static void call_LoadGFXAnim(void *script) {
    R0 = (u32)script;
    GUEST_CALL(LoadGFXAnim);
}

/* register form: calls startScreen_queueFourCornerArrows_811F1B8 outside this file, which has no typed C interface yet */
static void call_sub_811F1B8(void) {
    GUEST_CALL(startScreen_queueFourCornerArrows_811F1B8);
}

/* register form: calls naviSelect_queueFixedOamEntries_811F214 outside this file, which has no typed C interface yet */
static void call_sub_811F214(void) {
    GUEST_CALL(naviSelect_queueFixedOamEntries_811F214);
}

/* register form: calls battle_updateCursorPulsate_811F0C8 outside this file, which has no typed C interface yet */
static void call_sub_811F0C8(void) {
    GUEST_CALL(battle_updateCursorPulsate_811F0C8);
}

/* register form: calls petCommSaveInit_811F11C outside this file, which has no typed C interface yet */
static void call_sub_811F11C(void) {
    GUEST_CALL(petCommSaveInit_811F11C);
}

/* register form: calls CopyBackgroundTiles_PET_811EF70 outside this file, which has no typed C interface yet */
static void call_CopyBackgroundTiles_PET_811EF70(void) {
    GUEST_CALL(CopyBackgroundTiles_PET_811EF70);
}

/* register form: calls CopyBackgroundTiles_onNaviSelect_811F54C outside this file, which has no typed C interface yet */
static void call_CopyBackgroundTiles_onNaviSelect_811F54C(void) {
    GUEST_CALL(CopyBackgroundTiles_onNaviSelect_811F54C);
}

/* Initialize the PET/Navi-select screen background. */
static void init_pet_select_screen(void *state) {
    u8 *state8 = state;
    u16 *state16 = state;

    state16[0x10 / 2] = 0;
    call_sub_8046664_sub_811EF28();
    call_sub_80465A0_sub_811EF28((void *)A_byte_811EBA4);
    state8[0] = 4;
    call_LoadGFXAnim((void *)A_byte_811EAD4);
    call_LoadGFXAnim((void *)A_byte_811EAEC);
    call_sub_811F1B8();
    call_sub_811F214();
    call_sub_811F0C8();
    call_sub_811F11C();
    call_CopyBackgroundTiles_PET_811EF70();
    call_CopyBackgroundTiles_onNaviSelect_811F54C();
}

/* initPetSelectScreen_811EF28(r5 = screen state) -> void */
Next initPetSelectScreen_811EF28(void) {
    init_pet_select_screen((void *)R5);
    RETURN_TO_CALLER();
}

/* ── CopyBackgroundTiles_PET_811EF70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3, r6; bool z, n, c, v; } call_CopyBackgroundTiles_result;
/* register form: generated wrapper: CopyBackgroundTiles has no typed C interface yet */
static inline call_CopyBackgroundTiles_result call_CopyBackgroundTiles(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(CopyBackgroundTiles);
    return (call_CopyBackgroundTiles_result){ R0, R1, R2, R3, R6, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Copies the PET background tile block. The j argument is a signed 16-bit
 * field read from the struct passed in r5; the tile block is fixed at
 * block 0 with a 30x20 tile area. */
static void copy_pet_background_tiles(Rec_copy_pet_background_tiles_pet_state *pet_state) {
    u32 j = pet_state->unk_10;
    call_CopyBackgroundTiles(j, 0, 0, A_PET_Gfx_tileIds, 0x1E, 0x14);
}

/* CopyBackgroundTiles_PET_811EF70: 0811EF70-0811EF8C THUMB.
 *   inputs:  r5 (pet state pointer), r10, lr
 *   outputs: r4 r5 r6 r7 (r4, r5, r7 restored to entry values; r6 left by callee)
 *   clobbers: nz c v r0 r1 r2 r3 lr
 *   preserved: r4 r5 r6 r7 */
Next CopyBackgroundTiles_PET_811EF70(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r7 = R7;
    copy_pet_background_tiles(G(Rec_copy_pet_background_tiles_pet_state, R5));
    /* The callee clobbers r4, r5 and r7; restore the values from entry. */
    R4 = entry_r4;
    R5 = entry_r5;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── sub_811EF8C ── */
/*
 * sub_811EF8C: Proposed name: sprite_loadTileSetsToVram_811EF8C. Loads two sprite tile sets from ROM into VRAM
 * at fixed tile addresses using a table-driven decompression copy.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0811EF8C-0811EFB8
 * THUMB, bn6f asm32.s:36861). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_811EF8C_typed) */
static Next L_sub_811EF8C(void) {
#define SAVE do { R0 = r0; } while (0)
#define LOAD do { r0 = R0; lr = LR; } while (0)
    u32 r0 = R0, lr = LR;
    /* 0811EF8C: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0811EF8E: ldr r0, off_811EF98 // =off_811EF9C */
    r0 = A_off_811EF9C;
    /* 0811EF90: bl decompAndCopyData // (u32 *initRefs) -> void */
    { R0 = r0;  LR = (u32)0x811EF94 | 1u; CALL_LEAF(decompAndCopyData, 0x811EF94);  lr = LR; RET_ASSERT(0x811EF94); }
    /* 0811EF94: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_811EF8C_typed(void) {
    u32 return_address = LR;
    run(L_sub_811EF8C);
    LR = return_address;
}

/*
 * sub_811EF8C() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_811EF8C(void) {
    sub_811EF8C_typed();
    return DONE;
}

/* ── ow_renderMapNameHudGfx ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
bool pet_navi_active(Toolkit *toolkit);
/* generated wrapper: isPetNaviPresent_8123360 calls its typed function pet_navi_active directly (C values, no guest registers) */
static inline u32 call_sub_8123360(void) {
    return pet_navi_active(G(Toolkit, A_eToolkit));
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi(void) {
    return read_cur_pet_navi().navi;
}

NaviStatHword get_cur_pet_navi_stats_hword(u32 which_navi, u32 which_stat);
/* generated wrapper: GetCurPETNaviStatsHword calls its typed function get_cur_pet_navi_stats_hword directly (C values, no guest registers) */
static inline u32 call_GetCurPETNaviStatsHword(u32 which_navi, u32 which_stat) {
    return get_cur_pet_navi_stats_hword(which_navi, which_stat).value;
}

typedef struct { u32 unk_5, unk_6, unk_7, unk_8, unk_9, unk_10, unk_11, unk_12; } call_renderTextGfx_8045F8C_result;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result call_renderTextGfx_8045F8C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

void transfer_tiles(u32 src, u32 dst, u32 width, u32 height);
/* generated wrapper: sprite_repackAndQueueTiles_811F5DC calls its typed function transfer_tiles directly (C values, no guest registers) */
static inline void call_sprite_repackAndQueueTiles_811F5DC(u32 *src, u32 dst, u32 width, u32 height) {
    transfer_tiles((u32)(uintptr_t)src, dst, width, height);
}

/* Map-name HUD refresh (overworld).
 *
 * What it does, in order:
 *   1. Fetches the toolkit's stat cache record and either clears its two
 *      cached stat words or refreshes them from the current PET navi,
 *      depending on whether a PET navi is present.
 *   2. Renders the current map's name text (9 glyphs) into the scratch tile
 *      buffer at 0x200BEA0.
 *   3. Repacks that buffer and queues the tiles to VRAM at 0x06015000.
 *
 * The four caller working values come back unchanged, and the upper values
 * from the text render pass straight through to the caller.
 */
enum {
    NAVI_STAT_CACHE_A = 0x40,         /* navi stat cached into Unk_08 */
    NAVI_STAT_CACHE_B = 0x42,         /* navi stat cached into Unk_0c */
    MAP_NAME_RENDER_FLAGS = 0xF0,     /* text render flags for map names */
    MAP_NAME_GLYPH_COUNT = 9,         /* glyphs in one map name */
    MAP_NAME_VRAM_DEST_ow_renderMapNameHudGfx = 0x6015000,   /* VRAM: map-name tiles */
};

struct mapname_hud_regs {
    u32 caller_a, caller_b, caller_c, caller_d;  /* restored to the caller's values */
    u32 passthrough_8, passthrough_9, passthrough_10, passthrough_11, passthrough_12;
};

static struct mapname_hud_regs render_map_name_hud_gfx(u32 caller_a, u32 caller_b,
                                                       u32 caller_c, u32 caller_d)
{
    S200A220 *pet_stats = eToolkit.Unk200a220_Ptr;
    struct mapname_hud_regs out;
    call_renderTextGfx_8045F8C_result gfx;

    if (call_sub_8123360() == 0) {
        /* No PET navi present: clear both cached stat words. */
        pet_stats->Unk_08 = 0;
        pet_stats->Unk_0c = 0;
    } else {
        /* Cache the current navi's two stats. */
        u32 navi = call_GetCurPETNavi();
        pet_stats->Unk_08 = call_GetCurPETNaviStatsHword(navi, NAVI_STAT_CACHE_A);
        pet_stats->Unk_0c = call_GetCurPETNaviStatsHword(navi, NAVI_STAT_CACHE_B);
    }

    /* Render the map-name text into the scratch tile buffer at 0x200BEA0. */
    gfx = call_renderTextGfx_8045F8C(A_TextScriptMapNames,   /* text script: map names */
                                     MAP_NAME_RENDER_FLAGS,
                                     A_unk_200BEA0,          /* tile buffer */
                                     0,
                                     MAP_NAME_GLYPH_COUNT,
                                     1,
                                     A_textFontGlyphTiles_86A5D60,  /* glyph/layout table */
                                     0);

    /* Repack the rendered tiles and queue them to VRAM at 0x06015000. */
    call_sprite_repackAndQueueTiles_811F5DC(unk_200BEA0, A_ow_RenderedMapNameGfx,
                                            MAP_NAME_VRAM_DEST_ow_renderMapNameHudGfx,
                                            MAP_NAME_GLYPH_COUNT);

    out.caller_a = caller_a;
    out.caller_b = caller_b;
    out.caller_c = caller_c;
    out.caller_d = caller_d;
    out.passthrough_8 = gfx.unk_8;
    out.passthrough_9 = gfx.unk_9;
    out.passthrough_10 = gfx.unk_10;
    out.passthrough_11 = gfx.unk_11;
    out.passthrough_12 = gfx.unk_12;
    return out;
}

Next ow_renderMapNameHudGfx(void) {
    struct mapname_hud_regs out = render_map_name_hud_gfx(R4, R5, R6, R7);
    R4 = out.caller_a, R5 = out.caller_b, R6 = out.caller_c, R7 = out.caller_d;
    R8 = out.passthrough_8, R9 = out.passthrough_9, R10 = out.passthrough_10, R11 = out.passthrough_11, R12 = out.passthrough_12;
    RETURN_TO_CALLER();
}

/* ── updateMapNameDisplay_811F014 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_protectedZennyOrZero_803D06C_result;
/* register form: generated wrapper: protectedZennyOrZero_803D06C has no typed C interface yet */
static inline call_protectedZennyOrZero_803D06C_result call_protectedZennyOrZero_803D06C(void) {
    GUEST_CALL(protectedZennyOrZero_803D06C);
    return (call_protectedZennyOrZero_803D06C_result){ R0 };
}

typedef struct { u32 r5, r6, r7, r8, r9, r10, r11, r12; } call_renderTextGfx_8045F8C_result_updateMapNameDisplay_811F014;
/* register form: generated wrapper: renderTextGfx_8045F8C has no typed C interface yet */
static inline call_renderTextGfx_8045F8C_result_updateMapNameDisplay_811F014 call_renderTextGfx_8045F8C_updateMapNameDisplay_811F014(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(renderTextGfx_8045F8C);
    return (call_renderTextGfx_8045F8C_result_updateMapNameDisplay_811F014){ R5, R6, R7, R8, R9, R10, R11, R12 };
}

void transfer_tiles(u32 src, u32 dst, u32 width, u32 height);
/* generated wrapper: sprite_repackAndQueueTiles_811F5DC calls its typed function transfer_tiles directly (C values, no guest registers) */
static inline void call_sprite_repackAndQueueTiles_811F5DC_updateMapNameDisplay_811F014(u32 src, u32 dst, u32 width, u32 height) {
    transfer_tiles(src, dst, width, height);
}

/* updateMapNameDisplay_811F014 (0811F014-0811F050, THUMB)
 * Refreshes the map-name HUD: stores the current Zenny value in the toolkit's
 * display slot, renders the map name into the tile buffer, then queues those
 * tiles for VRAM. The original pops r4-r7 at the end, so they return to their
 * entry values. */

typedef struct {
    u32 r4, r5, r6, r7;
} MapNameDisplayRegs;

/* toolkit is r10 on entry. Returns r4-r7 exactly as they were passed in. */
static MapNameDisplayRegs update_map_name_display(Toolkit *toolkit,
                                                  u32 entry_r4, u32 entry_r5,
                                                  u32 entry_r6, u32 entry_r7) {
    MapNameDisplayRegs kept = { entry_r4, entry_r5, entry_r6, entry_r7 };

    /* Store the current Zenny value in the toolkit's display slot (+8). */
    u32 zenny = call_protectedZennyOrZero_803D06C().r0;
    S200A220 *display = toolkit->Unk200a220_Ptr;
    display->Unk_08 = zenny;

    /* Render the map name text into the tile buffer. */
    call_renderTextGfx_8045F8C_updateMapNameDisplay_811F014(A_TextScriptMapNames, 0xF1,
                               A_eMapNameDisplayTileBuffer, 0,
                               7, 1, A_textFontGlyphTiles_86A5D60, 0);

    /* Queue the rendered tiles for VRAM. */
    call_sprite_repackAndQueueTiles_811F5DC_updateMapNameDisplay_811F014(A_eMapNameDisplayTileBuffer,
                                            A_byte_200CF20, 0x6015240, 7);
    return kept;
}

/* Thin adapter: the callee clobbers r4-r7, so restore them from the typed result. */
Next updateMapNameDisplay_811F014(void) {
    MapNameDisplayRegs kept = update_map_name_display(G(Toolkit, R10), R4, R5, R6, R7);
    R4 = kept.r4;
    R5 = kept.r5;
    R6 = kept.r6;
    R7 = kept.r7;
    RETURN_TO_CALLER();
}

/* ── drawMapNamesScreen_811F050 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 bugfrags; } call_gameState_getProtectedBugfrags_803D0F4_result;
/* register form: generated wrapper: gameState_getProtectedBugfrags_803D0F4 has no typed C interface yet */
static inline call_gameState_getProtectedBugfrags_803D0F4_result call_gameState_getProtectedBugfrags_803D0F4(void) {
    GUEST_CALL(gameState_getProtectedBugfrags_803D0F4);
    return (call_gameState_getProtectedBugfrags_803D0F4_result){ R0 };
}

u32 render_text_entry(u16 *text_base, u32 entry_index, Toolkit *toolkit);

void transfer_tiles(u32 src, u32 dst, u32 width, u32 height);
/* generated wrapper: sprite_repackAndQueueTiles_811F5DC calls its typed function transfer_tiles directly (C values, no guest registers) */
static inline void call_sprite_repackAndQueueTiles_811F5DC_drawMapNamesScreen_811F050(u32 src, u32 dst, u32 width, u32 height) {
    transfer_tiles(src, dst, width, height);
}

/* VRAM destination and size of the map names tile upload */
#define MAP_NAMES_TILES_VRAM_ADDR 0x6015400
#define MAP_NAMES_TILE_ROWS 6

/* Text renderer settings for the map names screen */
#define MAP_NAMES_TEXT_FONT 6
#define MAP_NAMES_TEXT_PALETTE 1
#define MAP_NAMES_TEXT_SCRIPT_ENTRY 0xF2 /* text script entry: map names */

/* register form: the text renderer reads its font, palette, destination and glyph
 * source from the guest argument registers, which only a register write can set */
static void render_map_names_text(void) {
    R0 = A_TextScriptMapNames;
    R1 = MAP_NAMES_TEXT_SCRIPT_ENTRY;
    R2 = A_mapNamesTextWorkBuffer;
    R3 = 0;
    R4 = MAP_NAMES_TEXT_FONT;
    R5 = MAP_NAMES_TEXT_PALETTE;
    R6 = A_textFontGlyphTiles_86A5D60;
    R7 = 0;
    R0 = render_text_entry(G(u16, R0), R1, G(Toolkit, A_eToolkit));
}

/* drawMapNamesScreen_811F050 (0811F050-0811F08C THUMB).
 * Stores the protected bugfrag count in the toolkit, then draws the map names
 * text and queues its tilemap upload. */
static void draw_map_names_screen(void) {
    u32 bugfragCount = call_gameState_getProtectedBugfrags_803D0F4().bugfrags;
    S200A220 *mapNamesState = eToolkit.Unk200a220_Ptr;
    mapNamesState->Unk_08 = bugfragCount;

    /* Render the map names text into the work buffer. */
    render_map_names_text();

    /* Queue the work buffer as tiles for the map names screen tilemap. */
    call_sprite_repackAndQueueTiles_811F5DC_drawMapNamesScreen_811F050(A_mapNamesTextWorkBuffer,
                                            A_eMapNamesScreenTilemap,
                                            MAP_NAMES_TILES_VRAM_ADDR, MAP_NAMES_TILE_ROWS);
}

/* Thin adapter. The original restores its saved registers, so the values the
 * text renderer setup left in them are put back to their entry values here. */
Next drawMapNamesScreen_811F050(void) {
    u32 entryR4 = R4, entryR5 = R5, entryR6 = R6, entryR7 = R7;
    draw_map_names_screen();
    R4 = entryR4;
    R5 = entryR5;
    R6 = entryR6;
    R7 = entryR7;
    RETURN_TO_CALLER();
}

/* ── drawCurrentMapName_811F08C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: getCurrentMapBgm_811F290 has no typed C interface yet */
static inline u32 call_getCurrentMapBgm_811F290(void) {
    GUEST_CALL(getCurrentMapBgm_811F290);
    return R0;
}

u32 render_text_entry(u16 *text_base, u32 entry_index, Toolkit *toolkit);

void transfer_tiles(u32 src, u32 dst, u32 width, u32 height);
/* generated wrapper: sprite_repackAndQueueTiles_811F5DC calls its typed function transfer_tiles directly (C values, no guest registers) */
static inline void call_sprite_repackAndQueueTiles_811F5DC_drawCurrentMapName_811F08C(u32 src, u32 dst, u32 width, u32 height) {
    transfer_tiles(src, dst, width, height);
}

enum {
    MAP_NAME_TILE_COUNT = 12,          /* tiles in the map-name text graphic */
    MAP_NAME_VRAM_DEST = 0x6015780     /* VRAM slot of the map name */
};

/* register form: the text renderer reads its extra inputs (destination buffer, tile count,
 * flags, glyph tile table) from the guest registers, which the call must set up first */
static void render_map_name_text(u32 mapBgm) {
    R0 = A_TextScriptMapNames;
    R1 = mapBgm;
    R2 = A_byte_200C620;
    R3 = 0;
    R4 = MAP_NAME_TILE_COUNT;
    R5 = 1;
    R6 = A_textFontGlyphTiles_86A5D60;
    R7 = 0;
    render_text_entry(G(u16, A_TextScriptMapNames), mapBgm, G(Toolkit, A_eToolkit));
}

/* Values the original restores from the stack on return; the callees clobber them. */
typedef struct {
    u32 first, second, third, fourth;
} MapNameSavedRegs;

/* Draw the current map's name into the text graphics buffer, then queue its tiles.
 * Returns the caller's preserved values, which the original restores from the stack. */
static MapNameSavedRegs draw_current_map_name(u32 savedFirst, u32 savedSecond, u32 savedThird, u32 savedFourth) {
    u32 mapBgm = call_getCurrentMapBgm_811F290();

    /* Render the map name for the current BGM's text script. */
    render_map_name_text(mapBgm);

    /* Repack the rendered text and queue it as tiles at the map-name VRAM slot. */
    call_sprite_repackAndQueueTiles_811F5DC_drawCurrentMapName_811F08C(A_byte_200C620, A_eMapNameTextGfxBuffer,
                                            MAP_NAME_VRAM_DEST, MAP_NAME_TILE_COUNT);

    MapNameSavedRegs saved = { savedFirst, savedSecond, savedThird, savedFourth };
    return saved;
}

/* drawCurrentMapName_811F08C: the preserved registers are restored to their entry values. */
Next drawCurrentMapName_811F08C(void) {
    MapNameSavedRegs saved = draw_current_map_name(R4, R5, R6, R7);
    R4 = saved.first;
    R5 = saved.second;
    R6 = saved.third;
    R7 = saved.fourth;
    RETURN_TO_CALLER();
}

/* ── battle_updateCursorPulsate_811F0C8 ── */
EntryResult fetch_table_entry(u32 count, u32 *table_base, u32 entry_index, u16 *out_ptr);
/* generated wrapper: sub_811F184 calls its typed function fetch_table_entry directly (C values, no guest registers) */
static inline void call_sub_811F184(u8 out[2], u8 in6, u8 in7) {
    EntryResult result = fetch_table_entry(in7, G(u32, A_off_811F0F8), in6, G(u16, A_word_3001B2C));
    out[0] = (u8)result.r0;
    out[1] = (u8)result.r1;
}

/* battle_updateCursorPulsate_811F0C8: dispatch on the entity sub-state at r5+4.
 * If sub-state == 8, call sub_811F184 with the bytes at r5+6 / r5+7 and store the
 * results back. Otherwise read the halfword at offset +4 from the constant pool
 * entry pointed to by off_811F0F8[0] and store it into word_3001B2C. */
static void sub_811F0C8_impl(Rec_sub_811F0C8_impl_r5 *r5, u8 *out_bytes) {
    u8 sub_state = r5->unk_04;
    if (sub_state == 8) {
        u8 in6 = r5->unk_06;
        u8 in7 = r5->unk_07;
        call_sub_811F184(out_bytes, in6, in7);
        r5->unk_07 = out_bytes[0];
        r5->unk_06 = out_bytes[1];
    } else {
        Rec_sub_811F0C8_impl_table *table = G(Rec_sub_811F0C8_impl_table, off_811F0F8);
        u16 value = table->unk_04;
        word_3001B2C = value;
    }
}

Next battle_updateCursorPulsate_811F0C8(void) {
    u8 out_bytes[2];
    sub_811F0C8_impl(G(Rec_sub_811F0C8_impl_r5, (u32)R5), out_bytes);
    RETURN_TO_CALLER();
}

/* ── petCommSaveInit_811F11C ── */
EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_event_flag_set(u16 flag) {
    EventFlagByte result = story_flag_test_from_immediate(flag, 6);
    return !((result.value & result.mask) == 0);
}

/* Pet-network save handler. Walks the 8-slot pointer table, writes a default
 * halfword to each slot, stamps a per-state override (unless state byte == 8),
 * and applies the EVENT_PET_COMM_SAVE_DISABLED patch when set. */
void pet_comm_save_init(Rec_pet_comm_save_init_state_addr *state_addr) {
    /* Default: write 0x537F to the slot pointed to by each table entry. */
    for (u32 i = 0; i < 0x20; i += 4) {
        *byte_811F158[i / sizeof(*byte_811F158)] = 0x537F;
    }
    u32 state_byte = state_addr->unk_04;
    if (state_byte != 8) {
        *byte_811F158[state_byte] = 0x7BFE;
    }
    if (call_event_flag_set(0x17)) {
        ST16(LD32(A_byte_811F158 + 0x1C), 0x5A7A);
        ST16(LD32(A_byte_811F158 + 0x18), 0x5A7A);
    }
}

Next petCommSaveInit_811F11C(void) {
    /* Preserve the original's r4 (saved on stack) and call the typed helper.
     * After the call, R0..R3/R4 hold the same values as on entry, matching the
     * original which had r4 = ptr_tbl on entry, used it locally, and then
     * restored the saved r4 on pop. The last flag-setting instruction is
     * `cmp r0, #0x20` from the loop; we mirror that with SET_FLAGS_CMP
     * against a representative value. */
    pet_comm_save_init(G(Rec_pet_comm_save_init_state_addr, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_811F184 ── */
/* Results the typed function hands back to the adapter (r0, r1). */

/* sub_811F184(r0 = out_ptr, r1 = table_base, r2 = entry_index, r3 = count) -> r0, r1
 * While count is above 1, just count down and pass the index through.
 * Otherwise read the table row picked by the toolkit's selector byte, store the
 * halfword at entry_index (or the row's first halfword when that entry is zero),
 * and return the halfword after it with the next index. r5 and r7 are restored
 * by the original's pop, so the adapter does not write them. */
EntryResult fetch_table_entry(u32 count, u32 *table_base, u32 entry_index, u16 *out_ptr) {
    EntryResult res;

    if ((s32)count > 1) {
        res.r0 = count - 1;
        res.r1 = entry_index;
        return res;
    }

    S2001c04 *toolkit_sub = eToolkit.S2001c04_Ptr;
    u32 selector = LD8((uintptr_t)toolkit_sub + 6);
    u32 row = table_base[selector];
    u32 byte_offset = entry_index << 2;

    u16 value = LD16(row + byte_offset);
    if (value != 0) {
        *out_ptr = value;
        res.r0 = LD16(row + byte_offset + 2);
        res.r1 = entry_index + 1;
        return res;
    }

    /* Zero entry: fall back to the row's first halfword. */
    *out_ptr = LD16(row);
    res.r0 = LD16(row + 2);
    res.r1 = 1;
    return res;
}

/* sub_811F184 is a thin adapter: arguments come from r0-r3, results go to r0 and r1. */
Next sub_811F184(void) {
    EntryResult res = fetch_table_entry(R3, G(u32, R1), R2, G(u16, R0));
    R0 = res.r0;
    R1 = res.r1;
    RETURN_TO_CALLER();
}

/* ── startScreen_queueFourCornerArrows_811F1B8 ── */
/* Number of (attr01, attr2) OAM pairs in each block. */
enum { PAIRS_PER_BLOCK = 2 };

struct ParamPair {
    u32 attr01;
    u16 attr2;
};

/* register form: calls sprite_queueOamEntryThunk_802FE28 outside this file, which has no typed C interface yet */
void call_sub_802FE28(u32 a, u16 b) {
    R0 = a;
    R1 = b;
    R2 = 0;
    R3 = 1;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
}

/* Queue one block of OAM pairs: PAIRS_PER_BLOCK consecutive (attr01, attr2)
 * records, each passed to call_sub_802FE28 in order. */
static void load_pairs(const struct ParamPair *block) {
    for (u32 index = 0; index < PAIRS_PER_BLOCK; index++) {
        call_sub_802FE28(block[index].attr01, block[index].attr2);
    }
}

/* Queue the four corner-arrow OAM entries: two pairs from each of two blocks. */
Next startScreen_queueFourCornerArrows_811F1B8(void) {
    load_pairs(G(struct ParamPair, A_dword_811F1F0));
    load_pairs(G(struct ParamPair, A_dword_811F204));
    RETURN_TO_CALLER();
}

/* ── naviSelect_queueFixedOamEntries_811F214 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_sprite_queueOamEntryThunk_802FE28_result_sub_811F214;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result_sub_811F214 call_sprite_queueOamEntryThunk_802FE28_sub_811F214(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result_sub_811F214){ R4, R5, R6, R7 };
}

/* Queue the three fixed OAM entries from the table at dword_811F234.
 * Each 8-byte record is a word (r0) followed by a word (r1); each is queued
 * with notUsed = 0 and list position = 1. */
static void queue_fixed_oam_entries(void) {
    const Rec_dword_811F234 *entry = dword_811F234;
    for (u32 i = 0; i < 3; i++) {
        call_sprite_queueOamEntryThunk_802FE28_sub_811F214(entry->unk_00, entry->unk_04, 0, 1);
        entry += 1;
    }
}

/* naviSelect_queueFixedOamEntries_811F214: no inputs or results. The original's push/pop restores r4-r7,
 * so the adapter writes no output registers. */
Next naviSelect_queueFixedOamEntries_811F214(void) {
    queue_fixed_oam_entries();
    RETURN_TO_CALLER();
}

/* ── replaySpriteFrames_811F24C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_sprite_queueOamEntryThunk_802FE28_result_replaySpriteFrames_811F24C;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result_replaySpriteFrames_811F24C call_sprite_queueOamEntryThunk_802FE28_replaySpriteFrames_811F24C(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result_replaySpriteFrames_811F24C){ R4, R5, R6, R7 };
}

enum {
    REPLAY_FRAME_COUNT_OFFSET = 0xC, /* u8: number of sprite frames to draw */
    REPLAY_MAX_FRAMES = 3,
    REPLAY_FRAME_ENTRY_SIZE = 8      /* two u32 words of OAM data per frame */
};

/* Reveal one more sprite frame (up to 3), then queue an OAM entry for each revealed frame. */
static void replay_sprite_frames(u32 state) {
    u32 count = LD8(state + REPLAY_FRAME_COUNT_OFFSET) + 1;
    if (count <= REPLAY_MAX_FRAMES)
        ST8(state + REPLAY_FRAME_COUNT_OFFSET, count);

    u32 entry = A_dword_811F278;
    s32 index = 0;
    /* The first frame is always queued; the count is only tested after a call. */
    do {
        u32 attr01 = LD32(entry);
        u32 attr2 = LD32(entry + 4);
        call_sprite_queueOamEntryThunk_802FE28_replaySpriteFrames_811F24C(attr01, attr2, 0, 1);
        entry += REPLAY_FRAME_ENTRY_SIZE;
        index++;
    } while (index < (s32)LD8(state + REPLAY_FRAME_COUNT_OFFSET));
}

/* replaySpriteFrames_811F24C(r5 = state block) */
Next replaySpriteFrames_811F24C(void) {
    replay_sprite_frames(R5);
    RETURN_TO_CALLER();
}

/* ── getCurrentMapBgm_811F290 ── */
#define off_811F2B0 0x0811F2B0u

/* Return the BGM id for the current map (0xFF = no BGM assigned). */
static u32 current_map_bgm(GameState *game_state_ptr) {
    u32 map_group  = game_state_ptr->MapGroup;
    u32 map_number = game_state_ptr->MapNumber;

    if (map_group >= MAP_GROUP_REAL_WORLD_START) {
        map_group = map_group - 0x80 + 7;
    }

    u8 *table_addr = G(u8, LD32(off_811F2B0 + (map_group << 2)));
    return table_addr[map_number];
}

/* register form: reads game state pointer from r10 via the toolkit */
static u32 game_state_from_toolkit(void) {
    Toolkit *toolkit = G(Toolkit, R10);
    return LD32((u32)(uintptr_t)toolkit + oToolkit_GameStatePtr);
}

Next getCurrentMapBgm_811F290(void) {
    R0 = current_map_bgm(G(GameState, game_state_from_toolkit()));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_drawAndAdvanceAnimRow_811F508 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r2, r3, r5, r6, r7; } call_battleObject_queueOamFromTableRow_811FAF4_result;
/* register form: generated wrapper: battleObject_queueOamFromTableRow_811FAF4 has no typed C interface yet */
static inline call_battleObject_queueOamFromTableRow_811FAF4_result call_battleObject_queueOamFromTableRow_811FAF4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(battleObject_queueOamFromTableRow_811FAF4);
    return (call_battleObject_queueOamFromTableRow_811FAF4_result){ R0, R2, R3, R5, R6, R7 };
}

anim_table_read_result read_anim_table_byte(u32 index, u8 *table);
/* generated wrapper: battleObject_advanceAnimTableBy0xFF_8120CC8 calls its typed function read_anim_table_byte directly (C values, no guest registers) */
static inline u32 call_battleObject_advanceAnimTableBy0xFF_8120CC8(u32 index, u8 *table) {
    return read_anim_table_byte(index, table).byte;
}

/* Fields of the object (r5) used here */
#define OBJ_ANIM_ROW_811F508    0x0A  /* u8: current row of the animation table */
#define OBJ_ANIM_FRAMES_811F508 0x0B  /* u8: frames left on that row */
#define OBJ_HIDE_811F508        0x10  /* u16: nothing is drawn or animated while nonzero */

/* Draw the object's current animation row, then count down the row's duration.
 * When it runs out, move to the next row and load that row's duration. */
static void draw_and_animate_811F508(Rec_draw_and_animate_811F508_object *object) {
    if (object->unk_10 != 0)
        return;

    u32 row = object->unk_0A;
    u32 next_row = call_battleObject_queueOamFromTableRow_811FAF4(
        0x10 << 16, 0, row, A_byte_811EBD0, 0x40000000).r0;

    u32 frames_left = object->unk_0B - 1;
    object->unk_0B = frames_left;
    if (frames_left != 0)
        return;

    object->unk_0A = next_row;
    u32 duration = call_battleObject_advanceAnimTableBy0xFF_8120CC8(next_row, byte_811EBDA);
    object->unk_0B = duration;
}

/* battleObject_drawAndAdvanceAnimRow_811F508(r5 = object); r7 is left as the OAM queueing call sets it.
 * r4 is preserved for the caller, although the OAM call takes an argument in it. */
Next battleObject_drawAndAdvanceAnimRow_811F508(void) {
    u32 caller_r4 = R4;
    draw_and_animate_811F508(G(Rec_draw_and_animate_811F508_object, R5));
    R4 = caller_r4;
    RETURN_TO_CALLER();
}

/* ── CopyBackgroundTiles_onNaviSelect_811F54C ── */
/* Offsets into the navi-select background work struct (arrives in r5). */
#define BG_SCROLL_TIMER  0xD  /* u8: frames left until the background steps one row */
#define BG_ROW_COUNTER   0xE  /* u8: index of the 32x32 block row being copied */
#define BG_BASE_J        0x10 /* s16: base j coordinate of the copied region */

/* ROM pointer table off_811F5B8: one tile-id array per 32x32 block row. */
#define TILE_ID_TABLE off_811F5B8

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_get_cur_pet_navi(void) {
    return read_cur_pet_navi().navi;
}

/* register form: calls CopyBackgroundTiles outside this file, which has no typed C interface yet;
   its 5th/6th arguments travel in r4/r5, so the helper puts the caller's r4-r7 back afterwards */
static void copy_background_tiles_block(u32 j, u32 i, u32 tileBlock32x32, u32 tileIds,
                                        u32 keepR4, u32 keepR5, u32 keepR6, u32 keepR7) {
    R0 = j;
    R1 = i;
    R2 = tileBlock32x32;
    R3 = tileIds;
    R4 = 9; /* j_size */
    R5 = 2; /* i_size */
    GUEST_CALL(CopyBackgroundTiles);
    R4 = keepR4;
    R5 = keepR5;
    R6 = keepR6;
    R7 = keepR7;
}

/* Scroll the navi select screen's background up by one 32x32 block row:
 *  - decrement the scroll timer at +0xD; when it reaches zero, reload it with
 *    2 and step the row counter at +0xE (never letting it reach 8),
 *  - then copy every block row from the row counter down to 0, taking the
 *    tile ids from the table entry for that row; while a navi is selected on
 *    the PET, row 3 uses the extra (navi-specific) tile table instead.
 * Returns the counter value the final loop decrement consumed (always 0):
 * the original leaves that decrement's flags behind and r3 = value - 1,
 * while r0-r2 hold whatever CopyBackgroundTiles left in them. */
static u32 navi_select_scroll_background(u32 keepR4, Rec_navi_select_scroll_background_work *work, u32 keepR6, u32 keepR7) {
    u32 extraRowTable = 0;
    if (call_get_cur_pet_navi() != 0)
        extraRowTable = 1;

    u32 timer = work->unk_0D;
    timer -= 1;
    work->unk_0D = timer;
    if (timer == 0) {
        work->unk_0D = 2;
        u32 nextRow = (u32)work->unk_0E + 1;
        if (nextRow < 8)
            work->unk_0E = nextRow;
    }

    s32 row = work->unk_0E;
    while (row >= 0) {
        s32 baseJ = work->unk_10;
        u32 tableIndex = row;
        if (row == 3 && extraRowTable != 0)
            tableIndex = 8;
        copy_background_tiles_block(baseJ + 4, 3 + 2 * (u32)row, 0,
                                    TILE_ID_TABLE[tableIndex],
                                    keepR4, (u32)(uintptr_t)work, keepR6, keepR7);
        row--;
    }

    return row + 1;
}

/* CopyBackgroundTiles_onNaviSelect_811F54C(r4, r5 = work struct, r6, r7 preserved) */
Next CopyBackgroundTiles_onNaviSelect_811F54C(void) {
    u32 lastCounter = navi_select_scroll_background(R4, G(Rec_navi_select_scroll_background_work, R5), R6, R7);
    R3 = lastCounter - 1;
    SET_FLAGS_CMP(lastCounter, 1);
    RETURN_TO_CALLER();
}

/* ── sprite_repackAndQueueTiles_811F5DC ── */
/* register form: calls QueueEightWordAlignedGFXTransfer outside this file, which has no typed C interface yet */
static void queue_gfx_transfer(u32 r0_val, u32 r1_val, u32 r2_val) {
    R0 = r0_val;
    R1 = r1_val;
    R2 = r2_val;
    GUEST_CALL(QueueEightWordAlignedGFXTransfer);
}

/* Decompose tile height into 4-row / 2-row / 1-row blocks, copying 8-word
 * rows from a strided source (0x20-byte gap between rows) into a packed
 * destination.  When all rows are done, queue the DMA for the original
 * dimensions. */
void transfer_tiles(u32 src, u32 dst, u32 width, u32 height) {
    u32 height_left = height;
    u32 src_off     = 0;
    u32 dst_off     = 0;
    u32 src_base    = 0;

    while (1) {
        if ((s32)height_left >= 4) {
            /* 4-row block: 2 groups × 4 rows, source stride = 0x100 */
            height_left -= 4;
            for (int group = 0; group < 2; group++) {
                for (int row = 0; row < 4; row++) {
                    for (int i = 0; i < 8; i++) {
                        ST32(dst + dst_off, LD32(src + src_off));
                        dst_off += 4;
                        src_off += 4;
                    }
                    src_off += 0x20; /* inter-row gap in source */
                }
                src_off = src_base + 0x20; /* start next group at second row-set */
            }
            src_base += 0x100;
            src_off = src_base;
        } else if ((s32)height_left >= 2) {
            /* 2-row block: 2 groups × 2 rows, source stride = 0x80 */
            height_left -= 2;
            for (int group = 0; group < 2; group++) {
                for (int row = 0; row < 2; row++) {
                    for (int i = 0; i < 8; i++) {
                        ST32(dst + dst_off, LD32(src + src_off));
                        dst_off += 4;
                        src_off += 4;
                    }
                    src_off += 0x20;
                }
                src_off = src_base + 0x20;
            }
            src_base += 0x80;
            src_off = src_base;
        } else if ((s32)height_left >= 1) {
            /* Single row: 16 contiguous words, no source gap */
            height_left -= 1;
            for (int i = 0; i < 16; i++) {
                ST32(dst + dst_off, LD32(src + src_off));
                dst_off += 4;
                src_off += 4;
            }
            src_base += 0x40;
            src_off = src_base;
        } else {
            /* All rows processed – queue DMA with original parameters */
            queue_gfx_transfer(dst, width, height * 0x40);
            return;
        }
    }
}

/* sprite_repackAndQueueTiles_811F5DC(r0=src, r1=dst, r2=width, r3=height) -> c v r0 r1 r2 r3 */
Next sprite_repackAndQueueTiles_811F5DC(void) {
    transfer_tiles(R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── pet_prepareMenuOnReturn_811F6C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_pet_prepareMenuOnReturn_811F6C0(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Clear the submenu buffer, store the menu state (shifted left 2) in its first byte,
 * and copy the map group into the game state's last-map-group field.
 * The original saves and restores r4 and r5 with push/pop, so they are not written here. */
void prepare_menu_on_return(Toolkit *toolkit) {
    SubMenu *submenu = toolkit->SubmenuPtr;
    call_ZeroFillByWord_pet_prepareMenuOnReturn_811F6C0((uintptr_t)submenu, 0x80);

    u8 *menu_data = ePETMenuData;
    u8 menu_state = menu_data[4];
    submenu->idx_00 = menu_state << 2;

    GameState *game_state = toolkit->GameStatePtr;
    ST16((uintptr_t)game_state + oGameState_LastMapGroup, game_state->MapId);
}

/* pet_prepareMenuOnReturn_811F6C0(r10 = toolkit). r2 is left by ZeroFillByWord,
 * and r4 and r5 are restored to their entry values, so nothing else is written. */
Next pet_prepareMenuOnReturn_811F6C0(void) {
    prepare_menu_on_return(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── petMenu_openSubmenuAndSaveMapGroup_811F6E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_sub_811F6E0(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Clears the submenu block, sets its header bytes (0x10 at offset 0, 1 at offset 0xD),
 * and copies the current map group into the last-map-group field of the game state.
 * toolkit: the battle toolkit pointer (r10).
 * The original saves r4/r5 on entry and restores them before returning, so they are
 * left unchanged; the adapter therefore does not write R4 or R5. */
void init_pet_menu(Toolkit *toolkit) {
    SubMenu *submenu = toolkit->SubmenuPtr;
    call_ZeroFillByWord_sub_811F6E0((uintptr_t)submenu, 0x80);

    submenu->idx_00 = 0x10;
    submenu->YesNoCursor = 1;

    GameState *game_state = toolkit->GameStatePtr;
    ST16((uintptr_t)game_state + oGameState_LastMapGroup, game_state->MapId);
}

/* petMenu_openSubmenuAndSaveMapGroup_811F6E0(r10 = toolkit) -> nothing; r4 and r5 are restored to their entry values */
Next petMenu_openSubmenuAndSaveMapGroup_811F6E0(void) {
    init_pet_menu(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── pet_menuExitToMap_811F708 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void exit_to_map(Toolkit *toolkit);
/* generated wrapper: next_exitToMap_811F728 calls its typed function exit_to_map directly (C values, no guest registers) */
static inline void call_next_exitToMap_811F728(void) {
    exit_to_map(&eToolkit);
}

/* pet_menuExitToMap_811F708: 0811F708-0811F726 THUMB.
 * Runs the exit-to-map sequence, sets the map-fade parameter, and sets the
 * pet menu's exit state. Returns the pet menu data address, which the
 * original leaves in r1. The callee's r2, r3, r5, c and v are left in place
 * by the wrapper call. */
u32 pet_menuExitToMap(Toolkit *toolkit) {
    call_next_exitToMap_811F728();

    /* Map transition: fade parameter 8 in the game state. */
    GameState *gameState = toolkit->GameStatePtr;
    gameState->EnterMapFadeParam1 = 8;

    /* Pet menu state: exit flag 0x14, two cleared bytes, and 3 at the last offset. */
    u8 *petMenu = ePETMenuData;
    *petMenu = 0x14;
    petMenu[1] = 0;
    petMenu[8] = 0;
    petMenu[9] = 3;

    return (u32)(uintptr_t)petMenu;
}

Next pet_menuExitToMap_811F708(void) {
    R1 = pet_menuExitToMap(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── next_exitToMap_811F728 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: toolkit_applyOverlayPalette_80015FC has no typed C interface yet */
static inline void call_toolkit_applyOverlayPalette_80015FC(u32 r0) {
    R0 = r0;
    GUEST_CALL(toolkit_applyOverlayPalette_80015FC);
}

typedef struct { u32 r2, r3; bool c, v; } call_npc_clearAllBusyFlags_809F68C_result;
/* register form: generated wrapper: npc_clearAllBusyFlags_809F68C has no typed C interface yet */
static inline call_npc_clearAllBusyFlags_809F68C_result call_npc_clearAllBusyFlags_809F68C(void) {
    GUEST_CALL(npc_clearAllBusyFlags_809F68C);
    return (call_npc_clearAllBusyFlags_809F68C_result){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 hide_chatbox_visible(Toolkit *toolkit);
/* generated wrapper: chatbox_8040818 calls its typed function hide_chatbox_visible directly (C values, no guest registers) */
static inline void call_chatbox_8040818(void) {
    hide_chatbox_visible(&eToolkit);
}

u32 clear_eflags_bits(u32 mask);
/* generated wrapper: chatbox_clear_eFlags2009F38 calls its typed function clear_eflags_bits directly (C values, no guest registers) */
static inline void call_chatbox_clear_eFlags2009F38(u32 mask) {
    clear_eflags_bits(mask);
}

/* Leave the current map and return to the overworld: request the map-enter
 * game state, reset the render mode, and clear the overlay and chatbox state. */
void exit_to_map(Toolkit *toolkit) {
    /* Main loop jumps to the game-state handler (index 4). */
    u8 *mainJumpIndex = G(u8, toolkit->MainJumptableIndexPtr);
    *mainJumpIndex = 4;

    /* The game-state handler then enters the map (subsystem 0). */
    GameState *gameState = toolkit->GameStatePtr;
    gameState->SubsystemIndex = 0;

    /* Set the render info mode to 0x40. */
    RenderInfo *renderInfo = toolkit->RenderInfoPtr;
    renderInfo->LCDControl = 0x40;

    /* Apply overlay palette 6, clear NPC busy flags, and reset the chatbox. */
    call_toolkit_applyOverlayPalette_80015FC(6);
    call_npc_clearAllBusyFlags_809F68C();
    call_chatbox_8040818();
    call_chatbox_clear_eFlags2009F38(0x40);
}

/* Entry point: r10 holds the toolkit pointer. */
Next next_exitToMap_811F728(void) {
    exit_to_map(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battle_resetAndInitScene ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 scratch_a, scratch_b, scene_arg, scratch_c, scratch_d, toolkit_ptr, scratch_e, scratch_f; } call_mainState_resetGameAndGoto28_8005524_result;
/* register form: generated wrapper: mainState_resetGameAndGoto28_8005524 has no typed C interface yet */
static inline call_mainState_resetGameAndGoto28_8005524_result call_mainState_resetGameAndGoto28_8005524(u32 r4, u32 r5, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(mainState_resetGameAndGoto28_8005524);
    return (call_mainState_resetGameAndGoto28_8005524_result){ R2, R3, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 init_result_a, init_value, init_result_c, init_result_d; bool z, n, c, v; } call_battle_initScene_8129248_result;
/* register form: generated wrapper: battle_initScene_8129248 has no typed C interface yet */
static inline call_battle_initScene_8129248_result call_battle_initScene_8129248(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_initScene_8129248);
    return (call_battle_initScene_8129248_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    SUBMENU_STATE_BATTLE_SCENE_START = 0x18
};

/* Reset the game state, then point the submenu state byte at its new state and run
 * the scene init. Returns the second result value of the scene init, which the
 * entry hands back to its caller. */
static u32 reset_and_init_scene_value(u32 saved_a, u32 scene_arg_in, u32 saved_c, u32 saved_d, u32 saved_e, u32 saved_f, u32 saved_g) {
    /* The reset may change the scene argument it hands on. */
    call_mainState_resetGameAndGoto28_8005524_result after_reset =
        call_mainState_resetGameAndGoto28_8005524(saved_a, scene_arg_in, saved_c, saved_d, saved_e, saved_f, saved_g);

    /* Set the submenu state byte of the toolkit. */
    SubMenu *submenu = eToolkit.SubmenuPtr;
    submenu->idx_00 = SUBMENU_STATE_BATTLE_SCENE_START;

    /* Initialise the battle scene with the value the reset left behind. */
    call_battle_initScene_8129248_result scene = call_battle_initScene_8129248(after_reset.scene_arg);
    return scene.init_value;
}

void reset_and_init_scene(u32 saved_a, u32 scene_arg_in, u32 saved_c, u32 saved_d, u32 saved_e, u32 saved_f, u32 saved_g) {
    reset_and_init_scene_value(saved_a, scene_arg_in, saved_c, saved_d, saved_e, saved_f, saved_g);
}

/* battle_resetAndInitScene: r4 r5 r6 r7 r9 r11 r12 lr in -> r0 r1 nz c v out */
Next battle_resetAndInitScene(void) {
    u32 scene_value = reset_and_init_scene_value(R4, R5, R6, R7, R9, R11, R12);
    R1 = scene_value;
    RETURN_TO_CALLER();
}

/* ── SubMenuControl ── */
/* Screen ids of the pause ("sub") menu. The submenu state stores the id as a
 * byte offset into the screen handler jump table, so the ids step by 4; the
 * table's remaining slots (0x34..0x48) are NULL and are never selected. */
enum SubmenuScreen {
    SUBMENU_CHIP_FOLDER = 0x00, /* chip folder  (HandleChipFolderMenu8123434) */
    SUBMENU_SUB_CHIP    = 0x04, /* sub chips    (DispatchSubChipMenu8123F5C)  */
    SUBMENU_LIBRARY     = 0x08, /* library      (HandleLibraryMenu8124B3C)    */
    SUBMENU_MEGAMAN     = 0x0C, /* MegaMan page (HandleMegaManStatusMenu8126B4C) */
    SUBMENU_EMAIL       = 0x10, /* e-mail       (HandleEmailMenu81279F8)      */
    SUBMENU_KEY_ITEMS   = 0x14, /* key items    (HandleKeyItemMenu8128730)    */
    SUBMENU_COMM        = 0x18, /* comm menu    (HandleCommMenu81291E8)       */
    SUBMENU_SAVE        = 0x1C, /* save screen  (HandleSaveMenu8132B88)       */
    SUBMENU_UNK_20      = 0x20, /* unidentified (battleObject_dispatchUpdateByState_8133200) */
    SUBMENU_UNK_24      = 0x24, /* unidentified (beastsp_dispatchHandler_81356D4) */
    SUBMENU_UNK_28      = 0x28, /* unidentified (battleObject_runBeastSpFunction_8136DE0) */
    SUBMENU_UNK_2C      = 0x2C, /* unidentified (battle_runStateHandler) */
    SUBMENU_UNK_30      = 0x30  /* unidentified (sub_8128CBC) */
};

/* register form: calls GetRNG outside this file, which has no typed C interface yet */
static void advance_rng(void) {
    GUEST_CALL(GetRNG); /* rolled value is discarded; the call just steps the RNG */
}

/* register form: dispatches to a submenu screen handler outside this file,
 * which has no typed C interface yet. The callee is chosen from a jump table
 * at runtime and expects the submenu state pointer in r5 plus two words from
 * SubMenuControl's caller in r2/r3 — a convention no typed C call can express.
 * The handlers are also free to clobber r4-r7: the original push {r4-r7,lr}s
 * them before the dispatch and pop {r4-r7,pc}s them at the end, so park the
 * caller's r4-r7 (and lr, as the push does) on the guest stack and restore
 * them afterwards. */
static void run_screen_handler(u8 screen, u32 submenu, u32 handler_arg2, u32 handler_arg3) {
    SP -= 20;
    ST32(SP,      R4);
    ST32(SP + 4,  R5);
    ST32(SP + 8,  R6);
    ST32(SP + 12, R7);
    ST32(SP + 16, LR);

    R1 = screen; /* screen id, as the table lookup leaves it for the callee */
    R2 = handler_arg2;
    R3 = handler_arg3;
    R5 = submenu;

    switch (screen) {
    case SUBMENU_CHIP_FOLDER: GUEST_CALL(HandleChipFolderMenu8123434); break;
    case SUBMENU_SUB_CHIP:    GUEST_CALL(DispatchSubChipMenu8123F5C); break;
    case SUBMENU_LIBRARY:     GUEST_CALL(HandleLibraryMenu8124B3C); break;
    case SUBMENU_MEGAMAN:     GUEST_CALL(HandleMegaManStatusMenu8126B4C); break;
    case SUBMENU_EMAIL:       GUEST_CALL(HandleEmailMenu81279F8); break;
    case SUBMENU_KEY_ITEMS:   GUEST_CALL(HandleKeyItemMenu8128730); break;
    case SUBMENU_COMM:        GUEST_CALL(HandleCommMenu81291E8); break;
    case SUBMENU_SAVE:        GUEST_CALL(HandleSaveMenu8132B88); break;
    case SUBMENU_UNK_20:      GUEST_CALL(battleObject_dispatchUpdateByState_8133200); break;
    case SUBMENU_UNK_24:      GUEST_CALL(beastsp_dispatchHandler_81356D4); break;
    case SUBMENU_UNK_28:      GUEST_CALL(battleObject_runBeastSpFunction_8136DE0); break;
    case SUBMENU_UNK_2C:      GUEST_CALL(battle_runStateHandler); break;
    case SUBMENU_UNK_30:      GUEST_CALL(sub_8128CBC); break;
    default: break; /* remaining table slots are NULL; never selected in-game */
    }

    R4 = LD32(SP);
    R5 = LD32(SP + 4);
    R6 = LD32(SP + 8);
    R7 = LD32(SP + 12);
    SP += 20; /* the original pops the saved lr straight into pc */
}

/* One frame of the pause menu: run the handler of the screen named by the
 * submenu state, then step the RNG — unless the comm screen sits in one of two
 * states (its second screen id reads "comm" or "save") that leave the RNG
 * stream alone. handler_arg2/3 are the words the screen handlers read from
 * r2/r3; they come straight from SubMenuControl's caller and are handed
 * through untouched. */
static void update_submenu(Toolkit *toolkit, u32 handler_arg2, u32 handler_arg3) {
    SubMenu *submenu = toolkit->SubmenuPtr; /* submenu state */

    run_screen_handler(submenu->idx_00, (uintptr_t)submenu, handler_arg2, handler_arg3);

    /* The handler may have switched screens mid-frame, so look again. */
    if (submenu->idx_00 == SUBMENU_COMM) {
        u8 second = submenu->JumpOffset01; /* second screen id, same encoding */
        if (second == SUBMENU_COMM || second == SUBMENU_SAVE)
            return;
    }

    advance_rng();
}

/* SubMenuControl(r10 = toolkit); r8-r12 pass through the screen handler,
 * r4-r7 are returned to the caller unchanged. */
Next SubMenuControl(void) {
    update_submenu(G(Toolkit, R10), R2, R3);
    RETURN_TO_CALLER();
}

/* ── IsButtonPressed ── */
/* Joypad state: the Pressed field of the joypad block that the toolkit points to.
 * Returns the 16-bit pressed-button bitmask. */
u32 read_pressed_buttons(void) {
    Joypad *joypad = eToolkit.JoypadPtr;
    return joypad->Pressed;
}

/* IsButtonPressed(button mask) -> pressed buttons, flags from mask & pressed */
Next IsButtonPressed(void) {
    R1 = read_pressed_buttons();
    SET_FLAGS_NZ(R0 & R1);
    RETURN_TO_CALLER();
}

/* ── menu_adjustCursorOrValue_811F7F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_menu_adjustCursorOrValue_811F7F8(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

enum {
    MENU_KEY_R    = 0x100,
    MENU_KEY_L    = 0x200,
    MENU_KEY_UP   = 0x40,
    MENU_KEY_DOWN = 0x80,

    MENU_MUTE_CURSOR_SOUND = 2,     /* bit of the mode argument; its other bits enable wrapping */

    /* halfword fields of a menu, relative to r5 + menu offset */
    MENU_ENTRY_COUNT = 0x1E,
    MENU_CURSOR_ROW  = 0x20,
    MENU_SCROLL_TOP  = 0x24
};


static s32 scroll_up(s32 scroll, s32 step) {
    return scroll > step ? scroll - step : 0;
}

/* Move the cursor and scroll position of a list menu according to the pressed keys. */
MenuCursorResult adjust_menu_cursor(u32 keys, u32 options, u32 mode,
                                           u32 menuOffset, u32 base) {
    Rec_adjust_menu_cursor_menu *menu = G(Rec_adjust_menu_cursor_menu, base + menuOffset);
    /* options: visible row count, plus bits 6 and 7 which disable inputs */
    bool pagingDisabled = (options >> 7) != 0;
    bool steppingDisabled = ((options << 1) >> 7) != 0;
    s32 lastRow = (options & ~0xC0u) - 1;
    s32 pageSize = lastRow + 1;
    u32 wrap = mode & ~MENU_MUTE_CURSOR_SOUND;

    s32 entryCount = menu->unk_1E;
    s32 oldCursor = menu->unk_20;
    s32 oldScroll = menu->unk_24;
    s32 cursor = oldCursor;
    s32 scroll = oldScroll;
    u32 paged = 0;

    if (!pagingDisabled && (keys & MENU_KEY_L)) {
        paged = 1;
        scroll = scroll_up(scroll, pageSize);
    } else {
        bool movedPastTop = false;

        if (!steppingDisabled && (keys & MENU_KEY_UP)) {
            cursor -= 1;
            if (cursor < 0) {
                movedPastTop = true;
                cursor = 0;
                if (wrap != 0 && scroll == 0) {
                    /* wrap around to the bottom of the list */
                    cursor = lastRow;
                    scroll = entryCount - 1 - lastRow + 1;
                }
                scroll = scroll_up(scroll, 1);
            }
        }

        /* R and Down are still checked unless Up ran off the top row */
        if (!movedPastTop) {
            s32 lastEntry = entryCount - 1;
            s32 scrollStep = 0;
            bool scrollDown = false;

            if (!pagingDisabled && (keys & MENU_KEY_R)) {
                paged = 1;
                scrollStep = pageSize;
                scrollDown = true;
            } else if (!steppingDisabled && (keys & MENU_KEY_DOWN)) {
                if (lastEntry >= lastRow)
                    lastEntry = lastRow;
                cursor += 1;
                if (cursor > lastEntry) {
                    cursor = lastEntry;
                    scrollStep = 1;
                    scrollDown = true;
                }
            }

            /* only lists that fill the window can scroll */
            if (scrollDown && lastEntry >= lastRow) {
                s32 maxScroll = entryCount - lastRow - 1;

                scroll += scrollStep;
                if (scroll > maxScroll) {
                    scroll = maxScroll;
                    if (wrap != 0) {
                        /* wrap around to the top of the list */
                        cursor = 0;
                        scroll = 0;
                    }
                }
            }
        }
    }

    u32 moved = 0;
    if (cursor != oldCursor || scroll != oldScroll) {
        if (!(mode & MENU_MUTE_CURSOR_SOUND))
            call_PlaySoundEffect_menu_adjustCursorOrValue_811F7F8(SOUND_MENU_CUR_MOVE, cursor);
        moved = 0xFF;
    }

    menu->unk_20 = cursor;
    menu->unk_24 = scroll;

    MenuCursorResult result = {
        moved, paged, cursor, scroll, lastRow, wrap
    };
    return result;
}

/* menu_adjustCursorOrValue_811F7F8(r0 = keys, r1 = options, r2 = mode, r3 = menu offset,
 * r5 = menu base) -> r0 = moved, r1 = paged, r2 = cursor, r3 = scroll, r9, r12 */
Next menu_adjustCursorOrValue_811F7F8(void) {
    MenuCursorResult result = adjust_menu_cursor(R0, R1, R2, R3, R5);
    R0 = result.moved;
    R1 = result.paged;
    R2 = result.cursor, R3 = result.scroll;
    R9 = result.lastRow, R12 = result.wrap;
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── submenu_moveGridCursor ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5, r10; } call_PlaySoundEffect_result_submenu_moveGridCursor;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_submenu_moveGridCursor call_PlaySoundEffect_submenu_moveGridCursor(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_submenu_moveGridCursor){ R1, R2, R3, R5, R10 };
}

#define MENU_KEY_R_submenu_moveGridCursor     0x100u
#define MENU_KEY_L_submenu_moveGridCursor     0x200u
#define MENU_KEY_UP_submenu_moveGridCursor    0x040u
#define MENU_KEY_DOWN_submenu_moveGridCursor  0x080u
#define MENU_PAGE_STEP 5u

typedef struct {
    u32 result;        /* r0: 0xFF if the cursor or scroll moved, else 0 */
    u32 visible_last;  /* r9: (arg1 & ~0x80) - 1 */
    u32 wrap_flag;     /* r12: the entry r2, unchanged */
    SubMenu *base;          /* r5: the entry r5 (the original's pop restores it) */
} GridCursorMove;

/* Scroll back by step, stopping at the top (signed compare, as the original's bgt). */
static u32 scroll_back(u32 scroll, u32 step) {
    if ((s32)scroll > (s32)step)
        return scroll - step;
    return 0;
}

static GridCursorMove move_grid_cursor(u32 keys, u32 arg1, u32 wrap_enabled,
                                       SubMenu *base, u32 offset) {
    GridCursorMove out;
    u32 visible_last = (arg1 & ~0x80u) - 1;
    u32 item_last = LD16((u32)(uintptr_t)base + 0x1E + offset) - 1;
    u32 cursor = LD16((u32)(uintptr_t)base + 0x20 + offset);
    u32 scroll = LD16((u32)(uintptr_t)base + 0x24 + offset);
    u32 old_cursor = cursor;
    u32 old_scroll = scroll;
    u32 store_base = (u32)(uintptr_t)base;
    bool paging = (arg1 >> 7) == 0;   /* bit 7 of arg1 disables the L/R page keys */
    bool page_wanted = false;
    u32 page_step = 0;
    u32 page_last = item_last;
    bool moved;

    if (paging && (keys & MENU_KEY_L_submenu_moveGridCursor)) {
        /* L: page up */
        scroll = scroll_back(scroll, MENU_PAGE_STEP);
    } else if ((keys & MENU_KEY_UP_submenu_moveGridCursor) && cursor < 1) {
        /* Up at the top of the window: scroll up by 1, or wrap to the bottom */
        cursor = 0;
        if (wrap_enabled != 0 && scroll == 0) {
            cursor = visible_last;
            scroll = item_last - visible_last + 1;
        }
        scroll = scroll_back(scroll, 1);
    } else {
        if (keys & MENU_KEY_UP_submenu_moveGridCursor)
            cursor -= 1;

        if (paging && (keys & MENU_KEY_R_submenu_moveGridCursor)) {
            /* R: page down */
            page_wanted = true;
            page_step = MENU_PAGE_STEP;
        } else if (keys & MENU_KEY_DOWN_submenu_moveGridCursor) {
            page_last = ((s32)item_last < (s32)visible_last) ? item_last : visible_last;
            cursor += 1;
            if ((s32)cursor > (s32)page_last) {
                /* Past the last visible row: clamp and scroll down by 1 */
                cursor = page_last;
                page_wanted = true;
                page_step = 1;
            }
        }
    }

    if (page_wanted && (s32)page_last >= (s32)visible_last) {
        /* Only scroll when the list is longer than the window */
        u32 max_scroll = item_last - visible_last;
        u32 next_scroll = scroll + page_step;
        if ((s32)next_scroll <= (s32)max_scroll) {
            scroll = next_scroll;
        } else {
            scroll = max_scroll;
            if (wrap_enabled != 0) {
                cursor = 0;
                scroll = 0;
            }
        }
    }

    moved = (cursor != old_cursor) || (scroll != old_scroll);
    out.result = 0;
    if (moved) {
        call_PlaySoundEffect_result_submenu_moveGridCursor snd = call_PlaySoundEffect_submenu_moveGridCursor(SOUND_MENU_CUR_MOVE, cursor);
        /* The sound routine returns r2 and r5 for the stores; r3 comes back as the
         * scroll value the original passed in, so scroll is kept as it is. */
        cursor = snd.r2;
        store_base = snd.r5;
        out.result = 0xFF;
    }

    ST16(store_base + 0x20 + offset, cursor);
    ST16(store_base + 0x24 + offset, scroll);

    out.visible_last = visible_last;
    out.wrap_flag = wrap_enabled;
    out.base = base;
    return out;
}

Next submenu_moveGridCursor(void) {
    GridCursorMove out = move_grid_cursor(R0, R1, R2, G(SubMenu, R5), R3);
    R0 = out.result;
    R5 = (u32)(uintptr_t)out.base;
    R9 = out.visible_last;
    R12 = out.wrap_flag;
    RETURN_TO_CALLER();
}

/* ── menu_moveCursorLeftRight_811FA0C ── */
/* D-pad bits that step the cursor backwards / forwards in the shared body */
#define CURSOR_KEY_PREVIOUS 0x20 /* Left */
#define CURSOR_KEY_NEXT     0x10 /* Right */

/* Bit of the cursor flags that allows vertical movement; cleared for a
 * horizontal-only menu. */
enum {
    CURSOR_FLAG_VERTICAL_MOVE = 2,
};

/* Flags for the shared cursor mover: the caller's flags with vertical movement off. */
static u32 horizontal_only_cursor_flags(u32 flags) {
    return flags & ~CURSOR_FLAG_VERTICAL_MOVE;
}

/* register form: the shared body menu_moveCursor_811FA36 takes its parameters in a
 * guest stack frame built here (SP-relative stores), and itself releases that frame
 * and pops the caller's saved registers and the return address from it, so the
 * frame, the saved registers and the register-passed arguments cannot be expressed
 * as C values. */
void move_cursor_left_right(u32 flags, u32 stack_arg) {
    u32 return_address = LR;

    /* saved registers, popped by the shared body */
    SP -= 20;
    ST32(SP, R4);
    ST32(SP + 4, R5);
    ST32(SP + 8, R6);
    ST32(SP + 12, R7);
    ST32(SP + 16, return_address);

    /* parameters of the shared body */
    SP -= 0x10;
    ST32(SP + 8, stack_arg);
    ST32(SP, CURSOR_KEY_PREVIOUS);
    ST32(SP + 4, CURSOR_KEY_NEXT);
    ST32(SP + 0xC, flags);          /* unmodified copy of the flags */

    R2 = horizontal_only_cursor_flags(flags);
    R4 = 2;
    GUEST_CALL(menu_moveCursor_811FA36);

    LR = return_address;
}

/* menu_moveCursorLeftRight_811FA0C: move a menu cursor with Left/Right.
 * The first, second and fourth arguments go to the shared body unchanged;
 * the third argument is the flags word. */
Next menu_moveCursorLeftRight_811FA0C(void) {
    move_cursor_left_right(R2, R3);
    RETURN_TO_CALLER();
}

/* ── menu_moveCursorUpDown_811FA22 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r10; } call_PlaySoundEffect_result_menu_moveCursorUpDown_811FA22;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_menu_moveCursorUpDown_811FA22 call_PlaySoundEffect_menu_moveCursorUpDown_811FA22(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_menu_moveCursorUpDown_811FA22){ R1, R2, R3, R4, R10 };
}

#define CURSOR_NO_SOUND 2 /* option bit: move silently (not part of the wrap setting) */

typedef struct {
    u32 index; /* new cursor position */
    u32 r1;    /* leftovers the original returns in r1-r3 */
    u32 r2;
    u32 r3;
} CursorMove;

/* Step a menu cursor back or forward according to the keys, wrapping around the
 * ends if `wrap` is non-zero (else stopping there). Plays the cursor sound when
 * the cursor moved, unless the options ask for silence. */
static CursorMove move_cursor(u32 keys, u32 count, u32 wrap, u32 index,
                              u32 prevKeys, u32 nextKeys, u32 startIndex, u32 options) {
    CursorMove result;
    u32 cursor = index;
    u32 lastLoaded = prevKeys; /* the value left in r3 */
    bool moved = false;

    if (keys & prevKeys) {
        cursor--;
        if ((s32)cursor >= 0) {
            moved = true;
        } else {
            /* past the first entry: go to the last one, or to the first if not wrapping */
            cursor = (wrap != 0) ? count - 1 : 0;
            lastLoaded = startIndex;
            moved = cursor != startIndex;
        }
    } else {
        lastLoaded = nextKeys;
        if (keys & nextKeys) {
            cursor++;
            if ((s32)cursor < (s32)count) {
                moved = true;
            } else if (wrap != 0) {
                cursor = 0;
                lastLoaded = startIndex;
                moved = cursor != startIndex;
            } else {
                cursor--; /* stay on the last entry */
            }
        }
    }

    result.index = cursor;
    result.r1 = count;
    result.r2 = wrap;
    result.r3 = lastLoaded;

    if (moved) {
        result.r1 = CURSOR_NO_SOUND;
        if (!(options & CURSOR_NO_SOUND)) {
            /* the sound call keeps r1 and r3, but changes r2 */
            result.r2 = call_PlaySoundEffect_menu_moveCursorUpDown_811FA22(SOUND_MENU_CUR_MOVE, wrap).r2;
        }
    }
    return result;
}

/* Up/Down cursor mover: Up steps back, Down steps forward. */
static CursorMove move_cursor_up_down(u32 keys, u32 count, u32 options, u32 index) {
    return move_cursor(keys, count, options & ~(u32)CURSOR_NO_SOUND, index,
                       0x40 /* Up */, 0x80 /* Down */, index, options);
}

/* Shared body entered by the other cursor movers, with their key masks,
 * starting index and options already stored in their stack frame. */
static CursorMove move_cursor_with_frame(u32 keys, u32 count, u32 wrap, u32 index, u32 frame) {
    u32 prevKeys = LD32(frame);
    u32 nextKeys = LD32(frame + 4);
    u32 startIndex = LD32(frame + 8);
    u32 options = LD32(frame + 0xC);

    return move_cursor(keys, count, wrap, index, prevKeys, nextKeys, startIndex, options);
}

/* menu_moveCursorUpDown_811FA22(r0 = keys, r1 = count, r2 = options, r3 = index) -> r0 = new index */
Next menu_moveCursorUpDown_811FA22(void) {
    CursorMove r = move_cursor_up_down(R0, R1, R2, R3);
    R0 = r.index;
    R1 = r.r1;
    R2 = r.r2;
    R3 = r.r3;
    RETURN_TO_CALLER();
}

/* menu_moveCursor_811FA36(r0 = keys, r1 = count, r2 = wrap, r3 = index; frame at sp) -> r0 = new index */
Next menu_moveCursor_811FA36(void) {
    CursorMove r = move_cursor_with_frame(R0, R1, R2, R3, SP);
    R0 = r.index;
    R1 = r.r1;
    R2 = r.r2;
    R3 = r.r3;
    SP += 0x10;
    RETURN_POP_FRAME(0xF0);
}

/* ── object_computeAndQueueOamEntry_811FA98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; bool z, n, c, v; } call_sprite_queueOamEntryThunk_802FE28_result_object_computeAndQueueOamEntry_811FA98;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result_object_computeAndQueueOamEntry_811FA98 call_sprite_queueOamEntryThunk_802FE28_object_computeAndQueueOamEntry_811FA98(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result_object_computeAndQueueOamEntry_811FA98){ R0, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Division through the BIOS (SWI 6). The original reads only the quotient; the
 * remainder and absolute quotient the BIOS leaves in r1/r3 are discarded by the pop. */
/* register form: SWI 6 takes numerator in r0 and denominator in r1, returns the quotient in r0 */
static u32 bios_div(u32 numerator, u32 denominator) {
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R0;
}

/* Queue one OAM entry for an object past the origin line. The sprite's offset scales
 * with numerator / (layer - origin). Returns the thunk's r0 if queued, else attr01 unchanged. */
static u32 compute_and_queue_oam_entry(u32 attr01, u32 packed, u32 layer, u32 scale,
                                       u32 origin, u32 attr2Base, u32 numerator) {
    u32 ratio, scaledOffset, lowHalf, newAttr01, attr2, byteHi, byteLo;

    /* Skip when attr01 is negative (signed) or layer is not past the origin (signed). */
    if ((s32)attr01 < 0 || (s32)layer <= (s32)origin)
        return attr01;

    ratio = bios_div(numerator << 16, (layer - origin) << 4);
    scaledOffset = (ratio * scale) >> 12;

    lowHalf = attr01 & 0xFFFF;
    newAttr01 = (attr01 & 0xFFFF0000u) | (lowHalf + scaledOffset) | 0x8000u;

    attr2 = attr2Base | ((packed >> 16) << 10);
    byteHi = (packed & 0xFFFF) >> 8;
    byteLo = packed & 0xFF;

    return call_sprite_queueOamEntryThunk_802FE28_object_computeAndQueueOamEntry_811FA98(newAttr01, attr2, byteHi, byteLo).r0;
}

/* object_computeAndQueueOamEntry_811FA98(r0 = attr01, r1 = packed, r2 = layer, r3 = scale,
 * r4 = origin, r6 = attr2Base, r7 = numerator) -> r0, nz, c, v */
Next object_computeAndQueueOamEntry_811FA98(void) {
    u32 packed = R1;
    /* All ones when r0 < 0 (signed), else zero; selects the operands without branching. */
    u32 negMask = 0u - (u32)((s32)R0 < 0);

    /* Flags the skip path leaves: CMP r0,#0 if r0 < 0, else CMP r2,r4. Set before the call
     * so a queued entry's flags come from the callee. */
    SET_FLAGS_CMP((R0 & negMask) | (R2 & ~negMask), R4 & ~negMask);

    /* r1 on the skip path; the call overwrites it when an entry is queued. */
    R1 = (packed & 0xFFFF) >> 8;
    R0 = compute_and_queue_oam_entry(R0, packed, R2, R3, R4, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battleObject_queueOamFromTableRow_811FAF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r7; } call_sprite_queueOamEntryThunk_802FE28_result_battleObject_queueOamFromTableRow_811FAF4;
void forward_to_sprite_queueOamEntry(void);
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 runs its typed function forward_to_sprite_queueOamEntry directly (the adapter's statements, no GUEST_CALL) */
static inline call_sprite_queueOamEntryThunk_802FE28_result_battleObject_queueOamFromTableRow_811FAF4 call_sprite_queueOamEntryThunk_802FE28_battleObject_queueOamFromTableRow_811FAF4(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    forward_to_sprite_queueOamEntry();
    return (call_sprite_queueOamEntryThunk_802FE28_result_battleObject_queueOamFromTableRow_811FAF4){ R7 };
}

#define ROW_BLINK_FLAG  0x80000000u  /* row bit 31: flicker, hidden one frame in every four */
#define ROW_REPEAT_LAST 0xFFFF       /* table entry: hold the previous row */

/* register form: r7 holds the next row across the OAM thunk, and the value in r7 after the
 * call is this function's result, so r7 must be loaded before the call and restored after. */
static u32 queue_oam_keeping_row(u32 attr01, u32 attr2, u32 layer, u32 position, u32 next_row) {
    u32 saved_r7 = R7;
    u32 result;

    R7 = next_row;
    result = call_sprite_queueOamEntryThunk_802FE28_battleObject_queueOamFromTableRow_811FAF4(attr01, attr2, layer, position).r7;
    R7 = saved_r7;
    return result;
}

/* Queue the sprite for one row of a u16 tile table and return the following row number.
 *
 * coords:  OAM attributes 0/1, merged with extra_attr; negative means draw nothing
 * packed:  bits 0-7 list position, bits 8-15 layer, bits 16-31 palette bits for attribute 2
 * row:     table row, plus ROW_BLINK_FLAG
 *
 * If nothing is drawn, the current row is returned and *leftover_r1 receives the value the
 * original leaves in r1. If the sprite is queued, *leftover_r1 is not written, so r1 stays
 * as the queueing routine left it. */
static u32 queue_oam_from_table_row(u32 coords, u32 packed, u32 row, u32 table,
                                    u32 extra_attr, Toolkit *toolkit, u32 *leftover_r1) {
    u32 palette = packed >> 16;
    u32 layer = (packed & 0xFFFF) >> 8;
    u32 position = packed & 0xFF;
    u32 current_row = row & ~ROW_BLINK_FLAG;
    u32 offset, tile, next_row;

    if ((s32)coords < 0) {
        *leftover_r1 = layer;
        return current_row;
    }

    if (row & ROW_BLINK_FLAG) {
        u32 frame = LD16(toolkit->CurFramePtr);
        if ((frame & 3) == 0) {
            *leftover_r1 = 3;
            return current_row;
        }
    }

    offset = row << 1;  /* the blink flag shifts out */
    tile = LD16(table + offset);
    if (tile == ROW_REPEAT_LAST) {
        offset -= 2;
        tile = LD16(table + offset);
    } else if (tile == 0) {
        /* end of the animation: wrap to the first row */
        tile = LD32(table);
        offset = 0;
    }
    next_row = (offset >> 1) + 1;

    return queue_oam_keeping_row(coords | extra_attr, tile | (palette << 10), layer, position,
                                 next_row);
}

/* battleObject_queueOamFromTableRow_811FAF4(r0 = coords, r1 = packed attributes, r2 = row,
 * r3 = tile table, r4 = extra attributes) -> r0 = next row */
Next battleObject_queueOamFromTableRow_811FAF4(void) {
    R0 = queue_oam_from_table_row(R0, R1, R2, R3, R4, G(Toolkit, R10), &R1);
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── submenu_ConfirmExitAndFade_811FB64 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7, r10; } call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R2, R4, R5, R6, R7, R10 };
}

typedef struct { u32 r0, r1, r2, r3, r5; bool z, n, c, v; } call_SetScreenFade_result;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result call_SetScreenFade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result){ R0, R1, R2, R3, R5, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* submenu_ConfirmExitAndFade_811FB64: 0811FB64-0811FB78 THUMB
 * Stores the chosen menu entry, plays the exit-submenu sound, and starts the screen fade.
 * r2 passes through unchanged to PlaySoundEffect, as in the original. */
static void submenu_confirm_exit_and_fade(u8 selection, SubMenu *menu, u32 r2) {
    menu->JumpOffset01 = selection;                    /* remember the selection in the menu struct */
    call_PlaySoundEffect(SOUND_EXIT_SUBMENU, r2);
    call_SetScreenFade(0xC, 0x10);               /* fade the screen */
}

/* Thin adapter: r0 = selection, r2 = pass-through, r5 = menu struct pointer. */
Next submenu_ConfirmExitAndFade_811FB64(void) {
    submenu_confirm_exit_and_fade((u8)R0, G(SubMenu, R5), R2);
    RETURN_TO_CALLER();
}

/* ── clearS2001c04Byte6_811FB78 ── */
/* Zero one byte of the S2001c04 work area, at the given offset into that
 * block. The S2001c04 struct has no bn6f field name for offset 6, so the
 * offset is passed in rather than written as a bare number in the access. */
static void clear_s2001c04_field_byte(u32 field_offset) {
    S2001c04 *s2001c04 = eToolkit.S2001c04_Ptr;
    ST8((uintptr_t)s2001c04 + field_offset, 0);
}

/* clearS2001c04Byte6_811FB78() -> nothing (zeroes byte 6 of the S2001c04 block) */
Next clearS2001c04Byte6_811FB78(void) {
    clear_s2001c04_field_byte(6);   /* 6: unnamed S2001c04 field, no bn6f name at this offset */
    RETURN_TO_CALLER();
}

/* ── getKeyedTableEntry_811FB84 ── */
/* getKeyedTableEntry_811FB84: look up an ID in one of five key tables and hand back the
 * pointer stored for it. tableIndex selects a (key list, slot-list table)
 * pair from two parallel tables of pointers; the key list is a series of
 * word-sized IDs terminated by 0xFFFFFFFF. When the key is found, the
 * pointer list at the same position is indexed by the slot number taken
 * from byte 6 of the toolkit's S2001c04 struct (r10) and that word is the
 * result. A key of 0xFFFFFFFF finds nothing and yields 0xFFFFFFFF.
 * r2/r3 end on whatever the scan last left there; r4-r7 are only pushed
 * and popped by the original, so they pass through unchanged. */
typedef struct {
    u32 value;      /* -> r0: slot pointer, or 0xFFFFFFFF if not found */
    u32 lastKey;    /* -> r2: key word the scan ended on */
    u32 slotList;   /* -> r3: slot-pointer list selected on a match */
    u32 r4, r5, r6, r7; /* pass-through: the original pops these back */
} KeyLookup;

static KeyLookup find_key_entry(u32 key, u32 tableIndex, u32 inR4, u32 inR5, u32 inR6, u32 inR7, Toolkit *toolkit) {
    KeyLookup out;
    out.r4 = inR4;
    out.r5 = inR5;
    out.r6 = inR6;
    out.r7 = inR7;

    u32 tableOffset = tableIndex << 2;
    u32 keyList = off_811FBBC[tableOffset / sizeof(*off_811FBBC)];
    u32 slotListTable = off_811FBD4[tableOffset / sizeof(*off_811FBD4)];

    u32 offset = 0;
    u32 entry = LD32(keyList);

    for (;;) {
        if (entry == key) {
            /* Matched: use the slot chosen by the S2001c04 byte. */
            u32 slotList = LD32(slotListTable + offset);
            u32 slot = LD8((uintptr_t)toolkit->S2001c04_Ptr + 6) << 2;
            out.value = LD32(slotList + slot);
            out.lastKey = entry;
            out.slotList = slotList;
            return out;
        }
        offset += 4;
        if (key == 0xFFFFFFFF) {
            /* The key is the terminator itself: no entry matches. */
            out.value = 0xFFFFFFFF;
            out.lastKey = 0xFFFFFFFF;
            out.slotList = keyList;
            return out;
        }
        entry = LD32(keyList + offset);
    }
}

Next getKeyedTableEntry_811FB84(void) {
    KeyLookup out = find_key_entry(R0, R1, R4, R5, R6, R7, G(Toolkit, R10));
    R0 = out.value;
    R2 = out.lastKey, R3 = out.slotList;
    R4 = out.r4, R5 = out.r5, R6 = out.r6, R7 = out.r7;
    RETURN_TO_CALLER();
}

/* ── battle_buildChipPackFromFolderEntriesAltEntry ── */
/* register form: the arguments and saved registers form a guest stack frame that the shared
 * body at loc_811FCD0 (inside battle_buildChipPackFromFolderEntries) reads and then pops. */
static void build_chip_pack_alt_entry(u32 *arg0, Rec_register_counter_hit_source *folderEntries, u32 arg2, u32 arg3) {
    u32 returnAddress = LR;

    /* 5 saved words above 0x18 bytes of locals */
    SP -= 0x2C;
    ST32(SP + 0x18, R4);
    ST32(SP + 0x1C, R5);
    ST32(SP + 0x20, R6);
    ST32(SP + 0x24, R7);
    ST32(SP + 0x28, returnAddress);

    ST32(SP + 0x10, arg2);
    ST32(SP + 0xC, (u32)(uintptr_t)folderEntries);
    ST32(SP + 0x14, arg3);
    ST32(SP + 0x8, (u32)(uintptr_t)arg0);

    /* the shared body also expects these two in r5 and r7 */
    R0 = (u32)(uintptr_t)arg0;
    R1 = (u32)(uintptr_t)folderEntries;
    R2 = arg2;
    R3 = arg3;
    R5 = (u32)(uintptr_t)folderEntries;
    R7 = (u32)(uintptr_t)arg0;

    /* the shared body frees the frame and sets the output registers and flags */
    GUEST_CALL(loc_811FCD0);
    LR = returnAddress;
}

/* battle_buildChipPackFromFolderEntriesAltEntry(r0, r1 = folder entries, r2, r3) */
Next battle_buildChipPackFromFolderEntriesAltEntry(void) {
    build_chip_pack_alt_entry(G(u32, R0), G(Rec_register_counter_hit_source, R1), R2, R3);
    RETURN_TO_CALLER();
}

/* ── battle_buildChipPackFromFolderEntries_811FCB8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_ClearBuffer_811FE34 has no typed C interface yet */
static inline void call_battle_ClearBuffer_811FE34(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_ClearBuffer_811FE34);
}

typedef struct { u32 r3; bool v; } call_ZeroFillByEightWords_result_battle_buildChipPackFromFolderEntries_811FCB8;
/* register form: generated wrapper: ZeroFillByEightWords has no typed C interface yet */
static inline call_ZeroFillByEightWords_result_battle_buildChipPackFromFolderEntries_811FCB8 call_ZeroFillByEightWords_battle_buildChipPackFromFolderEntries_811FCB8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByEightWords);
    return (call_ZeroFillByEightWords_result_battle_buildChipPackFromFolderEntries_811FCB8){ R3, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1; } call_split9BitsFromBitfield_8021AE0_result_battle_buildChipPackFromFolderEntries_811FCB8;
/* register form: generated wrapper: split9BitsFromBitfield_8021AE0 has no typed C interface yet */
static inline call_split9BitsFromBitfield_8021AE0_result_battle_buildChipPackFromFolderEntries_811FCB8 call_split9BitsFromBitfield_8021AE0_battle_buildChipPackFromFolderEntries_811FCB8(u32 r0) {
    R0 = r0;
    GUEST_CALL(split9BitsFromBitfield_8021AE0);
    return (call_split9BitsFromBitfield_8021AE0_result_battle_buildChipPackFromFolderEntries_811FCB8){ R0, R1 };
}

typedef struct { u8 *r0; } call_getChip8021DA8_result_battle_buildChipPackFromFolderEntries_811FCB8;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result_battle_buildChipPackFromFolderEntries_811FCB8 call_getChip8021DA8_battle_buildChipPackFromFolderEntries_811FCB8(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result_battle_buildChipPackFromFolderEntries_811FCB8){ G(u8, R0) };
}

typedef struct { u32 r7; } call_TakeChips_result_battle_buildChipPackFromFolderEntries_811FCB8;
/* register form: generated wrapper: TakeChips has no typed C interface yet */
static inline call_TakeChips_result_battle_buildChipPackFromFolderEntries_811FCB8 call_TakeChips_battle_buildChipPackFromFolderEntries_811FCB8(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(TakeChips);
    return (call_TakeChips_result_battle_buildChipPackFromFolderEntries_811FCB8){ R7 };
}

/* register form: generated wrapper: battle_synthesizePackEntryFromChipSearchResult_811FF54 has no typed C interface yet */
static inline u32 call_battle_synthesizePackEntryFromChipSearchResult_811FF54(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_synthesizePackEntryFromChipSearchResult_811FF54);
    return R0;
}

typedef struct { u32 r0, r4, r7; } call_classifyChipElement_811FF80_result;
/* register form: generated wrapper: classifyChipElement_811FF80 has no typed C interface yet */
static inline call_classifyChipElement_811FF80_result call_classifyChipElement_811FF80(u32 r0) {
    R0 = r0;
    GUEST_CALL(classifyChipElement_811FF80);
    return (call_classifyChipElement_811FF80_result){ R0, R4, R7 };
}

typedef struct { u32 r5, r7; } call_registerHitCounter_811FE48_result;
/* register form: generated wrapper: registerHitCounter_811FE48 has no typed C interface yet */
static inline call_registerHitCounter_811FE48_result call_registerHitCounter_811FE48(Rec_unk_20343E0 *r0, u32 r5) {
    R0 = (u32)(uintptr_t)r0;
    R5 = r5;
    GUEST_CALL(registerHitCounter_811FE48);
    return (call_registerHitCounter_811FE48_result){ R5, R7 };
}

/* Pack entries are 0x20 bytes and the pack holds 30 of them. A folder slot is 0x3C bytes
 * (30 halfword folder entries). The hit list is 4-byte records of {u16 key, u16 value}. */
#define PACK_ENTRY_SIZE_battle_buildChipPackFromFolderEntries_811FCB8    0x20
#define PACK_ENTRY_COUNT   0x1E
#define FOLDER_SLOT_BYTES_battle_buildChipPackFromFolderEntries_811FCB8  0x3C
#define PACK_CLEAR_BYTES   0x78

/* register form: some callees return r4/r7 that they did not compute (they pass the caller's
 * value through on some paths), so the loop's r4-r7 must be live in the guest registers at
 * each call. The loop calls this before every call and the head restores the entry values. */
static void sync_guest_regs(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
}

/* True if the chip's first four code bytes contain `code`. */
static bool chip_has_code(u8 *chip, u32 code) {
    for (u32 i = 0; i <= 3; i++) {
        if (chip[i] == code)
            return true;
    }
    return false;
}

/* Builds the chip pack from one folder slot. guest_r4 / guest_r6 are the values the original
 * has in r4 / r6 at the point of the first call. Returns 1 when a folder entry is rejected
 * early (idx 0, or no matching chip code), otherwise 0. */
static u32 build_pack_from_folder(u32 pack_base, u32 pack_cursor, u32 folder_cursor,
                                  u32 folder_start, u32 take_skip, Rec_unk_20343E0 *hit_list,
                                  u32 guest_r4, u32 guest_r6) {
    u32 folder_end = folder_start + FOLDER_SLOT_BYTES_battle_buildChipPackFromFolderEntries_811FCB8;

    sync_guest_regs(guest_r4, pack_cursor, guest_r6, folder_cursor);
    call_battle_ClearBuffer_811FE34(pack_cursor);
    sync_guest_regs(guest_r4, pack_cursor, guest_r6, folder_cursor);
    call_ZeroFillByEightWords_battle_buildChipPackFromFolderEntries_811FCB8((u32)(uintptr_t)hit_list, PACK_CLEAR_BYTES);

    /* First pass: one pack entry per folder entry (do-while, as in the original). */
    do {
        sync_guest_regs(guest_r4, pack_cursor, guest_r6, folder_cursor);
        call_split9BitsFromBitfield_8021AE0_result_battle_buildChipPackFromFolderEntries_811FCB8 split =
            call_split9BitsFromBitfield_8021AE0_battle_buildChipPackFromFolderEntries_811FCB8(LD16(folder_cursor));
        u32 idx = split.r0;
        u32 code = split.r1;

        /* Mark this code in the pack's flag word, even if the entry is then rejected. */
        u32 code_bits = (idx << 7) | code;
        guest_r4 = code_bits;
        ST32(pack_cursor + 0x1C, LD32(pack_cursor + 0x1C) | code_bits);

        if (idx == 0)
            return 1;

        sync_guest_regs(guest_r4, pack_cursor, guest_r6, folder_cursor);
        u32 chip = (u32)(uintptr_t)call_getChip8021DA8_battle_buildChipPackFromFolderEntries_811FCB8(idx).r0;
        guest_r6 = chip;
        if (!chip_has_code(G(u8, chip), code))
            return 1;

        /* Take the chip from the pool unless the caller asked us not to.
         * TakeChips returns the guest r7 it leaves behind, which the loop keeps. */
        if (take_skip == 0) {
            sync_guest_regs(guest_r4, pack_cursor, guest_r6, folder_cursor);
            folder_cursor = call_TakeChips_battle_buildChipPackFromFolderEntries_811FCB8(idx, code, 1).r7;
        }

        u32 chip_id = LD16(chip + 0x1C);
        u32 low_word = (chip_id << 7) | code;
        ST32(pack_cursor, (chip_id << 16) | low_word);
        ST32(pack_cursor + 0x08, (code << 16) | low_word);
        guest_r4 = low_word;
        ST32(pack_cursor + 0x04, (LD16(chip + 0x18) << 16) | low_word);

        sync_guest_regs(guest_r4, pack_cursor, guest_r6, folder_cursor);
        u32 synth = call_battle_synthesizePackEntryFromChipSearchResult_811FF54(LD8(chip + 6));
        ST32(pack_cursor + 0x10, (synth << 16) | low_word);
        ST32(pack_cursor + 0x18, (LD8(chip + 8) << 16) | low_word);

        /* classifyChipElement returns new r4 and r7, which the following code uses. */
        sync_guest_regs(guest_r4, pack_cursor, guest_r6, folder_cursor);
        call_classifyChipElement_811FF80_result element = call_classifyChipElement_811FF80(idx);
        guest_r4 = element.r4;
        folder_cursor = element.r7;
        ST32(pack_cursor + 0x0C, (element.r0 << 16) | guest_r4);
        ST32(pack_cursor + 0x14, (1u << 16) | guest_r4);

        /* Hit counter returns the advanced pack and folder cursors. */
        sync_guest_regs(guest_r4, pack_cursor, guest_r6, folder_cursor);
        call_registerHitCounter_811FE48_result hits =
            call_registerHitCounter_811FE48(hit_list, pack_cursor);
        pack_cursor = hits.r5 + PACK_ENTRY_SIZE_battle_buildChipPackFromFolderEntries_811FCB8;
        folder_cursor = hits.r7 + 2;
    } while ((s32)folder_cursor < (s32)folder_end);

    /* Second pass: copy each entry's list value into the high half of its +0x14 word. */
    u32 entry = pack_base;
    for (u32 n = 0; n < PACK_ENTRY_COUNT; n++) {
        u32 record = (u32)(uintptr_t)hit_list;
        while (LD16(entry + 0x1C) != LD16(record))
            record += 4;

        u32 value_hi = LD16(record + 2) << 16;
        u32 value_lo = LD32(entry + 0x14) & 0xFFFF;
        ST32(entry + 0x14, value_hi | value_lo);

        entry += PACK_ENTRY_SIZE_battle_buildChipPackFromFolderEntries_811FCB8;
    }
    return 0;
}

/* Head of battle_buildChipPackFromFolderEntries_811FCB8: find this slot's folder entries
 * in the toolkit, build the pack, then restore r4-r7 as the original's pop does. */
u32 build_pack_for_slot(u32 slot, u32 pack, u32 take_skip, Rec_unk_20343E0 *hit_list,
                               u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7) {
    u32 folder_start = eToolkit.S_Chip_2002178_Ptr + slot * FOLDER_SLOT_BYTES_battle_buildChipPackFromFolderEntries_811FCB8;
    u32 status = build_pack_from_folder(pack, pack, folder_start, folder_start,
                                        take_skip, hit_list, entry_r4, entry_r6);
    sync_guest_regs(entry_r4, entry_r5, entry_r6, entry_r7);
    return status;
}

/* Entry at loc_811FCD0: the caller has already set up the frame, so the saved
 * arguments are read from it (frame = SP at entry). */
static u32 build_pack_from_frame(u32 pack_cursor, u32 folder_cursor,
                                 u32 guest_r4, u32 guest_r6, Rec_build_pack_from_frame_frame *frame) {
    u32 folder_start = frame->unk_08;
    u32 pack_base = frame->unk_0C;
    u32 take_skip = frame->unk_10;
    u32 hit_list = frame->unk_14;
    return build_pack_from_folder(pack_base, pack_cursor, folder_cursor, folder_start,
                                  take_skip, G(Rec_unk_20343E0, hit_list), guest_r4, guest_r6);
}

/* battle_buildChipPackFromFolderEntries_811FCB8(r0 = slot, r1 = pack, r2 = take_skip, r3 = hit_list) */
Next battle_buildChipPackFromFolderEntries_811FCB8(void) {
    u32 result = build_pack_for_slot(R0, R1, R2, G(Rec_unk_20343E0, R3), R4, R5, R6, R7);
    R0 = result;
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* loc_811FCD0: r5 = pack cursor, r7 = folder cursor, frame already on the guest stack. */
Next loc_811FCD0(void) {
    /* register form: the saved arguments are read through SP */
    u32 result = build_pack_from_frame(R5, R7, R4, R6, G(Rec_build_pack_from_frame_frame, SP));
    R0 = result;
    SET_FLAGS_NZ(result);
    /* register form: drop the 0x18-byte frame so the pop below reads the saved r4-r7, lr */
    SP += 0x18;
    RETURN_POP_FRAME(0xF0);   /* pops r4-r7 and returns through lr */
}

/* ── sub_811FDB8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Bitfield9Split split9BitsFromBitfield(u32 bitfield);
typedef struct { u32 low; u32 high; } call_split9BitsFromBitfield_8021AE0_result_sub_811FDB8;
/* generated wrapper: split9BitsFromBitfield_8021AE0 calls its typed function split9BitsFromBitfield directly (C values, no guest registers) */
static inline call_split9BitsFromBitfield_8021AE0_result_sub_811FDB8 call_split9BitsFromBitfield_8021AE0_sub_811FDB8(u32 bitfield) {
    Bitfield9Split result = split9BitsFromBitfield(bitfield);
    return (call_split9BitsFromBitfield_8021AE0_result_sub_811FDB8){ result.low, result.high };
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline u8 *call_getChip8021DA8_sub_811FDB8(u32 which_chip) {
    return G(u8, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

struct TakeChipsResult take_chips(u32 chip_idx, u32 chip_code, u32 amount);
/* generated wrapper: TakeChips calls its typed function take_chips directly (C values, no guest registers) */
static inline void call_TakeChips_sub_811FDB8(u32 chip_idx, u32 chip_code, u32 amount) {
    take_chips(chip_idx, chip_code, amount);
}

/* Take one copy of each chip in every folder except the selected one.
 * Stop at the first empty slot or invalid chip code. */
u32 take_chips_from_other_folders(u32 selectedFolder) {
    enum { FOLDER_SIZE_sub_811FDB8 = 0x3C, CHIP_CODE_COUNT_sub_811FDB8 = 4 };

    S2001c04 *state = eToolkit.S2001c04_Ptr;
    u32 folderCount = LD8((uintptr_t)state + 5);
    if (folderCount <= 1)
        return 0;

    u32 folders = eToolkit.S_Chip_2002178_Ptr;
    for (u32 folder = 0; folder < folderCount; folder++) {
        if (folder == selectedFolder)
            continue;

        u32 slot = folders + folder * FOLDER_SIZE_sub_811FDB8;
        u32 end = slot + FOLDER_SIZE_sub_811FDB8;
        do {
            call_split9BitsFromBitfield_8021AE0_result_sub_811FDB8 chip =
                call_split9BitsFromBitfield_8021AE0_sub_811FDB8(LD16(slot));
            u32 chipId = chip.low;
            u32 code = chip.high;
            if (chipId == 0)
                return 1;

            /* The first four bytes of the chip data list its valid codes. */
            u8 *chipData = call_getChip8021DA8_sub_811FDB8(chipId);
            u32 i;
            for (i = 0; i < CHIP_CODE_COUNT_sub_811FDB8; i++) {
                if (chipData[i] == code)
                    break;
            }
            if (i == CHIP_CODE_COUNT_sub_811FDB8)
                return 1;

            call_TakeChips_sub_811FDB8(chipId, code, 1);
            slot += 2;
        } while ((s32)slot < (s32)end);
    }

    return 0;
}

Next sub_811FDB8(void) {
    u32 savedR4 = R4;
    u32 savedR7 = R7;
    R0 = take_chips_from_other_folders(R0);
    R4 = savedR4;
    R7 = savedR7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_ClearBuffer_811FE34 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

/* Clear the battle buffer at dst: 0x3C0 bytes, zero-filled by ZeroFillByEightWords. */
#define BATTLE_BUFFER_CLEAR_SIZE 0x3C0

void battle_clear_buffer(u32 dst) {
    call_ZeroFillByEightWords(dst, BATTLE_BUFFER_CLEAR_SIZE);
}

/* battle_ClearBuffer_811FE34(r0 = buffer) */
Next battle_ClearBuffer_811FE34(void) {
    battle_clear_buffer(R0);
    RETURN_TO_CALLER();
}

/* ── registerHitCounter_811FE48 ── */
/* Register a hit on a 30-slot, 4-bytes-per-entry counter array.
 *
 *   entry[i] : u16 id at offset +0, u16 count at offset +2, for i in [0, 30).
 *
 * The id to record arrives in source[0x1C]; the counter array base is given
 * as a guest pointer. We scan the entries:
 *   - empty slot (id == 0)  -> claim it: store the id, set count = 1.
 *   - matching id           -> increment its count.
 *   - otherwise             -> skip to the next 4-byte entry.
 *
 * Returns the final r3: the byte offset of the count field that was touched,
 * or 0x78 if the array was scanned without finding either a match or an empty slot. */
static u32 register_counter_hit(Rec_unk_20343E0 *counter_array, Rec_register_counter_hit_source *source) {
    u16 new_id = source->unk_1C;
    u32 offset = 0;
    while (offset < 0x78) {
        u16 slot_id = LD16((u32)(uintptr_t)counter_array + offset);
        if (slot_id == 0) {
            ST16((u32)(uintptr_t)counter_array + offset, new_id);
            ST16((u32)(uintptr_t)counter_array + offset + 2, 1);
            return offset + 2;
        }
        if (slot_id == new_id) {
            u16 count = LD16((u32)(uintptr_t)counter_array + offset + 2);
            ST16((u32)(uintptr_t)counter_array + offset + 2, count + 1);
            return offset + 2;
        }
        offset += 4;
    }
    return offset;  /* 0x78: array full, nothing matched */
}

Next registerHitCounter_811FE48(void) {
    R3 = register_counter_hit(G(Rec_unk_20343E0, R0), G(Rec_register_counter_hit_source, R5));
    RETURN_TO_CALLER();
}

/* ── buildChipSearchTable_811FE7C ── */
/* Register-form helpers for external game functions */

/* register form: calls zeroFill_0xA000Words_811FF6C outside this file, which has no typed C interface yet */
static void zero_fill_chip_table(u32 address) {
    R0 = address;
    GUEST_CALL(zeroFill_0xA000Words_811FF6C);
}

/* register form: calls getChip8021DA8 outside this file, which has no typed C interface yet */
static u32 get_chip_data_sub_811FE7C(s32 chip_idx) {
    R0 = chip_idx;
    GUEST_CALL(getChip8021DA8);
    return R0;
}

/* register form: calls getOffsetToQuantityOfChipCodeMaybe_8021c7c outside this file.
   Callee reads R0=chip_idx, R1=search_item, R4=off, R7=chip_idx; returns ptr in R0, table_index in R3. */
static u32 get_qty_offset(u32 chip_idx, u32 search_item, u32 off, u32 *out_index) {
    R0 = chip_idx;
    R1 = search_item;
    R4 = off;
    R7 = chip_idx;
    GUEST_CALL(getOffsetToQuantityOfChipCodeMaybe_8021c7c);
    *out_index = R3;
    return R0;
}

/* register form: calls loadU16FromTableEntry_81376CC outside this file, which has no typed C interface yet */
static u32 load_u16_from_table(u32 index) {
    R1 = index;
    GUEST_CALL(loadU16FromTableEntry_81376CC);
    return R0;
}

/* register form: calls battle_synthesizePackEntryFromChipSearchResult_811FF54 outside this file, which has no typed C interface yet */
static u32 map_chip_element(u8 value) {
    R0 = value;
    GUEST_CALL(battle_synthesizePackEntryFromChipSearchResult_811FF54);
    return R0;
}

/* register form: calls classifyChipElement_811FF80 outside this file. Callee reads R0=chip_idx, R3=composite_key. */
static u32 map_chip_index(u32 chip_idx, u32 key) {
    R0 = chip_idx;
    R3 = key;
    GUEST_CALL(classifyChipElement_811FF80);
    return R0;
}

/* Build the chip-search table: scan chips 1..0x13A, write valid 0x20-byte entries
   into the zeroed buffer at dest.  mode (r1) controls extra filtering.
   Returns the number of entries written (= bytes / 0x20, matching SWI 6 divide). */
static u32 build_chip_search_table(u32 dest, u32 mode) {
    u32 cur = dest;

    zero_fill_chip_table(dest);

    for (s32 idx = 1; idx <= 0x13A; idx++) {
        u32 chip = get_chip_data_sub_811FE7C(idx);

        /* Extra filters when mode is non-zero: skip chip 0x137, type-2 chips,
           and chips with flag bit 0x20 at offset 9. */
        if (mode != 0) {
            if (idx == 0x137) continue;
            if (LD8(chip + 7) == 2) continue;
            if (LD8(chip + 9) & 0x20) continue;
        }

        /* Always skip chips flagged unusable (bit 0x20 at offset 0x16). */
        if (LD8(chip + 0x16) & 0x20) continue;

        for (u32 off = 0; off <= 3; off++) {
            u32 search_item = LD8(chip + off);
            if (search_item == 0xFF) continue;

            u32 table_index;
            u32 qty_ptr = get_qty_offset(idx, search_item, off, &table_index);

            u32 quantity = LD8(qty_ptr);
            if (quantity == 0) continue;

            u32 table_val = load_u16_from_table(table_index);

            /* first_key uses the chip index; key uses the chip's 16-bit field at +0x1C. */
            u32 first_key = (idx << 7) | search_item;
            u32 key = (LD16(chip + 0x1C) << 7) | search_item;

            /* Write the 0x20-byte lookup entry: (payload << 16) | composite_key per dword. */
            ST32(cur + 0x1C, (table_val << 16) | first_key);
            ST32(cur + 0x00, (LD16(chip + 0x1C) << 16) | key);
            ST32(cur + 0x08, (search_item << 16) | key);
            ST32(cur + 0x04, (LD16(chip + 0x18) << 16) | key);
            ST32(cur + 0x10, (map_chip_element(LD8(chip + 6)) << 16) | key);
            ST32(cur + 0x18, (LD8(chip + 8) << 16) | key);
            ST32(cur + 0x14, (quantity << 16) | key);
            ST32(cur + 0x0C, (map_chip_index(idx, key) << 16) | key);

            cur += 0x20;
        }
    }

    /* Original does: r0 = cur - dest; r1 = 0x20; SWI 6 (divide).  Exact integer result: */
    return (cur - dest) / 0x20;
}

/* buildChipSearchTable_811FE7C(r0 = dest buffer, r1 = mode) -> r0 = entry count */
Next buildChipSearchTable_811FE7C(void) {
    u32 s4 = R4, s5 = R5, s6 = R6, s7 = R7;
    R0 = build_chip_search_table(R0, R1);
    R4 = s4; R5 = s5; R6 = s6; R7 = s7;
    RETURN_TO_CALLER();
}

/* ── battle_synthesizePackEntryFromChipSearchResult_811FF54 ── */
/* Maps a chip-search result index to a pack entry slot using the 12-byte table at byte_811FF60.
 * Returns the table byte, zero-extended. */
u32 pack_entry_slot_from_search_result(u32 search_result) {
    /* ROM byte table of pack entry slots, indexed by search result; */
    return byte_811FF60[search_result];
}

/* battle_synthesizePackEntryFromChipSearchResult_811FF54(r0 = search result index) -> r0 */
Next battle_synthesizePackEntryFromChipSearchResult_811FF54(void) {
    R0 = pack_entry_slot_from_search_result(R0);
    RETURN_TO_CALLER();
}

/* ── zeroFill_0xA000Words_811FF6C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_eight_words(u32 dest, u32 size);
/* generated wrapper: ZeroFillByEightWords calls its typed function zero_fill_by_eight_words directly (C values, no guest registers) */
static inline void call_ZeroFillByEightWords_zeroFill_0xA000Words_811FF6C(u32 dest, u32 size) {
    zero_fill_by_eight_words(dest, size);
}

/* Zero-fill 0xA000 words starting at dst, via ZeroFillByEightWords.
 * The original loads the count from the literal pool at byte_811FF78 (0x0000A000). */
#define ZERO_FILL_WORD_COUNT 0xA000u

void zero_fill_0xA000_words(u32 dst) {
    call_ZeroFillByEightWords_zeroFill_0xA000Words_811FF6C(dst, ZERO_FILL_WORD_COUNT);
}

/* zeroFill_0xA000Words_811FF6C(r0 = dst) -> nothing; clobbers r1 */
Next zeroFill_0xA000Words_811FF6C(void) {
    zero_fill_0xA000_words(R0);
    RETURN_TO_CALLER();
}

/* ── classifyChipElement_811FF80 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_chip_code_for_chip *call_getChip8021DA8_sub_811FF80(u32 which_chip) {
    return G(Rec_chip_code_for_chip, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

typedef struct { u32 r0, r7; } call_getChipScaleOrRaw_result;
/* register form: generated wrapper: getChipScaleOrRaw has no typed C interface yet */
static inline call_getChipScaleOrRaw_result call_getChipScaleOrRaw(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChipScaleOrRaw);
    return (call_getChipScaleOrRaw_result){ R0, R7 };
}

/* Chip data layout used by this function: flags byte at +9, 16-bit value at +0x1A. */
#define CHIP_FLAGS_OFFSET   9
#define CHIP_VALUE_OFFSET   0x1A
#define CHIP_FLAG_PRIMARY   0x10   /* chip is in the primary class: code 1 */
#define CHIP_FLAG_SECONDARY 0x02   /* chip has the secondary class bit; clear means code 5 */
#define CHIP_VALUE_LIMIT    0x3E7  /* values above this are rescaled */

/* Returns the code for a chip: 1 for primary-class chips, 5 for chips without
 * the secondary bit, otherwise the chip's 16-bit value, rescaled when it
 * exceeds CHIP_VALUE_LIMIT. */
static u32 chip_code_for(u32 which_chip) {
    Rec_chip_code_for_chip *chip = call_getChip8021DA8_sub_811FF80(which_chip);
    u8 flags = chip->unk_09;

    if (flags & CHIP_FLAG_PRIMARY)
        return 1;
    if (!(flags & CHIP_FLAG_SECONDARY))
        return 5;

    u32 value = chip->unk_1A;
    if (value <= CHIP_VALUE_LIMIT)
        return value;
    return call_getChipScaleOrRaw(which_chip).r0;
}

/* classifyChipElement_811FF80(r0 = which_chip) -> r0
 * The original pops r3 back to its entry value, but the callee clobbers r3
 * (it is caller-saved), so the adapter restores it from the entry value. */
Next classifyChipElement_811FF80(void) {
    u32 entry_r3 = R3;
    R0 = chip_code_for(R0);
    R3 = entry_r3;
    RETURN_TO_CALLER();
}

/* ── sub_811FFC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_chip_is_flagged_chip *r0; u32 r2; } call_getChip8021DA8_result;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result call_getChip8021DA8_sub_811FFC0(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result){ G(Rec_chip_is_flagged_chip, R0), R2 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_GiveChips_result;
/* register form: generated wrapper: GiveChips has no typed C interface yet */
static inline call_GiveChips_result call_GiveChips_sub_811FFC0(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(GiveChips);
    return (call_GiveChips_result){ R2, R3, R4, R5, R6, R7 };
}

/* Chip-table scan: for each chip id 1..0x13F, if the chip is flagged (see
 * chip_is_flagged), give every non-empty item slot of its chip data to the player
 * via GiveChips with argument 0x5A. */
#define CHIP_ID_FIRST          1
#define CHIP_ID_END            0x140
#define CHIP_ID_MAX_FLAGGED    0x136   /* ids above this are never flagged */
#define CHIP_FLAGS_OFFSET_sub_811FFC0      9       /* byte offset of the flags field in ChipData */
#define CHIP_FLAG_MASK         0x60
#define CHIP_SLOT_COUNT        4       /* item slots at ChipData[0..3] */
#define CHIP_SLOT_EMPTY        0xFF
#define GIVE_CHIPS_ARG         0x5A

/* Ids 0x137 and 0x138 are above CHIP_ID_MAX_FLAGGED, so they are never flagged. */
static bool chip_is_flagged(Rec_chip_is_flagged_chip *chip, u32 chip_id) {
    if (chip_id > CHIP_ID_MAX_FLAGGED)
        return false;
    return (chip->unk_09 & CHIP_FLAG_MASK) != 0;
}

/* Give every non-empty slot of one chip, last slot first. */
static void give_chip_slots(u8 *chip, u32 chip_id) {
    for (s32 slot = CHIP_SLOT_COUNT - 1; slot >= 0; slot--) {
        u8 item = chip[slot];
        if (item == CHIP_SLOT_EMPTY)
            continue;
        call_GiveChips_sub_811FFC0(chip_id, item, GIVE_CHIPS_ARG);
    }
}

static void give_chips_for_flagged_ids(void) {
    for (u32 chip_id = CHIP_ID_FIRST; chip_id < CHIP_ID_END; chip_id++) {
        Rec_chip_is_flagged_chip *chip = call_getChip8021DA8_sub_811FFC0(chip_id).r0;
        if (chip_is_flagged(chip, chip_id))
            give_chip_slots(G(u8, chip), chip_id);
    }
}

/* sub_811FFC0: no arguments. The original's push/pop restores r4-r7 to their
 * entry values; the callee wrappers clobber them, so the adapter restores them.
 * r2 is left as the last callee set it. */
Next sub_811FFC0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    give_chips_for_flagged_ids();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_fieldLockDispatch_8120018 ── */
/* battle_fieldLockDispatch_8120018 (bn6f 0x08120018)
 *
 * Sweeps count rows (last row down to 0, at least once) over a table of
 * 32-byte rows, touching one 32-bit entry per row at base + 32*row + index*4.
 * mode == 0: entries with an empty low halfword are marked 0x7FFFFFFF, the
 *            dispatch target is called, then the markers are cleared.
 * mode != 0: the low halfword of each entry is inverted (high half kept),
 *            the dispatch target is called, then the sweep is inverted again.
 */

#define LOCK_ROW_STRIDE    0x20u
#define LOCK_SENTINEL_MAX  0x7FFFFFFFu

typedef struct {
    u32 row;   /* row counter after the sweep (r7) */
    u32 r6;    /* 32 * last row visited */
    u32 r4;    /* high half of the last entry (invert sweep only) */
} LockSweep;

typedef struct {
    u32 r4;
    u32 r6;
    u32 r7;
} FieldLockResult;

/* Pre-call pass for mode 0: an entry whose low halfword is empty becomes the marker. */
static LockSweep lock_sweep_mark_empty(u32 base, u32 count, u32 off) {
    LockSweep sweep = {0};
    u32 row = count - 1;
    do {
        u32 *addr = G(u32, base + LOCK_ROW_STRIDE * row + off);
        if ((*addr & 0xFFFFu) == 0)
            *addr = LOCK_SENTINEL_MAX;
        sweep.r6 = LOCK_ROW_STRIDE * row;
    } while ((s32)row-- > 0);
    sweep.row = row;
    return sweep;
}

/* Invert the low halfword of every entry and keep the high halfword.
 * Used before and after the call when mode != 0. */
static LockSweep lock_sweep_invert_low(u32 base, u32 count, u32 off) {
    LockSweep sweep = {0};
    u32 row = count - 1;
    do {
        u32 *addr = G(u32, base + LOCK_ROW_STRIDE * row + off);
        u32 entry = *addr;
        u32 high = entry & 0xFFFF0000u;
        *addr = high | (~entry & 0xFFFFu);
        sweep.r4 = high;
        sweep.r6 = LOCK_ROW_STRIDE * row;
    } while ((s32)row-- > 0);
    sweep.row = row;
    return sweep;
}

/* Post-call pass for mode 0: markers become 0.
 * Quirk kept from the original: a non-marker entry sets the base pointer to
 * 0x7FFFFFFF for the rest of the pass (the original's bne skips restoring r0). */
static LockSweep lock_sweep_clear_marks(u32 base, u32 count, u32 off) {
    LockSweep sweep = {0};
    u32 row = count - 1;
    do {
        u32 *addr = G(u32, base + LOCK_ROW_STRIDE * row + off);
        if (*addr == LOCK_SENTINEL_MAX)
            *addr = 0;
        else
            base = LOCK_SENTINEL_MAX;
        sweep.r6 = LOCK_ROW_STRIDE * row;
    } while ((s32)row-- > 0);
    sweep.row = row;
    return sweep;
}

/* register form: the dispatch target is entered through a code address, with
 * r6/r7 still holding the sweep's values. The caller's r4 output is whatever the
 * target leaves in r4, which C cannot read any other way, so it is handed back. */
static u32 call_dispatch_target(u32 target, u32 a0, u32 a1, u32 a2, u32 a3,
                                u32 r6_in, u32 r7_in) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    R6 = r6_in;
    R7 = r7_in;
    R4 = target;
    GUEST_CALL_ADDR(target);
    return R4;
}

static FieldLockResult field_lock_dispatch(u32 base, u32 count, u32 index, u32 mode) {
    FieldLockResult result;
    u32 off = index << 2;
    LockSweep before;
    LockSweep after;
    u32 target;
    u32 r4_after_call;

    if (mode == 0)
        before = lock_sweep_mark_empty(base, count, off);
    else
        before = lock_sweep_invert_low(base, count, off);

    /* Dispatch target comes from the table indexed by mode (read after the sweep). */
    target = LD32(A_byte_81200E0 + mode);
    r4_after_call = call_dispatch_target(target, base, count, index, mode,
                                         before.r6, before.row);

    if (mode == 0) {
        after = lock_sweep_clear_marks(base, count, off);
        result.r4 = r4_after_call;      /* this sweep leaves r4 as the target did */
    } else {
        after = lock_sweep_invert_low(base, count, off);
        result.r4 = after.r4;
    }
    result.r6 = after.r6;
    result.r7 = after.row;
    return result;
}

Next battle_fieldLockDispatch_8120018(void) {
    FieldLockResult res = field_lock_dispatch(R0, R1, R2, R3);
    R4 = res.r4;
    R6 = res.r6;
    R7 = res.r7;
    SET_FLAGS_NZ(res.r7);
    RETURN_TO_CALLER();
}

/* ── battle_drawChipSelectFighterNames_81200EC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r6; } call_sub_81202B4_result;
/* register form: generated wrapper: text_encodeStringToTileIndexPairs_81202B4 has no typed C interface yet */
static inline call_sub_81202B4_result call_sub_81202B4_battle_drawChipSelectFighterNames_81200EC(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(text_encodeStringToTileIndexPairs_81202B4);
    return (call_sub_81202B4_result){ R2, R3, R6 };
}

/* register form: generated wrapper: WordFill has no typed C interface yet */
static inline void call_WordFill(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(WordFill);
}

#define NAME_ENTRY_SIZE        0x20   /* bytes per entry in the list being drawn */
#define NAME_ENTRY_CHIP_FIELD  0x1C   /* halfword: chip id in bits 7..15 */
#define NAME_TILE_ATTR_BASE    0x200
#define NAME_LENGTH            8      /* passed in r5 to the text drawer */
#define NAME_ROW_STRIDE        0x10   /* distance between the two destination cursors */

/* Chip ids whose names come from RAM instead of the ROM text scripts. */
enum {
    CHIP_ID_RAM_NAME_A = 0x137,
    CHIP_ID_RAM_NAME_B = 0x139
};

/* Address of the name string for a chip. */
static u32 chip_name_string(u32 chip_id) {
    if (chip_id == CHIP_ID_RAM_NAME_A)
        return A_unk_2001186;
    if (chip_id == CHIP_ID_RAM_NAME_B)
        return A_unk_200119E;

    /* Two text script banks of 256 names, each starting with a table of
     * 16-bit offsets to its strings. */
    u16 *script = off_8120178[(chip_id >> 8)];
    return (u32)(uintptr_t)script + (u32)script[(chip_id & 0xFF)];
}

/* Draw the names for `count` consecutive entries (at least one is processed),
 * starting at entry `first_index` of the list. An entry with chip id 0 gets
 * its space cleared instead. */
static void draw_chip_select_names(u32 first_index, u32 list, u32 dest, u32 palette, s32 count) {
    u32 tile_attr = (palette << 12) | NAME_TILE_ATTR_BASE;
    u32 entry = list + first_index * NAME_ENTRY_SIZE;
    u32 upper_dest = dest;
    u32 lower_dest = dest + NAME_ROW_STRIDE;
    s32 i = 0;

    do {
        u32 chip_id = LD16(entry + NAME_ENTRY_CHIP_FIELD) >> 7;

        if (chip_id != 0) {
            /* The text drawer hands back advanced destination cursors. */
            call_sub_81202B4_result next = call_sub_81202B4_battle_drawChipSelectFighterNames_81200EC(
                chip_name_string(chip_id), upper_dest, lower_dest, tile_attr, NAME_LENGTH);
            upper_dest = next.r2;
            lower_dest = next.r3;
        } else {
            call_WordFill(upper_dest, 0x20, 0);
            upper_dest += NAME_ROW_STRIDE;
            lower_dest += NAME_ROW_STRIDE;
        }

        entry += NAME_ENTRY_SIZE;
        upper_dest += NAME_ROW_STRIDE;
        lower_dest += NAME_ROW_STRIDE;
        i++;
    } while (i < count);
}

/* battle_drawChipSelectFighterNames_81200EC(r0 = first index, r1 = list,
 *     r2 = destination, r3 = palette, r5 = count) */
Next battle_drawChipSelectFighterNames_81200EC(void) {
    /* register form: r4 and r5 are preserved for the caller, but the text
     * drawer's wrapper loads its own arguments into them. */
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    draw_chip_select_names(R0, R1, R2, R3, (s32)saved_r5);
    R4 = saved_r4;
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── sub_8120194 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: WordFill has no typed C interface yet */
static inline void call_WordFill_sub_8120194(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(WordFill);
}

typedef struct { u32 r2, r3, r6; } call_text_encodeStringToTileIndexPairs_81202B4_result_sub_8120194;
/* register form: generated wrapper: text_encodeStringToTileIndexPairs_81202B4 has no typed C interface yet */
static inline call_text_encodeStringToTileIndexPairs_81202B4_result_sub_8120194 call_text_encodeStringToTileIndexPairs_81202B4_sub_8120194(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(text_encodeStringToTileIndexPairs_81202B4);
    return (call_text_encodeStringToTileIndexPairs_81202B4_result_sub_8120194){ R2, R3, R6 };
}

/* Each list entry is 0x20 bytes; the halfword at 0x1C holds the chip ID in its top 9 bits. */
#define CHIP_ENTRY_SIZE      0x20
#define CHIP_ENTRY_ID_FIELD  0x1C
#define CHIP_ENTRY_ID_SHIFT  7

#define END_OF_LIST_TEXT_ID  0x31   /* script entry drawn on the first empty row */
#define CHIP_NAME_LENGTH     8
#define NAME_TILE_BASE       0x200
#define NAME_ROW_STEP        0x10

/* Draw the names of `rowCount` chips from a chip list, starting at entry `firstEntry`.
 * The first empty entry gets the end-of-list text; any later empty rows are cleared.
 * tileDest is the graphics destination of the first row. */
void draw_chip_list_names(u32 firstEntry, Rec_word_2023FA0 *chipList, u32 tileDest, u32 palette, s32 rowCount) {
    u32 tileAttr = (palette << 12) | NAME_TILE_BASE;
    u32 entry = firstEntry * CHIP_ENTRY_SIZE + (u32)(uintptr_t)chipList;
    u32 topDest = tileDest;
    u32 bottomDest = tileDest + 0x10;
    bool endTextDrawn = false;
    s32 row = 0;

    do {
        u32 chipId = LD16(entry + CHIP_ENTRY_ID_FIELD) >> CHIP_ENTRY_ID_SHIFT;

        if (chipId == 0 && endTextDrawn) {
            /* blank out the rest of the list */
            call_WordFill_sub_8120194(topDest, 0x20, 0);
            topDest += NAME_ROW_STEP;
            bottomDest += NAME_ROW_STEP;
        } else {
            u16 *script;
            u32 textId;

            if (chipId == 0) {
                endTextDrawn = true;
                script = G(u16, off_8120220);
                textId = END_OF_LIST_TEXT_ID;
            } else {
                /* chip names are split into two scripts of 256 entries each */
                script = off_8120218[(chipId >> 8)];
                textId = chipId & 0xFF;
            }

            u32 text = (u32)(uintptr_t)script + (u32)script[textId];
            call_text_encodeStringToTileIndexPairs_81202B4_result_sub_8120194 next =
                call_text_encodeStringToTileIndexPairs_81202B4_sub_8120194(text, topDest, bottomDest,
                                                               tileAttr, CHIP_NAME_LENGTH);
            topDest = next.r2;
            bottomDest = next.r3;
        }

        entry += CHIP_ENTRY_SIZE;
        topDest += NAME_ROW_STEP;
        bottomDest += NAME_ROW_STEP;
        row++;
    } while (row < rowCount);
}

/* sub_8120194(r0 = first entry, r1 = chip list, r2 = tile destination, r3 = palette, r5 = row count)
 * r4 and r5 are loaded for the text encoder call, so they are saved and restored here,
 * as the original does with push/pop. */
Next sub_8120194(void) {
    u32 savedR4 = R4;
    u32 savedR5 = R5;
    draw_chip_list_names(R0, G(Rec_word_2023FA0, R1), R2, R3, (s32)savedR5);
    R4 = savedR4;
    R5 = savedR5;
    RETURN_TO_CALLER();
}

/* ── chatbox_expandStringById ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_text_encodeStringToTileIndexPairs_81202B4_result;
/* register form: generated wrapper: text_encodeStringToTileIndexPairs_81202B4 has no typed C interface yet */
static inline call_text_encodeStringToTileIndexPairs_81202B4_result call_text_encodeStringToTileIndexPairs_81202B4(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(text_encodeStringToTileIndexPairs_81202B4);
    return (call_text_encodeStringToTileIndexPairs_81202B4_result){ R0 };
}

/* chatbox_expandStringById: 08120228-08120280 THUMB, bn6f asm32.s:39460
 *
 * Looks up the text for a string id and encodes it into tile index pairs.
 * Id 0 selects the fixed string at index 0x31 of eTextScript201BA20. Any other
 * id selects a chip-name table by its high byte and a string within it by its
 * low byte.
 *
 * The original stores the tile flags and column into a 0x10-byte scratch area
 * on the stack before the call. Nothing reads those values back, and the callee
 * takes no stack arguments, so this port passes them in registers and does not
 * reproduce the scratch stores. The original's push/pop leaves r4-r7 intact, so
 * the adapter restores them after the callee (which overwrites r4 and r5).
 */

/* Address of the text bytes for string_id: a table entry plus the halfword offset stored at index. */
static u32 chatbox_string_address(u32 string_id) {
    u16 *table;
    u32 index;

    if (string_id == 0) {
        table = G(u16, off_8120278);                                    /* eTextScript201BA20 */
        index = 0x31;
    } else {
        table = off_8120270[(string_id >> 8)];          /* TextScriptChipNames0/1 */
        index = string_id & 0xFF;
    }
    return (u32)(uintptr_t)table + (u32)table[index];
}

/* Encodes the string for the chatbox at column. palette selects the tile palette bank.
 * Returns the callee's r0. */
static u32 chatbox_encode_string(u32 string_id, u32 column, u32 palette) {
    u32 tile_flags = (palette << 12) | 0x200;
    u32 text = chatbox_string_address(string_id);
    return call_text_encodeStringToTileIndexPairs_81202B4(text, column, column + 0x10, tile_flags, 8).r0;
}

/* chatbox_expandStringById(r2 = column, r3 = palette, r4 = string id) -> r0 */
Next chatbox_expandStringById(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = chatbox_encode_string(R4, R2, R3);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── t3_renderIndexedText ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_text_encodeStringToTileIndexPairs_81202B4_result_t3_renderIndexedText;
/* register form: generated wrapper: text_encodeStringToTileIndexPairs_81202B4 has no typed C interface yet */
static inline call_text_encodeStringToTileIndexPairs_81202B4_result_t3_renderIndexedText call_text_encodeStringToTileIndexPairs_81202B4_t3_renderIndexedText(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(text_encodeStringToTileIndexPairs_81202B4);
    return (call_text_encodeStringToTileIndexPairs_81202B4_result_t3_renderIndexedText){ R0 };
}

/* t3_renderIndexedText (0x08120280): look up a text string by index and
 * encode it into tile index pairs for a row of text, starting at column x.
 * The encoder's argument r4 is the tile flags, which overwrites r4, so the
 * adapter saves r4 and r5 on entry and writes them back before returning. */

/* Typed core: returns the encoder's r0. */
static u32 render_indexed_text(u32 column, u32 row, u32 string_index) {
    /* Halfword offsets from A_TextScript873EA50 locate each string. */
    const u16 *table_base = TextScript873EA50;
    u32 string_ptr = (u32)(uintptr_t)table_base + (u32)table_base[string_index];

    /* Row goes into bits 12 and up, with flag bit 0x200 set. */
    u32 tile_flags = (row << 12) | 0x200;

    /* The text is drawn 0x10 columns to the right of the start column. */
    u32 end_column = column + 0x10;

    /* The encoder takes a fixed value of 8 in r5. */
    call_text_encodeStringToTileIndexPairs_81202B4_result_t3_renderIndexedText encoded =
        call_text_encodeStringToTileIndexPairs_81202B4_t3_renderIndexedText(string_ptr, column, end_column,
                                                       tile_flags, 8);
    return encoded.r0;
}

/* t3_renderIndexedText(r2 = column, r3 = row, r4 = string index) -> r0; r4 and r5 preserved */
Next t3_renderIndexedText(void) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    R0 = render_indexed_text(R2, R3, R4);
    R4 = saved_r4;   /* the encoder call overwrote r4 and r5 */
    R5 = saved_r5;
    RETURN_TO_CALLER();
}

/* ── text_encodeStringToTileIndexPairs_81202B4 ── */
/* Byte codes used by the string encoder. */
#define TEXT_END_MIN    0xE6  /* a byte >= this ends the string */
#define TEXT_SKIP_CODE  0xE5  /* ignored: produces no entry */
#define TEXT_WIDE_LEAD  0xE4  /* two-byte code: lead byte + next byte */

struct EncodeResult {
    u32 count;    /* entries written from the string */
    u32 entries;  /* entries written in total, padding included */
};

/* Writes one 16-bit tile index per code into the id table (index = base + 2 * code)
 * and index + 1 into the next table, then pads both tables with zeros up to
 * slot_count entries. Returns the number of codes written (before padding) and
 * the total number of entries each table advanced by. */
static struct EncodeResult encode_string_table(const u8 *text, u16 *id_out, u16 *next_out,
                                               u32 base, s32 slot_count) {
    s32 written = 0;
    u32 entries = 0;

    for (;;) {
        u8 byte = *text;
        if (byte >= TEXT_END_MIN)
            break;

        if (byte != TEXT_SKIP_CODE) {
            u32 code = byte;
            if (byte == TEXT_WIDE_LEAD) {
                /* The original reads the next byte without advancing the cursor,
                 * so this reads the same byte again. Kept as is. */
                code = byte | (*text << 8);
            }
            u32 index = base + (code << 1);
            *id_out++ = index;
            *next_out++ = index + 1;
            entries++;
            written++;
        }
        text++;
    }

    /* Pad the remaining slots with zero entries. */
    for (s32 slot = written; slot < slot_count; slot++) {
        *id_out++ = 0;
        *next_out++ = 0;
        entries++;
    }

    struct EncodeResult result;
    result.count = written;
    result.entries = entries;
    return result;
}

/* text_encodeStringToTileIndexPairs_81202B4(r0 = text, r2 = id_out, r3 = next_out, r4 = base, r5 = slot_count) -> r0, r2, r3.
 * The original's pop restores r6, so R6 is left as the caller had it. */
Next text_encodeStringToTileIndexPairs_81202B4(void) {
    struct EncodeResult out = encode_string_table(G(u8, R0), G(u16, R2), G(u16, R3), R4, (s32)R5);
    R0 = out.count;
    R2 += out.entries * sizeof(u16);
    R3 += out.entries * sizeof(u16);
    RETURN_TO_CALLER();
}

/* ── chatbox_initFolderNameDisplayBuffer_81202FC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: text_encodeStringToTileIndexPairs_81202B4 has no typed C interface yet */
static inline void call_sub_81202B4_chatbox_initFolderNameDisplayBuffer_81202FC(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(text_encodeStringToTileIndexPairs_81202B4);
}

/* chatbox_initFolderNameDisplayBuffer_81202FC (081202FC-08120348, THUMB)
 * Fills two rows of the display buffer with the blank tile value
 * (palette bank << 12 | 0x200), then draws the folder name via text_encodeStringToTileIndexPairs_81202B4.
 * The original's stack scratch slots become C locals. The original's pop
 * restores r4-r7 to their entry values, so the adapter saves them before
 * the call (text_encodeStringToTileIndexPairs_81202B4 receives r4 and r5 as arguments) and restores them after. */

void init_folder_name_display_buffer(u32 folderIndex, u16 *bufferBase,
                                            u32 paletteBank, u32 rowWidth,
                                            u32 rowStride) {
    u32 fillTile;
    u32 firstRow;
    u32 secondRow;
    u32 nameAddr;
    s32 remaining;
    bool more;

    fillTile = (paletteBank << 12) | 0x200;
    firstRow = (u32)(uintptr_t)bufferBase;
    secondRow = (u32)(uintptr_t)bufferBase + (rowStride << 1);  /* second row starts rowStride halfwords later */
    remaining = rowWidth;

    /* Fill rowWidth halfwords in each row. The loop always runs at least once,
     * and it continues while the pre-decrement count is greater than 1 (signed). */
    do {
        ST16(firstRow, fillTile);
        ST16(secondRow, fillTile);
        firstRow += 2;
        secondRow += 2;
        more = remaining > 1;
        remaining--;
    } while (more);

    /* Folder name address: table base plus the table's stored offset for this index. */
    nameAddr = A_TextScriptFolderNames
             + (u32)TextScriptFolderNames[folderIndex];

    call_sub_81202B4_chatbox_initFolderNameDisplayBuffer_81202FC(nameAddr, firstRow, secondRow, fillTile,
                     rowStride - rowWidth);
}

/* chatbox_initFolderNameDisplayBuffer_81202FC: r0 = folder index, r1 = buffer base,
 * r2 = palette bank, r3 = row width, r4 = row stride.
 * r4-r7 are preserved: save them, run the typed code, then restore them. */
Next chatbox_initFolderNameDisplayBuffer_81202FC(void) {
    u32 entryR4 = R4, entryR5 = R5, entryR6 = R6, entryR7 = R7;
    init_folder_name_display_buffer(R0, G(u16, R1), R2, R3, entryR4);
    R4 = entryR4;
    R5 = entryR5;
    R6 = entryR6;
    R7 = entryR7;
    RETURN_TO_CALLER();
}

/* ── chatbox_fillBlankRowsAndExpandText_8120348 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r6, r7; } call_chatbox_getTextScriptPointerByIndex_804A24C_result;
/* register form: generated wrapper: chatbox_getTextScriptPointerByIndex_804A24C has no typed C interface yet */
static inline call_chatbox_getTextScriptPointerByIndex_804A24C_result call_chatbox_getTextScriptPointerByIndex_804A24C(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_getTextScriptPointerByIndex_804A24C);
    return (call_chatbox_getTextScriptPointerByIndex_804A24C_result){ R0, R6, R7 };
}

/* register form: generated wrapper: text_encodeStringToTileIndexPairs_81202B4 has no typed C interface yet */
static inline void call_sub_81202B4(u32 r0, u32 r2, u32 r3, u32 r4, u32 r5) {
    R0 = r0;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = r5;
    GUEST_CALL(text_encodeStringToTileIndexPairs_81202B4);
}

/* chatbox_fillBlankRowsAndExpandText_8120348: writes one packed tilemap word into two parallel halfword runs,
 * then calls chatbox_getTextScriptPointerByIndex_804A24C and text_encodeStringToTileIndexPairs_81202B4.
 * chatbox_index is the text index (r0), base the first destination (r1),
 * tile the tile value (r2), start the run length (r3), count the run
 * length used for the second run offset (r4). */
static void fill_text_rows_and_notify(u32 chatbox_index, u16 *base, u32 tile,
                                      s32 start, s32 count) {
    u32 fill_value = (tile << 12) | 0x200;      /* packed tilemap word */
    u32 first_ptr = (u32)(uintptr_t)base;
    u32 second_ptr = (u32)(uintptr_t)base + (count << 1);  /* second run follows the first */
    s32 remaining = start;

    /* Write the word to both runs. The original is a do-while on the signed
     * counter: it always runs once, then continues while the old count is > 1. */
    do {
        ST16(first_ptr, fill_value);
        ST16(second_ptr, fill_value);
        first_ptr += 2;
        second_ptr += 2;
    } while (remaining-- > 1);

    {
        call_chatbox_getTextScriptPointerByIndex_804A24C_result text =
            call_chatbox_getTextScriptPointerByIndex_804A24C(chatbox_index);
        call_sub_81202B4(text.r0, first_ptr, second_ptr, fill_value,
                         count - start);
    }
}

/* chatbox_fillBlankRowsAndExpandText_8120348(r0..r4) -> r7 preserved, r4-r6 preserved.
 * The callees clobber r4-r7, and the original restores them from its frame
 * with pop {r4-r7,pc}. C has no way to keep a callee's clobbered guest
 * registers from leaking out, so the adapter restores the entry values. */
Next chatbox_fillBlankRowsAndExpandText_8120348(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    fill_text_rows_and_notify(R0, G(u16, R1), R2, (s32)R3, (s32)R4);
    /* register form: restore r4-r7 after callees clobber them (original's pop) */
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_loadFolderChipGfx_8120390 ── */
/* register form: calls CopyWords outside this file, which has no typed C interface yet */
static void copy_words(u32 src, u32 dest, u32 byte_size) {
    R0 = src;
    R1 = dest;
    R2 = byte_size;
    GUEST_CALL(CopyWords);
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_load_folder_chip_gfx_chip *call_get_chip_data_sub_8120390(s32 chip_id) {
    return G(Rec_load_folder_chip_gfx_chip, chip_data_ptr_getChip8021DA8((u32)chip_id).addr);
}

GfxQueueResult queue_gfx_transfer_QueueWordAlignedGFXTransfer(u32 src, u32 dest, u32 size, u32 copy_type);
/* generated wrapper: QueueWordAlignedGFXTransfer calls its typed function queue_gfx_transfer_QueueWordAlignedGFXTransfer directly (C values, no guest registers) */
static inline void call_queue_gfx_transfer_sub_8120390(u32 src, u32 dest, u32 byte_size) {
    queue_gfx_transfer_QueueWordAlignedGFXTransfer(src, dest, byte_size, 3);
}

/* Load battle-chip graphics for a run of folder entries.
 *
 * First copies the 0x38-byte template record over `dest`. Then, for each of
 * `count` folder entries starting at `entry_array + first_entry * 0x20`:
 *   - if the entry names a chip (ID is the halfword at +0x1C shifted down
 *     past its flag bits), queues that chip's 0x80-byte image into the next
 *     GFX slot;
 *   - otherwise clears the entry's two output words.
 *
 * `gfx_slots` advances by 0x80 per chip and the per-entry output words by
 * 8 per entry. Returns nothing; the original leaves r4-r7 untouched. */
void load_folder_chip_gfx(u32 first_entry, u32 entry_array,
                                 u32 dest, u32 template_src,
                                 u32 gfx_slots, s32 count) {
    copy_words(template_src, dest, 0x38);

    u32 entry = entry_array + first_entry * 0x20;
    u32 out   = dest;
    u32 gfx   = gfx_slots;

    for (s32 i = 0; i < count; i++) {
        u32 chip_id = LD16(entry + 0x1C) >> 7;
        if (chip_id != 0) {
            Rec_load_folder_chip_gfx_chip *chip = call_get_chip_data_sub_8120390(chip_id);
            call_queue_gfx_transfer_sub_8120390(chip->unk_20, gfx, 0x80);
        } else {
            ST32(out, 0);
            ST32(out + 4, 0);
        }
        entry += 0x20;
        gfx   += 0x80;
        out   += 8;
    }
}

/* battle_loadFolderChipGfx_8120390(r0 = first entry index, r1 = entry array, r2 = dest record,
 *              r3 = template source, r4 = GFX slot base, r5 = entry count)
 * The original pushes/pops r4-r7, so r6/r7 (listed as outputs) simply keep
 * their entry values; the typed function never touches them. */
Next battle_loadFolderChipGfx_8120390(void) {
    load_folder_chip_gfx(R0, R1, R2, R3, R4, (s32)R5);
    RETURN_TO_CALLER();
}

/* ── battle_buildChipFolderOamPack_81203E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_build_chip_slot_list_chip *call_getChip8021DA8(u32 which_chip) {
    return G(Rec_build_chip_slot_list_chip, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

u32 pack_entry_slot_from_search_result(u32 search_result);
/* generated wrapper: battle_synthesizePackEntryFromChipSearchResult_811FF54 calls its typed function pack_entry_slot_from_search_result directly (C values, no guest registers) */
static inline u32 call_sub_811FF54(u32 search_result) {
    return pack_entry_slot_from_search_result(search_result);
}

/* battle_buildChipFolderOamPack_81203E4 -- build a packed chip-slot list.
 *
 * Zero-fills 0x38 bytes at the output list, then walks `count` consecutive
 * 0x20-byte entries of the table starting at entry_base + entry_index * 0x20.
 * For each entry, the halfword at +0x1C shifted right by 7 tells whether a
 * chip occupies the slot:
 *   - set:    look the chip up, map its id byte through battle_synthesizePackEntryFromChipSearchResult_811FF54 to a
 *             slot number, and store two words built from packed 16-bit
 *             halves (slot_base + slot*4, +1, then +0x20002, +0x20003)
 *             at out_list + 8*i and out_list + 8*i + 4;
 *   - clear:  store two zero words there.
 *
 * The loop is a do-while: the original only tests the counter at the bottom
 * (cmp/blt), so the body always executes at least once, even when the count
 * is zero or negative. r4 is bumped by 0x80 per iteration but never read;
 * r4-r7 are pushed/popped, so the only architectural output is r7, which
 * comes back unchanged.
 */

#define SLOT_ENTRY_SIZE     0x20    /* bytes per entry in the source table */
#define SLOT_LIST_SIZE      0x38    /* bytes zero-filled in the output list */
#define SLOT_STATUS_OFFSET  0x1C    /* status halfword within an entry */
#define CHIP_ID_OFFSET      6       /* id byte within the chip data record */
#define SLOT_ADDR_SPACING   0x20002 /* constant added to the second word */

void build_chip_slot_list(u32 entry_index, u32 entry_base,
                                 u32 out_list, u32 slot_base, u32 count)
{
    call_ZeroFillByWord(out_list, SLOT_LIST_SIZE);

    u32 entry = entry_base + entry_index * SLOT_ENTRY_SIZE;
    u32 out   = out_list;
    s32 i     = 0;

    do {
        u32 present = LD16(entry + SLOT_STATUS_OFFSET) >> 7;

        u32 word_lo, word_hi;
        if (present != 0) {
            Rec_build_chip_slot_list_chip *chip = call_getChip8021DA8(present);
            u32 slot = call_sub_811FF54(chip->unk_06);
            u32 addr = slot_base + slot * 4;
            word_lo = addr | ((addr + 1) << 16);
            word_hi = word_lo + SLOT_ADDR_SPACING;
        } else {
            word_lo = 0;
            word_hi = 0;
        }
        ST32(out, word_lo);
        ST32(out + 4, word_hi);

        entry += SLOT_ENTRY_SIZE;
        out += 8;               /* r7 gains 4 and the index gains 4: 8 per slot */
        i++;
    } while (i < (s32)count);
}

/* battle_buildChipFolderOamPack_81203E4(r0 = entry_index, r1 = entry_base, r2 = out_list,
 *             r3 = slot_base, r5 = count) -> r7 (unchanged, preserved) */
Next battle_buildChipFolderOamPack_81203E4(void) {
    build_chip_slot_list(R0, R1, R2, R3, R5);
    RETURN_TO_CALLER();
}

/* ── battle_loadChipIconSlots_8120458 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_ZeroFillByHalfword_result_battle_loadChipIconSlots_8120458;
/* register form: generated wrapper: ZeroFillByHalfword has no typed C interface yet */
static inline call_ZeroFillByHalfword_result_battle_loadChipIconSlots_8120458 call_ZeroFillByHalfword_battle_loadChipIconSlots_8120458(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByHalfword);
    return (call_ZeroFillByHalfword_result_battle_loadChipIconSlots_8120458){ R3 };
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline u8 *call_getChip8021DA8_battle_loadChipIconSlots_8120458(u32 which_chip) {
    return G(u8, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

/* battle_loadChipIconSlots_8120458: fills a table of 4-byte slot entries.
 * Each entry holds two halfword tile numbers. A slot whose chip icon is
 * unknown gets zeros. The loop always runs at least once, as in the original. */

/* True if chip_id is one of the four bytes at icon_table. */
static bool chip_icon_is_listed(u8 *icon_table, u32 chip_id) {
    for (u32 k = 0; k < 4; k++) {
        if (icon_table[k] == chip_id)
            return true;
    }
    return false;
}

/* bank:      slot bank index (each object is 0x20 bytes)
 * slot_base: byte offset of the first object within the bank
 * table:     destination table, cleared first
 * count:     number of slots to process */
static void load_chip_icon_slots(u32 bank, u32 slot_base, Rec_load_chip_icon_slots_entry *table, s32 count) {
    /* The clear routine returns r3, which becomes the palette base. */
    u32 palette_base = call_ZeroFillByHalfword_battle_loadChipIconSlots_8120458((u32)(uintptr_t)table, 0xE).r3;
    u32 slot = bank * 0x20 + slot_base;
    u32 i = 0;

    do {
        u32 icon = LD16(slot + 0x1C);     /* icon word of this object */
        u32 chip_index = icon >> 7;
        u32 chip_id = icon & 0x7F;
        Rec_load_chip_icon_slots_entry *entry = G(Rec_load_chip_icon_slots_entry, (u32)(uintptr_t)table + i * 4);
        bool listed = false;

        if (chip_index != 0) {
            u8 *icon_table = call_getChip8021DA8_battle_loadChipIconSlots_8120458(chip_index);
            listed = chip_icon_is_listed(icon_table, chip_id);
        }

        if (listed) {
            /* Two consecutive tile numbers for the chip's icon. */
            u32 tile = palette_base + chip_id * 2;
            entry->unk_00 = tile;
            entry->unk_02 = tile + 1;
        } else {
            entry->unk_00 = 0;
            entry->unk_02 = 0;
        }

        slot += 0x20;
        i++;
    } while ((s32)i < count);
}

/* Entry point: r0 bank, r1 slot_base, r2 table, r5 count.
 * r7 is restored from the stack on return, so the caller's r7 is kept
 * and nothing is written to it here. */
Next battle_loadChipIconSlots_8120458(void) {
    load_chip_icon_slots(R0, R1, G(Rec_load_chip_icon_slots_entry, R2), (s32)R5);
    RETURN_TO_CALLER();
}

/* ── battle_fillChipPackEntries_81204C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_fill_chip_pack_entries_chip_data *call_getChip8021DA8_battle_fillChipPackEntries_81204C4(u32 which_chip) {
    return G(Rec_fill_chip_pack_entries_chip_data, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

void write_battle_pack_entry(u32 *entry, s32 value, u32 base);
/* generated wrapper: battle_packChipIntoBattlePackEntry_8120504 calls its typed function write_battle_pack_entry directly (C values, no guest registers) */
static inline void call_battle_packChipIntoBattlePackEntry_8120504(u32 r0, u32 *entry, u32 base) {
    write_battle_pack_entry(entry, (s32)r0, base);
}

#define CHIP_SOURCE_RECORD_SIZE 0x20
#define CHIP_SOURCE_CHIP_HALFWORD 0x1C  /* chip id in the bits above the low 7 */
#define CHIP_ID_SHIFT 7
#define CHIP_DATA_BYTE_8 8
#define PACK_ENTRY_SIZE 8

/* Build `count` 8-byte battle pack entries from consecutive 0x20-byte chip records,
 * starting at record `first_index`. A record with chip id 0 gives a zeroed entry.
 * At least one record is always processed. */
void fill_chip_pack_entries(u32 first_index, u32 records, u32 *entries,
                                   u32 pack_arg, s32 count) {
    u32 record = first_index * CHIP_SOURCE_RECORD_SIZE + records;
    u32 entry = (u32)(uintptr_t)entries;
    s32 i = 0;

    do {
        u32 chip_id = LD16(record + CHIP_SOURCE_CHIP_HALFWORD) >> CHIP_ID_SHIFT;

        if (chip_id != 0) {
            Rec_fill_chip_pack_entries_chip_data *chip_data = call_getChip8021DA8_battle_fillChipPackEntries_81204C4(chip_id);
            call_battle_packChipIntoBattlePackEntry_8120504(
                chip_data->unk_08, G(u32, entry), pack_arg);
        } else {
            ST32(entry, 0);
            ST32(entry + 4, 0);
        }

        record += CHIP_SOURCE_RECORD_SIZE;
        entry += PACK_ENTRY_SIZE;
        i++;
    } while (i < count);
}

/* battle_fillChipPackEntries_81204C4(r0 = first record index, r1 = record array,
 * r2 = destination entries, r3 = argument forwarded to the packer, r5 = count).
 * r7 is left as it was on entry. */
Next battle_fillChipPackEntries_81204C4(void) {
    fill_chip_pack_entries(R0, R1, G(u32, R2), R3, (s32)R5);
    RETURN_TO_CALLER();
}

/* ── battle_packChipIntoBattlePackEntry_8120504 ── */
enum {
    DECIMAL_BASE_battle_packChipIntoBattlePackEntry_8120504 = 10,
    FIRST_LABEL_SLOT_OFFSET = 11,   /* first fixed slot id after the digit ids */
    SECOND_LABEL_SLOT_OFFSET = 12   /* second fixed slot id after the digit ids */
};

/* Splits value into tens and ones the way the BIOS Div does with a divisor of ten:
 * signed quotient and remainder, truncated toward zero. Then writes the two packed words
 * of the battle chip pack entry. Each word holds two slot ids, one per halfword.
 * First word: the ones digit id (base + digit + 1) in the high half and the tens digit id
 * in the low half (base when the tens digit is zero, else base + digit + 1).
 * Second word: the two fixed ids that follow the digits. */
void write_battle_pack_entry(u32 *entry, s32 value, u32 base) {
    s32 ones = value % DECIMAL_BASE_battle_packChipIntoBattlePackEntry_8120504;
    s32 tens = value / DECIMAL_BASE_battle_packChipIntoBattlePackEntry_8120504;

    u32 tens_slot = tens + base;
    if (tens != 0)
        tens_slot += 1;
    u32 ones_slot = ones + base + 1;

    entry[0] = (ones_slot << 16) | tens_slot;

    u32 first_label_slot = base + FIRST_LABEL_SLOT_OFFSET;
    u32 second_label_slot = base + SECOND_LABEL_SLOT_OFFSET;
    entry[1] = (second_label_slot << 16) | first_label_slot;
}

/* sub_8120504(r0 = value, r1 = entry address, r2 = base) -> writes two words, preserves r4-r7 */
Next battle_packChipIntoBattlePackEntry_8120504(void) {
    write_battle_pack_entry(G(u32, R1), (s32)R0, R2);
    RETURN_TO_CALLER();
}

/* ── battleObject_drawIndicatorOrStatusIcon_812053C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 status, unk1, unk2, unk3, unk4, unk6; bool c, v; } call_sprite_queueTwoOamEntries_81205C0_result;
/* register form: generated wrapper: sprite_queueTwoOamEntries_81205C0 has no typed C interface yet */
static inline call_sprite_queueTwoOamEntries_81205C0_result call_sprite_queueTwoOamEntries_81205C0(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueTwoOamEntries_81205C0);
    return (call_sprite_queueTwoOamEntries_81205C0_result){ R0, R1, R2, R3, R4, R6, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 result; bool z, n, c, v; } call_sprite_queueOamEntryThunk_802FE28_result;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result call_sprite_queueOamEntryThunk_802FE28(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result){ R0, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Attr01 bits cleared and set when the indicator is drawn (values as the original uses them). */
#define INDICATOR_ATTR_CLEAR_MASK 0xC0008000u
#define INDICATOR_ATTR_SET_BITS   0x00004000u
/* Step from the object's list position to the list position of its indicator entry.
 * This is a list index step, not a struct field offset, so no bn6f member applies. */
#define INDICATOR_ENTRY_POS_STEP  0xCu
/* Bit pattern whose sign bit alone is set: a negative carrier value for nz_flag_carrier. */
#define NEGATIVE_FLAG_CARRIER     0x80000000u

/* Value whose sign and zeroness match the given N/Z flags, so SET_FLAGS_NZ reproduces them. */
static u32 nz_flag_carrier(bool negative, bool zero) {
    if (zero)
        return 0;
    if (negative)
        return NEGATIVE_FLAG_CARRIER;
    return 1;
}

/* Queues the status icon for a battle object. Returns the value whose N/Z flags the
 * caller must see: on the early exit it is the first call's status (flags from TST),
 * otherwise it encodes the N/Z flags left by the second call. */
u32 battleObject_drawIndicatorOrStatusIcon(u32 attr01, u32 objectPos, u32 attr2) {
    call_sprite_queueTwoOamEntries_81205C0_result firstCall =
        call_sprite_queueTwoOamEntries_81205C0(attr01, objectPos, attr2, 0);

    /* Skip the early exit only when the status is negative and the callee's overflow flag is clear. */
    bool negative = (s32)firstCall.status < 0;
    if (negative != firstCall.v)
        return firstCall.status;

    /* Retarget the attribute and queue the indicator entry. */
    u32 indicatorAttr01 = (firstCall.status & ~INDICATOR_ATTR_CLEAR_MASK) | INDICATOR_ATTR_SET_BITS;
    u32 indicatorPos = objectPos + INDICATOR_ENTRY_POS_STEP;

    call_sprite_queueOamEntryThunk_802FE28_result secondCall =
        call_sprite_queueOamEntryThunk_802FE28(indicatorAttr01, indicatorPos, 0, 1);
    return nz_flag_carrier(secondCall.n, secondCall.z);
}

/* battleObject_drawIndicatorOrStatusIcon_812053C(r0 = attr01, r1 = object position, r2 = attr2)
 * -> nz c v r0 r1 r2 r3 lr. Flags and result registers come from the last callee. */
Next battleObject_drawIndicatorOrStatusIcon_812053C(void) {
    u32 flagSource = battleObject_drawIndicatorOrStatusIcon(R0, R1, R2);
    SET_FLAGS_NZ(flagSource);
    RETURN_TO_CALLER();
}

/* ── sub_8120568 ── */
/*
 * sub_8120568: Proposed name: sprite_queueTopBottomOamPair_8120568. Queues a pair of sprite OAM entries, one
 * for the top half and one for the bottom half, using a shared blended extent.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (08120568-081205C0
 * THUMB, bn6f asm32.s:39981). Contract: inputs r0 r1 r2 r3 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_8120568_typed) */
static Next L_sub_8120568(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 08120568: push {r4-r7, lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 0812056A: add r6, r3, #0 */
    r6 = r3;
    /* 0812056C: add r4, r1, #0 */
    r4 = r1;
    /* 0812056E: mov r3, #0 */
    r3 = 0;
    /* 08120570: bl sprite_queueTwoOamEntries_81205C0 */
    { R3 = r3; R4 = r4; R6 = r6; SYNC_SNAP(R5, R7) LR = (u32)0x8120574 | 1u; CALL_LEAF(sprite_queueTwoOamEntries_81205C0, 0x8120574); SYNC_CHECK(0x8120574, R5, R7); r0 = R0; lr = LR; RET_ASSERT(0x8120574); }
    /* 08120574: add r7, r0, #0 */
    r7 = ADDS(r0, 0);
    /* 08120576: tst r0, r0 */
    nz = r0 & r0;
    /* 08120578: blt loc_8120586 */
    if (COND_LT) goto L_08120586;
    /* 0812057A: mov r1, #0xb */
    r1 = 0xB;
    /* 0812057C: add r1, r1, r4 */
    r1 = r1 + r4;
    /* 0812057E: mov r2, #0 */
    r2 = 0;
    /* 08120580: mov r3, #1 */
    r3 = 1;
    /* 08120582: bl sprite_queueOamEntryThunk_802FE28 */
    { R1 = r1; R2 = r2; R3 = r3; R7 = r7; SYNC_SNAP(R4, R5, R6) LR = (u32)0x8120586 | 1u; CALL_LEAF(sprite_queueOamEntryThunk_802FE28, 0x8120586); SYNC_CHECK(0x8120586, R4, R5, R6); lr = LR; RET_ASSERT(0x8120586); }
L_08120586:;
    /* 08120586: lsl r1, r7, #0x10 */
    r1 = (r7 << 16);
    /* 08120588: lsr r1, r1, #0x10 */
    r1 = (r1 >> 16);
    /* 0812058A: asr r2, r7, #0x10 */
    r2 = (u32)((s32)r7 >> 16);
    /* 0812058C: add r2, #7 */
    r2 = r2 + 7;
    /* 0812058E: lsl r2, r2, #0x10 */
    r2 = (r2 << 16);
    /* 08120590: orr r2, r1 */
    r2 = r2 | r1;
    /* 08120592: add r0, r6, #0 */
    r0 = r6;
    /* 08120594: add r1, r4, #0 */
    r1 = r4;
    /* 08120596: mov r3, #0 */
    r3 = 0;
    /* 08120598: bl sprite_queueTwoOamEntries_81205C0 */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R7 = r7; SYNC_SNAP(R4, R5, R6) LR = (u32)0x812059C | 1u; CALL_LEAF(sprite_queueTwoOamEntries_81205C0, 0x812059C); SYNC_CHECK(0x812059C, R4, R5, R6); r0 = R0; lr = LR; v = cpu.v; RET_ASSERT(0x812059C); }
    /* 0812059C: tst r0, r0 */
    nz = r0 & r0;
    /* 0812059E: blt loc_81205B4 */
    if (COND_LT) goto L_081205B4;
    /* 081205A0: ldr r1, =0x0 */
    r1 = 0;
    /* 081205A2: bic r0, r1 */
    r0 = r0 & ~r1;
    /* 081205A4: ldr r1, =0x4000 */
    r1 = 0x4000;
    /* 081205A6: orr r0, r1 */
    r0 = r0 | r1;
    /* 081205A8: mov r1, #0xc */
    r1 = 0xC;
    /* 081205AA: add r1, r1, r4 */
    r1 = r1 + r4;
    /* 081205AC: mov r2, #0 */
    r2 = 0;
    /* 081205AE: mov r3, #1 */
    r3 = 1;
    /* 081205B0: bl sprite_queueOamEntryThunk_802FE28 */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; SYNC_SNAP(R4, R5, R6, R7) LR = (u32)0x81205B4 | 1u; CALL_LEAF(sprite_queueOamEntryThunk_802FE28, 0x81205B4); SYNC_CHECK(0x81205B4, R4, R5, R6, R7); lr = LR; RET_ASSERT(0x81205B4); }
L_081205B4:;
    /* 081205B4: pop {r4-r7, pc} */
    { u32 a = SP;
      r4 = LD32(a);
      r5 = LD32(a + 4);
      r6 = LD32(a + 8);
      r7 = LD32(a + 12);
      u32 t = LD32(a + 16);
      SP = a + 20;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * r2, r3, and LR is kept as GUEST_CALL keeps it
 */
static void sub_8120568_typed(u32 a0, u32 a1, u32 a2, u32 a3) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    R3 = a3;
    u32 return_address = LR;
    run(L_sub_8120568);
    LR = return_address;
}

/*
 * sub_8120568(r0 = a0, r1 = a1, r2 = a2, r3 = a3) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next sub_8120568(void) {
    sub_8120568_typed(R0, R1, R2, R3);
    return DONE;
}

/* ── sprite_queueTwoOamEntries_81205C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 entryAttr01, entryAttr2, entryLayer, entryPosition; } call_sprite_queueOamEntryThunk_802FE28_result_sprite_queueTwoOamEntries_81205C0;
void forward_to_sprite_queueOamEntry(void);
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 runs its typed function forward_to_sprite_queueOamEntry directly (the adapter's statements, no GUEST_CALL) */
static inline call_sprite_queueOamEntryThunk_802FE28_result_sprite_queueTwoOamEntries_81205C0 call_sprite_queueOamEntryThunk_802FE28_sprite_queueTwoOamEntries_81205C0(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    forward_to_sprite_queueOamEntry();
    return (call_sprite_queueOamEntryThunk_802FE28_result_sprite_queueTwoOamEntries_81205C0){ R4, R5, R6, R7 };
}

#define BIOS_DIV     6
#define DIGIT_COUNT  2
#define DECIMAL_BASE 10
#define U32_BIT_WIDTH 32
#define DIGIT_X_STEP_ONE_TILE   7   /* X advance when each digit graphic is one tile */
#define DIGIT_X_STEP_MULTI_TILE 8   /* X advance when each digit graphic spans several tiles */

typedef struct {
    s32 quotient;
    s32 remainder;
} DivResult;

/* register form: besides returning the BIOS division results, this leaves the quotient in r2
 * and the BIOS's |quotient| in r3, which callers see if no OAM entry gets queued. */
static DivResult bios_divide(s32 numerator, s32 denominator) {
    DivResult result;
    R0 = (u32)numerator;
    R1 = (u32)denominator;
    swi_call(BIOS_DIV);
    R2 = R0;
    result.quotient = (s32)R0;
    result.remainder = (s32)R1;
    return result;
}

/* Draw a two-digit number as two sprites, tens then ones.
 * attr01 holds OAM attributes 0 (low half) and 1 (high half, X position).
 * Digit graphic n+1 shows the digit n; graphic 0 is used for a leading zero.
 * tileShift is log2 of the tiles per digit graphic.
 * Returns attr01 advanced past both digits. */
static u32 queue_two_digit_sprites(s32 number, u32 baseAttr2, u32 attr01, u32 tileShift) {
    DivResult split = bios_divide(number, DECIMAL_BASE);
    u32 digits[DIGIT_COUNT];
    digits[0] = split.quotient;
    digits[1] = split.remainder;

    for (u32 i = 0; i < DIGIT_COUNT; i++) {
        /* a digit whose attr01 has the top bit set is not queued */
        if ((s32)attr01 >= 0) {
            u32 graphic = digits[i];
            if (i != 0 || graphic != 0)
                graphic++;

            u32 shift = tileShift & 0xFF;
            u32 tileOffset = shift < U32_BIT_WIDTH ? graphic << shift : 0;
            call_sprite_queueOamEntryThunk_802FE28_sprite_queueTwoOamEntries_81205C0(attr01, tileOffset + baseAttr2, 0, 1);
        }

        /* move X right for the next digit, keeping attribute 0 */
        u32 attr0 = attr01 & 0xFFFF;
        s32 x = (s32)attr01 >> 16;
        x += (tileShift == 0) ? DIGIT_X_STEP_ONE_TILE : DIGIT_X_STEP_MULTI_TILE;
        attr01 = (x << 16) | attr0;
    }
    return attr01;
}

/* sprite_queueTwoOamEntries_81205C0(r0 = number, r1 = base attr2, r2 = attr01, r3 = tile shift)
 * -> r0 = next attr01, r1 = its attribute 0 */
Next sprite_queueTwoOamEntries_81205C0(void) {
    R0 = queue_two_digit_sprites((s32)R0, R1, R2, R3);
    R1 = R0 & 0xFFFF;
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── battle_decodePanelTiles_8120618 ── */
/* Store two consecutive 32-bit words at dst, first word at dst, second at dst + 4. */
static void store_word_pair(u32 *dst, u32 first_word, u32 second_word) {
    u32 words[2] = { first_word, second_word };
    for (u32 i = 0; i < 2; i++)
        dst[i] = words[i];
}

/* Decode one 0x20-byte panel: if the activity flag (bits 7+ of the u16 at the contact
 * offset) is set and the low halfword of the future panel field is nonzero, clamp the
 * high halfword to 0x63, divide by 10 to get tens/ones, offset each by src_base, and pack
 * into two consecutive words at dst.  Otherwise store two zeros.
 * The struct is assumed to be oBattleObject, the closest match for the panel fields. */
static void convert_panel(BattleObject *panel_addr, u32 src_base, u32 *dst) {
    u16 flags = LD16((u32)(uintptr_t)panel_addr + oBattleObject_ContactPanelOffsetX);
    if (flags >> 7 == 0) {
        store_word_pair(dst, 0, 0);
        return;
    }

    u32 field = LD32((u32)(uintptr_t)panel_addr + oBattleObject_FuturePanelXY);
    if ((u16)field == 0) {
        store_word_pair(dst, 0, 0);
        return;
    }

    u32 high = field >> 16;
    if (high > 0x63)
        high = 0x63;

    /* Equivalent to SVC 6 (unsigned div by 10): quotient = tens digit, remainder = ones */
    u32 quotient  = high / 10;
    u32 remainder = high % 10;

    /* Low 16 bits: src_base when quotient==0, else src_base + (quotient+1)*2 */
    u32 low_bits  = (quotient == 0) ? src_base
                                    : src_base + (quotient + 1) * 2;
    /* High 16 bits: src_base + (remainder+1)*2 */
    u32 high_bits = src_base + (remainder + 1) * 2;

    u32 packed = (high_bits << 16) | low_bits;
    store_word_pair(dst, packed, packed + 0x10001);
}

/* Decode `count` 0x20-byte panels starting at index `first` in the table at `table_base`.
 * Output is two u32 words per panel at `dst` (stride 8).  The loop is do-while: it
 * executes at least once even when count is zero or negative (as signed). */
void decode_panels(u32 first, Rec_word_2023FA0 *table_base, u32 dst,
                          u32 src_base, u32 count) {
    u32 panel = first * 0x20 + (u32)(uintptr_t)table_base;
    u32 i = 0;
    do {
        convert_panel(G(BattleObject, panel), src_base, G(u32, dst));
        panel += 0x20;
        dst   += 8;
        i++;
    } while ((s32)i < (s32)count);
}

/* battle_decodePanelTiles_8120618(r0 = first panel index, r1 = table base, r2 = output buffer,
 *             r3 = tile source base, r5 = panel count) */
Next battle_decodePanelTiles_8120618(void) {
    decode_panels(R0, G(Rec_word_2023FA0, R1), R2, R3, R5);
    RETURN_TO_CALLER();
}

/* ── sprite_queueTwoSpritePairs_812068C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 packed_status, out_tile, out_position, out_extra, out_saved_first, out_saved_second; bool z, n, c, v; } call_sprite_queueTwoOamEntries_81205C0_result_sub_812068C;
/* register form: generated wrapper: sprite_queueTwoOamEntries_81205C0 has no typed C interface yet */
static inline call_sprite_queueTwoOamEntries_81205C0_result_sub_812068C call_sprite_queueTwoOamEntries_81205C0_sub_812068C(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueTwoOamEntries_81205C0);
    return (call_sprite_queueTwoOamEntries_81205C0_result_sub_812068C){ R0, R1, R2, R3, R4, R6, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 out_first, out_second, out_third, out_fourth; } call_sprite_queueOamEntryThunk_802FE28_result_sub_812068C;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result_sub_812068C call_sprite_queueOamEntryThunk_802FE28_sub_812068C(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result_sub_812068C){ R4, R5, R6, R7 };
}

enum {
    FOLLOWUP_TILE_DELTA = 0x16,   /* added to the tile argument for the extra OAM entry */
    SECOND_PAIR_STEP = 8          /* added to the upper halfword of the packed position */
};

/* Queue two sprite pairs side by side. The first pair uses first_gfx at the given
 * packed position. If it returns a non-negative value, one extra OAM entry is queued
 * with that value. The second pair uses second_gfx, placed from the same value with
 * its upper halfword moved on by 8.
 * The results and flags are those left by the last queue call. */
static void queue_two_sprite_pairs(u32 first_gfx, u32 tile, u32 position, u32 second_gfx) {
    u32 first_status = call_sprite_queueTwoOamEntries_81205C0_sub_812068C(first_gfx, tile, position, 1).packed_status;

    if ((s32)first_status >= 0)
        call_sprite_queueOamEntryThunk_802FE28_sub_812068C(first_status, tile + FOLLOWUP_TILE_DELTA, 0, 1);

    u32 low_half = first_status & 0xFFFF;
    u32 high_half = (first_status >> 16) + SECOND_PAIR_STEP;
    u32 second_position = (high_half << 16) | low_half;

    call_sprite_queueTwoOamEntries_81205C0_sub_812068C(second_gfx, tile, second_position, 1);
}

/* sprite_queueTwoSpritePairs_812068C(r0 = first gfx, r1 = tile, r2 = packed position, r3 = second gfx) */
Next sprite_queueTwoSpritePairs_812068C(void) {
    queue_two_sprite_pairs(R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── chip_giveRewardEntryList_81206C4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
GiveChipsResult give_chips_GiveChips(u32 chipIdx, u32 codeLetter, u32 count);
/* generated wrapper: GiveChips calls its typed function give_chips_GiveChips directly (C values, no guest registers) */
static inline void call_GiveChips(u32 chipIdx, u32 codeLetter, u32 count) {
    give_chips_GiveChips(chipIdx, codeLetter, count);
}

#define REWARD_ENTRY_SIZE   0x20
#define REWARD_ENTRY_AMOUNT 0x14   /* upper halfword: how many copies */
#define REWARD_ENTRY_CHIP   0x1C   /* lower halfword: chip ID (bits 7-15), code (bits 0-6) */
#define OWNER_ENTRY_COUNT   0x28

/* Give the player the chips listed in a table of 0x20-byte entries, last entry
 * first. The number of entries is held by the owner object. Entries with chip
 * ID 0 are skipped. */
static void give_listed_chips(Rec_give_listed_chips_entry *entries, SubMenu *owner) {
    u32 count = owner->PieceXOrCount;

    for (u32 i = 0; i < count; i++) {
        Rec_give_listed_chips_entry *entry = &entries[count - 1 - i];
        u32 amount = entry->unk_14 >> 16;
        u32 packed_chip = entry->unk_1C & 0xFFFF;
        u32 chip_id = packed_chip >> 7;
        u32 chip_code = packed_chip & 0x7F;

        if (chip_id != 0)
            call_GiveChips(chip_id, chip_code, amount);
    }
}

/* chip_giveRewardEntryList_81206C4(r0 = chip entry table, r5 = owner object); r5 is left unchanged */
Next chip_giveRewardEntryList_81206C4(void) {
    give_listed_chips(G(Rec_give_listed_chips_entry, R0), G(SubMenu, R5));
    RETURN_TO_CALLER();
}

/* ── pack_installChipFolderFromChipList ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
PackAddResult pack_add_chip_set_library_flag(u32 chip_idx, u32 search_item, u32 count);
/* generated wrapper: pack_addChipByIdSetLibraryFlag_8021B2A calls its typed function pack_add_chip_set_library_flag directly (C values, no guest registers) */
static inline void call_pack_addChipByIdSetLibraryFlag_8021B2A(u32 chip_idx, u32 search_item, u32 count) {
    pack_add_chip_set_library_flag(chip_idx, search_item, count);
}

#define FOLDER_CHIP_COUNT      30
#define FOLDER_SIZE_BYTES      (FOLDER_CHIP_COUNT * 2)   /* one halfword per chip */
#define CHIP_LIST_ENTRY_SIZE   0x20
#define CHIP_LIST_ID_CODE      0x1C   /* bits 0-6: chip code, bits 7-15: chip ID */

/* Give the player every chip in a 30-entry chip list (one copy each, marked in
 * the library). If the byte at params+2 is zero, the list is also written into
 * the chip folder numbered folderIndex. Entries with chip ID 0 are skipped, and
 * their folder slot is left as it was. */
static void install_chip_folder(u32 chipList, u32 folderIndex, SubMenu *params, Toolkit *toolkit) {
    u32 folderSlot = toolkit->S_Chip_2002178_Ptr
                     + folderIndex * FOLDER_SIZE_BYTES;
    u32 entry = chipList;

    for (int i = 0; i < FOLDER_CHIP_COUNT; i++) {
        u32 idAndCode = LD32(entry + CHIP_LIST_ID_CODE);
        u32 chipId = (idAndCode >> 7) & 0x1FF;
        u32 chipCode = idAndCode & 0x7F;

        if (chipId != 0) {
            if (params->JumpOffset02 == 0) {
                /* folder format: code in the high bits, ID in the low 9 */
                ST16(folderSlot, (chipCode << 9) | chipId);
            }
            call_pack_addChipByIdSetLibraryFlag_8021B2A(chipId, chipCode, 1);
        }

        folderSlot += 2;
        entry += CHIP_LIST_ENTRY_SIZE;
    }
}

/* pack_installChipFolderFromChipList(r0 = chip list, r1 = folder index, r5 = params, r10 = toolkit) */
Next pack_installChipFolderFromChipList(void) {
    install_chip_folder(R0, R1, G(SubMenu, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── pack_reAddChipsFromFolders ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Bitfield9Split split9BitsFromBitfield(u32 bitfield);
typedef struct { u32 low; u32 high; } call_split9BitsFromBitfield_8021AE0_result_pack_reAddChipsFromFolders;
/* generated wrapper: split9BitsFromBitfield_8021AE0 calls its typed function split9BitsFromBitfield directly (C values, no guest registers) */
static inline call_split9BitsFromBitfield_8021AE0_result_pack_reAddChipsFromFolders call_split9BitsFromBitfield_8021AE0_pack_reAddChipsFromFolders(u32 bitfield) {
    Bitfield9Split result = split9BitsFromBitfield(bitfield);
    return (call_split9BitsFromBitfield_8021AE0_result_pack_reAddChipsFromFolders){ result.low, result.high };
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline u8 *call_getChip8021DA8_pack_reAddChipsFromFolders(u32 which_chip) {
    return G(u8, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

PackAddResult pack_add_chip_set_library_flag(u32 chip_idx, u32 search_item, u32 count);
/* generated wrapper: pack_addChipByIdSetLibraryFlag_8021B2A calls its typed function pack_add_chip_set_library_flag directly (C values, no guest registers) */
static inline void call_pack_addChipByIdSetLibraryFlag_8021B2A_pack_reAddChipsFromFolders(u32 chip_idx, u32 search_item, u32 count) {
    pack_add_chip_set_library_flag(chip_idx, search_item, count);
}

/* Return chips from every folder except the selected one to the pack.
 * Stop at the first empty slot or invalid chip code. */
static u32 re_add_folder_chips(u32 selectedFolder) {
    enum { FOLDER_SIZE = 0x3C, CHIP_CODE_COUNT_pack_reAddChipsFromFolders = 4 };

    S2001c04 *state = eToolkit.S2001c04_Ptr;
    u32 folderCount = LD8((uintptr_t)state + 5);

    if (folderCount <= 1)
        return 0;

    for (u32 folder = 0; folder < folderCount; folder++) {
        u32 folders = eToolkit.S_Chip_2002178_Ptr;

        if (folder == selectedFolder)
            continue;

        u32 entry = folders + folder * FOLDER_SIZE;
        u32 end = entry + FOLDER_SIZE;

        do {
            call_split9BitsFromBitfield_8021AE0_result_pack_reAddChipsFromFolders chip =
                call_split9BitsFromBitfield_8021AE0_pack_reAddChipsFromFolders(LD16(entry));
            u32 chipId = chip.low;
            u32 chipCode = chip.high;

            if (chipId == 0)
                return 1;

            /* Check the code against the chip's four available codes. */
            u8 *chipData = call_getChip8021DA8_pack_reAddChipsFromFolders(chipId);
            u32 i;
            for (i = 0; i < CHIP_CODE_COUNT_pack_reAddChipsFromFolders; i++) {
                if (chipData[i] == chipCode)
                    break;
            }
            if (i == CHIP_CODE_COUNT_pack_reAddChipsFromFolders)
                return 1;

            call_pack_addChipByIdSetLibraryFlag_8021B2A_pack_reAddChipsFromFolders(chipId, chipCode, 1);
            entry += 2;
        } while ((s32)entry < (s32)end);
    }

    return 0;
}

Next pack_reAddChipsFromFolders(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    R0 = re_add_folder_chips(R0);
    R4 = saved4;
    R5 = saved5;
    R6 = saved6;
    R7 = saved7;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_81207C4 ── */
/* Each 0x20-byte row record at `rows_base` holds a packed word at +0x1C:
 *   bits 7..15  9-bit value  (row is skipped when this is zero)
 *   bits 0..6   7-bit value
 * For every row (0x1E of them) a 16-bit entry is written to the output
 * when the 9-bit value is non-zero: (7-bit value << 9) | 9-bit value.
 * The output pointer advances by 2 for every row, written or not. */
#define PACK_ROW_STRIDE      0x20
#define PACK_ROW_COUNT       0x1E
#define PACK_ROW_ATTR_OFFSET 0x1C

static void pack_row_entries(u32 rows_base, u32 out_ptr) {
    u32 row = rows_base;
    u32 rows_end = rows_base + PACK_ROW_COUNT * PACK_ROW_STRIDE;
    u32 out = out_ptr;

    /* Rows are always processed at least once (bottom-tested loop). */
    do {
        u32 packed = LD32(row + PACK_ROW_ATTR_OFFSET);
        u32 field_hi = (packed >> 7) & 0x1FF;   /* bits 7..15 */
        u32 field_lo = packed & 0x7F;           /* bits 0..6  */

        if (field_hi != 0)
            ST16(out, (field_lo << 9) | field_hi);

        out += 2;
        row += PACK_ROW_STRIDE;
    } while ((s32)row < (s32)rows_end);
}

/* sub_81207C4(r0 = rows base, r1 = output pointer) -> nothing.
 * r4..r7 are restored by the original's pop, so the adapter leaves them alone. */
Next sub_81207C4(void) {
    pack_row_entries(R0, R1);
    RETURN_TO_CALLER();
}

/* ── countEventFlagChips_81207F8 ── */
/* Register layout for the event-flag table (per iteration):
 *   [0] base flag 1, [2] base flag 2, [4] base flag 3, [6] entry count */
#define TABLE_FLAG1 0
#define TABLE_FLAG2 2
#define TABLE_FLAG3 4
#define TABLE_COUNT 6

/* Support-type table offset added to index (320 decimal) */
#define SUPPORT_TABLE_OFFSET 0x140

/* ChipData field offsets used for filtering */
#define CHIP_ATTR_FLAGS 9
#define CHIP_ATTR_SPECIAL 0x16
#define CHIP_ATTR_ELEMENT 7

/* Chip filter bit masks */
#define CHIP_FLAG_SUPPORT 0x40
#define CHIP_FLAG_MEGAMAN 0x20
#define CHIP_FLAG_ELEMENT 1

/* register form: calls TestEventFlag outside this file, which has no typed C interface yet.
 * Preserves R4-R7 per SYNC_SNAP; clobbers R1-R3 which callers read as outputs. */
static bool event_flag_set_sub_81207F8(u16 flag) {
    R0 = flag;
    GUEST_CALL(TestEventFlag);
    return !ZERO_FLAG();   /* Z set → flag clear */
}

/* register form: calls getChip8021DA8 outside this file, which has no typed C interface yet.
 * Preserves R4-R7 per SYNC_SNAP; clobbers R1-R3 which callers read as outputs. */
static u32 get_chip_data_sub_81207F8(s32 which_chip) {
    R0 = (u32)which_chip;
    GUEST_CALL(getChip8021DA8);
    return R0;
}

/* Returns the number of event-flagged chips whose type/attributes match category.
 *   4 = support category (uses alt table + SUPPORT_TABLE_OFFSET index),
 *   5 = element-gated chips (requires CHIP_FLAG_ELEMENT on chip),
 *   6 = Mega Man category (requires CHIP_FLAG_MEGAMAN on chip),
 *   0-3 = general chips (fall through to MEGAMAN/element checks).
 *
 * R1 and R2 are written at the same points as the original's ldrb/mov before TST
 * (register form: these are observable output registers with no typed C equivalent).
 * R3 is never written in the function body — callees leave their value in it. */
static u32 count_event_chips(s32 chip_type) {
    Rec_word_8120888 *table = (chip_type == 4) ? &word_8120890 : &word_8120888;
    u32 limit = LD16((u32)(uintptr_t)table + TABLE_COUNT);
    u32 count = 0;

    for (u32 idx = 0; (s32)idx <= (s32)limit; idx++) {
        /* At least one of three per-entry event flags must be set.
         * Short-circuit matches the original's bne/beq chain. */
        if (!(event_flag_set_sub_81207F8(LD16((u32)(uintptr_t)table + TABLE_FLAG1) + idx)
           || event_flag_set_sub_81207F8(LD16((u32)(uintptr_t)table + TABLE_FLAG2) + idx)
           || event_flag_set_sub_81207F8(LD16((u32)(uintptr_t)table + TABLE_FLAG3) + idx)))
            continue;

        /* Fetch chip data — support type shifts into the support table region */
        s32 chip_idx = (chip_type == 4) ? (s32)(idx + SUPPORT_TABLE_OFFSET) : (s32)idx;
        u32 chip = get_chip_data_sub_81207F8(chip_idx);

        /* Chip attribute filter.
         * register form: R1/R2 hold the last ldrb/mov pair before the TST that
         * determines the branch; they are output registers visible to callers. */
        bool qualifies;

        if (chip_type != 6) {
            /* Non-Mega Man: must have CHIP_FLAG_SUPPORT bit */
            R1 = LD8(chip + CHIP_ATTR_FLAGS);
            R2 = CHIP_FLAG_SUPPORT;
            qualifies = (R1 & R2) != 0;
        } else {
            qualifies = true;  /* type 6 jumps straight to loc_8120856 */
        }

        if (qualifies) {
            if (chip_type == 5) {
                /* Element-gated: require special attribute bit */
                R1 = LD8(chip + CHIP_ATTR_SPECIAL);
                R2 = CHIP_FLAG_ELEMENT;
                qualifies = (R1 & R2) != 0;
            } else {
                /* General or Mega Man path (loc_8120856): */
                R1 = LD8(chip + CHIP_ATTR_FLAGS);
                R2 = CHIP_FLAG_MEGAMAN;
                if (R1 & R2) {
                    qualifies = true;
                } else {
                    R1 = LD8(chip + CHIP_ATTR_SPECIAL);
                    R2 = CHIP_FLAG_ELEMENT;
                    if (R1 & R2) {
                        qualifies = false;
                    } else {
                        u32 elem = LD8(chip + CHIP_ATTR_ELEMENT);
                        qualifies = (s32)elem == chip_type;
                    }
                }
            }
        }

        if (qualifies)
            count++;
    }

    return count;
}

/* countEventFlagChips_81207F8(r0 = chip_type) -> r0 = qualifying chip count; r1/r2/r3 = callee scratch.
 * r4-r7 and lr are preserved via the function-level push/pop in the original;
 * the GUEST_CALLs' callees also preserve them per SYNC_SNAP.
 * r1/r2/r3 are clobbered by the last external call or TST, matching the original. */
Next countEventFlagChips_81207F8(void) {
    R0 = count_event_chips((s32)R0);
    RETURN_TO_CALLER();
}

/* ── getOwnedChipCountOfLibraryCategory ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_chip_matches_category_chip *call_getChip8021DA8_getOwnedChipCountOfLibraryCategory(u32 which_chip) {
    return G(Rec_chip_matches_category_chip, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7; } call_GetChipCountOfCode_result;
/* register form: generated wrapper: GetChipCountOfCode has no typed C interface yet */
static inline call_GetChipCountOfCode_result call_GetChipCountOfCode(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetChipCountOfCode);
    return (call_GetChipCountOfCode_result){ R0, R2, R3, R4, R5, R6, R7 };
}

/* getOwnedChipCountOfLibraryCategory: 08120898-08120900 THUMB, bn6f asm32.s:40058
 *
 * Counts how many copies of the player's owned chips belong to a library
 * category. Chip indices 1..0x13F are scanned. Each chip that matches the
 * category contributes the owned count of each of its four codes.
 *
 * Returns the total in r0. The original leaves no flags set for the caller. */

#define CHIP_CODE_BASE_BYTE        0x00  /* four code bytes at offsets 0..3 */
#define CHIP_CODE_COUNT            4
#define CHIP_CATEGORY_BYTE         0x07
#define CHIP_FLAGS_BYTE            0x09
#define CHIP_FLAG_SPECIAL_20       0x20  /* matches only the special category */
#define CHIP_FLAG_LISTED_40        0x40  /* chip must carry this flag to count */
#define CHIP_PRIMARY_BYTE          0x16
#define CHIP_PRIMARY_BIT           0x01

#define FIRST_CHIP_INDEX           1
#define LAST_CHIP_INDEX            0x13F
#define CATEGORY_SPECIAL           6
#define CATEGORY_LOW_LIMIT         5     /* categories below this use the category byte */

/* Returns true when the chip belongs to the requested category. */
static bool chip_matches_category(Rec_chip_matches_category_chip *chip, u32 category) {
    u8 flags = chip->unk_09;

    if ((flags & CHIP_FLAG_SPECIAL_20) && category == CATEGORY_SPECIAL)
        return true;

    if (!(flags & CHIP_FLAG_LISTED_40))
        return false;

    u8 primary = chip->unk_16;
    if ((s32)category < CATEGORY_LOW_LIMIT || category == CATEGORY_SPECIAL) {
        /* Low and special categories match on the category byte, unless the primary bit is set. */
        return !(primary & CHIP_PRIMARY_BIT)
            && chip->unk_07 == category;
    }

    /* Higher categories match whenever the primary bit is set. */
    return (primary & CHIP_PRIMARY_BIT) != 0;
}

/* Sums the owned count of every code printed on one chip. */
static u32 count_owned_codes_of_chip(u32 chip_index, u8 *chip) {
    u32 total = 0;
    for (u32 k = 0; k < CHIP_CODE_COUNT; k++) {
        u32 code = chip[k];
        total += call_GetChipCountOfCode(chip_index, code).r0;
    }
    return total;
}

u32 count_owned_in_category(u32 category) {
    u32 total = 0;
    for (u32 index = FIRST_CHIP_INDEX; index <= LAST_CHIP_INDEX; index++) {
        Rec_chip_matches_category_chip *chip = call_getChip8021DA8_getOwnedChipCountOfLibraryCategory(index);
        if (chip_matches_category(chip, category))
            total += count_owned_codes_of_chip(index, G(u8, chip));
    }
    return total;
}

/* getOwnedChipCountOfLibraryCategory(r0 = category) -> r0 = owned count */
Next getOwnedChipCountOfLibraryCategory(void) {
    R0 = count_owned_in_category(R0);
    RETURN_TO_CALLER();
}

/* ── scoreboard_buildScoreBcdTilemap_8120900 ── */
/* register form: memory_bcdConvert is an external callee; it reads r7
 * (tile-map pointer) and preserves r4-r6, so we pass r7 and restore
 * all preserved registers after the call */
static u32 bcd_convert(u32 value, u32 tile_map) {
    u32 sr4 = R4, sr5 = R5, sr6 = R6, sr7 = R7;
    R0 = value;
    R7 = tile_map;
    GUEST_CALL(memory_bcdConvert);
    u32 result = R0;
    R4 = sr4; R5 = sr5; R6 = sr6; R7 = sr7;
    return result;
}

/* register form: CopyBackgroundTiles is an external callee; we pass its
 * six arguments in r0-r6 and must restore preserved registers r4-r7 */
static void copy_bg_tiles_sub_8120900(u32 j, u32 i, u32 tile_map, u32 shadow_map) {
    u32 sr4 = R4, sr5 = R5, sr6 = R6, sr7 = R7;
    R0 = j; R1 = i; R2 = 2; R3 = tile_map;
    R4 = 0xB; R5 = 2; R6 = shadow_map;
    GUEST_CALL(CopyBackgroundTiles);
    R4 = sr4; R5 = sr5; R6 = sr6; R7 = sr7;
}

/*
 * Build an 11-column BCD score tilemap: two 4-digit numbers separated by
 * a dash, blank-padded on the left, terminated with a priority-set blank.
 * Then blit the 11x2 grid onto the background.
 *
 * Layout (one u16 per column, normal + shadow copies):
 *   col 0:        base_id            (leading blank / alignment)
 *   col 1..4:     first 4 digits     (left-padded with blanks if needed)
 *   col 5:        base_id + 0x16     (separator dash)
 *   col 6..9:     second 4 digits    (left-padded with blanks if needed)
 *   col 10:       base_id | 0x400    (terminator blank with priority bit)
 *
 * Digit tile = base_id + digit*2 + 2  (even id = foreground, odd = shadow)
 * Blank tile = base_id + 0x18
 */
void build_bcd_tilemap(u32 tile_map, u32 val1, u32 val2,
                              u32 base_id, u32 bg_j, u32 bg_i) {
    u32 shadow_map = tile_map + 22;

    u32 bcd1 = bcd_convert(val1, tile_map);
    u32 bcd2 = bcd_convert(val2, tile_map);

    /* Column 0: unconditional alignment blank */
    ST16(tile_map, base_id);
    ST16(shadow_map, base_id + 1);

    /* Columns 2, 4, 6, 8: first BCD value (4 nibbles, most-significant first) */
    s32 off = 2;
    bool seen = false;
    for (s32 shift = 12; shift >= 0; shift -= 4) {
        u32 digit = (bcd1 >> shift) & 0xF;
        if (digit == 0 && !seen && off != 8) {
            ST16(tile_map + off, base_id + 0x18);
            ST16(shadow_map + off, base_id + 0x19);
        } else {
            ST16(tile_map + off, base_id + digit * 2 + 2);
            ST16(shadow_map + off, base_id + digit * 2 + 3);
            seen = true;
        }
        off += 2;
    }

    /* Column 10: separator */
    ST16(tile_map + off, base_id + 0x16);
    ST16(shadow_map + off, base_id + 0x17);
    off += 2;

    /* Columns 12, 14, 16, 18: second BCD value */
    seen = false;
    for (s32 shift = 12; shift >= 0; shift -= 4) {
        u32 digit = (bcd2 >> shift) & 0xF;
        if (digit == 0 && !seen && off != 18) {
            ST16(tile_map + off, base_id + 0x18);
            ST16(shadow_map + off, base_id + 0x19);
        } else {
            ST16(tile_map + off, base_id + digit * 2 + 2);
            ST16(shadow_map + off, base_id + digit * 2 + 3);
            seen = true;
        }
        off += 2;
    }

    /* Column 20: terminator blank with background-priority bit (0x400) */
    u32 term = base_id | 0x400;
    ST16(tile_map + off, term);
    ST16(shadow_map + off, term + 1);

    /* Blit the completed 11x2 grid to the background layer */
    copy_bg_tiles_sub_8120900(bg_j, bg_i, tile_map, shadow_map);
}

/* scoreboard_buildScoreBcdTilemap_8120900(r0=tile_map, r1=val1, r2=val2, r3=base_tile, r4=j, r6=i) */
Next scoreboard_buildScoreBcdTilemap_8120900(void) {
    build_bcd_tilemap(R0, R1, R2, R3, R4, R6);
    RETURN_TO_CALLER();
}

/* ── battle_pickElementAndBias_81209DC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 advance_secondary_rng(void);
/* generated wrapper: GetPositiveSignedRNGSecondary calls its typed function advance_secondary_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNGSecondary(void) {
    return advance_secondary_rng();
}

PositiveRngResult step_positive_rng(void);
/* generated wrapper: GetPositiveSignedRNG calls its typed function step_positive_rng directly (C values, no guest registers) */
static inline u32 call_GetPositiveSignedRNG(void) {
    return step_positive_rng().value;
}

enum {
    FIRST_SHIFTED_ELEMENT_CATEGORY = 2,
    ELEMENT_POOL_OFFSET = 0x60,
    BIAS_TABLE_SIZE = 21
};

/* Pick an element from the category's pool and a weighted bias modifier. */
RollResult roll_table_entry(u32 index) {
    s32 pool_size = off_8120A14[index];
    s32 element_roll = call_GetPositiveSignedRNGSecondary();
    u32 element = element_roll % pool_size;

    if ((s32)index >= FIRST_SHIFTED_ELEMENT_CATEGORY)
        element += ELEMENT_POOL_OFFSET;

    s32 bias_roll = call_GetPositiveSignedRNG();
    s32 bias_slot = bias_roll % BIAS_TABLE_SIZE;
    u8 bias = byte_8120A20[bias_slot];

    return (RollResult){element & 0xFF, bias};
}

Next battle_pickElementAndBias_81209DC(void) {
    RollResult result = roll_table_entry(R0);
    R0 = result.r0;
    R1 = result.r1;
    RETURN_TO_CALLER();
}

/* ── sub_8120A38 ── */
/* Library categories counted for the screen, and the chip id whose total is probed. */
enum {
    LIBRARY_CATEGORY_CAT2 = 2,
    LIBRARY_CATEGORY_CAT5 = 5,
    TOTAL_COUNT_PROBE_CHIP_ID = 0x137,
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void remove_folder_chips_from_pack(void);
/* generated wrapper: removeFolderChipsFromPack calls its typed function remove_folder_chips_from_pack directly (C values, no guest registers) */
static inline void call_removeFolderChipsFromPack(void) {
    remove_folder_chips_from_pack();
}

u32 count_owned_in_category(u32 category);
/* generated wrapper: getOwnedChipCountOfLibraryCategory calls its typed function count_owned_in_category directly (C values, no guest registers) */
static inline u32 call_getOwnedChipCountOfLibraryCategory(u32 category) {
    return count_owned_in_category(category);
}

ChipSum compute_chip_count(u32 chip_id, Toolkit *toolkit);
/* generated wrapper: GetTotalChipCount calls its typed function compute_chip_count directly (C values, no guest registers) */
static inline void call_GetTotalChipCount(u32 chip_id) {
    compute_chip_count(chip_id, &eToolkit);
}

pack_all_folder_result add_all_folder_chips_to_pack(void);
/* generated wrapper: pack_addAllFolderChipsToPack calls its typed function add_all_folder_chips_to_pack directly (C values, no guest registers) */
static inline void call_pack_addAllFolderChipsToPack(void) {
    add_all_folder_chips_to_pack();
}

/* Owned chip counts for library categories 0, 1, 2 and 5. */
typedef struct {
    u32 cat0_count, cat1_count, cat2_count, cat5_count;
} PackRebuildResult;

/* Remove the folder chips from the pack, count the owned chips in library
 * categories 0, 1, 2 and 5, then add all folder chips back into the pack. */
static PackRebuildResult rebuild_pack_and_count_categories(void) {
    PackRebuildResult out;

    call_removeFolderChipsFromPack();
    out.cat0_count = call_getOwnedChipCountOfLibraryCategory(0);
    out.cat1_count = call_getOwnedChipCountOfLibraryCategory(1);

    /* The original subtracts this total from a stack slot, but that slot is
     * overwritten with the category 2 count before anything reads it, so the
     * subtraction has no effect and is dropped. The call itself is kept. */
    call_GetTotalChipCount(TOTAL_COUNT_PROBE_CHIP_ID);

    out.cat2_count = call_getOwnedChipCountOfLibraryCategory(LIBRARY_CATEGORY_CAT2);
    out.cat5_count = call_getOwnedChipCountOfLibraryCategory(LIBRARY_CATEGORY_CAT5);
    call_pack_addAllFolderChipsToPack();
    return out;
}

/* sub_8120A38(r4..r7 preserved) -> r0..r3 = category counts.
 * The callee wrappers clobber r5 and r7, so the entry values are restored here. */
Next sub_8120A38(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    PackRebuildResult counts = rebuild_pack_and_count_categories();
    R0 = counts.cat0_count, R1 = counts.cat1_count, R2 = counts.cat2_count, R3 = counts.cat5_count;
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── removeFolderChipsFromPack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Bitfield9Split split9BitsFromBitfield(u32 bitfield);
typedef struct { u32 low; u32 high; } call_split9BitsFromBitfield_8021AE0_result_removeFolderChipsFromPack;
/* generated wrapper: split9BitsFromBitfield_8021AE0 calls its typed function split9BitsFromBitfield directly (C values, no guest registers) */
static inline call_split9BitsFromBitfield_8021AE0_result_removeFolderChipsFromPack call_split9BitsFromBitfield_8021AE0_removeFolderChipsFromPack(u32 bitfield) {
    Bitfield9Split result = split9BitsFromBitfield(bitfield);
    return (call_split9BitsFromBitfield_8021AE0_result_removeFolderChipsFromPack){ result.low, result.high };
}

struct TakeChipsResult take_chips(u32 chip_idx, u32 chip_code, u32 amount);
/* generated wrapper: TakeChips calls its typed function take_chips directly (C values, no guest registers) */
static inline void call_TakeChips(u32 chip_idx, u32 chip_code, u32 amount) {
    take_chips(chip_idx, chip_code, amount);
}

#define FOLDER_SLOT_BYTES   0x3C   /* one pack-slot row: 30 u16 chip entries */

/* Remove every chip of the folder from the pack.
 * Walks the folder pages from the last one down to the first, and for each
 * 16-bit entry (9-bit chip id plus count bits) takes the chip out of the pack. */
void remove_folder_chips_from_pack(void) {
    u32 page = LD8((uintptr_t)eToolkit.S2001c04_Ptr + 5);

    do {
        u32 row = eToolkit.S_Chip_2002178_Ptr
                + (page - 1) * FOLDER_SLOT_BYTES;
        u32 offset;

        for (offset = 0; offset < FOLDER_SLOT_BYTES; offset += 2) {
            call_split9BitsFromBitfield_8021AE0_result_removeFolderChipsFromPack split =
                call_split9BitsFromBitfield_8021AE0_removeFolderChipsFromPack(LD16(row + offset));
            call_TakeChips(split.low, split.high, 1);
        }
        page--;
    } while ((s32)page > 0);
}

/* removeFolderChipsFromPack(): r4-r7 are restored by the original's pop, so no results are written. */
Next removeFolderChipsFromPack(void) {
    remove_folder_chips_from_pack();
    RETURN_TO_CALLER();
}

/* ── pack_addAllFolderChipsToPack ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Bitfield9Split split9BitsFromBitfield(u32 bitfield);
typedef struct { u32 low; u32 high; } call_split9BitsFromBitfield_8021AE0_result_pack_addAllFolderChipsToPack;
/* generated wrapper: split9BitsFromBitfield_8021AE0 calls its typed function split9BitsFromBitfield directly (C values, no guest registers) */
static inline call_split9BitsFromBitfield_8021AE0_result_pack_addAllFolderChipsToPack call_split9BitsFromBitfield_8021AE0_pack_addAllFolderChipsToPack(u32 bitfield) {
    Bitfield9Split result = split9BitsFromBitfield(bitfield);
    return (call_split9BitsFromBitfield_8021AE0_result_pack_addAllFolderChipsToPack){ result.low, result.high };
}

PackAddResult pack_add_chip_set_library_flag(u32 chip_idx, u32 search_item, u32 count);
typedef struct { u32 result; u32 outcome; u32 count; u32 status; } call_pack_addChipByIdSetLibraryFlag_8021B2A_result_pack_addAllFolderChipsToPack;
/* generated wrapper: pack_addChipByIdSetLibraryFlag_8021B2A calls its typed function pack_add_chip_set_library_flag directly (C values, no guest registers) */
static inline call_pack_addChipByIdSetLibraryFlag_8021B2A_result_pack_addAllFolderChipsToPack call_pack_addChipByIdSetLibraryFlag_8021B2A_pack_addAllFolderChipsToPack(u32 chip_idx, u32 search_item, u32 count) {
    PackAddResult result = pack_add_chip_set_library_flag(chip_idx, search_item, count);
    return (call_pack_addChipByIdSetLibraryFlag_8021B2A_result_pack_addAllFolderChipsToPack){ result.result, result.outcome, result.count, result.status };
}

/* Result of the last pack_addChipByIdSetLibraryFlag call, plus the folder count
 * the final SUBS r4, #1 compared. The original's flags come from that subtraction. */

/* Each folder's chip record is 30 halfword chip entries. */
#define FOLDER_CHIP_RECORD_SIZE 0x3C

/* Add every chip of every folder to the pack, counting folders down from the folder count.
 * Returns the registers left by the final pack call and the counter value of the last pass. */
pack_all_folder_result add_all_folder_chips_to_pack(void) {
    pack_all_folder_result res = {0};
    u32 folder_count_pack_addAllFolderChipsToPack = LD8((uintptr_t)eToolkit.S2001c04_Ptr + 5);
    u32 folder = folder_count_pack_addAllFolderChipsToPack;

    do {
        /* Folder records are laid out back to back; folder 1 is the first record. */
        u32 record = eToolkit.S_Chip_2002178_Ptr
                   + (folder - 1) * FOLDER_CHIP_RECORD_SIZE;
        u32 offset;

        for (offset = 0; offset < FOLDER_CHIP_RECORD_SIZE; offset += 2) {
            u32 bits = LD16(record + offset);
            call_split9BitsFromBitfield_8021AE0_result_pack_addAllFolderChipsToPack split = call_split9BitsFromBitfield_8021AE0_pack_addAllFolderChipsToPack(bits);
            call_pack_addChipByIdSetLibraryFlag_8021B2A_result_pack_addAllFolderChipsToPack added =
                call_pack_addChipByIdSetLibraryFlag_8021B2A_pack_addAllFolderChipsToPack(split.low, split.high, 1);

            res.r0 = added.result;
            res.r1 = added.outcome;
            res.r2 = added.count;
            res.r3 = added.status;
        }

        res.last_count = folder;
        folder -= 1;
    } while ((s32)folder > 0);

    return res;
}

/* pack_addAllFolderChipsToPack: r0..r3 as left by the last pack call; flags from the final
 * SUBS r4, #1 (compare of the counter with 1). r4..r7 and lr are preserved automatically. */
Next pack_addAllFolderChipsToPack(void) {
    pack_all_folder_result res = add_all_folder_chips_to_pack();
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    R3 = res.r3;
    SET_FLAGS_CMP(res.last_count, 1);
    RETURN_TO_CALLER();
}

/* ── countNaviFolderChipsWithElement_8120AE8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_GetCurPETNavi_result_countNaviFolderChipsWithElement_8120AE8;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result_countNaviFolderChipsWithElement_8120AE8 call_GetCurPETNavi_countNaviFolderChipsWithElement_8120AE8(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result_countNaviFolderChipsWithElement_8120AE8){ R0, R3 };
}

typedef struct { u32 r0, r3; } call_GetCurPETNaviStatsByte_result_countNaviFolderChipsWithElement_8120AE8;
/* register form: generated wrapper: GetCurPETNaviStatsByte has no typed C interface yet */
static inline call_GetCurPETNaviStatsByte_result_countNaviFolderChipsWithElement_8120AE8 call_GetCurPETNaviStatsByte_countNaviFolderChipsWithElement_8120AE8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (call_GetCurPETNaviStatsByte_result_countNaviFolderChipsWithElement_8120AE8){ R0, R3 };
}

Bitfield9Split split9BitsFromBitfield(u32 bitfield);
/* generated wrapper: split9BitsFromBitfield_8021AE0 calls its typed function split9BitsFromBitfield directly (C values, no guest registers) */
static inline u32 call_split9BitsFromBitfield_8021AE0(u32 bitfield) {
    return split9BitsFromBitfield(bitfield).low;
}

typedef struct { u32 r0, r2; } call_getChip8021DA8_result_countNaviFolderChipsWithElement_8120AE8;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result_countNaviFolderChipsWithElement_8120AE8 call_getChip8021DA8_countNaviFolderChipsWithElement_8120AE8(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result_countNaviFolderChipsWithElement_8120AE8){ R0, R2 };
}

/* Each folder block is 30 chips of 2 bytes (9-bit chip id in a halfword). */
#define NAVI_FOLDER_BLOCK_BYTES  0x3C
#define CHIP_ELEMENT_OFFSET      7

/* Counts the chips in the current Navi's folder block whose element matches.
 * Returns the count. */
static u32 count_navi_folder_chips_with_element(u32 element, Toolkit *toolkit) {
    u32 navi = call_GetCurPETNavi_countNaviFolderChipsWithElement_8120AE8().r0;
    u32 navi_stat = call_GetCurPETNaviStatsByte_countNaviFolderChipsWithElement_8120AE8(navi, 0x2D).r0;

    /* The folder pointer is read after the calls above, as the original does. */
    u32 folder_base = toolkit->S_Chip_2002178_Ptr;
    u32 block = folder_base + navi_stat * NAVI_FOLDER_BLOCK_BYTES;

    u32 count = 0;
    for (u32 offset = 0; offset < NAVI_FOLDER_BLOCK_BYTES; offset += 2) {
        u32 bitfield = LD16(block + offset);
        u32 chip_id = call_split9BitsFromBitfield_8021AE0(bitfield);
        u32 chip_data = call_getChip8021DA8_countNaviFolderChipsWithElement_8120AE8(chip_id).r0;

        if (LD8(chip_data + CHIP_ELEMENT_OFFSET) == element)
            count++;
    }
    return count;
}

/* countNaviFolderChipsWithElement_8120AE8(r0 = element, r10 = toolkit) -> r0 = count.
 * r4-r7 are restored by the original's pop, so they are left untouched here. */
Next countNaviFolderChipsWithElement_8120AE8(void) {
    R0 = count_navi_folder_chips_with_element(R0, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── get_countChipsWithByte7 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Bitfield9Split split9BitsFromBitfield(u32 bitfield);
/* generated wrapper: split9BitsFromBitfield_8021AE0 calls its typed function split9BitsFromBitfield directly (C values, no guest registers) */
static inline u32 call_split9BitsFromBitfield_8021AE0_get_countChipsWithByte7(u32 bitfield) {
    return split9BitsFromBitfield(bitfield).low;
}

typedef struct { u32 r0, r2; } call_getChip8021DA8_result_get_countChipsWithByte7;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result_get_countChipsWithByte7 call_getChip8021DA8_get_countChipsWithByte7(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result_get_countChipsWithByte7){ R0, R2 };
}

/* Count how many of the chips in the 30-entry list at list_addr (16-bit entries)
 * have byte 7 of their ChipData equal to wanted_byte.
 * The original reloads wanted_byte from the stack for each compare and leaves it
 * in r1, so it is returned alongside the count. */
#define CHIP_LIST_BYTES 0x3C   /* 30 entries of 2 bytes each */
#define CHIPDATA_BYTE7  7

typedef struct {
    u32 count;
    u32 wanted_byte;
} CountChipsResult;

static CountChipsResult count_chips_with_byte7(u32 wanted_byte, u32 list_addr) {
    u32 count = 0;
    for (u32 offset = 0; offset < CHIP_LIST_BYTES; offset += 2) {
        u32 bitfield = LD16(list_addr + offset);
        u32 chip_id = call_split9BitsFromBitfield_8021AE0_get_countChipsWithByte7(bitfield);
        u32 chip_data = call_getChip8021DA8_get_countChipsWithByte7(chip_id).r0;
        if (LD8(chip_data + CHIPDATA_BYTE7) == wanted_byte)
            count++;
    }
    CountChipsResult result = { count, wanted_byte };
    return result;
}

/* get_countChipsWithByte7(r0 = wanted byte, r1 = list address) -> r0 = match count, r1 = wanted byte */
Next get_countChipsWithByte7(void) {
    CountChipsResult result = count_chips_with_byte7(R0, R1);
    R0 = result.count;
    R1 = result.wanted_byte;
    RETURN_TO_CALLER();
}

/* ── style_getChipOverrideCode_8120B54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_notZero_eByte200AD04_result;
/* register form: generated wrapper: notZero_eByte200AD04 has no typed C interface yet */
static inline call_notZero_eByte200AD04_result call_notZero_eByte200AD04(void) {
    GUEST_CALL(notZero_eByte200AD04);
    return (call_notZero_eByte200AD04_result){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r4, r5, r6; } call_sub_803F674_result;
/* register form: generated wrapper: rfu_countPlayersByStatus has no typed C interface yet */
static inline call_sub_803F674_result call_sub_803F674(void) {
    GUEST_CALL(rfu_countPlayersByStatus);
    return (call_sub_803F674_result){ R0, R4, R5, R6 };
}

u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

typedef struct { u32 r1; } call_sub_8144D30_result;
/* register form: generated wrapper: eEnableTimer5 has no typed C interface yet */
static inline call_sub_8144D30_result call_sub_8144D30(void) {
    GUEST_CALL(eEnableTimer5);
    return (call_sub_8144D30_result){ R1 };
}

typedef struct { u32 r1, r2; } call_link_getSlotState_803F740_result;
/* register form: generated wrapper: link_getSlotState_803F740 has no typed C interface yet */
static inline call_link_getSlotState_803F740_result call_link_getSlotState_803F740(u32 r0) {
    R0 = r0;
    GUEST_CALL(link_getSlotState_803F740);
    return (call_link_getSlotState_803F740_result){ R1, R2 };
}

/*
 * style_getChipOverrideCode_8120B54: determine the style-override code for a chip.
 *
 * Checks a RAM guard byte, a battle-state value, and the slot state,
 * then scans a fixed table to map the chip value (r2) to a small code
 * stored in a result table.
 *
 * Outputs r0 = the code, r1/r2 = from callee wrappers,
 * r3 = column index found (or input value on short-circuit paths).
 */

/* Fixed table addresses in ROM. */
#define A_byte_8120BB4 ((u32)0x08120BB4)  /* base-key lookup table (6 u32 entries) */
#define A_byte_8120BCC ((u32)0x08120BCC)  /* result table (6 u32 entries, last = 0xFF) */

typedef struct { u32 r0; u32 r3; } style_result_t;

static style_result_t compute_style_override(u32 chip_value, u32 in_r3) {
    style_result_t res;
    res.r3 = in_r3; /* pass-through on short-circuit paths */

    /* Guard: byte_200AD04.  Z set (byte == 0) => guard clear, skip to default. */
    call_notZero_eByte200AD04_result notzero_res = call_notZero_eByte200AD04();
    if (notzero_res.z) {
        res.r0 = LD32(A_byte_8120BCC + 0x14);
        return res;
    }

    /* Battle phase: rfu_countPlayersByStatus returns state >= 2 means late battle. */
    call_sub_803F674_result state_res = call_sub_803F674();
    if ((s32)state_res.r0 >= 2) {
        /* Check battle-effects flag bit 3 (effect active). */
        u32 effects = call_GetBattleEffects(); /* reads r10, returns r0 */
        if ((effects & 8) == 0) {
            /* No active effect: query alternate table via eEnableTimer5, then default. */
            call_sub_8144D30();
            res.r0 = LD32(A_byte_8120BCC + 0x14);
            return res;
        }
    }

    /* Slot check: style-swap slot 4 (r0 = 4). */
    call_link_getSlotState_803F740_result slot_res = call_link_getSlotState_803F740(4);
    if (slot_res.r1 != 0) {
        res.r0 = LD32(A_byte_8120BCC + 0x14);
        return res;
    }

    /* Scan the base-key table: 6 rows × 15 columns.
     * Each row's entry is a base chip value; column offset indexes within 15 consecutive chips.
     * Row offsets into byte_8120BB4: 0, 4, 8, 12, 16, 20 (loop bound 0x18 = 24).
     * Match returns the corresponding entry from byte_8120BCC at the same row offset. */
    for (u32 row_off = 0; row_off < 0x18; row_off += 4) {
        u32 base = byte_8120BB4[row_off / sizeof(*byte_8120BB4)];
        for (u32 col = 0; col < 15; col++) {
            if (base + col == chip_value) {
                res.r0 = byte_8120BCC[row_off / sizeof(*byte_8120BCC)];
                res.r3 = col;
                return res;
            }
        }
    }

    /* No match in any row: r3 = 15 (last inner-loop value), lookup at offset 0x14. */
    res.r0 = LD32(A_byte_8120BCC + 0x14);
    res.r3 = 15;
    return res;
}

/* style_getChipOverrideCode_8120B54(r2 = chip_value, r10 = toolkit ptr for GetBattleEffects, lr = caller)
 * -> r0 = style code, r3 = column found (or unchanged), r1/r2/r4/r5/r7/lr left by callees */
Next style_getChipOverrideCode_8120B54(void) {
    style_result_t result = compute_style_override(R2, R3);
    R0 = result.r0;
    R3 = result.r3;
    RETURN_TO_CALLER();
}

/* ── pet_copyNaviStatsToCurrent_8120BE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 statByte; u32 auxResult; bool carry; bool overflow; } call_GetCurPETNaviStatsByte_result;
/* register form: generated wrapper: GetCurPETNaviStatsByte has no typed C interface yet */
static inline call_GetCurPETNaviStatsByte_result call_GetCurPETNaviStatsByte(u32 slot, u32 statOffset) {
    R0 = slot;
    R1 = statOffset;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (call_GetCurPETNaviStatsByte_result){ R0, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 naviSlot; u32 statePtr; } call_GetCurPETNavi_result_sub_8120BE4;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result_sub_8120BE4 call_GetCurPETNavi_sub_8120BE4(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result_sub_8120BE4){ R0, R3 };
}

typedef struct { u32 offsetLeft; u32 valueLeft; u32 auxResult; } call_SetCurPETNaviStatsByte_result;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result call_SetCurPETNaviStatsByte(u32 naviSlot, u32 statOffset, u32 value) {
    R0 = naviSlot;
    R1 = statOffset;
    R2 = value;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result){ R1, R2, R3 };
}

/* Copy five PET navi stat bytes (offsets 0x09, 0x2D..0x30) from the default
 * PET (slot 0) to the currently selected navi. The reads all happen before
 * the target lookup, and the writes follow in the same order as the original.
 * The leftover results of the last SetCurPETNaviStatsByte call stay in the
 * guest registers for the caller. */
void copy_pet_navi_stats(void) {
    /* Read the five stat bytes from the default PET (slot 0). */
    u32 saved09 = call_GetCurPETNaviStatsByte(0, 0x09).statByte;
    u32 saved2D = call_GetCurPETNaviStatsByte(0, 0x2D).statByte;
    u32 saved2E = call_GetCurPETNaviStatsByte(0, 0x2E).statByte;
    u32 saved2F = call_GetCurPETNaviStatsByte(0, 0x2F).statByte;
    u32 saved30 = call_GetCurPETNaviStatsByte(0, 0x30).statByte;

    /* Target: the navi currently selected on the PET. */
    u32 targetNavi = call_GetCurPETNavi_sub_8120BE4().naviSlot;

    /* Write the five saved bytes into the target navi. */
    call_SetCurPETNaviStatsByte(targetNavi, 0x09, saved09);
    call_SetCurPETNaviStatsByte(targetNavi, 0x2D, saved2D);
    call_SetCurPETNaviStatsByte(targetNavi, 0x2E, saved2E);
    call_SetCurPETNaviStatsByte(targetNavi, 0x2F, saved2F);
    call_SetCurPETNaviStatsByte(targetNavi, 0x30, saved30);
}

/* pet_copyNaviStatsToCurrent_8120BE4() -> the leftover results of the last
 * SetCurPETNaviStatsByte callee are left in the guest registers. */
Next pet_copyNaviStatsToCurrent_8120BE4(void) {
    copy_pet_navi_stats();
    RETURN_TO_CALLER();
}

/* ── gfx_fillTilemapConsecutiveBanded_8120C94 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword_gfx_fillTilemapConsecutiveBanded_8120C94(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

/* Clears width * rows halfwords at dest, then writes consecutive tile numbers in
 * two-row bands: each column puts tile in the upper row and tile + 1 in the row
 * below it, advancing tile by 2 per column. The row loop runs at least once. */
static void fill_tilemap_banded(u32 dest, u32 width, u32 rows, u32 first_tile) {
    u32 stride = width << 1;    /* bytes per tilemap row */
    u32 tile = first_tile;
    u32 row = 0;

    call_ZeroFillByHalfword_gfx_fillTilemapConsecutiveBanded_8120C94(dest, stride * rows);

    do {
        u32 offset = 0;
        do {
            ST16(dest + offset, tile);
            tile++;
            ST16(dest + stride + offset, tile);
            tile++;
            offset += 2;
        } while ((s32)offset < (s32)stride);

        /* Advance past the two rows just written. */
        dest += stride + offset;
        row++;
    } while ((s32)row < (s32)rows);
}

/* gfx_fillTilemapConsecutiveBanded_8120C94(r0 = dest, r1 = width, r2 = rows, r3 = first tile)
 * The original's final pop {r4-r7,pc} restores r5, r6 and r7 to their entry values,
 * so this routine leaves them unchanged and writes no output registers. */
Next gfx_fillTilemapConsecutiveBanded_8120C94(void) {
    fill_tilemap_banded(R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── battleObject_advanceAnimTableBy0xFF_8120CC8 ── */
/* Marker byte that ends the animation table data. */
enum {
    ANIM_TABLE_END_MARKER = 0xFF
};

/* Read one byte out of an animation table at the given index. A 0xFF byte
 * marks the end of the table: when the caller's index lands on it, the read
 * wraps around to the table's first byte and the index reported back to the
 * caller becomes 0; otherwise the requested index passes through untouched. */

anim_table_read_result read_anim_table_byte(u32 index, u8 *table) {
    anim_table_read_result res;
    u32 first = table[index];

    res.tested = first;
    if (first == ANIM_TABLE_END_MARKER) {
        res.byte = table[0]; /* wrap around to the first table byte */
        res.index = 0;
    } else {
        res.byte = first;
        res.index = index;
    }
    return res;
}

/* battleObject_advanceAnimTableBy0xFF_8120CC8(index, table) ->
 *   index (0 when the slot held the end marker), byte read,
 *   table pointer copy, index copy; carry/overflow as the original's
 *   compare against 0xFF leaves them (carry set iff the first byte read was 0xFF,
 *   overflow clear). */
Next battleObject_advanceAnimTableBy0xFF_8120CC8(void) {
    R2 = R1;
    R3 = R0;
    anim_table_read_result res = read_anim_table_byte(R0, G(u8, R1));
    R0 = res.index;
    R1 = res.byte;
    SET_FLAGS_CMP(res.tested, 0xFF);
    RETURN_TO_CALLER();
}

/* ── petNaviTryGiveElementFolder_8120D10 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_GetCurPETNavi_result_petNaviTryGiveElementFolder_8120D10;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result_petNaviTryGiveElementFolder_8120D10 call_GetCurPETNavi_petNaviTryGiveElementFolder_8120D10(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result_petNaviTryGiveElementFolder_8120D10){ R0, R3 };
}

typedef struct { u32 r0; } call_GetCurPETNaviStatsByte_result_petNaviTryGiveElementFolder_8120D10;
/* register form: generated wrapper: GetCurPETNaviStatsByte has no typed C interface yet */
static inline call_GetCurPETNaviStatsByte_result_petNaviTryGiveElementFolder_8120D10 call_GetCurPETNaviStatsByte_petNaviTryGiveElementFolder_8120D10(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (call_GetCurPETNaviStatsByte_result_petNaviTryGiveElementFolder_8120D10){ R0 };
}

typedef struct { u32 r0, r2, r3, r4, r6; } call_countNaviFolderChipsWithElement_8120AE8_result;
/* register form: generated wrapper: countNaviFolderChipsWithElement_8120AE8 has no typed C interface yet */
static inline call_countNaviFolderChipsWithElement_8120AE8_result call_countNaviFolderChipsWithElement_8120AE8(u32 r0) {
    R0 = r0;
    GUEST_CALL(countNaviFolderChipsWithElement_8120AE8);
    return (call_countNaviFolderChipsWithElement_8120AE8_result){ R0, R2, R3, R4, R6 };
}

typedef struct { u32 r3, r4, r5, r6, r7; } call_GiveFolder_result;
/* register form: generated wrapper: GiveFolder has no typed C interface yet */
static inline call_GiveFolder_result call_GiveFolder(u32 r0) {
    R0 = r0;
    GUEST_CALL(GiveFolder);
    return (call_GiveFolder_result){ R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0; } call_isFolderSlotInUse_81377EC_result;
/* register form: generated wrapper: isFolderSlotInUse_81377EC has no typed C interface yet */
static inline call_isFolderSlotInUse_81377EC_result call_isFolderSlotInUse_81377EC(u32 r0) {
    R0 = r0;
    GUEST_CALL(isFolderSlotInUse_81377EC);
    return (call_isFolderSlotInUse_81377EC_result){ R0 };
}

/* register form: generated wrapper: get_sChipEntryAt has no typed C interface yet */
static inline u32 call_get_sChipEntryAt(u32 r0) {
    R0 = r0;
    GUEST_CALL(get_sChipEntryAt);
    return R0;
}

ChipLimitCheck check_element_chip_limits(u32 element);
/* generated wrapper: petNaviCheckElementChipLimits calls its typed function check_element_chip_limits directly (C values, no guest registers) */
static inline bool call_petNaviCheckElementChipLimits(u32 element) {
    ChipLimitCheck result = check_element_chip_limits(element);
    return result.over_limit == 0;
}

typedef struct { u32 r2, r3; } call_SetCurPETNaviStatsByte_result_petNaviTryGiveElementFolder_8120D10;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_petNaviTryGiveElementFolder_8120D10 call_SetCurPETNaviStatsByte_petNaviTryGiveElementFolder_8120D10(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_petNaviTryGiveElementFolder_8120D10){ R2, R3 };
}

/* Result codes returned in r1 (0 means nothing needed doing). */
enum {
    ELEMENT_FOLDER_NOT_NEEDED = 0,
    ELEMENT_FOLDER_KEPT       = 0x0F,  /* the folder is already held and was left as is */
    ELEMENT_FOLDER_GIVEN      = 0x10,  /* the folder was handed out */
    ELEMENT_FOLDER_REGIVEN    = 0x11   /* the held folder failed the chip check, so it was given again */
};

#define ELEMENT_FOLDER_ID          0x22
#define FOLDER_SLOT_COUNT          3
#define NAVI_STAT_ELEMENT1_LIMIT   0x0B
#define NAVI_STAT_ELEMENT2_LIMIT   0x0C
#define NAVI_STAT_ELEMENT_FOLDER   0x2D  /* folder slot holding the element folder */
#define S2001C04_FOLDER_COUNT      5

/* True if the navi's folder has more chips of this element than its stat allows. */
static bool exceeds_element_limit(u32 navi, u32 limit_stat, u32 element) {
    s32 limit = call_GetCurPETNaviStatsByte_petNaviTryGiveElementFolder_8120D10(navi, limit_stat).r0;
    s32 count = call_countNaviFolderChipsWithElement_8120AE8(element).r0;
    return count > limit;
}

static u32 folder_count(Toolkit *toolkit) {
    return LD8((u32)(uintptr_t)toolkit->S2001c04_Ptr + S2001C04_FOLDER_COUNT);
}

/* Hand out the element folder and return the slot it went into (the newest one). */
static u32 give_element_folder(Toolkit *toolkit) {
    call_GiveFolder(ELEMENT_FOLDER_ID);
    return folder_count(toolkit) - 1;
}

/* True if the folder in this slot fails the element chip limit check (Z clear). */
static bool held_folder_fails_check(u32 slot) {
    u32 entry = call_get_sChipEntryAt(slot);
    bool check = call_petNaviCheckElementChipLimits(entry);
    return !check;
}

/* If the current PET navi's folder is over either element chip limit, make sure
 * it has the element folder and record which slot that folder is in.
 * A nonzero skip_check keeps an already held folder without checking its chips. */
static u32 try_give_element_folder(u32 skip_check, Toolkit *toolkit) {
    u32 navi = call_GetCurPETNavi_petNaviTryGiveElementFolder_8120D10().r0;
    u32 result;
    u32 slot;

    if (!exceeds_element_limit(navi, NAVI_STAT_ELEMENT1_LIMIT, 1) &&
        !exceeds_element_limit(navi, NAVI_STAT_ELEMENT2_LIMIT, 2))
        return ELEMENT_FOLDER_NOT_NEEDED;

    result = ELEMENT_FOLDER_KEPT;
    if (folder_count(toolkit) == 1) {
        result = ELEMENT_FOLDER_GIVEN;
        slot = give_element_folder(toolkit);
    } else {
        /* slot of the element folder if it is already held */
        slot = call_isFolderSlotInUse_81377EC(ELEMENT_FOLDER_ID).r0;
        if ((s32)slot >= FOLDER_SLOT_COUNT) {
            result = ELEMENT_FOLDER_GIVEN;
            slot = give_element_folder(toolkit);
        } else if (skip_check == 0 && held_folder_fails_check(slot)) {
            result = ELEMENT_FOLDER_REGIVEN;
            slot = give_element_folder(toolkit);
        }
    }

    call_SetCurPETNaviStatsByte_petNaviTryGiveElementFolder_8120D10(navi, NAVI_STAT_ELEMENT_FOLDER, slot);
    return result;
}

/* petNaviTryGiveElementFolder_8120D10(r0 = skip chip check) -> r1 = result code, flags */
Next petNaviTryGiveElementFolder_8120D10(void) {
    R1 = try_give_element_folder(R0, G(Toolkit, R10));
    SET_FLAGS_ADD(R1, 0);  /* N/Z from the result, C and V clear */
    RETURN_TO_CALLER();
}

/* ── petNaviCheckElementChipLimits ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3; } call_GetCurPETNavi_result_petNaviCheckElementChipLimits;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result_petNaviCheckElementChipLimits call_GetCurPETNavi_petNaviCheckElementChipLimits(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result_petNaviCheckElementChipLimits){ R0, R3 };
}

typedef struct { u32 r0, r3; } call_GetCurPETNaviStatsByte_result_petNaviCheckElementChipLimits;
/* register form: generated wrapper: GetCurPETNaviStatsByte has no typed C interface yet */
static inline call_GetCurPETNaviStatsByte_result_petNaviCheckElementChipLimits call_GetCurPETNaviStatsByte_petNaviCheckElementChipLimits(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (call_GetCurPETNaviStatsByte_result_petNaviCheckElementChipLimits){ R0, R3 };
}

typedef struct { u32 r0, r1, r2, r4, r6, r7; } call_get_countChipsWithByte7_result;
/* register form: generated wrapper: get_countChipsWithByte7 has no typed C interface yet */
static inline call_get_countChipsWithByte7_result call_get_countChipsWithByte7(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(get_countChipsWithByte7);
    return (call_get_countChipsWithByte7_result){ R0, R1, R2, R4, R6, R7 };
}

/* Result of the chip-limit check. over_limit is 1 if a chip count exceeds its
 * limit, else 0. count and limit are the operands of the last comparison the
 * original made; that comparison sets the condition flags. */

/* Checks the element's chip count against the current PET NAVI's two limits:
 * stat 0x0B for chip class 1, stat 0x0C for chip class 2. */
ChipLimitCheck check_element_chip_limits(u32 element) {
    ChipLimitCheck check;
    u32 navi = call_GetCurPETNavi_petNaviCheckElementChipLimits().r0;

    /* Class 1: stat 0x0B against the class-1 chip count */
    check.limit = call_GetCurPETNaviStatsByte_petNaviCheckElementChipLimits(navi, 0xB).r0;
    check.count = call_get_countChipsWithByte7(1, element).r0;
    check.over_limit = 1;
    if ((s32)check.count > (s32)check.limit)
        return check;

    /* Class 2: stat 0x0C against the class-2 chip count */
    check.limit = call_GetCurPETNaviStatsByte_petNaviCheckElementChipLimits(navi, 0xC).r0;
    check.count = call_get_countChipsWithByte7(2, element).r0;
    check.over_limit = 0;
    if ((s32)check.count > (s32)check.limit)
        check.over_limit = 1;
    return check;
}

/* petNaviCheckElementChipLimits(r0 = element) -> r0 = 1 if over a limit, else 0.
 * The original moves the result into r0 and tests it: N and Z of it, C and V clear. */
Next petNaviCheckElementChipLimits(void) {
    ChipLimitCheck check = check_element_chip_limits(R0);
    R0 = check.over_limit;
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── reloadCurNaviBaseStats_8120df0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r3; } call_GetCurPETNaviStatsHword_result_reloadCurNaviBaseStats_8120df0;
/* register form: generated wrapper: GetCurPETNaviStatsHword has no typed C interface yet */
static inline call_GetCurPETNaviStatsHword_result_reloadCurNaviBaseStats_8120df0 call_GetCurPETNaviStatsHword_reloadCurNaviBaseStats_8120df0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsHword);
    return (call_GetCurPETNaviStatsHword_result_reloadCurNaviBaseStats_8120df0){ R0, R1, R3 };
}

typedef struct { u32 r0, r3; } call_GetCurPETNaviStatsByte_result_reloadCurNaviBaseStats_8120df0;
/* register form: generated wrapper: GetCurPETNaviStatsByte has no typed C interface yet */
static inline call_GetCurPETNaviStatsByte_result_reloadCurNaviBaseStats_8120df0 call_GetCurPETNaviStatsByte_reloadCurNaviBaseStats_8120df0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (call_GetCurPETNaviStatsByte_result_reloadCurNaviBaseStats_8120df0){ R0, R3 };
}

typedef struct { u32 r0, r3; } call_GetCurPETNavi_result_reloadCurNaviBaseStats_8120df0;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result_reloadCurNaviBaseStats_8120df0 call_GetCurPETNavi_reloadCurNaviBaseStats_8120df0(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result_reloadCurNaviBaseStats_8120df0){ R0, R3 };
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_reloadCurNaviBaseStats_8120df0;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_reloadCurNaviBaseStats_8120df0 call_TestEventFlagFromImmediate_reloadCurNaviBaseStats_8120df0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_reloadCurNaviBaseStats_8120df0){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; } call_SetCurPETNaviStatsByte_result_reloadCurNaviBaseStats_8120df0;
/* register form: generated wrapper: SetCurPETNaviStatsByte has no typed C interface yet */
static inline call_SetCurPETNaviStatsByte_result_reloadCurNaviBaseStats_8120df0 call_SetCurPETNaviStatsByte_reloadCurNaviBaseStats_8120df0(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsByte);
    return (call_SetCurPETNaviStatsByte_result_reloadCurNaviBaseStats_8120df0){ R0, R1, R2, R3 };
}

u32 get_navi_stats_index(u32 pet_navi);
/* generated wrapper: GetNaviStatsIndexGivenCurPETNavi calls its typed function get_navi_stats_index directly (C values, no guest registers) */
static inline u32 call_GetNaviStatsIndexGivenCurPETNavi(u32 pet_navi) {
    return get_navi_stats_index(pet_navi);
}

typedef struct { u32 r4; } call_init_8013B4E_result;
/* register form: generated wrapper: init_8013B4E has no typed C interface yet */
static inline call_init_8013B4E_result call_init_8013B4E(u32 r0, u32 r1, u32 r4, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(init_8013B4E);
    return (call_init_8013B4E_result){ R4 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_SetCurPETNaviStatsHword_result;
/* register form: generated wrapper: SetCurPETNaviStatsHword has no typed C interface yet */
static inline call_SetCurPETNaviStatsHword_result call_SetCurPETNaviStatsHword(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(SetCurPETNaviStatsHword);
    return (call_SetCurPETNaviStatsHword_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0; u32 *r2; u32 r4; } call_get_progressStageFlagIndex_result;
/* register form: generated wrapper: get_progressStageFlagIndex has no typed C interface yet */
static inline call_get_progressStageFlagIndex_result call_get_progressStageFlagIndex(u32 r2, u32 r4, u32 r6) {
    R2 = r2;
    R4 = r4;
    R6 = r6;
    GUEST_CALL(get_progressStageFlagIndex);
    return (call_get_progressStageFlagIndex_result){ R0, G(u32, R2), R4 };
}

typedef struct { u32 r2, r4, r8, r9; Toolkit *r10; u32 r11, r12; } call_pet_reloadCurNaviEffects_result;
/* register form: generated wrapper: pet_reloadCurNaviEffects has no typed C interface yet */
static inline call_pet_reloadCurNaviEffects_result call_pet_reloadCurNaviEffects(u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(pet_reloadCurNaviEffects);
    return (call_pet_reloadCurNaviEffects_result){ R2, R4, R8, R9, G(Toolkit, R10), R11, R12 };
}

#define STAT_TABLE_END   0xFFFFFFFFu
#define STAT_CUR_HP      0x40   /* the 16-bit HP stat; the other stats are bytes */
#define STAT_MAX_HP      0x42
#define STAT_BASE_HP     0x3E
#define STAT_ID_A        0x0A
#define STAT_ID_B        0x0B
#define STAT_ID_C        0x0C
#define EVENT_163_ARG0   1
#define EVENT_163_ARG1   0x63
#define MAP_GROUP_LIMIT  0x80   /* map groups >= this do not get HP restored */

typedef struct {
    u32 r0, r1, r2;
    u32 cmp_a, cmp_b;   /* operands for the adapter's final SET_FLAGS_CMP */
} ReloadNaviResult;

static ReloadNaviResult make_result(u32 r0, u32 r1, u32 r2, u32 cmp_a, u32 cmp_b) {
    ReloadNaviResult out;
    out.r0 = r0; out.r1 = r1; out.r2 = r2;
    out.cmp_a = cmp_a; out.cmp_b = cmp_b;
    return out;
}

/* Express N/Z/C/V left by a callee as a CMP a, b with the same flags. */
static void flags_as_cmp(bool z, bool n, bool c, bool v, u32 *a, u32 *b) {
    if (z)                      { *a = 0;          *b = 0; }
    else if (!n && c && !v)     { *a = 1;          *b = 0; }
    else if (n && !c && !v)     { *a = 0;          *b = 1; }
    else if (!n && c && v)      { *a = 0x80000000; *b = 1; }
    else if (n && !c && v)      { *a = 0;          *b = 0x80000000; }
    else if (n && c && !v)      { *a = 0xFFFFFFFF; *b = 1; }
    else                        { *a = 1;          *b = 0xFFFFFFFF; }
}

/* Final step: if the map group allows it, set the navi's current HP to stage HP. */
static ReloadNaviResult restore_hp_if_in_map(Toolkit *toolkit, u32 navi, u32 stage_hp,
                                             u32 r0, u32 r1, u32 r2) {
    GameState *game_state = toolkit->GameStatePtr;
    u32 map_group = game_state->MapGroup;
    if ((s32)map_group >= MAP_GROUP_LIMIT)
        return make_result(map_group, r1, r2, map_group, MAP_GROUP_LIMIT);

    call_SetCurPETNaviStatsHword_result s = call_SetCurPETNaviStatsHword(navi, STAT_CUR_HP, stage_hp);
    u32 a, b;
    flags_as_cmp(s.z, s.n, s.c, s.v, &a, &b);
    return make_result(s.r0, s.r1, s.r2, a, b);
}

/* Snapshot the current navi's base stats into a stack buffer, then write them
 * back for the navi that is now active (re-initialising stats / HP as needed). */
static ReloadNaviResult reload_cur_navi_base_stats(Toolkit *toolkit, u32 buf, u32 r5,
                                                   u32 r8, u32 r9, u32 r11, u32 r12) {
    u32 r0 = 0, r1 = 0, r2 = 0;
    u32 off = 0;

    /* Pass 1: read every listed stat of the current PET navi into buf. */
    for (;;) {
        u32 stat = byte_81210C8[off / sizeof(*byte_81210C8)];
        if (stat == STAT_TABLE_END)
            break;
        u32 navi_id = G(S2001c04, G(Toolkit, toolkit)->S2001c04_Ptr)->CurPETNaviId;
        u32 value;
        if (stat == STAT_CUR_HP)
            value = call_GetCurPETNaviStatsHword_reloadCurNaviBaseStats_8120df0(navi_id, STAT_CUR_HP).r0;
        else
            value = call_GetCurPETNaviStatsByte_reloadCurNaviBaseStats_8120df0(navi_id, stat).r0;
        ST32(buf + off, value);
        off += 4;
    }
    r1 = STAT_TABLE_END;
    r2 = STAT_TABLE_END;

    u32 navi = call_GetCurPETNavi_reloadCurNaviBaseStats_8120df0().r0;
    r0 = navi;

    if (navi == 0) {
        call_TestEventFlagFromImmediate_result_reloadCurNaviBaseStats_8120df0 t = call_TestEventFlagFromImmediate_reloadCurNaviBaseStats_8120df0(EVENT_163_ARG0, EVENT_163_ARG1);
        r0 = t.r0;
        r1 = t.r1;
        if (t.z) {
            /* Navi 0 and event 163 not set: write back the byte stats only. */
            for (off = 0;; off += 4) {
                r1 = byte_81210C8[off / sizeof(*byte_81210C8)];
                r2 = STAT_TABLE_END;
                if (r1 == STAT_CUR_HP)
                    continue;
                if (r1 == STAT_TABLE_END)
                    return make_result(r0, r1, r2, r1, r2);
                r2 = LD32(buf + off);
                call_SetCurPETNaviStatsByte_result_reloadCurNaviBaseStats_8120df0 s = call_SetCurPETNaviStatsByte_reloadCurNaviBaseStats_8120df0(0, r1, r2);
                r0 = s.r0; r1 = s.r1; r2 = s.r2;
            }
        }
    }

    /* Re-init the stats of the active navi; init may move the buffer pointer. */
    u32 stats_index = call_GetNaviStatsIndexGivenCurPETNavi(navi);
    buf = call_init_8013B4E(stats_index, navi, buf, off, navi).r4;
    r0 = stats_index;
    r1 = navi;

    /* Pass 2: write the saved stats back. */
    for (off = 0;; off += 4) {
        r0 = call_GetCurPETNavi_reloadCurNaviBaseStats_8120df0().r0;
        r1 = byte_81210C8[off / sizeof(*byte_81210C8)];
        r2 = STAT_TABLE_END;
        if (r1 == STAT_CUR_HP) {
            r2 = LD32(buf + off);
            call_SetCurPETNaviStatsHword_result s = call_SetCurPETNaviStatsHword(r0, r1, r2);
            r0 = s.r0; r1 = s.r1; r2 = s.r2;
        } else if (r1 == STAT_TABLE_END) {
            break;
        } else {
            if (r1 == STAT_ID_B || r1 == STAT_ID_C || r1 == STAT_ID_A) {
                /* These three are left alone when event 163 is set. */
                if (!call_TestEventFlagFromImmediate_reloadCurNaviBaseStats_8120df0(EVENT_163_ARG0, EVENT_163_ARG1).z)
                    continue;
            }
            r2 = LD32(buf + off);
            call_SetCurPETNaviStatsByte_result_reloadCurNaviBaseStats_8120df0 s = call_SetCurPETNaviStatsByte_reloadCurNaviBaseStats_8120df0(r0, r1, r2);
            r0 = s.r0; r1 = s.r1; r2 = s.r2;
        }
    }

    u32 end_ptr = buf + off;   /* points at the terminator slot of the saved stats */

    call_TestEventFlagFromImmediate_result_reloadCurNaviBaseStats_8120df0 t = call_TestEventFlagFromImmediate_reloadCurNaviBaseStats_8120df0(EVENT_163_ARG0, EVENT_163_ARG1);
    r0 = t.r0;
    r1 = t.r1;

    if (!t.z) {
        /* Event 163 set: reset HP stats from the stage table, reload navi effects. */
        navi = call_GetCurPETNavi_reloadCurNaviBaseStats_8120df0().r0;
        u32 stage_table = off_8120F44[navi];
        call_get_progressStageFlagIndex_result gp = call_get_progressStageFlagIndex(stage_table, navi, off);
        navi = gp.r4;
        u32 stage_hp = gp.r2[gp.r0];

        call_SetCurPETNaviStatsHword_result s = call_SetCurPETNaviStatsHword(navi, STAT_MAX_HP, stage_hp);
        s = call_SetCurPETNaviStatsHword(navi, STAT_BASE_HP, stage_hp);

        call_pet_reloadCurNaviEffects_result pr =
            call_pet_reloadCurNaviEffects(r5, stage_hp, end_ptr, r8, r9, r11, r12);
        navi = pr.r4;
        toolkit = pr.r10;

        call_GetCurPETNaviStatsHword_result_reloadCurNaviBaseStats_8120df0 g = call_GetCurPETNaviStatsHword_reloadCurNaviBaseStats_8120df0(navi, STAT_MAX_HP);
        return restore_hp_if_in_map(toolkit, navi, g.r0, g.r0, g.r1, pr.r2);
    }

    /* Event 163 clear. */
    navi = call_GetCurPETNavi_reloadCurNaviBaseStats_8120df0().r0;
    if (navi == 0)
        return make_result(navi, r1, r2, 0, 0);

    u32 stage_table = off_8120F44[navi];
    call_get_progressStageFlagIndex_result gp = call_get_progressStageFlagIndex(stage_table, navi, off);
    navi = gp.r4;
    u32 stage_hp = gp.r2[gp.r0];

    call_SetCurPETNaviStatsHword_result s = call_SetCurPETNaviStatsHword(navi, STAT_MAX_HP, stage_hp);
    s = call_SetCurPETNaviStatsHword(navi, STAT_BASE_HP, stage_hp);
    return restore_hp_if_in_map(toolkit, navi, stage_hp, s.r0, s.r1, s.r2);
}

/* Stack frame helper. */
static ReloadNaviResult reload_with_frame(void) {
    /* register form: the 0x40-byte stats buffer lives on the guest stack and its address
     * is passed to init_8013B4E; r4-r7 are callee-saved in the original (push/pop) and
     * must be restored after the wrappers have run. */
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    SP -= 0x40;
    ReloadNaviResult res = reload_cur_navi_base_stats(G(Toolkit, R10), SP, R5, R8, R9, R11, R12);
    SP += 0x40;
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    return res;
}

/* reloadCurNaviBaseStats_8120df0(r5, r8, r9, r10 = toolkit, r11, r12) */
Next reloadCurNaviBaseStats_8120df0(void) {
    ReloadNaviResult res = reload_with_frame();
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);
    RETURN_TO_CALLER();
}

/* ── get_progressStageFlagIndex ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r3; bool z, n, v; } call_TestEventFlag_result;
/* register form: generated wrapper: TestEventFlag has no typed C interface yet */
static inline call_TestEventFlag_result call_TestEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(TestEventFlag);
    return (call_TestEventFlag_result){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), OVERFLOW_FLAG() };
}

/* Scan the progress-stage flag table from the last entry down to the first and
 * return the index (0..6) of the first flag that is set; returns 0 if none is set.
 * Table entries are 32-bit flag IDs at A_off_8121128, offsets 0x18 down to 0. */
u32 find_progress_stage_flag_index(void) {
    for (u32 table_offset = 0x18; ; table_offset -= 4) {
        u32 flag_id = off_8121128[table_offset / sizeof(*off_8121128)];
        /* TestEventFlag reports "set" as Z clear. */
        if (!call_TestEventFlag(flag_id).z)
            return table_offset >> 2;
        if (table_offset == 0)
            return 0;
    }
}

/* get_progressStageFlagIndex: r0 = stage flag index. r2 and r4 are restored by the original. */
Next get_progressStageFlagIndex(void) {
    R0 = find_progress_stage_flag_index();
    RETURN_TO_CALLER();
}

/* ── clearWorkArea_200DCF0_8121144 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

/* Zero the 0x18-halfword work area at word_200DCF0 (ZeroFillByHalfword does the fill).
 * The original's push/pop only saves registers the callee does not change, so nothing is restored here. */
static void clear_work_area(void) {
    call_ZeroFillByHalfword(A_word_200DCF0, 0x18);
}

/* clearWorkArea_200DCF0_8121144(lr = return address). Inputs and outputs are unchanged. */
Next clearWorkArea_200DCF0_8121144(void) {
    clear_work_area();
    RETURN_TO_CALLER();
}

/* ── battle_getCurNaviStatDelta_8121198 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_battle_getCurNaviStatDelta_8121198(void) {
    return read_cur_pet_navi().navi;
}

/* Navi stat delta: the current navi's base stat from the toolkit's navi block,
 * minus a per-navi table entry (halfword, indexed by the navi's id * 2). */
u32 navi_stat_delta(void) {
    S2001c04 *navi_block = eToolkit.S2001c04_Ptr;
    u32 base_stat = LD32((u32)(uintptr_t)navi_block + 0x30);

    u32 navi_id = call_GetCurPETNavi_battle_getCurNaviStatDelta_8121198();
    u32 table_offset = navi_id << 1;
    u32 table_value = byte_81211B4[table_offset / sizeof(*byte_81211B4)];

    return base_stat - table_value;
}

/* battle_getCurNaviStatDelta_8121198() -> r0. The original restores r4 from the
 * stack before returning, so r4 is left untouched here. */
Next battle_getCurNaviStatDelta_8121198(void) {
    R0 = navi_stat_delta();
    RETURN_TO_CALLER();
}
