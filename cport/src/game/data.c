/*
 * data.c: readable functions of bn6f data.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── sub_8061408 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_npc_byte_19(OverworldNPCObject *npc);
typedef struct { u32 result; bool z; bool n; } call_sub_809F904_result;
/* generated wrapper: sub_809F904 calls its typed function clear_npc_byte_19 directly (C values, no guest registers) */
static inline call_sub_809F904_result call_sub_809F904_sub_8061408(OverworldNPCObject *npc) {
    u32 result = clear_npc_byte_19(npc);
    return (call_sub_809F904_result){ result, result == 0, (s32)result < 0 };
}

/* sub_8061408: cutscene setup, then call sub_809F904 with r5 as the argument.
 * Writes -4 << 16 (0xFFFC0000) at cutscene +0x74 and 1 << 15 (0x8000) at +0x78.
 *
 * Flags at return: the original's lsl/neg leave C = 0 and V = 0, and the callee
 * sets only N and Z. The adapter must reproduce that. SET_FLAGS_ADD(a, b) sets
 * C = 0 and V = 0 whenever the sum has no carry and no signed overflow, so the
 * pair below encodes the callee's N and Z with those carry and overflow values. */
typedef struct {
    u32 r0;
    u32 flag_a;
    u32 flag_b;
} cutscene_call_result;

static cutscene_call_result start_cutscene_and_call(OverworldNPCObject *arg) {
    CutsceneState *cutscene = eToolkit.CutsceneStatePtr;
    ST32((u32)(uintptr_t)cutscene + 0x74, 0xFFFC0000u);
    ST32((u32)(uintptr_t)cutscene + 0x78, 0x00008000u);

    call_sub_809F904_result callee = call_sub_809F904_sub_8061408(arg);

    cutscene_call_result out;
    out.r0 = callee.result;
    if (callee.z) {
        /* 0 + 0: Z = 1, N = 0, C = 0, V = 0 */
        out.flag_a = 0;
        out.flag_b = 0;
    } else if (callee.n) {
        /* 0x80000000 + 1: N = 1, Z = 0, C = 0, V = 0 */
        out.flag_a = 0x80000000u;
        out.flag_b = 1;
    } else {
        /* 1 + 1: N = 0, Z = 0, C = 0, V = 0 */
        out.flag_a = 1;
        out.flag_b = 1;
    }
    return out;
}

/* sub_8061408(r5 = arg) -> r0 = callee's result; flags as described above. */
Next sub_8061408(void) {
    cutscene_call_result res = start_cutscene_and_call(G(OverworldNPCObject, R5));
    R0 = res.r0;
    SET_FLAGS_ADD(res.flag_a, res.flag_b);
    RETURN_TO_CALLER();
}

/* ── sub_8061422 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_npc_byte_19(OverworldNPCObject *npc);
typedef struct { u32 result; bool z; bool n; } call_sub_809F904_result_sub_8061422;
/* generated wrapper: sub_809F904 calls its typed function clear_npc_byte_19 directly (C values, no guest registers) */
static inline call_sub_809F904_result_sub_8061422 call_sub_809F904_sub_8061422(OverworldNPCObject *npc) {
    u32 result = clear_npc_byte_19(npc);
    return (call_sub_809F904_result_sub_8061422){ result, result == 0, (s32)result < 0 };
}

/* Fields without known names: the toolkit's pointer to the motion state, the
 * speed and deceleration in that state, and the object's value being moved. */
#define TOOLKIT_MOTION_STATE_PTR 0x10
#define MOTION_SPEED             0x74
#define MOTION_DECELERATION      0x78
#define OBJECT_OFFSET            0x2C

typedef struct {
    u32 r0;          /* new offset, or sub_809F904's result once it runs out */
    u32 speed;
    u32 deceleration;
    u32 flag_value;  /* compared with 0, gives the flags left on return */
} DecelerateResult;

/* Slow the motion down by one step and move the object by the new speed.
 * Once the object's offset reaches 0 (or passes it), pin it there and run
 * sub_809F904 on the object. */
static DecelerateResult step_decelerating_offset(OverworldNPCObject *object) {
    CutsceneState *motion = eToolkit.CutsceneStatePtr;
    u32 offset = LD32((u32)(uintptr_t)object + OBJECT_OFFSET);
    DecelerateResult result;

    result.speed = LD32((u32)(uintptr_t)motion + MOTION_SPEED);
    result.deceleration = LD32((u32)(uintptr_t)motion + MOTION_DECELERATION);
    result.speed -= result.deceleration;
    ST32((u32)(uintptr_t)motion + MOTION_SPEED, result.speed);

    offset += result.speed;
    ST32((u32)(uintptr_t)object + OBJECT_OFFSET, offset);

    if ((s32)offset > 0) {
        result.r0 = offset;
        result.flag_value = offset;
    } else {
        ST32((u32)(uintptr_t)object + OBJECT_OFFSET, 0);
        call_sub_809F904_result_sub_8061422 finished = call_sub_809F904_sub_8061422(object);
        result.r0 = finished.result;
        /* a value with the same N and Z as the callee left */
        result.flag_value = finished.z ? 0 : finished.n ? 0x80000000u : 1;
    }
    return result;
}

/* sub_8061422(r5 = object) -> r0, r1 = speed, r2 = deceleration, flags */
Next sub_8061422(void) {
    DecelerateResult result = step_decelerating_offset(G(OverworldNPCObject, R5));
    R0 = result.r0;
    R1 = result.speed;
    R2 = result.deceleration;
    SET_FLAGS_CMP(result.flag_value, 0);
    RETURN_TO_CALLER();
}

/* ── sub_8061B6C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; bool z, n; } call_sub_809F904_result_sub_8061B6C;
/* register form: generated wrapper: sub_809F904 has no typed C interface yet */
static inline call_sub_809F904_result_sub_8061B6C call_sub_809F904_sub_8061B6C(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_809F904);
    return (call_sub_809F904_result_sub_8061B6C){ R0, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Set the two cutscene-state parameters at +0x74 and +0x78 (0x50000 and 0x8000),
 * then run sub_809F904 on the current object. */
static void set_cutscene_params_and_update(u32 r5) {
    u32 cutsceneState = LD32(A_eToolkit + oToolkit_CutsceneStatePtr);

    ST32(cutsceneState + 0x74, 5 << 16);
    ST32(cutsceneState + 0x78, 1 << 15);

    /* r0 and N/Z are returned to our caller exactly as this call leaves them */
    call_sub_809F904_sub_8061B6C(r5);
}

/* sub_8061B6C(r5) -> r0, nz, c (all as left by sub_809F904) */
Next sub_8061B6C(void) {
    /* the original's shift that builds 0x8000 clears C before the call */
    cpu.c = 0;
    set_cutscene_params_and_update(R5);
    RETURN_TO_CALLER();
}

/* ── sub_8061B84 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_npc_byte_19(OverworldNPCObject *npc);
typedef struct { u32 result; bool z; bool n; } call_sub_809F904_result_sub_8061B84;
/* generated wrapper: sub_809F904 calls its typed function clear_npc_byte_19 directly (C values, no guest registers) */
static inline call_sub_809F904_result_sub_8061B84 call_sub_809F904_sub_8061B84(OverworldNPCObject *npc) {
    u32 result = clear_npc_byte_19(npc);
    return (call_sub_809F904_result_sub_8061B84){ result, result == 0, (s32)result < 0 };
}

/* Cutscene scroll step for the actor in r5. The position at +0x2C advances by the
 * cutscene step; past the lower limit the actor is clamped and handed to sub_809F904.
 * Assumes sub_809F904 leaves r1, r2 and C/V alone (its contract lists only r0 and nz).
 * Flags are given as a compare for C/V (cmp_lhs vs cmp_rhs), then nz_value for N/Z. */
typedef struct {
    u32 r0, r1, r2;
    u32 cmp_lhs, cmp_rhs;
    u32 nz_value;
} CutsceneStepResult;

#define CUTSCENE_POS_LIMIT    0xFFE00000u  /* -0x20 << 16 */
#define CUTSCENE_SCROLL_STEP  0x18000u     /*  3 << 15    */

static CutsceneStepResult cutscene_scroll_actor(OverworldNPCObject *actor) {
    CutsceneStepResult res;
    CutsceneState *state = eToolkit.CutsceneStatePtr;

    /* The cutscene's per-frame step is its speed minus the stored delta. */
    u32 speed = LD32((u32)(uintptr_t)state + 0x74);
    u32 delta = LD32((u32)(uintptr_t)state + 0x78);
    u32 step = speed - delta;
    ST32((u32)(uintptr_t)state + 0x74, step);
    res.r2 = delta;

    /* Advance the actor's position by the step. */
    u32 y = LD32((u32)(uintptr_t)actor + 0x2C) + step;
    ST32((u32)(uintptr_t)actor + 0x2C, y);

    if ((s32)y > (s32)CUTSCENE_POS_LIMIT) {
        /* Still above the limit: subtract one scroll step from the counter at +0x24. */
        u32 counter = LD32((u32)(uintptr_t)actor + 0x24);
        u32 next = counter - CUTSCENE_SCROLL_STEP;
        ST32((u32)(uintptr_t)actor + 0x24, next);
        res.r0 = next;
        res.r1 = CUTSCENE_SCROLL_STEP;
        res.cmp_lhs = counter;
        res.cmp_rhs = CUTSCENE_SCROLL_STEP;
        res.nz_value = next;
        return res;
    }

    /* Past the limit: clamp the position and let sub_809F904 handle the actor. */
    ST32((u32)(uintptr_t)actor + 0x2C, CUTSCENE_POS_LIMIT);
    call_sub_809F904_result_sub_8061B84 cb = call_sub_809F904_sub_8061B84(actor);
    res.r0 = cb.result;
    res.r1 = CUTSCENE_POS_LIMIT;
    res.cmp_lhs = y;                 /* C/V still come from the compare before the call */
    res.cmp_rhs = CUTSCENE_POS_LIMIT;
    /* Encode the callee's Z and N as a value with those same flags. */
    res.nz_value = cb.z ? 0u : (cb.n ? 0x80000000u : 1u);
    return res;
}

/* sub_8061B84(r5 = actor) -> r0, r1, r2; NZCV as the original leaves them */
Next sub_8061B84(void) {
    CutsceneStepResult res = cutscene_scroll_actor(G(OverworldNPCObject, R5));
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    SET_FLAGS_CMP(res.cmp_lhs, res.cmp_rhs);
    SET_FLAGS_NZ(res.nz_value);
    RETURN_TO_CALLER();
}

/* ── sub_8061BB6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_npc_byte_19(OverworldNPCObject *npc);
typedef struct { u32 result; bool z; bool n; } call_sub_809F904_result_sub_8061BB6;
/* generated wrapper: sub_809F904 calls its typed function clear_npc_byte_19 directly (C values, no guest registers) */
static inline call_sub_809F904_result_sub_8061BB6 call_sub_809F904_sub_8061BB6(OverworldNPCObject *npc) {
    u32 result = clear_npc_byte_19(npc);
    return (call_sub_809F904_result_sub_8061BB6){ result, result == 0, (s32)result < 0 };
}

#define TOOLKIT_MOTION_STATE_PTR_sub_8061BB6 0x10     /* toolkit field: pointer to the motion state */
#define MOTION_VELOCITY          0x74
#define MOTION_DECELERATION_sub_8061BB6      0x78
#define OBJECT_DRIFT_POS         0x24
#define OBJECT_MOVE_POS          0x2C
#define MOVE_STOP_POS            0x500000 /* 80.0 in 16.16 fixed point */
#define DRIFT_STEP               0x18000  /* 1.5 in 16.16 fixed point */

typedef struct {
    u32 r0;           /* new drift position, or sub_809F904's result */
    u32 r1;           /* drift step, or the stop position */
    u32 deceleration;
    u32 cmp_a;        /* operands of the last compare/subtract (C and V) */
    u32 cmp_b;
    u32 nz_value;     /* value giving the final N and Z */
} SlideResult;

/* Slow the object's movement and advance it. While it is still short of the stop
 * position, also drift it along the other axis; once it arrives, clamp it there
 * and run sub_809F904. */
static SlideResult update_decelerating_slide(OverworldNPCObject *object) {
    SlideResult result;
    CutsceneState *motion = eToolkit.CutsceneStatePtr;
    u32 position = LD32((u32)(uintptr_t)object + OBJECT_MOVE_POS);
    u32 velocity = LD32((u32)(uintptr_t)motion + MOTION_VELOCITY);

    result.deceleration = LD32((u32)(uintptr_t)motion + MOTION_DECELERATION_sub_8061BB6);
    velocity -= result.deceleration;
    ST32((u32)(uintptr_t)motion + MOTION_VELOCITY, velocity);

    position += velocity;
    ST32((u32)(uintptr_t)object + OBJECT_MOVE_POS, position);

    if ((s32)position > MOVE_STOP_POS) {
        u32 drift = LD32((u32)(uintptr_t)object + OBJECT_DRIFT_POS);

        result.r0 = drift - DRIFT_STEP;
        ST32((u32)(uintptr_t)object + OBJECT_DRIFT_POS, result.r0);
        result.r1 = DRIFT_STEP;
        result.cmp_a = drift;
        result.cmp_b = DRIFT_STEP;
        result.nz_value = result.r0;
    } else {
        ST32((u32)(uintptr_t)object + OBJECT_MOVE_POS, MOVE_STOP_POS);
        call_sub_809F904_result_sub_8061BB6 arrived = call_sub_809F904_sub_8061BB6(object);

        result.r0 = arrived.result;
        result.r1 = MOVE_STOP_POS;
        /* C and V remain from the position compare; N and Z come from the callee */
        result.cmp_a = position;
        result.cmp_b = MOVE_STOP_POS;
        result.nz_value = arrived.z ? 0 : (arrived.n ? 0x80000000u : 1);
    }
    return result;
}

/* sub_8061BB6(r5 = object) -> r0, r1, r2, flags */
Next sub_8061BB6(void) {
    SlideResult result = update_decelerating_slide(G(OverworldNPCObject, R5));
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.deceleration;
    SET_FLAGS_CMP(result.cmp_a, result.cmp_b);
    SET_FLAGS_NZ(result.nz_value);
    RETURN_TO_CALLER();
}

/* ── sub_8061BE6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; bool z, n; } call_sub_809F904_result_sub_8061BE6;
/* register form: generated wrapper: sub_809F904 has no typed C interface yet */
static inline call_sub_809F904_result_sub_8061BE6 call_sub_809F904_sub_8061BE6(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_809F904);
    return (call_sub_809F904_result_sub_8061BE6){ R0, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Clear two fields of the cutscene state, then tail-forward r5 to sub_809F904.
 * Returns sub_809F904's result (its r0 and flags). */
static call_sub_809F904_result_sub_8061BE6 reset_cutscene_fields_and_call(u32 r5) {
    CutsceneState *cutscene = eToolkit.CutsceneStatePtr;
    ST32((u32)(uintptr_t)cutscene + 0x74, 0);
    ST32((u32)(uintptr_t)cutscene + 0x78, 1u << 15);
    return call_sub_809F904_sub_8061BE6(r5);
}

/* sub_8061BE6(r5 = arg) -> r0, flags from sub_809F904 */
Next sub_8061BE6(void) {
    /* Flags come from the callee's result; this adapter sets NZ from its r0,
     * and the carry flag is whatever sub_809F904 leaves (not exposed by its wrapper). */
    call_sub_809F904_result_sub_8061BE6 res = reset_cutscene_fields_and_call(R5);
    R0 = res.r0;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8061BFE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_npc_byte_19(OverworldNPCObject *npc);
typedef struct { u32 result; bool z; bool n; } call_sub_809F904_result_sub_8061BFE;
/* generated wrapper: sub_809F904 calls its typed function clear_npc_byte_19 directly (C values, no guest registers) */
static inline call_sub_809F904_result_sub_8061BFE call_sub_809F904_sub_8061BFE(OverworldNPCObject *npc) {
    u32 result = clear_npc_byte_19(npc);
    return (call_sub_809F904_result_sub_8061BFE){ result, result == 0, (s32)result < 0 };
}

/* Field offsets: the motion block the toolkit points to, and the r5 object. */
#define TOOLKIT_MOTION_PTR  0x10
#define MOTION_SPEED_sub_8061BFE        0x74
#define MOTION_DECEL        0x78
#define OBJECT_OFFSET_sub_8061BFE       0x2C

/* The object's offset is clamped here (-32.0 in 16.16 fixed point). */
#define OFFSET_LIMIT        0xFFE00000u

typedef struct {
    u32 r0;       /* new offset, or sub_809F904's result once the limit is reached */
    u32 decel;    /* amount the speed dropped by this step */
    u32 offset;   /* new offset as compared with the limit (gives C and V) */
    u32 nzValue;  /* a value with the final N and Z flags */
} SlideResult_sub_8061BFE;

/* Slow the speed by one step and move the object's offset by it.
 * When the offset reaches the limit, clamp it and call sub_809F904. */
static SlideResult_sub_8061BFE step_decelerating_offset_sub_8061BFE(OverworldNPCObject *object) {
    CutsceneState *motion = eToolkit.CutsceneStatePtr;
    u32 offset = LD32((u32)(uintptr_t)object + OBJECT_OFFSET_sub_8061BFE);
    u32 speed = LD32((u32)(uintptr_t)motion + MOTION_SPEED_sub_8061BFE);
    u32 decel = LD32((u32)(uintptr_t)motion + MOTION_DECEL);
    SlideResult_sub_8061BFE result;

    speed -= decel;
    ST32((u32)(uintptr_t)motion + MOTION_SPEED_sub_8061BFE, speed);
    offset += speed;
    ST32((u32)(uintptr_t)object + OBJECT_OFFSET_sub_8061BFE, offset);

    result.r0 = offset;
    result.decel = decel;
    result.offset = offset;
    result.nzValue = offset - OFFSET_LIMIT;

    if ((s32)offset <= (s32)OFFSET_LIMIT) {
        ST32((u32)(uintptr_t)object + OBJECT_OFFSET_sub_8061BFE, OFFSET_LIMIT);
        call_sub_809F904_result_sub_8061BFE done = call_sub_809F904_sub_8061BFE(object);
        result.r0 = done.result;
        /* carry the callee's N/Z out as a representative value */
        result.nzValue = done.z ? 0u : (done.n ? 0x80000000u : 1u);
    }
    return result;
}

/* sub_8061BFE(r5 = object) -> r0, r1 = limit, r2 = speed step, nz, c, v */
Next sub_8061BFE(void) {
    SlideResult_sub_8061BFE result = step_decelerating_offset_sub_8061BFE(G(OverworldNPCObject, R5));
    R0 = result.r0;
    R1 = OFFSET_LIMIT;
    R2 = result.decel;
    SET_FLAGS_CMP(result.offset, OFFSET_LIMIT);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── sub_80652A0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; bool z, n; } call_sub_809F904_result_sub_80652A0;
/* register form: generated wrapper: sub_809F904 has no typed C interface yet */
static inline call_sub_809F904_result_sub_80652A0 call_sub_809F904_sub_80652A0(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_809F904);
    return (call_sub_809F904_result_sub_80652A0){ R0, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Sets two words in the cutscene state (+0x74 = 0x40000, +0x78 = 0x8000), then
 * runs sub_809F904 with the caller's r5. Returns sub_809F904's r0; its flags
 * stay as that call leaves them. */
static u32 set_cutscene_params_and_run(u32 arg) {
    CutsceneState *cutscene = eToolkit.CutsceneStatePtr;
    ST32((u32)(uintptr_t)cutscene + 0x74, 4u << 16);
    ST32((u32)(uintptr_t)cutscene + 0x78, 1u << 15);
    return call_sub_809F904_sub_80652A0(arg).r0;
}

/* sub_80652A0(r5) -> r0 (nz/c as left by sub_809F904) */
Next sub_80652A0(void) {
    R0 = set_cutscene_params_and_run(R5);
    RETURN_TO_CALLER();
}

/* ── sub_80652B8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_npc_byte_19(OverworldNPCObject *npc);
typedef struct { u32 result; bool z; bool n; } call_sub_809F904_result_sub_80652B8;
/* generated wrapper: sub_809F904 calls its typed function clear_npc_byte_19 directly (C values, no guest registers) */
static inline call_sub_809F904_result_sub_80652B8 call_sub_809F904_sub_80652B8(OverworldNPCObject *npc) {
    u32 result = clear_npc_byte_19(npc);
    return (call_sub_809F904_result_sub_80652B8){ result, result == 0, (s32)result < 0 };
}

/* Field offsets local to this routine: the toolkit's work-area pointer, that area's
 * fall velocity and gravity, and the falling object's position fields. */
#define TOOLKIT_FALL_WORK_PTR 0x10
#define FALL_WORK_VELOCITY    0x74
#define FALL_WORK_GRAVITY     0x78
#define FALL_OBJ_X            0x24
#define FALL_OBJ_HEIGHT       0x2C

#define FALL_FLOOR_HEIGHT     0xFFE00000u  /* -0x20 in 16.16 fixed point */
#define FALL_X_STEP           0x20000u     /* 2.0 in 16.16 fixed point */

typedef struct {
    u32 r0;           /* new X while falling, else sub_809F904's result */
    u32 r1;           /* X step while falling, else the floor height */
    u32 gravity;
    u32 cmpLhs;       /* operands of the last compare/subtract (C and V) */
    u32 cmpRhs;
    u32 nzValue;      /* value carrying the final N and Z flags */
} FallResult;

/* Apply gravity to a falling object. While it is above the floor height it also drifts
 * left; once it reaches the floor it is clamped there and sub_809F904 is run on it. */
static FallResult update_falling_object(OverworldNPCObject *object) {
    FallResult result;
    CutsceneState *work = eToolkit.CutsceneStatePtr;
    u32 height = LD32((u32)(uintptr_t)object + FALL_OBJ_HEIGHT);
    u32 velocity = LD32((u32)(uintptr_t)work + FALL_WORK_VELOCITY);
    u32 gravity = LD32((u32)(uintptr_t)work + FALL_WORK_GRAVITY);

    velocity -= gravity;
    ST32((u32)(uintptr_t)work + FALL_WORK_VELOCITY, velocity);
    height += velocity;
    ST32((u32)(uintptr_t)object + FALL_OBJ_HEIGHT, height);

    result.gravity = gravity;

    if ((s32)height > (s32)FALL_FLOOR_HEIGHT) {
        u32 x = LD32((u32)(uintptr_t)object + FALL_OBJ_X);
        u32 newX = x - FALL_X_STEP;

        ST32((u32)(uintptr_t)object + FALL_OBJ_X, newX);
        result.r0 = newX;
        result.r1 = FALL_X_STEP;
        result.cmpLhs = x;
        result.cmpRhs = FALL_X_STEP;
        result.nzValue = newX;
    } else {
        ST32((u32)(uintptr_t)object + FALL_OBJ_HEIGHT, FALL_FLOOR_HEIGHT);
        call_sub_809F904_result_sub_80652B8 landed = call_sub_809F904_sub_80652B8(object);

        result.r0 = landed.result;
        result.r1 = FALL_FLOOR_HEIGHT;
        result.cmpLhs = height;
        result.cmpRhs = FALL_FLOOR_HEIGHT;
        /* a value with the same N and Z as the callee left */
        if (landed.z)
            result.nzValue = 0;
        else if (landed.n)
            result.nzValue = 0x80000000u;
        else
            result.nzValue = 1;
    }
    return result;
}

/* sub_80652B8(r5 = object) -> r0, r1, r2, nz, c, v */
Next sub_80652B8(void) {
    FallResult result = update_falling_object(G(OverworldNPCObject, R5));
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.gravity;
    SET_FLAGS_CMP(result.cmpLhs, result.cmpRhs);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── sub_806957C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; } call_ReadOWPlayerObjectCoords_result;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result call_ReadOWPlayerObjectCoords(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result){ R0, R1, R2, R3 };
}

u32 clear_npc_byte_19(OverworldNPCObject *npc);
typedef struct { u32 result; bool z; bool n; } call_sub_809F904_result_sub_806957C;
/* generated wrapper: sub_809F904 calls its typed function clear_npc_byte_19 directly (C values, no guest registers) */
static inline call_sub_809F904_result_sub_806957C call_sub_809F904_sub_806957C(OverworldNPCObject *npc) {
    u32 result = clear_npc_byte_19(npc);
    return (call_sub_809F904_result_sub_806957C){ result, result == 0, (s32)result < 0 };
}

/* sub_806957C: store the player's overworld coordinates into the object at r5 (+0x24, +0x28, +0x2C),
 * then run sub_809F904 on the same object. */
typedef struct {
    u32 result;       /* r0 returned by sub_809F904 */
    u32 flag_source;  /* value whose N and Z match the flags left by sub_809F904 */
} PlayerCoordsStoreResult;

static PlayerCoordsStoreResult store_player_coords_and_update(OverworldNPCObject *object) {
    call_ReadOWPlayerObjectCoords_result coords = call_ReadOWPlayerObjectCoords();
    ST32((u32)(uintptr_t)object + 0x24, coords.r0);
    ST32((u32)(uintptr_t)object + 0x28, coords.r1);
    ST32((u32)(uintptr_t)object + 0x2C, coords.r2);

    call_sub_809F904_result_sub_806957C update = call_sub_809F904_sub_806957C(object);

    /* Encode the callee's Z and N flags as one value for SET_FLAGS_NZ. */
    PlayerCoordsStoreResult out;
    out.result = update.result;
    out.flag_source = update.z ? 0u : (update.n ? 0x80000000u : 1u);
    return out;
}

/* sub_806957C(r5 = object) -> r0, nz */
Next sub_806957C(void) {
    PlayerCoordsStoreResult res = store_player_coords_and_update(G(OverworldNPCObject, R5));
    R0 = res.result;
    SET_FLAGS_NZ(res.flag_source);
    RETURN_TO_CALLER();
}

/* ── sub_8069634 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; } call_ReadOWPlayerObjectCoords_result_sub_8069634;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result_sub_8069634 call_ReadOWPlayerObjectCoords_sub_8069634(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result_sub_8069634){ R0, R1, R2, R3 };
}

typedef struct { u32 r0; bool z, n; } call_sub_809F904_result_sub_8069634;
/* register form: generated wrapper: sub_809F904 has no typed C interface yet */
static inline call_sub_809F904_result_sub_8069634 call_sub_809F904_sub_8069634(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_809F904);
    return (call_sub_809F904_result_sub_8069634){ R0, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Copy the player's overworld coordinates into the object at `object`
 * (x at +0x24, y at +0x28, z at +0x2C), then run sub_809F904 on it.
 * Returns sub_809F904's result. The flags it sets are left as the callee set them. */
static u32 store_player_coords_and_update_sub_8069634(u32 object) {
    call_ReadOWPlayerObjectCoords_result_sub_8069634 coords = call_ReadOWPlayerObjectCoords_sub_8069634();

    ST32(object + 0x24, coords.r0);
    ST32(object + 0x28, coords.r1);
    ST32(object + 0x2C, coords.r2);

    return call_sub_809F904_sub_8069634(object).r0;
}

/* sub_8069634(r5 = object) -> r0; flags and r1-r3 are left by the callees. */
Next sub_8069634(void) {
    R0 = store_player_coords_and_update_sub_8069634(R5);
    RETURN_TO_CALLER();
}

/* ── sub_806971C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; } call_ReadOWPlayerObjectCoords_result_sub_806971C;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result_sub_806971C call_ReadOWPlayerObjectCoords_sub_806971C(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result_sub_806971C){ R0, R1, R2, R3 };
}

u32 clear_npc_byte_19(OverworldNPCObject *npc);
typedef struct { u32 result; bool z; bool n; } call_sub_809F904_result_sub_806971C;
/* generated wrapper: sub_809F904 calls its typed function clear_npc_byte_19 directly (C values, no guest registers) */
static inline call_sub_809F904_result_sub_806971C call_sub_809F904_sub_806971C(OverworldNPCObject *npc) {
    u32 result = clear_npc_byte_19(npc);
    return (call_sub_809F904_result_sub_806971C){ result, result == 0, (s32)result < 0 };
}

#define OB_OW_X 0x24   /* object record offset: overworld X (no oBattleObject_OWX name exists) */
#define OB_OW_Y 0x28   /* object record offset: overworld Y */
#define OB_OW_Z 0x2C   /* object record offset: overworld Z */

typedef struct {
    u32 r0;          /* sub_809F904's result, returned in R0 */
    u32 flags_probe; /* value whose N and Z match the flags sub_809F904 left */
} store_ow_coords_result;

/* Store the player object's overworld coordinates (x, y, z) into the object
 * record at `object`, then return sub_809F904's result along with the flags
 * it left behind. */
static store_ow_coords_result store_player_ow_coords(OverworldNPCObject *object) {
    call_ReadOWPlayerObjectCoords_result_sub_806971C coords = call_ReadOWPlayerObjectCoords_sub_806971C();
    ST32((u32)(uintptr_t)object + OB_OW_X, coords.r0);
    ST32((u32)(uintptr_t)object + OB_OW_Y, coords.r1);
    ST32((u32)(uintptr_t)object + OB_OW_Z, coords.r2);

    call_sub_809F904_result_sub_806971C result = call_sub_809F904_sub_806971C(object);

    /* Encode the callee's Z and N flags as a value SET_FLAGS_NZ will reproduce:
     * zero gives Z set; negative gives N set; otherwise both clear. */
    u32 flags_probe;
    if (result.z)
        flags_probe = 0;
    else if (result.n)
        flags_probe = 0x80000000u;
    else
        flags_probe = 1;

    store_ow_coords_result out;
    out.r0 = result.result;
    out.flags_probe = flags_probe;
    return out;
}

/* sub_806971C(r5 = object) -> r0, nz (flags from sub_809F904) */
Next sub_806971C(void) {
    store_ow_coords_result res = store_player_ow_coords(G(OverworldNPCObject, R5));
    R0 = res.r0;
    SET_FLAGS_NZ(res.flags_probe);
    RETURN_TO_CALLER();
}

/* ── ow_snapObjectToPlayerPos_806B828 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; } call_ReadOWPlayerObjectCoords_result_sub_806B828;
/* register form: generated wrapper: ReadOWPlayerObjectCoords has no typed C interface yet */
static inline call_ReadOWPlayerObjectCoords_result_sub_806B828 call_ReadOWPlayerObjectCoords_sub_806B828(void) {
    GUEST_CALL(ReadOWPlayerObjectCoords);
    return (call_ReadOWPlayerObjectCoords_result_sub_806B828){ R0, R1, R2, R3 };
}

u32 clear_npc_byte_19(OverworldNPCObject *npc);
/* generated wrapper: sub_809F904 calls its typed function clear_npc_byte_19 directly (C values, no guest registers) */
static inline void call_sub_809F904(OverworldNPCObject *npc) {
    clear_npc_byte_19(npc);
}

/* World coordinate fields of the overworld object */
#define OW_OBJECT_X 0x24
#define OW_OBJECT_Y 0x28
#define OW_OBJECT_Z 0x2C

/* Move an overworld object to the player's position, then run sub_809F904 on it.
 * Returns the object pointer, which the original keeps in r5 across both calls. */
static u32 snap_object_to_player(OverworldNPCObject *object) {
    call_ReadOWPlayerObjectCoords_result_sub_806B828 player = call_ReadOWPlayerObjectCoords_sub_806B828();

    ST32((uintptr_t)object + OW_OBJECT_X, player.r0);
    ST32((uintptr_t)object + OW_OBJECT_Y, player.r1);
    ST32((uintptr_t)object + OW_OBJECT_Z, player.r2);

    call_sub_809F904(object);
    return (uintptr_t)object;
}

/* ow_snapObjectToPlayerPos_806B828(r5 = overworld object) */
Next ow_snapObjectToPlayerPos_806B828(void) {
    R5 = snap_object_to_player(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── camera_tickRaiseTimer_8072B54 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_camera_raiseYWithLimit_result;
/* register form: generated wrapper: camera_raiseYWithLimit has no typed C interface yet */
static inline call_camera_raiseYWithLimit_result call_camera_raiseYWithLimit(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(camera_raiseYWithLimit);
    return (call_camera_raiseYWithLimit_result){ R2, R3 };
}

#define CAMERA_RAISE_INTERVAL 10   /* frames between camera raises */
#define CAMERA_RAISE_ARG0     0
#define CAMERA_RAISE_ARG1     4

/* Count frames in the S2001c04 timer (offset 0x38); every CAMERA_RAISE_INTERVAL
 * frames raise the camera Y (within its limit) and restart the count. */
static void tick_camera_raise_timer(Toolkit *toolkit) {
    S2001c04 *state = toolkit->S2001c04_Ptr;
    s32 timer = LD32((uintptr_t)state + 0x38) + 1;

    if (timer >= CAMERA_RAISE_INTERVAL) {
        call_camera_raiseYWithLimit(CAMERA_RAISE_ARG0, CAMERA_RAISE_ARG1);
        timer = 0;
    }
    ST32((uintptr_t)state + 0x38, timer);
}

/* camera_tickRaiseTimer_8072B54(r10 = toolkit); r1-r3 are whatever camera_raiseYWithLimit leaves */
Next camera_tickRaiseTimer_8072B54(void) {
    tick_camera_raise_timer(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── ow_tickAdvanceSoundEffect_8072B70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
bool player_advance_allowed(void);
/* generated wrapper: check_playerCanAdvanceForward_8034C36 calls its typed function player_advance_allowed directly (C values, no guest registers) */
static inline bool call_check_playerCanAdvanceForward_8034C36(void) {
    bool result = player_advance_allowed();
    return ((u32)result) == 0;
}

typedef struct { u32 r0, r2, r3, r7; } call_GetRNG_result;
/* register form: generated wrapper: GetRNG has no typed C interface yet */
static inline call_GetRNG_result call_GetRNG(void) {
    GUEST_CALL(GetRNG);
    return (call_GetRNG_result){ R0, R2, R3, R7 };
}

typedef struct { u32 r1, r2, r3, r10; bool z, n, c, v; } call_PlaySoundEffect_result;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R1, R2, R3, R10, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Countdown field (in the S2001c04 struct) until the next sound effect, in frames */
#define SOUND_TIMER_OFFSET 0x3C
/* A new countdown is 0x258..0x457 frames */
#define SOUND_TIMER_MIN    0x258
#define SOUND_TIMER_SPREAD 0x1FF

/* While the player can advance forward, tick the sound timer down. Once it runs
 * out, restart it with a random delay and play entry `soundIndex` of the sound
 * effect table. */
static void tick_advance_sound(u32 soundIndex, Toolkit *toolkit) {
    S2001c04 *state = toolkit->S2001c04_Ptr;

    if (call_check_playerCanAdvanceForward_8034C36())
        return;

    s32 timer = LD32((u32)(uintptr_t)state + SOUND_TIMER_OFFSET);
    if (timer > 0) {
        ST32((u32)(uintptr_t)state + SOUND_TIMER_OFFSET, timer - 1);
        return;
    }

    call_GetRNG_result rng = call_GetRNG();
    ST32((u32)(uintptr_t)state + SOUND_TIMER_OFFSET, (rng.r0 & SOUND_TIMER_SPREAD) + SOUND_TIMER_MIN);

    /* r2 is passed on to PlaySoundEffect as GetRNG left it */
    call_PlaySoundEffect(byte_8072BC0[soundIndex], rng.r2);
}

/* ow_tickAdvanceSoundEffect_8072B70(r0 = sound table index, r10 = toolkit) */
Next ow_tickAdvanceSoundEffect_8072B70(void) {
    /* the callees overwrite r4, r5 and r7, which the original saves and restores */
    u32 savedR4 = R4, savedR5 = R5, savedR7 = R7;
    tick_advance_sound(R0, G(Toolkit, R10));
    R4 = savedR4;
    R5 = savedR5;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── sub_8072BA4 ── */
/* Reset two fields of the S2001c04 work struct:
 * offset 0x3C = 0x10 and offset 0x38 = 0. */
static void reset_s2001c04_fields(Toolkit *toolkit) {
    S2001c04 *s2001c04 = toolkit->S2001c04_Ptr;
    ST32((uintptr_t)s2001c04 + 0x3C, 0x10);
    ST32((uintptr_t)s2001c04 + 0x38, 0);
}

/* sub_8072BA4(r10 = toolkit); r5/r7 are restored by the original's pop, so unchanged */
Next sub_8072BA4(void) {
    reset_s2001c04_fields(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── sub_8073EE4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; bool z, n; } call_sub_809F904_result_sub_8073EE4;
/* register form: generated wrapper: sub_809F904 has no typed C interface yet */
static inline call_sub_809F904_result_sub_8073EE4 call_sub_809F904_sub_8073EE4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_809F904);
    return (call_sub_809F904_result_sub_8073EE4){ R0, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Stores the two mask words into the battle-state block reached through the
 * toolkit, then calls sub_809F904 with r5. Returns that call's r0. */
static u32 set_state_masks_and_call(u32 r5) {
    CutsceneState *state = eToolkit.CutsceneStatePtr;   /* toolkit field 0x10: battle-state block pointer */
    ST32((u32)(uintptr_t)state + 0x74, 0x20000);           /* mask word 1 = 2 << 16 */
    ST32((u32)(uintptr_t)state + 0x78, 0x2000);            /* mask word 2 = 1 << 13 */
    return call_sub_809F904_sub_8073EE4(r5).r0;        /* N and Z are left by the callee */
}

/* sub_8073EE4(r5 = value) -> r0; nz come from the callee, C is cleared by the
 * original's lsl (the bits shifted out are 0), and V is never written. */
Next sub_8073EE4(void) {
    cpu.c = 0;                             /* carry as the lsl leaves it, before the call */
    R0 = set_state_masks_and_call(R5);
    RETURN_TO_CALLER();
}

/* ── sub_8073EFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; bool z, n; } call_sub_809F904_result_sub_8073EFC;
/* register form: generated wrapper: sub_809F904 has no typed C interface yet */
static inline call_sub_809F904_result_sub_8073EFC call_sub_809F904_sub_8073EFC(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_809F904);
    return (call_sub_809F904_result_sub_8073EFC){ R0, ZERO_FLAG(), NEGATIVE_FLAG() };
}

#define TOOLKIT_STATE_PTR_OFFSET 0x10  /* toolkit pointer to the state block holding the step pair */
#define STATE_SPEED_OFFSET       0x74  /* per-frame amount added to the object, slows down each call */
#define STATE_DECEL_OFFSET       0x78  /* how much the speed drops each call */
#define OBJECT_VALUE_OFFSET      0x2C  /* object field advanced by the speed */

typedef struct {
    u32 r0;        /* new object value, or sub_809F904's result once the speed runs out */
    u32 speed;     /* speed after deceleration */
    u32 decel;     /* amount subtracted from the speed */
    u32 flagValue; /* value whose N/Z match the flags left on return */
} DecelStepResult;

/* Slow the speed down, move the object's value by it, and once the speed is no
 * longer positive hand the object to sub_809F904. */
static DecelStepResult step_decelerating_value(u32 object) {
    CutsceneState *state = eToolkit.CutsceneStatePtr;
    u32 value = LD32(object + OBJECT_VALUE_OFFSET);
    DecelStepResult result;

    result.decel = LD32((u32)(uintptr_t)state + STATE_DECEL_OFFSET);
    result.speed = LD32((u32)(uintptr_t)state + STATE_SPEED_OFFSET) - result.decel;
    ST32((u32)(uintptr_t)state + STATE_SPEED_OFFSET, result.speed);

    value += result.speed;
    ST32(object + OBJECT_VALUE_OFFSET, value);

    if ((s32)result.speed > 0) {
        result.r0 = value;
        result.flagValue = result.speed;
    } else {
        call_sub_809F904_result_sub_8073EFC done = call_sub_809F904_sub_8073EFC(object);
        result.r0 = done.r0;
        /* rebuild a value with the callee's Z and N flags */
        result.flagValue = done.z ? 0 : (done.n ? 0x80000000u : 1);
    }
    return result;
}

/* sub_8073EFC(r5 = object) -> r0, r1 = speed, r2 = deceleration, flags */
Next sub_8073EFC(void) {
    /* C and V of `cmp speed, #0` are the same for any speed; set them first so
     * that sub_809F904 can still overwrite them when it is called. */
    SET_FLAGS_CMP(0, 0);
    DecelStepResult result = step_decelerating_value(R5);
    R0 = result.r0;
    R1 = result.speed;
    R2 = result.decel;
    SET_FLAGS_NZ(result.flagValue);
    RETURN_TO_CALLER();
}
