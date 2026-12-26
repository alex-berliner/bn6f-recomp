/*
 * data.c: readable functions of bn6f data.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── cutscene_setWords74And78ClearObjByte19_8061408 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_npc_byte_19(OverworldNPCObject *npc);
typedef struct { u32 result; bool z; bool n; } call_sub_809F904_result;
/* generated wrapper: sub_809F904 calls its typed function clear_npc_byte_19 directly (C values, no guest registers) */
static inline call_sub_809F904_result call_sub_809F904_sub_8061408(OverworldNPCObject *npc) {
    u32 result = clear_npc_byte_19(npc);
    return (call_sub_809F904_result){ result, result == 0, (s32)result < 0 };
}

/* Cutscene state, layout as this function uses it: two words set during setup. */
typedef struct {
    u8 pad_00[0x74];
    s32 unk_74;
    s32 unk_78;
} CutsceneSetupRecord;

enum {
    CUTSCENE_UNK_74_INITIAL = -(4 << 16),
    CUTSCENE_UNK_78_INITIAL = 1 << 15
};

/* Initialise two words of the cutscene state, then clear byte 0x19 of the NPC.
 * Returns the result of that clear. */
static u32 start_cutscene_and_clear_npc_byte(OverworldNPCObject *npc) {
    CutsceneSetupRecord *cutscene = (CutsceneSetupRecord *)eToolkit.CutsceneStatePtr;
    cutscene->unk_74 = CUTSCENE_UNK_74_INITIAL;
    cutscene->unk_78 = CUTSCENE_UNK_78_INITIAL;

    return call_sub_809F904_sub_8061408(npc).result;
}

/* cutscene_setWords74And78ClearObjByte19_8061408(r5 = NPC) -> r0 = callee's result; N and Z from it, C and V clear. */
Next cutscene_setWords74And78ClearObjByte19_8061408(void) {
    R0 = start_cutscene_and_clear_npc_byte(G(OverworldNPCObject, R5));
    SET_FLAGS_ADD(R0, 0);
    RETURN_TO_CALLER();
}

/* ── npc_stepCutsceneMotionFloorZero_8061422 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_npc_byte_19(OverworldNPCObject *npc);
typedef struct { u32 result; bool z; bool n; } call_sub_809F904_result_sub_8061422;
/* generated wrapper: sub_809F904 calls its typed function clear_npc_byte_19 directly (C values, no guest registers) */
static inline call_sub_809F904_result_sub_8061422 call_sub_809F904_sub_8061422(OverworldNPCObject *npc) {
    u32 result = clear_npc_byte_19(npc);
    return (call_sub_809F904_result_sub_8061422){ result, result == 0, (s32)result < 0 };
}

/* a value that sets only the N flag when compared with 0 */
#define NEGATIVE_FLAG_VALUE 0x80000000u

/* Motion values in the cutscene state, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x74];
    u32 Speed;
    u32 Deceleration;
} NPCMotionState;

/* The NPC object with its Z position taken as a whole word, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x2C];
    u32 Z;
} NPCWordZView;

typedef struct {
    u32 value;       /* new Z, or sub_809F904's result once Z runs out */
    u32 speed;
    u32 deceleration;
    u32 flag_value;  /* compared with 0, gives the flags left on return */
} DecelerateResult;

/* Slow the motion down by one step and move the object's Z by the new speed.
 * Once Z reaches 0 (or passes it), pin it there and run sub_809F904 on the
 * object. */
static DecelerateResult step_decelerating_z(OverworldNPCObject *object) {
    NPCMotionState *motion = (NPCMotionState *)eToolkit.CutsceneStatePtr;
    NPCWordZView *position = (NPCWordZView *)object;
    u32 z = position->Z;
    DecelerateResult result;

    result.speed = motion->Speed;
    result.deceleration = motion->Deceleration;
    result.speed -= result.deceleration;
    motion->Speed = result.speed;

    z += result.speed;
    position->Z = z;

    if ((s32)z > 0) {
        result.value = z;
        result.flag_value = z;
    } else {
        position->Z = 0;
        call_sub_809F904_result_sub_8061422 finished = call_sub_809F904_sub_8061422(object);
        result.value = finished.result;
        /* a value with the same N and Z as the callee left */
        result.flag_value = finished.z ? 0 : finished.n ? NEGATIVE_FLAG_VALUE : 1;
    }
    return result;
}

/* npc_stepCutsceneMotionFloorZero_8061422(r5 = object) -> r0, r1 = speed, r2 = deceleration, flags */
Next npc_stepCutsceneMotionFloorZero_8061422(void) {
    DecelerateResult result = step_decelerating_z(G(OverworldNPCObject, R5));
    R0 = result.value;
    R1 = result.speed;
    R2 = result.deceleration;
    SET_FLAGS_CMP(result.flag_value, 0);
    RETURN_TO_CALLER();
}

/* ── npc_initCutsceneStepAndDecay_8061B6C ── */
/* layout as this function uses it: part of the cutscene state */
typedef struct {
    u8 pad_00[0x74];
    u32 Step;  /* 0x74 */
    u32 Decay; /* 0x78 */
} CutsceneStepRecord;

enum {
    CUTSCENE_STEP_INIT = 5 << 16,
    CUTSCENE_DECAY_INIT = 1 << 15,
};

u32 clear_npc_byte_19(OverworldNPCObject *npc);

/* Set the cutscene's starting step and decay, then clear byte 0x19 of the NPC.
 * Returns what that clear returns (0). */
static u32 init_cutscene_step_and_decay(OverworldNPCObject *npc) {
    CutsceneStepRecord *cutscene = (CutsceneStepRecord *)eToolkit.CutsceneStatePtr;

    cutscene->Step = CUTSCENE_STEP_INIT;
    cutscene->Decay = CUTSCENE_DECAY_INIT;

    return clear_npc_byte_19(npc);
}

/* npc_initCutsceneStepAndDecay_8061B6C(r5 = NPC object) -> r0, nz, c */
Next npc_initCutsceneStepAndDecay_8061B6C(void) {
    R0 = init_cutscene_step_and_decay(G(OverworldNPCObject, R5));
    SET_FLAGS_NZ(R0);
    /* the original's shift that builds the decay value leaves C clear */
    cpu.c = 0;
    RETURN_TO_CALLER();
}

/* ── npc_stepCutsceneMotionFloorNeg20_8061B84 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_npc_byte_19(OverworldNPCObject *npc);
typedef struct { u32 result; bool z; bool n; } call_sub_809F904_result_sub_8061B84;
/* generated wrapper: sub_809F904 calls its typed function clear_npc_byte_19 directly (C values, no guest registers) */
static inline call_sub_809F904_result_sub_8061B84 call_sub_809F904_sub_8061B84(OverworldNPCObject *npc) {
    u32 result = clear_npc_byte_19(npc);
    return (call_sub_809F904_result_sub_8061B84){ result, result == 0, (s32)result < 0 };
}

/* Cutscene motion step for an NPC: it falls under the cutscene's vertical speed
 * while drifting along X; on reaching the floor height it is clamped there and
 * handed to sub_809F904. That callee only produces a result and the N/Z flags.
 * Flags are given as a compare for C/V (cmp_lhs vs cmp_rhs), then nz_value for N/Z. */
typedef struct {
    u32 value;       /* new X position, or the callee's result */
    u32 operand;     /* X step, or the floor height */
    u32 gravity;
    u32 cmp_lhs, cmp_rhs;
    u32 nz_value;
} CutsceneStepResult;

/* Cutscene state, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x74];
    u32 VerticalSpeed;
    u32 Gravity;
} CutsceneMotionState;

/* Overworld NPC object, layout as this function uses it: positions as whole 16.16 words. */
typedef struct {
    u8 pad_00[0x24];
    u32 XFixed;
    u8 pad_28[0x2C - 0x28];
    u32 ZFixed;
} CutsceneMotionActor;

#define CUTSCENE_FLOOR_Z      0xFFE00000u  /* -0x20 << 16 */
#define CUTSCENE_X_STEP       0x18000u     /*  3 << 15    */
#define NEGATIVE_FLAG_VALUE   0x80000000u  /* any value with the sign bit set */

static CutsceneStepResult cutscene_scroll_actor(OverworldNPCObject *actor) {
    CutsceneStepResult res;
    CutsceneMotionState *state = (CutsceneMotionState *)eToolkit.CutsceneStatePtr;
    CutsceneMotionActor *motion = (CutsceneMotionActor *)actor;

    /* Gravity lowers the cutscene's vertical speed each frame. */
    u32 speed = state->VerticalSpeed;
    u32 gravity = state->Gravity;
    u32 new_speed = speed - gravity;
    state->VerticalSpeed = new_speed;
    res.gravity = gravity;

    /* Advance the actor's height by the new speed. */
    u32 height = motion->ZFixed + new_speed;
    motion->ZFixed = height;

    if ((s32)height > (s32)CUTSCENE_FLOOR_Z) {
        /* Still above the floor: drift one step along X. */
        u32 old_x = motion->XFixed;
        u32 new_x = old_x - CUTSCENE_X_STEP;
        motion->XFixed = new_x;
        res.value = new_x;
        res.operand = CUTSCENE_X_STEP;
        res.cmp_lhs = old_x;
        res.cmp_rhs = CUTSCENE_X_STEP;
        res.nz_value = new_x;
        return res;
    }

    /* Reached the floor: clamp the height and let sub_809F904 handle the actor. */
    motion->ZFixed = CUTSCENE_FLOOR_Z;
    call_sub_809F904_result_sub_8061B84 cleared = call_sub_809F904_sub_8061B84(actor);
    res.value = cleared.result;
    res.operand = CUTSCENE_FLOOR_Z;
    res.cmp_lhs = height;            /* C/V still come from the compare before the call */
    res.cmp_rhs = CUTSCENE_FLOOR_Z;
    /* Encode the callee's Z and N as a value with those same flags. */
    res.nz_value = cleared.z ? 0 : (cleared.n ? NEGATIVE_FLAG_VALUE : 1);
    return res;
}

/* npc_stepCutsceneMotionFloorNeg20_8061B84(r5 = actor) -> r0, r1, r2; NZCV as the original leaves them */
Next npc_stepCutsceneMotionFloorNeg20_8061B84(void) {
    CutsceneStepResult res = cutscene_scroll_actor(G(OverworldNPCObject, R5));
    R0 = res.value;
    R1 = res.operand;
    R2 = res.gravity;
    SET_FLAGS_CMP(res.cmp_lhs, res.cmp_rhs);
    SET_FLAGS_NZ(res.nz_value);
    RETURN_TO_CALLER();
}

/* ── stepObjWord2CWithFloor500000_8061BB6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_npc_byte_19(OverworldNPCObject *npc);
typedef struct { u32 result; bool z; bool n; } call_sub_809F904_result_sub_8061BB6;
/* generated wrapper: sub_809F904 calls its typed function clear_npc_byte_19 directly (C values, no guest registers) */
static inline call_sub_809F904_result_sub_8061BB6 call_sub_809F904_sub_8061BB6(OverworldNPCObject *npc) {
    u32 result = clear_npc_byte_19(npc);
    return (call_sub_809F904_result_sub_8061BB6){ result, result == 0, (s32)result < 0 };
}

enum {
    MOVE_STOP_POS = 0x500000, /* 80.0 in 16.16 fixed point */
    DRIFT_STEP    = 0x18000   /* 1.5 in 16.16 fixed point */
};

/* cutscene state, layout as this function uses it: the speed of the slide and how fast it slows */
typedef struct {
    u8 pad_00[0x74];
    u32 Velocity;
    u32 Deceleration;
} CutsceneMotion;

typedef struct {
    u32 value;        /* new drift position, or sub_809F904's result */
    u32 step_or_stop; /* drift step, or the stop position */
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
    CutsceneMotion *motion = (CutsceneMotion *)eToolkit.CutsceneStatePtr;
    /* both positions are whole 16.16 words, wider than the header's members */
    u32 *move_pos = (u32 *)&object->Z;
    u32 *drift_pos = (u32 *)&object->X;
    u32 position = *move_pos;
    u32 velocity = motion->Velocity;

    result.deceleration = motion->Deceleration;
    velocity -= result.deceleration;
    motion->Velocity = velocity;

    position += velocity;
    *move_pos = position;

    if ((s32)position > MOVE_STOP_POS) {
        u32 drift = *drift_pos;

        result.value = drift - DRIFT_STEP;
        *drift_pos = result.value;
        result.step_or_stop = DRIFT_STEP;
        result.cmp_a = drift;
        result.cmp_b = DRIFT_STEP;
        result.nz_value = result.value;
    } else {
        *move_pos = MOVE_STOP_POS;
        call_sub_809F904_result_sub_8061BB6 arrived = call_sub_809F904_sub_8061BB6(object);

        result.value = arrived.result;
        result.step_or_stop = MOVE_STOP_POS;
        /* C and V remain from the position compare; N and Z come from the callee */
        result.cmp_a = position;
        result.cmp_b = MOVE_STOP_POS;
        result.nz_value = arrived.result;
    }
    return result;
}

/* stepObjWord2CWithFloor500000_8061BB6(r5 = object) -> r0, r1, r2, flags */
Next stepObjWord2CWithFloor500000_8061BB6(void) {
    SlideResult result = update_decelerating_slide(G(OverworldNPCObject, R5));
    R0 = result.value;
    R1 = result.step_or_stop;
    R2 = result.deceleration;
    SET_FLAGS_CMP(result.cmp_a, result.cmp_b);
    SET_FLAGS_NZ(result.nz_value);
    RETURN_TO_CALLER();
}

/* ── cutscene_setWords74And78ThenClearByte19_8061BE6 ── */
u32 clear_npc_byte_19(OverworldNPCObject *npc);

enum {
    CUTSCENE_UNK_78_RESET = 1 << 15  /* value the word at 0x78 is reset to */
};

/* Cutscene state, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x74];
    u32 unk_74;
    u32 unk_78;
} CutsceneResetFields;

/* Reset two words of the cutscene state, then clear byte 0x19 of the NPC.
 * Returns the result of that clear (0). */
static u32 reset_cutscene_fields_and_clear_npc_byte(OverworldNPCObject *npc) {
    CutsceneResetFields *cutscene = (CutsceneResetFields *)eToolkit.CutsceneStatePtr;
    cutscene->unk_74 = 0;
    cutscene->unk_78 = CUTSCENE_UNK_78_RESET;
    return clear_npc_byte_19(npc);
}

/* cutscene_setWords74And78ThenClearByte19_8061BE6(r5 = NPC object) -> r0, N/Z from it, carry clear */
Next cutscene_setWords74And78ThenClearByte19_8061BE6(void) {
    R0 = reset_cutscene_fields_and_clear_npc_byte(G(OverworldNPCObject, R5));
    SET_FLAGS_NZ(R0);
    cpu.c = false;
    RETURN_TO_CALLER();
}

/* ── npc_stepWord2CWithSpeedToLowerLimit_8061BFE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_npc_byte_19(OverworldNPCObject *npc);
typedef struct { u32 result; bool z; bool n; } call_sub_809F904_result_sub_8061BFE;
/* generated wrapper: sub_809F904 calls its typed function clear_npc_byte_19 directly (C values, no guest registers) */
static inline call_sub_809F904_result_sub_8061BFE call_sub_809F904_sub_8061BFE(OverworldNPCObject *npc) {
    u32 result = clear_npc_byte_19(npc);
    return (call_sub_809F904_result_sub_8061BFE){ result, result == 0, (s32)result < 0 };
}

/* The object's height is clamped here (-32.0 in 16.16 fixed point). */
#define OFFSET_LIMIT        0xFFE00000u

/* Speed and deceleration inside the cutscene state; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x74];
    u32 Speed;    /* added to the object's height each step */
    u32 Decel;    /* taken from the speed each step */
} SlideMotion_sub_8061BFE;

typedef struct {
    u32 value;    /* new height, or sub_809F904's result once the limit is reached */
    u32 decel;    /* amount the speed dropped by this step */
    u32 offset;   /* new height as compared with the limit (gives C and V) */
    u32 nzValue;  /* a value with the final N and Z flags */
} SlideResult_sub_8061BFE;

/* Slow the speed by one step and move the object's height by it.
 * When the height reaches the limit, clamp it and call sub_809F904. */
static SlideResult_sub_8061BFE step_decelerating_offset_sub_8061BFE(OverworldNPCObject *object) {
    SlideMotion_sub_8061BFE *motion = (SlideMotion_sub_8061BFE *)eToolkit.CutsceneStatePtr;
    u32 *height = (u32 *)&object->Z;    /* the whole 16.16 word starting at Z */
    u32 offset = *height;
    u32 speed = motion->Speed;
    u32 decel = motion->Decel;
    SlideResult_sub_8061BFE result;

    speed -= decel;
    motion->Speed = speed;
    offset += speed;
    *height = offset;

    result.value = offset;
    result.decel = decel;
    result.offset = offset;
    result.nzValue = offset - OFFSET_LIMIT;

    if ((s32)offset <= (s32)OFFSET_LIMIT) {
        *height = OFFSET_LIMIT;
        call_sub_809F904_result_sub_8061BFE done = call_sub_809F904_sub_8061BFE(object);
        result.value = done.result;
        /* the final N and Z are those of the callee's result */
        result.nzValue = done.result;
    }
    return result;
}

/* npc_stepWord2CWithSpeedToLowerLimit_8061BFE(r5 = object) -> r0, r1 = limit, r2 = speed step, nz, c, v */
Next npc_stepWord2CWithSpeedToLowerLimit_8061BFE(void) {
    SlideResult_sub_8061BFE result = step_decelerating_offset_sub_8061BFE(G(OverworldNPCObject, R5));
    R0 = result.value;
    R1 = OFFSET_LIMIT;
    R2 = result.decel;
    SET_FLAGS_CMP(result.offset, OFFSET_LIMIT);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── cutscene_setWords74And78AndClearObjByte19_80652A0 ── */
u32 clear_npc_byte_19(OverworldNPCObject *npc);

enum {
    CUTSCENE_UNK_74_INIT = 0x40000,
    CUTSCENE_UNK_78_INIT = 0x8000
};

/* The two cutscene state words set here; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x74];
    u32 unk_74;
    u32 unk_78;
} CutsceneStateWords;

/* Sets two words in the cutscene state, then clears byte 0x19 of the NPC
 * object. Returns the result of that clear (0). */
static u32 set_cutscene_words_and_clear_npc_byte(OverworldNPCObject *npc) {
    CutsceneStateWords *cutscene = (CutsceneStateWords *)eToolkit.CutsceneStatePtr;
    cutscene->unk_74 = CUTSCENE_UNK_74_INIT;
    cutscene->unk_78 = CUTSCENE_UNK_78_INIT;
    return clear_npc_byte_19(npc);
}

/* cutscene_setWords74And78AndClearObjByte19_80652A0(r5 = NPC object) -> r0, nz from r0, c clear */
Next cutscene_setWords74And78AndClearObjByte19_80652A0(void) {
    R0 = set_cutscene_words_and_clear_npc_byte(G(OverworldNPCObject, R5));
    SET_FLAGS_NZ(R0);
    cpu.c = false;
    RETURN_TO_CALLER();
}

/* ── npc_stepZVelocityUntilFloor_80652B8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 clear_npc_byte_19(OverworldNPCObject *npc);
typedef struct { u32 result; bool z; bool n; } call_sub_809F904_result_sub_80652B8;
/* generated wrapper: sub_809F904 calls its typed function clear_npc_byte_19 directly (C values, no guest registers) */
static inline call_sub_809F904_result_sub_80652B8 call_sub_809F904_sub_80652B8(OverworldNPCObject *npc) {
    u32 result = clear_npc_byte_19(npc);
    return (call_sub_809F904_result_sub_80652B8){ result, result == 0, (s32)result < 0 };
}

#define FALL_FLOOR_HEIGHT     0xFFE00000u  /* -0x20 in 16.16 fixed point */
#define FALL_X_STEP           0x20000u     /* 2.0 in 16.16 fixed point */

/* The falling motion's part of the cutscene state, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x74];
    u32 FallVelocity;
    u32 FallGravity;
} CutsceneFallWork;

typedef struct {
    u32 xOrLandingValue;  /* new X while falling, else sub_809F904's result */
    u32 stepOrFloor;      /* X step while falling, else the floor height */
    u32 gravity;
    u32 cmpLhs;           /* operands of the last compare/subtract (C and V) */
    u32 cmpRhs;
    u32 nzValue;          /* value carrying the final N and Z flags */
} FallResult;

/* Apply gravity to a falling object. While it is above the floor height it also drifts
 * left; once it reaches the floor it is clamped there and sub_809F904 is run on it. */
static FallResult update_falling_object(OverworldNPCObject *object) {
    FallResult result;
    CutsceneFallWork *work = (CutsceneFallWork *)eToolkit.CutsceneStatePtr;
    /* the position words are 32-bit fixed point here */
    u32 *objectX = (u32 *)&object->X;
    u32 *objectHeight = (u32 *)&object->Z;
    u32 height = *objectHeight;
    u32 velocity = work->FallVelocity;
    u32 gravity = work->FallGravity;

    velocity -= gravity;
    work->FallVelocity = velocity;
    height += velocity;
    *objectHeight = height;

    result.gravity = gravity;

    if ((s32)height > (s32)FALL_FLOOR_HEIGHT) {
        u32 x = *objectX;
        u32 newX = x - FALL_X_STEP;

        *objectX = newX;
        result.xOrLandingValue = newX;
        result.stepOrFloor = FALL_X_STEP;
        result.cmpLhs = x;
        result.cmpRhs = FALL_X_STEP;
        result.nzValue = newX;
    } else {
        *objectHeight = FALL_FLOOR_HEIGHT;
        call_sub_809F904_result_sub_80652B8 landed = call_sub_809F904_sub_80652B8(object);

        result.xOrLandingValue = landed.result;
        result.stepOrFloor = FALL_FLOOR_HEIGHT;
        result.cmpLhs = height;
        result.cmpRhs = FALL_FLOOR_HEIGHT;
        /* the callee's N and Z flags follow its result */
        result.nzValue = landed.result;
    }
    return result;
}

/* npc_stepZVelocityUntilFloor_80652B8(r5 = object) -> r0, r1, r2, nz, c, v */
Next npc_stepZVelocityUntilFloor_80652B8(void) {
    FallResult result = update_falling_object(G(OverworldNPCObject, R5));
    R0 = result.xOrLandingValue;
    R1 = result.stepOrFloor;
    R2 = result.gravity;
    SET_FLAGS_CMP(result.cmpLhs, result.cmpRhs);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── ow_copyPlayerCoordsAndClearByte19_806957C ── */
OWPlayerCoords read_ow_player_coords(void);
u32 clear_npc_byte_19(OverworldNPCObject *npc);

/* The NPC's position as full words, starting at its Coords member; layout as this function uses it. */
typedef struct {
    u32 x;
    u32 y;
    u32 z;
} NpcPosition;

typedef struct {
    u32 result;                    /* returned by clear_npc_byte_19; the flags follow it */
    u32 playerY;
    u32 playerZ;
    OWPlayerObject *playerObject;
} PlayerCoordsStoreResult;

/* Move the NPC to the overworld player's position, then clear the NPC's byte 0x19. */
static PlayerCoordsStoreResult store_player_coords_and_update(OverworldNPCObject *npc) {
    OWPlayerCoords coords = read_ow_player_coords();
    NpcPosition *position = (NpcPosition *)&npc->Coords;
    position->x = coords.x;
    position->y = coords.y;
    position->z = coords.z;

    PlayerCoordsStoreResult out;
    out.result = clear_npc_byte_19(npc);
    out.playerY = coords.y;
    out.playerZ = coords.z;
    out.playerObject = coords.object;
    return out;
}

/* ow_copyPlayerCoordsAndClearByte19_806957C(r5 = object) -> r0, r1, r2, r3, nz */
Next ow_copyPlayerCoordsAndClearByte19_806957C(void) {
    PlayerCoordsStoreResult res = store_player_coords_and_update(G(OverworldNPCObject, R5));
    R0 = res.result;
    R1 = res.playerY;
    R2 = res.playerZ;
    R3 = (u32)(uintptr_t)res.playerObject;
    SET_FLAGS_NZ(res.result);
    RETURN_TO_CALLER();
}

/* ── ow_copyPlayerCoordsAndClearByte19_8069634 ── */
OWPlayerCoords read_ow_player_coords(void);
u32 clear_npc_byte_19(OverworldNPCObject *npc);

typedef struct {
    u32 clear_result;
    OWPlayerCoords coords;
} StorePlayerCoordsResult;

/* Copy the player's overworld coordinates into the NPC object, then clear its byte at offset 0x19.
 * Returns the result of the clear together with the coordinates that were read. */
static StorePlayerCoordsResult store_player_coords_and_clear_byte_19(OverworldNPCObject *npc) {
    StorePlayerCoordsResult result;

    result.coords = read_ow_player_coords();

    /* each coordinate is stored as a full word, wider than the header's halfword member */
    *(u32 *)&npc->X = result.coords.x;
    *(u32 *)&npc->Y = result.coords.y;
    *(u32 *)&npc->Z = result.coords.z;

    result.clear_result = clear_npc_byte_19(npc);
    return result;
}

/* ow_copyPlayerCoordsAndClearByte19_8069634(r5 = NPC object) -> r0 = clear result,
 * r1 = player Y, r2 = player Z, r3 = player object; N/Z from r0. */
Next ow_copyPlayerCoordsAndClearByte19_8069634(void) {
    StorePlayerCoordsResult result = store_player_coords_and_clear_byte_19(G(OverworldNPCObject, R5));
    R0 = result.clear_result;
    R1 = result.coords.y;
    R2 = result.coords.z;
    R3 = (u32)(uintptr_t)result.coords.object;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── ow_copyPlayerCoordsAndClearByte19_806971C ── */
OWPlayerCoords read_ow_player_coords(void);
u32 clear_npc_byte_19(OverworldNPCObject *npc);

typedef struct {
    u32 status;             /* what clear_npc_byte_19 returned; also decides N and Z */
    u32 player_y;           /* player's overworld Y, as copied */
    u32 player_z;           /* player's overworld Z, as copied */
    OWPlayerObject *player; /* the player object the coordinates came from */
} CopyPlayerCoordsResult;

/* Copy the player's overworld position into the NPC object, then clear the
 * NPC's byte at offset 0x19. */
static CopyPlayerCoordsResult copy_player_coords_to_npc(OverworldNPCObject *npc) {
    OWPlayerCoords coords = read_ow_player_coords();
    /* each coordinate is stored as a full word, wider than the u16 member */
    *(u32 *)&npc->X = coords.x;
    *(u32 *)&npc->Y = coords.y;
    *(u32 *)&npc->Z = coords.z;

    CopyPlayerCoordsResult result;
    result.status = clear_npc_byte_19(npc);
    result.player_y = coords.y;
    result.player_z = coords.z;
    result.player = coords.object;
    return result;
}

/* ow_copyPlayerCoordsAndClearByte19_806971C(r5 = object) -> r0, r1, r2, r3, nz */
Next ow_copyPlayerCoordsAndClearByte19_806971C(void) {
    CopyPlayerCoordsResult result = copy_player_coords_to_npc(G(OverworldNPCObject, R5));
    R0 = result.status;
    R1 = result.player_y;
    R2 = result.player_z;
    R3 = (u32)(uintptr_t)result.player;
    SET_FLAGS_NZ(result.status);
    RETURN_TO_CALLER();
}

/* ── ow_snapObjectToPlayerPos_806B828 ── */
u32 clear_npc_byte_19(OverworldNPCObject *npc);
OWPlayerCoords read_ow_player_coords(void);

/* Move an overworld object to the player's position, then clear its byte at 0x19.
 * Returns the player's Z coordinate, which the original leaves behind for its caller. */
static u32 snap_object_to_player(OverworldNPCObject *object) {
    OWPlayerCoords player = read_ow_player_coords();

    /* each coordinate is stored as a full word starting at its halfword member */
    *(u32 *)&object->X = player.x;
    *(u32 *)&object->Y = player.y;
    *(u32 *)&object->Z = player.z;

    clear_npc_byte_19(object);
    return player.z;
}

/* ow_snapObjectToPlayerPos_806B828(r5 = overworld object) -> r2 = player Z */
Next ow_snapObjectToPlayerPos_806B828(void) {
    R2 = snap_object_to_player(G(OverworldNPCObject, R5));
    RETURN_TO_CALLER();
}

/* ── camera_tickRaiseTimer_8072B54 ── */
CameraRaiseResult camera_raiseYWithLimit_core(u32 candidateY, u32 companionValue);

enum {
    CAMERA_RAISE_INTERVAL = 10,   /* frames between camera raises */
    CAMERA_RAISE_CANDIDATE_Y = 0,
    CAMERA_RAISE_COMPANION_VALUE = 4   /* stored along with the Y limit when it is updated */
};

/* layout as this function uses it */
typedef struct {
    u8 pad_00[0x38];
    u32 CameraRaiseTimer;
} CameraRaiseState;

/* What the camera raise leaves behind; unchanged on frames without a raise. */
typedef struct {
    u32 companionValue;
    u32 cameraPtr;
    u32 previousLimitY;
} CameraTimerResult;

/* Count frames on the camera raise timer; every CAMERA_RAISE_INTERVAL frames
 * raise the camera Y (within its limit) and restart the count. */
static CameraTimerResult tick_camera_raise_timer(u32 companionValue, u32 cameraPtr, u32 previousLimitY) {
    CameraRaiseState *state = (CameraRaiseState *)eToolkit.S2001c04_Ptr;
    CameraTimerResult result = { companionValue, cameraPtr, previousLimitY };
    s32 timer = state->CameraRaiseTimer + 1;

    if (timer >= CAMERA_RAISE_INTERVAL) {
        CameraRaiseResult raise = camera_raiseYWithLimit_core(CAMERA_RAISE_CANDIDATE_Y, CAMERA_RAISE_COMPANION_VALUE);
        result.companionValue = CAMERA_RAISE_COMPANION_VALUE;
        result.cameraPtr = raise.cameraPtr;
        result.previousLimitY = raise.previousLimitY;
        timer = 0;
    }
    state->CameraRaiseTimer = timer;
    return result;
}

/* camera_tickRaiseTimer_8072B54(r10 = toolkit) */
Next camera_tickRaiseTimer_8072B54(void) {
    CameraTimerResult result = tick_camera_raise_timer(R1, R2, R3);
    R1 = result.companionValue;
    R2 = result.cameraPtr;
    R3 = result.previousLimitY;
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
static void tick_advance_sound(u32 soundIndex) {
    S2001c04 *state = eToolkit.S2001c04_Ptr;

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
    tick_advance_sound(R0);
    R4 = savedR4;
    R5 = savedR5;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── sub_8072BA4 ── */
/* The work struct behind the toolkit's S2001c04 pointer; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x38];
    u32 unk_38;
    u32 unk_3C;
} S2001c04ResetRecord;

enum {
    UNK_38_RESET_VALUE = 0,
    UNK_3C_RESET_VALUE = 0x10
};

/* Reset two words of the S2001c04 work struct. */
static void reset_s2001c04_fields(void) {
    S2001c04ResetRecord *work = (S2001c04ResetRecord *)eToolkit.S2001c04_Ptr;
    work->unk_3C = UNK_3C_RESET_VALUE;
    work->unk_38 = UNK_38_RESET_VALUE;
}

/* Entry point: takes no arguments and returns no result. */
Next sub_8072BA4(void) {
    reset_s2001c04_fields();
    RETURN_TO_CALLER();
}

/* ── toolkit_setPtr10Words74And78_8073EE4 ── */
/* layout as this function uses it: two mask words in the cutscene state block */
typedef struct {
    u8 pad_00[0x74];
    u32 unk_74;
    u32 unk_78;
} CutsceneStateMaskWords;

enum {
    CUTSCENE_INITIAL_MASK_74 = 2 << 16,
    CUTSCENE_INITIAL_MASK_78 = 1 << 13
};

u32 clear_npc_byte_19(OverworldNPCObject *npc);

/* Sets the two mask words of the cutscene state block, then clears byte 0x19 of
 * the NPC. Returns the result of that clear (0). */
static u32 set_cutscene_masks_and_clear_npc_byte(OverworldNPCObject *npc) {
    CutsceneStateMaskWords *state = (CutsceneStateMaskWords *)eToolkit.CutsceneStatePtr;
    state->unk_74 = CUTSCENE_INITIAL_MASK_74;
    state->unk_78 = CUTSCENE_INITIAL_MASK_78;
    return clear_npc_byte_19(npc);
}

/* toolkit_setPtr10Words74And78_8073EE4(r5 = NPC object) -> r0; N and Z follow the result,
 * C is cleared by the original's lsl (the bits shifted out are 0), and V is never written. */
Next toolkit_setPtr10Words74And78_8073EE4(void) {
    cpu.c = 0;
    R0 = set_cutscene_masks_and_clear_npc_byte(G(OverworldNPCObject, R5));
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── npc_applyDecreasingStepToField2C_8073EFC ── */
/* Cutscene state, layout as this function uses it: the per-frame amount added to an NPC's Z
 * and how much that amount drops on each call. */
typedef struct {
    u8 pad_00[0x74];
    u32 ZSpeed;
    u32 ZDecel;
} CutsceneZMotion;

u32 clear_npc_byte_19(OverworldNPCObject *npc);

typedef struct {
    u32 value;     /* new Z word, or the result of clearing the NPC's byte once the speed runs out */
    u32 speed;     /* speed after deceleration */
    u32 decel;     /* amount subtracted from the speed */
    u32 flagValue; /* value whose N/Z match the flags left on return */
} DecelStepResult;

/* Slow the speed down, move the NPC's Z by it, and once the speed is no
 * longer positive clear the NPC's byte at 0x19. */
static DecelStepResult step_decelerating_value(OverworldNPCObject *npc) {
    CutsceneZMotion *motion = (CutsceneZMotion *)eToolkit.CutsceneStatePtr;
    u32 *zWord = (u32 *)&npc->Z; /* the whole word starting at Z is advanced */
    u32 z = *zWord;
    DecelStepResult result;

    result.speed = motion->ZSpeed;
    result.decel = motion->ZDecel;
    result.speed -= result.decel;
    motion->ZSpeed = result.speed;

    z += result.speed;
    *zWord = z;

    if ((s32)result.speed > 0) {
        result.value = z;
        result.flagValue = result.speed;
    } else {
        result.value = clear_npc_byte_19(npc);
        result.flagValue = result.value;
    }
    return result;
}

/* npc_applyDecreasingStepToField2C_8073EFC(r5 = object) -> r0, r1 = speed, r2 = deceleration, flags */
Next npc_applyDecreasingStepToField2C_8073EFC(void) {
    /* C and V of `cmp speed, #0` are the same for any speed, and clearing the
     * NPC's byte leaves them alone. */
    SET_FLAGS_CMP(0, 0);
    DecelStepResult result = step_decelerating_value(G(OverworldNPCObject, R5));
    R0 = result.value;
    R1 = result.speed;
    R2 = result.decel;
    SET_FLAGS_NZ(result.flagValue);
    RETURN_TO_CALLER();
}
