/*
 * dat21.c: readable functions of bn6f dat21.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── clear_8083D7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; } call_ZeroFillByWord_result;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result call_ZeroFillByWord(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result){ R2 };
}

typedef struct { u32 r1, r3; bool c, v; } call_ClearEventFlagFromImmediate_result;
/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline call_ClearEventFlagFromImmediate_result call_ClearEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
    return (call_ClearEventFlagFromImmediate_result){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Event flags are numbered (group << 8) | index; movflag EVENT_xxx
 * loads the group into r0 and the index into r1. */
#define FLAG_GROUP(flag)  ((u32)(flag) >> 8)
#define FLAG_INDEX(flag)  ((u32)(flag) & 0xFF)

#define FIRST_CLEARED_FLAG  0x445   /* EVENT_445 */
#define LAST_CLEARED_FLAG   0x451   /* EVENT_451 */
#define STATE_BLOCK_SIZE    0x20

/* Reset this scenario's state block and clear its seven progress flags
 * (EVENT_445, 447, 449, 44B, 44D, 44F, 451). Always returns 0. */
static u32 clear_scenario_state(void) {
    u32 state_block = LD32(A_off_8083C38);
    call_ZeroFillByWord(state_block, STATE_BLOCK_SIZE);

    for (u32 flag = FIRST_CLEARED_FLAG; flag <= LAST_CLEARED_FLAG; flag += 2)
        call_ClearEventFlagFromImmediate(FLAG_GROUP(flag), FLAG_INDEX(flag));

    return 0;
}

/* clear_8083D7C() -> NZ from the returned 0 (r1/r3 left by the last flag clear) */
Next clear_8083D7C(void) {
    u32 result = clear_scenario_state();
    SET_FLAGS_NZ(result);
    RETURN_TO_CALLER();
}

/* ── cutscene_runIntroStateMachine_8083DF0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2; bool z, n; } call_cutscene_checkOriginalCutsceneScriptPos_8036F40_result;
/* register form: generated wrapper: cutscene_checkOriginalCutsceneScriptPos_8036F40 has no typed C interface yet */
static inline call_cutscene_checkOriginalCutsceneScriptPos_8036F40_result call_cutscene_checkOriginalCutsceneScriptPos_8036F40(void) {
    GUEST_CALL(cutscene_checkOriginalCutsceneScriptPos_8036F40);
    return (call_cutscene_checkOriginalCutsceneScriptPos_8036F40_result){ R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2; bool z, n; } call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result;
/* register form: generated wrapper: cutscene_checkOriginalCutsceneScriptPos_8036F58 has no typed C interface yet */
static inline call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result call_cutscene_checkOriginalCutsceneScriptPos_8036F58(void) {
    GUEST_CALL(cutscene_checkOriginalCutsceneScriptPos_8036F58);
    return (call_cutscene_checkOriginalCutsceneScriptPos_8036F58_result){ R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { bool z, n; } call_owPlayer_isBusyOrCutsceneActive_809E462_result;
/* register form: generated wrapper: owPlayer_isBusyOrCutsceneActive_809E462 has no typed C interface yet */
static inline call_owPlayer_isBusyOrCutsceneActive_809E462_result call_owPlayer_isBusyOrCutsceneActive_809E462(void) {
    GUEST_CALL(owPlayer_isBusyOrCutsceneActive_809E462);
    return (call_owPlayer_isBusyOrCutsceneActive_809E462_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r1; } call_struct_copy_80840C4_result;
/* register form: generated wrapper: struct_copy_80840C4 has no typed C interface yet */
static inline call_struct_copy_80840C4_result call_struct_copy_80840C4(u32 r5) {
    R5 = r5;
    GUEST_CALL(struct_copy_80840C4);
    return (call_struct_copy_80840C4_result){ R1 };
}

typedef struct { u32 r1, r3; bool c, v; } call_SetEventFlagFromImmediate_result;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result call_SetEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline void call_ClearEventFlagFromImmediate_cutscene_runIntroStateMachine_8083DF0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

typedef struct { u32 r1, r3; bool z, n; } call_TestEventFlagFromImmediate_result_cutscene_runIntroStateMachine_8083DF0;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_cutscene_runIntroStateMachine_8083DF0 call_TestEventFlagFromImmediate_cutscene_runIntroStateMachine_8083DF0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_cutscene_runIntroStateMachine_8083DF0){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r4, r5, r7; } call_sub_80842D8_result;
/* register form: generated wrapper: sub_80842D8 has no typed C interface yet */
static inline call_sub_80842D8_result call_sub_80842D8(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_80842D8);
    return (call_sub_80842D8_result){ R4, R5, R7 };
}

typedef struct { u32 r2, r4, r7; } call_sub_8084180_result;
/* register form: generated wrapper: sub_8084180 has no typed C interface yet */
static inline call_sub_8084180_result call_sub_8084180(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_8084180);
    return (call_sub_8084180_result){ R2, R4, R7 };
}

typedef struct { u32 r1, r3; } call_reqBBS_setFlag_e17b0f7_8140A00_result;
/* register form: generated wrapper: reqBBS_setFlag_e17b0f7_8140A00 has no typed C interface yet */
static inline call_reqBBS_setFlag_e17b0f7_8140A00_result call_reqBBS_setFlag_e17b0f7_8140A00(void) {
    GUEST_CALL(reqBBS_setFlag_e17b0f7_8140A00);
    return (call_reqBBS_setFlag_e17b0f7_8140A00_result){ R1, R3 };
}

typedef struct { u32 r2, r3, r4, r5, r8, r9, r10, r11, r12; } call_sub_8083F80_result;
/* register form: generated wrapper: sub_8083F80 has no typed C interface yet */
static inline call_sub_8083F80_result call_sub_8083F80(u32 r0, u32 r5, u32 r7) {
    R0 = r0;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(sub_8083F80);
    return (call_sub_8083F80_result){ R2, R3, R4, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r5, r8, r9, r10, r11, r12; } call_load_gfx_anim_8083FC0_result;
/* register form: generated wrapper: load_gfx_anim_8083FC0 has no typed C interface yet */
static inline call_load_gfx_anim_8083FC0_result call_load_gfx_anim_8083FC0(u32 r5) {
    R5 = r5;
    GUEST_CALL(load_gfx_anim_8083FC0);
    return (call_load_gfx_anim_8083FC0_result){ R2, R3, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3, r4, r5; } call_sub_8084214_result;
/* register form: generated wrapper: sub_8084214 has no typed C interface yet */
static inline call_sub_8084214_result call_sub_8084214(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_8084214);
    return (call_sub_8084214_result){ R2, R3, R4, R5 };
}

typedef struct { u32 r2, r3, r5; } call_sub_8084080_result;
/* register form: generated wrapper: sub_8084080 has no typed C interface yet */
static inline call_sub_8084080_result call_sub_8084080(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_8084080);
    return (call_sub_8084080_result){ R2, R3, R5 };
}

typedef struct { u32 r2, r3, r5, r8, r9, r10, r11, r12; } call_load_gfx_anim_8083FFC_result;
/* register form: generated wrapper: load_gfx_anim_8083FFC has no typed C interface yet */
static inline call_load_gfx_anim_8083FFC_result call_load_gfx_anim_8083FFC(u32 r5) {
    R5 = r5;
    GUEST_CALL(load_gfx_anim_8083FFC);
    return (call_load_gfx_anim_8083FFC_result){ R2, R3, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r5, r8, r9, r10, r11, r12; } call_load_gfx_anim_8084068_result;
/* register form: generated wrapper: load_gfx_anim_8084068 has no typed C interface yet */
static inline call_load_gfx_anim_8084068_result call_load_gfx_anim_8084068(void) {
    GUEST_CALL(load_gfx_anim_8084068);
    return (call_load_gfx_anim_8084068_result){ R2, R5, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1, r3; } call_reqBBS_clearFlag_8140A0C_result;
/* register form: generated wrapper: reqBBS_clearFlag_8140A0C has no typed C interface yet */
static inline call_reqBBS_clearFlag_8140A0C_result call_reqBBS_clearFlag_8140A0C(void) {
    GUEST_CALL(reqBBS_clearFlag_8140A0C);
    return (call_reqBBS_clearFlag_8140A0C_result){ R1, R3 };
}

/* Event flags are passed to the flag functions as (r0 = group, r1 = index). */
#define FLAG_GROUP_04 0x04
#define FLAG_GROUP_17 0x17

enum {
    /* group 0x04 */
    INTRO_FLAG_4E9 = 0xE9,
    INTRO_FLAG_4EB = 0xEB,      /* set: end the intro right away */
    INTRO_FLAG_4FB = 0xFB,
    INTRO_FLAG_4FD = 0xFD,      /* intro is held up by another cutscene or a busy player */
    INTRO_FLAG_4FF = 0xFF,
    /* group 0x17 */
    INTRO_FLAG_1700 = 0x00,
    INTRO_FLAG_PET_DISABLED = 0x07,
    INTRO_FLAG_1739 = 0x39
};

/* Fields of the intro scene's state block. */
enum {
    INTRO_STATE = 0x00,         /* u8: current step */
    INTRO_BYTE_01 = 0x01,
    INTRO_BYTE_02 = 0x02,
    INTRO_BYTE_03 = 0x03,
    INTRO_BYTE_07 = 0x07,
    INTRO_BYTE_08 = 0x08,
    INTRO_TIMER_12 = 0x12,      /* u16 */
    INTRO_TIMER_14 = 0x14,      /* u16 */
    INTRO_TIMER_16 = 0x16       /* u16 */
};

/* Count a halfword timer down by one; returns nonzero while it has not reached zero. */
static u32 tick_intro_timer(u32 timer_addr) {
    u32 time_left = LD16(timer_addr) - 1;

    ST16(timer_addr, time_left);
    return time_left;
}

/* True while another cutscene script is running or the overworld player is busy. */
static bool is_intro_blocked(void) {
    bool idle;

    idle = call_cutscene_checkOriginalCutsceneScriptPos_8036F40().z;
    if (!idle)
        return true;

    idle = call_cutscene_checkOriginalCutsceneScriptPos_8036F58().z;
    if (!idle)
        return true;

    idle = call_owPlayer_isBusyOrCutsceneActive_809E462().z;
    return !idle;
}

/* Run one frame of the intro's steps. Steps fall through into the next one as soon
 * as they finish. Returns false once the intro should be torn down. */
static bool step_intro(u32 scene, u32 r7) {
    u32 state;

    if (!call_TestEventFlagFromImmediate_cutscene_runIntroStateMachine_8083DF0(FLAG_GROUP_04, INTRO_FLAG_4EB).z)
        return false;

    state = LD8(scene + INTRO_STATE);

    /* step 0: set up */
    if (state == 0) {
        call_sub_80842D8(scene);
        r7 = call_sub_8084180(scene).r7;
        state++;
        ST8(scene + INTRO_STATE, state);
        call_reqBBS_setFlag_e17b0f7_8140A00();
    }

    /* step 1: first animation, until timer 16 runs out */
    if (state <= 1) {
        u32 time_left = LD16(scene + INTRO_TIMER_14);

        if (time_left != 0) {
            time_left--;
            ST16(scene + INTRO_TIMER_14, time_left);
            if (time_left != 0)
                call_sub_8083F80(time_left, scene, r7);
        }

        if (tick_intro_timer(scene + INTRO_TIMER_16) != 0) {
            call_load_gfx_anim_8083FC0(scene);
            return true;
        }
        state++;
        ST8(scene + INTRO_STATE, state);
        ST8(scene + INTRO_BYTE_02, 0);
    }

    /* step 2: disable the PET and start a 90-frame wait */
    if (state <= 2) {
        call_SetEventFlagFromImmediate(FLAG_GROUP_17, INTRO_FLAG_PET_DISABLED);
        call_SetEventFlagFromImmediate(FLAG_GROUP_17, INTRO_FLAG_1739);
        call_SetEventFlagFromImmediate(FLAG_GROUP_04, INTRO_FLAG_4FF);
        ST16(scene + INTRO_TIMER_14, 90);
        ST8(scene + INTRO_BYTE_08, 0);
        call_sub_8084214(scene);
        state++;
        ST8(scene + INTRO_STATE, state);
    }

    /* step 3: wait on timer 14 */
    if (state <= 3) {
        if (tick_intro_timer(scene + INTRO_TIMER_14) != 0) {
            call_sub_8084080(scene);
            return true;
        }
        /* the state is not advanced here; step 4 does it */
    }

    /* step 4: start the 40-frame closing animation */
    if (state <= 4) {
        ST16(scene + INTRO_TIMER_12, 40);
        ST8(scene + INTRO_BYTE_07, 4);
        state++;
        ST8(scene + INTRO_STATE, state);
        ST8(scene + INTRO_BYTE_01, 0);
        ST8(scene + INTRO_BYTE_08, 2);
    }

    /* step 5: closing animation */
    if (tick_intro_timer(scene + INTRO_TIMER_12) != 0) {
        call_load_gfx_anim_8083FFC(scene);
        return true;
    }
    return false;
}

/* Reset the scene's state and release everything the intro held. */
static void end_intro(u32 scene) {
    call_load_gfx_anim_8084068();
    ST8(scene + INTRO_BYTE_08, 2);
    ST8(scene + INTRO_STATE, 0);
    ST8(scene + INTRO_BYTE_01, 0);
    ST8(scene + INTRO_BYTE_02, 0);
    ST8(scene + INTRO_BYTE_03, 0);
    ST8(scene + INTRO_BYTE_07, 0);
    call_ClearEventFlagFromImmediate_cutscene_runIntroStateMachine_8083DF0(FLAG_GROUP_17, INTRO_FLAG_PET_DISABLED);
    call_ClearEventFlagFromImmediate_cutscene_runIntroStateMachine_8083DF0(FLAG_GROUP_17, INTRO_FLAG_1739);
    call_ClearEventFlagFromImmediate_cutscene_runIntroStateMachine_8083DF0(FLAG_GROUP_04, INTRO_FLAG_4E9);
    call_ClearEventFlagFromImmediate_cutscene_runIntroStateMachine_8083DF0(FLAG_GROUP_04, INTRO_FLAG_4EB);
    call_ClearEventFlagFromImmediate_cutscene_runIntroStateMachine_8083DF0(FLAG_GROUP_17, INTRO_FLAG_1700);
    call_ClearEventFlagFromImmediate_cutscene_runIntroStateMachine_8083DF0(FLAG_GROUP_04, INTRO_FLAG_4FB);
    call_ClearEventFlagFromImmediate_cutscene_runIntroStateMachine_8083DF0(FLAG_GROUP_04, INTRO_FLAG_4FF);
    call_reqBBS_clearFlag_8140A0C();
}

/* Per-frame update of the intro cutscene. Returns 1 while it is still going, 0 when done. */
static u32 run_intro_state_machine(u32 r7) {
    u32 scene = LD32(A_off_8083C38);

    /* hold the intro until the game is free to run it */
    if (is_intro_blocked()) {
        call_struct_copy_80840C4(scene);
        call_SetEventFlagFromImmediate(FLAG_GROUP_04, INTRO_FLAG_4FD);
        return 1;
    }
    call_ClearEventFlagFromImmediate_cutscene_runIntroStateMachine_8083DF0(FLAG_GROUP_04, INTRO_FLAG_4FD);

    if (step_intro(scene, r7)) {
        call_struct_copy_80840C4(scene);
        return 1;
    }

    end_intro(scene);
    return 0;
}

/* cutscene_runIntroStateMachine_8083DF0(r7) -> nz: Z set once the intro has ended */
Next cutscene_runIntroStateMachine_8083DF0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r7 = R7;
    u32 running = run_intro_state_machine(saved_r7);
    SET_FLAGS_NZ(running);
    R0 = running;
    R4 = saved_r4;
    R5 = saved_r5;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── load_gfx_anim_8083FC0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_uses_svc_8084308_result;
/* register form: generated wrapper: uses_svc_8084308 has no typed C interface yet */
static inline call_uses_svc_8084308_result call_uses_svc_8084308(u32 r5) {
    R5 = r5;
    GUEST_CALL(uses_svc_8084308);
    return (call_uses_svc_8084308_result){ R2, R3 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_LoadGFXAnim_result;
/* register form: generated wrapper: LoadGFXAnim has no typed C interface yet */
static inline call_LoadGFXAnim_result call_LoadGFXAnim(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnim);
    return (call_LoadGFXAnim_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Object fields used by this animation routine (byte offsets into the object at r5). */
#define ANIM_INIT_DONE   0x02   /* 0 until the one-time setup has run */
#define ANIM_STAGE       0x07   /* index into the two animation tables (0..5) */
#define ANIM_TIMER       0x10   /* frames left until the next stage loads */
#define ANIM_LAST_STAGE  5

/* Per-frame step of a staged graphics animation.
 * On the first call (init flag clear) it runs the one-time setup in uses_svc_8084308.
 * Each frame it counts the timer down. When the timer reaches zero it loads the current
 * stage's two GFX animations, clears the init flag, and advances the stage up to 5. */
static void step_staged_gfx_anim(u32 obj) {
    u8 initDone = LD8(obj + ANIM_INIT_DONE);
    if (initDone == 0) {
        call_uses_svc_8084308(obj);
        ST8(obj + ANIM_INIT_DONE, initDone + 1);
    }

    u8 timer = (u8)(LD8(obj + ANIM_TIMER) - 1);
    ST8(obj + ANIM_TIMER, timer);
    if (timer != 0)
        return;

    u32 stage = LD8(obj + ANIM_STAGE);
    call_LoadGFXAnim(LD32(A_off_8084040 + stage * 4));
    call_LoadGFXAnim(LD32(A_off_8084054 + stage * 4));
    ST8(obj + ANIM_INIT_DONE, 0);

    if (stage < ANIM_LAST_STAGE)
        ST8(obj + ANIM_STAGE, stage + 1);
}

/* load_gfx_anim_8083FC0(r5 = object); r2/r3/r8-r12 are whatever the callees left */
Next load_gfx_anim_8083FC0(void) {
    step_staged_gfx_anim(R5);
    RETURN_TO_CALLER();
}

/* ── load_gfx_anim_8083FFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_LoadGFXAnim_result_load_gfx_anim_8083FFC;
/* register form: generated wrapper: LoadGFXAnim has no typed C interface yet */
static inline call_LoadGFXAnim_result_load_gfx_anim_8083FFC call_LoadGFXAnim_load_gfx_anim_8083FFC(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnim);
    return (call_LoadGFXAnim_result_load_gfx_anim_8083FFC){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Fields of the state block in r5 */
#define STATE_TIMER_STARTED 0x01 /* 0 until the step delay has been armed */
#define STATE_STEP          0x07 /* animation step, counts down to 0 */
#define STATE_STEP_DELAY    0x10 /* calls left before the step is shown */

#define STEP_DELAY_FRAMES 5

/* After a delay of STEP_DELAY_FRAMES calls, load the current step's pair of
 * graphics animations and move on to the next lower step (stays at step 0). */
static void step_gfx_anim(u32 state) {
    u32 started = LD8(state + STATE_TIMER_STARTED);
    if (started == 0) {
        ST8(state + STATE_STEP_DELAY, STEP_DELAY_FRAMES);
        ST8(state + STATE_TIMER_STARTED, started + 1);
    }

    u32 delay = LD8(state + STATE_STEP_DELAY) - 1;
    ST8(state + STATE_STEP_DELAY, delay);
    if (delay != 0)
        return;

    u32 step = LD8(state + STATE_STEP);
    u32 table_offset = step * 4;
    call_LoadGFXAnim_load_gfx_anim_8083FFC(LD32(A_off_8084040 + table_offset));
    call_LoadGFXAnim_load_gfx_anim_8083FFC(LD32(A_off_8084054 + table_offset));

    /* re-arm the delay on the next call */
    ST8(state + STATE_TIMER_STARTED, 0);
    if (step != 0)
        ST8(state + STATE_STEP, step - 1);
}

/* load_gfx_anim_8083FFC(r5 = animation state) */
Next load_gfx_anim_8083FFC(void) {
    step_gfx_anim(R5);
    RETURN_TO_CALLER();
}

/* ── load_gfx_anim_8084068 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_LoadGFXAnim_result_load_gfx_anim_8084068;
/* register form: generated wrapper: LoadGFXAnim has no typed C interface yet */
static inline call_LoadGFXAnim_result_load_gfx_anim_8084068 call_LoadGFXAnim_load_gfx_anim_8084068(u32 r0) {
    R0 = r0;
    GUEST_CALL(LoadGFXAnim);
    return (call_LoadGFXAnim_result_load_gfx_anim_8084068){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Load the two animated graphics sets used here: byte_8140BAC, then byte_8140BF0.
 * r2 and r8..r12 come back as the second LoadGFXAnim call leaves them;
 * r4..r7 come back as they were on entry (the original's push/pop). */
static void load_two_gfx_anims(void) {
    call_LoadGFXAnim_load_gfx_anim_8084068(A_byte_8140BAC);
    call_LoadGFXAnim_load_gfx_anim_8084068(A_byte_8140BF0);
}

/* load_gfx_anim_8084068() -> r2 r8..r12 as left by LoadGFXAnim, r5 unchanged */
Next load_gfx_anim_8084068(void) {
    load_two_gfx_anims();
    RETURN_TO_CALLER();
}

/* ── initBattleFieldTable ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2; } call_getIndexed20ByteTableEntry_80355DE_result;
/* register form: generated wrapper: getIndexed20ByteTableEntry_80355DE has no typed C interface yet */
static inline call_getIndexed20ByteTableEntry_80355DE_result call_getIndexed20ByteTableEntry_80355DE(u32 r0) {
    R0 = r0;
    GUEST_CALL(getIndexed20ByteTableEntry_80355DE);
    return (call_getIndexed20ByteTableEntry_80355DE_result){ R0, R1, R2 };
}

enum {
    BATTLE_FIELD_TABLE_INDEX = 9,       /* entry of the 20-byte table used for the field */
    BATTLE_FIELD_TABLE_OFFSET = 0x34    /* where the owner keeps that entry's first word */
};

/* Look up the battle field's table entry and store its first word in the
 * work area at `work`. */
static void init_battle_field_table(u32 work) {
    u32 table = call_getIndexed20ByteTableEntry_80355DE(BATTLE_FIELD_TABLE_INDEX).r0;

    ST32(work + BATTLE_FIELD_TABLE_OFFSET, table);
}

/* initBattleFieldTable(r5 = work area) -> r1, r2 as left by the table lookup; Z set */
Next initBattleFieldTable(void) {
    init_battle_field_table(R5);
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── dead_8086B7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r7; } call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result;
/* register form: generated wrapper: owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188 has no typed C interface yet */
static inline call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188);
    return (call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188_result){ R3, R7 };
}

#define PLAYER_WARP_INDEX_OFFSET 0xC   /* byte in unk_2011A90 selecting the position */
#define PLAYER_WARP_ENTRY_SIZE   8     /* table entry: s16 x, y, z, plus 2 unused bytes */

/* Move the overworld player to the position picked by the index stored in unk_2011A90.
 * Table coordinates are whole units; they are shifted up into 16.16 fixed point. */
static void warp_player_to_indexed_position(void) {
    u32 index = LD8(A_unk_2011A90 + PLAYER_WARP_INDEX_OFFSET);
    u32 entry = A_byte_8086BA0 + index * PLAYER_WARP_ENTRY_SIZE;

    u32 x = (u32)LD16(entry + 0) << 16;
    u32 y = (u32)LD16(entry + 2) << 16;
    u32 z = (u32)LD16(entry + 4) << 16;

    call_owPlayer_copyCoordsToNextCoordsWritePlayerCoordsThenIndirectlySetPlayerCoordsMaybe_809e188(x, y, z);
}

/* dead_8086B7C(r10 = toolkit) -> r1, r2 = y, z as passed on; r3, r7 left by the callee */
Next dead_8086B7C(void) {
    warp_player_to_indexed_position();
    SET_FLAGS_NZ(0);   /* the original ends with `mov r0, #0` */
    RETURN_TO_CALLER();
}

/* ── dead_8086C18 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: SetEventFlag has no typed C interface yet */
static inline void call_SetEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetEventFlag);
}

typedef struct { u32 r1, r2, r3, r4, r5, r7; bool z, n; } call_TestEventFlagRangeFromImmediate_result;
/* register form: generated wrapper: TestEventFlagRangeFromImmediate has no typed C interface yet */
static inline call_TestEventFlagRangeFromImmediate_result call_TestEventFlagRangeFromImmediate(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(TestEventFlagRangeFromImmediate);
    return (call_TestEventFlagRangeFromImmediate_result){ R1, R2, R3, R4, R5, R7, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: generated wrapper: ClearEventFlagFromImmediate has no typed C interface yet */
static inline void call_ClearEventFlagFromImmediate_dead_8086C18(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ClearEventFlagFromImmediate);
}

typedef struct { u32 r1, r3; bool c, v; } call_SetEventFlagFromImmediate_result_dead_8086C18;
/* register form: generated wrapper: SetEventFlagFromImmediate has no typed C interface yet */
static inline call_SetEventFlagFromImmediate_result_dead_8086C18 call_SetEventFlagFromImmediate_dead_8086C18(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetEventFlagFromImmediate);
    return (call_SetEventFlagFromImmediate_result_dead_8086C18){ R1, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Set the event flag picked by the byte at unk_2011A90+0xC, then walk four ranges of
 * flags (starting at one chosen by the map). The first range with any flag set has one
 * flag cleared and its counterpart set; the later ranges are then left alone. */
static void update_map_event_flags(u32 toolkit) {
    u32 flagIndex = LD8(A_unk_2011A90 + 0xC);
    u32 gameState;
    u32 firstRange;

    call_SetEventFlag(LD16(A_byte_8086CC8 + flagIndex * 2));

    /* Map group 0x85 always starts at range 3; otherwise the map number decides. */
    gameState = LD32(toolkit + oToolkit_GameStatePtr);
    if (LD8(gameState + oGameState_MapGroup) == 0x85)
        firstRange = 3;
    else
        firstRange = LD8(gameState + oGameState_MapNumber);

    /* Each range that has no flag set falls through to the next one. */
    switch (firstRange) {
    default:
        if (!call_TestEventFlagRangeFromImmediate(5, 0xF5, 3).z) {
            call_ClearEventFlagFromImmediate_dead_8086C18(5, 0xEE);  /* EVENT_5EE */
            call_SetEventFlagFromImmediate_dead_8086C18(5, 0xEA);    /* EVENT_5EA */
            break;
        }
        /* fallthrough */
    case 1:
        if (!call_TestEventFlagRangeFromImmediate(5, 0xF8, 3).z) {
            call_ClearEventFlagFromImmediate_dead_8086C18(5, 0xEF);  /* EVENT_5EF */
            call_SetEventFlagFromImmediate_dead_8086C18(5, 0xEB);    /* EVENT_5EB */
            break;
        }
        /* fallthrough */
    case 2:
        if (!call_TestEventFlagRangeFromImmediate(5, 0xFB, 4).z) {
            call_ClearEventFlagFromImmediate_dead_8086C18(5, 0xF0);  /* EVENT_5F0 */
            call_SetEventFlagFromImmediate_dead_8086C18(5, 0xEC);    /* EVENT_5EC */
            break;
        }
        /* fallthrough */
    case 3:
        if (!call_TestEventFlagRangeFromImmediate(0xF, 0xC2, 3).z) {
            call_ClearEventFlagFromImmediate_dead_8086C18(0xF, 0xF9);  /* EVENT_FF9 */
            call_SetEventFlagFromImmediate_dead_8086C18(0xF, 0xC1);    /* EVENT_FC1 */
        }
        break;
    }
}

/* dead_8086C18(r10 = toolkit) -> Z set; r1-r5, r7 as left by the last flag routine */
Next dead_8086C18(void) {
    update_map_event_flags(R10);
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── dead_8086CF4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7, r10; bool c, v; } call_sound_dispatchSmashHandler_8000672_result;
/* register form: generated wrapper: sound_dispatchSmashHandler_8000672 has no typed C interface yet */
static inline call_sound_dispatchSmashHandler_8000672_result call_sound_dispatchSmashHandler_8000672(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(sound_dispatchSmashHandler_8000672);
    return (call_sound_dispatchSmashHandler_8000672_result){ R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_sound_queueSfxWithVolume_result;
/* register form: generated wrapper: sound_queueSfxWithVolume has no typed C interface yet */
static inline call_sound_queueSfxWithVolume_result call_sound_queueSfxWithVolume(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(sound_queueSfxWithVolume);
    return (call_sound_queueSfxWithVolume_result){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Offsets are local names: the original uses bare numbers here. */
#define TOOLKIT_GAME_STATE_PTR_OFFSET 0x3C
#define GAME_STATE_MAP_GROUP_OFFSET   0x04

#define QUEUED_SFX_MAP_GROUP 0x81

/* register form: sound_queueSfxWithVolume hands back the r1 it was entered with,
 * which is an output of this function, and its wrapper has no r1 parameter. */
static void queue_sfx_with_r1(u32 sfx, u32 r1, u32 r2) {
    R1 = r1;
    call_sound_queueSfxWithVolume(sfx, r2);
}

/* Play a map-dependent sound effect: map group 0x81 queues sound 0x11 through
 * the volume-aware SFX queue; every other map group sends sound 0x1F, with
 * argument 0x100, to the smash handler. r2 is passed through to either sound
 * routine. The registers they leave behind are the function's outputs. */
static void play_map_dependent_sfx(u32 toolkit, u32 r2) {
    u32 game_state = LD32(toolkit + TOOLKIT_GAME_STATE_PTR_OFFSET);
    u32 map_group = LD8(game_state + GAME_STATE_MAP_GROUP_OFFSET);

    if (map_group == QUEUED_SFX_MAP_GROUP)
        queue_sfx_with_r1(0x11, map_group, r2);   /* r1 still holds the map group */
    else
        call_sound_dispatchSmashHandler_8000672(0x1F, 0x100, r2);
}

/* dead_8086CF4(r2, r10 = toolkit) -> Z set */
Next dead_8086CF4(void) {
    play_map_dependent_sfx(R10, R2);
    SET_FLAGS_NZ(0);    /* the original ends with mov r0, #0 */
    RETURN_TO_CALLER();
}

/* ── battle_beastSpUpdateStep_8086EA8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_aiGetCurActionPanelY_8087140 has no typed C interface yet */
static inline u32 call_battle_aiGetCurActionPanelY_8087140(void) {
    GUEST_CALL(battle_aiGetCurActionPanelY_8087140);
    return R0;
}

typedef struct { u32 r2, r5; } call_battle_beastSpRefreshAIDataFromBattleObject_8087184_result;
/* register form: generated wrapper: battle_beastSpRefreshAIDataFromBattleObject_8087184 has no typed C interface yet */
static inline call_battle_beastSpRefreshAIDataFromBattleObject_8087184_result call_battle_beastSpRefreshAIDataFromBattleObject_8087184(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_beastSpRefreshAIDataFromBattleObject_8087184);
    return (call_battle_beastSpRefreshAIDataFromBattleObject_8087184_result){ R2, R5 };
}

typedef struct { u32 r5; } call_startScreen_runBeastCutscene_8086FD8_result;
/* register form: generated wrapper: startScreen_runBeastCutscene_8086FD8 has no typed C interface yet */
static inline call_startScreen_runBeastCutscene_8086FD8_result call_startScreen_runBeastCutscene_8086FD8(u32 r2, u32 r5) {
    R2 = r2;
    R5 = r5;
    GUEST_CALL(startScreen_runBeastCutscene_8086FD8);
    return (call_startScreen_runBeastCutscene_8086FD8_result){ R5 };
}

typedef struct { u32 r3; bool z, n; } call_TestEventFlagFromImmediate_result;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result call_TestEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result){ R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r5; } call_battle_beastSpStartCutscene_result;
/* register form: generated wrapper: battle_beastSpStartCutscene has no typed C interface yet */
static inline call_battle_beastSpStartCutscene_result call_battle_beastSpStartCutscene(u32 r5) {
    R5 = r5;
    GUEST_CALL(battle_beastSpStartCutscene);
    return (call_battle_beastSpStartCutscene_result){ R5 };
}

typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_sub_80871F4_result;
/* register form: generated wrapper: sub_80871F4 has no typed C interface yet */
static inline call_sub_80871F4_result call_sub_80871F4(u32 r5) {
    R5 = r5;
    GUEST_CALL(sub_80871F4);
    return (call_sub_80871F4_result){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* One update step of the Beast SP sequence: refresh the AI data while there is a current action,
 * run the Beast cutscene on the start screen, and start the in-battle Beast SP cutscene once
 * EVENT_5ED is set. sub_80871F4 runs last, and its r1-r3 are what the caller sees. */
static void battle_beast_sp_update_step(u32 r2) {
    u32 data = LD32(A_off_8086D18);   /* the r5 work pointer shared by the callees */

    if (call_battle_aiGetCurActionPanelY_8087140() != 0) {
        call_battle_beastSpRefreshAIDataFromBattleObject_8087184_result refreshed =
            call_battle_beastSpRefreshAIDataFromBattleObject_8087184(data);
        r2 = refreshed.r2;
        data = refreshed.r5;
    }

    data = call_startScreen_runBeastCutscene_8086FD8(r2, data).r5;

    if (!call_TestEventFlagFromImmediate(EVENT_5ED >> 8, EVENT_5ED & 0xFF).z)
        data = call_battle_beastSpStartCutscene(data).r5;

    call_sub_80871F4(data);
}

/* battle_beastSpUpdateStep_8086EA8(r2) -> r1, r2, r3 as left by sub_80871F4; r4-r7 preserved */
Next battle_beastSpUpdateStep_8086EA8(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;   /* the callees overwrite these */
    battle_beast_sp_update_step(R2);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}
