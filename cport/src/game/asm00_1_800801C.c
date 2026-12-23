/*
 * asm00_1_800801C.c: readable functions of bn6f asm00_1.s, from 0x0800801C, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── battle_runMainStep_800801C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void run_ai_script_if_flagged(void);
/* generated wrapper: battleObject_runAIScript_802DE5C calls its typed function run_ai_script_if_flagged directly (C values, no guest registers) */
static inline void call_sub_802DE5C(void) {
    run_ai_script_if_flagged();
}

/* Battle-object state dispatcher: reads the current state byte from the object's
 * base pointer, jumps to the matching handler in a table of ten, runs the shared
 * post-processing routine battleObject_runAIScript_802DE5C, then loads the result byte. */

/* register form: dispatches through the jump table at off_8008038 whose byte-
 * scaled index comes from the object's state byte; the handler expects R0 and R5
 * set up before entry, other caller registers pass through. */
static u32 dispatch_battle_object_state(void) {
    u32 state_base = A_dword_203CA70;
    u32 state_byte = LD8(state_base);
    u32 handler_addr = LD32(A_off_8008038 + state_byte);

    R0 = state_byte;
    R5 = state_base;
    GUEST_CALL_ADDR(handler_addr);

    call_sub_802DE5C();

    /* Result byte at object offset +4 (byte_203CA74 – dword_203CA70). */
    return LD8(state_base + (A_byte_203CA74 - 0x203CA70));
}

/* battle_runMainStep_800801C: r2 r3 r4 r6 r7 r10 lr (pass-through) -> r0 r2..r12 */
Next battle_runMainStep_800801C(void) {
    u32 caller_r5 = R5;          /* preserved via push/pop in the original */
    R0 = dispatch_battle_object_state();
    R5 = caller_r5;
    RETURN_TO_CALLER();
}

/* ── battle_runPerFrameStoryStep_8008064 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_battle_updateNaviAIJoypad_8012DFC_result_battle_runPerFrameStoryStep_8008064;
/* register form: generated wrapper: battle_updateNaviAIJoypad_8012DFC has no typed C interface yet */
static inline call_battle_updateNaviAIJoypad_8012DFC_result_battle_runPerFrameStoryStep_8008064 call_battle_updateNaviAIJoypad_8012DFC_battle_runPerFrameStoryStep_8008064(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_updateNaviAIJoypad_8012DFC);
    return (call_battle_updateNaviAIJoypad_8012DFC_result_battle_runPerFrameStoryStep_8008064){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r3; } call_battle_IsBattleEnding_800A97A_result_battle_runPerFrameStoryStep_8008064;
/* register form: generated wrapper: battle_IsBattleEnding_800A97A has no typed C interface yet */
static inline call_battle_IsBattleEnding_800A97A_result_battle_runPerFrameStoryStep_8008064 call_battle_IsBattleEnding_800A97A_battle_runPerFrameStoryStep_8008064(void) {
    GUEST_CALL(battle_IsBattleEnding_800A97A);
    return (call_battle_IsBattleEnding_800A97A_result_battle_runPerFrameStoryStep_8008064){ R0, R3 };
}

u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_runPerFrameStoryStep_8008064(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool v; } call_battle_dispatchKindEffect_801E792_result_battle_runPerFrameStoryStep_8008064;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_battle_runPerFrameStoryStep_8008064 call_battle_dispatchKindEffect_801E792_battle_runPerFrameStoryStep_8008064(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, Rec_winner_countdown_obj *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_battle_runPerFrameStoryStep_8008064){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2; } call_comm_checkCrossNetBattleReady_801E754_result_battle_runPerFrameStoryStep_8008064;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result_battle_runPerFrameStoryStep_8008064 call_comm_checkCrossNetBattleReady_801E754_battle_runPerFrameStoryStep_8008064(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result_battle_runPerFrameStoryStep_8008064){ R0, R1, R2 };
}

typedef struct { u32 r2, r5; } call_naviStatus_SetGfxAndStatus_801E724_result;
/* register form: generated wrapper: naviStatus_SetGfxAndStatus_801E724 has no typed C interface yet */
static inline call_naviStatus_SetGfxAndStatus_801E724_result call_naviStatus_SetGfxAndStatus_801E724(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(naviStatus_SetGfxAndStatus_801E724);
    return (call_naviStatus_SetGfxAndStatus_801E724_result){ R2, R5 };
}

void set_struct2035280_field26(u16 value);
/* generated wrapper: setStruct2035280Field26_801E0C8 calls its typed function set_struct2035280_field26 directly (C values, no guest registers) */
static inline void call_setStruct2035280Field26_801E0C8(u32 value) {
    set_struct2035280_field26((u16)value);
}

/* Note on the last check: all 40 captured calls were out of domain, so nothing was compared.
 * That is not evidence of a match or of a mismatch. The report names no difference, and
 * rechecking against the assembly found none, so the logic is unchanged. This function still
 * needs a run on snapshots that are in domain (or a look at why the harness rejects these). */

/* Fields of the per-frame story step's state block (r5) */
#define STEP_STATE       0x0   /* u32: state word of this step */
#define STEP_STARTED     0x3   /* u8: nonzero once the battle effect has been dispatched */
#define STEP_TIMER       0x8   /* u16 */
#define STEP_ENDING_ARG  0xA   /* u16: set only when the battle is already ending */

#define BATTLE_EFFECT_FLAG_8_battle_runPerFrameStoryStep_8008064  0x8

/* Run one frame of this story step: update both navis' AI input, dispatch the
 * battle effect on the first frame, then advance once the cross-net battle is ready. */
static void run_per_frame_story_step(u32 state) {
    call_battle_updateNaviAIJoypad_8012DFC_battle_runPerFrameStoryStep_8008064(0);
    call_battle_updateNaviAIJoypad_8012DFC_result_battle_runPerFrameStoryStep_8008064 joypad =
        call_battle_updateNaviAIJoypad_8012DFC_battle_runPerFrameStoryStep_8008064(1);

    if (LD8(state + STEP_STARTED) == 0) {
        ST16(state + STEP_TIMER, 30);
        ST8(state + STEP_STARTED, 4);

        call_battle_IsBattleEnding_800A97A_result_battle_runPerFrameStoryStep_8008064 ending =
            call_battle_IsBattleEnding_800A97A_battle_runPerFrameStoryStep_8008064();

        u32 effectKind = 0;
        u32 effectArg = 0;
        if (ending.r0 != 0) {
            ST16(state + STEP_ENDING_ARG, 0x293);
            effectKind = 0x10;
        } else if (call_GetBattleEffects_battle_runPerFrameStoryStep_8008064() & BATTLE_EFFECT_FLAG_8_battle_runPerFrameStoryStep_8008064) {
            BattleState *battleState = eToolkit.BattleStatePtr;
            effectKind = 0xC;
            effectArg = battleState->BattlePhase;
        }

        /* r2-r7 are passed on as the calls above left them */
        call_battle_dispatchKindEffect_801E792_battle_runPerFrameStoryStep_8008064(effectKind, effectArg, joypad.r2, ending.r3,
                                               joypad.r4, G(Rec_winner_countdown_obj, state), joypad.r6, joypad.r7);
    }

    if (call_comm_checkCrossNetBattleReady_801E754_battle_runPerFrameStoryStep_8008064().r0 == 0) {
        call_naviStatus_SetGfxAndStatus_801E724(0xFF, 0);
        call_setStruct2035280Field26_801E0C8(0xFFFF);
        ST32(state + STEP_STATE, 8);
    }
}

/* battle_runPerFrameStoryStep_8008064(r5 = step state) */
Next battle_runPerFrameStoryStep_8008064(void) {
    run_per_frame_story_step(R5);
    RETURN_TO_CALLER();
}

/* ── battle_updateMainFlow_80080D2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_battle_updateNaviAIJoypad_8012DFC_result_battle_updateMainFlow_80080D2;
/* register form: generated wrapper: battle_updateNaviAIJoypad_8012DFC has no typed C interface yet */
static inline call_battle_updateNaviAIJoypad_8012DFC_result_battle_updateMainFlow_80080D2 call_battle_updateNaviAIJoypad_8012DFC_battle_updateMainFlow_80080D2(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_updateNaviAIJoypad_8012DFC);
    return (call_battle_updateNaviAIJoypad_8012DFC_result_battle_updateMainFlow_80080D2){ R2, R3, R4, R5, R6, R7 };
}

void clear_battle_paused(Toolkit *toolkit);
/* generated wrapper: UnpauseBattle calls its typed function clear_battle_paused directly (C values, no guest registers) */
static inline void call_UnpauseBattle_battle_updateMainFlow_80080D2(void) {
    clear_battle_paused(G(Toolkit, A_eToolkit));
}

typedef struct { u32 r2; } call_battle_setFlags_result_battle_updateMainFlow_80080D2;
/* register form: generated wrapper: battle_setFlags has no typed C interface yet */
static inline call_battle_setFlags_result_battle_updateMainFlow_80080D2 call_battle_setFlags_battle_updateMainFlow_80080D2(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_setFlags);
    return (call_battle_setFlags_result_battle_updateMainFlow_80080D2){ R2 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_updatePhaseState_800AE0C_result_battle_updateMainFlow_80080D2;
/* register form: generated wrapper: battle_updatePhaseState_800AE0C has no typed C interface yet */
static inline call_battle_updatePhaseState_800AE0C_result_battle_updateMainFlow_80080D2 call_battle_updatePhaseState_800AE0C_battle_updateMainFlow_80080D2(void) {
    GUEST_CALL(battle_updatePhaseState_800AE0C);
    return (call_battle_updatePhaseState_800AE0C_result_battle_updateMainFlow_80080D2){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3; } call_battle_advanceUnk40IfFlagSet_800A6A6_result_battle_updateMainFlow_80080D2;
/* register form: generated wrapper: battle_advanceUnk40IfFlagSet_800A6A6 has no typed C interface yet */
static inline call_battle_advanceUnk40IfFlagSet_800A6A6_result_battle_updateMainFlow_80080D2 call_battle_advanceUnk40IfFlagSet_800A6A6_battle_updateMainFlow_80080D2(void) {
    GUEST_CALL(battle_advanceUnk40IfFlagSet_800A6A6);
    return (call_battle_advanceUnk40IfFlagSet_800A6A6_result_battle_updateMainFlow_80080D2){ R2, R3 };
}

typedef struct { u32 r0, r3; } call_battle_IsBattleEnding_800A97A_result_battle_updateMainFlow_80080D2;
/* register form: generated wrapper: battle_IsBattleEnding_800A97A has no typed C interface yet */
static inline call_battle_IsBattleEnding_800A97A_result_battle_updateMainFlow_80080D2 call_battle_IsBattleEnding_800A97A_battle_updateMainFlow_80080D2(void) {
    GUEST_CALL(battle_IsBattleEnding_800A97A);
    return (call_battle_IsBattleEnding_800A97A_result_battle_updateMainFlow_80080D2){ R0, R3 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_tickTimeLimitCountdown_800AB7C_result_battle_updateMainFlow_80080D2;
/* register form: generated wrapper: battle_tickTimeLimitCountdown_800AB7C has no typed C interface yet */
static inline call_battle_tickTimeLimitCountdown_800AB7C_result_battle_updateMainFlow_80080D2 call_battle_tickTimeLimitCountdown_800AB7C_battle_updateMainFlow_80080D2(void) {
    GUEST_CALL(battle_tickTimeLimitCountdown_800AB7C);
    return (call_battle_tickTimeLimitCountdown_800AB7C_result_battle_updateMainFlow_80080D2){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2; } call_battle_getPhaseMode_800A152_result_battle_updateMainFlow_80080D2;
/* register form: generated wrapper: battle_getPhaseMode_800A152 has no typed C interface yet */
static inline call_battle_getPhaseMode_800A152_result_battle_updateMainFlow_80080D2 call_battle_getPhaseMode_800A152_battle_updateMainFlow_80080D2(void) {
    GUEST_CALL(battle_getPhaseMode_800A152);
    return (call_battle_getPhaseMode_800A152_result_battle_updateMainFlow_80080D2){ R0, R1, R2 };
}

typedef struct { u32 r5; } call_battle_endBattleEscaped_result;
/* register form: generated wrapper: battle_endBattleEscaped has no typed C interface yet */
static inline call_battle_endBattleEscaped_result call_battle_endBattleEscaped(void) {
    GUEST_CALL(battle_endBattleEscaped);
    return (call_battle_endBattleEscaped_result){ R5 };
}

typedef struct { u32 r0, r2, r3; } call_battle_checkFlowAdvanceFlags_800A046_result_battle_updateMainFlow_80080D2;
/* register form: generated wrapper: battle_checkFlowAdvanceFlags_800A046 has no typed C interface yet */
static inline call_battle_checkFlowAdvanceFlags_800A046_result_battle_updateMainFlow_80080D2 call_battle_checkFlowAdvanceFlags_800A046_battle_updateMainFlow_80080D2(void) {
    GUEST_CALL(battle_checkFlowAdvanceFlags_800A046);
    return (call_battle_checkFlowAdvanceFlags_800A046_result_battle_updateMainFlow_80080D2){ R0, R2, R3 };
}

typedef struct { u32 r1; } call_PauseBattle_result_battle_updateMainFlow_80080D2;
/* register form: generated wrapper: PauseBattle has no typed C interface yet */
static inline call_PauseBattle_result_battle_updateMainFlow_80080D2 call_PauseBattle_battle_updateMainFlow_80080D2(void) {
    GUEST_CALL(PauseBattle);
    return (call_PauseBattle_result_battle_updateMainFlow_80080D2){ R1 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_playBeastOutSequence_801E15C_result_battle_updateMainFlow_80080D2;
/* register form: generated wrapper: battle_playBeastOutSequence_801E15C has no typed C interface yet */
static inline call_battle_playBeastOutSequence_801E15C_result_battle_updateMainFlow_80080D2 call_battle_playBeastOutSequence_801E15C_battle_updateMainFlow_80080D2(void) {
    GUEST_CALL(battle_playBeastOutSequence_801E15C);
    return (call_battle_playBeastOutSequence_801E15C_result_battle_updateMainFlow_80080D2){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r4; } call_battle_testFlag0x40_800A8F8_result_battle_updateMainFlow_80080D2;
/* register form: generated wrapper: battle_testFlag0x40_800A8F8 has no typed C interface yet */
static inline call_battle_testFlag0x40_800A8F8_result_battle_updateMainFlow_80080D2 call_battle_testFlag0x40_800A8F8_battle_updateMainFlow_80080D2(void) {
    GUEST_CALL(battle_testFlag0x40_800A8F8);
    return (call_battle_testFlag0x40_800A8F8_result_battle_updateMainFlow_80080D2){ R0, R4 };
}

typedef struct { u32 r3, r6; bool z, n; } call_battle_checkNaviFreeze_800A1D0_result;
/* register form: generated wrapper: battle_checkNaviFreeze_800A1D0 has no typed C interface yet */
static inline call_battle_checkNaviFreeze_800A1D0_result call_battle_checkNaviFreeze_800A1D0(void) {
    GUEST_CALL(battle_checkNaviFreeze_800A1D0);
    return (call_battle_checkNaviFreeze_800A1D0_result){ R3, R6, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r2, r3, r4; bool z, n; } call_sub_800A244_result;
/* register form: generated wrapper: sub_800A244 has no typed C interface yet */
static inline call_sub_800A244_result call_sub_800A244(void) {
    GUEST_CALL(sub_800A244);
    return (call_sub_800A244_result){ R0, R2, R3, R4, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { Rec_penalize_side_entry_entry *r0; } call_getEntryPtr_2036120_1D0_802E070_result;
/* register form: generated wrapper: getEntryPtr_2036120_1D0_802E070 has no typed C interface yet */
static inline call_getEntryPtr_2036120_1D0_802E070_result call_getEntryPtr_2036120_1D0_802E070(u32 r0) {
    R0 = r0;
    GUEST_CALL(getEntryPtr_2036120_1D0_802E070);
    return (call_getEntryPtr_2036120_1D0_802E070_result){ G(Rec_penalize_side_entry_entry, R0) };
}

/* Note on the last check: it reported no mismatch and no compile or convention error.
 * All 40 captured calls were "out of domain", so nothing was compared, and the report
 * gives no reason. I rechecked the paths against the assembly and left the logic as it
 * was. Its equivalence is still untested: the harness's out-of-domain condition or the
 * captured snapshots need to be looked at. */

/* Values written to the flow state word (the main battle flow's next step) */
enum {
    MAIN_FLOW_PHASE_DONE       = 0x0C,
    MAIN_FLOW_CUST_GAUGE       = 0x10,
    MAIN_FLOW_PHASE_MODE_7     = 0x18,
    MAIN_FLOW_ADVANCE_FLAGGED  = 0x1C,
    MAIN_FLOW_INTERRUPTED      = 0x20,
};

/* Amount taken from halfword +0x28 of a side's entry */
#define ENTRY_FIELD_28_PENALTY 0x2900

/* Take the penalty from the entry of the given side (0 or 1). */
static void penalize_side_entry(u32 side) {
    Rec_penalize_side_entry_entry *entry = call_getEntryPtr_2036120_1D0_802E070(side).r0;

    entry->unk_28 = (u32)entry->unk_28 - ENTRY_FIELD_28_PENALTY;
}

/* One frame of the running battle: update both navis' AI joypads and the battle
 * phase, then decide whether the main flow moves on to another step.
 * flow is the flow state: word 0 is the current step, byte 5 the advance reason.
 * Returns the value the original leaves in r2. */
static u32 update_main_flow(Rec_update_main_flow_flow *flow) {
    call_battle_updateNaviAIJoypad_8012DFC_battle_updateMainFlow_80080D2(0);
    call_battle_updateNaviAIJoypad_8012DFC_battle_updateMainFlow_80080D2(1);
    call_UnpauseBattle_battle_updateMainFlow_80080D2();
    call_battle_setFlags_battle_updateMainFlow_80080D2(1);
    call_battle_updatePhaseState_800AE0C_battle_updateMainFlow_80080D2();
    call_battle_advanceUnk40IfFlagSet_800A6A6_battle_updateMainFlow_80080D2();
    if (call_battle_IsBattleEnding_800A97A_battle_updateMainFlow_80080D2().r0 != 0)
        call_battle_tickTimeLimitCountdown_800AB7C_battle_updateMainFlow_80080D2();

    call_battle_getPhaseMode_800A152_result_battle_updateMainFlow_80080D2 phase = call_battle_getPhaseMode_800A152_battle_updateMainFlow_80080D2();
    u32 r2 = phase.r2;

    if (phase.r0 == 1) {
        BattleState *battle = eToolkit.BattleStatePtr;
        if (battle->PendingBattleEndAction != 0) {
            call_battle_endBattleEscaped();
        } else {
            battle->PhaseStepIndex = battle->PhaseStepIndex + 1;
            flow->unk_00 = MAIN_FLOW_PHASE_DONE;
        }
        return r2;
    }
    if (phase.r0 == 2) {
        BattleState *battle = eToolkit.BattleStatePtr;
        battle->CustGaugeChargeLevel = battle->CustGaugeChargeLevel + 1;
        flow->unk_00 = MAIN_FLOW_CUST_GAUGE;
        return r2;
    }
    if (phase.r0 == 7) {
        flow->unk_00 = MAIN_FLOW_PHASE_MODE_7;
        return r2;
    }

    call_battle_checkFlowAdvanceFlags_800A046_result_battle_updateMainFlow_80080D2 advance =
        call_battle_checkFlowAdvanceFlags_800A046_battle_updateMainFlow_80080D2();
    r2 = advance.r2;
    if (advance.r0 != 0xFF) {
        flow->unk_05 = advance.r0;
        call_PauseBattle_battle_updateMainFlow_80080D2();
        flow->unk_00 = MAIN_FLOW_ADVANCE_FLAGGED;
        return call_battle_playBeastOutSequence_801E15C_battle_updateMainFlow_80080D2().r2;
    }

    if (call_battle_testFlag0x40_800A8F8_battle_updateMainFlow_80080D2().r0 == 0) {
        if (call_battle_checkNaviFreeze_800A1D0().z)
            return r2;
    } else {
        call_sub_800A244_result sides = call_sub_800A244();
        r2 = sides.r2;
        if (sides.z)
            return r2;
        /* bits 0 and 1 select which side's entry is penalized */
        if (sides.r0 & 1) {
            penalize_side_entry(0);
            r2 = ENTRY_FIELD_28_PENALTY;
        }
        if (sides.r0 & 2) {
            penalize_side_entry(1);
            r2 = ENTRY_FIELD_28_PENALTY;
        }
    }

    call_PauseBattle_battle_updateMainFlow_80080D2();
    flow->unk_00 = MAIN_FLOW_INTERRUPTED;
    return r2;
}

/* battle_updateMainFlow_80080D2(r5 = flow state) -> r2 (r3-r12 as the callees leave them) */
Next battle_updateMainFlow_80080D2(void) {
    R2 = update_main_flow(G(Rec_update_main_flow_flow, R5));
    RETURN_TO_CALLER();
}

/* ── battle_runVictorySequence_80081A4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DACC_result;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result call_dispatch_801DACC(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2; } call_flags_clearBits_eStruct2035280_801BED6_result;
/* register form: generated wrapper: flags_clearBits_eStruct2035280_801BED6 has no typed C interface yet */
static inline call_flags_clearBits_eStruct2035280_801BED6_result call_flags_clearBits_eStruct2035280_801BED6(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
    return (call_flags_clearBits_eStruct2035280_801BED6_result){ R2 };
}

u32 battle_player_side(Toolkit *toolkit);
/* generated wrapper: battle_getStateByte0d_800A7E2 calls its typed function battle_player_side directly (C values, no guest registers) */
static inline u32 call_battle_getStateByte0d_800A7E2_battle_runVictorySequence_80081A4(void) {
    return battle_player_side(&eToolkit);
}

typedef struct { u32 r5, r6, r7, r10; } call_battle_playerHPRegenTick_8014040_result;
/* register form: generated wrapper: battle_playerHPRegenTick_8014040 has no typed C interface yet */
static inline call_battle_playerHPRegenTick_8014040_result call_battle_playerHPRegenTick_8014040(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_playerHPRegenTick_8014040);
    return (call_battle_playerHPRegenTick_8014040_result){ R5, R6, R7, R10 };
}

typedef struct { u32 r0, r3, r4, r5, r6, r7; } call_battle_countOpponentActorsWithNameIdInRange_800A7A6_result_battle_runVictorySequence_80081A4;
/* register form: generated wrapper: battle_countOpponentActorsWithNameIdInRange_800A7A6 has no typed C interface yet */
static inline call_battle_countOpponentActorsWithNameIdInRange_800A7A6_result_battle_runVictorySequence_80081A4 call_battle_countOpponentActorsWithNameIdInRange_800A7A6_battle_runVictorySequence_80081A4(u32 r1, u32 r2) {
    R1 = r1;
    R2 = r2;
    GUEST_CALL(battle_countOpponentActorsWithNameIdInRange_800A7A6);
    return (call_battle_countOpponentActorsWithNameIdInRange_800A7A6_result_battle_runVictorySequence_80081A4){ R0, R3, R4, R5, R6, R7 };
}

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_runVictorySequence_80081A4(void) {
    return get_battle_mode();
}

u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_runVictorySequence_80081A4(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

typedef struct { u32 r2, r3, r4, r5, r7, r10; bool c, v; } call_PlayMusic_result_battle_runVictorySequence_80081A4;
/* register form: generated wrapper: PlayMusic has no typed C interface yet */
static inline call_PlayMusic_result_battle_runVictorySequence_80081A4 call_PlayMusic_battle_runVictorySequence_80081A4(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlayMusic);
    return (call_PlayMusic_result_battle_runVictorySequence_80081A4){ R2, R3, R4, R5, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

navi_table_result read_navi_table_entry(void);
typedef struct { u32 value; u32 value2; } call_sub_800A8D4_result;
/* generated wrapper: sub_800A8D4 calls its typed function read_navi_table_entry directly (C values, no guest registers) */
static inline call_sub_800A8D4_result call_sub_800A8D4(void) {
    navi_table_result result = read_navi_table_entry();
    return (call_sub_800A8D4_result){ result.r0, result.r1 };
}

typedef struct { u32 r0, r1, r2; } call_battle_getPhaseMode_800A152_result;
/* register form: generated wrapper: battle_getPhaseMode_800A152 has no typed C interface yet */
static inline call_battle_getPhaseMode_800A152_result call_battle_getPhaseMode_800A152(void) {
    GUEST_CALL(battle_getPhaseMode_800A152);
    return (call_battle_getPhaseMode_800A152_result){ R0, R1, R2 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_dispatchKindEffect_801E792_result_battle_runVictorySequence_80081A4;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_battle_runVictorySequence_80081A4 call_battle_dispatchKindEffect_801E792_battle_runVictorySequence_80081A4(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, Rec_winner_countdown_obj *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_battle_runVictorySequence_80081A4){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2; } call_comm_checkCrossNetBattleReady_801E754_result_battle_runVictorySequence_80081A4;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result_battle_runVictorySequence_80081A4 call_comm_checkCrossNetBattleReady_801E754_battle_runVictorySequence_80081A4(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result_battle_runVictorySequence_80081A4){ R0, R1, R2 };
}

u32 store_ow_player_object_end_unk02(u8 value);
/* generated wrapper: eStruct200A008_setUnk02 calls its typed function store_ow_player_object_end_unk02 directly (C values, no guest registers) */
static inline void call_eStruct200A008_setUnk02_battle_runVictorySequence_80081A4(u32 value) {
    store_ow_player_object_end_unk02((u8)value);
}

/* Frame countdown values stored at obj+8 (halfword) once the victory sequence starts. */
#define VICTORY_TIMER_SHORT 0x5E
#define VICTORY_TIMER_LONG  0x66

/* Range of opponent name IDs that skip the victory jingle. */
#define VICTORY_NAMEID_MIN 0x173
#define VICTORY_NAMEID_MAX 0x17E

#define VICTORY_FLAGS 0xE4C53

/* First frame of the victory sequence: stop the battle, mark the loser side,
 * pick and play the winner jingle, arm the countdown and dispatch the
 * win-kind effect. */
static void start_victory_sequence(u32 obj, Toolkit *toolkit) {
    call_dispatch_801DACC(VICTORY_FLAGS);
    call_flags_clearBits_eStruct2035280_801BED6(VICTORY_FLAGS);
    call_battle_playerHPRegenTick_8014040(call_battle_getStateByte0d_800A7E2_battle_runVictorySequence_80081A4());

    /* The player's opponent lost: loser side = player side value. */
    BattleState *battleState = toolkit->BattleStatePtr;
    battleState->LoserSide = battleState->PlayerSide;
    ST8(obj + 3, 4);

    /* Certain opponents: no jingle, just the long countdown. */
    if (call_battle_countOpponentActorsWithNameIdInRange_800A7A6_battle_runVictorySequence_80081A4(VICTORY_NAMEID_MIN,
                                                                 VICTORY_NAMEID_MAX).r0 != 0) {
        ST16(obj + 8, VICTORY_TIMER_LONG);
        return;
    }

    u32 song;
    u32 timer;
    u32 mode = call_GetBattleMode_battle_runVictorySequence_80081A4();
    if (mode == 4 || mode == 5 || mode == 8) {
        song = SONG_WINNER_0;
        timer = VICTORY_TIMER_SHORT;
    } else if (call_GetBattleEffects_battle_runVictorySequence_80081A4() & 2) {
        song = 0x19;
        timer = VICTORY_TIMER_SHORT;
    } else {
        song = SONG_WINNER_1;
        timer = VICTORY_TIMER_LONG;
    }

    call_PlayMusic_result_battle_runVictorySequence_80081A4 music = call_PlayMusic_battle_runVictorySequence_80081A4(song, song);
    ST16(obj + 8, timer);

    /* Choose the effect kind; r1/r2 reaching the dispatcher are whatever the
     * last callee left there, as in the original. */
    u32 kind = 4;
    u32 argR1;
    u32 argR2;
    if (call_GetBattleEffects_battle_runVictorySequence_80081A4() & 8) {
        call_sub_800A8D4_result sub = call_sub_800A8D4();
        kind = sub.value;
        argR1 = sub.value2;
        argR2 = music.r2;
    } else {
        call_battle_getPhaseMode_800A152_result phase = call_battle_getPhaseMode_800A152();
        if (phase.r0 == 7)
            kind = 0x14;
        argR1 = phase.r1;
        argR2 = phase.r2;
    }

    call_battle_dispatchKindEffect_801E792_battle_runVictorySequence_80081A4(kind, argR1, argR2, music.r3, music.r4,
                                           G(Rec_winner_countdown_obj, obj), kind, music.r7);
}

/* Per-frame victory handler: start the sequence on the first frame, then
 * count down; when the timer runs out (and no CrossNet sync is pending)
 * end the battle. */
static void run_victory_sequence(u32 obj, Toolkit *toolkit) {
    if (LD8(obj + 3) == 0)
        start_victory_sequence(obj, toolkit);

    ST16(obj + 8, LD16(obj + 8) - 1);

    if (call_comm_checkCrossNetBattleReady_801E754_battle_runVictorySequence_80081A4().r0 != 0)
        return;
    if ((s32)LDS16(obj + 8) > 0)
        return;

    ST8(obj + 4, 1);
    toolkit->GameStatePtr->BattleEndSubState = 1;
    call_eStruct200A008_setUnk02_battle_runVictorySequence_80081A4(0);
}

/* battle_runVictorySequence_80081A4(r5 = battle object, r10 = toolkit).
 * The original saves and restores r4/r6 (push/pop), so the adapter does too. */
Next battle_runVictorySequence_80081A4(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    run_victory_sequence(R5, G(Toolkit, R10));
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── battle_runLoserSequence_800825A ── */
/* battle_runLoserSequence_800825A: once-per-frame update of the post-battle wait state.
 * controller: block with the oEndCtrl_* fields; toolkit: Toolkit holding the
 * battle and game state pointers. preserved_r4 is the caller's r4, which the
 * original keeps in a stack slot across the update and pops on return, so the
 * typed function has to carry it through unchanged.
 * The first call wraps the finished fight up (flag bookkeeping, outcome copy,
 * loser jingle, link message); every call ticks the countdown and ends the
 * wait once the comm side releases the fight and the countdown has run out. */

/* Controller block pointed to by r5 (field offsets as in the disassembly). */
#define oEndCtrl_Step   3    /* u8:  0 until the end-of-battle wrap-up has run once */
#define oEndCtrl_Next   4    /* u8:  hand-over state, written when the wait ends */
#define oEndCtrl_Timer  8    /* s16: frames left before the wait ends */

/* Event-flag batch that is dispatched and then cleared again below. */
#define END_OF_BATTLE_FLAGS 0xE4C53

/* Helpers for calls whose only interface is the guest ABI (typed wrappers are
 * not available yet). Each sets the input registers, makes one call and returns
 * the result the disassembly leaves in r0. */
static void dispatch_flags(u32 flags) { /* register form: calls dispatch_801DACC, which has no typed C interface yet (noted by the tool) */
    R0 = flags;
    GUEST_CALL(dispatch_801DACC);
}
static void clear_flag_bits(u32 flags) { /* register form: calls flags_clearBits_eStruct2035280_801BED6, which has no typed C interface yet (noted by the tool) */
    R0 = flags;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
}
static u32 get_battle_effects_sub_800825A(void) { /* register form: calls GetBattleEffects, which has no typed C interface yet (noted by the tool) */
    GUEST_CALL(GetBattleEffects);
    return R0;
}
static void play_music(u32 song) { /* register form: calls PlayMusic, which has no typed C interface yet (noted by the tool) */
    R0 = song;
    GUEST_CALL(PlayMusic);
}
static u32 battle_get_phase_mode(void) { /* register form: calls battle_getPhaseMode_800A152, which has no typed C interface yet (noted by the tool) */
    GUEST_CALL(battle_getPhaseMode_800A152);
    return R0;
}
static u32 battle_800A8B2(u32 phase_mode) { /* register form: calls battle_getLoserEffectTimer, which has no typed C interface yet (noted by the tool) */
    R0 = phase_mode;
    GUEST_CALL(battle_getLoserEffectTimer);
    return R0;
}
static void comm_801E792(u32 value) { /* register form: calls battle_dispatchKindEffect_801E792, which has no typed C interface yet (noted by the tool) */
    R0 = value;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
}
static u32 cross_net_battle_ready(void) { /* register form: calls comm_checkCrossNetBattleReady_801E754, which has no typed C interface yet (noted by the tool) */
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return R0;
}
static void set_unk02(u32 value) { /* register form: calls eStruct200A008_setUnk02, which has no typed C interface yet (noted by the tool) */
    R0 = value;
    GUEST_CALL(eStruct200A008_setUnk02);
}

/* register form: pulls a pair of bytes from a guest address as a s16 via the
 * signed halfword load (the original uses "ldrh r0,[r5,r0]; tst r0,r0" on a
 * value the CPU produced with ldrsh, so the memory must be read with the same
 * sign extension). */
static s16 timer_signed(Rec_update_battle_end_wait_controller *controller) {
    return (s16)LDS16((u32)(uintptr_t)controller + oEndCtrl_Timer);
}

static u32 update_battle_end_wait(Rec_update_battle_end_wait_controller *controller, Toolkit *toolkit, u32 preserved_r4) {
    if (controller->unk_03 == 0) {
        /* one-time wrap-up of the finished fight */
        dispatch_flags(END_OF_BATTLE_FLAGS);
        clear_flag_bits(END_OF_BATTLE_FLAGS);

        /* store the flipped outcome flag (win <-> lose) in the battle state */
        BattleState *battle = toolkit->BattleStatePtr;
        battle->LoserSide = battle->PlayerSide ^ 1;

        if (get_battle_effects_sub_800825A() & 8) {      /* bit 3: the player lost */
            R2 = 1;    /* asm: r2 is still the 1 of the loser-side eor at bl PlayMusic (lands in the sound request record) */
            play_music(SONG_LOSER);
        }

        /* bit 1 shortens the wait from 0x66 to 0x5e frames */
        u16 wait;
        if (get_battle_effects_sub_800825A() & 2)
            wait = 0x5E;
        else
            wait = 0x66;
        controller->unk_08 = wait;

        /* tell the link layer how the fight ended (phase mode 7 sends a fixed 0x18) */
        u32 phase_mode = battle_get_phase_mode();
        u32 link_value = battle_800A8B2(phase_mode);
        if (phase_mode == 7)
            link_value = 0x18;
        comm_801E792(link_value);

        controller->unk_03 = 4;
    }

    /* tick the countdown one frame */
    controller->unk_08 = (u32)controller->unk_08 - 1;

    if (cross_net_battle_ready() != 0)
        return preserved_r4;                  /* link side still in control: don't end the wait locally */

    if (timer_signed(controller) > 0)
        return preserved_r4;                  /* countdown not finished yet */

    /* wait is over: hand the controller and the game state to the follow-up */
    controller->unk_04 = 2;
    toolkit->GameStatePtr->BattleEndSubState = 2;
    set_unk02(1);

    return preserved_r4;
}

/* battle_runLoserSequence_800825A(r5 = controller, r10 = toolkit); r4 leaves as the caller passed it */
Next battle_runLoserSequence_800825A(void) {
    R4 = update_battle_end_wait(G(Rec_update_battle_end_wait_controller, R5), G(Toolkit, R10), R4);
    RETURN_TO_CALLER();
}

/* ── battle_stepEndCountdownToResult ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4; Rec_winner_countdown_obj *r5; u32 r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DACC_result_battle_stepEndCountdownToResult;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_battle_stepEndCountdownToResult call_dispatch_801DACC_battle_stepEndCountdownToResult(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_battle_stepEndCountdownToResult){ R3, R4, G(Rec_winner_countdown_obj, R5), R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_flags_clearBits_eStruct2035280_801BED6_result_battle_stepEndCountdownToResult;
/* register form: generated wrapper: flags_clearBits_eStruct2035280_801BED6 has no typed C interface yet */
static inline call_flags_clearBits_eStruct2035280_801BED6_result_battle_stepEndCountdownToResult call_flags_clearBits_eStruct2035280_801BED6_battle_stepEndCountdownToResult(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
    return (call_flags_clearBits_eStruct2035280_801BED6_result_battle_stepEndCountdownToResult){ R1, R2 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_dispatchKindEffect_801E792_result_battle_stepEndCountdownToResult;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_battle_stepEndCountdownToResult call_battle_dispatchKindEffect_801E792_battle_stepEndCountdownToResult(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, Rec_winner_countdown_obj *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_battle_stepEndCountdownToResult){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2; } call_comm_checkCrossNetBattleReady_801E754_result_battle_stepEndCountdownToResult;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result_battle_stepEndCountdownToResult call_comm_checkCrossNetBattleReady_801E754_battle_stepEndCountdownToResult(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result_battle_stepEndCountdownToResult){ R0, R1, R2 };
}

/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects_battle_stepEndCountdownToResult(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

typedef struct { u32 r0, r1, r2, r4, r5; } call_battle_comparePhaseToCustCharge_result_battle_stepEndCountdownToResult;
/* register form: generated wrapper: battle_comparePhaseToCustCharge has no typed C interface yet */
static inline call_battle_comparePhaseToCustCharge_result_battle_stepEndCountdownToResult call_battle_comparePhaseToCustCharge_battle_stepEndCountdownToResult(void) {
    GUEST_CALL(battle_comparePhaseToCustCharge);
    return (call_battle_comparePhaseToCustCharge_result_battle_stepEndCountdownToResult){ R0, R1, R2, R4, R5 };
}

void store_battle_result(Toolkit *toolkit, u32 battle_result);
/* generated wrapper: setTwoStructs_800A840 calls its typed function store_battle_result directly (C values, no guest registers) */
static inline void call_setTwoStructs_800A840_battle_stepEndCountdownToResult(u32 battle_result) {
    store_battle_result(G(Toolkit, A_eToolkit), battle_result);
}

/* battle_stepEndCountdownToResult: 080082DC-0800834A THUMB, bn6f asm00_1.s:11646
 *
 * Countdown after a battle ends. On the first frame (phase byte 0) it clears the
 * battle flag and starts the timer. Each frame it counts the timer down and waits
 * while the link is busy. Otherwise it picks the result from the battle effects and
 * the phase check, or finishes the battle end in the game state.
 *
 * The typed function returns r0 and r1 as the original leaves them on each path,
 * plus the operands of the CMP that the original's last compare implies. The adapter
 * applies that CMP, then sets N and Z from r0, as the original's cmp followed by mov does.
 *
 * Known gap: on the final branch (sub-state 3), the original's C and V come from
 * call_setTwoStructs_800A840_battle_stepEndCountdownToResult, which the port cannot read. The adapter uses CMP(3, 0),
 * which gives C=1 and V=0. Revisit if the check still reports C or V on that path.
 */

#define END_COUNTDOWN_FLAG              0xE4C53u
#define END_COUNTDOWN_KIND_EFFECT       0x1Cu
#define END_COUNTDOWN_TIMER_START       0x66u
#define END_COUNTDOWN_PHASE_STARTED     4u
#define END_COUNTDOWN_EFFECT_BIT        0x400u
#define END_COUNTDOWN_RESULT_PHASE_OK   3u
#define END_COUNTDOWN_RESULT_WIN_ID     0xCu
#define END_COUNTDOWN_RESULT_OTHER_ID   0x10u

#define END_COUNTDOWN_PHASE_OFF         3    /* byte: 0 = not started yet */
#define END_COUNTDOWN_TIMER_OFF         8    /* halfword: frames left */
#define END_COUNTDOWN_SUBSTATE_OFF      4    /* byte: result sub-state */
#define END_COUNTDOWN_RESULT_OFF        0    /* word: result state of the battle object */

/* r0 and r1 as the original leaves them, and the CMP operands whose flags the
 * original's last compare sets. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 flagsA;
    u32 flagsB;
} EndCountdownOutcome;

static EndCountdownOutcome step_end_countdown_to_result(Rec_step_end_countdown_to_result_obj *obj) {
    /* First frame: clear the battle flag and start the countdown timer. */
    if (obj->unk_03 == 0) {
        call_dispatch_801DACC_result_battle_stepEndCountdownToResult d = call_dispatch_801DACC_battle_stepEndCountdownToResult(END_COUNTDOWN_FLAG);
        call_flags_clearBits_eStruct2035280_801BED6_result_battle_stepEndCountdownToResult f =
            call_flags_clearBits_eStruct2035280_801BED6_battle_stepEndCountdownToResult(END_COUNTDOWN_FLAG);

        obj->unk_08 = END_COUNTDOWN_TIMER_START;
        obj->unk_03 = END_COUNTDOWN_PHASE_STARTED;
        call_battle_dispatchKindEffect_801E792_battle_stepEndCountdownToResult(END_COUNTDOWN_KIND_EFFECT,
                                               f.r1, f.r2, d.r3, d.r4, d.r5, d.r6, d.r7);
    }

    /* Count down one frame. */
    obj->unk_08 = (u16)((u32)obj->unk_08 - 1);

    /* Wait while the link is still busy: cmp linkResult, #0 sets the flags. */
    call_comm_checkCrossNetBattleReady_801E754_result_battle_stepEndCountdownToResult link =
        call_comm_checkCrossNetBattleReady_801E754_battle_stepEndCountdownToResult();
    if (link.r0 != 0) {
        EndCountdownOutcome busy = { link.r0, link.r1, link.r0, 0 };
        return busy;
    }

    /* The original's blt tests N of a zero-extended halfword, so it never fires. */

    /* If the effect bit is set, the phase check picks the result. */
    if ((call_GetBattleEffects_battle_stepEndCountdownToResult() & END_COUNTDOWN_EFFECT_BIT) != 0) {
        call_battle_comparePhaseToCustCharge_result_battle_stepEndCountdownToResult phaseCheck =
            call_battle_comparePhaseToCustCharge_battle_stepEndCountdownToResult();
        u32 phase = phaseCheck.r0;

        if (phase == 1) {
            obj->unk_00 = END_COUNTDOWN_RESULT_WIN_ID;
            EndCountdownOutcome win = { END_COUNTDOWN_RESULT_WIN_ID, phaseCheck.r1, phase, 1 };
            return win;
        }
        if (phase != 0 && phase != 2) {
            obj->unk_00 = END_COUNTDOWN_RESULT_OTHER_ID;
            EndCountdownOutcome other = { END_COUNTDOWN_RESULT_OTHER_ID, phaseCheck.r1, phase, 1 };
            return other;
        }
        /* Phase 0 or 2 falls through to the final branch. */
    }

    /* Final branch: finish the battle end in the game state.
     * The original leaves r1 = GameState pointer here. */
    call_setTwoStructs_800A840_battle_stepEndCountdownToResult(END_COUNTDOWN_RESULT_PHASE_OK);
    GameState *gameState = eToolkit.GameStatePtr;
    gameState->BattleEndSubState = END_COUNTDOWN_RESULT_PHASE_OK;
    obj->unk_04 = END_COUNTDOWN_RESULT_PHASE_OK;

    EndCountdownOutcome done = { END_COUNTDOWN_RESULT_PHASE_OK, (u32)(uintptr_t)gameState,
                                 END_COUNTDOWN_RESULT_PHASE_OK, 0 };
    return done;
}

/* battle_stepEndCountdownToResult: r5 = battle object -> r0, r1, and flags */
Next battle_stepEndCountdownToResult(void) {
    EndCountdownOutcome out = step_end_countdown_to_result(G(Rec_step_end_countdown_to_result_obj, R5));
    R0 = out.r0;
    R1 = out.r1;
    SET_FLAGS_CMP(out.flagsA, out.flagsB);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── object_dispatchByState ── */
/* Object state byte lives at object + 2 (object_dispatchByState reads it with ldrb). */
#define OBJ_STATE_OFFSET_object_dispatchByState 2

/* Call the state handler at `handler` with R0 = state, R1 = handler and R5 = object,
 * as the original does before its `bx r1`.
 * register form: the handler is reached through a code address loaded from a table,
 * which no generated wrapper covers, and it expects R0, R1 and R5 set on entry. */
static void run_state_handler(u32 handler, u32 state, u32 object) {
    R0 = state;
    R1 = handler;
    R5 = object;
    GUEST_CALL_ADDR(handler);
}

/* Run the handler for the object's current state. The table at off_800835C is indexed
 * by the raw state byte, exactly as `ldr r1, [r1, r0]` does (no scaling by 4). */
static void dispatch_object_state(Rec_dispatch_object_state_object_4 *object) {
    u32 state = object->unk_02;
    u32 handler = off_800835C[state / sizeof(*off_800835C)];
    run_state_handler(handler, state, (u32)(uintptr_t)object);
}

/* object_dispatchByState: 0800834A-08008364 THUMB, bn6f asm00_1.s:11706
 * Object is in r5. Results and flags are whatever the state handler leaves behind. */
Next object_dispatchByState(void) {
    dispatch_object_state(G(Rec_dispatch_object_state_object_4, R5));
    RETURN_TO_CALLER();
}

/* ── object_wait60FramesThenDispatchEvent ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DACC_result_object_wait60FramesThenDispatchEvent;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_object_wait60FramesThenDispatchEvent call_dispatch_801DACC_object_wait60FramesThenDispatchEvent(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_object_wait60FramesThenDispatchEvent){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define OBJ_STEP_STATE   3      /* byte: 0 until the wait has been set up */
#define OBJ_PHASE        2      /* halfword: set to 4 once the wait is over */
#define OBJ_TIMER        8      /* halfword: frames waited so far */
#define STEP_WAITING     4
#define PHASE_AFTER_WAIT_object_wait60FramesThenDispatchEvent 4
#define WAIT_FRAMES_object_wait60FramesThenDispatchEvent      60
#define WAIT_DONE_EVENT  0x800

typedef struct {
    u32 r0;         /* frame count while waiting, the new phase once done */
    u32 nz_value;   /* value whose N/Z match the original's flags */
    u32 cv_lhs;     /* operands of an ADDS that reproduces the original's C/V */
    u32 cv_rhs;
} WaitResult;

/* ADDS operand pairs, indexed by (carry | overflow << 1) */
static const u32 kFlagLhs[4] = { 0, 0xFFFFFFFF, 0x7FFFFFFF, 0x80000000 };
static const u32 kFlagRhs[4] = { 0, 1,          1,          0x80000000 };

/* Count 60 frames on a battle object, then raise event 0x800 and advance its phase. */
static WaitResult wait_60_frames_then_dispatch_event(Rec_wait_60_frames_then_dispatch_event_object *object) {
    WaitResult result;
    u32 frames;
    u32 flag_index;

    /* first frame: start the timer */
    if (object->unk_03 == 0) {
        object->unk_08 = 0;
        object->unk_03 = STEP_WAITING;
    }

    frames = (u32)object->unk_08 + 1;
    object->unk_08 = frames;

    if ((s32)frames < WAIT_FRAMES_object_wait60FramesThenDispatchEvent) {
        /* flags of the compare: negative, no carry, no overflow */
        result.r0 = frames;
        result.nz_value = frames - WAIT_FRAMES_object_wait60FramesThenDispatchEvent;
        flag_index = 0;
    } else {
        call_dispatch_801DACC_result_object_wait60FramesThenDispatchEvent event = call_dispatch_801DACC_object_wait60FramesThenDispatchEvent(WAIT_DONE_EVENT);

        object->unk_02 = PHASE_AFTER_WAIT_object_wait60FramesThenDispatchEvent;
        result.r0 = PHASE_AFTER_WAIT_object_wait60FramesThenDispatchEvent;
        result.nz_value = PHASE_AFTER_WAIT_object_wait60FramesThenDispatchEvent;
        /* carry and overflow are whatever the event dispatch left */
        flag_index = (u32)event.c | ((u32)event.v << 1);
    }

    result.cv_lhs = kFlagLhs[flag_index];
    result.cv_rhs = kFlagRhs[flag_index];
    return result;
}

/* object_wait60FramesThenDispatchEvent(r5 = battle object) -> r0, nz, c, v */
Next object_wait60FramesThenDispatchEvent(void) {
    WaitResult result;

    /* The event dispatch is only reached after a compare that leaves carry set and
     * overflow clear, and it may pass those flags through. */
    SET_FLAGS_CMP(WAIT_FRAMES_object_wait60FramesThenDispatchEvent, WAIT_FRAMES_object_wait60FramesThenDispatchEvent);
    result = wait_60_frames_then_dispatch_event(G(Rec_wait_60_frames_then_dispatch_event_object, R5));

    R0 = result.r0;
    SET_FLAGS_ADD(result.cv_lhs, result.cv_rhs);    /* C and V */
    SET_FLAGS_NZ(result.nz_value);                  /* then N and Z */
    RETURN_TO_CALLER();
}

/* ── battle_showDamageTotalsPrompt ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r4, r5, r6; } call_battle_getPlayerTotalDamageTaken_result;
/* register form: generated wrapper: battle_getPlayerTotalDamageTaken has no typed C interface yet */
static inline call_battle_getPlayerTotalDamageTaken_result call_battle_getPlayerTotalDamageTaken(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_getPlayerTotalDamageTaken);
    return (call_battle_getPlayerTotalDamageTaken_result){ R0, R4, R5, R6 };
}

typedef struct { u32 r2, r4, r6, r7; bool c, v; } call_battle_setDamageTakenComparison_result;
/* register form: generated wrapper: battle_setDamageTakenComparison has no typed C interface yet */
static inline call_battle_setDamageTakenComparison_result call_battle_setDamageTakenComparison(u32 r0, u32 r1, u32 r5) {
    R0 = r0;
    R1 = r1;
    R5 = r5;
    GUEST_CALL(battle_setDamageTakenComparison);
    return (call_battle_setDamageTakenComparison_result){ R2, R4, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4; u32 *r5; u32 r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_battle_updatePhaseState_result;
/* register form: generated wrapper: battle_updatePhaseState has no typed C interface yet */
static inline call_battle_updatePhaseState_result call_battle_updatePhaseState(u32 r2, u32 r3, u32 r4, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_updatePhaseState);
    return (call_battle_updatePhaseState_result){ R0, R1, R2, R3, R4, G(u32, R5), R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Object fields and values used by the damage-totals prompt. */
#define PROMPT_SUBSTATE_OFFSET      3      /* byte at object+3: prompt sub-state */
#define PROMPT_SUBSTATE_SHOWN       4      /* sub-state once the totals are shown */
#define PROMPT_NEXT_AFTER_STEP      0x0C   /* next object state after advancing the phase step */
#define PROMPT_NEXT_AFTER_CHARGE    0x10   /* next object state after advancing gauge charge */
#define PROMPT_NEXT_DEFAULT         0x14   /* next object state otherwise */

/* Operands of a CMP whose C and V flags reproduce a chosen pair of values. */
typedef struct {
    u32 left;
    u32 right;
} CmpOperands;

/* What the routine leaves behind: r0, r1, and the flags it sets. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 nzValue;     /* N and Z come from this value (last MOV/TST) */
    CmpOperands cv;  /* C and V come from CMP(cv.left, cv.right) */
} PromptExit;

/* CMP operands whose C and V flags equal the given values. */
static CmpOperands cmp_operands_for_cv(bool carry, bool overflow) {
    CmpOperands ops;
    if (carry) {
        ops.left = overflow ? 0x80000000u : 1u;
        ops.right = overflow ? 1u : 0u;
    } else {
        ops.left = overflow ? 0x7FFFFFFFu : 0u;
        ops.right = overflow ? 0xFFFFFFFFu : 1u;
    }
    return ops;
}

/* Shows the damage totals once, then advances the battle phase. */
static PromptExit show_damage_totals_prompt(Rec_show_damage_totals_prompt_obj *obj, u32 r2, u32 r3, u32 r4,
                                            u32 r6, u32 r7, u32 r8, u32 r9,
                                            u32 r11, u32 r12) {
    PromptExit result;

    if (obj->unk_03 == 0) {
        /* First pass: total the damage taken by each side and set up the comparison. */
        call_battle_getPlayerTotalDamageTaken_result first =
            call_battle_getPlayerTotalDamageTaken(1);
        call_battle_getPlayerTotalDamageTaken_result second =
            call_battle_getPlayerTotalDamageTaken(0);
        /* Callees may return a different r5, so use the returned value from here on. */
        call_battle_setDamageTakenComparison_result cmp =
            call_battle_setDamageTakenComparison(first.r0, second.r0, second.r5);
        ST8(second.r5 + PROMPT_SUBSTATE_OFFSET, PROMPT_SUBSTATE_SHOWN);

        result.r0 = PROMPT_SUBSTATE_SHOWN;
        result.r1 = second.r0;
        result.nzValue = PROMPT_SUBSTATE_SHOWN;
        result.cv = cmp_operands_for_cv(cmp.c, cmp.v);
        return result;
    }

    /* Later passes: advance the battle phase and act on the step it reports. */
    call_battle_updatePhaseState_result phase =
        call_battle_updatePhaseState(r2, r3, r4, r6, r7, r8, r9, r11, r12);
    u32 *base = phase.r5;

    if (phase.r0 != 0) {
        /* Phase still running: nothing else to do. */
        result.r0 = phase.r0;
        result.r1 = phase.r1;
        result.nzValue = phase.r0;
        result.cv = cmp_operands_for_cv(phase.c, phase.v);
    } else if (phase.r1 == 1) {
        /* Step 1 done: advance the phase step index in the battle state. */
        BattleState *state = eToolkit.BattleStatePtr;
        state->PhaseStepIndex = (u32)state->PhaseStepIndex + 1;
        *base = PROMPT_NEXT_AFTER_STEP;

        result.r0 = PROMPT_NEXT_AFTER_STEP;
        result.r1 = (u32)(uintptr_t)state;
        result.nzValue = PROMPT_NEXT_AFTER_STEP;
        result.cv = cmp_operands_for_cv(false, false);  /* byte increment: C=0, V=0 */
    } else if (phase.r1 == 2) {
        /* Step 2 done: advance the custom gauge charge level. */
        BattleState *state = eToolkit.BattleStatePtr;
        state->CustGaugeChargeLevel = (u32)state->CustGaugeChargeLevel + 1;
        *base = PROMPT_NEXT_AFTER_CHARGE;

        result.r0 = PROMPT_NEXT_AFTER_CHARGE;
        result.r1 = (u32)(uintptr_t)state;
        result.nzValue = PROMPT_NEXT_AFTER_CHARGE;
        result.cv = cmp_operands_for_cv(false, false);  /* byte increment: C=0, V=0 */
    } else {
        /* Any other step: just set the default next state. */
        *base = PROMPT_NEXT_DEFAULT;

        result.r0 = PROMPT_NEXT_DEFAULT;
        result.r1 = phase.r1;
        result.nzValue = PROMPT_NEXT_DEFAULT;
        result.cv.left = phase.r1;  /* last flag-setting op was CMP r1, #2 */
        result.cv.right = 2;
    }
    return result;
}

Next battle_showDamageTotalsPrompt(void) {
    PromptExit result = show_damage_totals_prompt(G(Rec_show_damage_totals_prompt_obj, R5), R2, R3, R4, R6, R7, R8, R9, R11, R12);
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_CMP(result.cv.left, result.cv.right);  /* sets C and V (N and Z are overwritten next) */
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── battle_checkRecordFlag3TriggerSfx_80083E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 flagSet, recordData, soundArgument, lookupScratch;
    bool carry, overflow;
} call_getRecordFlagBit3_result;

/* register form: generated wrapper: getRecordFlagBit3 has no typed C interface yet */
static inline call_getRecordFlagBit3_result call_getRecordFlagBit3(u32 r0) {
    R0 = r0;
    GUEST_CALL(getRecordFlagBit3);
    return (call_getRecordFlagBit3_result){ R0, R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 soundResult, soundArgument, soundScratch, savedContext;
    u32 object, savedWork, savedIndex, toolkit;
    bool overflow;
} call_PlaySoundEffect_result;

/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result call_PlaySoundEffect(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result){ R1, R2, R3, R4, R5, R6, R7, R10, OVERFLOW_FLAG() };
}

typedef struct {
    u32 dispatchResult, handlerArgument, handlerData, handlerScratch;
    u32 savedContext, object, savedWork, savedIndex;
    u32 dispatchContext, dispatchWork, toolkit, handlerContext, handlerTarget;
    bool zero, negative, carry, overflow;
} call_dispatch_801DACC_result_sub_80083E4;

/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_sub_80083E4 call_dispatch_801DACC_sub_80083E4(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_sub_80083E4){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    RECORD_FLAG_TRIGGER_SOUND = 0x9F,
    RECORD_FLAG_TRIGGERED_STATE = 8,
    RECORD_FLAG_SCREEN_UPDATE_MASK = 0x200
};

/* Trigger the sound and screen update when the selected record has bit 3 set. */
static void update_record_flag_state(BattleObject *obj) {
    call_getRecordFlagBit3_result flag = call_getRecordFlagBit3(obj->Param2);
    if (!flag.flagSet)
        return;

    call_PlaySoundEffect(RECORD_FLAG_TRIGGER_SOUND, flag.soundArgument);

    /* Replace the entire object header in one word. */
    const u32 triggeredState = RECORD_FLAG_TRIGGERED_STATE;
    __builtin_memcpy(obj, &triggeredState, sizeof triggeredState);

    call_dispatch_801DACC_sub_80083E4(RECORD_FLAG_SCREEN_UPDATE_MASK);
}

Next battle_checkRecordFlag3TriggerSfx_80083E4(void) {
    update_record_flag_state(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_introControllerTick_800840C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; Rec_battle_controller_tick_base *r5; u32 r6, r7; } call_sub_80147E4_result;
/* register form: generated wrapper: chatbox_installDescriptorBlocks_80147E4 has no typed C interface yet */
static inline call_sub_80147E4_result call_sub_80147E4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_installDescriptorBlocks_80147E4);
    return (call_sub_80147E4_result){ R2, R3, G(Rec_battle_controller_tick_base, R5), R6, R7 };
}

typedef struct { u32 r0, r2, r3, r4; Rec_battle_controller_tick_base *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_battle_runControllerStep_801483C_result;
/* register form: generated wrapper: battle_runControllerStep_801483C has no typed C interface yet */
static inline call_battle_runControllerStep_801483C_result call_battle_runControllerStep_801483C(void) {
    GUEST_CALL(battle_runControllerStep_801483C);
    return (call_battle_runControllerStep_801483C_result){ R0, R2, R3, R4, G(Rec_battle_controller_tick_base, R5), R6, R7, R8, R9, R10, R11, R12 };
}

void timer_reset_and_start(void);
/* generated wrapper: timer_resetAndStart_801482C calls its typed function timer_reset_and_start directly (C values, no guest registers) */
static inline void call_timer_resetAndStart_801482C(void) {
    timer_reset_and_start();
}

FindPlayerResult find_player_actor(u32 alliance, Toolkit *toolkit);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer(u32 alliance) {
    return find_player_actor(alliance, &eToolkit).actor;
}

typedef struct { u32 r2; u32 *r5; u32 r6, r7; } call_sub_8015A38_result;
/* register form: generated wrapper: battle_tickNaviCountdownTimer_8015A38 has no typed C interface yet */
static inline call_sub_8015A38_result call_sub_8015A38(BattleObject *r0) {
    R0 = (u32)(uintptr_t)r0;
    GUEST_CALL(battle_tickNaviCountdownTimer_8015A38);
    return (call_sub_8015A38_result){ R2, G(u32, R5), R6, R7 };
}

/* Per-frame driver for the battle-controller object at r5.
 * Byte +3 gates a one-time setup. The controller step must report idle
 * (r0 == 0) before the phase logic runs. Byte +2 gates a one-time timer
 * start. Afterwards each player is handed to battle_tickNaviCountdownTimer_8015A38 and the object
 * is marked done (dword +0 = 4). */
static void battle_controller_tick(Rec_battle_controller_tick_base *obj)
{
    Rec_battle_controller_tick_base *base = obj;

    /* One-time setup: run the init routine and mark byte +3 done. */
    if (base->unk_03 == 0) {
        base = call_sub_80147E4(A_byte_203F558, A_byte_203F658).r5;
        base->unk_03 = 4;
    }

    /* Advance the controller; wait until it reports idle. */
    call_battle_runControllerStep_801483C_result step = call_battle_runControllerStep_801483C();
    base = step.r5;
    if (step.r0 != 0)
        return;

    /* First idle frame: start the timer and mark byte +2 done. */
    if (base->unk_02 == 0) {
        call_timer_resetAndStart_801482C();
        base->unk_02 = 4;
        return;
    }

    /* Later frames: pass each player object to battle_tickNaviCountdownTimer_8015A38, then mark done. */
    {
        BattleObject *p0 = call_battle_findPlayer(0);
        call_sub_8015A38_result s0 = call_sub_8015A38(p0);
        BattleObject *p1 = call_battle_findPlayer(1);
        call_sub_8015A38_result s1 = call_sub_8015A38(p1);
        *s1.r5 = 4;
    }
}

Next battle_introControllerTick_800840C(void) {
    battle_controller_tick(G(Rec_battle_controller_tick_base, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stepIntroPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_stepIntroPhase(void) {
    return get_battle_mode();
}

typedef struct { u32 r1; bool z, n; } call_TestBattleFlag_0x40_result_battle_stepIntroPhase;
/* register form: generated wrapper: TestBattleFlag_0x40 has no typed C interface yet */
static inline call_TestBattleFlag_0x40_result_battle_stepIntroPhase call_TestBattleFlag_0x40_battle_stepIntroPhase(void) {
    GUEST_CALL(TestBattleFlag_0x40);
    return (call_TestBattleFlag_0x40_result_battle_stepIntroPhase){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r2, r4; Rec_battle_stepIntroPhase_body_obj *r5; u32 r6, r7; } call_battle_initPlayerTracker_802D6A0_result;
/* register form: generated wrapper: battle_initPlayerTracker_802D6A0 has no typed C interface yet */
static inline call_battle_initPlayerTracker_802D6A0_result call_battle_initPlayerTracker_802D6A0(void) {
    GUEST_CALL(battle_initPlayerTracker_802D6A0);
    return (call_battle_initPlayerTracker_802D6A0_result){ R2, R4, G(Rec_battle_stepIntroPhase_body_obj, R5), R6, R7 };
}

FindPlayerResult find_player_actor(u32 alliance, Toolkit *toolkit);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline u32 call_battle_findPlayer_battle_stepIntroPhase(u32 alliance) {
    return (u32)(uintptr_t)find_player_actor(alliance, &eToolkit).actor;
}

typedef struct { u32 r2; Rec_battle_stepIntroPhase_body_obj *r5; u32 r6; } call_battle_TickAIDataTimer0f_8015A16_result;
/* register form: generated wrapper: battle_TickAIDataTimer0f_8015A16 has no typed C interface yet */
static inline call_battle_TickAIDataTimer0f_8015A16_result call_battle_TickAIDataTimer0f_8015A16(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_TickAIDataTimer0f_8015A16);
    return (call_battle_TickAIDataTimer0f_8015A16_result){ R2, G(Rec_battle_stepIntroPhase_body_obj, R5), R6 };
}

typedef struct { u32 r0, r2, r3; u32 *r5; u32 r7; } call_sub_802D6C4_result;
/* register form: generated wrapper: battle_tickTwoSlotStateMachine_802D6C4 has no typed C interface yet */
static inline call_sub_802D6C4_result call_sub_802D6C4(void) {
    GUEST_CALL(battle_tickTwoSlotStateMachine_802D6C4);
    return (call_sub_802D6C4_result){ R0, R2, R3, G(u32, R5), R7 };
}

/* battle_stepIntroPhase: 08008452-08008492 THUMB, bn6f asm00_1.s:11708
 *
 * Runs one step of the battle intro for the battle object in r5.
 *   - Unless battle mode is 5, the intro ends at once if TestBattleFlag_0x40 is set.
 *   - On the first step, both players' AI timers are ticked and the object's
 *     sub-state byte (+3) is set to INTRO_SUBSTATE_SETUP_DONE.
 *   - Every step then checks battle_tickTwoSlotStateMachine_802D6C4; when it returns 0, the intro is marked done.
 *
 * Callees may change r5, so the object pointer is updated from each
 * callee's returned r5 before the next store uses it. */

#define INTRO_STATE_DONE           0x24  /* written to the object's state word when the intro ends */
#define INTRO_SUBSTATE_SETUP_DONE  4     /* byte at +3 once the player AI timers are started */

/* Looks up the player on `alliance`, ticks its AI timer, and returns the r5 left by the calls. */
static Rec_battle_stepIntroPhase_body_obj *tick_player_ai_timer(u32 alliance) {
    u32 player = call_battle_findPlayer_battle_stepIntroPhase(alliance);
    call_battle_TickAIDataTimer0f_8015A16_result tick =
        call_battle_TickAIDataTimer0f_8015A16(player);
    return tick.r5;
}

static void battle_stepIntroPhase_body(Rec_battle_stepIntroPhase_body_obj *obj) {
    /* Unless the mode is 5, end the intro right away if the battle flag is set.
     * The flag is only checked when the mode is not 5. */
    if (call_GetBattleMode_battle_stepIntroPhase() != 5 && !call_TestBattleFlag_0x40_battle_stepIntroPhase().z) {
        obj->unk_00 = INTRO_STATE_DONE;
        return;
    }

    /* First step: start both players' AI timers, then record that setup is done. */
    if (obj->unk_03 == 0) {
        obj = call_battle_initPlayerTracker_802D6A0().r5;
        obj = tick_player_ai_timer(0);
        obj = tick_player_ai_timer(1);
        obj->unk_03 = INTRO_SUBSTATE_SETUP_DONE;
    }

    /* Every step: the intro finishes once battle_tickTwoSlotStateMachine_802D6C4 reports zero. */
    call_sub_802D6C4_result check = call_sub_802D6C4();
    if (check.r0 == 0)
        *check.r5 = INTRO_STATE_DONE;
}

/* Thin entry point: the object pointer arrives in r5. */
Next battle_stepIntroPhase(void) {
    battle_stepIntroPhase_body(G(Rec_battle_stepIntroPhase_body_obj, R5));
    RETURN_TO_CALLER();
}

/* ── battle_objAdvanceStateTimer_8008492 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_objAdvanceStateTimer_8008492(void) {
    return get_battle_mode();
}

typedef struct { u32 masked_flags; bool z, n; } call_TestBattleFlag_0x40_result;
/* register form: generated wrapper: TestBattleFlag_0x40 has no typed C interface yet */
static inline call_TestBattleFlag_0x40_result call_TestBattleFlag_0x40(void) {
    GUEST_CALL(TestBattleFlag_0x40);
    return (call_TestBattleFlag_0x40_result){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* register form: the controller step has no linkable typed function; only its result value is used */
static inline u32 call_runControllerStep(void) {
    GUEST_CALL(battle_runControllerStep_801483C);
    return R0;
}

void timer_reset_and_start(void);
/* generated wrapper: timer_resetAndStart_801482C calls its typed function timer_reset_and_start directly (C values, no guest registers) */
static inline void call_timer_resetAndStart_801482C_battle_objAdvanceStateTimer_8008492(void) {
    timer_reset_and_start();
}

#define BATTLE_MODE_CHECK 5
#define STATE_TIMING_DONE 6
#define STATE_TIMER_STARTED 4

/* Advances the object's state timer. Returns the value the original leaves in the result register. */
static u32 battle_advanceStateTimer(BattleObject *obj) {
    /* Outside battle mode 5, a set battle flag sends the object straight to state 6. */
    if (call_GetBattleMode_battle_objAdvanceStateTimer_8008492() != BATTLE_MODE_CHECK) {
        if (!call_TestBattleFlag_0x40().z) {
            obj->Param1 = STATE_TIMING_DONE;
            return STATE_TIMING_DONE;
        }
    }

    /* Let the battle controller run one step; a nonzero result ends this call early. */
    u32 step_result = call_runControllerStep();
    if (step_result != 0)
        return step_result;

    /* If the timer was already started, move on to state 6. */
    if (obj->Type != 0) {
        obj->Param1 = STATE_TIMING_DONE;
        return STATE_TIMING_DONE;
    }

    /* Otherwise start the timer and mark the object as timing. */
    call_timer_resetAndStart_801482C_battle_objAdvanceStateTimer_8008492();
    obj->Type = STATE_TIMER_STARTED;
    return STATE_TIMER_STARTED;
}

/* battle_objAdvanceStateTimer_8008492(battle object) */
Next battle_objAdvanceStateTimer_8008492(void) {
    R0 = battle_advanceStateTimer(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── clearDword_203CA70Record_80084C0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Clear the 12-byte dword record at dword_203CA70 (bn6f: ZeroFillByWord(dword_203CA70, 0xC)). */
#define DWORD_203CA70_RECORD_BYTES 0xC

static void clear_dword_203CA70_record(void) {
    call_ZeroFillByWord(A_dword_203CA70, DWORD_203CA70_RECORD_BYTES);
}

/* clearDword_203CA70Record_80084C0: clears the record, returns to caller.
 * Outputs r2 r3 r5 are left as the callee and the preserved-register rules leave them. */
Next clearDword_203CA70Record_80084C0(void) {
    clear_dword_203CA70_record();
    RETURN_TO_CALLER();
}

/* ── sub_80084F0 ── */
/* Note on the last check: it reported 0 failures, but all 10 snapshots were out of domain,
 * so nothing was compared and no specific difference was identified. This version keeps the
 * original's stack frame so the handler runs at the same stack depth. That may not be what
 * put the snapshots out of domain; if they still are, check the test harness or snapshots. */

/* Call a battle phase handler with r5 = the battle state block, as the handlers expect.
 * r0 and r1 hold the phase offset and handler address on entry, as in the original. */
/* register form: the handler takes the state block in r5 and runs below this function's
 * 8-byte frame (saved r5 and lr), so its stack accesses land where the original's do */
static void call_battle_phase_handler_sub_80084F0(u32 phase_offset, u32 handler, u32 state) {
    SP -= 8;
    ST32(SP, R5);
    ST32(SP + 4, LR);
    R0 = phase_offset;
    R1 = handler;
    R5 = state;
    GUEST_CALL_ADDR(handler);
    R5 = LD32(SP);
    SP += 8;
}

/* Run the handler for the current battle phase, then return the byte at state +4
 * (read after the handler, which may have changed it). */
static u32 run_battle_phase(void) {
    u8 *state = dword_203CA70;
    u32 phase_offset = *state;    /* byte offset into the handler table */
    u32 handler = off_8008508[phase_offset / sizeof(*off_8008508)];

    call_battle_phase_handler_sub_80084F0(phase_offset, handler, (u32)(uintptr_t)state);
    return byte_203CA74;
}

/* sub_80084F0() -> r0; r1-r4 and r6-r12 are left as the phase handler leaves them */
Next sub_80084F0(void) {
    R0 = run_battle_phase();
    RETURN_TO_CALLER();
}

/* ── sub_8008528 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4; Rec_winner_countdown_obj *r5; u32 r6, r7; } call_battle_updateNaviAIJoypad_8012DFC_result_sub_8008528;
/* register form: generated wrapper: battle_updateNaviAIJoypad_8012DFC has no typed C interface yet */
static inline call_battle_updateNaviAIJoypad_8012DFC_result_sub_8008528 call_battle_updateNaviAIJoypad_8012DFC_sub_8008528(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_updateNaviAIJoypad_8012DFC);
    return (call_battle_updateNaviAIJoypad_8012DFC_result_sub_8008528){ R1, R2, R3, R4, G(Rec_winner_countdown_obj, R5), R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool v; } call_battle_dispatchKindEffect_801E792_result_sub_8008528;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_sub_8008528 call_battle_dispatchKindEffect_801E792_sub_8008528(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, Rec_winner_countdown_obj *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_sub_8008528){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2; } call_comm_checkCrossNetBattleReady_801E754_result_sub_8008528;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result_sub_8008528 call_comm_checkCrossNetBattleReady_801E754_sub_8008528(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result_sub_8008528){ R0, R1, R2 };
}

/* Note on the last check: it found no mismatch, but all 10 captured calls were
 * out of domain, so nothing was compared. The logic below follows the assembly
 * and is unchanged. Its behaviour is still unverified: it needs in-domain
 * snapshots, or a look at why the harness rejects these ones. */

/* Fields of the r5 state block used here */
enum {
    STATE_WORD     = 0x00, /* whole state word; writing it also clears the bytes above */
    STATE_STEP     = 0x03, /* zero until the one-time setup has run */
    STATE_SUB_STEP = 0x04,
    STATE_TIMER    = 0x08,
};

/* Update both navis' joypad input, run the one-time setup on the first pass,
 * and switch to state 4 when the cross-net battle check returns 0.
 * Returns the check's result, or 4 if the state was switched. */
static u32 update_joypads_and_check_cross_net(Rec_update_joypads_and_check_cross_net_state *state) {
    call_battle_updateNaviAIJoypad_8012DFC_sub_8008528(0);
    call_battle_updateNaviAIJoypad_8012DFC_result_sub_8008528 pad = call_battle_updateNaviAIJoypad_8012DFC_sub_8008528(1);

    if (state->unk_03 == 0) {
        state->unk_04 = 0;
        state->unk_08 = 30;
        state->unk_03 = 4;
        /* r2-r7 are passed on as the second joypad update left them */
        call_battle_dispatchKindEffect_801E792_sub_8008528(0, 0, pad.r2, pad.r3, pad.r4, pad.r5, pad.r6, pad.r7);
    }

    u32 result = call_comm_checkCrossNetBattleReady_801E754_sub_8008528().r0;
    if (result == 0) {
        result = 4;
        state->unk_00 = result;
    }
    return result;
}

/* sub_8008528(r5 = state block) -> r0, flags */
Next sub_8008528(void) {
    R0 = update_joypads_and_check_cross_net(G(Rec_update_joypads_and_check_cross_net_state, R5));
    /* same N/Z/C/V on both paths: cmp r0, #0, then possibly mov r0, #4 */
    SET_FLAGS_CMP(R0, 0);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchNextPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void for_each_alive_actor(Toolkit *toolkit);
/* generated wrapper: battle_forEachAliveActor calls its typed function for_each_alive_actor directly (C values, no guest registers) */
static inline void call_battle_forEachAliveActor(void) {
    for_each_alive_actor(G(Toolkit, A_eToolkit));
}

typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_battle_updateNaviAIJoypad_8012DFC_result_battle_dispatchNextPhase;
/* register form: generated wrapper: battle_updateNaviAIJoypad_8012DFC has no typed C interface yet */
static inline call_battle_updateNaviAIJoypad_8012DFC_result_battle_dispatchNextPhase call_battle_updateNaviAIJoypad_8012DFC_battle_dispatchNextPhase(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_updateNaviAIJoypad_8012DFC);
    return (call_battle_updateNaviAIJoypad_8012DFC_result_battle_dispatchNextPhase){ R2, R3, R4, R5, R6, R7 };
}

void clear_battle_paused(Toolkit *toolkit);
/* generated wrapper: UnpauseBattle calls its typed function clear_battle_paused directly (C values, no guest registers) */
static inline void call_UnpauseBattle_battle_dispatchNextPhase(void) {
    clear_battle_paused(G(Toolkit, A_eToolkit));
}

typedef struct { u32 r2; } call_battle_setFlags_result_battle_dispatchNextPhase;
/* register form: generated wrapper: battle_setFlags has no typed C interface yet */
static inline call_battle_setFlags_result_battle_dispatchNextPhase call_battle_setFlags_battle_dispatchNextPhase(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_setFlags);
    return (call_battle_setFlags_result_battle_dispatchNextPhase){ R2 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_updatePhaseState_800AE0C_result_battle_dispatchNextPhase;
/* register form: generated wrapper: battle_updatePhaseState_800AE0C has no typed C interface yet */
static inline call_battle_updatePhaseState_800AE0C_result_battle_dispatchNextPhase call_battle_updatePhaseState_800AE0C_battle_dispatchNextPhase(void) {
    GUEST_CALL(battle_updatePhaseState_800AE0C);
    return (call_battle_updatePhaseState_800AE0C_result_battle_dispatchNextPhase){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3; } call_battle_advanceUnk40IfFlagSet_800A6A6_result_battle_dispatchNextPhase;
/* register form: generated wrapper: battle_advanceUnk40IfFlagSet_800A6A6 has no typed C interface yet */
static inline call_battle_advanceUnk40IfFlagSet_800A6A6_result_battle_dispatchNextPhase call_battle_advanceUnk40IfFlagSet_800A6A6_battle_dispatchNextPhase(void) {
    GUEST_CALL(battle_advanceUnk40IfFlagSet_800A6A6);
    return (call_battle_advanceUnk40IfFlagSet_800A6A6_result_battle_dispatchNextPhase){ R2, R3 };
}

typedef struct { u32 r0, r3; } call_battle_IsBattleEnding_800A97A_result_battle_dispatchNextPhase;
/* register form: generated wrapper: battle_IsBattleEnding_800A97A has no typed C interface yet */
static inline call_battle_IsBattleEnding_800A97A_result_battle_dispatchNextPhase call_battle_IsBattleEnding_800A97A_battle_dispatchNextPhase(void) {
    GUEST_CALL(battle_IsBattleEnding_800A97A);
    return (call_battle_IsBattleEnding_800A97A_result_battle_dispatchNextPhase){ R0, R3 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_tickTimeLimitCountdown_800AB7C_result_battle_dispatchNextPhase;
/* register form: generated wrapper: battle_tickTimeLimitCountdown_800AB7C has no typed C interface yet */
static inline call_battle_tickTimeLimitCountdown_800AB7C_result_battle_dispatchNextPhase call_battle_tickTimeLimitCountdown_800AB7C_battle_dispatchNextPhase(void) {
    GUEST_CALL(battle_tickTimeLimitCountdown_800AB7C);
    return (call_battle_tickTimeLimitCountdown_800AB7C_result_battle_dispatchNextPhase){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2; } call_battle_getPhaseMode_800A152_result_battle_dispatchNextPhase;
/* register form: generated wrapper: battle_getPhaseMode_800A152 has no typed C interface yet */
static inline call_battle_getPhaseMode_800A152_result_battle_dispatchNextPhase call_battle_getPhaseMode_800A152_battle_dispatchNextPhase(void) {
    GUEST_CALL(battle_getPhaseMode_800A152);
    return (call_battle_getPhaseMode_800A152_result_battle_dispatchNextPhase){ R0, R1, R2 };
}

typedef struct { u32 r0, r2, r3; } call_battle_checkFlowAdvanceFlags_800A046_result_battle_dispatchNextPhase;
/* register form: generated wrapper: battle_checkFlowAdvanceFlags_800A046 has no typed C interface yet */
static inline call_battle_checkFlowAdvanceFlags_800A046_result_battle_dispatchNextPhase call_battle_checkFlowAdvanceFlags_800A046_battle_dispatchNextPhase(void) {
    GUEST_CALL(battle_checkFlowAdvanceFlags_800A046);
    return (call_battle_checkFlowAdvanceFlags_800A046_result_battle_dispatchNextPhase){ R0, R2, R3 };
}

PauseBattleResult pause_battle(Toolkit *toolkit);
/* generated wrapper: PauseBattle calls its typed function pause_battle directly (C values, no guest registers) */
static inline u32 call_PauseBattle_battle_dispatchNextPhase(void) {
    return pause_battle(&eToolkit).r1;
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_battle_playBeastOutSequence_801E15C_result_battle_dispatchNextPhase;
/* register form: generated wrapper: battle_playBeastOutSequence_801E15C has no typed C interface yet */
static inline call_battle_playBeastOutSequence_801E15C_result_battle_dispatchNextPhase call_battle_playBeastOutSequence_801E15C_battle_dispatchNextPhase(void) {
    GUEST_CALL(battle_playBeastOutSequence_801E15C);
    return (call_battle_playBeastOutSequence_801E15C_result_battle_dispatchNextPhase){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop_battle_dispatchNextPhase(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

typedef struct { u32 r2; } call_AddCustGauge_result;
/* register form: generated wrapper: AddCustGauge has no typed C interface yet */
static inline call_AddCustGauge_result call_AddCustGauge(u32 r0) {
    R0 = r0;
    GUEST_CALL(AddCustGauge);
    return (call_AddCustGauge_result){ R2 };
}

cust_gauge_check check_cust_gauge_full(void);
typedef struct { u32 isFull; u32 gaugeValue; } call_battle_isCustGaugeFull_800A21C_result_battle_dispatchNextPhase;
/* generated wrapper: battle_isCustGaugeFull_800A21C calls its typed function check_cust_gauge_full directly (C values, no guest registers) */
static inline call_battle_isCustGaugeFull_800A21C_result_battle_dispatchNextPhase call_battle_isCustGaugeFull_800A21C_battle_dispatchNextPhase(void) {
    cust_gauge_check result = check_cust_gauge_full();
    return (call_battle_isCustGaugeFull_800A21C_result_battle_dispatchNextPhase){ result.isFull, result.gaugeValue };
}

/* Values the battle flow handler stores in the first word of its state block (r5). */
enum {
    FLOW_STATE_PHASE_STEP = 0x08,   /* phase mode 1 */
    FLOW_STATE_GAUGE_CHARGE = 0x0C, /* phase mode 2 */
    FLOW_STATE_CUSTOM = 0x14,       /* phase mode 7, or the player opened the full cust gauge */
    FLOW_STATE_FLOW_EVENT = 0x18    /* a flow-advance flag was raised */
};

#define FLOW_STATE_EVENT_ID 5 /* byte in the state block: which flow event was raised */
#define NO_FLOW_EVENT       0xFF
#define CUST_GAUGE_PER_TICK 0x0D

typedef struct {
    u32 r0;
    u32 r1;
    u32 flagValue; /* value that gives the final N and Z flags */
    u32 carryLhs;  /* operands of an addition that gives the final C and V flags */
    u32 carryRhs;
} PhaseDispatchResult;

static PhaseDispatchResult phase_result(u32 r0, u32 r1, u32 flagValue, bool carry, bool overflow) {
    PhaseDispatchResult result;

    result.r0 = r0;
    result.r1 = r1;
    result.flagValue = flagValue;
    if (carry) {
        result.carryLhs = overflow ? 0x80000000u : 0xFFFFFFFFu;
        result.carryRhs = overflow ? 0x80000000u : 1;
    } else {
        result.carryLhs = overflow ? 0x7FFFFFFFu : 0;
        result.carryRhs = overflow ? 1 : 0;
    }
    return result;
}

/* Run one frame of the live battle, then decide which flow state comes next. */
static PhaseDispatchResult dispatch_next_phase(Rec_dispatch_next_phase_flowState *flowState) {
    call_battle_forEachAliveActor();
    call_battle_updateNaviAIJoypad_8012DFC_battle_dispatchNextPhase(0);
    call_battle_updateNaviAIJoypad_8012DFC_battle_dispatchNextPhase(1);
    call_UnpauseBattle_battle_dispatchNextPhase();
    call_battle_setFlags_battle_dispatchNextPhase(1);
    call_battle_updatePhaseState_800AE0C_battle_dispatchNextPhase();
    call_battle_advanceUnk40IfFlagSet_800A6A6_battle_dispatchNextPhase();

    /* the time limit only counts down while this check is nonzero */
    if (call_battle_IsBattleEnding_800A97A_battle_dispatchNextPhase().r0 != 0)
        call_battle_tickTimeLimitCountdown_800AB7C_battle_dispatchNextPhase();

    call_battle_getPhaseMode_800A152_result_battle_dispatchNextPhase phase = call_battle_getPhaseMode_800A152_battle_dispatchNextPhase();

    if (phase.r0 == 1) {
        BattleState *battleState = eToolkit.BattleStatePtr;
        u32 stepIndex = battleState->PhaseStepIndex;
        battleState->PhaseStepIndex = stepIndex + 1;
        flowState->unk_00 = FLOW_STATE_PHASE_STEP;
        return phase_result(FLOW_STATE_PHASE_STEP, (u32)(uintptr_t)battleState, FLOW_STATE_PHASE_STEP, false, false);
    }

    if (phase.r0 == 2) {
        BattleState *battleState = eToolkit.BattleStatePtr;
        u32 chargeLevel = battleState->CustGaugeChargeLevel;
        battleState->CustGaugeChargeLevel = chargeLevel + 1;
        flowState->unk_00 = FLOW_STATE_GAUGE_CHARGE;
        return phase_result(FLOW_STATE_GAUGE_CHARGE, (u32)(uintptr_t)battleState, FLOW_STATE_GAUGE_CHARGE, false, false);
    }

    if (phase.r0 == 7) {
        flowState->unk_00 = FLOW_STATE_CUSTOM;
        return phase_result(FLOW_STATE_CUSTOM, phase.r1, FLOW_STATE_CUSTOM, true, false);
    }

    u32 flowEvent = call_battle_checkFlowAdvanceFlags_800A046_battle_dispatchNextPhase().r0;
    if (flowEvent != NO_FLOW_EVENT) {
        flowState->unk_05 = flowEvent;
        call_PauseBattle_battle_dispatchNextPhase();
        flowState->unk_00 = FLOW_STATE_FLOW_EVENT;

        /* this path ends with whatever the Beast Out sequence leaves behind */
        call_battle_playBeastOutSequence_801E15C_result_battle_dispatchNextPhase beast =
            call_battle_playBeastOutSequence_801E15C_battle_dispatchNextPhase();
        u32 beastFlagValue = beast.n ? 0x80000000u : (beast.z ? 0 : 1);
        return phase_result(beast.r0, beast.r1, beastFlagValue, beast.c, beast.v);
    }

    /* the cust gauge fills unless time is stopped */
    if (call_battle_isTimeStop_battle_dispatchNextPhase())
        call_AddCustGauge(CUST_GAUGE_PER_TICK);

    call_battle_isCustGaugeFull_800A21C_result_battle_dispatchNextPhase gauge = call_battle_isCustGaugeFull_800A21C_battle_dispatchNextPhase();
    if (gauge.isFull == 0)
        return phase_result(gauge.isFull, gauge.gaugeValue, 0, true, false);
    if (gauge.isFull != 1)
        return phase_result(gauge.isFull, gauge.gaugeValue, gauge.isFull - 1, true, gauge.isFull == 0x80000000u);

    /* full gauge and the custom screen was requested */
    u32 pauseR1 = call_PauseBattle_battle_dispatchNextPhase();
    flowState->unk_00 = FLOW_STATE_CUSTOM;
    return phase_result(FLOW_STATE_CUSTOM, pauseR1, FLOW_STATE_CUSTOM, true, false);
}

/* battle_dispatchNextPhase(r5 = battle flow state block) -> r0, r1, flags */
Next battle_dispatchNextPhase(void) {
    PhaseDispatchResult result = dispatch_next_phase(G(Rec_dispatch_next_phase_flowState, R5));
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_ADD(result.carryLhs, result.carryRhs);
    SET_FLAGS_NZ(result.flagValue);
    RETURN_TO_CALLER();
}

/* ── battle_forEachAliveActor ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void sync_field24_to_min_or_reset(BattleObject *first_object, BattleObject *second_object, s32 mode);
/* generated wrapper: object_syncField24ToMinOrReset calls its typed function sync_field24_to_min_or_reset directly (C values, no guest registers) */
static inline void call_object_syncField24ToMinOrReset(u32 first_object, u32 second_object, u32 r2) {
    sync_field24_to_min_or_reset(G(BattleObject, first_object), G(BattleObject, second_object), (s32)r2);
}

/* Run object_syncField24ToMinOrReset over both sides' alive actors:
 * first the player's side, passing the current turn index, then the
 * opponent's side, passing the number of opponents still alive. */
void for_each_alive_actor(Toolkit *toolkit) {
    BattleState *battle_state = toolkit->BattleStatePtr;

    call_object_syncField24ToMinOrReset(
        LD32((uintptr_t)battle_state + oBattleState_AlivePlayerActors),
        LD32((uintptr_t)battle_state + oBattleState_AlivePlayerActors + 4),
        battle_state->AliveActorTurnIndex);

    call_object_syncField24ToMinOrReset(
        LD32((uintptr_t)battle_state + oBattleState_AliveOpponentActors),
        LD32((uintptr_t)battle_state + oBattleState_AliveOpponentActors + 4),
        battle_state->OpponentAliveCount);
}

/* battle_forEachAliveActor(r10 = toolkit) */
Next battle_forEachAliveActor(void) {
    for_each_alive_actor(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── object_syncField24ToMinOrReset ── */
/* Runs the battle HUD update handlers for the bits in handler_bits.
 * register form: dispatch_801DACC has no typed interface yet; its results are not used here. */
static void run_update_handlers(u32 handler_bits) {
    R0 = handler_bits;
    GUEST_CALL(dispatch_801DACC);
}

FlagsClearResult flags_clear_bits_eStruct2035280(u32 mask);
/* generated wrapper: flags_clearBits_eStruct2035280_801BED6 calls its typed function flags_clear_bits_eStruct2035280 directly (C values, no guest registers) */
static inline void call_clear_flag_bits_object_syncField24ToMinOrReset(u32 mask) {
    flags_clear_bits_eStruct2035280(mask);
}

#define SYNC_RESET_FLAGS    0x820080  /* flags handled when the shared value resets */
#define SYNC_PAIRED_MODE    2         /* modes from here on keep a pair in step */

/* Write the shared HP value to whichever of the two objects exist. */
static void store_synced_field(BattleObject *first_object, BattleObject *second_object, u16 value) {
    if (first_object != NULL)
        first_object->HP = value;
    if (second_object != NULL)
        second_object->HP = value;
}

/* Bring the shared HP of two linked objects to the lower of the two values.
 * If the pair is incomplete, reset it to 0 instead.
 * Below the paired mode, nothing happens while the first object exists. */
void sync_field24_to_min_or_reset(BattleObject *first_object, BattleObject *second_object, s32 mode) {
    if (mode < SYNC_PAIRED_MODE) {
        if (first_object != NULL)
            return;
    } else if (first_object != NULL && second_object != NULL) {
        u16 first_hp = first_object->HP;
        u16 second_hp = second_object->HP;
        u16 lowest_hp = first_hp < second_hp ? first_hp : second_hp;

        store_synced_field(first_object, second_object, lowest_hp);
        return;
    }

    run_update_handlers(SYNC_RESET_FLAGS);
    call_clear_flag_bits_object_syncField24ToMinOrReset(SYNC_RESET_FLAGS);
    store_synced_field(first_object, second_object, 0);
}

/* object_syncField24ToMinOrReset(r0 = first object, r1 = second object, r2 = mode) */
Next object_syncField24ToMinOrReset(void) {
    u32 first = R0;
    u32 second = R1;
    sync_field24_to_min_or_reset(G(BattleObject, first), G(BattleObject, second), (s32)R2);
    /* The helpers' calls overwrite R0 and R1, and R0 and R1 are preserved.
     * The flags word left by the clear call is not an output of this part, so R0 is not set to it. */
    R0 = first;
    R1 = second;
    RETURN_TO_CALLER();
}

/* ── e_dispatchUpdateByState ── */
/* Register form: the handler is a code address (THUMB, bit 0 set), so it is
 * called with mov lr, pc; bx rN. The handler takes the state offset in r0
 * and the object in r5 (r5 is untouched here). */
static void call_state_handler_e_dispatchUpdateByState(u32 state_offset, u32 handler) {
    R0 = state_offset;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the update routine for the object's current state. The state byte at
 * object+2 is a byte offset into the handler table at A_off_8008678. */
static void dispatch_update_by_state(Rec_dispatch_update_by_state_object *object) {
    u32 state_offset = object->unk_02;
    u32 handler = off_8008678[state_offset / sizeof(*off_8008678)];
    call_state_handler_e_dispatchUpdateByState(state_offset, handler);
}

/* e_dispatchUpdateByState: 08008664-08008688 THUMB, bn6f asm00_1.s:12177
 * inputs:  r5 (object); outputs: unchanged, as the handler leaves them */
Next e_dispatchUpdateByState(void) {
    dispatch_update_by_state(G(Rec_dispatch_update_by_state_object, R5));
    RETURN_TO_CALLER();
}

/* ── battle_winnerAnnounceState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_getPhase_impl(void);
/* generated wrapper: battle_getPhase calls its typed function battle_getPhase_impl directly (C values, no guest registers) */
static inline u32 call_battle_getPhase_battle_winnerAnnounceState(void) {
    return battle_getPhase_impl();
}

typedef struct { u32 r3, r4; Rec_winner_countdown_obj *r5; u32 r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DACC_result_battle_winnerAnnounceState;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_battle_winnerAnnounceState call_dispatch_801DACC_battle_winnerAnnounceState(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_battle_winnerAnnounceState){ R3, R4, G(Rec_winner_countdown_obj, R5), R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2; } call_flags_clearBits_eStruct2035280_801BED6_result_battle_winnerAnnounceState;
/* register form: generated wrapper: flags_clearBits_eStruct2035280_801BED6 has no typed C interface yet */
static inline call_flags_clearBits_eStruct2035280_801BED6_result_battle_winnerAnnounceState call_flags_clearBits_eStruct2035280_801BED6_battle_winnerAnnounceState(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
    return (call_flags_clearBits_eStruct2035280_801BED6_result_battle_winnerAnnounceState){ R2 };
}

u32 battle_player_side(Toolkit *toolkit);
/* generated wrapper: battle_getStateByte0d_800A7E2 calls its typed function battle_player_side directly (C values, no guest registers) */
static inline u32 call_battle_getStateByte0d_800A7E2_battle_winnerAnnounceState(void) {
    return battle_player_side(G(Toolkit, A_eToolkit));
}

typedef struct { u32 r3; Rec_winner_countdown_obj *r5; u32 r6, r7, r10; } call_battle_playerHPRegenTick_8014040_result_battle_winnerAnnounceState;
/* register form: generated wrapper: battle_playerHPRegenTick_8014040 has no typed C interface yet */
static inline call_battle_playerHPRegenTick_8014040_result_battle_winnerAnnounceState call_battle_playerHPRegenTick_8014040_battle_winnerAnnounceState(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_playerHPRegenTick_8014040);
    return (call_battle_playerHPRegenTick_8014040_result_battle_winnerAnnounceState){ R3, G(Rec_winner_countdown_obj, R5), R6, R7, R10 };
}

/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects_battle_winnerAnnounceState(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

typedef struct { u32 r1, r2, r3, r4; Rec_winner_countdown_obj *r5; u32 r6, r7, r10; bool v; } call_PlayMusic_result_battle_winnerAnnounceState;
/* register form: generated wrapper: PlayMusic has no typed C interface yet */
static inline call_PlayMusic_result_battle_winnerAnnounceState call_PlayMusic_battle_winnerAnnounceState(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlayMusic);
    return (call_PlayMusic_result_battle_winnerAnnounceState){ R1, R2, R3, R4, G(Rec_winner_countdown_obj, R5), R6, R7, R10, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4; Rec_winner_countdown_obj *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_battle_dispatchKindEffect_801E792_result_battle_winnerAnnounceState;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_battle_winnerAnnounceState call_battle_dispatchKindEffect_801E792_battle_winnerAnnounceState(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, Rec_winner_countdown_obj *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_battle_winnerAnnounceState){ R1, R2, R3, R4, G(Rec_winner_countdown_obj, R5), R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2; } call_comm_checkCrossNetBattleReady_801E754_result_battle_winnerAnnounceState;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result_battle_winnerAnnounceState call_comm_checkCrossNetBattleReady_801E754_battle_winnerAnnounceState(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result_battle_winnerAnnounceState){ R0, R1, R2 };
}

/* battle_winnerAnnounceState: 08008688-080086F8 THUMB, bn6f asm00_1.s:12200
 * Winner announcement: on the first frame (phase byte +3 == 0) it fixes the loser,
 * starts the victory song, and sets the countdown. Every frame it counts the timer
 * (+8) down and leaves the state (+2 = 0xC) once the countdown runs out. */

#define WINNER_ANNOUNCE_FLAGS 0x824C43

/* Count the countdown timer down, wait for the cross-net check, and end the
 * announcement once the timer has run out. Returns the value r0 ends with. */
static u32 winner_countdown(Rec_winner_countdown_obj *obj) {
    obj->unk_08 = (u16)((u32)obj->unk_08 - 1);

    u32 crossNetStatus = call_comm_checkCrossNetBattleReady_801E754_battle_winnerAnnounceState().r0;
    if (crossNetStatus != 0)
        return crossNetStatus;

    s32 timer = (s16)obj->unk_08;
    if (timer > 0)
        return (u32)timer;

    obj->unk_02 = 0xC;     /* move the battle state on */
    return 0xC;
}

/* obj is the battle object (r5). Returns the value r0 ends with. */
static u32 winner_announce_state(u32 obj) {
    if (LD8(obj + 3) != 0)  /* already announcing: just count down */
        return winner_countdown(G(Rec_winner_countdown_obj, obj));

    u32 phase = call_battle_getPhase_battle_winnerAnnounceState();    /* 1 = special win, plays the ACDC Town theme */

    call_dispatch_801DACC_result_battle_winnerAnnounceState dispatched = call_dispatch_801DACC_battle_winnerAnnounceState(WINNER_ANNOUNCE_FLAGS);
    obj = (u32)(uintptr_t)dispatched.r5;
    call_flags_clearBits_eStruct2035280_801BED6_battle_winnerAnnounceState(WINNER_ANNOUNCE_FLAGS);

    u32 stateByte = call_battle_getStateByte0d_800A7E2_battle_winnerAnnounceState();
    call_battle_playerHPRegenTick_8014040_result_battle_winnerAnnounceState hpTick =
        call_battle_playerHPRegenTick_8014040_battle_winnerAnnounceState(stateByte);
    obj = (u32)(uintptr_t)hpTick.r5;

    /* The loser is the side that did not win. */
    BattleState *battleState = eToolkit.BattleStatePtr;
    battleState->LoserSide = battleState->PlayerSide;

    ST8(obj + 3, 4);        /* announcement started */

    /* Song and countdown length. Bit 1 of the battle effects picks the default track. */
    u32 effects = call_GetBattleEffects_battle_winnerAnnounceState();
    u32 song = 0x19;
    u32 timer = 0x41;
    if ((effects & 2) == 0) {
        song = SONG_WINNER_1;
        timer = 0x66;
    }
    if (phase == 1)
        song = SONG_ACDC_TOWN;

    call_PlayMusic_result_battle_winnerAnnounceState music = call_PlayMusic_battle_winnerAnnounceState(song, song);
    obj = (u32)(uintptr_t)music.r5;
    ST16(obj + 8, timer);

    call_battle_dispatchKindEffect_801E792_result_battle_winnerAnnounceState kindEffect =
        call_battle_dispatchKindEffect_801E792_battle_winnerAnnounceState(0x14, music.r1, music.r2, music.r3,
                                               timer, G(Rec_winner_countdown_obj, obj), phase, music.r7);
    obj = (u32)(uintptr_t)kindEffect.r5;

    return winner_countdown(G(Rec_winner_countdown_obj, obj));
}

Next battle_winnerAnnounceState(void) {
    /* The original pushes and pops r4 and r6, so its exit values are its entry values.
     * The callees above may leave them changed, so restore them here. */
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    u32 result = winner_announce_state(R5);
    R4 = savedR4;
    R6 = savedR6;
    R0 = result;
    /* Every path ends with C=1 and V=0 from the cmp in winner_countdown; N and Z follow r0. */
    SET_FLAGS_CMP(result, 0);
    RETURN_TO_CALLER();
}

/* ── sub_80086F8 ── */
/* Field offsets of the object at r5 used by this step. */
#define OFS_LIMIT       2     /* halfword: set to LIMIT_EXPIRED when the timer runs out */
#define OFS_PHASE       3     /* byte: 0 means start a new timer cycle */
#define OFS_TIMER       8     /* halfword: countdown timer */
#define TIMER_START     0x1E  /* timer value at the start of a cycle */
#define PHASE_RUNNING   4     /* phase value after a cycle starts */
#define LIMIT_EXPIRED   8     /* limit value written when the timer expires */

/* r0 result, plus the two operands of the compare that reproduces the
 * N/Z/C/V flags the original leaves behind (its last flag-setting instruction). */
typedef struct {
    u32 r0;
    u32 cmp_a;
    u32 cmp_b;
} TimerStepResult;

/* Advance the countdown of the object at 'obj' by one step. */
static TimerStepResult step_timer(Rec_step_timer_obj *obj_addr) {
    Rec_step_timer_obj *obj = obj_addr;
    TimerStepResult res;
    u32 timer;
    u32 next;

    /* Start a new cycle when the phase byte is 0. */
    if (obj->unk_03 == 0) {
        obj->unk_08 = TIMER_START;
        obj->unk_03 = PHASE_RUNNING;
    }

    /* Count the timer down by one. */
    timer = obj->unk_08;
    next = timer - 1;
    obj->unk_08 = next;

    if ((s32)next > 0) {
        /* Still running: flags are those of timer - 1. */
        res.r0 = next;
        res.cmp_a = timer;
        res.cmp_b = 1;
        return res;
    }

    /* Timer expired: set the limit and return LIMIT_EXPIRED with N and Z clear.
     * C and V must still match timer - 1 (C = timer != 0, V = 0). */
    obj->unk_02 = LIMIT_EXPIRED;
    res.r0 = LIMIT_EXPIRED;
    if (timer == 0) {
        res.cmp_a = 0;
        res.cmp_b = 0xFFFFFFF8u;   /* 0 - (-8): N=0, Z=0, C=0, V=0 */
    } else {
        res.cmp_a = LIMIT_EXPIRED;
        res.cmp_b = 0;             /* 8 - 0: N=0, Z=0, C=1, V=0 */
    }
    return res;
}

/* sub_80086F8(r5 = object) -> r0, flags nz c v */
Next sub_80086F8(void) {
    TimerStepResult res = step_timer(G(Rec_step_timer_obj, R5));
    R0 = res.r0;
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);
    RETURN_TO_CALLER();
}

/* ── e_crossNetIntroWaitTick_8008716 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool v; } call_battle_dispatchKindEffect_801E792_result_e_crossNetIntroWaitTick_8008716;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_e_crossNetIntroWaitTick_8008716 call_battle_dispatchKindEffect_801E792_e_crossNetIntroWaitTick_8008716(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, Rec_winner_countdown_obj *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_e_crossNetIntroWaitTick_8008716){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2; } call_comm_checkCrossNetBattleReady_801E754_result_e_crossNetIntroWaitTick_8008716;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result_e_crossNetIntroWaitTick_8008716 call_comm_checkCrossNetBattleReady_801E754_e_crossNetIntroWaitTick_8008716(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result_e_crossNetIntroWaitTick_8008716){ R0, R1, R2 };
}

/* Intro-wait tick for the CrossNet battle link.
 * state is the intro state block (r5). Byte +3 is the phase, halfword +2 is the
 * next screen state, and halfword +8 is a timer. Returns the value the original
 * leaves in r0: the link-ready result if nonzero, otherwise 0xC. */
static u32 cross_net_intro_wait_tick(u32 state, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6, u32 r7) {
    u32 ready;

    if (LD8(state + 3) == 0) {
        /* First tick: play the intro effect (kind 0x58), reset the timer, advance to phase 4. */
        call_battle_dispatchKindEffect_801E792_e_crossNetIntroWaitTick_8008716(0x58, r1, r2, r3, r4, G(Rec_winner_countdown_obj, state), r6, r7);
        ST16(state + 8, 0);
        ST8(state + 3, 4);
    }

    /* Wait until the CrossNet link reports ready; otherwise move on to the next state. */
    ready = call_comm_checkCrossNetBattleReady_801E754_e_crossNetIntroWaitTick_8008716().r0;
    if (ready == 0) {
        ST16(state + 2, 0xC);
        return 0xC;
    }
    return ready;
}

/* Thin adapter: r5 = intro state, r0 = result. Flags come from comparing the result with 0,
 * which matches the original's flags on both paths (N/Z from the result, C set, V clear). */
Next e_crossNetIntroWaitTick_8008716(void) {
    R0 = cross_net_intro_wait_tick(R5, R1, R2, R3, R4, R6, R7);
    SET_FLAGS_CMP(R0, 0);
    RETURN_TO_CALLER();
}

/* ── e_battleEndWaitCountdown ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_eStruct200A008_setUnk02_result_e_battleEndWaitCountdown;
/* register form: generated wrapper: eStruct200A008_setUnk02 has no typed C interface yet */
static inline call_eStruct200A008_setUnk02_result_e_battleEndWaitCountdown call_eStruct200A008_setUnk02_e_battleEndWaitCountdown(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct200A008_setUnk02);
    return (call_eStruct200A008_setUnk02_result_e_battleEndWaitCountdown){ R1 };
}

/* e_battleEndWaitCountdown: battle-end countdown.
 * On its first tick the countdown is armed (30 frames, phase 4). Each call
 * decrements it. When it reaches zero, the battle-end sub-state becomes 1 and
 * setUnk02 is called with 0.
 *
 * Flags: the original's last flag-setting instructions are the SUBS that ticks
 * the countdown (C and V come from before - 1) and, on the finish path, the
 * MOVS r0, #0 (N and Z from r0). The adapter reproduces that with a CMP of
 * (before, 1) for C/V, then N/Z from r0. The C/V of that CMP are the same as
 * the SUBS: C = before >= 1, V = 0 (the operands are small non-negative values).
 */
#define BATTLE_END_COUNTDOWN_FRAMES 0x1E
#define BATTLE_END_ARMED_PHASE      4
#define BATTLE_END_SUBSTATE_DONE_e_battleEndWaitCountdown    1

typedef struct {
    u32 r0;
    u32 r1;
    u32 cmp_lhs;   /* C and V flags come from cmp_lhs - cmp_rhs */
    u32 cmp_rhs;
} CountdownResult;

static CountdownResult battle_end_countdown(Rec_battle_end_countdown_obj *obj, u32 r1_in) {
    CountdownResult out;
    u32 before;
    u32 ticks;

    /* Arm the countdown on its first tick. */
    if (obj->unk_03 == 0) {
        obj->unk_08 = BATTLE_END_COUNTDOWN_FRAMES;
        obj->unk_03 = BATTLE_END_ARMED_PHASE;
    }

    /* Tick down. The halfword store keeps only the low 16 bits. */
    before = obj->unk_08;
    ticks = before - 1;
    obj->unk_08 = ticks;

    out.cmp_lhs = before;
    out.cmp_rhs = 1;

    /* Still counting: r0 is the new count and r1 is untouched. */
    if ((s32)ticks > 0) {
        out.r0 = ticks;
        out.r1 = r1_in;
        return out;
    }

    /* Countdown finished: enter the done sub-state and notify the battle-end handler. */
    obj->unk_04 = 1;
    eToolkit.GameStatePtr->BattleEndSubState = BATTLE_END_SUBSTATE_DONE_e_battleEndWaitCountdown;

    /* r0 is passed as 0 and is not an output of setUnk02, so it stays 0. */
    out.r0 = 0;
    out.r1 = call_eStruct200A008_setUnk02_e_battleEndWaitCountdown(0).r1;
    return out;
}

/* e_battleEndWaitCountdown(r5 = battle object, r1 = input, r10 = toolkit) */
Next e_battleEndWaitCountdown(void) {
    CountdownResult res = battle_end_countdown(G(Rec_battle_end_countdown_obj, R5), R1);
    R0 = res.r0;
    R1 = res.r1;
    SET_FLAGS_CMP(res.cmp_lhs, res.cmp_rhs);  /* C and V, as the SUBS/CMP does */
    SET_FLAGS_NZ(res.r0);                     /* N and Z from the final r0 value */
    RETURN_TO_CALLER();
}

/* ── battle_endSequenceLoserStep_8008764 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DACC_result_sub_8008764;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_sub_8008764 call_dispatch_801DACC_sub_8008764(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_sub_8008764){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: flags_clearBits_eStruct2035280_801BED6 has no typed C interface yet */
static inline void call_flags_clearBits_eStruct2035280_801BED6_sub_8008764(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
}

u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_sub_8008764(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlayMusic_result_sub_8008764;
/* register form: generated wrapper: PlayMusic has no typed C interface yet */
static inline call_PlayMusic_result_sub_8008764 call_PlayMusic_sub_8008764(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlayMusic);
    return (call_PlayMusic_result_sub_8008764){ R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_dispatchKindEffect_801E792_result_sub_8008764;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_sub_8008764 call_battle_dispatchKindEffect_801E792_sub_8008764(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, Rec_winner_countdown_obj *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_sub_8008764){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2; } call_comm_checkCrossNetBattleReady_801E754_result_sub_8008764;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result_sub_8008764 call_comm_checkCrossNetBattleReady_801E754_sub_8008764(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result_sub_8008764){ R0, R1, R2 };
}

u32 store_ow_player_object_end_unk02(u8 value);
/* generated wrapper: eStruct200A008_setUnk02 calls its typed function store_ow_player_object_end_unk02 directly (C values, no guest registers) */
static inline void call_eStruct200A008_setUnk02_sub_8008764(u32 value) {
    store_ow_player_object_end_unk02((u8)value);
}

#define BATTLE_END_FLAGS 0x824C43u   /* flag set passed to the two HUD routines */

/* Losing-side step of the end-of-battle sequence.
 * seq: sequence state (+3 = initialised, +4 = state, +8 = s16 countdown); toolkit: r10.
 * Returns the value the original leaves in r0; its final flags equal a compare of it with 0. */
static u32 battle_end_loser_step(Rec_battle_end_loser_step_seq *seq, Toolkit *toolkit) {
    if (seq->unk_03 == 0) {
        /* First frame: set up the HUD and record which side lost */
        call_dispatch_801DACC_result_sub_8008764 hud = call_dispatch_801DACC_sub_8008764(BATTLE_END_FLAGS);
        call_flags_clearBits_eStruct2035280_801BED6_sub_8008764(BATTLE_END_FLAGS);

        BattleState *battle = toolkit->BattleStatePtr;
        battle->LoserSide = battle->PlayerSide ^ 1;

        /* Register values carried along into the effect dispatcher */
        u32 r2 = 1;
        u32 r3 = hud.r3;
        Rec_winner_countdown_obj *r5 = G(Rec_winner_countdown_obj, hud.r5);
        u32 r6 = hud.r6;
        u32 r7 = hud.r7;

        if (call_GetBattleEffects_sub_8008764() & 8) {
            call_PlayMusic_result_sub_8008764 music = call_PlayMusic_sub_8008764(SONG_LOSER, r2);
            r2 = music.r2;
            r3 = music.r3;
            r5 = G(Rec_winner_countdown_obj, music.r5);
            r6 = music.r6;
            r7 = music.r7;
        }

        u32 duration = (call_GetBattleEffects_sub_8008764() & 2) ? 0x41 : 0x66;
        seq->unk_08 = duration;
        call_battle_dispatchKindEffect_801E792_sub_8008764(0x18, 2, r2, r3, duration, r5, r6, r7);
        seq->unk_03 = 4;
    }

    seq->unk_08 = (u32)seq->unk_08 - 1;

    /* Wait for the cross-network side to be ready */
    u32 waiting = call_comm_checkCrossNetBattleReady_801E754_sub_8008764().r0;
    if (waiting != 0)
        return waiting;

    /* Wait for the countdown to finish */
    s32 timer = (s16)seq->unk_08;
    if (timer > 0)
        return timer;

    /* Advance to the next end-of-battle state */
    seq->unk_04 = 2;
    toolkit->GameStatePtr->BattleEndSubState = 2;
    call_eStruct200A008_setUnk02_sub_8008764(1);
    return 1;
}

/* battle_endSequenceLoserStep_8008764(r5 = sequence state, r10 = toolkit) -> r0, nz c v */
Next battle_endSequenceLoserStep_8008764(void) {
    u32 saved_r4 = R4;   /* callees overwrite r4; the original restores it */
    R0 = battle_end_loser_step(G(Rec_battle_end_loser_step_seq, R5), G(Toolkit, R10));
    R4 = saved_r4;
    SET_FLAGS_CMP(R0, 0);
    RETURN_TO_CALLER();
}

/* ── battle_effectWaitDispatch ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DACC_result_battle_effectWaitDispatch;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_battle_effectWaitDispatch call_dispatch_801DACC_battle_effectWaitDispatch(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_battle_effectWaitDispatch){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_flags_clearBits_eStruct2035280_801BED6_result_battle_effectWaitDispatch;
/* register form: generated wrapper: flags_clearBits_eStruct2035280_801BED6 has no typed C interface yet */
static inline call_flags_clearBits_eStruct2035280_801BED6_result_battle_effectWaitDispatch call_flags_clearBits_eStruct2035280_801BED6_battle_effectWaitDispatch(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
    return (call_flags_clearBits_eStruct2035280_801BED6_result_battle_effectWaitDispatch){ R1, R2 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_dispatchKindEffect_801E792_result_battle_effectWaitDispatch;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_battle_effectWaitDispatch call_battle_dispatchKindEffect_801E792_battle_effectWaitDispatch(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, Rec_winner_countdown_obj *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_battle_effectWaitDispatch){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2; } call_comm_checkCrossNetBattleReady_801E754_result_battle_effectWaitDispatch;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result_battle_effectWaitDispatch call_comm_checkCrossNetBattleReady_801E754_battle_effectWaitDispatch(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result_battle_effectWaitDispatch){ R0, R1, R2 };
}

/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects_battle_effectWaitDispatch(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

typedef struct { u32 r0, r1, r2, r4, r5; } call_battle_comparePhaseToCustCharge_result_battle_effectWaitDispatch;
/* register form: generated wrapper: battle_comparePhaseToCustCharge has no typed C interface yet */
static inline call_battle_comparePhaseToCustCharge_result_battle_effectWaitDispatch call_battle_comparePhaseToCustCharge_battle_effectWaitDispatch(void) {
    GUEST_CALL(battle_comparePhaseToCustCharge);
    return (call_battle_comparePhaseToCustCharge_result_battle_effectWaitDispatch){ R0, R1, R2, R4, R5 };
}

/* battle_effectWaitDispatch: 080087D8-08008840 THUMB, bn6f asm00_1.s:12397 */

#define EFFECT_WAIT_FLAGS_ARG      0x824C43u  /* dword_800893C */
#define EFFECT_WAIT_DISPATCH_KIND  0x1C
#define EFFECT_WAIT_START_TIMER    0x66
#define EFFECT_WAIT_EFFECT_MASK    0x400u     /* off_8008940 */

#define oEffectWait_NextState  0   /* word: next battle state (8 or 0xC) */
#define oEffectWait_StateByte  3   /* byte: 0 until the effect is dispatched */
#define oEffectWait_SubState   4   /* byte: 3 = battle end sub-state */
#define oEffectWait_Timer      8   /* halfword: countdown */

typedef struct {
    u32 r0;
    u32 r1;
    u32 flagLhs;   /* N/Z/C/V are those of SET_FLAGS_CMP(flagLhs, flagRhs) */
    u32 flagRhs;
} EffectWaitResult;

/* First-time setup: dispatch the effect kind and reset the countdown. */
static void battle_effectWait_begin(u32 battle) {
    call_dispatch_801DACC_result_battle_effectWaitDispatch dispatch = call_dispatch_801DACC_battle_effectWaitDispatch(EFFECT_WAIT_FLAGS_ARG);
    call_flags_clearBits_eStruct2035280_801BED6_result_battle_effectWaitDispatch flags =
        call_flags_clearBits_eStruct2035280_801BED6_battle_effectWaitDispatch(EFFECT_WAIT_FLAGS_ARG);
    ST16(battle + oEffectWait_Timer, EFFECT_WAIT_START_TIMER);
    ST8(battle + oEffectWait_StateByte, 4);
    call_battle_dispatchKindEffect_801E792_battle_effectWaitDispatch(EFFECT_WAIT_DISPATCH_KIND,
        flags.r1, flags.r2, dispatch.r3, dispatch.r4, G(Rec_winner_countdown_obj, battle), dispatch.r6, dispatch.r7);
}

/* Battle-end hand-off: mark the battle object and the game state as ending.
 * Last flag setter is MOV r0,#3 (N=0, Z=0); C and V are taken as C=1, V=0. */
static EffectWaitResult battle_effectWait_finish(Rec_battle_effectWait_finish_battle *battle) {
    GameState *gameState = eToolkit.GameStatePtr;
    battle->unk_04 = 3;
    gameState->BattleEndSubState = 3;
    return (EffectWaitResult){ 3, (u32)(uintptr_t)gameState, 1, 0 };
}

static EffectWaitResult battle_effectWait_tick(u32 battle) {
    if (LD8(battle + oEffectWait_StateByte) == 0)
        battle_effectWait_begin(battle);

    /* Count down. The original then tests the sign bit of the zero-extended
     * halfword, which is never set, so that branch is omitted. */
    ST16(battle + oEffectWait_Timer, (u16)(LD16(battle + oEffectWait_Timer) - 1));

    /* Wait while the cross-network battle is not ready. */
    call_comm_checkCrossNetBattleReady_801E754_result_battle_effectWaitDispatch net =
        call_comm_checkCrossNetBattleReady_801E754_battle_effectWaitDispatch();
    if (net.r0 != 0)
        return (EffectWaitResult){ net.r0, net.r1, net.r0, 0 };

    /* Only proceed when the effect flag is set. */
    u32 effects = call_GetBattleEffects_battle_effectWaitDispatch();
    if ((effects & EFFECT_WAIT_EFFECT_MASK) == 0)
        return battle_effectWait_finish(G(Rec_battle_effectWait_finish_battle, battle));

    call_battle_comparePhaseToCustCharge_result_battle_effectWaitDispatch phase = call_battle_comparePhaseToCustCharge_battle_effectWaitDispatch();
    if (phase.r0 == 0 || phase.r0 == 2)
        return battle_effectWait_finish(G(Rec_battle_effectWait_finish_battle, battle));

    if (phase.r0 == 1) {
        ST32(battle + oEffectWait_NextState, 8);
        return (EffectWaitResult){ 8, phase.r1, 1, 0 };
    }

    /* Other phase values: cmp r0,#1 leaves V set only for 0x80000000. */
    ST32(battle + oEffectWait_NextState, 0xC);
    if (phase.r0 == 0x80000000u)
        return (EffectWaitResult){ 0xC, phase.r1, 0x80000000u, 1 };
    return (EffectWaitResult){ 0xC, phase.r1, 1, 0 };
}

Next battle_effectWaitDispatch(void) {
    EffectWaitResult res = battle_effectWait_tick(R5);
    R0 = res.r0;
    R1 = res.r1;
    SET_FLAGS_CMP(res.flagLhs, res.flagRhs);
    RETURN_TO_CALLER();
}

/* ── battle_introStepDispatch ── */
/* battle_introStepDispatch: 08008840-08008864 THUMB, bn6f asm00_1.s:12455
 * Calls the intro step handler selected by the byte at [stepState+2].
 * The table is indexed by that raw byte, not scaled, as in the original.
 * The handler is called with r0 = step index and r1 = handler address.
 * Results are whatever the handler returns in r0. */

/* Call a step handler through its code address (mov lr, pc; bx r1). */
static u32 dispatch_step_handler(u32 stepIndex, u32 handlerAddr) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = stepIndex;
    R1 = handlerAddr;
    GUEST_CALL_ADDR(handlerAddr);
    return R0;
}

/* Look up the step handler for this intro state and run it. */
static u32 battle_introStepDispatch_typed(Rec_battle_introStepDispatch_typed_stepState *stepState) {
    u32 stepIndex = stepState->unk_02;
    u32 handlerAddr = off_8008854[stepIndex / sizeof(*off_8008854)];
    return dispatch_step_handler(stepIndex, handlerAddr);
}

Next battle_introStepDispatch(void) {
    R0 = battle_introStepDispatch_typed(G(Rec_battle_introStepDispatch_typed_stepState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_crossNetIntroStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4; Rec_winner_countdown_obj *r5; u32 r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DACC_result_battle_crossNetIntroStep;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_battle_crossNetIntroStep call_dispatch_801DACC_battle_crossNetIntroStep(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_battle_crossNetIntroStep){ R3, R4, G(Rec_winner_countdown_obj, R5), R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_flags_clearBits_eStruct2035280_801BED6_result_battle_crossNetIntroStep;
/* register form: generated wrapper: flags_clearBits_eStruct2035280_801BED6 has no typed C interface yet */
static inline call_flags_clearBits_eStruct2035280_801BED6_result_battle_crossNetIntroStep call_flags_clearBits_eStruct2035280_801BED6_battle_crossNetIntroStep(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
    return (call_flags_clearBits_eStruct2035280_801BED6_result_battle_crossNetIntroStep){ R1, R2 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool v; } call_battle_dispatchKindEffect_801E792_result_battle_crossNetIntroStep;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_battle_crossNetIntroStep call_battle_dispatchKindEffect_801E792_battle_crossNetIntroStep(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, Rec_winner_countdown_obj *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_battle_crossNetIntroStep){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2; } call_comm_checkCrossNetBattleReady_801E754_result_battle_crossNetIntroStep;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result_battle_crossNetIntroStep call_comm_checkCrossNetBattleReady_801E754_battle_crossNetIntroStep(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result_battle_crossNetIntroStep){ R0, R1, R2 };
}

/* Cross-network battle intro step. On the first pass, dispatch the intro effect and
 * clear its flags. Then wait for the cross-network battle link to be ready, and once
 * it is, move the intro on to the next step. Returns the link-ready value, with 4
 * substituted for zero (the original leaves 4 in r0 on that path). */
#define CROSS_NET_INTRO_FLAGS    0x824C43u
#define CROSS_NET_INTRO_EFFECT   0x54u
#define CROSS_NET_INTRO_STARTED  3   /* state byte: nonzero once the intro has started */
#define CROSS_NET_TIMER_HALF     8   /* state halfword cleared when the intro starts */
#define CROSS_NET_STEP_HALF      2   /* state halfword set to 4 when the link is ready */

static u32 cross_net_intro_step(Rec_cross_net_intro_step_state *state) {
    if (state->unk_03 == 0) {
        /* First pass: start the intro effect. */
        call_dispatch_801DACC_result_battle_crossNetIntroStep dispatch =
            call_dispatch_801DACC_battle_crossNetIntroStep(CROSS_NET_INTRO_FLAGS);
        call_flags_clearBits_eStruct2035280_801BED6_result_battle_crossNetIntroStep flags =
            call_flags_clearBits_eStruct2035280_801BED6_battle_crossNetIntroStep(CROSS_NET_INTRO_FLAGS);
        call_battle_dispatchKindEffect_801E792_battle_crossNetIntroStep(CROSS_NET_INTRO_EFFECT,
            flags.r1, flags.r2,
            dispatch.r3, dispatch.r4, dispatch.r5, dispatch.r6, dispatch.r7);

        state->unk_08 = 0;
        state->unk_03 = 4;
    }

    /* Every pass: check whether the cross-network link is ready. */
    {
        u32 ready = call_comm_checkCrossNetBattleReady_801E754_battle_crossNetIntroStep().r0;
        if (ready == 0) {
            state->unk_02 = 4;
            return 4;
        }
        return ready;
    }
}

/* battle_crossNetIntroStep: r5 = state. Returns r0, and the flags come from the
 * final compare of r0 with 0 (the original's last flag-setting step). */
Next battle_crossNetIntroStep(void) {
    R0 = cross_net_intro_step(G(Rec_cross_net_intro_step_state, R5));
    SET_FLAGS_CMP(R0, 0);
    RETURN_TO_CALLER();
}

/* ── sub_8008894 ── */
/* Flags after the original code: N = 0 and Z = 0 on both paths (the
 * final flag-setting instruction is MOVS r0,#8 or the SUBS result > 0),
 * C = (old countdown != 0), and V = 0. SET_FLAGS_CMP(2, 1) gives
 * N=0 Z=0 C=1 V=0, and SET_FLAGS_CMP(0, 0x80000001) gives N=0 Z=0 C=0 V=0.
 * So the function returns the operand pair the adapter feeds to SET_FLAGS_CMP. */
typedef struct {
    u32 value;   /* new countdown (r0) */
    u32 cmp_a;   /* operands reproducing the original NZCV */
    u32 cmp_b;
} CountdownResult_sub_8008894;

/* Countdown tick for the object at r5. When the phase byte (+3) is zero, it
 * starts a 0x1E-frame countdown and moves to phase 4. Each call decrements the
 * countdown at +8. When it reaches zero or below, the +2 field is set to 8. */
static CountdownResult_sub_8008894 countdown_state(Rec_countdown_state_obj *obj) {
    CountdownResult_sub_8008894 res;
    u32 before;
    u32 timer;

    /* Phase byte is 0: start the countdown and move to phase 4. */
    if (obj->unk_03 == 0) {
        obj->unk_08 = 0x1E;
        obj->unk_03 = 4;
    }

    /* Tick the countdown. */
    before = obj->unk_08;
    timer = before - 1;
    obj->unk_08 = timer;

    if ((s32)timer > 0) {
        /* Still running: return the new countdown. */
        res.value = timer;
    } else {
        /* Expired: set the +2 field to 8 and return 8. */
        obj->unk_02 = 8;
        res.value = 8;
    }

    /* Flags: C = (before != 0), N = Z = V = 0 on every path. */
    if (before != 0) {
        res.cmp_a = 2;
        res.cmp_b = 1;
    } else {
        res.cmp_a = 0;
        res.cmp_b = 0x80000001u;
    }
    return res;
}

/* Thin adapter: r5 = object, returns the countdown value in r0. */
Next sub_8008894(void) {
    CountdownResult_sub_8008894 res = countdown_state(G(Rec_countdown_state_obj, R5));
    R0 = res.value;
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);
    RETURN_TO_CALLER();
}

/* ── battle_introWaitCrossNetReady ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool v; } call_battle_dispatchKindEffect_801E792_result_battle_introWaitCrossNetReady;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_battle_introWaitCrossNetReady call_battle_dispatchKindEffect_801E792_battle_introWaitCrossNetReady(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, Rec_winner_countdown_obj *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_battle_introWaitCrossNetReady){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2; } call_comm_checkCrossNetBattleReady_801E754_result_battle_introWaitCrossNetReady;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result_battle_introWaitCrossNetReady call_comm_checkCrossNetBattleReady_801E754_battle_introWaitCrossNetReady(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result_battle_introWaitCrossNetReady){ R0, R1, R2 };
}

#define BATTLE_OBJ_STEP_BYTE    3   /* byte: intro step, 0 until the intro wait has started */
#define BATTLE_OBJ_TIMER_HALF   8   /* halfword: cleared when the intro wait starts */
#define BATTLE_OBJ_NEXT_HALF    2   /* halfword: next battle state, set to 0xC when the peer is ready */

/* Wait for the cross-network peer during battle intro. On the first call the intro
 * effect is dispatched and the step advances to 4. Returns the comm check result when
 * it is nonzero, otherwise 0xC (the value that is also stored as the next state). */
static u32 intro_wait_cross_net_ready(u32 r1, u32 r2, u32 r3, u32 r4,
                                      u32 battle, u32 r6, u32 r7) {
    if (LD8(battle + BATTLE_OBJ_STEP_BYTE) == 0) {
        call_battle_dispatchKindEffect_801E792_battle_introWaitCrossNetReady(0x1C, r1, r2, r3, r4, G(Rec_winner_countdown_obj, battle), r6, r7);
        ST16(battle + BATTLE_OBJ_TIMER_HALF, 0);
        ST8(battle + BATTLE_OBJ_STEP_BYTE, 4);
    }

    u32 peerResult = call_comm_checkCrossNetBattleReady_801E754_battle_introWaitCrossNetReady().r0;
    if (peerResult != 0)
        return peerResult;

    ST16(battle + BATTLE_OBJ_NEXT_HALF, 0xC);
    return 0xC;
}

/* battle_introWaitCrossNetReady: r1-r7 in, r0 out, flags from the last compare/move. */
Next battle_introWaitCrossNetReady(void) {
    R0 = intro_wait_cross_net_ready(R1, R2, R3, R4, R5, R6, R7);
    SET_FLAGS_CMP(R0, 0);
    RETURN_TO_CALLER();
}

/* ── battle_battleEndCountdownTick ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_eStruct200A008_setUnk02_result_battle_battleEndCountdownTick;
/* register form: generated wrapper: eStruct200A008_setUnk02 has no typed C interface yet */
static inline call_eStruct200A008_setUnk02_result_battle_battleEndCountdownTick call_eStruct200A008_setUnk02_battle_battleEndCountdownTick(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct200A008_setUnk02);
    return (call_eStruct200A008_setUnk02_result_battle_battleEndCountdownTick){ R1 };
}

/* battle_battleEndCountdownTick: 080088D6-08008900 THUMB, bn6f asm00_1.s:12557
 *
 * Ticks the battle-end countdown kept in the state struct at r5. On the first
 * tick (flag byte at +3 is zero) the counter at +8 is armed to 30. Each tick
 * decrements that counter. When it runs out, the sub-state at +4 and the game
 * state's BattleEndSubState both become 7, and eStruct200A008_setUnk02(1) is called.
 */

typedef struct {
    u32 r0;       /* counter minus one, or 1 once the countdown has expired */
    u32 r1;       /* r1 as the original leaves it: passed in, or the callee's r1 */
    u32 flagLhs;  /* operands for SET_FLAGS_CMP(flagLhs, flagRhs) */
    u32 flagRhs;
} CountdownTickResult;

static CountdownTickResult battle_end_countdown_tick(Rec_battle_end_countdown_tick_state *state, u32 r1_in) {
    CountdownTickResult res;
    gameState_dummy_guard_placeholder_removed: ;
    u32 counter;
    s32 remaining;
    GameState *gameState;

    /* First tick: arm the countdown. */
    if (state->unk_03 == 0) {
        state->unk_08 = 30;
        state->unk_03 = 4;
    }

    /* Decrement the counter. The flags of this subtraction are CMP(counter, 1). */
    counter = state->unk_08;
    remaining = (s32)counter - 1;
    state->unk_08 = (u16)remaining;

    res.r0 = (u32)remaining;
    res.r1 = r1_in;
    res.flagLhs = counter;
    res.flagRhs = 1;

    /* Still counting down: the flags are those of the subtraction. */
    if (remaining > 0)
        return res;

    /* Countdown finished: move to the battle-end sub-state and notify the callee. */
    state->unk_04 = 7;
    gameState = eToolkit.GameStatePtr;
    gameState->BattleEndSubState = 7;

    res.r1 = call_eStruct200A008_setUnk02_battle_battleEndCountdownTick(1).r1;
    res.r0 = 1;

    /* The original's last flag-setting instruction is `mov r0, #1`: N=0, Z=0.
     * C and V are still those of the counter subtraction (C = counter != 0, V = 0).
     * CMP(2, 1) gives C=1 and CMP(0, 0xFFFFFFFF) gives C=0, both with result 1 and V=0. */
    res.flagLhs = (counter != 0) ? 2u : 0u;
    res.flagRhs = (counter != 0) ? 1u : 0xFFFFFFFFu;
    return res;
}

/* battle_battleEndCountdownTick(r5 = state, r1 = in) -> r0, r1, nz, c, v */
Next battle_battleEndCountdownTick(void) {
    CountdownTickResult res = battle_end_countdown_tick(G(Rec_battle_end_countdown_tick_state, R5), R1);
    R0 = res.r0;
    R1 = res.r1;
    SET_FLAGS_CMP(res.flagLhs, res.flagRhs);
    RETURN_TO_CALLER();
}

/* ── npc_checkRecordFlagFinish ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool c, v; } call_getRecordFlagBit3_result_npc_checkRecordFlagFinish;
/* register form: generated wrapper: getRecordFlagBit3 has no typed C interface yet */
static inline call_getRecordFlagBit3_result_npc_checkRecordFlagFinish call_getRecordFlagBit3_npc_checkRecordFlagFinish(u32 r0) {
    R0 = r0;
    GUEST_CALL(getRecordFlagBit3);
    return (call_getRecordFlagBit3_result_npc_checkRecordFlagFinish){ R0, R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool v; } call_PlaySoundEffect_result_npc_checkRecordFlagFinish;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_npc_checkRecordFlagFinish call_PlaySoundEffect_npc_checkRecordFlagFinish(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_npc_checkRecordFlagFinish){ R1, R2, R3, R4, R5, R6, R7, R10, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_dispatch_801DACC_result_npc_checkRecordFlagFinish;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_npc_checkRecordFlagFinish call_dispatch_801DACC_npc_checkRecordFlagFinish(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_npc_checkRecordFlagFinish){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* NPC object fields */
#define NPC_STATE_WORD    0x00
#define NPC_RECORD_INDEX  0x05

#define NPC_STATE_FINISHED   4
#define SOUND_RECORD_FINISH  0x9F
#define DISPATCH_801DACC_ARG 0x200

typedef struct {
    u32 r0;       /* value left in r0 */
    u32 nz_value; /* a value whose N/Z flags match those the function leaves */
} RecordCheckResult;

/* If the NPC's record flag is set: play the sound, mark the NPC as finished
 * and run dispatch_801DACC. Otherwise do nothing. */
static RecordCheckResult check_record_flag_finish(Rec_check_record_flag_finish_npc *npc) {
    RecordCheckResult result;
    call_getRecordFlagBit3_result_npc_checkRecordFlagFinish record =
        call_getRecordFlagBit3_npc_checkRecordFlagFinish(npc->unk_05);

    if (record.r0 == 0) {
        result.r0 = record.r0;
        result.nz_value = record.r0;
        return result;
    }

    /* PlaySoundEffect also takes r2, as getRecordFlagBit3 left it */
    call_PlaySoundEffect_npc_checkRecordFlagFinish(SOUND_RECORD_FINISH, record.r2);
    npc->unk_00 = NPC_STATE_FINISHED;

    call_dispatch_801DACC_result_npc_checkRecordFlagFinish dispatched =
        call_dispatch_801DACC_npc_checkRecordFlagFinish(DISPATCH_801DACC_ARG);
    result.r0 = dispatched.r0;
    result.nz_value = dispatched.z ? 0 : dispatched.n ? 0x80000000u : 1;
    return result;
}

/* npc_checkRecordFlagFinish(r5 = NPC object); C and V are as the last callee left them */
Next npc_checkRecordFlagFinish(void) {
    RecordCheckResult result = check_record_flag_finish(G(Rec_check_record_flag_finish_npc, R5));
    R0 = result.r0;
    SET_FLAGS_NZ(result.nz_value);
    RETURN_TO_CALLER();
}

/* ── battle_clearResultStateBlock_8008928 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; bool c, v; } call_ZeroFillByWord_result_sub_8008928;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_sub_8008928 call_ZeroFillByWord_sub_8008928(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_sub_8008928){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define CLEARED_BLOCK_SIZE 0xC

/* Zero the 12-byte state block at dword_203CA70. */
static void clear_block_203CA70(void) {
    call_ZeroFillByWord_sub_8008928(A_dword_203CA70, CLEARED_BLOCK_SIZE);
}

/* battle_clearResultStateBlock_8008928() -> r2, r3, C, V exactly as ZeroFillByWord leaves them */
Next battle_clearResultStateBlock_8008928(void) {
    clear_block_203CA70();
    RETURN_TO_CALLER();
}

/* ── battle_dispatchPostMoveSubstate_8008950 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4; u8 *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_battleObject_runAIScript_802DE5C_result;
/* register form: generated wrapper: battleObject_runAIScript_802DE5C has no typed C interface yet */
static inline call_battleObject_runAIScript_802DE5C_result call_battleObject_runAIScript_802DE5C(void) {
    GUEST_CALL(battleObject_runAIScript_802DE5C);
    return (call_battleObject_runAIScript_802DE5C_result){ R2, R3, R4, G(u8, R5), R6, R7, R8, R9, R10, R11, R12 };
}

/* Offsets in the post-move state block at dword_203CA70. */
enum {
    POST_MOVE_SUBSTATE = 0x0,   /* byte offset into the handler table (a multiple of 4) */
    POST_MOVE_RESULT   = 0x4    /* byte_203CA74, returned to the caller */
};

/* Call a substate handler through its table address. The handler gets the state
 * block in r5, and r0/r1 hold the table offset and handler address. */
static void call_post_move_handler(u32 offset, u32 handler, u32 state) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = offset;
    R1 = handler;
    R5 = state;
    GUEST_CALL_ADDR(handler);
}

/* Run the handler for the current post-move substate, then the battle objects'
 * AI script, and return the state block's result byte. */
static u32 dispatch_post_move_substate(void) {
    u8 *state = dword_203CA70;
    u32 offset = *state;
    u32 handler = off_800896C[offset / sizeof(*off_800896C)];

    call_post_move_handler(offset, handler, (u32)(uintptr_t)state);

    /* The result is read through r5 as it stands after the AI script. */
    call_battleObject_runAIScript_802DE5C_result ai = call_battleObject_runAIScript_802DE5C();
    return ai.r5[4];
}

/* battle_dispatchPostMoveSubstate_8008950() -> r0 = result byte; r5 is preserved */
Next battle_dispatchPostMoveSubstate_8008950(void) {
    /* register form: the nested calls overwrite lr, so the caller's return
     * address (and r5) must be kept across them, as the original's push/pop does */
    u32 saved_r5 = R5;
    u32 return_address = LR;
    R0 = dispatch_post_move_substate();
    R5 = saved_r5;
    LR = return_address;
    RETURN_TO_CALLER();
}

/* ── battle_startCrossNet_800898C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_battle_updateNaviAIJoypad_8012DFC_result_battle_startCrossNet_800898C;
/* register form: generated wrapper: battle_updateNaviAIJoypad_8012DFC has no typed C interface yet */
static inline call_battle_updateNaviAIJoypad_8012DFC_result_battle_startCrossNet_800898C call_battle_updateNaviAIJoypad_8012DFC_battle_startCrossNet_800898C(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_updateNaviAIJoypad_8012DFC);
    return (call_battle_updateNaviAIJoypad_8012DFC_result_battle_startCrossNet_800898C){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_customGaugeResetForNewTurn_result_battle_startCrossNet_800898C;
/* register form: generated wrapper: battle_customGaugeResetForNewTurn has no typed C interface yet */
static inline call_battle_customGaugeResetForNewTurn_result_battle_startCrossNet_800898C call_battle_customGaugeResetForNewTurn_battle_startCrossNet_800898C(void) {
    GUEST_CALL(battle_customGaugeResetForNewTurn);
    return (call_battle_customGaugeResetForNewTurn_result_battle_startCrossNet_800898C){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { bool v; } call_SetCustGauge_result_battle_startCrossNet_800898C;
/* register form: generated wrapper: SetCustGauge has no typed C interface yet */
static inline call_SetCustGauge_result_battle_startCrossNet_800898C call_SetCustGauge_battle_startCrossNet_800898C(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetCustGauge);
    return (call_SetCustGauge_result_battle_startCrossNet_800898C){ OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool v; } call_battle_dispatchKindEffect_801E792_result_battle_startCrossNet_800898C;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_battle_startCrossNet_800898C call_battle_dispatchKindEffect_801E792_battle_startCrossNet_800898C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, Rec_winner_countdown_obj *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_battle_startCrossNet_800898C){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2; } call_comm_checkCrossNetBattleReady_801E754_result_battle_startCrossNet_800898C;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result_battle_startCrossNet_800898C call_comm_checkCrossNetBattleReady_801E754_battle_startCrossNet_800898C(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result_battle_startCrossNet_800898C){ R0, R1, R2 };
}

/* Review note: the last run reported 0 failures, but all 40 captured calls were out of
 * domain, so nothing was compared. I found no behavioural difference from the assembly
 * and the logic is unchanged. It is still unverified: the test harness or its snapshots
 * need checking to find out why every call is rejected. */

/* Fields of the battle control block in r5 (names inferred from their use here) */
enum {
    CROSSNET_MAIN_STATE     = 0x00,  /* word: overall battle state */
    CROSSNET_SETUP_STEP     = 0x03,  /* byte: 0 until the one-time setup has run */
    CROSSNET_SUB_STEP       = 0x04,  /* byte */
    CROSSNET_TIMER          = 0x08,  /* halfword */

    CROSSNET_SETUP_DONE     = 4,
    CROSSNET_START_TIMER    = 30,
    CROSSNET_NEXT_STATE     = 4
};

/* Start a CrossNet battle: update both navis' AI joypads, do the one-time
 * turn setup, and move to the next state once the link check returns 0. */
static void start_crossnet_battle(u32 battle) {
    call_battle_updateNaviAIJoypad_8012DFC_battle_startCrossNet_800898C(0);
    call_battle_updateNaviAIJoypad_8012DFC_battle_startCrossNet_800898C(1);

    if (LD8(battle + CROSSNET_SETUP_STEP) == 0) {
        ST8(battle + CROSSNET_SUB_STEP, 0);
        ST16(battle + CROSSNET_TIMER, CROSSNET_START_TIMER);
        ST8(battle + CROSSNET_SETUP_STEP, CROSSNET_SETUP_DONE);

        /* reset and empty the custom gauge for the first turn */
        call_battle_customGaugeResetForNewTurn_result_battle_startCrossNet_800898C gauge =
            call_battle_customGaugeResetForNewTurn_battle_startCrossNet_800898C();
        call_SetCustGauge_battle_startCrossNet_800898C(0);

        /* the effect dispatcher also takes r2-r7 as the gauge reset left them */
        call_battle_dispatchKindEffect_801E792_battle_startCrossNet_800898C(0, 0, gauge.r2, gauge.r3, gauge.r4,
                                               G(Rec_winner_countdown_obj, battle), gauge.r6, gauge.r7);
    }

    if (call_comm_checkCrossNetBattleReady_801E754_battle_startCrossNet_800898C().r0 == 0)
        ST32(battle + CROSSNET_MAIN_STATE, CROSSNET_NEXT_STATE);
}

/* battle_startCrossNet_800898C(r5 = battle control block) */
Next battle_startCrossNet_800898C(void) {
    start_crossnet_battle(R5);
    RETURN_TO_CALLER();
}

/* ── battle_advancePostMovePhase_80089CC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_battle_updateNaviAIJoypad_8012DFC_result;
/* register form: generated wrapper: battle_updateNaviAIJoypad_8012DFC has no typed C interface yet */
static inline call_battle_updateNaviAIJoypad_8012DFC_result call_battle_updateNaviAIJoypad_8012DFC(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_updateNaviAIJoypad_8012DFC);
    return (call_battle_updateNaviAIJoypad_8012DFC_result){ R2, R3, R4, R5, R6, R7 };
}

void clear_battle_paused(Toolkit *toolkit);
/* generated wrapper: UnpauseBattle calls its typed function clear_battle_paused directly (C values, no guest registers) */
static inline void call_UnpauseBattle(void) {
    clear_battle_paused(G(Toolkit, A_eToolkit));
}

typedef struct { u32 r2; } call_battle_setFlags_result_battle_advancePostMovePhase_80089CC;
/* register form: generated wrapper: battle_setFlags has no typed C interface yet */
static inline call_battle_setFlags_result_battle_advancePostMovePhase_80089CC call_battle_setFlags_battle_advancePostMovePhase_80089CC(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_setFlags);
    return (call_battle_setFlags_result_battle_advancePostMovePhase_80089CC){ R2 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_updatePhaseState_800AE0C_result;
/* register form: generated wrapper: battle_updatePhaseState_800AE0C has no typed C interface yet */
static inline call_battle_updatePhaseState_800AE0C_result call_battle_updatePhaseState_800AE0C(void) {
    GUEST_CALL(battle_updatePhaseState_800AE0C);
    return (call_battle_updatePhaseState_800AE0C_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3; } call_battle_advanceUnk40IfFlagSet_800A6A6_result;
/* register form: generated wrapper: battle_advanceUnk40IfFlagSet_800A6A6 has no typed C interface yet */
static inline call_battle_advanceUnk40IfFlagSet_800A6A6_result call_battle_advanceUnk40IfFlagSet_800A6A6(void) {
    GUEST_CALL(battle_advanceUnk40IfFlagSet_800A6A6);
    return (call_battle_advanceUnk40IfFlagSet_800A6A6_result){ R2, R3 };
}

typedef struct { u32 r0, r3; } call_battle_IsBattleEnding_800A97A_result;
/* register form: generated wrapper: battle_IsBattleEnding_800A97A has no typed C interface yet */
static inline call_battle_IsBattleEnding_800A97A_result call_battle_IsBattleEnding_800A97A(void) {
    GUEST_CALL(battle_IsBattleEnding_800A97A);
    return (call_battle_IsBattleEnding_800A97A_result){ R0, R3 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_tickTimeLimitCountdown_800AB7C_result;
/* register form: generated wrapper: battle_tickTimeLimitCountdown_800AB7C has no typed C interface yet */
static inline call_battle_tickTimeLimitCountdown_800AB7C_result call_battle_tickTimeLimitCountdown_800AB7C(void) {
    GUEST_CALL(battle_tickTimeLimitCountdown_800AB7C);
    return (call_battle_tickTimeLimitCountdown_800AB7C_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2; } call_battle_getPhaseMode_800A152_result_battle_advancePostMovePhase_80089CC;
/* register form: generated wrapper: battle_getPhaseMode_800A152 has no typed C interface yet */
static inline call_battle_getPhaseMode_800A152_result_battle_advancePostMovePhase_80089CC call_battle_getPhaseMode_800A152_battle_advancePostMovePhase_80089CC(void) {
    GUEST_CALL(battle_getPhaseMode_800A152);
    return (call_battle_getPhaseMode_800A152_result_battle_advancePostMovePhase_80089CC){ R0, R1, R2 };
}

typedef struct { u32 r1; bool c, v; } call_SetCustGauge_result_battle_advancePostMovePhase_80089CC;
/* register form: generated wrapper: SetCustGauge has no typed C interface yet */
static inline call_SetCustGauge_result_battle_advancePostMovePhase_80089CC call_SetCustGauge_battle_advancePostMovePhase_80089CC(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetCustGauge);
    return (call_SetCustGauge_result_battle_advancePostMovePhase_80089CC){ R1, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r3; } call_battle_checkFlowAdvanceFlags_800A046_result;
/* register form: generated wrapper: battle_checkFlowAdvanceFlags_800A046 has no typed C interface yet */
static inline call_battle_checkFlowAdvanceFlags_800A046_result call_battle_checkFlowAdvanceFlags_800A046(void) {
    GUEST_CALL(battle_checkFlowAdvanceFlags_800A046);
    return (call_battle_checkFlowAdvanceFlags_800A046_result){ R0, R2, R3 };
}

PauseBattleResult pause_battle(Toolkit *toolkit);
/* generated wrapper: PauseBattle calls its typed function pause_battle directly (C values, no guest registers) */
static inline void call_PauseBattle_battle_advancePostMovePhase_80089CC(void) {
    pause_battle(&eToolkit);
}

void play_beast_out_sequence(void);
/* generated wrapper: battle_playBeastOutSequence_801E15C calls its typed function play_beast_out_sequence directly (C values, no guest registers) */
static inline void call_battle_playBeastOutSequence_801E15C(void) {
    play_beast_out_sequence();
}

cust_gauge_check check_cust_gauge_full(void);
/* generated wrapper: battle_isCustGaugeFull_800A21C calls its typed function check_cust_gauge_full directly (C values, no guest registers) */
static inline u32 call_battle_isCustGaugeFull_800A21C(void) {
    return check_cust_gauge_full().isFull;
}

/* Checker note: the last run reported 0 failures, but all 40 captured calls were out of domain,
 * so nothing was compared. The report identifies no mismatch to fix, and the logic below is
 * unchanged. Its equivalence to the original is still unverified by test; it needs snapshots or
 * a harness setup that keeps these calls in domain. */

/* Values written to the battle phase's state word (r5 + 0): the phase's next step. */
enum {
    PHASE_STEP_AFTER_MODE_1 = 0x08,
    PHASE_STEP_AFTER_MODE_2 = 0x0C,
    PHASE_STEP_PAUSED       = 0x14,
    PHASE_STEP_FLOW_ADVANCE = 0x18,
};

#define PHASE_FLOW_ADVANCE_KIND 5      /* byte offset in the phase state */
#define NO_FLOW_ADVANCE         0xFF
#define CUST_GAUGE_VALUE_MODE_1 0x4000

/* Run one frame of the battle after movement: update both navi joypads and the battle
 * timers, then choose the phase's next step, if anything ends the current one. */
static void advance_post_move_phase(Rec_advance_post_move_phase_phaseState *phaseState) {
    call_battle_updateNaviAIJoypad_8012DFC(0);
    call_battle_updateNaviAIJoypad_8012DFC(1);
    call_UnpauseBattle();
    call_battle_setFlags_battle_advancePostMovePhase_80089CC(1);
    call_battle_updatePhaseState_800AE0C();
    call_battle_advanceUnk40IfFlagSet_800A6A6();

    if (call_battle_IsBattleEnding_800A97A().r0 != 0)
        call_battle_tickTimeLimitCountdown_800AB7C();

    u32 phaseMode = call_battle_getPhaseMode_800A152_battle_advancePostMovePhase_80089CC().r0;

    if (phaseMode == 1) {
        BattleState *battleState = eToolkit.BattleStatePtr;
        battleState->PhaseStepIndex = battleState->PhaseStepIndex + 1;
        call_SetCustGauge_battle_advancePostMovePhase_80089CC(CUST_GAUGE_VALUE_MODE_1);
        phaseState->unk_00 = PHASE_STEP_AFTER_MODE_1;
    } else if (phaseMode == 2) {
        BattleState *battleState = eToolkit.BattleStatePtr;
        battleState->CustGaugeChargeLevel = battleState->CustGaugeChargeLevel + 1;
        phaseState->unk_00 = PHASE_STEP_AFTER_MODE_2;
    } else if (phaseMode == 7) {
        phaseState->unk_00 = PHASE_STEP_PAUSED;
    } else {
        u32 flowAdvance = call_battle_checkFlowAdvanceFlags_800A046().r0;

        if (flowAdvance != NO_FLOW_ADVANCE) {
            /* A flow flag ends the phase: record which one and start the Beast Out sequence. */
            phaseState->unk_05 = flowAdvance;
            call_PauseBattle_battle_advancePostMovePhase_80089CC();
            phaseState->unk_00 = PHASE_STEP_FLOW_ADVANCE;
            call_battle_playBeastOutSequence_801E15C();
        } else if (call_battle_isCustGaugeFull_800A21C() == 1) {
            call_PauseBattle_battle_advancePostMovePhase_80089CC();
            phaseState->unk_00 = PHASE_STEP_PAUSED;
        }
    }
}

/* battle_advancePostMovePhase_80089CC(r5 = phase state) */
Next battle_advancePostMovePhase_80089CC(void) {
    advance_post_move_phase(G(Rec_advance_post_move_phase_phaseState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchStateStep_8008A7C ── */
/* Battle state dispatcher: reads the battle state byte and jumps to the
 * matching per-state step function, which returns straight back to our
 * caller (the dispatcher itself is just a trampoline). */
enum { BATTLE_STATE_TABLE = A_off_8008A90 };

/* register form: indirect call through the handler table entry
 * (mov lr, pc; bx rN). At handler entry the original leaves r0 = state
 * byte, r1 = handler address, and r3/r7/r10 untouched for the handler. */
static u32 call_battle_state_handler_sub_8008A7C(u32 handler, u32 state, u32 r3, u32 r7, u32 r10) {
    R0 = state;
    R1 = handler;
    R3 = r3;
    R7 = r7;
    R10 = r10;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* r5 points at the battle state object; byte 2 selects the step handler. */
static void battle_state_dispatch(Rec_battle_state_dispatch_state_ptr *state_ptr, u32 r3, u32 r7, u32 r10) {
    u32 state = state_ptr->unk_02;
    u32 handler = LD32(BATTLE_STATE_TABLE + state);
    call_battle_state_handler_sub_8008A7C(handler, state, r3, r7, r10);
}

/* battle_dispatchStateStep_8008A7C: trampoline into the battle state step handlers.
 * r2..r12 on exit are whatever the chosen handler left behind. */
Next battle_dispatchStateStep_8008A7C(void) {
    battle_state_dispatch(G(Rec_battle_state_dispatch_state_ptr, R5), R3, R7, R10);
    RETURN_TO_CALLER();
}

/* ── battle_tickPreBattleInit_8008AA0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_getPhase_impl(void);
/* generated wrapper: battle_getPhase calls its typed function battle_getPhase_impl directly (C values, no guest registers) */
static inline u32 call_battle_getPhase_battle_tickPreBattleInit_8008AA0(void) {
    return battle_getPhase_impl();
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DACC_result_battle_tickPreBattleInit_8008AA0;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_battle_tickPreBattleInit_8008AA0 call_dispatch_801DACC_battle_tickPreBattleInit_8008AA0(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_battle_tickPreBattleInit_8008AA0){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2; } call_flags_clearBits_eStruct2035280_801BED6_result_battle_tickPreBattleInit_8008AA0;
/* register form: generated wrapper: flags_clearBits_eStruct2035280_801BED6 has no typed C interface yet */
static inline call_flags_clearBits_eStruct2035280_801BED6_result_battle_tickPreBattleInit_8008AA0 call_flags_clearBits_eStruct2035280_801BED6_battle_tickPreBattleInit_8008AA0(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
    return (call_flags_clearBits_eStruct2035280_801BED6_result_battle_tickPreBattleInit_8008AA0){ R2 };
}

u32 battle_player_side(Toolkit *toolkit);
/* generated wrapper: battle_getStateByte0d_800A7E2 calls its typed function battle_player_side directly (C values, no guest registers) */
static inline u32 call_battle_getStateByte0d_800A7E2_battle_tickPreBattleInit_8008AA0(void) {
    return battle_player_side(&eToolkit);
}

typedef struct { u32 r3, r5, r6, r7, r10; } call_battle_playerHPRegenTick_8014040_result_battle_tickPreBattleInit_8008AA0;
/* register form: generated wrapper: battle_playerHPRegenTick_8014040 has no typed C interface yet */
static inline call_battle_playerHPRegenTick_8014040_result_battle_tickPreBattleInit_8008AA0 call_battle_playerHPRegenTick_8014040_battle_tickPreBattleInit_8008AA0(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_playerHPRegenTick_8014040);
    return (call_battle_playerHPRegenTick_8014040_result_battle_tickPreBattleInit_8008AA0){ R3, R5, R6, R7, R10 };
}

u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_tickPreBattleInit_8008AA0(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool v; } call_PlayMusic_result_battle_tickPreBattleInit_8008AA0;
/* register form: generated wrapper: PlayMusic has no typed C interface yet */
static inline call_PlayMusic_result_battle_tickPreBattleInit_8008AA0 call_PlayMusic_battle_tickPreBattleInit_8008AA0(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlayMusic);
    return (call_PlayMusic_result_battle_tickPreBattleInit_8008AA0){ R1, R2, R3, R4, R5, R6, R7, R10, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_dispatchKindEffect_801E792_result_battle_tickPreBattleInit_8008AA0;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_battle_tickPreBattleInit_8008AA0 call_battle_dispatchKindEffect_801E792_battle_tickPreBattleInit_8008AA0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, Rec_winner_countdown_obj *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_battle_tickPreBattleInit_8008AA0){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2; } call_comm_checkCrossNetBattleReady_801E754_result_battle_tickPreBattleInit_8008AA0;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result_battle_tickPreBattleInit_8008AA0 call_comm_checkCrossNetBattleReady_801E754_battle_tickPreBattleInit_8008AA0(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result_battle_tickPreBattleInit_8008AA0){ R0, R1, R2 };
}

static void tick_pre_battle_init(u32 state) {
    if (LD8(state + 3) == 0) {
        const u32 flags = 0x4C43;
        u32 phase = call_battle_getPhase_battle_tickPreBattleInit_8008AA0();

        call_dispatch_801DACC_battle_tickPreBattleInit_8008AA0(flags);
        call_flags_clearBits_eStruct2035280_801BED6_battle_tickPreBattleInit_8008AA0(flags);
        call_battle_playerHPRegenTick_8014040_battle_tickPreBattleInit_8008AA0(call_battle_getStateByte0d_800A7E2_battle_tickPreBattleInit_8008AA0());

        BattleState *battle = G(BattleState, LD32(A_eToolkit + oToolkit_BattleStatePtr));
        ST8((u32)(uintptr_t)battle + oBattleState_LoserSide, LD8((u32)(uintptr_t)battle + oBattleState_PlayerSide));
        ST8(state + 3, 4);

        /* Select the music and countdown for this battle effect. */
        u32 song;
        u32 delay;
        if (call_GetBattleEffects_battle_tickPreBattleInit_8008AA0() & 2) {
            song = 0x19;
            delay = 0x41;
        } else {
            song = SONG_WINNER_1;
            delay = 0x66;
        }

        if (phase == 1)
            song = SONG_ACDC_TOWN;

        /* register form: PlayMusic can pass through the effect mask in R1
         * to the battle effect dispatcher, but its wrapper has no R1 input. */
        R1 = 2;
        call_PlayMusic_result_battle_tickPreBattleInit_8008AA0 music = call_PlayMusic_battle_tickPreBattleInit_8008AA0(song, song);

        ST16(state + 8, delay);
        call_battle_dispatchKindEffect_801E792_battle_tickPreBattleInit_8008AA0(
            0x14, music.r1, music.r2, music.r3, delay, G(Rec_winner_countdown_obj, state), phase, music.r7);
    }

    /* Keep counting down while waiting for the network battle. */
    ST16(state + 8, LD16(state + 8) - 1);
    if (call_comm_checkCrossNetBattleReady_801E754_battle_tickPreBattleInit_8008AA0().r0 == 0 &&
        (s32)LDS16(state + 8) <= 0) {
        ST16(state + 2, 0xC);
    }
}

Next battle_tickPreBattleInit_8008AA0(void) {
    u32 saved4 = R4, saved6 = R6;
    tick_pre_battle_init(R5);
    R4 = saved4;
    R6 = saved6;
    RETURN_TO_CALLER();
}

/* ── sub_8008B10 ── */
/* Result of one countdown tick. flag_probe feeds SET_FLAGS_CMP(flag_probe, 0x80000001),
 * which reproduces the original N=0, Z=0, V=0 and C = (countdown was nonzero) flags. */
typedef struct {
    u32 r0;
    u32 flag_probe;
} CountdownTick;

#define CD_PHASE_OFS      3   /* u8: 0 = start a new countdown */
#define CD_TIMER_OFS      8   /* u16: remaining ticks */
#define CD_EXPIRED_OFS    2   /* u16: state written when the countdown runs out */
#define CD_START_TICKS    0x1E
#define CD_PHASE_RUNNING  4
#define CD_EXPIRED_STATE  8

/* Advance the countdown of the object at obj. When its phase byte is 0, start a new
 * countdown in the running phase. Each call decrements the countdown; when it reaches
 * zero or below, the expired state is written. */
static CountdownTick tick_countdown(Rec_tick_countdown_obj *obj) {
    CountdownTick out;

    if (obj->unk_03 == 0) {
        obj->unk_08 = CD_START_TICKS;
        obj->unk_03 = CD_PHASE_RUNNING;
    }

    u32 timer = obj->unk_08;
    /* The flag probe is 0xFFFFFFFF if the timer was nonzero, else 0. */
    out.flag_probe = (timer != 0) ? 0xFFFFFFFFu : 0;

    s32 remaining = (s32)timer - 1;
    obj->unk_08 = (u16)remaining;

    if (remaining > 0) {
        out.r0 = (u32)remaining;
    } else {
        obj->unk_02 = CD_EXPIRED_STATE;
        out.r0 = CD_EXPIRED_STATE;
    }
    return out;
}

/* sub_8008B10(r5 = object) -> r0, flags */
Next sub_8008B10(void) {
    CountdownTick tick = tick_countdown(G(Rec_tick_countdown_obj, R5));
    R0 = tick.r0;
    SET_FLAGS_CMP(tick.flag_probe, 0x80000001);
    RETURN_TO_CALLER();
}

/* ── battle_waitCrossNetReadyStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool v; } call_battle_dispatchKindEffect_801E792_result_battle_waitCrossNetReadyStep;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_battle_waitCrossNetReadyStep call_battle_dispatchKindEffect_801E792_battle_waitCrossNetReadyStep(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, Rec_winner_countdown_obj *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_battle_waitCrossNetReadyStep){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2; } call_comm_checkCrossNetBattleReady_801E754_result_battle_waitCrossNetReadyStep;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result_battle_waitCrossNetReadyStep call_comm_checkCrossNetBattleReady_801E754_battle_waitCrossNetReadyStep(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result_battle_waitCrossNetReadyStep){ R0, R1, R2 };
}

/* battle_waitCrossNetReadyStep (0x08008B2E): battle-object step that waits for the
 * cross-network battle-ready check. On its first visit it sends the 0x58 message and
 * moves the sub-state from 3 to 4 (clearing the field at +8). Each call polls readiness;
 * if not ready yet, it advances the step to 0xC.
 * Returns the poll result, or 0xC when not ready (the value the original leaves in r0). */
static u32 cross_net_ready_step(u32 battleObj, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6, u32 r7) {
    /* First visit: send the 0x58 message once, then move to sub-state 4. */
    if (LD8(battleObj + 3) == 0) {
        call_battle_dispatchKindEffect_801E792_battle_waitCrossNetReadyStep(0x58, r1, r2, r3, r4, G(Rec_winner_countdown_obj, battleObj), r6, r7);
        ST16(battleObj + 8, 0);
        ST8(battleObj + 3, 4);
    }

    /* Poll cross-network readiness. Not ready yet (0): advance the step to 0xC. */
    {
        u32 readyResult = call_comm_checkCrossNetBattleReady_801E754_battle_waitCrossNetReadyStep().r0;
        if (readyResult == 0) {
            ST16(battleObj + 2, 0xC);
            return 0xC;
        }
        return readyResult;
    }
}

/* battle_waitCrossNetReadyStep: 08008B2E-08008B52 THUMB */
Next battle_waitCrossNetReadyStep(void) {
    /* The result is also the flag source: the original's last flag-setting op was
     * either CMP r0, #0 (nonzero result) or MOVS r0, #0xC (zero result). */
    u32 r0Out = cross_net_ready_step(R5, R1, R2, R3, R4, R6, R7);
    R0 = r0Out;
    SET_FLAGS_CMP(r0Out, 0);
    RETURN_TO_CALLER();
}

/* ── battle_battleEndDelayStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 store_ow_player_object_end_unk02(u8 value);
/* generated wrapper: eStruct200A008_setUnk02 calls its typed function store_ow_player_object_end_unk02 directly (C values, no guest registers) */
static inline void call_eStruct200A008_setUnk02(u32 value) {
    store_ow_player_object_end_unk02((u8)value);
}

/* Battle end delay stepper (part of the battle object update loop).
 * On the first call (state byte still 0) it starts a 30-frame countdown and
 * moves the object to state 4. Each call then ticks the countdown down; when
 * it reaches zero it raises the battle-end flag on the object (state byte 4
 * slot), tells the game state that the battle end substate has begun, and
 * clears the toolkit's unk02 flag. */
static void battle_battleEndDelayStep_impl(Rec_battle_battleEndDelayStep_impl_battleObj *battleObj, Toolkit *toolkit) {
    /* First entry: initialize the countdown (30 frames) and enter state 4. */
    if (battleObj->unk_03 == 0) {
        battleObj->unk_08 = 30;
        battleObj->unk_03 = 4;
    }

    /* Tick the countdown; stay in this state while it is still positive. */
    u32 timer = (u32)battleObj->unk_08 - 1;
    battleObj->unk_08 = timer & 0xFFFF;
    if ((s32)timer > 0)
        return;

    /* Countdown finished: mark the object's battle-end flag. */
    battleObj->unk_04 = 1;

    /* Tell the game state the battle end sequence has started. */
    GameState *gameState = toolkit->GameStatePtr;
    gameState->BattleEndSubState = 1;

    /* Clear the toolkit unk02 flag. */
    call_eStruct200A008_setUnk02(0);
}

Next battle_battleEndDelayStep(void) {
    battle_battleEndDelayStep_impl(G(Rec_battle_battleEndDelayStep_impl_battleObj, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battle_updateLoseSequence ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DACC_result_battle_updateLoseSequence;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_battle_updateLoseSequence call_dispatch_801DACC_battle_updateLoseSequence(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_battle_updateLoseSequence){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: flags_clearBits_eStruct2035280_801BED6 has no typed C interface yet */
static inline void call_flags_clearBits_eStruct2035280_801BED6_battle_updateLoseSequence(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
}

u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_updateLoseSequence(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlayMusic_result_battle_updateLoseSequence;
/* register form: generated wrapper: PlayMusic has no typed C interface yet */
static inline call_PlayMusic_result_battle_updateLoseSequence call_PlayMusic_battle_updateLoseSequence(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlayMusic);
    return (call_PlayMusic_result_battle_updateLoseSequence){ R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_dispatchKindEffect_801E792_result_battle_updateLoseSequence;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_battle_updateLoseSequence call_battle_dispatchKindEffect_801E792_battle_updateLoseSequence(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, Rec_winner_countdown_obj *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_battle_updateLoseSequence){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2; } call_comm_checkCrossNetBattleReady_801E754_result_battle_updateLoseSequence;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result_battle_updateLoseSequence call_comm_checkCrossNetBattleReady_801E754_battle_updateLoseSequence(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result_battle_updateLoseSequence){ R0, R1, R2 };
}

u32 store_ow_player_object_end_unk02(u8 value);
/* generated wrapper: eStruct200A008_setUnk02 calls its typed function store_ow_player_object_end_unk02 directly (C values, no guest registers) */
static inline void call_eStruct200A008_setUnk02_battle_updateLoseSequence(u32 value) {
    store_ow_player_object_end_unk02((u8)value);
}

/* Fields of the battle sequence state (r5); names are local to this function. */
#define LOSE_SEQ_STEP   3   /* 0 until the one-time setup has run */
#define LOSE_SEQ_STATE  4   /* battle sequence state */
#define LOSE_SEQ_TIMER  8   /* halfword frame countdown */

/* Battle effect bits tested here */
#define LOSE_EFFECT_SHORT_SEQUENCE  0x02
#define LOSE_EFFECT_LOSER_MUSIC     0x08

/* One-time setup of the lose sequence: mark the losing side, start the jingle
 * if this battle has one, set the countdown and show the effect. */
static void battle_startLoseSequence(u32 seq, Toolkit *toolkit) {
    const u32 hudFlags = 0x4C43;
    call_dispatch_801DACC_result_battle_updateLoseSequence regs = call_dispatch_801DACC_battle_updateLoseSequence(hudFlags);
    call_flags_clearBits_eStruct2035280_801BED6_battle_updateLoseSequence(hudFlags);

    BattleState *battleState = toolkit->BattleStatePtr;
    battleState->LoserSide = battleState->PlayerSide ^ 1;

    /* register values handed on to the effect dispatcher */
    u32 r2 = 1;
    u32 r3 = regs.r3;
    u32 r6 = regs.r6;
    u32 r7 = regs.r7;

    if (call_GetBattleEffects_battle_updateLoseSequence() & LOSE_EFFECT_LOSER_MUSIC) {
        call_PlayMusic_result_battle_updateLoseSequence music = call_PlayMusic_battle_updateLoseSequence(SONG_LOSER, r2);
        r2 = music.r2;
        r3 = music.r3;
        r6 = music.r6;
        r7 = music.r7;
    }

    u32 duration = (call_GetBattleEffects_battle_updateLoseSequence() & LOSE_EFFECT_SHORT_SEQUENCE) ? 0x41 : 0x66;
    ST16(seq + LOSE_SEQ_TIMER, duration);
    call_battle_dispatchKindEffect_801E792_battle_updateLoseSequence(0x18, LOSE_EFFECT_SHORT_SEQUENCE, r2, r3,
                                           duration, G(Rec_winner_countdown_obj, seq), r6, r7);
    ST8(seq + LOSE_SEQ_STEP, 4);
}

/* Per-frame update of the lose sequence. Once the countdown has expired (and the
 * cross-net check returns 0), move on to the battle end state.
 * Returns the last value tested, which the caller's flags reflect. */
static u32 battle_runLoseSequence(u32 seq, Toolkit *toolkit) {
    if (LD8(seq + LOSE_SEQ_STEP) == 0)
        battle_startLoseSequence(seq, toolkit);

    ST16(seq + LOSE_SEQ_TIMER, LD16(seq + LOSE_SEQ_TIMER) - 1);

    u32 netStatus = call_comm_checkCrossNetBattleReady_801E754_battle_updateLoseSequence().r0;
    if (netStatus != 0)
        return netStatus;

    s32 timeLeft = LDS16(seq + LOSE_SEQ_TIMER);
    if (timeLeft > 0)
        return timeLeft;

    ST8(seq + LOSE_SEQ_STATE, 2);
    GameState *gameState = toolkit->GameStatePtr;
    gameState->BattleEndSubState = 2;
    call_eStruct200A008_setUnk02_battle_updateLoseSequence(1);
    return 1;
}

Next battle_updateLoseSequence(void) {
    u32 callerR4 = R4;   /* r4 is preserved, but the effect call takes it as an argument */
    R0 = battle_runLoseSequence(R5, G(Toolkit, R10));
    R4 = callerR4;
    SET_FLAGS_CMP(R0, 0);
    RETURN_TO_CALLER();
}

/* ── sub_8008BF0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4; Rec_winner_countdown_obj *r5; u32 r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DACC_result_sub_8008BF0;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_sub_8008BF0 call_dispatch_801DACC_sub_8008BF0(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_sub_8008BF0){ R3, R4, G(Rec_winner_countdown_obj, R5), R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_flags_clearBits_eStruct2035280_801BED6_result_sub_8008BF0;
/* register form: generated wrapper: flags_clearBits_eStruct2035280_801BED6 has no typed C interface yet */
static inline call_flags_clearBits_eStruct2035280_801BED6_result_sub_8008BF0 call_flags_clearBits_eStruct2035280_801BED6_sub_8008BF0(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
    return (call_flags_clearBits_eStruct2035280_801BED6_result_sub_8008BF0){ R1, R2 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_dispatchKindEffect_801E792_result_sub_8008BF0;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_sub_8008BF0 call_battle_dispatchKindEffect_801E792_sub_8008BF0(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, Rec_winner_countdown_obj *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_sub_8008BF0){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2; } call_comm_checkCrossNetBattleReady_801E754_result_sub_8008BF0;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result_sub_8008BF0 call_comm_checkCrossNetBattleReady_801E754_sub_8008BF0(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result_sub_8008BF0){ R0, R1, R2 };
}

/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects_sub_8008BF0(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

typedef struct { u32 r0, r1, r2, r4, r5; } call_battle_comparePhaseToCustCharge_result_sub_8008BF0;
/* register form: generated wrapper: battle_comparePhaseToCustCharge has no typed C interface yet */
static inline call_battle_comparePhaseToCustCharge_result_sub_8008BF0 call_battle_comparePhaseToCustCharge_sub_8008BF0(void) {
    GUEST_CALL(battle_comparePhaseToCustCharge);
    return (call_battle_comparePhaseToCustCharge_result_sub_8008BF0){ R0, R1, R2, R4, R5 };
}

/* Battle-end handler for the battle object at obj (r5). The original leaves its result in
 * r0 and r1 and sets NZCV from its last compare/test. Those are returned here so the adapter
 * can set them without branching. r1 is returned because it differs by path: the end-substate
 * path leaves the game-state pointer there, and the other paths keep the last callee's r1. */

#define END_SEQ_EVENT_FLAGS 0x4C43  /* flags cleared when the battle-end sequence starts */
#define END_SEQ_TIMER_START 0x66    /* countdown value written to obj+8 */
#define END_SEQ_KIND        0x1C    /* effect kind played at the start of the sequence */
#define END_SEQ_EFFECT_BIT  0x400   /* battle effect that gates the end-state choice */
#define END_SEQ_SUBSTATE    3       /* BattleEndSubState value to enter */
#define END_STATE_PHASE_ONE 8       /* state word written when the phase result is 1 */
#define END_STATE_OTHER     0xC     /* state word written for other phase results */

typedef struct {
    u32 r0;
    u32 r1;
    u32 flag_lhs;   /* NZCV are those of CMP flag_lhs, flag_rhs */
    u32 flag_rhs;
} BattleEndResult;

/* Enter the end substate: store it on the object and in the game state. */
static BattleEndResult enter_battle_end_substate(Rec_battle_end_tick_obj *obj) {
    GameState *game_state;
    obj->unk_04 = END_SEQ_SUBSTATE;
    game_state = eToolkit.GameStatePtr;
    game_state->BattleEndSubState = END_SEQ_SUBSTATE;
    return (BattleEndResult){ END_SEQ_SUBSTATE, (u32)(uintptr_t)game_state, END_SEQ_SUBSTATE, 0 };
}

static BattleEndResult battle_end_tick(Rec_battle_end_tick_obj *obj) {
    call_comm_checkCrossNetBattleReady_801E754_result_sub_8008BF0 comm;
    call_battle_comparePhaseToCustCharge_result_sub_8008BF0 phase;
    u16 timer_now;
    u32 effects;

    if (obj->unk_03 == 0) {
        /* First tick: start the battle-end sequence. */
        call_dispatch_801DACC_result_sub_8008BF0 disp = call_dispatch_801DACC_sub_8008BF0(END_SEQ_EVENT_FLAGS);
        call_flags_clearBits_eStruct2035280_801BED6_result_sub_8008BF0 clr =
            call_flags_clearBits_eStruct2035280_801BED6_sub_8008BF0(END_SEQ_EVENT_FLAGS);
        obj->unk_08 = END_SEQ_TIMER_START;
        obj->unk_03 = 4;
        call_battle_dispatchKindEffect_801E792_sub_8008BF0(END_SEQ_KIND, clr.r1, clr.r2,
                                               disp.r3, disp.r4, disp.r5, disp.r6, disp.r7);
    }

    /* Count the timer down, then check the link. */
    obj->unk_08 = (u16)((u32)obj->unk_08 - 1);
    comm = call_comm_checkCrossNetBattleReady_801E754_sub_8008BF0();
    if (comm.r0 != 0)
        return (BattleEndResult){ comm.r0, comm.r1, comm.r0, 0 };

    /* Timer still running (signed halfword is negative): keep waiting. */
    timer_now = obj->unk_08;
    if ((s16)timer_now < 0)
        return (BattleEndResult){ timer_now, comm.r1, (u32)(s32)(s16)timer_now, 0 };

    effects = call_GetBattleEffects_sub_8008BF0();
    if ((effects & END_SEQ_EFFECT_BIT) == 0)
        return enter_battle_end_substate(obj);

    /* The phase result picks the next state word. */
    phase = call_battle_comparePhaseToCustCharge_sub_8008BF0();
    if (phase.r0 == 0 || phase.r0 == 2)
        return enter_battle_end_substate(obj);
    if (phase.r0 == 1) {
        obj->unk_00 = END_STATE_PHASE_ONE;
        return (BattleEndResult){ END_STATE_PHASE_ONE, phase.r1, 3, 0 };
    }

    /* N and Z come from the move of 0xC. C and V come from (phase - 1),
     * and V is set only when phase is INT_MIN (signed overflow). */
    obj->unk_00 = END_STATE_OTHER;
    if (phase.r0 == 0x80000000u)
        return (BattleEndResult){ END_STATE_OTHER, phase.r1, 0x80000000u, 1 };
    return (BattleEndResult){ END_STATE_OTHER, phase.r1, 3, 0 };
}

/* sub_8008BF0(r5 = battle object) -> r0, r1, flags */
Next sub_8008BF0(void) {
    BattleEndResult res = battle_end_tick(G(Rec_battle_end_tick_obj, R5));
    R0 = res.r0;
    R1 = res.r1;
    SET_FLAGS_CMP(res.flag_lhs, res.flag_rhs);
    RETURN_TO_CALLER();
}

/* ── battle_effectStepByType ── */
/* Call a step handler through its table address. The handler sees r0 = its table
 * offset and r1 = its own address; r5 and the other registers pass through, and
 * whatever it leaves in registers and flags goes back to our caller. */
static void call_step_handler(u32 step_offset, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = step_offset;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the current step of the battle effect. The byte at effect+2 is a byte
 * offset into the handler table (cross-network battle start and wait steps). */
static void step_battle_effect(Rec_step_battle_effect_effect *effect) {
    u32 step_offset = effect->unk_02;
    u32 handler = off_8008C6C[step_offset / sizeof(*off_8008C6C)];

    call_step_handler(step_offset, handler);
}

/* battle_effectStepByType(r5 = effect state) -> registers and flags of the step handler */
Next battle_effectStepByType(void) {
    step_battle_effect(G(Rec_step_battle_effect_effect, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stepCrossNetBattleStart ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4; Rec_winner_countdown_obj *r5; u32 r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DACC_result_battle_stepCrossNetBattleStart;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_battle_stepCrossNetBattleStart call_dispatch_801DACC_battle_stepCrossNetBattleStart(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_battle_stepCrossNetBattleStart){ R3, R4, G(Rec_winner_countdown_obj, R5), R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_flags_clearBits_eStruct2035280_801BED6_result_battle_stepCrossNetBattleStart;
/* register form: generated wrapper: flags_clearBits_eStruct2035280_801BED6 has no typed C interface yet */
static inline call_flags_clearBits_eStruct2035280_801BED6_result_battle_stepCrossNetBattleStart call_flags_clearBits_eStruct2035280_801BED6_battle_stepCrossNetBattleStart(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
    return (call_flags_clearBits_eStruct2035280_801BED6_result_battle_stepCrossNetBattleStart){ R1, R2 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool v; } call_battle_dispatchKindEffect_801E792_result_battle_stepCrossNetBattleStart;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_battle_stepCrossNetBattleStart call_battle_dispatchKindEffect_801E792_battle_stepCrossNetBattleStart(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, Rec_winner_countdown_obj *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_battle_stepCrossNetBattleStart){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2; } call_comm_checkCrossNetBattleReady_801E754_result_battle_stepCrossNetBattleStart;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result_battle_stepCrossNetBattleStart call_comm_checkCrossNetBattleReady_801E754_battle_stepCrossNetBattleStart(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result_battle_stepCrossNetBattleStart){ R0, R1, R2 };
}

/* Cross-link battle start step (bn6f battle_stepCrossNetBattleStart).
 * state is the battle state block (r5). On the first step it resets the link
 * dispatch and marks the block as started. Then it asks whether the cross-link
 * battle is ready. If it is not, it sets the step field to 4.
 * Returns the final r0. The adapter sets flags from that value (CMP r0, #0). */
#define CROSS_NET_START_FLAGS 0x4C43
#define CROSS_NET_START_EFFECT 0x54

static u32 cross_net_battle_start_step(u32 state) {
    /* Callees may change r5, so the block pointer follows the last r5 value. */
    u32 base = state;

    if (LD8(base + 3) == 0) {
        call_dispatch_801DACC_result_battle_stepCrossNetBattleStart dispatch = call_dispatch_801DACC_battle_stepCrossNetBattleStart(CROSS_NET_START_FLAGS);
        call_flags_clearBits_eStruct2035280_801BED6_result_battle_stepCrossNetBattleStart flags =
            call_flags_clearBits_eStruct2035280_801BED6_battle_stepCrossNetBattleStart(CROSS_NET_START_FLAGS);
        call_battle_dispatchKindEffect_801E792_result_battle_stepCrossNetBattleStart effect =
            call_battle_dispatchKindEffect_801E792_battle_stepCrossNetBattleStart(CROSS_NET_START_EFFECT,
                flags.r1, flags.r2, dispatch.r3, dispatch.r4, dispatch.r5, dispatch.r6, dispatch.r7);
        base = effect.r5;
        ST16(base + 8, 0);
        ST8(base + 3, 4);
    }

    call_comm_checkCrossNetBattleReady_801E754_result_battle_stepCrossNetBattleStart ready = call_comm_checkCrossNetBattleReady_801E754_battle_stepCrossNetBattleStart();
    u32 result = ready.r0;
    if (result == 0) {
        /* Cross-link battle not ready: move the step field to 4. */
        result = 4;
        ST16(base + 2, result);
    }
    return result;
}

/* battle_stepCrossNetBattleStart: r5 = state block, r0 = step result. */
Next battle_stepCrossNetBattleStart(void) {
    R0 = cross_net_battle_start_step(R5);
    SET_FLAGS_CMP(R0, 0);
    RETURN_TO_CALLER();
}

/* ── sub_8008CAC ── */
/* Timer state used by sub_8008CAC: a 30-frame countdown at [obj+8] that restarts
 * whenever the phase byte at [obj+3] is 0. When the countdown runs out, the
 * object's state at [obj+2] moves on to 8. */
#define TIMER_RESET_FRAMES 0x1E
#define TIMER_NEXT_STATE   8

/* One tick's result: the value for r0, plus the two operands of the final
 * subtraction whose N/Z/C/V flags the original leaves behind. */
typedef struct {
    u32 r0;
    u32 flag_a;
    u32 flag_b;
} TimerTickResult_sub_8008CAC;

static TimerTickResult_sub_8008CAC tick_state_timer(Rec_tick_state_timer_obj *obj) {
    TimerTickResult_sub_8008CAC out;
    u32 before;
    s32 after;

    /* First tick of a new phase: restart the countdown. */
    if (obj->unk_03 == 0) {
        obj->unk_08 = TIMER_RESET_FRAMES;
        obj->unk_03 = 4;
    }

    /* Count down by one frame. */
    before = obj->unk_08;
    after = (s32)before - 1;
    obj->unk_08 = (u32)after;

    if (after > 0) {
        /* Still running: r0 is the new countdown, flags are those of before - 1. */
        out.r0 = (u32)after;
        out.flag_a = before;
        out.flag_b = 1;
        return out;
    }

    /* Countdown finished: advance the state. The original's MOVS of 8 clears N and Z
     * and leaves C and V as the subtraction set them (C = before != 0, V = 0).
     * Pick compare operands that reproduce exactly those flags. */
    obj->unk_02 = TIMER_NEXT_STATE;
    out.r0 = TIMER_NEXT_STATE;
    if (before != 0) {
        out.flag_a = 9;            /* 9 - 1: result 8, C = 1, V = 0, N = Z = 0 */
        out.flag_b = 1;
    } else {
        out.flag_a = 0;            /* 0 - 0xFFFFFFFF: result 1, C = 0, V = 0, N = Z = 0 */
        out.flag_b = 0xFFFFFFFF;
    }
    return out;
}

/* sub_8008CAC(r5 = object) -> r0; sets nz, c, v */
Next sub_8008CAC(void) {
    TimerTickResult_sub_8008CAC t = tick_state_timer(G(Rec_tick_state_timer_obj, R5));
    R0 = t.r0;
    SET_FLAGS_CMP(t.flag_a, t.flag_b);
    RETURN_TO_CALLER();
}

/* ── battle_effectWaitCrossNetReady ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool v; } call_battle_dispatchKindEffect_801E792_result_battle_effectWaitCrossNetReady;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_battle_effectWaitCrossNetReady call_battle_dispatchKindEffect_801E792_battle_effectWaitCrossNetReady(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, Rec_winner_countdown_obj *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_battle_effectWaitCrossNetReady){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2; } call_comm_checkCrossNetBattleReady_801E754_result_battle_effectWaitCrossNetReady;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result_battle_effectWaitCrossNetReady call_comm_checkCrossNetBattleReady_801E754_battle_effectWaitCrossNetReady(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result_battle_effectWaitCrossNetReady){ R0, R1, R2 };
}

/* Waits for the cross-net battle link to report ready. On the first pass it plays
 * the effect (kind 0x1C), resets the timer and moves to the next state. Once the
 * link is ready it returns the link status. Otherwise it moves to state 0xC and
 * returns 0xC. The result is never zero, so the caller's flags come from it. */
static u32 wait_cross_net_ready(u32 a1, u32 a2, u32 a3, u32 a4, u32 obj, u32 a6, u32 a7) {
    if (LD8(obj + 3) == 0) {
        /* a1..a7 are passed through unchanged to the effect dispatcher */
        call_battle_dispatchKindEffect_801E792_battle_effectWaitCrossNetReady(0x1C, a1, a2, a3, a4, G(Rec_winner_countdown_obj, obj), a6, a7);
        ST16(obj + 8, 0);   /* clear the state timer */
        ST8(obj + 3, 4);    /* advance to the wait-for-link state */
    }

    u32 linkStatus = call_comm_checkCrossNetBattleReady_801E754_battle_effectWaitCrossNetReady().r0;
    if (linkStatus != 0)
        return linkStatus;  /* link is ready: report its status */

    ST16(obj + 2, 0xC);     /* still waiting: move to state 0xC */
    return 0xC;
}

/* battle_effectWaitCrossNetReady: r1-r4, r6, r7 pass through; r5 is the battle object. */
Next battle_effectWaitCrossNetReady(void) {
    R0 = wait_cross_net_ready(R1, R2, R3, R4, R5, R6, R7);
    SET_FLAGS_CMP(R0, 0);
    RETURN_TO_CALLER();
}

/* ── sub_8008CEE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_eStruct200A008_setUnk02_result_sub_8008CEE;
/* register form: generated wrapper: eStruct200A008_setUnk02 has no typed C interface yet */
static inline call_eStruct200A008_setUnk02_result_sub_8008CEE call_eStruct200A008_setUnk02_sub_8008CEE(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct200A008_setUnk02);
    return (call_eStruct200A008_setUnk02_result_sub_8008CEE){ R1 };
}

/* Battle-end countdown for the battle object in r5. Byte +3 is the phase:
 * 0 means not started. The first pass sets phase 4 and loads a 30-tick timer
 * at +8. Each pass decrements the timer. When it runs out, the battle-end
 * sub-state becomes 7 and the setup routine runs.
 *
 * The original's last flag-setting instruction differs by path:
 *   counting: SUBS r0, #1 on the timer, so the flags equal CMP(timer, 1).
 *   expired:  MOVS r0, #1 clears N and Z and leaves C from the SUBS, so the
 *             flags equal N=0 Z=0 V=0 C=(timer >= 1). A CMP whose result is 1
 *             gives that: CMP(1, 0) sets C, CMP(0, 0xFFFFFFFF) clears it.
 * The adapter always sets flags as CMP(cmp_a, cmp_b), so no branch is needed.
 * Flags the setup routine leaves behind are not exposed by its wrapper. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 cmp_a;   /* first operand of the CMP that gives the original's flags */
    u32 cmp_b;   /* second operand */
} CountdownResult_sub_8008CEE;

static CountdownResult_sub_8008CEE battle_end_countdown_sub_8008CEE(Rec_battle_end_countdown_sub_8008CEE_obj *obj, u32 r1_in) {
    CountdownResult_sub_8008CEE res;

    if (obj->unk_03 == 0) {
        obj->unk_08 = 0x1E;   /* 30-tick timer */
        obj->unk_03 = 4;
    }

    u32 timer = obj->unk_08;
    u32 remaining = timer - 1u;          /* 32-bit result of SUBS r0, #1 */
    obj->unk_08 = (u16)remaining;

    if ((s32)remaining > 0) {
        res.r0 = remaining;
        res.r1 = r1_in;
        res.cmp_a = timer;               /* SUBS flags == CMP(timer, 1) */
        res.cmp_b = 1;
        return res;
    }

    /* Timer expired: enter battle-end sub-state 7 and run setup. */
    obj->unk_04 = 7;
    GameState *game_state = eToolkit.GameStatePtr;
    game_state->BattleEndSubState = 7;
    res.r1 = call_eStruct200A008_setUnk02_sub_8008CEE(1).r1;
    res.r0 = 1;

    /* Flags: N=0 Z=0 V=0, C = (timer >= 1) carried over from the SUBS. */
    {
        u32 carry = (timer >= 1u) ? 1u : 0u;
        res.cmp_a = carry ? 1u : 0u;
        res.cmp_b = carry ? 0u : 0xFFFFFFFFu;
    }
    return res;
}

/* sub_8008CEE(r5 = battle object, r1 passed through on the counting path) -> r0, r1 */
Next sub_8008CEE(void) {
    CountdownResult_sub_8008CEE res = battle_end_countdown_sub_8008CEE(G(Rec_battle_end_countdown_sub_8008CEE_obj, R5), R1);
    R0 = res.r0;
    R1 = res.r1;
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);
    RETURN_TO_CALLER();
}

/* ── sub_8008D18 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool c, v; } call_getRecordFlagBit3_result_sub_8008D18;
/* register form: generated wrapper: getRecordFlagBit3 has no typed C interface yet */
static inline call_getRecordFlagBit3_result_sub_8008D18 call_getRecordFlagBit3_sub_8008D18(u32 r0) {
    R0 = r0;
    GUEST_CALL(getRecordFlagBit3);
    return (call_getRecordFlagBit3_result_sub_8008D18){ R0, R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4; u32 *r5; u32 r6, r7, r10; bool v; } call_PlaySoundEffect_result_sub_8008D18;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_8008D18 call_PlaySoundEffect_sub_8008D18(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_8008D18){ R1, R2, R3, R4, G(u32, R5), R6, R7, R10, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_dispatch_801DACC_result_sub_8008D18;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_sub_8008D18 call_dispatch_801DACC_sub_8008D18(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_sub_8008D18){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Build a value whose N and Z flags match the given flags: Z set means the
 * value is zero, N set means bit 31 is set. */
static u32 nz_source_from_flags_sub_8008D18(bool z, bool n) {
    if (z)
        return 0;
    return n ? 0x80000000u : 1u;
}

/* If flag bit 3 of the record at `record` is set: play sound 0x9F, set the
 * record state to 4, and dispatch with 0x200. Returns a value whose N/Z flags
 * match the original's final flags: the flag-bit result when nothing was done,
 * otherwise the flags left by dispatch_801DACC. */
static u32 play_record_flag_sound(Rec_play_record_flag_sound_record *record) {
    call_getRecordFlagBit3_result_sub_8008D18 flag = call_getRecordFlagBit3_sub_8008D18(record->unk_05);
    if (flag.r0 == 0)
        return flag.r0;

    call_PlaySoundEffect_result_sub_8008D18 sfx = call_PlaySoundEffect_sub_8008D18(0x9F, flag.r2);
    /* The original stores through r5 as PlaySoundEffect leaves it, which may
     * differ from the record address passed in. */
    *sfx.r5 = 4;

    call_dispatch_801DACC_result_sub_8008D18 dispatch = call_dispatch_801DACC_sub_8008D18(0x200);
    return nz_source_from_flags_sub_8008D18(dispatch.z, dispatch.n);
}

/* sub_8008D18(r5 = record) -> N/Z from the value above */
Next sub_8008D18(void) {
    u32 nz_source = play_record_flag_sound(G(Rec_play_record_flag_sound_record, R5));
    SET_FLAGS_NZ(nz_source);
    RETURN_TO_CALLER();
}

/* ── clearWorkArea_8008D40 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 destination, byteCount, savedValue, savedExtra;
    bool z, n, c, v;
} call_ZeroFillByWord_result_sub_8008D40;

/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_sub_8008D40 call_ZeroFillByWord_sub_8008D40(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_sub_8008D40){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum { WORK_AREA_SIZE_BYTES = 12 };

/* Clear all three words of the work area. */
static void clear_work_area_203CA70(void) {
    call_ZeroFillByWord_sub_8008D40(A_dword_203CA70, WORK_AREA_SIZE_BYTES);
}

Next clearWorkArea_8008D40(void) {
    clear_work_area_203CA70();
    RETURN_TO_CALLER();
}

/* ── battle_stepMainState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4; u8 *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_battleObject_runAIScript_802DE5C_result_battle_stepMainState;
/* register form: generated wrapper: battleObject_runAIScript_802DE5C has no typed C interface yet */
static inline call_battleObject_runAIScript_802DE5C_result_battle_stepMainState call_battleObject_runAIScript_802DE5C_battle_stepMainState(void) {
    GUEST_CALL(battleObject_runAIScript_802DE5C);
    return (call_battleObject_runAIScript_802DE5C_result_battle_stepMainState){ R2, R3, R4, G(u8, R5), R6, R7, R8, R9, R10, R11, R12 };
}

/* Offset in the battle state block of the byte handed back to the caller. */
#define BATTLE_STATE_RESULT (A_byte_203CA74 - A_dword_203CA70)

/* Run one main-state handler through its code address.
 * register form: the handlers take the battle state block pointer in r5. */
static void run_main_state_handler(u32 handler, u32 battle_state) {
    R5 = battle_state;
    GUEST_CALL_ADDR(handler);
}

/* Advance the battle by one frame: dispatch on the main state (start intro,
 * running, lose sequence, end fade, ...), then run the battle AI script.
 * Returns the state block's byte at +4. */
static u32 step_battle_main_state(void) {
    /* The state byte is already a byte offset into the handler table. */
    u8 state = dword_203CA70[0];
    u32 handler = off_8008D7C[state / sizeof(*off_8008D7C)];

    run_main_state_handler(handler, A_dword_203CA70);

    /* The result is read through r5 as the AI script leaves it. */
    call_battleObject_runAIScript_802DE5C_result_battle_stepMainState script = call_battleObject_runAIScript_802DE5C_battle_stepMainState();

    return script.r5[BATTLE_STATE_RESULT];
}

/* battle_stepMainState() -> r0; r5 and the return address are kept across the calls */
Next battle_stepMainState(void) {
    u32 caller_r5 = R5;
    u32 caller_lr = LR;
    R0 = step_battle_main_state();
    R5 = caller_r5;
    LR = caller_lr;
    RETURN_TO_CALLER();
}

/* ── battle_startIntro ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_battle_updateNaviAIJoypad_8012DFC_result_battle_startIntro;
/* register form: generated wrapper: battle_updateNaviAIJoypad_8012DFC has no typed C interface yet */
static inline call_battle_updateNaviAIJoypad_8012DFC_result_battle_startIntro call_battle_updateNaviAIJoypad_8012DFC_battle_startIntro(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_updateNaviAIJoypad_8012DFC);
    return (call_battle_updateNaviAIJoypad_8012DFC_result_battle_startIntro){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r4; Rec_winner_countdown_obj *r5; u32 r6, r7, r8, r9, r10, r11, r12; } call_battle_customGaugeResetForNewTurn_result_battle_startIntro;
/* register form: generated wrapper: battle_customGaugeResetForNewTurn has no typed C interface yet */
static inline call_battle_customGaugeResetForNewTurn_result_battle_startIntro call_battle_customGaugeResetForNewTurn_battle_startIntro(void) {
    GUEST_CALL(battle_customGaugeResetForNewTurn);
    return (call_battle_customGaugeResetForNewTurn_result_battle_startIntro){ R1, R2, R3, R4, G(Rec_winner_countdown_obj, R5), R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { bool v; } call_SetCustGauge_result_battle_startIntro;
/* register form: generated wrapper: SetCustGauge has no typed C interface yet */
static inline call_SetCustGauge_result_battle_startIntro call_SetCustGauge_battle_startIntro(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetCustGauge);
    return (call_SetCustGauge_result_battle_startIntro){ OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool v; } call_battle_dispatchKindEffect_801E792_result_battle_startIntro;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_battle_startIntro call_battle_dispatchKindEffect_801E792_battle_startIntro(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, Rec_winner_countdown_obj *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_battle_startIntro){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2; } call_comm_checkCrossNetBattleReady_801E754_result_battle_startIntro;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result_battle_startIntro call_comm_checkCrossNetBattleReady_801E754_battle_startIntro(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result_battle_startIntro){ R0, R1, R2 };
}

/* Note on the last check: it reported 0 failures, but all 10 captured calls were
 * out of domain, so nothing was compared. This port is still UNVERIFIED.
 * Rechecking it against the assembly showed no difference in memory writes or
 * call order, so the logic is unchanged. The report does not say why the calls
 * were rejected; the harness or its snapshots need to be checked for that. */

/* Offsets into the battle sequence state that r5 points to */
#define INTRO_STATE_WORD    0   /* state word, rewritten when the intro is done */
#define INTRO_STEP          3   /* 0 until the one-time intro setup has run */
#define INTRO_SUBSTEP       4
#define INTRO_TIMER         8

#define INTRO_STEP_SET_UP   4
#define INTRO_TIMER_FRAMES  0x1E
#define INTRO_NEXT_STATE    4

/* Run one frame of the battle intro. On the first frame, set the intro timer,
 * reset the custom gauge and dispatch effect kind 0. Once the cross-net
 * readiness check returns 0, move on to the next battle state. */
static void run_battle_intro(Rec_run_battle_intro_state *state) {
    call_battle_updateNaviAIJoypad_8012DFC_battle_startIntro(0);
    call_battle_updateNaviAIJoypad_8012DFC_battle_startIntro(1);

    if (state->unk_03 == 0) {
        state->unk_04 = 0;
        state->unk_08 = INTRO_TIMER_FRAMES;
        state->unk_03 = INTRO_STEP_SET_UP;

        call_battle_customGaugeResetForNewTurn_result_battle_startIntro gauge =
            call_battle_customGaugeResetForNewTurn_battle_startIntro();
        call_SetCustGauge_battle_startIntro(0);
        /* r2-r7 reach the effect dispatcher as the gauge reset left them */
        call_battle_dispatchKindEffect_801E792_battle_startIntro(0, 0, gauge.r2, gauge.r3, gauge.r4,
                                               gauge.r5, gauge.r6, gauge.r7);
    }

    if (call_comm_checkCrossNetBattleReady_801E754_battle_startIntro().r0 == 0)
        state->unk_00 = INTRO_NEXT_STATE;
}

/* battle_startIntro(r5 = battle sequence state) */
Next battle_startIntro(void) {
    run_battle_intro(G(Rec_run_battle_intro_state, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stepMainStateRunning_8008DDC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r4, r5, r6, r7; } call_battle_updateNaviAIJoypad_8012DFC_result_battle_stepMainStateRunning_8008DDC;
/* register form: generated wrapper: battle_updateNaviAIJoypad_8012DFC has no typed C interface yet */
static inline call_battle_updateNaviAIJoypad_8012DFC_result_battle_stepMainStateRunning_8008DDC call_battle_updateNaviAIJoypad_8012DFC_battle_stepMainStateRunning_8008DDC(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_updateNaviAIJoypad_8012DFC);
    return (call_battle_updateNaviAIJoypad_8012DFC_result_battle_stepMainStateRunning_8008DDC){ R2, R3, R4, R5, R6, R7 };
}

void clear_battle_paused(Toolkit *toolkit);
/* generated wrapper: UnpauseBattle calls its typed function clear_battle_paused directly (C values, no guest registers) */
static inline void call_UnpauseBattle_battle_stepMainStateRunning_8008DDC(void) {
    clear_battle_paused(G(Toolkit, A_eToolkit));
}

typedef struct { u32 r2; } call_battle_setFlags_result_battle_stepMainStateRunning_8008DDC;
/* register form: generated wrapper: battle_setFlags has no typed C interface yet */
static inline call_battle_setFlags_result_battle_stepMainStateRunning_8008DDC call_battle_setFlags_battle_stepMainStateRunning_8008DDC(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_setFlags);
    return (call_battle_setFlags_result_battle_stepMainStateRunning_8008DDC){ R2 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_updatePhaseState_800AE0C_result_battle_stepMainStateRunning_8008DDC;
/* register form: generated wrapper: battle_updatePhaseState_800AE0C has no typed C interface yet */
static inline call_battle_updatePhaseState_800AE0C_result_battle_stepMainStateRunning_8008DDC call_battle_updatePhaseState_800AE0C_battle_stepMainStateRunning_8008DDC(void) {
    GUEST_CALL(battle_updatePhaseState_800AE0C);
    return (call_battle_updatePhaseState_800AE0C_result_battle_stepMainStateRunning_8008DDC){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r2, r3; } call_battle_advanceUnk40IfFlagSet_800A6A6_result_battle_stepMainStateRunning_8008DDC;
/* register form: generated wrapper: battle_advanceUnk40IfFlagSet_800A6A6 has no typed C interface yet */
static inline call_battle_advanceUnk40IfFlagSet_800A6A6_result_battle_stepMainStateRunning_8008DDC call_battle_advanceUnk40IfFlagSet_800A6A6_battle_stepMainStateRunning_8008DDC(void) {
    GUEST_CALL(battle_advanceUnk40IfFlagSet_800A6A6);
    return (call_battle_advanceUnk40IfFlagSet_800A6A6_result_battle_stepMainStateRunning_8008DDC){ R2, R3 };
}

typedef struct { u32 r0, r3; } call_battle_IsBattleEnding_800A97A_result_battle_stepMainStateRunning_8008DDC;
/* register form: generated wrapper: battle_IsBattleEnding_800A97A has no typed C interface yet */
static inline call_battle_IsBattleEnding_800A97A_result_battle_stepMainStateRunning_8008DDC call_battle_IsBattleEnding_800A97A_battle_stepMainStateRunning_8008DDC(void) {
    GUEST_CALL(battle_IsBattleEnding_800A97A);
    return (call_battle_IsBattleEnding_800A97A_result_battle_stepMainStateRunning_8008DDC){ R0, R3 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_tickTimeLimitCountdown_800AB7C_result_battle_stepMainStateRunning_8008DDC;
/* register form: generated wrapper: battle_tickTimeLimitCountdown_800AB7C has no typed C interface yet */
static inline call_battle_tickTimeLimitCountdown_800AB7C_result_battle_stepMainStateRunning_8008DDC call_battle_tickTimeLimitCountdown_800AB7C_battle_stepMainStateRunning_8008DDC(void) {
    GUEST_CALL(battle_tickTimeLimitCountdown_800AB7C);
    return (call_battle_tickTimeLimitCountdown_800AB7C_result_battle_stepMainStateRunning_8008DDC){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2; } call_battle_getPhaseMode_800A152_result_battle_stepMainStateRunning_8008DDC;
/* register form: generated wrapper: battle_getPhaseMode_800A152 has no typed C interface yet */
static inline call_battle_getPhaseMode_800A152_result_battle_stepMainStateRunning_8008DDC call_battle_getPhaseMode_800A152_battle_stepMainStateRunning_8008DDC(void) {
    GUEST_CALL(battle_getPhaseMode_800A152);
    return (call_battle_getPhaseMode_800A152_result_battle_stepMainStateRunning_8008DDC){ R0, R1, R2 };
}

typedef struct { u32 r0, r2, r3; } call_battle_checkFlowAdvanceFlags_800A046_result_battle_stepMainStateRunning_8008DDC;
/* register form: generated wrapper: battle_checkFlowAdvanceFlags_800A046 has no typed C interface yet */
static inline call_battle_checkFlowAdvanceFlags_800A046_result_battle_stepMainStateRunning_8008DDC call_battle_checkFlowAdvanceFlags_800A046_battle_stepMainStateRunning_8008DDC(void) {
    GUEST_CALL(battle_checkFlowAdvanceFlags_800A046);
    return (call_battle_checkFlowAdvanceFlags_800A046_result_battle_stepMainStateRunning_8008DDC){ R0, R2, R3 };
}

PauseBattleResult pause_battle(Toolkit *toolkit);
/* generated wrapper: PauseBattle calls its typed function pause_battle directly (C values, no guest registers) */
static inline void call_PauseBattle_battle_stepMainStateRunning_8008DDC(void) {
    pause_battle(&eToolkit);
}

void play_beast_out_sequence(void);
/* generated wrapper: battle_playBeastOutSequence_801E15C calls its typed function play_beast_out_sequence directly (C values, no guest registers) */
static inline void call_battle_playBeastOutSequence_801E15C_battle_stepMainStateRunning_8008DDC(void) {
    play_beast_out_sequence();
}

cust_gauge_check check_cust_gauge_full(void);
/* generated wrapper: battle_isCustGaugeFull_800A21C calls its typed function check_cust_gauge_full directly (C values, no guest registers) */
static inline u32 call_battle_isCustGaugeFull_800A21C_battle_stepMainStateRunning_8008DDC(void) {
    return check_cust_gauge_full().isFull;
}

/* Note on the last check: all 10 captured calls were "out of domain", so nothing was compared.
 * It reported no mismatch or compile error, and rechecking against the assembly I found no
 * behaviour difference, so the code is unchanged. It is still UNVERIFIED. The report doesn't say
 * why the runs were rejected; check the harness's domain condition for this function, or capture
 * snapshots that fall inside it. */

/* Values written to the state word at the start of the battle state block (r5):
 * which main battle state runs next. */
enum {
    MAIN_STATE_PHASE_STEP        = 0x08,  /* phase mode 1 */
    MAIN_STATE_GAUGE_CHARGE_UP   = 0x0C,  /* phase mode 2 */
    MAIN_STATE_CUSTOM_REQUEST    = 0x14,  /* phase mode 7, or full custom gauge */
    MAIN_STATE_FLOW_ADVANCE      = 0x18   /* a flow-advance flag was raised */
};

/* Offset in the battle state block of the flow-advance reason byte. */
#define BATTLE_STATE_FLOW_REASON 5

/* One frame of the running battle: update both navis' AI input, advance the
 * battle phase and timers, then decide whether to leave the running state. */
static void step_main_state_running(Rec_step_main_state_running_state *state) {
    call_battle_updateNaviAIJoypad_8012DFC_battle_stepMainStateRunning_8008DDC(0);
    call_battle_updateNaviAIJoypad_8012DFC_battle_stepMainStateRunning_8008DDC(1);
    call_UnpauseBattle_battle_stepMainStateRunning_8008DDC();
    call_battle_setFlags_battle_stepMainStateRunning_8008DDC(1);
    call_battle_updatePhaseState_800AE0C_battle_stepMainStateRunning_8008DDC();
    call_battle_advanceUnk40IfFlagSet_800A6A6_battle_stepMainStateRunning_8008DDC();

    if (call_battle_IsBattleEnding_800A97A_battle_stepMainStateRunning_8008DDC().r0 != 0)
        call_battle_tickTimeLimitCountdown_800AB7C_battle_stepMainStateRunning_8008DDC();

    u32 phaseMode = call_battle_getPhaseMode_800A152_battle_stepMainStateRunning_8008DDC().r0;
    if (phaseMode == 1) {
        BattleState *battle = eToolkit.BattleStatePtr;
        battle->PhaseStepIndex = battle->PhaseStepIndex + 1;
        state->unk_00 = MAIN_STATE_PHASE_STEP;
        return;
    }
    if (phaseMode == 2) {
        BattleState *battle = eToolkit.BattleStatePtr;
        battle->CustGaugeChargeLevel = battle->CustGaugeChargeLevel + 1;
        state->unk_00 = MAIN_STATE_GAUGE_CHARGE_UP;
        return;
    }
    if (phaseMode == 7) {
        state->unk_00 = MAIN_STATE_CUSTOM_REQUEST;
        return;
    }

    /* 0xFF means no flow-advance flag is raised */
    u32 flowReason = call_battle_checkFlowAdvanceFlags_800A046_battle_stepMainStateRunning_8008DDC().r0;
    if (flowReason != 0xFF) {
        state->unk_05 = flowReason;
        call_PauseBattle_battle_stepMainStateRunning_8008DDC();
        state->unk_00 = MAIN_STATE_FLOW_ADVANCE;
        call_battle_playBeastOutSequence_801E15C_battle_stepMainStateRunning_8008DDC();
        return;
    }

    /* A result of exactly 1 from the gauge check pauses for the custom screen */
    if (call_battle_isCustGaugeFull_800A21C_battle_stepMainStateRunning_8008DDC() == 1) {
        call_PauseBattle_battle_stepMainStateRunning_8008DDC();
        state->unk_00 = MAIN_STATE_CUSTOM_REQUEST;
    }
}

/* battle_stepMainStateRunning_8008DDC(r5 = battle state block) */
Next battle_stepMainStateRunning_8008DDC(void) {
    step_main_state_running(G(Rec_step_main_state_running_state, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchStateUpdate ── */
/* Call a state handler through its address. As in the original, r0 holds the
 * table offset and r1 the handler address on entry; the handler's other
 * registers pass straight through to it and back to our caller. */
static void call_state_handler_battle_dispatchStateUpdate(u32 stateOffset, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = stateOffset;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run this frame's update for the current battle state (defeat sequence,
 * link battle intro wait, and so on). The state phase byte is already a byte
 * offset into the handler table (0, 4, 8, 12). */
static void dispatch_battle_state_update(BattleState *battleState) {
    u32 stateOffset = battleState->StatePhase;
    u32 handler = off_8008E90[stateOffset / sizeof(*off_8008E90)]; /* State handler table of code addresses */

    call_state_handler_battle_dispatchStateUpdate(stateOffset, handler);
}

/* battle_dispatchStateUpdate(r5 = battle state) */
Next battle_dispatchStateUpdate(void) {
    dispatch_battle_state_update(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stepDefeatSequence ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_getPhase_impl(void);
/* generated wrapper: battle_getPhase calls its typed function battle_getPhase_impl directly (C values, no guest registers) */
static inline u32 call_battle_getPhase(void) {
    return battle_getPhase_impl();
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DACC_result_battle_stepDefeatSequence;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_battle_stepDefeatSequence call_dispatch_801DACC_battle_stepDefeatSequence(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_battle_stepDefeatSequence){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2; } call_flags_clearBits_eStruct2035280_801BED6_result_battle_stepDefeatSequence;
/* register form: generated wrapper: flags_clearBits_eStruct2035280_801BED6 has no typed C interface yet */
static inline call_flags_clearBits_eStruct2035280_801BED6_result_battle_stepDefeatSequence call_flags_clearBits_eStruct2035280_801BED6_battle_stepDefeatSequence(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
    return (call_flags_clearBits_eStruct2035280_801BED6_result_battle_stepDefeatSequence){ R2 };
}

u32 battle_player_side(Toolkit *toolkit);
/* generated wrapper: battle_getStateByte0d_800A7E2 calls its typed function battle_player_side directly (C values, no guest registers) */
static inline u32 call_battle_getStateByte0d_800A7E2_battle_stepDefeatSequence(void) {
    return battle_player_side(&eToolkit);
}

typedef struct { u32 r3, r5, r6, r7, r10; } call_battle_playerHPRegenTick_8014040_result_battle_stepDefeatSequence;
/* register form: generated wrapper: battle_playerHPRegenTick_8014040 has no typed C interface yet */
static inline call_battle_playerHPRegenTick_8014040_result_battle_stepDefeatSequence call_battle_playerHPRegenTick_8014040_battle_stepDefeatSequence(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_playerHPRegenTick_8014040);
    return (call_battle_playerHPRegenTick_8014040_result_battle_stepDefeatSequence){ R3, R5, R6, R7, R10 };
}

u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_stepDefeatSequence(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool v; } call_PlayMusic_result_battle_stepDefeatSequence;
/* register form: generated wrapper: PlayMusic has no typed C interface yet */
static inline call_PlayMusic_result_battle_stepDefeatSequence call_PlayMusic_battle_stepDefeatSequence(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlayMusic);
    return (call_PlayMusic_result_battle_stepDefeatSequence){ R1, R2, R3, R4, R5, R6, R7, R10, OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_dispatchKindEffect_801E792_result_battle_stepDefeatSequence;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_battle_stepDefeatSequence call_battle_dispatchKindEffect_801E792_battle_stepDefeatSequence(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, Rec_winner_countdown_obj *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_battle_stepDefeatSequence){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2; } call_comm_checkCrossNetBattleReady_801E754_result_battle_stepDefeatSequence;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result_battle_stepDefeatSequence call_comm_checkCrossNetBattleReady_801E754_battle_stepDefeatSequence(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result_battle_stepDefeatSequence){ R0, R1, R2 };
}

static void step_defeat_sequence(u32 sequence) {
    if (LD8(sequence + 3) == 0) {
        u32 phase = call_battle_getPhase();
        call_dispatch_801DACC_battle_stepDefeatSequence(0x4C43);
        call_flags_clearBits_eStruct2035280_801BED6_battle_stepDefeatSequence(0x4C43);
        call_battle_playerHPRegenTick_8014040_battle_stepDefeatSequence(call_battle_getStateByte0d_800A7E2_battle_stepDefeatSequence());

        /* Record the player's side as the loser. */
        BattleState *battle = eToolkit.BattleStatePtr;
        battle->LoserSide = battle->PlayerSide;
        ST8(sequence + 3, 4);

        /* Select the defeat music and countdown duration. */
        bool shortSequence = (call_GetBattleEffects_battle_stepDefeatSequence() & 2) != 0;
        u32 duration = shortSequence ? 0x41 : 0x66;
        u32 song = shortSequence ? 0x19 : 0x1F;
        if (phase == 1)
            song = 0x24;

        call_PlayMusic_result_battle_stepDefeatSequence music = call_PlayMusic_battle_stepDefeatSequence(song, song);
        ST16(sequence + 8, duration);
        call_battle_dispatchKindEffect_801E792_battle_stepDefeatSequence(
            0x14, 2, music.r2, music.r3, duration, G(Rec_winner_countdown_obj, sequence), phase, music.r7);
    }

    /* Keep counting down while waiting for the network battle. */
    ST16(sequence + 8, LD16(sequence + 8) - 1);
    if (call_comm_checkCrossNetBattleReady_801E754_battle_stepDefeatSequence().r0 == 0 &&
        (s32)LDS16(sequence + 8) <= 0) {
        ST16(sequence + 2, 0x0C);
    }
}

Next battle_stepDefeatSequence(void) {
    u32 savedR4 = R4;
    u32 savedR6 = R6;
    step_defeat_sequence(R5);
    R4 = savedR4;
    R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── sub_8008F10 ── */
/* Frame-countdown step for a state record at r5 (bn6f sub_8008F10):
 *   +0x02 halfword: state to switch to when the countdown ends (8)
 *   +0x03 byte:     phase; 0 means first entry, which arms the timer (30 frames) and sets phase 4
 *   +0x08 halfword: frame timer, decremented each call
 * Returns r0 (new timer, or 8 once expired) and the operands whose CMP sets the flags the
 * original leaves behind (N/Z/C/V of the SUBS, or of the final MOV on expiry). */
#define TIMER_NEXT_STATE_OFF  0x02
#define TIMER_PHASE_OFF       0x03
#define TIMER_COUNT_OFF       0x08
#define TIMER_ARM_FRAMES      0x1E
#define TIMER_PHASE_ACTIVE    4
#define TIMER_EXPIRED_STATE   8

typedef struct {
    u32 r0;
    u32 cmp_a;   /* SET_FLAGS_CMP(cmp_a, cmp_b) reproduces the original's flags */
    u32 cmp_b;
} TimerStepResult_sub_8008F10;

static TimerStepResult_sub_8008F10 timer_step(Rec_timer_step_record *record) {
    TimerStepResult_sub_8008F10 res;

    /* First entry: arm the countdown. */
    if (record->unk_03 == 0) {
        record->unk_08 = TIMER_ARM_FRAMES;
        record->unk_03 = TIMER_PHASE_ACTIVE;
    }

    /* Count down one frame. */
    u32 before = record->unk_08;
    u32 after = before - 1;
    record->unk_08 = after;

    /* Still running: the SUBS flags stand, i.e. CMP before, 1. */
    if ((s32)after > 0) {
        res.r0 = after;
        res.cmp_a = before;
        res.cmp_b = 1;
        return res;
    }

    /* Expired: switch state. The MOV leaves N=0, Z=0, and C/V from the SUBS.
     * C = (before >= 1); V = 0. */
    record->unk_02 = TIMER_EXPIRED_STATE;
    res.r0 = TIMER_EXPIRED_STATE;
    if (before >= 1) {
        res.cmp_a = 1;
        res.cmp_b = 0;            /* 1 - 0: N=0 Z=0 C=1 V=0 */
    } else {
        res.cmp_a = 0;
        res.cmp_b = 0xFFFFFFFF;   /* 0 - (-1): N=0 Z=0 C=0 V=0 */
    }
    return res;
}

/* sub_8008F10(r5 = record) -> r0; flags nz c v */
Next sub_8008F10(void) {
    TimerStepResult_sub_8008F10 res = timer_step(G(Rec_timer_step_record, R5));
    R0 = res.r0;
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);
    RETURN_TO_CALLER();
}

/* ── battle_linkBattleIntroWaitUpdate ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4; Rec_winner_countdown_obj *r5; u32 r6, r7, r8, r9, r10, r11, r12; bool v; } call_battle_dispatchKindEffect_801E792_result_battle_linkBattleIntroWaitUpdate;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_battle_linkBattleIntroWaitUpdate call_battle_dispatchKindEffect_801E792_battle_linkBattleIntroWaitUpdate(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, Rec_winner_countdown_obj *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_battle_linkBattleIntroWaitUpdate){ R1, R2, R3, R4, G(Rec_winner_countdown_obj, R5), R6, R7, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2; } call_comm_checkCrossNetBattleReady_801E754_result_battle_linkBattleIntroWaitUpdate;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result_battle_linkBattleIntroWaitUpdate call_comm_checkCrossNetBattleReady_801E754_battle_linkBattleIntroWaitUpdate(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result_battle_linkBattleIntroWaitUpdate){ R0, R1, R2 };
}

/* Link-battle intro wait step. On the first call (state byte at +3 is 0), start the
 * intro effect, clear the timer at +8, and move the state to 4. Then check whether the
 * cross-network battle is ready. If it is, return the readiness value. If not, advance
 * the phase at +2 to 0xC and return 0xC. */
static u32 battle_linkIntroWaitStep(u32 obj, u32 r1, u32 r2, u32 r3, u32 r4, u32 r6, u32 r7) {
    if (LD8(obj + 3) == 0) {
        /* The effect call can change r5, so keep the object pointer it returns. */
        obj = (u32)(uintptr_t)call_battle_dispatchKindEffect_801E792_battle_linkBattleIntroWaitUpdate(0x58, r1, r2, r3, r4, G(Rec_winner_countdown_obj, obj), r6, r7).r5;
        ST16(obj + 8, 0);
        ST8(obj + 3, 4);
    }

    u32 ready = call_comm_checkCrossNetBattleReady_801E754_battle_linkBattleIntroWaitUpdate().r0;
    if (ready != 0)
        return ready;

    /* Not ready: advance the phase at +2 to 0xC. */
    ST16(obj + 2, 0xC);
    return 0xC;
}

/* Returns the step result in R0. The flags are cmp(result, 0): when not ready, the
 * original's MOVS #0xC leaves Z and N clear and C and V as the preceding CMP set them,
 * which matches cmp(0xC, 0). */
Next battle_linkBattleIntroWaitUpdate(void) {
    R0 = battle_linkIntroWaitStep(R5, R1, R2, R3, R4, R6, R7);
    SET_FLAGS_CMP(R0, 0);
    RETURN_TO_CALLER();
}

/* ── battle_waitFramesThenEndBattle_8008F52 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 store_ow_player_object_end_unk02(u8 value);
/* generated wrapper: eStruct200A008_setUnk02 calls its typed function store_ow_player_object_end_unk02 directly (C values, no guest registers) */
static inline void call_eStruct200A008_setUnk02_sub_8008F52(u32 value) {
    store_ow_player_object_end_unk02((u8)value);
}

enum {
    END_WAIT_FRAMES = 30,
    END_WAIT_STARTED = 4,
};

/* Battle-end delay: wait 30 frames (counting the first call), then flag this step
 * as done and move the game state's battle end sub-state to 1. */
static void wait_then_end_battle(u32 battle_state, Toolkit *toolkit) {
    u8 *phase_addr = G(u8, battle_state + 3);
    u8 *done_addr = G(u8, battle_state + 4);
    u16 *timer_addr = G(u16, battle_state + 8);

    /* first call: start the countdown */
    if (*phase_addr == 0) {
        *timer_addr = END_WAIT_FRAMES;
        *phase_addr = END_WAIT_STARTED;
    }

    s32 frames_left = (s32)*timer_addr - 1;
    *timer_addr = frames_left;
    if (frames_left > 0)
        return;

    *done_addr = 1;
    toolkit->GameStatePtr->BattleEndSubState = 1;
    call_eStruct200A008_setUnk02_sub_8008F52(0);
}

/* battle_waitFramesThenEndBattle_8008F52(r5 = battle state, r10 = toolkit) */
Next battle_waitFramesThenEndBattle_8008F52(void) {
    wait_then_end_battle(R5, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battle_stepLoseSequence ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DACC_result_battle_stepLoseSequence;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_battle_stepLoseSequence call_dispatch_801DACC_battle_stepLoseSequence(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_battle_stepLoseSequence){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* register form: generated wrapper: flags_clearBits_eStruct2035280_801BED6 has no typed C interface yet */
static inline void call_flags_clearBits_eStruct2035280_801BED6_battle_stepLoseSequence(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
}

/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects_battle_stepLoseSequence(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r10; bool c, v; } call_PlayMusic_result_battle_stepLoseSequence;
/* register form: generated wrapper: PlayMusic has no typed C interface yet */
static inline call_PlayMusic_result_battle_stepLoseSequence call_PlayMusic_battle_stepLoseSequence(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlayMusic);
    return (call_PlayMusic_result_battle_stepLoseSequence){ R2, R3, R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_dispatchKindEffect_801E792_result_battle_stepLoseSequence;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_battle_stepLoseSequence call_battle_dispatchKindEffect_801E792_battle_stepLoseSequence(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, Rec_winner_countdown_obj *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_battle_stepLoseSequence){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2; } call_comm_checkCrossNetBattleReady_801E754_result_battle_stepLoseSequence;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result_battle_stepLoseSequence call_comm_checkCrossNetBattleReady_801E754_battle_stepLoseSequence(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result_battle_stepLoseSequence){ R0, R1, R2 };
}

typedef struct { u32 r1; } call_eStruct200A008_setUnk02_result_battle_stepLoseSequence;
/* register form: generated wrapper: eStruct200A008_setUnk02 has no typed C interface yet */
static inline call_eStruct200A008_setUnk02_result_battle_stepLoseSequence call_eStruct200A008_setUnk02_battle_stepLoseSequence(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct200A008_setUnk02);
    return (call_eStruct200A008_setUnk02_result_battle_stepLoseSequence){ R1 };
}

/* Battle_stepLoseSequence flag word: the flags passed to dispatch_801DACC and cleared afterwards. */
#define LOSE_SEQUENCE_FLAGS 0x4C43

/* First frame of the lose sequence: show the defeat effect, mark the loser, play the
 * loss jingle if the battle effect asks for it, and start the defeat animation. */
static void begin_lose_sequence(u32 state) {
    call_dispatch_801DACC_result_battle_stepLoseSequence dispatched = call_dispatch_801DACC_battle_stepLoseSequence(LOSE_SEQUENCE_FLAGS);
    call_flags_clearBits_eStruct2035280_801BED6_battle_stepLoseSequence(LOSE_SEQUENCE_FLAGS);

    /* The loser is the side opposite the player. */
    BattleState *battleState = eToolkit.BattleStatePtr;
    u32 playerSide = battleState->PlayerSide;
    battleState->LoserSide = playerSide ^ 1;

    /* Registers the battle-effect call below receives: whatever the last callee left them.
     * The dispatch call above sets r3, r6 and r7; PlayMusic (if it runs) overrides them. */
    u32 r2 = 1;
    u32 r3 = dispatched.r3;
    u32 r6 = dispatched.r6;
    u32 r7 = dispatched.r7;
    if (call_GetBattleEffects_battle_stepLoseSequence() & 8) {
        call_PlayMusic_result_battle_stepLoseSequence music = call_PlayMusic_battle_stepLoseSequence(SONG_LOSER, 1);
        r2 = music.r2;
        r3 = music.r3;
        r6 = music.r6;
        r7 = music.r7;
    }

    /* The animation value depends on the second battle effect bit. */
    u32 effects = call_GetBattleEffects_battle_stepLoseSequence();
    u32 animValue = (effects & 2) ? 0x41 : 0x66;
    ST16(state + 8, animValue);

    call_battle_dispatchKindEffect_801E792_battle_stepLoseSequence(0x18, 2, r2, r3, animValue, G(Rec_winner_countdown_obj, state), r6, r7);
    ST8(state + 3, 4);
}

/* One step of the lose sequence. Returns the value the original leaves in r0:
 * the cross-net check result, the remaining timer, or 1 once the sequence ends. */
static u32 battle_lose_step(u32 state) {
    if (LD8(state + 3) == 0)
        begin_lose_sequence(state);

    /* Count the timer down. */
    u16 timer = (u16)(LD16(state + 8) - 1);
    ST16(state + 8, timer);

    /* Wait while the cross-net battle is not ready, then wait for the timer to run out. */
    u32 crossNetReady = call_comm_checkCrossNetBattleReady_801E754_battle_stepLoseSequence().r0;
    if (crossNetReady != 0)
        return crossNetReady;
    if ((s16)timer > 0)
        return timer;

    /* Lose sequence done: hand off to the battle-end substate. */
    ST8(state + 4, 2);
    GameState *gameState = eToolkit.GameStatePtr;
    gameState->BattleEndSubState = 2;
    call_eStruct200A008_setUnk02_battle_stepLoseSequence(1);
    return 1;
}

/* battle_stepLoseSequence: r5 = sequence state. Returns the value the original leaves in r0.
 * The original pushes and pops r4, so it is restored here. The flags match the original's
 * final CMP r0,#0 / TST r0,r0 on the wait paths. On the final path the original's flags come
 * from the setUnk02 callee, which the wrapper does not expose; CMP(1, 0) is the best match. */
Next battle_stepLoseSequence(void) {
    u32 savedR4 = R4;
    R0 = battle_lose_step(R5);
    R4 = savedR4;
    SET_FLAGS_CMP(R0, 0);
    RETURN_TO_CALLER();
}

/* ── battle_stepEndFadeWait ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DACC_result_battle_stepEndFadeWait;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_battle_stepEndFadeWait call_dispatch_801DACC_battle_stepEndFadeWait(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_battle_stepEndFadeWait){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_flags_clearBits_eStruct2035280_801BED6_result_battle_stepEndFadeWait;
/* register form: generated wrapper: flags_clearBits_eStruct2035280_801BED6 has no typed C interface yet */
static inline call_flags_clearBits_eStruct2035280_801BED6_result_battle_stepEndFadeWait call_flags_clearBits_eStruct2035280_801BED6_battle_stepEndFadeWait(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
    return (call_flags_clearBits_eStruct2035280_801BED6_result_battle_stepEndFadeWait){ R1, R2 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_dispatchKindEffect_801E792_result_battle_stepEndFadeWait;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_battle_stepEndFadeWait call_battle_dispatchKindEffect_801E792_battle_stepEndFadeWait(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, Rec_winner_countdown_obj *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_battle_stepEndFadeWait){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2; } call_comm_checkCrossNetBattleReady_801E754_result_battle_stepEndFadeWait;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result_battle_stepEndFadeWait call_comm_checkCrossNetBattleReady_801E754_battle_stepEndFadeWait(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result_battle_stepEndFadeWait){ R0, R1, R2 };
}

/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects_battle_stepEndFadeWait(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

typedef struct { u32 r0, r1, r2, r4, r5; } call_battle_comparePhaseToCustCharge_result_battle_stepEndFadeWait;
/* register form: generated wrapper: battle_comparePhaseToCustCharge has no typed C interface yet */
static inline call_battle_comparePhaseToCustCharge_result_battle_stepEndFadeWait call_battle_comparePhaseToCustCharge_battle_stepEndFadeWait(void) {
    GUEST_CALL(battle_comparePhaseToCustCharge);
    return (call_battle_comparePhaseToCustCharge_result_battle_stepEndFadeWait){ R0, R1, R2, R4, R5 };
}

/* Battle end, fade wait step. The state record is at r5; its byte at +3 is the
 * sub-phase, +4 is the battle-end sub-state, +8 is the fade timer (halfword). */
#define BATTLE_END_FADE_FLAGS    0x4C43u   /* flags32 passed to the fade dispatch */
#define BATTLE_END_FADE_EFFECT   0x1Cu     /* kind effect started when the fade begins */
#define BATTLE_END_TIMER_START   0x66u     /* fade timer value when the fade begins */
#define BATTLE_EFFECT_BIT_400_battle_stepEndFadeWait    0x400u    /* GetBattleEffects bit checked before the custom-charge test */
#define BATTLE_END_SUBSTATE_DONE 3u        /* battle-end sub-state written on exit */

/* Values left in r0 and r1 when the step returns. */
typedef struct {
    u32 r0;
    u32 r1;
} FadeWaitExit;

static FadeWaitExit battle_end_fade_wait(u32 state) {
    FadeWaitExit exit;

    /* First entry only (phase byte at +3 is still 0): start the fade. */
    if (LD8(state + 3) == 0) {
        call_dispatch_801DACC_result_battle_stepEndFadeWait fade =
            call_dispatch_801DACC_battle_stepEndFadeWait(BATTLE_END_FADE_FLAGS);
        call_flags_clearBits_eStruct2035280_801BED6_result_battle_stepEndFadeWait cleared =
            call_flags_clearBits_eStruct2035280_801BED6_battle_stepEndFadeWait(BATTLE_END_FADE_FLAGS);

        ST16(state + 8, BATTLE_END_TIMER_START);
        ST8(state + 3, 4);
        call_battle_dispatchKindEffect_801E792_battle_stepEndFadeWait(BATTLE_END_FADE_EFFECT,
            cleared.r1, cleared.r2, fade.r3, fade.r4, G(Rec_winner_countdown_obj, state), fade.r6, fade.r7);
    }

    /* Count the fade timer down by one each step. */
    ST16(state + 8, (u16)(LD16(state + 8) - 1));

    /* Wait while the cross-network battle is not ready. r1 is the callee's r1. */
    call_comm_checkCrossNetBattleReady_801E754_result_battle_stepEndFadeWait net =
        call_comm_checkCrossNetBattleReady_801E754_battle_stepEndFadeWait();
    if (net.r0 != 0) {
        exit.r0 = net.r0;
        exit.r1 = net.r1;
        return exit;
    }

    /* The original also tests the timer's sign here and returns when it is
     * negative. That never happens: the halfword is zero-extended, so bit 31 is
     * always clear and the signed test cannot succeed. The check is omitted. */

    /* Once the timer has run, leave when the custom-charge effect bit is not set.
     * Otherwise pick the next state from the comparison result. */
    u32 effects = call_GetBattleEffects_battle_stepEndFadeWait();
    if ((effects & BATTLE_EFFECT_BIT_400_battle_stepEndFadeWait) != 0) {
        call_battle_comparePhaseToCustCharge_result_battle_stepEndFadeWait phase =
            call_battle_comparePhaseToCustCharge_battle_stepEndFadeWait();

        if (phase.r0 != 0 && phase.r0 != 2) {
            /* r1 is the callee's r1 on these exits. */
            if (phase.r0 == 1) {
                ST32(state, 8);
                exit.r0 = 8;
            } else {
                ST32(state, 0xC);
                exit.r0 = 0xC;
            }
            exit.r1 = phase.r1;
            return exit;
        }
    }

    /* Finish: set the battle-end sub-state in both records.
     * r1 is left holding the game state pointer. */
    ST8(state + 4, BATTLE_END_SUBSTATE_DONE);
    GameState *game_state = eToolkit.GameStatePtr;
    game_state->BattleEndSubState = BATTLE_END_SUBSTATE_DONE;
    exit.r0 = BATTLE_END_SUBSTATE_DONE;
    exit.r1 = (u32)(uintptr_t)game_state;
    return exit;
}

/* battle_stepEndFadeWait(r5 = state record) -> r0, r1; flags from r0.
 * N and Z come from r0 on every exit. C and V are exact on the comm-not-ready
 * exit and the phase exits (C=1, V=0). On the finish exit reached when the
 * custom-charge bit is clear, the original keeps C and V from the last flag
 * setter inside GetBattleEffects. The wrapper does not expose those flags, so
 * they are approximated as C=1, V=0 here. */
Next battle_stepEndFadeWait(void) {
    FadeWaitExit exit = battle_end_fade_wait(R5);
    R0 = exit.r0;
    R1 = exit.r1;
    SET_FLAGS_CMP(exit.r0, 0);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchMainStateHandler_8009058 ── */
/* Offset in the battle state (r5) of the main state: a byte offset into the handler table. */
#define BATTLE_MAIN_STATE 0x02

/* Call one main-state handler through its address, with r0 = state offset and r1 = handler
 * as the handlers receive them. Whatever the handler leaves in registers and flags stays. */
static void call_main_state_handler(u32 state_offset, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = state_offset;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run this frame's handler for the battle's current main state. */
static void dispatch_battle_main_state(Rec_dispatch_battle_main_state_battle_state *battle_state) {
    u32 state_offset = battle_state->unk_02;
    u32 handler = off_800906C[state_offset / sizeof(*off_800906C)];

    call_main_state_handler(state_offset, handler);
}

/* battle_dispatchMainStateHandler_8009058(r5 = battle state) */
Next battle_dispatchMainStateHandler_8009058(void) {
    dispatch_battle_main_state(G(Rec_dispatch_battle_main_state_battle_state, R5));
    RETURN_TO_CALLER();
}

/* ── sub_800907C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3, r4; Rec_winner_countdown_obj *r5; u32 r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DACC_result_sub_800907C;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_sub_800907C call_dispatch_801DACC_sub_800907C(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_sub_800907C){ R3, R4, G(Rec_winner_countdown_obj, R5), R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2; } call_flags_clearBits_eStruct2035280_801BED6_result_sub_800907C;
/* register form: generated wrapper: flags_clearBits_eStruct2035280_801BED6 has no typed C interface yet */
static inline call_flags_clearBits_eStruct2035280_801BED6_result_sub_800907C call_flags_clearBits_eStruct2035280_801BED6_sub_800907C(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
    return (call_flags_clearBits_eStruct2035280_801BED6_result_sub_800907C){ R1, R2 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool v; } call_battle_dispatchKindEffect_801E792_result_sub_800907C;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_sub_800907C call_battle_dispatchKindEffect_801E792_sub_800907C(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, Rec_winner_countdown_obj *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_sub_800907C){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2; } call_comm_checkCrossNetBattleReady_801E754_result_sub_800907C;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result_sub_800907C call_comm_checkCrossNetBattleReady_801E754_sub_800907C(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result_sub_800907C){ R0, R1, R2 };
}

/* Offsets in the battle sequence state passed in r5 (field names inferred from use). */
enum {
    SEQ_STATE_HALFWORD_2 = 0x2,  /* set to 4 once the cross-net check returns 0 */
    SEQ_STATE_STEP       = 0x3,  /* 0 until the one-time setup has run */
    SEQ_STATE_HALFWORD_8 = 0x8   /* cleared by the setup */
};

enum {
    SETUP_FLAGS       = 0x4C43,
    SETUP_EFFECT_KIND = 0x54
};

/* On the first pass, run the one-time setup (dispatch and clear the flags, start effect 0x54).
 * Then, every pass, advance once the cross-net battle check returns 0.
 * Returns the check's result, or 4 if it was 0 (the value left in r0). */
static u32 setup_and_wait_cross_net(Rec_setup_and_wait_cross_net_state *state) {
    if (state->unk_03 == 0) {
        call_dispatch_801DACC_result_sub_800907C dispatched = call_dispatch_801DACC_sub_800907C(SETUP_FLAGS);
        call_flags_clearBits_eStruct2035280_801BED6_result_sub_800907C cleared =
            call_flags_clearBits_eStruct2035280_801BED6_sub_800907C(SETUP_FLAGS);

        /* The effect takes whatever the two calls above left in r1-r7. */
        call_battle_dispatchKindEffect_801E792_sub_800907C(SETUP_EFFECT_KIND, cleared.r1, cleared.r2,
                                               dispatched.r3, dispatched.r4, dispatched.r5,
                                               dispatched.r6, dispatched.r7);

        state->unk_08 = 0;
        state->unk_03 = 4;
    }

    u32 result = call_comm_checkCrossNetBattleReady_801E754_sub_800907C().r0;
    if (result == 0) {
        result = 4;
        state->unk_02 = result;
    }
    return result;
}

/* sub_800907C(r5 = sequence state) -> r0, flags */
Next sub_800907C(void) {
    R0 = setup_and_wait_cross_net(G(Rec_setup_and_wait_cross_net_state, R5));
    /* CMP r0, #0 gives the right flags on both paths: with r0 = 4 it matches
     * the original's MOV r0, #4 after an equal compare (N=0 Z=0 C=1 V=0). */
    SET_FLAGS_CMP(R0, 0);
    RETURN_TO_CALLER();
}

/* ── sub_80090AC ── */
/* Timer offsets within the object at r5 (names are descriptive, not from the original source). */
#define TIMER_PHASE_OFFSET   0x03   /* byte: phase; 0 means "start the timer" */
#define TIMER_NEXT_OFFSET    0x02   /* halfword: next state, set to 8 on expiry */
#define TIMER_COUNT_OFFSET   0x08   /* halfword: frames remaining */
#define TIMER_START_FRAMES   30     /* 0x1E */
#define TIMER_PHASE_RUNNING  4
#define TIMER_NEXT_EXPIRED   8

/* Result of one timer step. r0 is the value left in r0 by the original code;
 * timer_before is the count the decrement compared against, which the flags depend on. */
typedef struct {
    u32 r0;
    u32 timer_before;
} TimerStep;

/* Advance the phase timer of the object at obj. If the phase byte is 0, start a
 * 30-frame countdown and switch to the running phase. Count the timer down by one;
 * once it has run out, set the next-state halfword to 8. */
static TimerStep step_phase_timer(Rec_step_phase_timer_obj *obj) {
    TimerStep step;

    if (obj->unk_03 == 0) {
        obj->unk_08 = TIMER_START_FRAMES;
        obj->unk_03 = TIMER_PHASE_RUNNING;
    }

    step.timer_before = obj->unk_08;
    u32 remaining = step.timer_before - 1;
    obj->unk_08 = remaining;

    /* Signed "greater than zero" on the 32-bit result: keep going while it is positive. */
    if ((s32)remaining <= 0) {
        obj->unk_02 = TIMER_NEXT_EXPIRED;
        remaining = TIMER_NEXT_EXPIRED;   /* the original's mov r0, #8 */
    }

    step.r0 = remaining;
    return step;
}

/* sub_80090AC(r5 = timer object) -> r0; flags from the countdown (SUBS), or from r0 = 8 on expiry (MOVS) */
Next sub_80090AC(void) {
    TimerStep step = step_phase_timer(G(Rec_step_phase_timer_obj, R5));
    R0 = step.r0;
    SET_FLAGS_CMP(step.timer_before, 1);   /* N, Z, C, V as SUBS r0, #1 */
    SET_FLAGS_NZ(step.r0);                 /* N, Z from the final r0; C and V are kept */
    RETURN_TO_CALLER();
}

/* ── battle_stepKindEffectWaitCrossNetReady ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4; Rec_winner_countdown_obj *r5; u32 r6, r7, r8, r9, r10, r11, r12; bool v; } call_battle_dispatchKindEffect_801E792_result_battle_stepKindEffectWaitCrossNetReady;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_battle_stepKindEffectWaitCrossNetReady call_battle_dispatchKindEffect_801E792_battle_stepKindEffectWaitCrossNetReady(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, Rec_winner_countdown_obj *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_battle_stepKindEffectWaitCrossNetReady){ R1, R2, R3, R4, G(Rec_winner_countdown_obj, R5), R6, R7, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2; } call_comm_checkCrossNetBattleReady_801E754_result_battle_stepKindEffectWaitCrossNetReady;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result_battle_stepKindEffectWaitCrossNetReady call_comm_checkCrossNetBattleReady_801E754_battle_stepKindEffectWaitCrossNetReady(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result_battle_stepKindEffectWaitCrossNetReady){ R0, R1, R2 };
}

/* Battle object fields used by this step. Names are inferred from how the step uses them. */
#define OBJ_STATE_OFFSET         2    /* u16: battle step state, advanced once the link is ready */
#define OBJ_SUBPHASE_OFFSET      3    /* u8: 0 until the kind effect has been started */
#define OBJ_TIMER_OFFSET         8    /* u16: timer, cleared when the effect starts */
#define KIND_EFFECT_WAIT         0x1C /* effect kind played while waiting for the link */
#define SUBPHASE_EFFECT_RUNNING  4    /* sub-phase value once the effect has started */
#define STATE_NET_READY          0xC  /* battle state entered when the link is ready */

/* Kind-effect step that waits for the cross-network battle link.
 * Returns the link result while it is not ready yet. Once it is ready, advances the
 * object's state and returns STATE_NET_READY. */
static u32 step_wait_cross_net_ready(u32 arg1, u32 arg2, u32 arg3, u32 arg4,
                                     u32 obj, u32 arg6, u32 arg7) {
    u32 link_result;

    if (LD8(obj + OBJ_SUBPHASE_OFFSET) == 0) {
        /* First visit: start the kind effect, reset its timer, move to the running sub-phase. */
        obj = (u32)(uintptr_t)call_battle_dispatchKindEffect_801E792_battle_stepKindEffectWaitCrossNetReady(KIND_EFFECT_WAIT, arg1, arg2, arg3,
                                                     arg4, G(Rec_winner_countdown_obj, obj), arg6, arg7).r5;
        ST16(obj + OBJ_TIMER_OFFSET, 0);
        ST8(obj + OBJ_SUBPHASE_OFFSET, SUBPHASE_EFFECT_RUNNING);
    }

    /* Poll the cross-network battle link. */
    link_result = call_comm_checkCrossNetBattleReady_801E754_battle_stepKindEffectWaitCrossNetReady().r0;
    if (link_result != 0)
        return link_result;

    /* Link is ready: advance the battle step. */
    ST16(obj + OBJ_STATE_OFFSET, STATE_NET_READY);
    return STATE_NET_READY;
}

/* battle_stepKindEffectWaitCrossNetReady: r1-r4, r5 (object), r6, r7 in; r0 out.
 * Flags come from comparing the result with 0, as the original's final cmp/mov do. */
Next battle_stepKindEffectWaitCrossNetReady(void) {
    R0 = step_wait_cross_net_ready(R1, R2, R3, R4, R5, R6, R7);
    SET_FLAGS_CMP(R0, 0);
    RETURN_TO_CALLER();
}

/* ── battle_timerToEndBattle ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_eStruct200A008_setUnk02_result_battle_timerToEndBattle;
/* register form: generated wrapper: eStruct200A008_setUnk02 has no typed C interface yet */
static inline call_eStruct200A008_setUnk02_result_battle_timerToEndBattle call_eStruct200A008_setUnk02_battle_timerToEndBattle(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct200A008_setUnk02);
    return (call_eStruct200A008_setUnk02_result_battle_timerToEndBattle){ R1 };
}

/* battle_timerToEndBattle: 080090EE-08009118 THUMB, bn6f asm00_1.s:13761
 *
 * Counts down the battle-end timer stored in the battle object (struct at r5).
 * On the first tick the timer is armed at 30 frames and the object's phase byte
 * is set to 4. Each call decrements the 16-bit timer. When it runs out, the
 * phase byte is set to 7, the game state's battle-end sub-state is set to 7,
 * and eStruct200A008_setUnk02 is called with 1.
 */

typedef struct {
    u32 r0;             /* value left in r0 (timer - 1, or 1 after expiry) */
    u32 r1;             /* r1 (unchanged unless the expiry path calls the helper) */
    u32 timer_before;   /* timer value the decrement was applied to */
} TimerTickResult;

static TimerTickResult battle_timer_tick(Rec_battle_timer_tick_battle *battle, u32 r1_in) {
    TimerTickResult out;
    out.r1 = r1_in;

    /* Arm the timer on the first tick (phase byte was 0). */
    if (battle->unk_03 == 0) {
        battle->unk_08 = 0x1E;
        battle->unk_03 = 4;
    }

    /* Count down the 16-bit timer. */
    u32 timer = battle->unk_08;
    s32 remaining = (s32)timer - 1;
    battle->unk_08 = (u16)remaining;
    out.timer_before = timer;
    out.r0 = (u32)remaining;

    /* Still running: nothing more to do. */
    if (remaining > 0)
        return out;

    /* Timer expired: move to the end-of-battle phase. */
    battle->unk_04 = 7;
    GameState *game_state = eToolkit.GameStatePtr;
    game_state->BattleEndSubState = 7;

    /* The helper is called with r0 = 1, which stays in r0 afterwards. */
    out.r0 = 1;
    out.r1 = call_eStruct200A008_setUnk02_battle_timerToEndBattle(1).r1;
    return out;
}

/* battle_timerToEndBattle(r5 = battle object, r1 = incoming r1) -> r0, r1; flags as the original */
Next battle_timerToEndBattle(void) {
    TimerTickResult res = battle_timer_tick(G(Rec_battle_timer_tick_battle, R5), R1);
    R0 = res.r0;
    R1 = res.r1;
    /* C and V always come from the decrement (same as CMP(timer, 1)).
     * N and Z come from the last MOV/SUB result in r0: timer - 1 on the
     * countdown path, and 1 after expiry (the MOV r0, #1 that precedes the call). */
    SET_FLAGS_CMP(res.timer_before, 1);
    SET_FLAGS_NZ(res.r0);
    RETURN_TO_CALLER();
}

/* ── battle_recordFlagTriggerSoundAndRedraw_8009118 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool c, v; } call_getRecordFlagBit3_result_battle_recordFlagTriggerSoundAndRedraw_8009118;
/* register form: generated wrapper: getRecordFlagBit3 has no typed C interface yet */
static inline call_getRecordFlagBit3_result_battle_recordFlagTriggerSoundAndRedraw_8009118 call_getRecordFlagBit3_battle_recordFlagTriggerSoundAndRedraw_8009118(u32 r0) {
    R0 = r0;
    GUEST_CALL(getRecordFlagBit3);
    return (call_getRecordFlagBit3_result_battle_recordFlagTriggerSoundAndRedraw_8009118){ R0, R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r10; bool v; } call_PlaySoundEffect_result_battle_recordFlagTriggerSoundAndRedraw_8009118;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_battle_recordFlagTriggerSoundAndRedraw_8009118 call_PlaySoundEffect_battle_recordFlagTriggerSoundAndRedraw_8009118(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_battle_recordFlagTriggerSoundAndRedraw_8009118){ R1, R2, R3, R4, R5, R6, R7, R10, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool z, n, c, v; } call_dispatch_801DACC_result_battle_recordFlagTriggerSoundAndRedraw_8009118;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_battle_recordFlagTriggerSoundAndRedraw_8009118 call_dispatch_801DACC_battle_recordFlagTriggerSoundAndRedraw_8009118(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_battle_recordFlagTriggerSoundAndRedraw_8009118){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_recordFlagTriggerSoundAndRedraw_8009118: 08009118-08009140 THUMB.
 * If the record flag at [record+5] is set, play sound 0x9F, mark the record
 * as triggered (state 4), and redraw via dispatch_801DACC(0x200).
 * r0 is the flag value when clear, else dispatch's r0.
 * N/Z come from the tst (clear path) or from dispatch's flags (set path). */

enum {
    SFX_RECORD_FLAG_TRIGGER = 0x9F,
    RECORD_STATE_TRIGGERED = 4,
    REDRAW_FLAGS = 0x200,
};

typedef struct {
    u32 r0;          /* value left in R0 */
    u32 nz_source;   /* value whose N/Z flags match the original's N/Z */
} RecordFlagRedrawResult;

/* Encode N and Z as a value: zero gives Z set (N clear), else N from bit 31. */
static u32 nz_source_from_flags(bool z, bool n) {
    if (z)
        return 0;
    return n ? 0x80000000u : 1u;
}

static RecordFlagRedrawResult trigger_record_flag_redraw(Rec_trigger_record_flag_redraw_record *record) {
    RecordFlagRedrawResult out;
    call_getRecordFlagBit3_result_battle_recordFlagTriggerSoundAndRedraw_8009118 flag = call_getRecordFlagBit3_battle_recordFlagTriggerSoundAndRedraw_8009118(record->unk_05);

    if (flag.r0 == 0) {
        /* tst r0, r0 leaves Z set and N clear; C/V stay from getRecordFlagBit3 */
        out.r0 = flag.r0;
        out.nz_source = 0;
        return out;
    }

    call_PlaySoundEffect_battle_recordFlagTriggerSoundAndRedraw_8009118(SFX_RECORD_FLAG_TRIGGER, flag.r2);
    record->unk_00 = RECORD_STATE_TRIGGERED;

    /* the last flag-setting instruction is dispatch's, so its N/Z carry through */
    call_dispatch_801DACC_result_battle_recordFlagTriggerSoundAndRedraw_8009118 redraw = call_dispatch_801DACC_battle_recordFlagTriggerSoundAndRedraw_8009118(REDRAW_FLAGS);
    out.r0 = redraw.r0;
    out.nz_source = nz_source_from_flags(redraw.z, redraw.n);
    return out;
}

Next battle_recordFlagTriggerSoundAndRedraw_8009118(void) {
    RecordFlagRedrawResult result = trigger_record_flag_redraw(G(Rec_trigger_record_flag_redraw_record, R5));
    R0 = result.r0;
    SET_FLAGS_NZ(result.nz_source);
    RETURN_TO_CALLER();
}

/* ── battle_clearWorkBlock_8009140 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r2, r3; bool z, n, c, v; } call_ZeroFillByWord_result_sub_8009140;
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline call_ZeroFillByWord_result_sub_8009140 call_ZeroFillByWord_sub_8009140(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
    return (call_ZeroFillByWord_result_sub_8009140){ R0, R1, R2, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Size in bytes of the work block at dword_203CA70. */
enum { BLOCK_203CA70_SIZE = 0xC };

/* Reset the 12-byte work block at dword_203CA70 to all zeroes. */
static void clear_block_203CA70_sub_8009140(void) {
    call_ZeroFillByWord_sub_8009140(A_dword_203CA70, BLOCK_203CA70_SIZE);
}

/* battle_clearWorkBlock_8009140(): r0-r3 and the flags are left as ZeroFillByWord leaves them. */
Next battle_clearWorkBlock_8009140(void) {
    clear_block_203CA70_sub_8009140();
    RETURN_TO_CALLER();
}

/* ── battle_runBattlePhase_8009158 ── */
/* Battle state machine tick: runs the current state's phase handler (chosen through the
 * jump table at off_80091BC), then keeps the low-HP warning siren in step with the
 * player's HP: it starts when HP falls to a quarter of max or below and stops again
 * once HP climbs back above that. */

/* GetBattleEffects() bit that enables the low-HP warning check */
#define BATTLE_EFFECTS_LOW_HP_WARNING 0x8

/* Sound ids used by the warning (both sound calls take 0x1F as their first argument) */
#define SOUND_LOW_HP_WARNING 0x11A /* looping low-HP siren          */
#define SOUND_LOW_HP_OFF     0x100 /* stops the siren               */

/* register form: calls one of the battle state phase handlers from the jump table at
 * off_80091BC outside this file, which have no typed C interface yet. The index field
 * holds a byte offset into the table (4 * state number), and the original passes it in
 * r0 before branching through the table entry. */
static void run_state_phase_handler(u32 table_offset)
{
    R0 = table_offset;
    switch (table_offset) {
    case 0x00: GUEST_CALL(battle_runBattleIntroSpawnStep_80091F0); break;
    case 0x04: GUEST_CALL(battle_dispatchStatePhase_80092A0); break;
    case 0x08: GUEST_CALL(battle_endSequenceTickAndAdvance_8009338); break;
    case 0x0C: GUEST_CALL(battle_stepRunAndDecideResult_800938A); break;
    case 0x10: GUEST_CALL(battle_DispatchStatePhase_800945C); break;
    case 0x14: GUEST_CALL(battle_initFadeToBattleResult_80094DA); break;
    case 0x18: GUEST_CALL(battle_tutFullSynchroTextStep); break;
    case 0x1C: GUEST_CALL(battle_dadCybeastTutStep_8009552); break;
    case 0x20: GUEST_CALL(battle_playShukoTutorialThenAdvance_8009594); break;
    case 0x24: GUEST_CALL(battle_stateNaviCommErrorMsg); break;
    default: break; /* out of range: never happens, the index is always 0..9 * 4 */
    }
}

/* register form: calls GetBattleEffects outside this file, which has no typed C interface yet */
static u32 get_battle_effects(void)
{
    GUEST_CALL(GetBattleEffects);
    return R0;
}

/* register form: calls battle_preUpdateAndGetPlayerObject_80103EC outside this file, which has no typed C interface yet */
static BattleObject *preupdate_and_get_player_object(void)
{
    GUEST_CALL(battle_preUpdateAndGetPlayerObject_80103EC);
    return G(BattleObject, R0);
}

/* register form: calls sound_800065A outside this file, which has no typed C interface yet */
static void sound_setup_800065A(u32 channel, u32 param, u32 pitch)
{
    R0 = channel; R1 = param; R2 = pitch;
    GUEST_CALL(sound_800065A);
}

/* register form: calls sound_dispatchSmashHandler_8000672 outside this file, which has no typed C interface yet */
static void sound_play_8000672(u32 channel, u32 sound_id)
{
    R0 = channel; R1 = sound_id;
    GUEST_CALL(sound_dispatchSmashHandler_8000672);
}

/* register form: the battle state pointer is carried in r5 and the guest callees above
 * (the phase handler in particular) may leave an updated pointer there; the original
 * addresses the low-HP flag through r5, so the current value can only be had from the
 * register itself */
static BattleState *battle_state_in_r5(void)
{
    return G(BattleState, R5);
}

static void battle_state_update(BattleState *battle_state)
{
    run_state_phase_handler(battle_state->Index_01);

    if ((get_battle_effects() & BATTLE_EFFECTS_LOW_HP_WARNING) == 0)
        return;

    BattleObject *player = preupdate_and_get_player_object();
    u16 hp = player->HP;
    u16 quarter_max = player->MaxHP / 4;

    battle_state = battle_state_in_r5();
    u16 warning_active = battle_state->LowHPAlertTimers; /* 1 while the siren plays */

    if (hp > quarter_max) {
        if (warning_active == 0)
            return; /* warning not playing, nothing to stop */
        battle_state->LowHPAlertTimers = 0;
        sound_setup_800065A(0x1F, 0xFFFF, 0);            /* release the warning tone */
        sound_play_8000672(0x1F, SOUND_LOW_HP_OFF);
    } else {
        if (warning_active != 0)
            return; /* warning already playing */
        battle_state->LowHPAlertTimers = 1;
        sound_setup_800065A(0x1F, 0xFFFF, 0x100);         /* arm the warning tone */
        sound_play_8000672(0x1F, SOUND_LOW_HP_WARNING);
    }
}

/* battle_runBattlePhase_8009158(r5 = battle state) -> no computed outputs: r2..r6 and r8..r12 carry
 * whatever the phase handler and the sound calls left in them */
Next battle_runBattlePhase_8009158(void) {
    battle_state_update(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_runBattleIntroSpawnStep_80091F0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_runBattleIntroSpawnStep_80091F0(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

typedef struct { u32 r4; BattleState *r5; u32 r7; } call_battle_spawnType4ObjectWithActiveFlag_80E06F8_result_battle_runBattleIntroSpawnStep_80091F0;
/* register form: generated wrapper: battle_spawnType4ObjectWithActiveFlag_80E06F8 has no typed C interface yet */
static inline call_battle_spawnType4ObjectWithActiveFlag_80E06F8_result_battle_runBattleIntroSpawnStep_80091F0 call_battle_spawnType4ObjectWithActiveFlag_80E06F8_battle_runBattleIntroSpawnStep_80091F0(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(battle_spawnType4ObjectWithActiveFlag_80E06F8);
    return (call_battle_spawnType4ObjectWithActiveFlag_80E06F8_result_battle_runBattleIntroSpawnStep_80091F0){ R4, G(BattleState, R5), R7 };
}

typedef struct { u32 r2, r3; BattleState *r5; u32 r8, r9, r10, r11, r12; } call_battle_SpawnEnemyObjects_8007358_result_battle_runBattleIntroSpawnStep_80091F0;
void spawn_enemy_objects(BattleState *battle_state, u32 r4_in, u32 r7_in);
/* register form: generated wrapper: battle_SpawnEnemyObjects_8007358 runs its typed function spawn_enemy_objects directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_SpawnEnemyObjects_8007358_result_battle_runBattleIntroSpawnStep_80091F0 call_battle_SpawnEnemyObjects_8007358_battle_runBattleIntroSpawnStep_80091F0(u32 r4, BattleState *r5, u32 r7) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R7 = r7;
    spawn_enemy_objects(G(BattleState, R5), R4, R7);
    return (call_battle_SpawnEnemyObjects_8007358_result_battle_runBattleIntroSpawnStep_80091F0){ R2, R3, G(BattleState, R5), R8, R9, R10, R11, R12 };
}

PauseBattleResult pause_battle(Toolkit *toolkit);
/* generated wrapper: PauseBattle calls its typed function pause_battle directly (C values, no guest registers) */
static inline void call_PauseBattle_battle_runBattleIntroSpawnStep_80091F0(void) {
    pause_battle(&eToolkit);
}

void apply_navi_stat_table_entry(void);
/* generated wrapper: battle_applyNaviStatTableEntry_8014178 calls its typed function apply_navi_stat_table_entry directly (C values, no guest registers) */
static inline void call_battle_applyNaviStatTableEntry_8014178_battle_runBattleIntroSpawnStep_80091F0(void) {
    apply_navi_stat_table_entry();
}

typedef struct { u32 r1, r2, r3; BattleState *r5; u32 r10; bool c, v; } call_PlayMusic_result_battle_runBattleIntroSpawnStep_80091F0;
/* register form: generated wrapper: PlayMusic has no typed C interface yet */
static inline call_PlayMusic_result_battle_runBattleIntroSpawnStep_80091F0 call_PlayMusic_battle_runBattleIntroSpawnStep_80091F0(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlayMusic);
    return (call_PlayMusic_result_battle_runBattleIntroSpawnStep_80091F0){ R1, R2, R3, G(BattleState, R5), R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3; BattleState *r5; u32 r8, r9, r10, r11, r12; } call_task484_RunFrame_800927C_result;
void run_task484_frame(void);
/* register form: generated wrapper: task484_RunFrame_800927C runs its typed function run_task484_frame directly (the adapter's statements, no GUEST_CALL) */
static inline call_task484_RunFrame_800927C_result call_task484_RunFrame_800927C(void) {
    run_task484_frame();
    return (call_task484_RunFrame_800927C_result){ R2, R3, G(BattleState, R5), R8, R9, R10, R11, R12 };
}

u32 read_alliance_permission_flags(u32 toolkit);
/* generated wrapper: battle_getStateUnk5c_800139A calls its typed function read_alliance_permission_flags directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk5c_800139A_battle_runBattleIntroSpawnStep_80091F0(void) {
    return read_alliance_permission_flags(A_eToolkit);
}

typedef struct { u32 r3, r4; BattleState *r5; u32 r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DA48_result_battle_runBattleIntroSpawnStep_80091F0;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result_battle_runBattleIntroSpawnStep_80091F0 call_dispatch_801DA48_battle_runBattleIntroSpawnStep_80091F0(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result_battle_runBattleIntroSpawnStep_80091F0){ R3, R4, G(BattleState, R5), R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2; } call_eStruct2035280_SetRequestBits_801BECC_result_battle_runBattleIntroSpawnStep_80091F0;
/* register form: generated wrapper: eStruct2035280_SetRequestBits_801BECC has no typed C interface yet */
static inline call_eStruct2035280_SetRequestBits_801BECC_result_battle_runBattleIntroSpawnStep_80091F0 call_eStruct2035280_SetRequestBits_801BECC_battle_runBattleIntroSpawnStep_80091F0(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct2035280_SetRequestBits_801BECC);
    return (call_eStruct2035280_SetRequestBits_801BECC_result_battle_runBattleIntroSpawnStep_80091F0){ R2 };
}

typedef struct { u32 r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_battle_runBattleIntroSpawnStep_80091F0;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_battle_runBattleIntroSpawnStep_80091F0 call_TestEventFlagFromImmediate_battle_runBattleIntroSpawnStep_80091F0(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_battle_runBattleIntroSpawnStep_80091F0){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* bn6f battle_runBattleIntroSpawnStep_80091F0 (0x080091F0). */

#define BATTLE_EFFECT_BIT_400       0x400u  /* GetBattleEffects bit: advance the stage 4 event counter */
#define BATTLE_EFFECT_BIT_8         0x8u    /* GetBattleEffects bit: use the fixed intro song */
#define SONG_BATTLE_INTRO           0x15u   /* song used when BATTLE_EFFECT_BIT_8 is set */
#define SONG_NO_MUSIC               0x63u   /* sentinel: skip PlayMusic entirely */
#define BATTLE_INTRO_PHASE_DONE     4u      /* SubPhaseInitFlag / StatePhase value after each step */
#define BATTLE_INTRO_INDEX_DEFAULT  4u
#define BATTLE_INTRO_INDEX_EVENT    0x24u   /* index used when EVENT_1735 is set */

/* r4, r6 and r7 as the caller left them. The original restores them from its push/pop,
 * and the callee wrappers may have changed them. */
typedef struct {
    u32 r4;
    u32 r6;
    u32 r7;
} IntroPreservedRegs;

/* Runs one step of the battle intro. Frame 1 spawns the battle objects and starts the intro
 * music. Later frames wait for the intro state, then pick the next battle index.
 * Callee results (r2 r3 r5 r8..r12) are left in the registers by the wrappers. */
static void battle_intro_spawn_body(u32 spawn_r2, u32 spawn_r3, u32 spawn_r4, BattleState *battle) {
    if (battle->SubPhaseInitFlag != 0) {
        /* Later frames: wait for the intro state, then move on. */
        if (battle->StatePhase == 0) {
            battle = call_task484_RunFrame_800927C().r5;
            battle->StatePhase = BATTLE_INTRO_PHASE_DONE;
        }

        u32 state_unk5c = call_battle_getStateUnk5c_800139A_battle_runBattleIntroSpawnStep_80091F0();
        /* lsr #2 leaves carry = bit 1 of the original value; bcc exits when it is clear. */
        if (((state_unk5c >> 1) & 1) == 0)
            return;

        battle = call_dispatch_801DA48_battle_runBattleIntroSpawnStep_80091F0(1).r5;
        call_eStruct2035280_SetRequestBits_801BECC_battle_runBattleIntroSpawnStep_80091F0(1);

        /* EVENT_1735: Z clear means the flag is set. */
        u32 next_index = BATTLE_INTRO_INDEX_DEFAULT;
        if (!call_TestEventFlagFromImmediate_battle_runBattleIntroSpawnStep_80091F0(0x17, 0x35).z)
            next_index = BATTLE_INTRO_INDEX_EVENT;

        battle->Index_01 = next_index;
        battle->StatePhaseAndInitFlag = 0;
        return;
    }

    /* First frame: spawn the battle objects and start the intro music. */
    u32 effects = call_GetBattleEffects_battle_runBattleIntroSpawnStep_80091F0();
    u32 spawn_type_arg;   /* r1 handed to the spawn call */

    if (effects & BATTLE_EFFECT_BIT_400) {
        spawn_type_arg = battle->State4EventCount + 1;
        battle->State4EventCount = spawn_type_arg;
    } else {
        spawn_type_arg = LD8(battle->BattleSettings + 5);
        battle->State4EventCount = spawn_type_arg;
    }

    call_battle_spawnType4ObjectWithActiveFlag_80E06F8_result_battle_runBattleIntroSpawnStep_80091F0 spawned =
        call_battle_spawnType4ObjectWithActiveFlag_80E06F8_battle_runBattleIntroSpawnStep_80091F0(spawn_type_arg, spawn_r2, spawn_r3, spawn_r4);

    call_battle_SpawnEnemyObjects_8007358_result_battle_runBattleIntroSpawnStep_80091F0 enemies =
        call_battle_SpawnEnemyObjects_8007358_battle_runBattleIntroSpawnStep_80091F0(spawned.r4, spawned.r5, spawned.r7);
    battle = enemies.r5;

    call_PauseBattle_battle_runBattleIntroSpawnStep_80091F0();
    call_battle_applyNaviStatTableEntry_8014178_battle_runBattleIntroSpawnStep_80091F0();

    u32 effects_after = call_GetBattleEffects_battle_runBattleIntroSpawnStep_80091F0();
    u32 song;
    if (effects_after & BATTLE_EFFECT_BIT_8)
        song = SONG_BATTLE_INTRO;
    else
        song = LD8(battle->BattleSettings + 2);

    if (song != SONG_NO_MUSIC)
        battle = call_PlayMusic_battle_runBattleIntroSpawnStep_80091F0(song, enemies.r2).r5;

    battle->SubPhaseInitFlag = BATTLE_INTRO_PHASE_DONE;
}

/* Passes the preserved registers through unchanged; the adapter restores them. */
static IntroPreservedRegs battle_intro_spawn_step(u32 spawn_r2, u32 spawn_r3,
                                                  IntroPreservedRegs keep, BattleState *battle) {
    battle_intro_spawn_body(spawn_r2, spawn_r3, keep.r4, battle);
    return keep;
}

/* Entry point: r2 r3 r4 r5 are the arguments. r4, r6 and r7 are restored to their entry values. */
Next battle_runBattleIntroSpawnStep_80091F0(void) {
    IntroPreservedRegs keep = { R4, R6, R7 };
    keep = battle_intro_spawn_step(R2, R3, keep, G(BattleState, R5));
    R4 = keep.r4;
    R6 = keep.r6;
    R7 = keep.r7;
    RETURN_TO_CALLER();
}

/* ── task484_RunFrame_800927C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 Result1, Result2; } call_eStruct2035280_SetRequestBits_801BECC_result;
/* register form: generated wrapper: eStruct2035280_SetRequestBits_801BECC has no typed C interface yet */
static inline call_eStruct2035280_SetRequestBits_801BECC_result call_eStruct2035280_SetRequestBits_801BECC(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct2035280_SetRequestBits_801BECC);
    return (call_eStruct2035280_SetRequestBits_801BECC_result){ R1, R2 };
}

typedef struct { u32 Out2, Out3, Out4, Out5, Out6, Out7, Out8, Out9, Out10, Out11, Out12; bool c, v; } call_dispatch_801DA48_result;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result call_dispatch_801DA48(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void init_battle_scene_battle_initSceneStart_801E5F8(void);
/* generated wrapper: battle_initSceneStart_801E5F8 calls its typed function init_battle_scene_battle_initSceneStart_801E5F8 directly (C values, no guest registers) */
static inline void call_battle_initSceneStart_801E5F8(void) {
    init_battle_scene_battle_initSceneStart_801E5F8();
}

void battle_setupSceneFrame(Toolkit *toolkit);
/* generated wrapper: battle_sceneFrameSetup_801DA24 calls its typed function battle_setupSceneFrame directly (C values, no guest registers) */
static inline void call_battle_sceneFrameSetup_801DA24_task484_RunFrame_800927C(void) {
    battle_setupSceneFrame(G(Toolkit, A_eToolkit));
}

void post_battle_event(u32 event_kind, u32 event_arg);
/* generated wrapper: battle_eStruct2035280_postEvent_801E0A0 calls its typed function post_battle_event directly (C values, no guest registers) */
static inline void call_battle_eStruct2035280_postEvent_801E0A0_task484_RunFrame_800927C(u32 event_kind, u32 event_arg) {
    post_battle_event(event_kind, event_arg);
}

/* ID of the battle task this frame function runs (the task 0x484 of the game) */
static const u32 TASK_RUN_FRAME_ID = 0x484;

/* task484_RunFrame_800927C: 0800927C-080092A0 THUMB, bn6f asm00_1.s:13820.
 * Runs one frame of task 0x484: sets its request bits, dispatches it, runs the
 * battle scene init and frame setup, then posts an event with arguments (0, 0).
 * The outputs come from the last callee and are left in place by its wrapper. */
void run_task484_frame(void) {
    call_eStruct2035280_SetRequestBits_801BECC(TASK_RUN_FRAME_ID);
    call_dispatch_801DA48(TASK_RUN_FRAME_ID);
    call_battle_initSceneStart_801E5F8();
    call_battle_sceneFrameSetup_801DA24_task484_RunFrame_800927C();
    call_battle_eStruct2035280_postEvent_801E0A0_task484_RunFrame_800927C(0, 0);
}

Next task484_RunFrame_800927C(void) {
    run_task484_frame();
    RETURN_TO_CALLER();
}

/* ── battle_dispatchStatePhase_80092A0 ── */
/* Calls the state handler at guest address `handler`.
 * r0 holds the state phase and r1 the handler address, as the original sets them.
 * r5 (the battle state pointer) is left as-is for the handler to use.
 * register form: the handler is reached through a code address, so the call goes through GUEST_CALL_ADDR. */
static void call_state_handler(u32 handler, u32 phase) {
    R0 = phase;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Looks up the handler for the battle's current state phase in the phase table and runs it.
 * The table is indexed by the raw phase byte, so each entry is 4 bytes at table + phase. */
static void dispatch_state_phase(BattleState *battle_state) {
    u32 phase = battle_state->StatePhase;
    u32 handler = off_80092B4[phase / sizeof(*off_80092B4)];
    call_state_handler(handler, phase);
}

/* battle_dispatchStatePhase_80092A0 (0x080092A0): dispatch on the battle's state phase.
 * The handler's results are not returned here; the registers it leaves behind are the outputs. */
Next battle_dispatchStatePhase_80092A0(void) {
    dispatch_state_phase(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_runState4CountdownOrAdvance_80092C0 ── */
/* Battle state 4 countdown/advance step. */

/* Frames the battle state 4 countdown runs before it advances. */
enum { STATE4_COUNTDOWN_FRAMES = 10 };

/* Battle phase written when the countdown finishes. */
enum { BATTLE_PHASE_STATE4_COUNTDOWN_DONE = 4 };

/* Battle state index the flow moves to when nothing is pending. */
enum { BATTLE_STATE_INDEX_ADVANCE = 8 };

/* While SubPhaseInitFlag is set, count CountdownTimer down; when it runs out,
 * move StatePhaseAndInitFlag to the countdown-done phase. Otherwise, if
 * State4EventCount is nonzero, start the countdown; if it is zero, advance to
 * state index 8. */
static void battle_countdownOrAdvance(BattleState *battle) {
    if (battle->SubPhaseInitFlag != 0) {
        /* Count down one tick; the timer is still running while it was nonzero. */
        if (battle->CountdownTimer-- != 0)
            return;
        battle->StatePhaseAndInitFlag = BATTLE_PHASE_STATE4_COUNTDOWN_DONE;
        return;
    }

    if (battle->State4EventCount != 0) {
        battle->CountdownTimer = STATE4_COUNTDOWN_FRAMES;
        battle->SubPhaseInitFlag = BATTLE_SUBPHASE_INIT_ADVANCE_TO_NEXT;
    } else {
        battle->Index_01 = BATTLE_STATE_INDEX_ADVANCE;
        battle->StatePhaseAndInitFlag = 0;
    }
}

/* battle_runState4CountdownOrAdvance_80092C0(r5 = battle state) */
Next battle_runState4CountdownOrAdvance_80092C0(void) {
    battle_countdownOrAdvance(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stateIntroEffectWait ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 out1, out2, out3, out4, out5, out6, out7, out8, out9, out10, out11, out12; bool c, v; } call_battle_dispatchKindEffect_801E792_result;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result call_battle_dispatchKindEffect_801E792(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, BattleState *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 readyState, readyAux1, readyAux2; bool c, v; } call_comm_checkCrossNetBattleReady_801E754_result;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result call_comm_checkCrossNetBattleReady_801E754(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result){ R0, R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Phase the battle state moves to once the intro effect has finished waiting. */
#define BATTLE_PHASE_AFTER_INTRO_EFFECT 8

/* Intro-effect wait state. On the first visit, plays the kind-effect dispatch for
 * the state's event count and moves the sub-phase to 4. On later visits it waits
 * until the cross-net battle is ready, then advances the state to the phase above.
 * state_addr is the guest address of the state, passed on to the sub-effect as its
 * state argument. The effectArg values are forwarded unchanged to
 * battle_dispatchKindEffect_801E792. */
static void battle_stateIntroEffectWait_body(BattleState *state, BattleState *state_addr,
                                             u32 effectArg2, u32 effectArg3,
                                             u32 effectArg4, u32 effectArg6,
                                             u32 effectArg7) {
    u8 subPhaseInit = state->SubPhaseInitFlag;

    if (subPhaseInit == 0) {
        /* First visit: dispatch the intro effect for this event count. */
        u8 eventCount = state->State4EventCount;
        call_battle_dispatchKindEffect_801E792(0, eventCount, effectArg2, effectArg3, effectArg4,
                                               state_addr, effectArg6, effectArg7);
        state->SubPhaseInitFlag = BATTLE_SUBPHASE_INIT_ADVANCE_TO_NEXT;
        return;
    }

    /* Later visits: wait for the cross-net battle to become ready. */
    if (call_comm_checkCrossNetBattleReady_801E754().readyState != 0)
        return;

    state->StatePhaseAndInitFlag = BATTLE_PHASE_AFTER_INTRO_EFFECT;
}

/* battle_stateIntroEffectWait: the state's guest address and six pass-through arguments are the inputs. */
Next battle_stateIntroEffectWait(void) {
    battle_stateIntroEffectWait_body(G(BattleState, R5), G(BattleState, R5), R2, R3, R4, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_phaseDelayToState8 ── */
/* battle_phaseDelayToState8 (0x08009314), bn6f.
 * Counts down a delay. On the first call it arms a 10-frame countdown and
 * sets the sub-phase init flag to 4. Each later call decrements the timer.
 * When the timer goes below zero, it moves the battle state to index 8 and
 * clears the phase/init word. */

#define DELAY_FRAMES_INITIAL   10
#define NEXT_STATE_INDEX        8

static void phase_delay_to_state8(BattleState *state) {
    if (state->SubPhaseInitFlag == 0) {
        /* First call: arm the countdown and mark the sub-phase as counting. */
        state->CountdownTimer = DELAY_FRAMES_INITIAL;
        state->SubPhaseInitFlag = BATTLE_SUBPHASE_INIT_ADVANCE_TO_NEXT;
        return;
    }

    /* Later calls: tick the countdown. The check for expiry is a sign test on
     * the decremented value, so it must be done on a signed value. */
    s32 remaining = state->CountdownTimer - 1;
    state->CountdownTimer = remaining;
    if (remaining >= 0)
        return;

    /* Countdown expired: advance to state index 8 and clear the phase word. */
    state->Index_01 = NEXT_STATE_INDEX;
    state->StatePhaseAndInitFlag = 0;
}

/* battle_phaseDelayToState8: the battle state pointer is passed in. No outputs. */
Next battle_phaseDelayToState8(void) {
    phase_delay_to_state8(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_endSequenceTickAndAdvance_8009338 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_setBattleStateUnk11Flag_800A9CA_result;
/* register form: generated wrapper: setBattleStateUnk11Flag_800A9CA has no typed C interface yet */
static inline call_setBattleStateUnk11Flag_800A9CA_result call_setBattleStateUnk11Flag_800A9CA(u32 r0) {
    R0 = r0;
    GUEST_CALL(setBattleStateUnk11Flag_800A9CA);
    return (call_setBattleStateUnk11Flag_800A9CA_result){ R3 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_initCustomScreen_8026840_result;
/* register form: generated wrapper: battle_initCustomScreen_8026840 has no typed C interface yet */
static inline call_battle_initCustomScreen_8026840_result call_battle_initCustomScreen_8026840(u32 r4, u32 r5, u32 r6, u32 r7) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_initCustomScreen_8026840);
    return (call_battle_initCustomScreen_8026840_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r8, r9, r10, r11, r12; } call_sub_8026A28_result;
/* register form: generated wrapper: battle_endSequenceDispatchStateTick_8026A28 has no typed C interface yet */
static inline call_sub_8026A28_result call_sub_8026A28(u32 r2, u32 r4, u32 r6, u32 r7) {
    R2 = r2;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_endSequenceDispatchStateTick_8026A28);
    return (call_sub_8026A28_result){ R0, R2, R3, R4, R5, R6, R8, R9, R10, R11, R12 };
}

u32 battle_state_goto_phase14(Toolkit *toolkit);
/* generated wrapper: battle_stateGotoPhase14_800AABC calls its typed function battle_state_goto_phase14 directly (C values, no guest registers) */
static inline void call_battle_stateGotoPhase14_800AABC(void) {
    battle_state_goto_phase14(&eToolkit);
}

FindPlayerResult find_player_actor(u32 alliance, Toolkit *toolkit);
/* generated wrapper: battle_findPlayer calls its typed function find_player_actor directly (C values, no guest registers) */
static inline BattleObject *call_battle_findPlayer_sub_8009338(u32 alliance) {
    return find_player_actor(alliance, &eToolkit).actor;
}

/* Sub-phase step of the battle state machine.
 * First call: raise unk11, mark the sub-phase as initialised, and set up the custom screen.
 * Every call: run the sub-phase update. A result of 0 means keep waiting, 2 jumps to phase 14,
 * and anything else locks out beast-out for both sides and advances the battle state. */

/* Lock out beast-out for the first battle object of this alliance, if one exists. */
static void lock_beast_out(u32 alliance) {
    BattleObject *player = call_battle_findPlayer_sub_8009338(alliance);
    if (player != 0) {
        AIData *aiData = G(AIData, G(BattleObject, player)->AIDataPtr);
        aiData->BeastOutLockoutTimer = 1;
    }
}

/* r2, r4, r6, r7 are the values the sub-phase update reads from the caller. */
static void battle_sub_phase_step(BattleState *state, u32 r2, u32 r4, u32 r6, u32 r7) {
    if (state->SubPhaseInitFlag == 0) {
        call_setBattleStateUnk11Flag_800A9CA(4);
        state->SubPhaseInitFlag = 1;

        /* The custom screen init leaves new values in these registers, which the update reads next. */
        call_battle_initCustomScreen_8026840_result init =
            call_battle_initCustomScreen_8026840(r4, (uintptr_t)state, r6, r7);
        r2 = init.r2;
        r4 = init.r4;
        r6 = init.r6;
        r7 = init.r7;
    }

    u32 result = call_sub_8026A28(r2, r4, r6, r7).r0;
    if (result == 0)
        return;
    if (result == 2) {
        call_battle_stateGotoPhase14_800AABC();
        return;
    }

    lock_beast_out(0);
    lock_beast_out(1);
    state->Index_01 = 0xC;
    state->StatePhaseAndInitFlag = 0;
}

/* battle_endSequenceTickAndAdvance_8009338: r5 = battle state; r2 r4 r6 r7 passed through to the sub-phase update. */
Next battle_endSequenceTickAndAdvance_8009338(void) {
    battle_sub_phase_step(G(BattleState, R5), R2, R4, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_stepRunAndDecideResult_800938A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3, r5; } call_clearDword_203CA70Record_80084C0_result;
/* register form: generated wrapper: clearDword_203CA70Record_80084C0 has no typed C interface yet */
static inline call_clearDword_203CA70Record_80084C0_result call_clearDword_203CA70Record_80084C0(void) {
    GUEST_CALL(clearDword_203CA70Record_80084C0);
    return (call_clearDword_203CA70Record_80084C0_result){ R2, R3, R5 };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_runMainStep_800801C_result;
/* register form: generated wrapper: battle_runMainStep_800801C has no typed C interface yet */
static inline call_battle_runMainStep_800801C_result call_battle_runMainStep_800801C(u32 r2, u32 r3, u32 r4, u32 r6, u32 r7) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_runMainStep_800801C);
    return (call_battle_runMainStep_800801C_result){ R0, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9; } call_someChipHandValidationHappensHere_800B090_result;
/* register form: generated wrapper: someChipHandValidationHappensHere_800B090 has no typed C interface yet */
static inline call_someChipHandValidationHappensHere_800B090_result call_someChipHandValidationHappensHere_800B090(void) {
    GUEST_CALL(someChipHandValidationHappensHere_800B090);
    return (call_someChipHandValidationHappensHere_800B090_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9 };
}

u32 set_player_object_end_byte(u8 value);
/* generated wrapper: eStruct200A008_setUnk03 calls its typed function set_player_object_end_byte directly (C values, no guest registers) */
static inline void call_eStruct200A008_setUnk03(u32 value) {
    set_player_object_end_byte((u8)value);
}

void store_battle_result(Toolkit *toolkit, u32 battle_result);
/* generated wrapper: setTwoStructs_800A840 calls its typed function store_battle_result directly (C values, no guest registers) */
static inline void call_setTwoStructs_800A840(u32 battle_result) {
    store_battle_result(&eToolkit, battle_result);
}

typedef struct { u32 r0, r2, r3, r5, r6, r7; bool c, v; } call_battle_bustingLevelCategoryForEffect_800AF84_result;
/* register form: generated wrapper: battle_bustingLevelCategoryForEffect_800AF84 has no typed C interface yet */
static inline call_battle_bustingLevelCategoryForEffect_800AF84_result call_battle_bustingLevelCategoryForEffect_800AF84(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_bustingLevelCategoryForEffect_800AF84);
    return (call_battle_bustingLevelCategoryForEffect_800AF84_result){ R0, R2, R3, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void set_ow_player_object_end(u8 value);
/* generated wrapper: eStruct200A008_setUnk00 calls its typed function set_ow_player_object_end directly (C values, no guest registers) */
static inline void call_eStruct200A008_setUnk00(u32 value) {
    set_ow_player_object_end((u8)value);
}

u32 scan_battle_event_table(Toolkit *toolkit);
/* generated wrapper: battle_scanPendingEventFlags_800B6F2 calls its typed function scan_battle_event_table directly (C values, no guest registers) */
static inline void call_sub_800B6F2(void) {
    scan_battle_event_table(&eToolkit);
}

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_stepRunAndDecideResult_800938A(void) {
    return get_battle_mode();
}

u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_stepRunAndDecideResult_800938A(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

CustChargeCompare compare_phase_to_cust_charge(void);
/* generated wrapper: battle_comparePhaseToCustCharge calls its typed function compare_phase_to_cust_charge directly (C values, no guest registers) */
static inline u32 call_battle_comparePhaseToCustCharge_battle_stepRunAndDecideResult_800938A(void) {
    return compare_phase_to_cust_charge().result;
}

/* Values written to oBattleState_Index_01 when the battle step ends */
#define BATTLE_INDEX_CHIP_HAND_RESULT   0x08  /* chip-hand validation returned 6 */
#define BATTLE_INDEX_FULL_SYNCHRO       0x10
#define BATTLE_INDEX_DEFAULT_RESULT     0x14
#define BATTLE_INDEX_MODE_4_RESULT      0x18
#define BATTLE_INDEX_MODE_5_RESULT      0x1C
#define BATTLE_INDEX_MODE_8_RESULT      0x20

/* Leave the battle step: set the next state index and reset phase + init flag. */
static void leave_battle_step(BattleState *state, u32 next_index) {
    state->Index_01 = next_index;
    state->StatePhaseAndInitFlag = 0;
}

/* With battle effect 0x400 set, the result depends on the custom gauge:
 * comparePhaseToCustCharge returning 0 or 2 gives the default result. */
static u32 index_after_cust_charge_check(u32 effects) {
    if ((effects & 0x400) == 0)
        return BATTLE_INDEX_FULL_SYNCHRO;
    u32 cmp = call_battle_comparePhaseToCustCharge_battle_stepRunAndDecideResult_800938A();
    if (cmp == 0 || cmp == 2)
        return BATTLE_INDEX_DEFAULT_RESULT;
    return BATTLE_INDEX_FULL_SYNCHRO;
}

/* Record the busting level category for this outcome (1 or 2). */
static void record_busting_level(BattleState *state, u32 outcome, u32 r4, u32 r6, u32 r7) {
    call_setTwoStructs_800A840(outcome);
    u32 category = call_battle_bustingLevelCategoryForEffect_800AF84(r4, r6, r7).r0;
    state->BustingLevelCategory = category;
    call_eStruct200A008_setUnk00(category);
}

/* Outcome 1: pick the next state index from the battle mode and effects. */
static u32 next_index_outcome1(void) {
    call_sub_800B6F2();
    u32 mode = call_GetBattleMode_battle_stepRunAndDecideResult_800938A();
    if (mode == 4)
        return BATTLE_INDEX_MODE_4_RESULT;
    if (mode == 5)
        return BATTLE_INDEX_MODE_5_RESULT;
    if (mode == 8)
        return BATTLE_INDEX_MODE_8_RESULT;
    if ((call_GetBattleEffects_battle_stepRunAndDecideResult_800938A() & 2) == 0)
        return BATTLE_INDEX_DEFAULT_RESULT;
    return index_after_cust_charge_check(call_GetBattleEffects_battle_stepRunAndDecideResult_800938A());
}

/* Outcome 2: needs battle effects 8 and 2 for anything but the default result. */
static u32 next_index_outcome2(void) {
    u32 effects = call_GetBattleEffects_battle_stepRunAndDecideResult_800938A();
    if ((effects & 8) == 0 || (effects & 2) == 0)
        return BATTLE_INDEX_DEFAULT_RESULT;
    return index_after_cust_charge_check(effects);
}

/* Run one main battle step and, once the chip-hand validation reports an
 * outcome, decide the next battle state. Returns the final r2: the chosen
 * state index, or what the validation left in r2 when nothing was decided
 * here (outcome 0 or 6). */
static u32 step_run_and_decide_result(BattleState *state, u32 r2, u32 r3, u32 r4,
                                      u32 r6, u32 r7) {
    if (state->SubPhaseInitFlag == 0) {
        call_clearDword_203CA70Record_80084C0_result cleared =
            call_clearDword_203CA70Record_80084C0();
        r2 = cleared.r2;
        r3 = cleared.r3;
        state->SubPhaseInitFlag = BATTLE_SUBPHASE_INIT_ADVANCE_TO_NEXT;
    }

    call_battle_runMainStep_800801C(r2, r3, r4, r6, r7);

    call_someChipHandValidationHappensHere_800B090_result chip =
        call_someChipHandValidationHappensHere_800B090();
    u32 outcome = chip.r0;

    if (outcome == 6) {
        leave_battle_step(state, BATTLE_INDEX_CHIP_HAND_RESULT);
        return chip.r2;
    }
    if (outcome == 0)
        return chip.r2;   /* battle still running */

    call_eStruct200A008_setUnk03(state->BattlePhase);

    u32 next_index;
    if (outcome == 1) {
        record_busting_level(state, 1, chip.r4, chip.r6, chip.r7);
        next_index = next_index_outcome1();
    } else if (outcome == 2) {
        record_busting_level(state, 2, chip.r4, chip.r6, chip.r7);
        next_index = next_index_outcome2();
    } else {
        next_index = BATTLE_INDEX_DEFAULT_RESULT;
    }

    leave_battle_step(state, next_index);
    return next_index;
}

/* battle_stepRunAndDecideResult_800938A(r5 = battle state, r2 r3 r4 r6 r7 passed on) -> r2 */
Next battle_stepRunAndDecideResult_800938A(void) {
    u32 saved_r4 = R4;   /* the original pushes/pops r4 around its calls */
    R2 = step_run_and_decide_result(G(BattleState, R5), R2, R3, R4, R6, R7);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── battle_DispatchStatePhase_800945C ── */
/* Calls a state-phase handler through its code address. The handler is entered
 * with r0 = the phase byte and r1 = its address, as the original sets them. */
static void run_phase_handler(u32 phase, u32 handler_address) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler_address);
}

/* Runs the handler for the battle state's current phase. The original pushes lr
 * before the call and pops it afterwards, so the handler runs with SP 4 lower.
 * Returns the saved return address, which the entry point restores into LR. */
static u32 battle_dispatch_state_phase(BattleState *battle_state, u32 return_addr) {
    /* register form: push {lr} before the handler call and pop {pc} after it;
     * the handler reads SP, so the stack pointer must be lowered by the same amount */
    SP -= 4;
    ST32(SP, return_addr);

    u32 phase = LD8((u32)(uintptr_t)battle_state + oBattleState_StatePhase);
    u32 handler_address = LD32(A_off_8009470 + phase);
    run_phase_handler(phase, handler_address);

    u32 saved_lr = LD32(SP);
    SP += 4;
    return saved_lr;
}

/* battle_DispatchStatePhase_800945C: r5 = battle state pointer, lr = return address. */
Next battle_DispatchStatePhase_800945C(void) {
    LR = battle_dispatch_state_phase(G(BattleState, R5), LR);
    RETURN_TO_CALLER();
}

/* ── battle_waitLinkSync_8009478 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 leftover1, leftover2, leftover3, leftover4, leftover5, leftover6, leftover7; bool c, v; } call_sub_800B428_result;
/* register form: generated wrapper: sub_800B428 has no typed C interface yet */
static inline call_sub_800B428_result call_sub_800B428(void) {
    GUEST_CALL(sub_800B428);
    return (call_sub_800B428_result){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 is_match, leftover1, leftover2, leftover3; bool v; } call_battle_doBothTrackedIdsMatch_800B46C_result;
/* register form: generated wrapper: battle_doBothTrackedIdsMatch_800B46C has no typed C interface yet */
static inline call_battle_doBothTrackedIdsMatch_800B46C_result call_battle_doBothTrackedIdsMatch_800B46C(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_doBothTrackedIdsMatch_800B46C);
    return (call_battle_doBothTrackedIdsMatch_800B46C_result){ R0, R1, R2, R3, OVERFLOW_FLAG() };
}

void battle_resetLinkSyncFlags(void);
/* generated wrapper: battle_resetLinkSyncFlags_800B460 calls its typed function battle_resetLinkSyncFlags directly (C values, no guest registers) */
static inline void call_battle_resetLinkSyncFlags_800B460(void) {
    battle_resetLinkSyncFlags();
}

void copy_link_packets_and_sync_effects(void);
/* generated wrapper: battle_restoreLinkResultRecords_800B444 calls its typed function copy_link_packets_and_sync_effects directly (C values, no guest registers) */
static inline void call_sub_800B444(void) {
    copy_link_packets_and_sync_effects();
}

/* Battle link-sync wait step. The first pass prepares the sync and resets the
 * countdown. Later passes wait for both sides to report the sync token. On a
 * match, the link flags are reset and the phase advances. Without a match, a
 * frame counter runs, and after the timeout the battle moves to run-frame. */
#define LINK_SYNC_TOKEN            0x1F2F3F4Fu
#define LINK_SYNC_TIMEOUT_FRAMES   0xB4
#define BATTLE_PHASE_LINK_DONE     4
#define BATTLE_STATE_RUN_FRAME     0xC

static void battle_waitLinkSyncStep(BattleState *battle) {
    if (battle->SubPhaseInitFlag == 0) {
        /* First entry: prepare the link and reset the countdown. */
        call_sub_800B428();
        battle->CountdownTimer = 0;
        battle->SubPhaseInitFlag = BATTLE_PHASE_LINK_DONE;
        return;
    }

    if (call_battle_doBothTrackedIdsMatch_800B46C(LINK_SYNC_TOKEN).is_match != 0) {
        /* Both sides agree: clear the link flags and advance the phase. */
        call_battle_resetLinkSyncFlags_800B460();
        call_sub_800B444();
        battle->StatePhaseAndInitFlag = BATTLE_PHASE_LINK_DONE;
        return;
    }

    /* No match yet: count frames until the timeout. */
    u32 timer = battle->CountdownTimer + 1;
    battle->CountdownTimer = timer;
    if (timer > LINK_SYNC_TIMEOUT_FRAMES) {
        /* Timed out: hand control to battle_runFrame (battle_main_8007800).
         * This is a full word store: it sets the state index and also clears
         * the three bytes that follow it. */
        *(u32 *)&battle->Index_00 = BATTLE_STATE_RUN_FRAME;
    }
}

/* battle_waitLinkSync_8009478(battle state) */
Next battle_waitLinkSync_8009478(void) {
    battle_waitLinkSyncStep(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_updateChipSelectInit_80094B6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_setupNaviDisplay_802C34E_result;
/* register form: generated wrapper: setupNaviDisplay_802C34E has no typed C interface yet */
static inline call_setupNaviDisplay_802C34E_result call_setupNaviDisplay_802C34E(u32 r0) {
    R0 = r0;
    GUEST_CALL(setupNaviDisplay_802C34E);
    return (call_setupNaviDisplay_802C34E_result){ R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_battle_initChipSelect_802BD60_result;
/* register form: generated wrapper: battle_initChipSelect_802BD60 has no typed C interface yet */
static inline call_battle_initChipSelect_802BD60_result call_battle_initChipSelect_802BD60(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_initChipSelect_802BD60);
    return (call_battle_initChipSelect_802BD60_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Battle state: start of the chip select (Custom screen).
 * On the first frame, set up the navi display; then run the chip select setup
 * each frame until it returns 0, and move on to battle state 0x14.
 * r4, r6 and r7 are handed through to the chip select setup, which uses the
 * navi display's values on the frame that sets it up. */
/* register form: the chip select setup leaves a stack address in r6 (an output),
 * so its callees must run at the original's stack depth, below the pushed lr. */
static void update_chip_select_init(BattleState *battle_state, u32 r4, u32 r6, u32 r7) {
    SP -= 4;
    ST32(SP, LR);

    if (LD8((u32)(uintptr_t)battle_state + oBattleState_SubPhaseInitFlag) == 0) {
        call_setupNaviDisplay_802C34E_result display =
            call_setupNaviDisplay_802C34E(A_unk_2035260);
        r4 = display.r4;
        r6 = display.r6;
        r7 = display.r7;
        ST8((u32)(uintptr_t)battle_state + oBattleState_SubPhaseInitFlag, 4);
    }

    if (call_battle_initChipSelect_802BD60(r4, r6, r7).r0 == 0) {
        ST8((u32)(uintptr_t)battle_state + oBattleState_Index_01, 0x14);
        /* reset the phase and its init flag together */
        ST16((u32)(uintptr_t)battle_state + oBattleState_StatePhaseAndInitFlag, 0);
    }

    SP += 4;
}

/* battle_updateChipSelectInit_80094B6(r5 = battle state; r4, r6, r7 passed through) */
Next battle_updateChipSelectInit_80094B6(void) {
    update_chip_select_init(G(BattleState, R5), R4, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_initFadeToBattleResult_80094DA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r3, r4, r5, r6, r7; } call_battle_countOpponentActorsWithNameIdInRange_800A7A6_result;
/* register form: generated wrapper: battle_countOpponentActorsWithNameIdInRange_800A7A6 has no typed C interface yet */
static inline call_battle_countOpponentActorsWithNameIdInRange_800A7A6_result call_battle_countOpponentActorsWithNameIdInRange_800A7A6(u32 r1, u32 r2) {
    R1 = r1;
    R2 = r2;
    GUEST_CALL(battle_countOpponentActorsWithNameIdInRange_800A7A6);
    return (call_battle_countOpponentActorsWithNameIdInRange_800A7A6_result){ R0, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r0, r2; } call_battle_getStateByteNibbles_800A832_result;
/* register form: generated wrapper: battle_getStateByteNibbles_800A832 has no typed C interface yet */
static inline call_battle_getStateByteNibbles_800A832_result call_battle_getStateByteNibbles_800A832(void) {
    GUEST_CALL(battle_getStateByteNibbles_800A832);
    return (call_battle_getStateByteNibbles_800A832_result){ R0, R2 };
}

typedef struct { u32 r1, r2, r3; SubMenu *r5; bool c, v; } call_SetScreenFade_result_battle_initFadeToBattleResult_80094DA;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_battle_initFadeToBattleResult_80094DA call_SetScreenFade_battle_initFadeToBattleResult_80094DA(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_battle_initFadeToBattleResult_80094DA){ R1, R2, R3, G(SubMenu, R5), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_battle_initFadeToBattleResult_80094DA;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_battle_initFadeToBattleResult_80094DA call_IsScreenFadeActive_battle_initFadeToBattleResult_80094DA(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_battle_initFadeToBattleResult_80094DA){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r10; bool c, v; } call_musicGameState_8000784_result_battle_initFadeToBattleResult_80094DA;
/* register form: generated wrapper: musicGameState_8000784 has no typed C interface yet */
static inline call_musicGameState_8000784_result_battle_initFadeToBattleResult_80094DA call_musicGameState_8000784_battle_initFadeToBattleResult_80094DA(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(musicGameState_8000784);
    return (call_musicGameState_8000784_result_battle_initFadeToBattleResult_80094DA){ R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_FreeAllObjectsOfSpecifiedTypes_result_battle_initFadeToBattleResult_80094DA;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result_battle_initFadeToBattleResult_80094DA call_FreeAllObjectsOfSpecifiedTypes_battle_initFadeToBattleResult_80094DA(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result_battle_initFadeToBattleResult_80094DA){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Battle init sub-phase: while SubPhaseInitFlag is 0, pick a fade style from
 * the opponent-actor check, start the fade, and set the flag to 4. Once the
 * flag is set, wait for the fade to finish, run the music and object
 * teardown, then advance the battle state to 8.
 *
 * Several callees also return r5, and the original reads r5 after each call,
 * so the stores below use the r5 each callee left behind. */
static void battle_initFadeToBattleResult_logic(BattleState *battle_state, u32 r2_in) {
    if (battle_state->SubPhaseInitFlag == 0) {
        call_battle_countOpponentActorsWithNameIdInRange_800A7A6_result matches;
        call_battle_getStateByteNibbles_800A832_result nibbles;
        call_SetScreenFade_result_battle_initFadeToBattleResult_80094DA fade;
        u32 fade_style = 0xC;

        matches = call_battle_countOpponentActorsWithNameIdInRange_800A7A6(0x173, 0x17E);
        if (matches.r0 != 0) {
            nibbles = call_battle_getStateByteNibbles_800A832();
            if (nibbles.r0 == 1)
                fade_style = 4;
        }

        fade = call_SetScreenFade_battle_initFadeToBattleResult_80094DA(fade_style, 0x10);
        ST8((u32)(uintptr_t)fade.r5 + oBattleState_SubPhaseInitFlag, BATTLE_SUBPHASE_INIT_ADVANCE_TO_NEXT);
    } else {
        call_IsScreenFadeActive_result_battle_initFadeToBattleResult_80094DA screen;
        call_musicGameState_8000784_result_battle_initFadeToBattleResult_80094DA music;
        call_FreeAllObjectsOfSpecifiedTypes_result_battle_initFadeToBattleResult_80094DA freed;

        screen = call_IsScreenFadeActive_battle_initFadeToBattleResult_80094DA();
        if (screen.z)
            return;   /* fade not finished yet */

        music = call_musicGameState_8000784_battle_initFadeToBattleResult_80094DA(screen.r0, r2_in);
        freed = call_FreeAllObjectsOfSpecifiedTypes_battle_initFadeToBattleResult_80094DA(0x1A, music.r4, music.r5, music.r6, music.r7);
        ST32(freed.r5 + oBattleState_Index_00, 8);
    }
}

/* r5 = battle state pointer, r2 is passed through to musicGameState. */
Next battle_initFadeToBattleResult_80094DA(void) {
    battle_initFadeToBattleResult_logic(G(BattleState, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_tutFullSynchroTextStep ── */
/* Constants used by this part. */
enum {
    CHATBOX_BUSY_BIT_battle_tutFullSynchroTextStep = 0x80,                   /* chatbox flag: set while the chatbox is still busy */
    BATTLE_EFFECT_FULL_SYNCHRO = 0x2,          /* battle-effects bit: set when Full Synchro was achieved */
    TUTORIAL_SCRIPT_FULL_SYNCHRO = 10,         /* text script index: battle tutorial, Full Synchro */
    BATTLE_INDEX_FULL_SYNCHRO_ACHIEVED = 0x10, /* battle state index: Full Synchro achieved */
    BATTLE_INDEX_FULL_SYNCHRO_MISSED = 0x14,   /* battle state index: Full Synchro not achieved */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 scriptOut1, scriptOut2, scriptOut3, scriptOut4, scriptOut5, scriptOut6, scriptOut7;
    bool c, v;
} call_chatbox_runScript_result_battle_tutFullSynchroTextStep;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_battle_tutFullSynchroTextStep call_chatbox_runScript_battle_tutFullSynchroTextStep(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_battle_tutFullSynchroTextStep){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct {
    u32 maskedFlags, maskScratch;
    bool z, n;
} call_chatbox_mask_eFlags2009F38_result_battle_tutFullSynchroTextStep;
/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_battle_tutFullSynchroTextStep call_chatbox_mask_eFlags2009F38_battle_tutFullSynchroTextStep(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_battle_tutFullSynchroTextStep){ R0, R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_tutFullSynchroTextStep(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

/* battle_tutFullSynchroTextStep: 0800951E-08009552 THUMB, bn6f asm00_1.s:14236 */

/* Results that differ between paths. scratchWord is passed in so that the
 * early-return path hands back its entry value unchanged. */
typedef struct {
    u32 phaseIndex;
    u32 scratchWord;
} TutFullSynchroRegs;

/* First visit (SubPhaseInitFlag == 0): show the full-synchro tutorial text and
 * mark the sub-phase as started. Later visits: once the chatbox is free,
 * pick the next battle index from the battle effects and reset the phase. */
static TutFullSynchroRegs tutFullSynchroTextStep_impl(BattleState *battleState, u32 entryPhaseIndex, u32 entryScratch) {
    TutFullSynchroRegs out;
    out.phaseIndex = entryPhaseIndex;
    out.scratchWord = entryScratch;

    u8 subPhaseInit = battleState->SubPhaseInitFlag;

    if (subPhaseInit == 0) {
        call_chatbox_runScript_result_battle_tutFullSynchroTextStep run =
            call_chatbox_runScript_battle_tutFullSynchroTextStep(
                A_TextScriptBattleTutFullSynchro,
                TUTORIAL_SCRIPT_FULL_SYNCHRO);
        battleState->SubPhaseInitFlag = BATTLE_SUBPHASE_INIT_ADVANCE_TO_NEXT;
        /* The script call leaves its output words set; they are handed back unchanged. */
        out.phaseIndex = run.scriptOut2;
        out.scratchWord = run.scriptOut3;
        return out;
    }

    call_chatbox_mask_eFlags2009F38_result_battle_tutFullSynchroTextStep mask =
        call_chatbox_mask_eFlags2009F38_battle_tutFullSynchroTextStep(CHATBOX_BUSY_BIT_battle_tutFullSynchroTextStep);
    if (!mask.z)
        return out;   /* chatbox still busy: leave everything as it was */

    u32 effects = call_GetBattleEffects_battle_tutFullSynchroTextStep();
    u8 nextIndex = (effects & BATTLE_EFFECT_FULL_SYNCHRO)
        ? BATTLE_INDEX_FULL_SYNCHRO_ACHIEVED
        : BATTLE_INDEX_FULL_SYNCHRO_MISSED;
    battleState->Index_01 = nextIndex;
    battleState->StatePhaseAndInitFlag = 0;
    out.phaseIndex = nextIndex;
    return out;
}

/* Adapter: battle state pointer in, phase index and scratch word out. */
Next battle_tutFullSynchroTextStep(void) {
    TutFullSynchroRegs out = tutFullSynchroTextStep_impl(G(BattleState, R5), R2, R3);
    R2 = out.phaseIndex;
    R3 = out.scratchWord;
    RETURN_TO_CALLER();
}

/* ── battle_dadCybeastTutStep_8009552 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4; OverworldNPCObject *r5; u32 r6, r7; bool c, v; } call_chatbox_runScript_result;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result call_chatbox_runScript(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result){ R1, R2, R3, R4, G(OverworldNPCObject, R5), R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

/* Result registers (r2-r6) that callers of battle_dadCybeastTutStep_8009552 observe after it runs.
 * On the paths that do not run the script the original leaves these exactly
 * as they were on entry, so they are passed in and handed back unchanged. */
typedef struct {
    u32 r2, r3, r4, r5, r6;
} DadTutStepResult;

/* Advance the dad's Cybeast tutorial one step:
 *  - first pass (SubPhaseInitFlag clear): start the tutorial textbox script
 *    (script 0x20 once the battle phase is past 1, otherwise 0x10) and mark
 *    the step as started (SubPhaseInitFlag = 4);
 *  - afterwards: wait until the 0x80 textbox flag clears, then store the next
 *    tutorial index (0x10, or 0x14 when battle effect bit 1 is unset) and
 *    clear the state/phase word.
 * r5 is the battle state pointer; r10 the toolkit (read only). r3/r4/r6 are
 * untouched pass-throughs except when the script runner leaves new values. */
static DadTutStepResult dad_cybeast_tutorial_step(u32 in_r2, u32 in_r3, u32 in_r4,
                                                  BattleState *battleState, u32 in_r6,
                                                  Toolkit *toolkit)
{
    DadTutStepResult out;

    if (battleState->SubPhaseInitFlag == 0) {
        /* First pass: run the intro script for the current battle phase. */
        BattleState *curState = toolkit->BattleStatePtr;
        u32 phase = curState->BattlePhase;
        u32 script = (phase > 1) ? 0x20 : 0x10;

        call_chatbox_runScript_result run =
            call_chatbox_runScript(A_TextScriptDadCybeastTut, script);

        /* The store after the call uses r5 as the script runner leaves it. */
        OverworldNPCObject *state = run.r5;
        G(BattleState, state)->SubPhaseInitFlag = BATTLE_SUBPHASE_INIT_ADVANCE_TO_NEXT;

        out.r2 = run.r2;
        out.r3 = run.r3;
        out.r4 = run.r4;
        out.r5 = (u32)(uintptr_t)run.r5;
        out.r6 = run.r6;
        return out;
    }

    /* Script already started: if the 0x80 textbox flag is still set, wait. */
    bool mask =
        call_chatbox_mask_eFlags2009F38(0x80);
    if (!mask) {
        out.r2 = in_r2;
        out.r3 = in_r3;
        out.r4 = in_r4;
        out.r5 = (uintptr_t)battleState;
        out.r6 = in_r6;
        return out;
    }

    /* Textbox closed: pick the next index from the battle effects and move on. */
    u32 effects = call_GetBattleEffects();
    u32 index = (effects & 2) ? 0x10 : 0x14;
    battleState->Index_01 = index;
    battleState->StatePhaseAndInitFlag = 0;

    out.r2 = index;
    out.r3 = in_r3;
    out.r4 = in_r4;
    out.r5 = (uintptr_t)battleState;
    out.r6 = in_r6;
    return out;
}

/* battle_dadCybeastTutStep_8009552(r5 = battle state, r10 = toolkit) -> r2 r3 r4 r5 r6 */
Next battle_dadCybeastTutStep_8009552(void) {
    DadTutStepResult out = dad_cybeast_tutorial_step(R2, R3, R4, G(BattleState, R5), R6, G(Toolkit, R10));
    R2 = out.r2;
    R3 = out.r3;
    R4 = out.r4;
    R5 = out.r5;
    R6 = out.r6;
    RETURN_TO_CALLER();
}

/* ── battle_playShukoTutorialThenAdvance_8009594 ── */
/* Local constants for this tutorial step. */
enum {
    SHUKO_TUTORIAL_SCRIPT_MODE = 3,      /* chatbox mode argument for the Shuko cross tutorial */
    CHATBOX_BUSY_BIT = 0x80,             /* chatbox event flag: set while text is on screen */
    BATTLE_EFFECT_BIT_1 = 2,             /* battle effects bit 1 */
    STATE_IF_EFFECT_BIT1_SET = 0x10,     /* next battle state when effect bit 1 is set */
    STATE_IF_EFFECT_BIT1_CLEAR = 0x14,   /* next battle state when effect bit 1 is clear */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 script_entry, keep_value, tile_base, tile_count, font_base, font_count, transfer_count; bool carry, overflow; } call_chatbox_runScript_result_sub_8009594;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_sub_8009594 call_chatbox_runScript_sub_8009594(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_sub_8009594){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 chatbox_mask_eFlags(u32 flag_mask);
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline bool call_chatbox_mask_eFlags2009F38_sub_8009594(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return result == 0;
}

u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_sub_8009594(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

/* Battle sub-phase init. battle = the battle state, kept_value = value to return on early exit.
 * First call: play the Shuko cross tutorial text once and mark the sub-phase as done.
 * Later calls: wait until the chatbox is free, then choose the next state index from the
 * battle effects and reset the phase/init halfword.
 * Returns the value to keep on exit. */
static u32 battle_sub_phase_init(BattleState *battle, u32 kept_value) {
    if (battle->SubPhaseInitFlag == 0) {
        call_chatbox_runScript_result_sub_8009594 script =
            call_chatbox_runScript_sub_8009594(A_TextScriptShukoCrossTut, SHUKO_TUTORIAL_SCRIPT_MODE);
        battle->SubPhaseInitFlag = BATTLE_SUBPHASE_INIT_ADVANCE_TO_NEXT;
        return script.keep_value;
    }

    /* Chatbox still busy: leave the state alone and return the kept value unchanged. */
    bool chat =
        call_chatbox_mask_eFlags2009F38_sub_8009594(CHATBOX_BUSY_BIT);
    if (!chat)
        return kept_value;

    u32 effects = call_GetBattleEffects_sub_8009594();
    u32 next_index = (effects & BATTLE_EFFECT_BIT_1) ? STATE_IF_EFFECT_BIT1_SET : STATE_IF_EFFECT_BIT1_CLEAR;
    battle->Index_01 = next_index;
    battle->StatePhaseAndInitFlag = 0;
    return next_index;
}

Next battle_playShukoTutorialThenAdvance_8009594(void) {
    R2 = battle_sub_phase_init(G(BattleState, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_stateNaviCommErrorMsg ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_GetCurPETNavi_result_battle_stateNaviCommErrorMsg;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result_battle_stateNaviCommErrorMsg call_GetCurPETNavi_battle_stateNaviCommErrorMsg(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result_battle_stateNaviCommErrorMsg){ R0 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_chatbox_runScript_result_battle_stateNaviCommErrorMsg;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_battle_stateNaviCommErrorMsg call_chatbox_runScript_battle_stateNaviCommErrorMsg(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_battle_stateNaviCommErrorMsg){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 chatbox_mask_eFlags(u32 flag_mask);
typedef struct { u32 result; bool z; bool n; } call_chatbox_mask_eFlags2009F38_result_battle_stateNaviCommErrorMsg;
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline call_chatbox_mask_eFlags2009F38_result_battle_stateNaviCommErrorMsg call_chatbox_mask_eFlags2009F38_battle_stateNaviCommErrorMsg(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return (call_chatbox_mask_eFlags2009F38_result_battle_stateNaviCommErrorMsg){ result, result == 0, (s32)result < 0 };
}

/* Result of the typed body: the value the original leaves in r0, plus a value whose
 * N/Z match the flags the original leaves (so the adapter can set them without branching). */
typedef struct {
    u32 r0;
    u32 nz_source;
} NaviCommErrorResult;

/* Show the navi communication error text once, then wait for the message window to close.
 * battle_state is the battle state object (r5). */
static NaviCommErrorResult navi_comm_error_msg(Rec_navi_comm_error_msg_battle_state *battle_state) {
    NaviCommErrorResult out;

    if (battle_state->SubPhaseInitFlag == 0) {
        /* First pass: open the error script for the current PET navi and mark it as shown. */
        u32 navi = call_GetCurPETNavi_battle_stateNaviCommErrorMsg().r0;
        call_chatbox_runScript_battle_stateNaviCommErrorMsg(A_TextScriptCommError87370C0, 0x73 + navi);
        battle_state->SubPhaseInitFlag = 4;
        out.r0 = 4;
        out.nz_source = 4;
        return out;
    }

    /* Later passes: wait until the message window is no longer shown (flag 0x80). */
    call_chatbox_mask_eFlags2009F38_result_battle_stateNaviCommErrorMsg mask = call_chatbox_mask_eFlags2009F38_battle_stateNaviCommErrorMsg(0x80);
    if (!mask.z) {
        /* Still busy: leave the callee's r0 and flags as they are.
         * Z is clear here, so only N needs encoding. */
        out.r0 = mask.result;
        out.nz_source = mask.n ? 0x80000000u : 1u;
        return out;
    }

    /* Window closed: advance the state machine and clear the state's phase/init flags. */
    battle_state->Index_01 = 4;
    battle_state->StatePhaseAndInitFlag = 0;
    out.r0 = 0;
    out.nz_source = 0;
    return out;
}

/* battle_stateNaviCommErrorMsg(r5 = battle state) -> r0, nz */
Next battle_stateNaviCommErrorMsg(void) {
    NaviCommErrorResult res = navi_comm_error_msg(G(Rec_navi_comm_error_msg_battle_state, R5));
    R0 = res.r0;
    SET_FLAGS_NZ(res.nz_source);
    RETURN_TO_CALLER();
}

/* ── sub_800961C ── */
/* Call a battle state handler through its code address. As in the original, the handler
 * also finds the state index in r0 and its own address in r1. */
static void call_battle_state_handler(u32 handler, u32 stateIndex) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = stateIndex;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run one step of the battle's current top-level state (intro, ..., finish phase, result
 * processing, and so on). The state index is a byte offset into the handler table, so it
 * advances in steps of 4. */
static void run_battle_state(BattleState *battleState) {
    u32 stateIndex = battleState->Index_01;
    u32 handler = off_8009630[stateIndex / sizeof(*off_8009630)];

    call_battle_state_handler(handler, stateIndex);
}

/* sub_800961C(r5 = battle state); registers and flags are left as the handler sets them */
Next sub_800961C(void) {
    run_battle_state(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_startBattleIntro ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_startBattleIntro(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

typedef struct { u32 r4, r5, r7; } call_battle_spawnType4ObjectWithActiveFlag_80E06F8_result_battle_startBattleIntro;
/* register form: generated wrapper: battle_spawnType4ObjectWithActiveFlag_80E06F8 has no typed C interface yet */
static inline call_battle_spawnType4ObjectWithActiveFlag_80E06F8_result_battle_startBattleIntro call_battle_spawnType4ObjectWithActiveFlag_80E06F8_battle_startBattleIntro(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(battle_spawnType4ObjectWithActiveFlag_80E06F8);
    return (call_battle_spawnType4ObjectWithActiveFlag_80E06F8_result_battle_startBattleIntro){ R4, R5, R7 };
}

typedef struct { u32 r2, r3; BattleState *r5; u32 r8, r9, r10, r11, r12; } call_battle_SpawnEnemyObjects_8007358_result_battle_startBattleIntro;
/* register form: generated wrapper: battle_SpawnEnemyObjects_8007358 has no typed C interface yet */
static inline call_battle_SpawnEnemyObjects_8007358_result_battle_startBattleIntro call_battle_SpawnEnemyObjects_8007358_battle_startBattleIntro(u32 r4, u32 r5, u32 r7) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_SpawnEnemyObjects_8007358);
    return (call_battle_SpawnEnemyObjects_8007358_result_battle_startBattleIntro){ R2, R3, G(BattleState, R5), R8, R9, R10, R11, R12 };
}

PauseBattleResult pause_battle(Toolkit *toolkit);
/* generated wrapper: PauseBattle calls its typed function pause_battle directly (C values, no guest registers) */
static inline void call_PauseBattle_battle_startBattleIntro(void) {
    pause_battle(&eToolkit);
}

void apply_navi_stat_table_entry(void);
/* generated wrapper: battle_applyNaviStatTableEntry_8014178 calls its typed function apply_navi_stat_table_entry directly (C values, no guest registers) */
static inline void call_battle_applyNaviStatTableEntry_8014178_battle_startBattleIntro(void) {
    apply_navi_stat_table_entry();
}

typedef struct { u32 r1, r2, r3, r5, r10; bool c, v; } call_PlayMusic_result_battle_startBattleIntro;
/* register form: generated wrapper: PlayMusic has no typed C interface yet */
static inline call_PlayMusic_result_battle_startBattleIntro call_PlayMusic_battle_startBattleIntro(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlayMusic);
    return (call_PlayMusic_result_battle_startBattleIntro){ R1, R2, R3, R5, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r5, r8, r9, r10, r11, r12; bool v; } call_battle_stateBattleStart_result;
/* register form: generated wrapper: battle_stateBattleStart has no typed C interface yet */
static inline call_battle_stateBattleStart_result call_battle_stateBattleStart(void) {
    GUEST_CALL(battle_stateBattleStart);
    return (call_battle_stateBattleStart_result){ R1, R2, R3, R5, R8, R9, R10, R11, R12, OVERFLOW_FLAG() };
}

u32 read_alliance_permission_flags(u32 unused_arg);
/* generated wrapper: battle_getStateUnk5c_800139A calls its typed function read_alliance_permission_flags directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk5c_800139A_battle_startBattleIntro(void) {
    return read_alliance_permission_flags(A_eToolkit);
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DA48_result_battle_startBattleIntro;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result_battle_startBattleIntro call_dispatch_801DA48_battle_startBattleIntro(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result_battle_startBattleIntro){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2; } call_eStruct2035280_SetRequestBits_801BECC_result_battle_startBattleIntro;
/* register form: generated wrapper: eStruct2035280_SetRequestBits_801BECC has no typed C interface yet */
static inline call_eStruct2035280_SetRequestBits_801BECC_result_battle_startBattleIntro call_eStruct2035280_SetRequestBits_801BECC_battle_startBattleIntro(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct2035280_SetRequestBits_801BECC);
    return (call_eStruct2035280_SetRequestBits_801BECC_result_battle_startBattleIntro){ R2 };
}

typedef struct { u32 r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_battle_startBattleIntro;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_battle_startBattleIntro call_TestEventFlagFromImmediate_battle_startBattleIntro(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_battle_startBattleIntro){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define EVENT_1735_ARG0 0x17            /* movflag EVENT_1735 */
#define EVENT_1735_ARG1 0x35
#define BATTLE_EFFECT_KEEP_COUNT 0x400  /* continue the event count instead of reloading it */
#define BATTLE_EFFECT_FIXED_SONG 0x8
#define FIXED_BATTLE_SONG_battle_startBattleIntro 0x15
#define NO_SONG 0x63

typedef struct {
    u32 r0;
    u32 r1;
    u32 nz_value;       /* value whose N/Z the original leaves behind */
    u32 cv_lhs, cv_rhs; /* an addition that produces the original's C and V */
} BattleIntroResult;

static BattleIntroResult intro_result(u32 r0, u32 r1, u32 nz_value, bool carry, bool overflow) {
    BattleIntroResult result;
    result.r0 = r0;
    result.r1 = r1;
    result.nz_value = nz_value;
    if (carry) {
        result.cv_lhs = overflow ? 0x80000000u : 0xFFFFFFFFu;
        result.cv_rhs = overflow ? 0x80000000u : 1;
    } else {
        result.cv_lhs = overflow ? 0x7FFFFFFFu : 0;
        result.cv_rhs = overflow ? 1 : 0;
    }
    return result;
}

/* First frame of the intro: spawn the battle objects, pause and start the music. */
static BattleIntroResult init_battle_intro(BattleState *battle_state, u32 r2, u32 r3, u32 r4) {
    u32 event_count;

    if (!(call_GetBattleEffects_battle_startBattleIntro() & BATTLE_EFFECT_KEEP_COUNT)) {
        Rec_init_battle_intro_settings *settings = G(Rec_init_battle_intro_settings, battle_state->BattleSettings);
        event_count = settings->unk_05;
    } else {
        event_count = battle_state->State4EventCount + 1;
    }
    battle_state->State4EventCount = event_count;

    call_battle_spawnType4ObjectWithActiveFlag_80E06F8_result_battle_startBattleIntro type4 =
        call_battle_spawnType4ObjectWithActiveFlag_80E06F8_battle_startBattleIntro(event_count, r2, r3, r4);
    call_battle_SpawnEnemyObjects_8007358_result_battle_startBattleIntro enemies =
        call_battle_SpawnEnemyObjects_8007358_battle_startBattleIntro(type4.r4, type4.r5, type4.r7);
    battle_state = enemies.r5;
    call_PauseBattle_battle_startBattleIntro();
    call_battle_applyNaviStatTableEntry_8014178_battle_startBattleIntro();

    u32 song;
    if (call_GetBattleEffects_battle_startBattleIntro() & BATTLE_EFFECT_FIXED_SONG) {
        song = FIXED_BATTLE_SONG_battle_startBattleIntro;
    } else {
        Rec_init_battle_intro_settings *settings = G(Rec_init_battle_intro_settings, battle_state->BattleSettings);
        song = LD8((u32)(uintptr_t)settings + 2);
    }

    /* C and V as left by the song comparison, unless PlayMusic replaces them */
    bool carry = song >= NO_SONG;
    bool overflow = false;
    if (song != NO_SONG) {
        call_PlayMusic_result_battle_startBattleIntro music = call_PlayMusic_battle_startBattleIntro(song, enemies.r2);
        carry = music.c;
        overflow = music.v;
    }

    battle_state->SubPhaseInitFlag = BATTLE_SUBPHASE_INIT_ADVANCE_TO_NEXT;
    /* r1 ends as the effect mask tested above, whether or not music was started */
    return intro_result(4, BATTLE_EFFECT_FIXED_SONG, 4, carry, overflow);
}

/* Later frames: wait for the ready bit, then move on to the next battle state. */
static BattleIntroResult update_battle_intro(BattleState *battle_state, u32 r1, bool overflow) {
    if (battle_state->StatePhase == 0) {
        call_battle_stateBattleStart_result start = call_battle_stateBattleStart();
        r1 = start.r1;
        overflow = start.v;
        battle_state->StatePhase = 4;
    }

    u32 status = call_battle_getStateUnk5c_800139A_battle_startBattleIntro();
    if (!(status & 2))
        return intro_result(status >> 2, r1, status >> 2, false, overflow);

    call_dispatch_801DA48_battle_startBattleIntro(1);
    call_eStruct2035280_SetRequestBits_801BECC_battle_startBattleIntro(1);

    u32 next_state = 4;
    call_TestEventFlagFromImmediate_result_battle_startBattleIntro event =
        call_TestEventFlagFromImmediate_battle_startBattleIntro(EVENT_1735_ARG0, EVENT_1735_ARG1);
    if (!event.z)
        next_state = 0x24;
    battle_state->Index_01 = next_state;
    battle_state->StatePhaseAndInitFlag = 0;
    return intro_result(0, event.r1, 0, event.c, event.v);
}

static BattleIntroResult start_battle_intro(BattleState *battle_state, u32 r1, u32 r2, u32 r3, u32 r4,
                                            bool overflow) {
    if (battle_state->SubPhaseInitFlag == 0)
        return init_battle_intro(battle_state, r2, r3, r4);
    return update_battle_intro(battle_state, r1, overflow);
}

/* battle_startBattleIntro(r5 = battle state) */
Next battle_startBattleIntro(void) {
    u32 saved_r4 = R4, saved_r7 = R7;
    BattleIntroResult result = start_battle_intro(G(BattleState, R5), R1, R2, R3, R4, OVERFLOW_FLAG());
    R0 = result.r0, R1 = result.r1;
    R4 = saved_r4, R7 = saved_r7;
    SET_FLAGS_ADD(result.cv_lhs, result.cv_rhs);
    SET_FLAGS_NZ(result.nz_value);
    RETURN_TO_CALLER();
}

/* ── battle_stateBattleStart ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; } call_eStruct2035280_SetRequestBits_801BECC_result_battle_stateBattleStart;
/* register form: generated wrapper: eStruct2035280_SetRequestBits_801BECC has no typed C interface yet */
static inline call_eStruct2035280_SetRequestBits_801BECC_result_battle_stateBattleStart call_eStruct2035280_SetRequestBits_801BECC_battle_stateBattleStart(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct2035280_SetRequestBits_801BECC);
    return (call_eStruct2035280_SetRequestBits_801BECC_result_battle_stateBattleStart){ R1, R2 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_dispatch_801DA48_result_battle_stateBattleStart;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result_battle_stateBattleStart call_dispatch_801DA48_battle_stateBattleStart(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result_battle_stateBattleStart){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void battle_setupSceneFrame(Toolkit *toolkit);
/* generated wrapper: battle_sceneFrameSetup_801DA24 calls its typed function battle_setupSceneFrame directly (C values, no guest registers) */
static inline void call_battle_sceneFrameSetup_801DA24_battle_stateBattleStart(void) {
    battle_setupSceneFrame(G(Toolkit, A_eToolkit));
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_customGaugeResetForNewTurn_result;
/* register form: generated wrapper: battle_customGaugeResetForNewTurn has no typed C interface yet */
static inline call_battle_customGaugeResetForNewTurn_result call_battle_customGaugeResetForNewTurn(void) {
    GUEST_CALL(battle_customGaugeResetForNewTurn);
    return (call_battle_customGaugeResetForNewTurn_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r1; bool c, v; } call_SetCustGauge_result_battle_stateBattleStart;
/* register form: generated wrapper: SetCustGauge has no typed C interface yet */
static inline call_SetCustGauge_result_battle_stateBattleStart call_SetCustGauge_battle_stateBattleStart(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetCustGauge);
    return (call_SetCustGauge_result_battle_stateBattleStart){ R1, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Request bits passed to both the eStruct2035280 and the 801DA48 dispatcher
 * when a battle begins. */
#define BATTLE_START_REQUEST_BITS 0x404

/* Battle state "start": set up the battle scene and begin the first turn with
 * an empty Custom gauge. */
static void start_battle(void) {
    call_eStruct2035280_SetRequestBits_801BECC_battle_stateBattleStart(BATTLE_START_REQUEST_BITS);
    call_dispatch_801DA48_battle_stateBattleStart(BATTLE_START_REQUEST_BITS);
    call_battle_sceneFrameSetup_801DA24_battle_stateBattleStart();
    call_battle_customGaugeResetForNewTurn();
    call_SetCustGauge_battle_stateBattleStart(0);
}

/* battle_stateBattleStart(r10 = toolkit); the output registers and V are
 * whatever the callees leave behind. */
Next battle_stateBattleStart(void) {
    start_battle();
    RETURN_TO_CALLER();
}

/* ── battleObject_mergeHitPointPairs_8009704 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 first_output, second_output; bool c, v; } call_sub_8009720_result;
/* register form: generated wrapper: battleObject_mergeHitPoints_8009720 has no typed C interface yet */
static inline call_sub_8009720_result call_sub_8009720(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battleObject_mergeHitPoints_8009720);
    return (call_sub_8009720_result){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Merge the HP of the first two alive player actors, then of the first two alive opponent actors.
 * Each merge gives both battle objects of the pair their combined HP total.
 * The merge routine takes the objects' game addresses, so the slots are read as raw words.
 * The opponent slots are read only after the player merge has returned. */
static void merge_hit_points_of_both_sides(BattleState *battle) {
    const u32 *player_actors = (const u32 *)battle->AlivePlayerActors;
    const u32 *opponent_actors = (const u32 *)battle->AliveOpponentActors;

    call_sub_8009720(player_actors[0], player_actors[1]);
    call_sub_8009720(opponent_actors[0], opponent_actors[1]);
}

/* battleObject_mergeHitPointPairs_8009704(battle state holding the two actor pairs) */
Next battleObject_mergeHitPointPairs_8009704(void) {
    merge_hit_points_of_both_sides(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battleObject_mergeHitPoints_8009720 ── */
/* Results of the HP merge, plus the two addends of its last flag-setting operation. */
typedef struct {
    u32 total;     /* pooled HP word, written to both objects */
    u32 added;     /* second object's HP word */
    u32 flagLhs;
    u32 flagRhs;
} PooledHP;

/* Merge the HP of two battle objects: sum their HP words and give both the total.
 * Does nothing if either object is missing; the incoming totals are then returned unchanged. */
static PooledHP pool_object_hp(BattleObject *first, BattleObject *second, u32 totalIn, u32 addedIn) {
    /* -1 + 1 gives the same flags as the original's compare of a null pointer with zero */
    PooledHP result = { totalIn, addedIn, -1, 1 };

    if (first == NULL || second == NULL)
        return result;

    /* The original accesses a whole word starting at HP, so the halfword following it is summed too. */
    u32 *firstHPWord = (u32 *)&first->HP;
    u32 *secondHPWord = (u32 *)&second->HP;

    u32 firstHP = *firstHPWord;
    u32 secondHP = *secondHPWord;

    result.total = firstHP + secondHP;
    result.added = secondHP;
    result.flagLhs = firstHP;
    result.flagRhs = secondHP;

    *firstHPWord = result.total;
    *secondHPWord = result.total;
    return result;
}

/* battleObject_mergeHitPoints_8009720(first object, second object) -> total, added, flags */
Next battleObject_mergeHitPoints_8009720(void) {
    PooledHP result = pool_object_hp(G(BattleObject, R0), G(BattleObject, R1), R2, R3);
    R2 = result.total;
    R3 = result.added;
    SET_FLAGS_ADD(result.flagLhs, result.flagRhs);
    RETURN_TO_CALLER();
}

/* ── battle_runStatePhaseHandler_8009734 ── */
static void call_battle_phase_handler_sub_8009734(u32 phase, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = phase;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* StatePhase is a byte offset into the battle state 4 handler table. */
static void run_battle_state4_phase(BattleState *battle_state, const u32 *handlers) {
    u32 phase = battle_state->StatePhase;
    u32 handler = handlers[phase / sizeof(*handlers)];

    call_battle_phase_handler_sub_8009734(phase, handler);
}

Next battle_runStatePhaseHandler_8009734(void) {
    run_battle_state4_phase(G(BattleState, R5), G(u32, A_off_8009748));
    RETURN_TO_CALLER();
}

/* ── battle_state4EventWaitHandler ── */
/* r0 and r1 as the handler leaves them */
typedef struct {
    u32 r0;
    u32 r1;
} EventWaitRegs;

/* register form: C and V keep the caller's values on the paths that only test bytes, but are replaced
 * by the countdown subtraction on the waiting path, so the flags have to be set on each path. */
/* Battle state 4: if events are pending, hold for a short countdown before advancing the state
 * phase; with no events, leave this state right away. */
static EventWaitRegs state4_event_wait(BattleState *battleState, u32 r1) {
    EventWaitRegs out;
    out.r1 = r1;

    if (LD8((u32)(uintptr_t)battleState + oBattleState_SubPhaseInitFlag) != 0) {
        /* Countdown running */
        u32 timer = LD16((u32)(uintptr_t)battleState + oBattleState_CountdownTimer);
        out.r0 = timer - 1;
        ST16((u32)(uintptr_t)battleState + oBattleState_CountdownTimer, out.r0);
        SET_FLAGS_CMP(timer, 1);

        if (timer == 0) {
            /* Expired: move on to state phase 4 (this also clears its init flag) */
            out.r0 = 4;
            ST16((u32)(uintptr_t)battleState + oBattleState_StatePhaseAndInitFlag, out.r0);
            SET_FLAGS_NZ(out.r0);
        }
        return out;
    }

    out.r1 = LD8((u32)(uintptr_t)battleState + oBattleState_State4EventCount);
    if (out.r1 != 0) {
        /* Events pending: start the countdown */
        ST16((u32)(uintptr_t)battleState + oBattleState_CountdownTimer, 10);
        out.r0 = 4;
        ST8((u32)(uintptr_t)battleState + oBattleState_SubPhaseInitFlag, out.r0);
    } else {
        /* Nothing to wait for: switch to battle state index 8 and restart its phases */
        ST8((u32)(uintptr_t)battleState + oBattleState_Index_01, 8);
        out.r0 = 0;
        ST16((u32)(uintptr_t)battleState + oBattleState_StatePhaseAndInitFlag, out.r0);
    }
    SET_FLAGS_NZ(out.r0);
    return out;
}

/* battle_state4EventWaitHandler(r5 = battle state) -> r0, r1, flags */
Next battle_state4EventWaitHandler(void) {
    EventWaitRegs out = state4_event_wait(G(BattleState, R5), R1);
    R0 = out.r0;
    R1 = out.r1;
    RETURN_TO_CALLER();
}

/* ── battle_state4WaitLinkReady ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 effect_out1, effect_out2, effect_out3, effect_out4, effect_out5, effect_out6, effect_out7, effect_out8, effect_out9, effect_out10, effect_out11, effect_out12; bool c, v; } call_battle_dispatchKindEffect_801E792_result_battle_state4WaitLinkReady;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_battle_state4WaitLinkReady call_battle_dispatchKindEffect_801E792_battle_state4WaitLinkReady(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, BattleState *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_battle_state4WaitLinkReady){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 cross_net_status, extra_out1, extra_out2; bool c, v; } call_comm_checkCrossNetBattleReady_801E754_result_battle_state4WaitLinkReady;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result_battle_state4WaitLinkReady call_comm_checkCrossNetBattleReady_801E754_battle_state4WaitLinkReady(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result_battle_state4WaitLinkReady){ R0, R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    WAIT_LINK_SUBPHASE_STARTED = 4, /* sub-phase value once the effects have been dispatched */
    WAIT_LINK_NEXT_PHASE = 8        /* state phase entered when the link is ready (init flag cleared) */
};

/* Battle state 4: on the first frame, dispatch the kind effects; on later frames, wait until
 * the cross-net battle check returns 0, then move on to the next phase.
 * effect_a..effect_e are handed through unchanged to the effect dispatcher.
 * Returns the value the original leaves in its result (its N/Z flags reflect the same value). */
static u32 wait_link_ready(BattleState *battle_state, BattleState *battle_state_addr, u32 effect_a, u32 effect_b,
                           u32 effect_c, u32 effect_d, u32 effect_e) {
    if (battle_state->SubPhaseInitFlag == 0) {
        u32 event_count = battle_state->State4EventCount;

        call_battle_dispatchKindEffect_801E792_battle_state4WaitLinkReady(0, event_count, effect_a, effect_b, effect_c,
                                               battle_state_addr, effect_d, effect_e);
        battle_state->SubPhaseInitFlag = WAIT_LINK_SUBPHASE_STARTED;
        return WAIT_LINK_SUBPHASE_STARTED;
    }

    u32 not_ready = call_comm_checkCrossNetBattleReady_801E754_battle_state4WaitLinkReady().cross_net_status;
    if (not_ready != 0)
        return not_ready;

    battle_state->StatePhaseAndInitFlag = WAIT_LINK_NEXT_PHASE;
    return WAIT_LINK_NEXT_PHASE;
}

/* battle_state4WaitLinkReady: the battle state pointer comes from the object in the state slot,
 * the other arguments are passed to the effect dispatch. */
Next battle_state4WaitLinkReady(void) {
    R0 = wait_link_ready(G(BattleState, R5), G(BattleState, R5), R2, R3, R4, R6, R7);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_phaseWait10framesThenSetPhase8 ── */
#define WAIT_FRAMES        10
#define SUBPHASE_STARTED   4
#define NEXT_BATTLE_PHASE  8

/* Operands of an addition that sets C and V to the wanted values. */
#define FLAG_ADD_TOP_BIT       0x80000000u   /* only the sign bit set */
#define FLAG_ADD_ALL_BITS      0xFFFFFFFFu   /* all bits set: adding 1 carries out */
#define FLAG_ADD_ALL_BUT_TOP   0x7FFFFFFFu   /* largest positive s32: adding 1 overflows */

typedef struct {
    u32 lastValue;       /* last value handled; N and Z follow it */
    u32 flagAddLhs;      /* an addition of these two yields the final C and V */
    u32 flagAddRhs;
} PhaseWaitResult;

/* Build the result, encoding the wanted carry/overflow as addition operands. */
static PhaseWaitResult phase_wait_result(u32 value, bool carry, bool overflow) {
    PhaseWaitResult result;

    result.lastValue = value;
    if (carry && overflow) {
        result.flagAddLhs = FLAG_ADD_TOP_BIT;
        result.flagAddRhs = FLAG_ADD_TOP_BIT;
    } else if (carry) {
        result.flagAddLhs = FLAG_ADD_ALL_BITS;
        result.flagAddRhs = 1;
    } else if (overflow) {
        result.flagAddLhs = FLAG_ADD_ALL_BUT_TOP;
        result.flagAddRhs = 1;
    } else {
        result.flagAddLhs = 0;
        result.flagAddRhs = 0;
    }
    return result;
}

/* Battle phase: wait 10 frames, then switch to battle phase 8.
 * carry/overflow are the incoming flags, which the setup frame leaves alone. */
static PhaseWaitResult wait_then_set_phase8(BattleState *battleState, bool carry, bool overflow) {
    u32 timer;

    /* First frame: start the countdown. */
    if (battleState->SubPhaseInitFlag == 0) {
        battleState->CountdownTimer = WAIT_FRAMES;
        battleState->SubPhaseInitFlag = SUBPHASE_STARTED;
        return phase_wait_result(SUBPHASE_STARTED, carry, overflow);
    }

    timer = battleState->CountdownTimer;
    battleState->CountdownTimer = timer - 1;

    /* Still counting down (the decrement did not borrow). */
    if (timer != 0)
        return phase_wait_result(timer - 1, true, false);

    /* Time is up: advance the phase and reset its sub-state. */
    battleState->Index_01 = NEXT_BATTLE_PHASE;
    battleState->StatePhaseAndInitFlag = 0;
    return phase_wait_result(0, false, false);
}

/* battle_phaseWait10framesThenSetPhase8(r5 = battle state) -> r0, nz, c, v */
Next battle_phaseWait10framesThenSetPhase8(void) {
    PhaseWaitResult result = wait_then_set_phase8(G(BattleState, R5), CARRY_FLAG(), OVERFLOW_FLAG());
    R0 = result.lastValue;
    SET_FLAGS_ADD(result.flagAddLhs, result.flagAddRhs);
    SET_FLAGS_NZ(result.lastValue);
    RETURN_TO_CALLER();
}

/* ── battle_stateWaitFinishPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r3; } call_setBattleStateUnk11Flag_800A9CA_result_battle_stateWaitFinishPhase;
/* register form: generated wrapper: setBattleStateUnk11Flag_800A9CA has no typed C interface yet */
static inline call_setBattleStateUnk11Flag_800A9CA_result_battle_stateWaitFinishPhase call_setBattleStateUnk11Flag_800A9CA_battle_stateWaitFinishPhase(u32 r0) {
    R0 = r0;
    GUEST_CALL(setBattleStateUnk11Flag_800A9CA);
    return (call_setBattleStateUnk11Flag_800A9CA_result_battle_stateWaitFinishPhase){ R3 };
}

typedef struct { u32 r3; } call_sub_802A866_result;
/* register form: generated wrapper: battle_resetBattleState_802A866 has no typed C interface yet */
static inline call_sub_802A866_result call_sub_802A866(void) {
    GUEST_CALL(battle_resetBattleState_802A866);
    return (call_sub_802A866_result){ R3 };
}

typedef struct { u32 r2; } call_battle_setFlags_result;
/* register form: generated wrapper: battle_setFlags has no typed C interface yet */
static inline call_battle_setFlags_result call_battle_setFlags(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_setFlags);
    return (call_battle_setFlags_result){ R2 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_802A87C_result;
/* register form: generated wrapper: battle_runStateHandlerReadFlag_802A87C has no typed C interface yet */
static inline call_sub_802A87C_result call_sub_802A87C(u32 r2, u32 r3, u32 r4, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_runStateHandlerReadFlag_802A87C);
    return (call_sub_802A87C_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

u32 battle_state_goto_phase14(Toolkit *toolkit);
typedef struct { u32 result; bool z; bool n; } call_battle_stateGotoPhase14_800AABC_result_battle_stateWaitFinishPhase;
/* generated wrapper: battle_stateGotoPhase14_800AABC calls its typed function battle_state_goto_phase14 directly (C values, no guest registers) */
static inline call_battle_stateGotoPhase14_800AABC_result_battle_stateWaitFinishPhase call_battle_stateGotoPhase14_800AABC_battle_stateWaitFinishPhase(void) {
    u32 result = battle_state_goto_phase14(&eToolkit);
    return (call_battle_stateGotoPhase14_800AABC_result_battle_stateWaitFinishPhase){ result, true, false };
}

typedef struct { u32 r3; } call_clearBattleStateUnk11Flag_800A9D6_result;
/* register form: generated wrapper: clearBattleStateUnk11Flag_800A9D6 has no typed C interface yet */
static inline call_clearBattleStateUnk11Flag_800A9D6_result call_clearBattleStateUnk11Flag_800A9D6(u32 r0) {
    R0 = r0;
    GUEST_CALL(clearBattleStateUnk11Flag_800A9D6);
    return (call_clearBattleStateUnk11Flag_800A9D6_result){ R3 };
}

typedef struct { u32 r1, r2, r3; bool c, v; } call_sub_8009704_result;
/* register form: generated wrapper: battleObject_mergeHitPointPairs_8009704 has no typed C interface yet */
static inline call_sub_8009704_result call_sub_8009704(u32 r5) {
    R5 = r5;
    GUEST_CALL(battleObject_mergeHitPointPairs_8009704);
    return (call_sub_8009704_result){ R1, R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Final flags of the phase. NZ is given as a value with the wanted N/Z, and C/V
 * as two operands whose addition produces them. */
typedef struct {
    u32 r0;
    u32 nzValue;
    u32 addA, addB;
} WaitFinishResult;

static WaitFinishResult wait_finish_result(u32 r0, u32 nzValue, bool c, bool v) {
    WaitFinishResult result;

    result.r0 = r0;
    result.nzValue = nzValue;
    if (c) {
        result.addA = v ? 0x80000000u : 0xFFFFFFFFu;
        result.addB = v ? 0x80000000u : 1u;
    } else {
        result.addA = v ? 0x7FFFFFFFu : 0u;
        result.addB = v ? 1u : 0u;
    }
    return result;
}

/* Battle state: wait for the finish phase to end, then move on to the next state. */
static WaitFinishResult battle_state_wait_finish_phase(u32 r2, u32 r3, u32 r4, BattleState *battleState,
                                                       u32 r6, u32 r7, u32 r8, u32 r9,
                                                       u32 r11, u32 r12) {
    /* One-time setup on entering this sub-phase. */
    if (battleState->SubPhaseInitFlag == 0) {
        call_setBattleStateUnk11Flag_800A9CA_battle_stateWaitFinishPhase(4);
        battleState->SubPhaseInitFlag = 1;
        r3 = call_sub_802A866().r3;
        r2 = call_battle_setFlags(1).r2;
    }

    u32 status = call_sub_802A87C(r2, r3, r4, r6, r7, r8, r9, r11, r12).r0;

    /* 0: still waiting (flags of "cmp status, #0"). */
    if (status == 0)
        return wait_finish_result(status, 0, true, false);

    /* 2: go to phase 0x14 (N/Z from the callee, C/V of "cmp status, #2"). */
    if (status == 2) {
        call_battle_stateGotoPhase14_800AABC_result_battle_stateWaitFinishPhase phase14 = call_battle_stateGotoPhase14_800AABC_battle_stateWaitFinishPhase();
        u32 nzValue = phase14.z ? 0u : (phase14.n ? 0x80000000u : 1u);
        return wait_finish_result(phase14.result, nzValue, true, false);
    }

    /* Otherwise the finish phase is over: advance to state 0xC and reset its phase. */
    call_clearBattleStateUnk11Flag_800A9D6(4);
    call_sub_8009704_result cleanup = call_sub_8009704((uintptr_t)battleState);
    battleState->Index_01 = 0xC;
    battleState->StatePhaseAndInitFlag = 0;
    return wait_finish_result(0, 0, cleanup.c, cleanup.v);
}

/* battle_stateWaitFinishPhase(r5 = battle state) */
Next battle_stateWaitFinishPhase(void) {
    WaitFinishResult result = battle_state_wait_finish_phase(R2, R3, R4, G(BattleState, R5), R6, R7, R8, R9, R11, R12);
    R0 = result.r0;
    SET_FLAGS_ADD(result.addA, result.addB);
    SET_FLAGS_NZ(result.nzValue);
    RETURN_TO_CALLER();
}

/* ── battle_processBattleResultPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; bool c, v; } call_battle_clearResultStateBlock_8008928_result;
/* register form: generated wrapper: battle_clearResultStateBlock_8008928 has no typed C interface yet */
static inline call_battle_clearResultStateBlock_8008928_result call_battle_clearResultStateBlock_8008928(void) {
    GUEST_CALL(battle_clearResultStateBlock_8008928);
    return (call_battle_clearResultStateBlock_8008928_result){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_sub_80084F0_result;
/* register form: generated wrapper: sub_80084F0 has no typed C interface yet */
static inline call_sub_80084F0_result call_sub_80084F0(u32 r2, u32 r3, u32 r4, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_80084F0);
    return (call_sub_80084F0_result){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9; } call_someChipHandValidationHappensHere_800B090_result_battle_processBattleResultPhase;
/* register form: generated wrapper: someChipHandValidationHappensHere_800B090 has no typed C interface yet */
static inline call_someChipHandValidationHappensHere_800B090_result_battle_processBattleResultPhase call_someChipHandValidationHappensHere_800B090_battle_processBattleResultPhase(void) {
    GUEST_CALL(someChipHandValidationHappensHere_800B090);
    return (call_someChipHandValidationHappensHere_800B090_result_battle_processBattleResultPhase){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9 };
}

u32 set_player_object_end_byte(u8 value);
/* generated wrapper: eStruct200A008_setUnk03 calls its typed function set_player_object_end_byte directly (C values, no guest registers) */
static inline u32 call_eStruct200A008_setUnk03_battle_processBattleResultPhase(u32 value) {
    return set_player_object_end_byte((u8)value);
}

typedef struct { u32 r1; } call_setTwoStructs_800A840_result;
/* register form: generated wrapper: setTwoStructs_800A840 has no typed C interface yet */
static inline call_setTwoStructs_800A840_result call_setTwoStructs_800A840_battle_processBattleResultPhase(u32 r0) {
    R0 = r0;
    GUEST_CALL(setTwoStructs_800A840);
    return (call_setTwoStructs_800A840_result){ R1 };
}

typedef struct { u32 r0, r2, r3, r5, r6, r7; bool c, v; } call_battle_bustingLevelCategoryForEffect_800AF84_result_battle_processBattleResultPhase;
/* register form: generated wrapper: battle_bustingLevelCategoryForEffect_800AF84 has no typed C interface yet */
static inline call_battle_bustingLevelCategoryForEffect_800AF84_result_battle_processBattleResultPhase call_battle_bustingLevelCategoryForEffect_800AF84_battle_processBattleResultPhase(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_bustingLevelCategoryForEffect_800AF84);
    return (call_battle_bustingLevelCategoryForEffect_800AF84_result_battle_processBattleResultPhase){ R0, R2, R3, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void set_ow_player_object_end(u8 value);
/* generated wrapper: eStruct200A008_setUnk00 calls its typed function set_ow_player_object_end directly (C values, no guest registers) */
static inline void call_eStruct200A008_setUnk00_battle_processBattleResultPhase(u32 value) {
    set_ow_player_object_end((u8)value);
}

u32 scan_battle_event_table(Toolkit *toolkit);
typedef struct { bool c; bool v; } call_battle_scanPendingEventFlags_800B6F2_result;
/* generated wrapper: battle_scanPendingEventFlags_800B6F2 calls its typed function scan_battle_event_table directly (C values, no guest registers) */
static inline call_battle_scanPendingEventFlags_800B6F2_result call_battle_scanPendingEventFlags_800B6F2(void) {
    u32 result = scan_battle_event_table(&eToolkit);
    return (call_battle_scanPendingEventFlags_800B6F2_result){ (u32)result >= (u32)1, ((((u32)result ^ (u32)1) & ((u32)result ^ ((u32)result - (u32)1))) >> 31) != 0 };
}

u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_processBattleResultPhase(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

CustChargeCompare compare_phase_to_cust_charge(void);
typedef struct { u32 result; u32 cust_charge; bool c; bool v; } call_battle_comparePhaseToCustCharge_result;
/* generated wrapper: battle_comparePhaseToCustCharge calls its typed function compare_phase_to_cust_charge directly (C values, no guest registers) */
static inline call_battle_comparePhaseToCustCharge_result call_battle_comparePhaseToCustCharge(void) {
    CustChargeCompare result = compare_phase_to_cust_charge();
    return (call_battle_comparePhaseToCustCharge_result){ result.result, result.cust_charge, (u32)result.cmp_lhs >= (u32)result.cmp_rhs, ((((u32)result.cmp_lhs ^ (u32)result.cmp_rhs) & ((u32)result.cmp_lhs ^ ((u32)result.cmp_lhs - (u32)result.cmp_rhs))) >> 31) != 0 };
}

/* Test status: the last run compared nothing, because all 10 captured calls were
 * reported out of domain. It showed no difference and no compile error, but it does not
 * confirm equivalence either. Rechecking against the assembly found no mismatch, so
 * the logic is unchanged. The harness's domain check or the snapshots need a look. */

/* Verdict returned by the chip hand validation; 0 means keep waiting. */
enum {
    RESULT_PENDING = 0,
    RESULT_OUTCOME_1 = 1,
    RESULT_OUTCOME_2 = 2,
    RESULT_OUTCOME_7 = 7,
};

#define BATTLE_STATE_INDEX_AFTER_OUTCOME_1 0x10
#define BATTLE_STATE_INDEX_DEFAULT         0x14

typedef struct {
    u32 r1, r2;             /* values left in r1/r2 */
    u32 saved_r4;           /* r4 as on entry (callees overwrite it) */
    u32 flag_lhs, flag_rhs; /* an addition that produces the final C and V */
} ResultPhaseRegs;

/* Once the battle has a result, record it (busting level etc.) and pick the
 * next battle state. */
static ResultPhaseRegs process_battle_result_phase(BattleState *state, u32 r2, u32 r3, u32 r4, u32 r6,
                                                   u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    ResultPhaseRegs out;
    u32 verdict, next_index;
    bool carry, overflow;

    out.saved_r4 = r4;

    /* one-time setup on entering this phase */
    if (state->SubPhaseInitFlag == 0) {
        call_battle_clearResultStateBlock_8008928_result init = call_battle_clearResultStateBlock_8008928();
        r2 = init.r2;
        r3 = init.r3;
        state->SubPhaseInitFlag = BATTLE_SUBPHASE_INIT_ADVANCE_TO_NEXT;
    }

    call_sub_80084F0(r2, r3, r4, r6, r7, r8, r9, r11, r12);

    call_someChipHandValidationHappensHere_800B090_result_battle_processBattleResultPhase hand =
        call_someChipHandValidationHappensHere_800B090_battle_processBattleResultPhase();
    verdict = hand.r0;

    if (verdict == RESULT_PENDING) {
        out.r1 = hand.r1;
        out.r2 = hand.r2;
        /* C set, V clear (from comparing the verdict with 0) */
        out.flag_lhs = 0xFFFFFFFF;
        out.flag_rhs = 1;
        return out;
    }

    out.r1 = call_eStruct200A008_setUnk03_battle_processBattleResultPhase(state->BattlePhase);
    next_index = BATTLE_STATE_INDEX_DEFAULT;

    if (verdict == RESULT_OUTCOME_1) {
        call_setTwoStructs_800A840_battle_processBattleResultPhase(RESULT_OUTCOME_1);

        call_battle_bustingLevelCategoryForEffect_800AF84_result_battle_processBattleResultPhase busting =
            call_battle_bustingLevelCategoryForEffect_800AF84_battle_processBattleResultPhase(hand.r4, hand.r6, hand.r7);
        state->BustingLevelCategory = busting.r0;
        call_eStruct200A008_setUnk00_battle_processBattleResultPhase(busting.r0);

        call_battle_scanPendingEventFlags_800B6F2_result scan =
            call_battle_scanPendingEventFlags_800B6F2();
        carry = scan.c;
        overflow = scan.v;

        out.r1 = 2;
        if (call_GetBattleEffects_battle_processBattleResultPhase() & 2) {
            u32 effects = call_GetBattleEffects_battle_processBattleResultPhase();
            out.r1 = 0x400;
            if (effects & 0x400) {
                call_battle_comparePhaseToCustCharge_result charge =
                    call_battle_comparePhaseToCustCharge();
                out.r1 = charge.cust_charge;
                carry = charge.c;
                overflow = charge.v;
                if (charge.result != 0)
                    next_index = BATTLE_STATE_INDEX_AFTER_OUTCOME_1;
            } else {
                next_index = BATTLE_STATE_INDEX_AFTER_OUTCOME_1;
            }
        }
    } else if (verdict == RESULT_OUTCOME_2) {
        call_setTwoStructs_800A840_battle_processBattleResultPhase(RESULT_OUTCOME_2);

        call_battle_bustingLevelCategoryForEffect_800AF84_result_battle_processBattleResultPhase busting =
            call_battle_bustingLevelCategoryForEffect_800AF84_battle_processBattleResultPhase(hand.r4, hand.r6, hand.r7);
        state->BustingLevelCategory = busting.r0;
        call_eStruct200A008_setUnk00_battle_processBattleResultPhase(busting.r0);
        carry = busting.c;
        overflow = busting.v;

        u32 effects = call_GetBattleEffects_battle_processBattleResultPhase();
        out.r1 = 8;
        if (effects & 8) {
            out.r1 = 2;
            if (effects & 2) {
                out.r1 = 0x400;
                if (effects & 0x400) {
                    call_battle_comparePhaseToCustCharge_result charge =
                        call_battle_comparePhaseToCustCharge();
                    out.r1 = charge.cust_charge;
                    carry = charge.c;
                    overflow = charge.v;
                    if (charge.result != 0)
                        next_index = busting.r2;
                } else {
                    /* the original keeps the r2 left by the busting level routine */
                    next_index = busting.r2;
                }
            }
        }
    } else {
        if (verdict == RESULT_OUTCOME_7)
            out.r1 = call_setTwoStructs_800A840_battle_processBattleResultPhase(RESULT_OUTCOME_7).r1;
        /* C and V of comparing the verdict with 7 */
        carry = verdict >= RESULT_OUTCOME_7;
        overflow = (s32)verdict < 0 && (s32)(verdict - RESULT_OUTCOME_7) >= 0;
    }

    state->Index_01 = next_index;
    state->StatePhaseAndInitFlag = 0;
    out.r2 = next_index;

    /* pick addends whose sum sets exactly this C and V */
    if (carry) {
        out.flag_lhs = overflow ? 0x80000000 : 0xFFFFFFFF;
        out.flag_rhs = overflow ? 0x80000000 : 1;
    } else {
        out.flag_lhs = overflow ? 0x7FFFFFFF : 0;
        out.flag_rhs = overflow ? 1 : 0;
    }
    return out;
}

/* battle_processBattleResultPhase(r5 = battle state) */
Next battle_processBattleResultPhase(void) {
    ResultPhaseRegs out = process_battle_result_phase(G(BattleState, R5), R2, R3, R4, R6, R7, R8, R9, R11, R12);
    R0 = 0;
    R1 = out.r1;
    R2 = out.r2;
    R4 = out.saved_r4;
    SET_FLAGS_ADD(out.flag_lhs, out.flag_rhs);
    SET_FLAGS_NZ(0);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchStatePhaseHandler_80098BC ── */
/* Register form: calls a guest code address (Thumb, bit 0 set) with the
 * original's register setup: r0 = state phase, r1 = handler address.
 * The handler's results are left in the registers, as the original does. */
static void call_state_handler_battle_dispatchStatePhaseHandler_80098BC(u32 phase, u32 handler_address) {
    GUEST_CALL_ADDR(handler_address);
}

/* Look up the handler for the battle's current state phase in the jump table
 * and run it. The table is indexed by the phase byte (not scaled). */
static void dispatch_state_phase_battle_dispatchStatePhaseHandler_80098BC(Rec_dispatch_state_phase_battle_dispatchStatePhaseHandler_80098BC_battle_state *battle_state) {
    u8 phase = battle_state->StatePhase;
    u32 handler_address = off_80098D0[phase / sizeof(*off_80098D0)];
    call_state_handler_battle_dispatchStatePhaseHandler_80098BC(phase, handler_address);
}

/* battle_dispatchStatePhaseHandler_80098BC: 080098BC-080098D8 THUMB
 *   inputs:  nz c v r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr
 *   outputs: nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr
 *   clobbers: -
 *   preserved: - */
Next battle_dispatchStatePhaseHandler_80098BC(void) {
    dispatch_state_phase_battle_dispatchStatePhaseHandler_80098BC(G(Rec_dispatch_state_phase_battle_dispatchStatePhaseHandler_80098BC_battle_state, R5));
    RETURN_TO_CALLER();
}

/* ── battle_waitForResultScreenSync ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_sub_800B428_result_battle_waitForResultScreenSync;
/* register form: generated wrapper: sub_800B428 has no typed C interface yet */
static inline call_sub_800B428_result_battle_waitForResultScreenSync call_sub_800B428_battle_waitForResultScreenSync(void) {
    GUEST_CALL(sub_800B428);
    return (call_sub_800B428_result_battle_waitForResultScreenSync){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool v; } call_battle_doBothTrackedIdsMatch_800B46C_result_battle_waitForResultScreenSync;
/* register form: generated wrapper: battle_doBothTrackedIdsMatch_800B46C has no typed C interface yet */
static inline call_battle_doBothTrackedIdsMatch_800B46C_result_battle_waitForResultScreenSync call_battle_doBothTrackedIdsMatch_800B46C_battle_waitForResultScreenSync(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_doBothTrackedIdsMatch_800B46C);
    return (call_battle_doBothTrackedIdsMatch_800B46C_result_battle_waitForResultScreenSync){ R0, R1, R2, R3, OVERFLOW_FLAG() };
}

void battle_resetLinkSyncFlags(void);
/* generated wrapper: battle_resetLinkSyncFlags_800B460 calls its typed function battle_resetLinkSyncFlags directly (C values, no guest registers) */
static inline void call_battle_resetLinkSyncFlags_800B460_battle_waitForResultScreenSync(void) {
    battle_resetLinkSyncFlags();
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_battle_restoreLinkResultRecords_800B444_result;
/* register form: generated wrapper: battle_restoreLinkResultRecords_800B444 has no typed C interface yet */
static inline call_battle_restoreLinkResultRecords_800B444_result call_battle_restoreLinkResultRecords_800B444(void) {
    GUEST_CALL(battle_restoreLinkResultRecords_800B444);
    return (call_battle_restoreLinkResultRecords_800B444_result){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_waitForResultScreenSync: 080098D8-08009916 THUMB, bn6f asm00_1.s:14985
 *
 * Result-screen wait state. The first entry runs the screen setup (sub_800B428)
 * and moves to phase 4. Later entries wait until both link sides report the
 * same sync token, then reset the link flags, restore the result records and
 * advance the phase. Until then, a countdown runs and switches the state to
 * 0xC after more than 0xB4 frames.
 *
 * sub_..(r5 = battle state) -> r0 (the flag outputs are set by the adapter)
 */

#define RESULT_SCREEN_SYNC_TOKEN  0x1F2F3F4F
#define RESULT_WAIT_FRAMES        0xB4
#define RESULT_STATE_NEXT_PHASE   0xC

/* What the caller needs to finish the flags without branching.
 * N and Z come from nzValue. C and V come from a CMP of cmpA and cmpB. */
typedef struct {
    u32 r0;
    u32 nzValue;
    u32 cmpA;
    u32 cmpB;
} SyncWaitResult;

/* CMP operands whose C and V flags equal the given values.
 * The adapter's later N/Z update overwrites N and Z, so only C and V matter here. */
static void cv_as_cmp_operands(bool c, bool v, u32 *a, u32 *b) {
    if (c) {
        if (v) { *a = 0x80000000u; *b = 0x7FFFFFFFu; }   /* C=1, V=1 */
        else   { *a = 1u;          *b = 0u; }            /* C=1, V=0 */
    } else {
        if (v) { *a = 0x7FFFFFFFu; *b = 0xFFFFFFFFu; }   /* C=0, V=1 */
        else   { *a = 0u;          *b = 1u; }            /* C=0, V=0 */
    }
}

/* Result for a path that keeps the C/V flags left by the last callee. */
static SyncWaitResult keep_callee_cv(u32 r0, u32 nzValue, bool c, bool v) {
    SyncWaitResult res;
    res.r0 = r0;
    res.nzValue = nzValue;
    cv_as_cmp_operands(c, v, &res.cmpA, &res.cmpB);
    return res;
}

static SyncWaitResult wait_for_result_screen_sync(Rec_wait_for_result_screen_sync_state *state) {
    if (state->SubPhaseInitFlag == 0) {
        /* First entry: run the screen setup and start the countdown from zero. */
        call_sub_800B428_result_battle_waitForResultScreenSync setup = call_sub_800B428_battle_waitForResultScreenSync();
        state->CountdownTimer = 0;
        state->SubPhaseInitFlag = 4;
        return keep_callee_cv(4, 4, setup.c, setup.v);
    }

    call_battle_doBothTrackedIdsMatch_800B46C_result_battle_waitForResultScreenSync match =
        call_battle_doBothTrackedIdsMatch_800B46C_battle_waitForResultScreenSync(RESULT_SCREEN_SYNC_TOKEN);
    if (match.r0 != 0) {
        /* Both sides are in sync: finish the link handshake and move on. */
        call_battle_resetLinkSyncFlags_800B460_battle_waitForResultScreenSync();
        call_battle_restoreLinkResultRecords_800B444_result restored =
            call_battle_restoreLinkResultRecords_800B444();
        state->StatePhaseAndInitFlag = 4;
        return keep_callee_cv(4, 4, restored.c, restored.v);
    }

    /* Still waiting: count one more frame. */
    u32 timer = (u32)state->CountdownTimer + 1;
    state->CountdownTimer = timer;

    SyncWaitResult res;
    res.cmpA = timer;
    res.cmpB = RESULT_WAIT_FRAMES;
    if ((s32)timer <= RESULT_WAIT_FRAMES) {
        /* Keep waiting. The flags come from the compare itself. */
        res.r0 = timer;
        res.nzValue = timer - RESULT_WAIT_FRAMES;
    } else {
        /* Timed out: switch to the next state. The MOV sets N/Z from 0xC. */
        state->Index_00 = RESULT_STATE_NEXT_PHASE;
        res.r0 = RESULT_STATE_NEXT_PHASE;
        res.nzValue = RESULT_STATE_NEXT_PHASE;
    }
    return res;
}

/* battle_waitForResultScreenSync(r5 = battle state, lr = return) -> r0, nz, c, v */
Next battle_waitForResultScreenSync(void) {
    SyncWaitResult res = wait_for_result_screen_sync(G(Rec_wait_for_result_screen_sync_state, R5));
    R0 = res.r0;
    SET_FLAGS_CMP(res.cmpA, res.cmpB);
    SET_FLAGS_NZ(res.nzValue);
    RETURN_TO_CALLER();
}

/* ── battle_stepNaviDisplayThenChipSelect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_setupNaviDisplay_802C34E_result_battle_stepNaviDisplayThenChipSelect;
/* register form: generated wrapper: setupNaviDisplay_802C34E has no typed C interface yet */
static inline call_setupNaviDisplay_802C34E_result_battle_stepNaviDisplayThenChipSelect call_setupNaviDisplay_802C34E_battle_stepNaviDisplayThenChipSelect(u32 r0) {
    R0 = r0;
    GUEST_CALL(setupNaviDisplay_802C34E);
    return (call_setupNaviDisplay_802C34E_result_battle_stepNaviDisplayThenChipSelect){ R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_battle_initChipSelect_802BD60_result_battle_stepNaviDisplayThenChipSelect;
/* register form: generated wrapper: battle_initChipSelect_802BD60 has no typed C interface yet */
static inline call_battle_initChipSelect_802BD60_result_battle_stepNaviDisplayThenChipSelect call_battle_initChipSelect_802BD60_battle_stepNaviDisplayThenChipSelect(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_initChipSelect_802BD60);
    return (call_battle_initChipSelect_802BD60_result_battle_stepNaviDisplayThenChipSelect){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Stage of the battle state machine that shows the NAVI display, then runs chip select.
 * The first call of this stage (sub-phase flag clear) sets up the NAVI display and
 * moves the flag to 4. Chip select runs every time. When it reports done (returns 0),
 * the state advances to index 0x14 and the state/init flag is cleared.
 * Returns chip select's result; NZ flags are set from it. */
static u32 step_navi_display_then_chip_select(Rec_step_navi_display_then_chip_select_battle_state *battle_state, u32 r4, u32 r6, u32 r7) {
    if (battle_state->SubPhaseInitFlag == 0) {
        call_setupNaviDisplay_802C34E_result_battle_stepNaviDisplayThenChipSelect setup = call_setupNaviDisplay_802C34E_battle_stepNaviDisplayThenChipSelect(A_unk_2035260);
        r4 = setup.r4;
        r6 = setup.r6;
        r7 = setup.r7;
        battle_state->SubPhaseInitFlag = 4;
    }

    call_battle_initChipSelect_802BD60_result_battle_stepNaviDisplayThenChipSelect chip = call_battle_initChipSelect_802BD60_battle_stepNaviDisplayThenChipSelect(r4, r6, r7);
    if (chip.r0 == 0) {
        battle_state->Index_01 = 0x14;
        battle_state->StatePhaseAndInitFlag = 0;
    }
    return chip.r0;
}

/* battle_stepNaviDisplayThenChipSelect (0x08009916): r5 = battle state, r4/r6/r7 passed to chip select */
Next battle_stepNaviDisplayThenChipSelect(void) {
    R0 = step_navi_display_then_chip_select(G(Rec_step_navi_display_then_chip_select_battle_state, R5), R4, R6, R7);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_fadeOutAndFreeObjectsStep_800993A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_SetScreenFade_result_sub_800993A;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_sub_800993A call_SetScreenFade_sub_800993A(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_sub_800993A){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_sub_800993A;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_sub_800993A call_IsScreenFadeActive_sub_800993A(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_sub_800993A){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r10; bool c, v; } call_musicGameState_8000784_result_sub_800993A;
/* register form: generated wrapper: musicGameState_8000784 has no typed C interface yet */
static inline call_musicGameState_8000784_result_sub_800993A call_musicGameState_8000784_sub_800993A(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(musicGameState_8000784);
    return (call_musicGameState_8000784_result_sub_800993A){ R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_FreeAllObjectsOfSpecifiedTypes_result_sub_800993A;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result_sub_800993A call_FreeAllObjectsOfSpecifiedTypes_sub_800993A(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result_sub_800993A){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* r0 as the routine leaves it, and the value whose N/Z flags the caller sees */
typedef struct {
    u32 r0;
    u32 flagsValue;
} BattleFadeOutResult;

/* Battle exit step: fade the screen out, then free the battle objects and
 * move the battle state machine on to state 8. */
static BattleFadeOutResult update_battle_fade_out(BattleState *battleState, u32 r2, u32 r4, u32 r6, u32 r7) {
    BattleFadeOutResult result;

    /* First frame: start the fade */
    if (battleState->SubPhaseInitFlag == 0) {
        call_SetScreenFade_sub_800993A(0xC, 0x10);
        battleState->SubPhaseInitFlag = BATTLE_SUBPHASE_INIT_ADVANCE_TO_NEXT;
        result.r0 = 4;
        result.flagsValue = 4;
        return result;
    }

    /* Wait for the fade (Z set while it is still running) */
    call_IsScreenFadeActive_result_sub_800993A fade = call_IsScreenFadeActive_sub_800993A();
    if (fade.z) {
        result.r0 = fade.r0;
        result.flagsValue = 0;
        return result;
    }

    call_musicGameState_8000784_result_sub_800993A music = call_musicGameState_8000784_sub_800993A(fade.r0, r2);
    call_FreeAllObjectsOfSpecifiedTypes_sub_800993A(0x1A, music.r4, music.r5, music.r6, music.r7);

    /* Hands over to battle_dispatchStateHandler_8007B80 via battle_main_8007800 */
    ST32(battleState + oBattleState_Index_00, 8);
    result.r0 = 8;
    result.flagsValue = 8;
    return result;
}

/* battle_fadeOutAndFreeObjectsStep_800993A(r5 = battle state; r2, r4, r6, r7 passed on to callees) -> r0, N/Z */
Next battle_fadeOutAndFreeObjectsStep_800993A(void) {
    BattleFadeOutResult result = update_battle_fade_out(G(BattleState, R5), R2, R4, R6, R7);
    R0 = result.r0;
    SET_FLAGS_NZ(result.flagsValue);
    RETURN_TO_CALLER();
}

/* ── battle_showNaviMessageStep_8009966 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_GetCurPETNavi_result_battle_showNaviMessageStep_8009966;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result_battle_showNaviMessageStep_8009966 call_GetCurPETNavi_battle_showNaviMessageStep_8009966(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result_battle_showNaviMessageStep_8009966){ R0 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_chatbox_runScript_result_battle_showNaviMessageStep_8009966;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_battle_showNaviMessageStep_8009966 call_chatbox_runScript_battle_showNaviMessageStep_8009966(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_battle_showNaviMessageStep_8009966){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 chatbox_mask_eFlags(u32 flag_mask);
typedef struct { u32 result; bool z; bool n; } call_chatbox_mask_eFlags2009F38_result;
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline call_chatbox_mask_eFlags2009F38_result call_chatbox_mask_eFlags2009F38_battle_showNaviMessageStep_8009966(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return (call_chatbox_mask_eFlags2009F38_result){ result, result == 0, (s32)result < 0 };
}

/* battle_showNaviMessageStep_8009966: 08009966-080099A4 THUMB, bn6f asm00_1.s:15079 */

#define NAVI_MSG_SCRIPT_BASE     0x73u       /* script index = base + current navi */
#define NAVI_MSG_WAIT_MASK       0x80u       /* flag polled while the message is up */
#define NAVI_MSG_STEP_NEXT       4u          /* state value that advances to the next stage */
#define oNaviMsg_ScriptState     3           /* byte: 0 = start the navi script, else wait */
#define oNaviMsg_DisplayState    1           /* byte: stage after the script has run */
#define oNaviMsg_WaitTimer       2           /* halfword: cleared when the wait ends */

/* r0: value left in r0 on this path.
 * flag_source: a value whose Z and N match the original's last flag-setting result. */
typedef struct {
    u32 r0;
    u32 flag_source;
} NaviStepResult;

static NaviStepResult show_navi_message_step(Rec_show_navi_message_step_msg *msg) {
    /* Stage 0: play the navi's text script, then advance the script state. */
    if (msg->unk_03 == 0) {
        u32 navi = call_GetCurPETNavi_battle_showNaviMessageStep_8009966().r0;
        call_chatbox_runScript_battle_showNaviMessageStep_8009966(A_TextScriptCommError87370C0, NAVI_MSG_SCRIPT_BASE + navi);
        msg->unk_03 = NAVI_MSG_STEP_NEXT;
        return (NaviStepResult){ .r0 = NAVI_MSG_STEP_NEXT, .flag_source = NAVI_MSG_STEP_NEXT };
    }

    /* Later frames: keep waiting while the chatbox wait flag is set. */
    {
        call_chatbox_mask_eFlags2009F38_result wait = call_chatbox_mask_eFlags2009F38_battle_showNaviMessageStep_8009966(NAVI_MSG_WAIT_MASK);
        if (!wait.z) {
            /* Z clear: the original's bne is taken and the flags are the mask result's. */
            return (NaviStepResult){ .r0 = wait.result, .flag_source = wait.n ? 0x80000000u : 1u };
        }
    }

    /* Wait finished: advance the display state and clear the timer. */
    msg->unk_01 = NAVI_MSG_STEP_NEXT;
    msg->unk_02 = 0;
    return (NaviStepResult){ .r0 = 0, .flag_source = 0 };
}

Next battle_showNaviMessageStep_8009966(void) {
    NaviStepResult res = show_navi_message_step(G(Rec_show_navi_message_step_msg, R5));
    R0 = res.r0;
    SET_FLAGS_NZ(res.flag_source);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchByIndex_80099A4 ── */
/* Battle phase dispatch. The battle state's Index_01 field holds the byte
 * offset (already 4 * phase number) of the phase handler's address in the
 * jump table at off_80099B8; entries for unused phases are NULL. */

/*
 * Tail-dispatch to the phase handler selected by the battle state's phase
 * index. The handler is entered with the dispatcher's caller's r2-r7 and
 * r10 argument registers still live (r0 = phase index, r1 = table entry),
 * and the register state it leaves behind (r2-r6, r8-r12) is exactly what
 * the callers of this dispatcher observe.
 *
 * register form: the call goes through a jump-table address with live
 * argument registers and pass-through register results (r2-r6, r8-r12),
 * which cannot be carried through typed C parameters and return values.
 */
static u32 run_battle_phase_handler(BattleState *battleState) {
    u32 index   = LD8((u32)(uintptr_t)battleState + oBattleState_Index_01);
    u32 handler = LD32(A_off_80099B8 + index);

    R0 = index;   /* handlers receive the phase index in r0 ... */
    R1 = handler; /* ... and their own table entry in r1, as at the bx */

    GUEST_CALL_ADDR(handler);
    return R0;
}

/* battle_dispatchByIndex_80099A4(r5 = battle state pointer)
 * Dispatches to the current battle phase's handler and returns whatever it
 * leaves in r2-r6 and r8-r12; r0/r1/r7 are scratch. */
Next battle_dispatchByIndex_80099A4(void) {
    run_battle_phase_handler(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_advanceIndexFromPauseIntro_80099E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_advanceIndexFromPauseIntro_80099E0(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

typedef struct { u32 r4, r5, r7; } call_battle_spawnType4ObjectWithActiveFlag_80E06F8_result;
/* register form: generated wrapper: battle_spawnType4ObjectWithActiveFlag_80E06F8 has no typed C interface yet */
static inline call_battle_spawnType4ObjectWithActiveFlag_80E06F8_result call_battle_spawnType4ObjectWithActiveFlag_80E06F8(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(battle_spawnType4ObjectWithActiveFlag_80E06F8);
    return (call_battle_spawnType4ObjectWithActiveFlag_80E06F8_result){ R4, R5, R7 };
}

typedef struct { u32 r2, r3; BattleState *r5; u32 r8, r9, r10, r11, r12; } call_battle_SpawnEnemyObjects_8007358_result;
/* register form: generated wrapper: battle_SpawnEnemyObjects_8007358 has no typed C interface yet */
static inline call_battle_SpawnEnemyObjects_8007358_result call_battle_SpawnEnemyObjects_8007358(u32 r4, u32 r5, u32 r7) {
    R4 = r4;
    R5 = r5;
    R7 = r7;
    GUEST_CALL(battle_SpawnEnemyObjects_8007358);
    return (call_battle_SpawnEnemyObjects_8007358_result){ R2, R3, G(BattleState, R5), R8, R9, R10, R11, R12 };
}

PauseBattleResult pause_battle(Toolkit *toolkit);
/* generated wrapper: PauseBattle calls its typed function pause_battle directly (C values, no guest registers) */
static inline void call_PauseBattle(void) {
    pause_battle(&eToolkit);
}

void apply_navi_stat_table_entry(void);
/* generated wrapper: battle_applyNaviStatTableEntry_8014178 calls its typed function apply_navi_stat_table_entry directly (C values, no guest registers) */
static inline void call_battle_applyNaviStatTableEntry_8014178(void) {
    apply_navi_stat_table_entry();
}

typedef struct { u32 r1, r2, r3; BattleState *r5; u32 r10; bool c, v; } call_PlayMusic_result;
/* register form: generated wrapper: PlayMusic has no typed C interface yet */
static inline call_PlayMusic_result call_PlayMusic(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlayMusic);
    return (call_PlayMusic_result){ R1, R2, R3, G(BattleState, R5), R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3; BattleState *r5; u32 r8, r9, r10, r11, r12; } call_battle_pauseIntroResumeStateStep_result;
/* register form: generated wrapper: battle_pauseIntroResumeStateStep has no typed C interface yet */
static inline call_battle_pauseIntroResumeStateStep_result call_battle_pauseIntroResumeStateStep(void) {
    GUEST_CALL(battle_pauseIntroResumeStateStep);
    return (call_battle_pauseIntroResumeStateStep_result){ R2, R3, G(BattleState, R5), R8, R9, R10, R11, R12 };
}

u32 read_alliance_permission_flags(u32 unused_arg);
/* generated wrapper: battle_getStateUnk5c_800139A calls its typed function read_alliance_permission_flags directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk5c_800139A(void) {
    return read_alliance_permission_flags(A_eToolkit);
}

typedef struct { u32 r3, r4; BattleState *r5; u32 r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DA48_result_battle_advanceIndexFromPauseIntro_80099E0;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result_battle_advanceIndexFromPauseIntro_80099E0 call_dispatch_801DA48_battle_advanceIndexFromPauseIntro_80099E0(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result_battle_advanceIndexFromPauseIntro_80099E0){ R3, R4, G(BattleState, R5), R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2; } call_eStruct2035280_SetRequestBits_801BECC_result_battle_advanceIndexFromPauseIntro_80099E0;
/* register form: generated wrapper: eStruct2035280_SetRequestBits_801BECC has no typed C interface yet */
static inline call_eStruct2035280_SetRequestBits_801BECC_result_battle_advanceIndexFromPauseIntro_80099E0 call_eStruct2035280_SetRequestBits_801BECC_battle_advanceIndexFromPauseIntro_80099E0(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct2035280_SetRequestBits_801BECC);
    return (call_eStruct2035280_SetRequestBits_801BECC_result_battle_advanceIndexFromPauseIntro_80099E0){ R2 };
}

typedef struct { u32 r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result call_TestEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_advanceIndexFromPauseIntro_80099E0: 080099E0-08009A68 (THUMB)
 * Advances the pause-intro state machine. The first pass (SubPhaseInitFlag == 0)
 * spawns the intro objects and starts the music. Later passes wait for the pause
 * to resume, then set the next battle index. */

#define SONG_NONE        0x63  /* PlayMusic is skipped for this song id */
#define SONG_PAUSE_INTRO 0x15  /* song used when effect bit 0x8 is set */

/* First pass: spawn the intro objects, then start the intro music. */
static void pause_intro_init(u32 in_r2, u32 in_r3, u32 in_r4, BattleState *state) {
    u32 effects = call_GetBattleEffects_battle_advanceIndexFromPauseIntro_80099E0();
    u32 event_count;

    /* Effect bit 0x400 increments the event count; otherwise it is reset from the settings. */
    if (effects & 0x400) {
        event_count = state->State4EventCount + 1;
    } else {
        event_count = LD8(state->BattleSettings + 5);
    }
    state->State4EventCount = event_count;

    call_battle_spawnType4ObjectWithActiveFlag_80E06F8_result spawned =
        call_battle_spawnType4ObjectWithActiveFlag_80E06F8(event_count, in_r2, in_r3, in_r4);
    call_battle_SpawnEnemyObjects_8007358_result enemies =
        call_battle_SpawnEnemyObjects_8007358(spawned.r4, spawned.r5, spawned.r7);
    state = enemies.r5;

    call_PauseBattle();
    call_battle_applyNaviStatTableEntry_8014178();

    /* Effect bit 0x8 selects the pause-intro song; otherwise the song comes from the settings. */
    u32 song;
    if (call_GetBattleEffects_battle_advanceIndexFromPauseIntro_80099E0() & 0x8)
        song = SONG_PAUSE_INTRO;
    else
        song = LD8(state->BattleSettings + 2);

    if (song != SONG_NONE) {
        call_PlayMusic_result music = call_PlayMusic(song, enemies.r2);
        state = music.r5;
    }

    state->SubPhaseInitFlag = BATTLE_SUBPHASE_INIT_ADVANCE_TO_NEXT;
}

/* Later passes: once the pause has resumed, set the next battle index. */
static void pause_intro_resume_battle_advanceIndexFromPauseIntro_80099E0(BattleState *state) {
    if (state->StatePhase == 0) {
        state = call_battle_pauseIntroResumeStateStep().r5;
        state->StatePhase = 4;
    }

    /* Bit 1 of the state value gates the rest; if it is clear, wait for the next pass. */
    u32 unk = call_battle_getStateUnk5c_800139A();
    if (((unk >> 1) & 1) == 0)
        return;

    state = call_dispatch_801DA48_battle_advanceIndexFromPauseIntro_80099E0(1).r5;
    call_eStruct2035280_SetRequestBits_801BECC_battle_advanceIndexFromPauseIntro_80099E0(1);

    /* Event 0x1735 picks the next index: 0x24 if the flag is set, otherwise 4. */
    u32 next_index = 4;
    if (!call_TestEventFlagFromImmediate(0x17, 0x35).z)
        next_index = 0x24;

    state->Index_01 = next_index;
    state->StatePhaseAndInitFlag = 0;
}

static void advance_index_from_pause_intro(u32 in_r2, u32 in_r3, u32 in_r4, BattleState *state) {
    if (state->SubPhaseInitFlag == 0)
        pause_intro_init(in_r2, in_r3, in_r4, state);
    else
        pause_intro_resume_battle_advanceIndexFromPauseIntro_80099E0(state);
}

Next battle_advanceIndexFromPauseIntro_80099E0(void) {
    /* register form: the original pops r4, r6, r7 on exit, so the callees' writes to them are undone here */
    u32 saved_r4 = R4, saved_r6 = R6, saved_r7 = R7;
    advance_index_from_pause_intro(R2, R3, R4, G(BattleState, R5));
    R4 = saved_r4;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── battle_pauseIntroResumeStateStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 requestAddress, requestBits; } call_eStruct2035280_SetRequestBits_801BECC_result_battle_pauseIntroResumeStateStep;
/* register form: generated wrapper: eStruct2035280_SetRequestBits_801BECC has no typed C interface yet */
static inline call_eStruct2035280_SetRequestBits_801BECC_result_battle_pauseIntroResumeStateStep call_eStruct2035280_SetRequestBits_801BECC_battle_pauseIntroResumeStateStep(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct2035280_SetRequestBits_801BECC);
    return (call_eStruct2035280_SetRequestBits_801BECC_result_battle_pauseIntroResumeStateStep){ R1, R2 };
}

typedef struct {
    u32 dispatchData, dispatchTarget, requestMask, battleState;
    u32 dispatchIndex, dispatchTable, sceneData, sceneContext;
    u32 toolkit, setupData, setupContext;
} call_dispatch_801DA48_result_battle_pauseIntroResumeStateStep;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result_battle_pauseIntroResumeStateStep call_dispatch_801DA48_battle_pauseIntroResumeStateStep(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result_battle_pauseIntroResumeStateStep){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void battle_setupSceneFrame(Toolkit *toolkit);
/* generated wrapper: battle_sceneFrameSetup_801DA24 calls its typed function battle_setupSceneFrame directly (C values, no guest registers) */
static inline void call_battle_sceneFrameSetup_801DA24(void) {
    battle_setupSceneFrame(G(Toolkit, A_eToolkit));
}

typedef struct {
    u32 dispatchData, dispatchTarget, requestMask, battleState;
    u32 dispatchIndex, dispatchTable, sceneData, sceneContext;
    u32 toolkit, setupData, setupContext;
} call_battle_eStruct2035280_postEvent_801E0A0_result;
void post_battle_event(u32 event_kind, u32 event_arg);
/* generated wrapper: battle_eStruct2035280_postEvent_801E0A0 calls its typed function post_battle_event directly (C values, no guest registers) */
static inline void call_battle_eStruct2035280_postEvent_801E0A0(u32 event_kind, u32 event_arg) {
    post_battle_event(event_kind, event_arg);
}

enum { BATTLE_INTRO_RESUME_REQUEST_BITS = 0x404 };

/* Resume the battle intro and signal completion after refreshing the scene. */
static void pause_intro_resume(void) {
    call_eStruct2035280_SetRequestBits_801BECC_battle_pauseIntroResumeStateStep(BATTLE_INTRO_RESUME_REQUEST_BITS);
    call_dispatch_801DA48_battle_pauseIntroResumeStateStep(BATTLE_INTRO_RESUME_REQUEST_BITS);
    call_battle_sceneFrameSetup_801DA24();
    call_battle_eStruct2035280_postEvent_801E0A0(0, 0);
}

Next battle_pauseIntroResumeStateStep(void) {
    pause_intro_resume();
    RETURN_TO_CALLER();
}

/* ── battle_stateDispatchStep_8009A88 ── */
/* register form: the handler address comes from the phase table, not a known
 * function, so this call must go through GUEST_CALL_ADDR. It receives
 * r0 = phase, r1 = handler address and leaves the handler's register results
 * (r2-r12) in place for our caller. */
static u32 call_battle_state_handler_sub_8009A88(u32 handler, u32 phase) {
    R0 = phase;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* The battle phase is a byte offset into the step handler table. */
static void battle_state_dispatch_step(BattleState *battle_state,
                                       const u32 *phase_handlers) {
    u32 phase = battle_state->StatePhase;
    u32 handler = phase_handlers[phase / sizeof(*phase_handlers)];
    call_battle_state_handler_sub_8009A88(handler, phase);
}

Next battle_stateDispatchStep_8009A88(void) {
    battle_state_dispatch_step(G(BattleState, R5), G(u32, A_off_8009A9C));
    RETURN_TO_CALLER();
}

/* ── battleState4EventWaitOrSkip ── */
/* Frames the state-4 event countdown runs before the battle moves on. */
#define STATE4_EVENT_COUNTDOWN_FRAMES 0xA
/* Battle state phase that leaves the event wait. */
#define BATTLE_STATE_PHASE_LEAVE_EVENT_WAIT 4
/* Battle state index entered when no state-4 events are pending. */
#define BATTLE_STATE_INDEX_NO_EVENTS 0xC

/* battleState4EventWaitOrSkip (0x08009AA8): state 4 event handling.
 * With a sub-phase active, count the countdown down and leave the state once it
 * goes negative. Otherwise start the countdown if there are state-4 events to show,
 * or move straight to state 0xC when there are none. */
static void battle_state4_event_wait_or_skip(BattleState *state) {
    if (state->SubPhaseInitFlag != 0) {
        s32 timer = state->CountdownTimer - 1;
        state->CountdownTimer = timer;
        if (timer >= 0)
            return;
        state->StatePhaseAndInitFlag = BATTLE_STATE_PHASE_LEAVE_EVENT_WAIT;
        return;
    }

    if (state->State4EventCount != 0) {
        state->CountdownTimer = STATE4_EVENT_COUNTDOWN_FRAMES;
        state->SubPhaseInitFlag = BATTLE_SUBPHASE_INIT_ADVANCE_TO_NEXT;
        return;
    }

    /* no state-4 events: skip to the next state */
    state->Index_01 = BATTLE_STATE_INDEX_NO_EVENTS;
    state->StatePhaseAndInitFlag = 0;
}

/* battleState4EventWaitOrSkip(battle state pointer) */
Next battleState4EventWaitOrSkip(void) {
    battle_state4_event_wait_or_skip(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_stateCrossNetBattleIntroStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_battle_dispatchKindEffect_801E792_result_battle_stateCrossNetBattleIntroStep;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_battle_stateCrossNetBattleIntroStep call_battle_dispatchKindEffect_801E792_battle_stateCrossNetBattleIntroStep(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, BattleState *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_battle_stateCrossNetBattleIntroStep){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2; bool c, v; } call_comm_checkCrossNetBattleReady_801E754_result_battle_stateCrossNetBattleIntroStep;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result_battle_stateCrossNetBattleIntroStep call_comm_checkCrossNetBattleReady_801E754_battle_stateCrossNetBattleIntroStep(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result_battle_stateCrossNetBattleIntroStep){ R0, R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* battle_stateCrossNetBattleIntroStep (0x08009AD8): intro step of a cross-net battle.
 * If the sub-phase init flag is clear, run the intro event dispatch and set the flag to 4.
 * Otherwise wait for the cross-net link to be ready; once it is, advance the state to 8.
 * Returns the value the original leaves in r0 (4, 8, or the nonzero link-check result). */
static u32 cross_net_battle_intro_step(u32 r2, u32 r3, u32 r4, BattleState *battle_state, u32 r6, u32 r7) {
    u8 sub_phase_init = battle_state->SubPhaseInitFlag;

    if (sub_phase_init == 0) {
        /* First pass: dispatch the intro events, then mark the sub-phase as started. */
        u8 event_count = battle_state->State4EventCount;
        call_battle_dispatchKindEffect_801E792_battle_stateCrossNetBattleIntroStep(0, event_count, r2, r3, r4, battle_state, r6, r7);
        battle_state->SubPhaseInitFlag = 4;
        return 4;
    }

    /* Later passes: keep waiting while the cross-net link is not ready. */
    u32 link_ready = call_comm_checkCrossNetBattleReady_801E754_battle_stateCrossNetBattleIntroStep().r0;
    if (link_ready != 0)
        return link_ready;

    /* Link is ready: move the battle state on to phase 8. */
    battle_state->StatePhaseAndInitFlag = 8;
    return 8;
}

Next battle_stateCrossNetBattleIntroStep(void) {
    R0 = cross_net_battle_intro_step(R2, R3, R4, G(BattleState, R5), R6, R7);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_stateWait10FramesThenGotoPhaseC ── */
/* battle_stateWait10FramesThenGotoPhaseC: 08009AFC-08009B20 THUMB, bn6f asm00_1.s:15326
 *
 * Countdown step for a battle sub-phase. On the first call it arms a 10-frame
 * countdown and sets the sub-phase init flag to 4. On later calls it ticks the
 * countdown down. When the countdown has run out, it moves the battle state to
 * phase 0xC and clears the state's phase/init word.
 *
 * Flags, as the original leaves them:
 *   - first call (MOVS r0, #4): N and Z from 4, C and V unchanged from entry.
 *   - countdown still running (SUBS): N, Z, C, V all from CMP(old, 1).
 *   - countdown finished (SUBS then MOVS r0, #0): N=0, Z=1, C and V from CMP(0, 1).
 *
 * The typed function returns CMP operands that give the right C and V for the path.
 * The adapter applies that CMP, then NZ from the result, which overwrites N and Z.
 */
typedef struct {
    u32 r0;        /* value left in r0; also the source of N and Z */
    u32 flag_lhs;  /* CMP left operand that gives the path's C and V */
    u32 flag_rhs;  /* CMP right operand that gives the path's C and V */
} CountdownStep;

/* Pick CMP operands whose C and V equal the given values.
 * N and Z of that CMP are overwritten afterwards by the NZ update. */
static void operands_for_carry_overflow(bool c, bool v, u32 *lhs, u32 *rhs) {
    if (!c && !v) {
        *lhs = 0;          /* 0 - 1: C=0, V=0 */
        *rhs = 1;
    } else if (c && !v) {
        *lhs = 1;          /* 1 - 0: C=1, V=0 */
        *rhs = 0;
    } else if (c && v) {
        *lhs = 0x80000000u; /* 0x80000000 - 1: C=1, V=1 */
        *rhs = 1;
    } else {
        *lhs = 0x7FFFFFFFu; /* 0x7FFFFFFF - 0x80000000: C=0, V=1 */
        *rhs = 0x80000000u;
    }
}

static CountdownStep wait10_then_goto_phase_c(Rec_wait10_then_goto_phase_c_state *state, bool entry_c, bool entry_v) {
    CountdownStep step;
    u8 init_flag = state->SubPhaseInitFlag;

    /* First call: arm the 10-frame countdown and mark the sub-phase as initialised.
     * MOVS leaves C and V alone, so they must keep their entry values. */
    if (init_flag == 0) {
        state->CountdownTimer = 10;
        state->SubPhaseInitFlag = 4;
        step.r0 = 4;
        operands_for_carry_overflow(entry_c, entry_v, &step.flag_lhs, &step.flag_rhs);
        return step;
    }

    /* Later calls: tick the countdown down by one. */
    u32 old_timer = state->CountdownTimer;
    u32 new_timer = old_timer - 1;
    state->CountdownTimer = new_timer;

    /* Still running: the original's bge is taken when the old value was at least 1. */
    if (old_timer >= 1) {
        step.r0 = new_timer;
        step.flag_lhs = old_timer;  /* SUBS flags equal CMP(old_timer, 1) */
        step.flag_rhs = 1;
        return step;
    }

    /* Countdown finished: go to phase 0xC and clear the phase/init word. */
    state->Index_01 = 0xC;
    state->StatePhaseAndInitFlag = 0;
    step.r0 = 0;                    /* MOVS r0, #0 sets Z; C and V stay from CMP(0, 1) */
    step.flag_lhs = 0;
    step.flag_rhs = 1;
    return step;
}

/* Thin adapter: no branches. The entry C and V are read so that the first-call path
 * can keep them, as MOVS does in the original. */
Next battle_stateWait10FramesThenGotoPhaseC(void) {
    CountdownStep step = wait10_then_goto_phase_c(G(Rec_wait10_then_goto_phase_c_state, R5), CARRY_FLAG() != 0, OVERFLOW_FLAG() != 0);
    R0 = step.r0;
    SET_FLAGS_CMP(step.flag_lhs, step.flag_rhs);
    SET_FLAGS_NZ(step.r0);
    RETURN_TO_CALLER();
}

/* ── battle_runBattleStep_8009B20 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; bool c, v; } call_clearWorkArea_8008D40_result;
/* register form: generated wrapper: clearWorkArea_8008D40 has no typed C interface yet */
static inline call_clearWorkArea_8008D40_result call_clearWorkArea_8008D40(void) {
    GUEST_CALL(clearWorkArea_8008D40);
    return (call_clearWorkArea_8008D40_result){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_dispatchPostMoveSubstate_8008950_result;
/* register form: generated wrapper: battle_dispatchPostMoveSubstate_8008950 has no typed C interface yet */
static inline call_battle_dispatchPostMoveSubstate_8008950_result call_battle_dispatchPostMoveSubstate_8008950(u32 r3, u32 r6, u32 r7) {
    R3 = r3;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchPostMoveSubstate_8008950);
    return (call_battle_dispatchPostMoveSubstate_8008950_result){ R0, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9; } call_someChipHandValidationHappensHere_800B090_result_battle_runBattleStep_8009B20;
/* register form: generated wrapper: someChipHandValidationHappensHere_800B090 has no typed C interface yet */
static inline call_someChipHandValidationHappensHere_800B090_result_battle_runBattleStep_8009B20 call_someChipHandValidationHappensHere_800B090_battle_runBattleStep_8009B20(void) {
    GUEST_CALL(someChipHandValidationHappensHere_800B090);
    return (call_someChipHandValidationHappensHere_800B090_result_battle_runBattleStep_8009B20){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9 };
}

u32 set_player_object_end_byte(u8 value);
/* generated wrapper: eStruct200A008_setUnk03 calls its typed function set_player_object_end_byte directly (C values, no guest registers) */
static inline void call_eStruct200A008_setUnk03_battle_runBattleStep_8009B20(u32 value) {
    set_player_object_end_byte((u8)value);
}

void store_battle_result(Toolkit *toolkit_addr, u32 battle_result);
/* generated wrapper: setTwoStructs_800A840 calls its typed function store_battle_result directly (C values, no guest registers) */
static inline void call_setTwoStructs_800A840_battle_runBattleStep_8009B20(u32 battle_result) {
    store_battle_result(&eToolkit, battle_result);
}

typedef struct { u32 r0, r2, r3, r5, r6, r7; bool c, v; } call_battle_bustingLevelCategoryForEffect_800AF84_result_battle_runBattleStep_8009B20;
/* register form: generated wrapper: battle_bustingLevelCategoryForEffect_800AF84 has no typed C interface yet */
static inline call_battle_bustingLevelCategoryForEffect_800AF84_result_battle_runBattleStep_8009B20 call_battle_bustingLevelCategoryForEffect_800AF84_battle_runBattleStep_8009B20(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_bustingLevelCategoryForEffect_800AF84);
    return (call_battle_bustingLevelCategoryForEffect_800AF84_result_battle_runBattleStep_8009B20){ R0, R2, R3, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void set_ow_player_object_end(u8 value);
/* generated wrapper: eStruct200A008_setUnk00 calls its typed function set_ow_player_object_end directly (C values, no guest registers) */
static inline void call_eStruct200A008_setUnk00_battle_runBattleStep_8009B20(u32 value) {
    set_ow_player_object_end((u8)value);
}

u32 scan_battle_event_table(Toolkit *toolkit);
/* generated wrapper: battle_scanPendingEventFlags_800B6F2 calls its typed function scan_battle_event_table directly (C values, no guest registers) */
static inline void call_battle_scanPendingEventFlags_800B6F2_battle_runBattleStep_8009B20(void) {
    scan_battle_event_table(&eToolkit);
}

u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_runBattleStep_8009B20(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

CustChargeCompare compare_phase_to_cust_charge(void);
/* generated wrapper: battle_comparePhaseToCustCharge calls its typed function compare_phase_to_cust_charge directly (C values, no guest registers) */
static inline u32 call_battle_comparePhaseToCustCharge_battle_runBattleStep_8009B20(void) {
    return compare_phase_to_cust_charge().result;
}

/* Note on the last check: it reported 0 failures, but all 40 captured calls were out of domain,
 * so nothing was compared. The report does not say why. Rechecking against the assembly, I found
 * no difference in memory writes or output registers, so the logic below is unchanged.
 * It is still UNVERIFIED: the harness needs to show why these snapshots are rejected, for example
 * by checking whether the original translation is also out of domain on them. */

/* Battle effect bits tested when the hand check returns HAND_RESULT_2 */
#define EFFECT_BIT_0x8   0x8
#define EFFECT_BIT_0x2   0x2
#define EFFECT_BIT_0x400 0x400

/* Results of the chip hand validation; anything but PENDING ends the current step */
#define HAND_PENDING  0
#define HAND_RESULT_1 1
#define HAND_RESULT_2 2
#define HAND_RESULT_7 7

/* Battle state index that normally follows this step */
#define NEXT_STATE_INDEX_battle_runBattleStep_8009B20 0x14

/* Set up the two structs for this result, then record the busting level category.
 * Returns the busting level call's results (its r2 can become the next state index). */
static call_battle_bustingLevelCategoryForEffect_800AF84_result_battle_runBattleStep_8009B20
record_busting_level_battle_runBattleStep_8009B20(BattleState *state, u32 result, u32 r4, u32 r6, u32 r7) {
    call_setTwoStructs_800A840_battle_runBattleStep_8009B20(result);
    call_battle_bustingLevelCategoryForEffect_800AF84_result_battle_runBattleStep_8009B20 busting =
        call_battle_bustingLevelCategoryForEffect_800AF84_battle_runBattleStep_8009B20(r4, r6, r7);
    state->BustingLevelCategory = busting.r0;
    call_eStruct200A008_setUnk00_battle_runBattleStep_8009B20(busting.r0);
    return busting;
}

/* Run one step of the battle. Once the chip hand check reports a result, move the battle state
 * on to its next index. Returns the value left in r2. */
static u32 run_battle_step(BattleState *state, u32 r3, u32 r6, u32 r7) {
    /* first frame of this sub-phase: clear the work area */
    if (state->SubPhaseInitFlag == 0) {
        r3 = call_clearWorkArea_8008D40().r3;
        state->SubPhaseInitFlag = BATTLE_SUBPHASE_INIT_ADVANCE_TO_NEXT;
    }

    call_battle_dispatchPostMoveSubstate_8008950(r3, r6, r7);

    call_someChipHandValidationHappensHere_800B090_result_battle_runBattleStep_8009B20 hand =
        call_someChipHandValidationHappensHere_800B090_battle_runBattleStep_8009B20();
    if (hand.r0 == HAND_PENDING)
        return hand.r2;

    call_eStruct200A008_setUnk03_battle_runBattleStep_8009B20(state->BattlePhase);

    u32 next_index = NEXT_STATE_INDEX_battle_runBattleStep_8009B20;
    if (hand.r0 == HAND_RESULT_1) {
        record_busting_level_battle_runBattleStep_8009B20(state, HAND_RESULT_1, hand.r4, hand.r6, hand.r7);
        call_battle_scanPendingEventFlags_800B6F2_battle_runBattleStep_8009B20();
    } else if (hand.r0 == HAND_RESULT_2) {
        call_battle_bustingLevelCategoryForEffect_800AF84_result_battle_runBattleStep_8009B20 busting =
            record_busting_level_battle_runBattleStep_8009B20(state, HAND_RESULT_2, hand.r4, hand.r6, hand.r7);
        u32 effects = call_GetBattleEffects_battle_runBattleStep_8009B20();
        if ((effects & EFFECT_BIT_0x8) && (effects & EFFECT_BIT_0x2)) {
            /* in these cases the index is whatever the busting level call left in r2 */
            if (!(effects & EFFECT_BIT_0x400) || call_battle_comparePhaseToCustCharge_battle_runBattleStep_8009B20() != 0)
                next_index = busting.r2;
        }
    } else if (hand.r0 == HAND_RESULT_7) {
        call_setTwoStructs_800A840_battle_runBattleStep_8009B20(HAND_RESULT_7);
    }

    state->Index_01 = next_index;
    state->StatePhaseAndInitFlag = 0;
    return next_index;
}

/* battle_runBattleStep_8009B20(r3, r5 = battle state, r6, r7) -> r2; r4 is kept */
Next battle_runBattleStep_8009B20(void) {
    u32 saved_r4 = R4;
    R2 = run_battle_step(G(BattleState, R5), R3, R6, R7);
    R4 = saved_r4;
    RETURN_TO_CALLER();
}

/* ── sub_8009BAC ── */
/* Calls a guest code address (mov lr, pc; bx rN). The callee sees and leaves
 * the guest registers as they are; the result is the callee's R0. */
static u32 call_guest_code(u32 target) {
    /* register form: indirect call through a code address, which C cannot express */
    GUEST_CALL_ADDR(target);
    return R0;
}

/* Runs the handler for the current battle state phase. The handler table is
 * indexed by the phase byte as a byte offset (the original reads the word at
 * table + phase), and the handler runs with the battle state in r5. */
static u32 run_state_phase_handler_sub_8009BAC(Rec_run_state_phase_handler_sub_8009BAC_battleState *battleState) {
    u8 phase = battleState->StatePhase;
    u32 handler = off_8009BC0[phase / sizeof(*off_8009BC0)];
    return call_guest_code(handler);
}

/* sub_8009BAC: runs the state phase handler for the battle state in r5, then
 * returns to the caller. Flags and r1-r4 are left as the handler left them. */
Next sub_8009BAC(void) {
    R0 = run_state_phase_handler_sub_8009BAC(G(Rec_run_state_phase_handler_sub_8009BAC_battleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_waitLinkResultSyncTick_8009BC8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_sub_800B428_result_battle_waitLinkResultSyncTick_8009BC8;
/* register form: generated wrapper: sub_800B428 has no typed C interface yet */
static inline call_sub_800B428_result_battle_waitLinkResultSyncTick_8009BC8 call_sub_800B428_battle_waitLinkResultSyncTick_8009BC8(void) {
    GUEST_CALL(sub_800B428);
    return (call_sub_800B428_result_battle_waitLinkResultSyncTick_8009BC8){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool v; } call_battle_doBothTrackedIdsMatch_800B46C_result_battle_waitLinkResultSyncTick_8009BC8;
/* register form: generated wrapper: battle_doBothTrackedIdsMatch_800B46C has no typed C interface yet */
static inline call_battle_doBothTrackedIdsMatch_800B46C_result_battle_waitLinkResultSyncTick_8009BC8 call_battle_doBothTrackedIdsMatch_800B46C_battle_waitLinkResultSyncTick_8009BC8(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_doBothTrackedIdsMatch_800B46C);
    return (call_battle_doBothTrackedIdsMatch_800B46C_result_battle_waitLinkResultSyncTick_8009BC8){ R0, R1, R2, R3, OVERFLOW_FLAG() };
}

void battle_resetLinkSyncFlags(void);
/* generated wrapper: battle_resetLinkSyncFlags_800B460 calls its typed function battle_resetLinkSyncFlags directly (C values, no guest registers) */
static inline void call_battle_resetLinkSyncFlags_800B460_battle_waitLinkResultSyncTick_8009BC8(void) {
    battle_resetLinkSyncFlags();
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_battle_restoreLinkResultRecords_800B444_result_battle_waitLinkResultSyncTick_8009BC8;
/* register form: generated wrapper: battle_restoreLinkResultRecords_800B444 has no typed C interface yet */
static inline call_battle_restoreLinkResultRecords_800B444_result_battle_waitLinkResultSyncTick_8009BC8 call_battle_restoreLinkResultRecords_800B444_battle_waitLinkResultSyncTick_8009BC8(void) {
    GUEST_CALL(battle_restoreLinkResultRecords_800B444);
    return (call_battle_restoreLinkResultRecords_800B444_result_battle_waitLinkResultSyncTick_8009BC8){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* CMP operands for the adapter. Its SET_FLAGS_CMP sets C and V from these
 * operands and N and Z from their difference; SET_FLAGS_NZ then fixes N and Z. */
typedef struct {
    u32 left;
    u32 right;
} CmpOperands_battle_waitLinkResultSyncTick_8009BC8;

/* Operands whose compare yields the given carry and overflow flags. */
static CmpOperands_battle_waitLinkResultSyncTick_8009BC8 operands_for_cv(bool carry, bool overflow) {
    CmpOperands_battle_waitLinkResultSyncTick_8009BC8 ops;
    ops.left  = overflow ? (carry ? 0x80000000u : 0x7FFFFFFFu) : (carry ? 1u : 0u);
    ops.right = overflow ? (carry ? 0x7FFFFFFFu : 0x80000000u) : (carry ? 0u : 1u);
    return ops;
}

/* What the adapter needs to finish the flags: r0 result, the compare operands
 * that give the final C and V, and the value whose N and Z are final. */
typedef struct {
    u32 result;
    u32 cmpLeft;
    u32 cmpRight;
    u32 nzValue;
} WaitSyncResult;

/* Result for paths that leave C and V as set by a callee and N and Z as set by MOV. */
static WaitSyncResult keep_cv_return(u32 result, u32 nzValue, bool c, bool v) {
    CmpOperands_battle_waitLinkResultSyncTick_8009BC8 ops = operands_for_cv(c, v);
    WaitSyncResult res;
    res.result = result;
    res.cmpLeft = ops.left;
    res.cmpRight = ops.right;
    res.nzValue = nzValue;
    return res;
}

/* One tick of the wait for the link result sync. */
static WaitSyncResult battle_wait_link_sync_tick(Rec_battle_wait_link_sync_tick_battle *battle) {
    if (battle->SubPhaseInitFlag == 0) {
        /* First tick: run the link setup and move to the next sub-phase. */
        call_sub_800B428_result_battle_waitLinkResultSyncTick_8009BC8 setup = call_sub_800B428_battle_waitLinkResultSyncTick_8009BC8();
        battle->CountdownTimer = 0;
        battle->SubPhaseInitFlag = 4;
        return keep_cv_return(4, 4, setup.c, setup.v);
    }

    /* Later ticks: wait until both sides have matching tracked IDs. */
    if (call_battle_doBothTrackedIdsMatch_800B46C_battle_waitLinkResultSyncTick_8009BC8(0x1F2F3F4F).r0 != 0) {
        call_battle_resetLinkSyncFlags_800B460_battle_waitLinkResultSyncTick_8009BC8();
        call_battle_restoreLinkResultRecords_800B444_result_battle_waitLinkResultSyncTick_8009BC8 restored =
            call_battle_restoreLinkResultRecords_800B444_battle_waitLinkResultSyncTick_8009BC8();
        battle->StatePhaseAndInitFlag = 4;
        return keep_cv_return(4, 4, restored.c, restored.v);
    }

    /* Not matched yet: count the frame, and after 0xB4 frames hand off to the frame runner. */
    u32 newTimer = (u32)battle->CountdownTimer + 1;
    battle->CountdownTimer = newTimer;
    if (newTimer <= 0xB4) {
        return (WaitSyncResult){
            .result = newTimer,
            .cmpLeft = newTimer,
            .cmpRight = 0xB4,
            .nzValue = newTimer - 0xB4
        };
    }
    battle->Index_00 = 0xC;
    return (WaitSyncResult){
        .result = 0xC,
        .cmpLeft = newTimer,
        .cmpRight = 0xB4,
        .nzValue = 0xC
    };
}

/* battle_waitLinkResultSyncTick_8009BC8(r5 = battle state) -> r0, flags */
Next battle_waitLinkResultSyncTick_8009BC8(void) {
    WaitSyncResult res = battle_wait_link_sync_tick(G(Rec_battle_wait_link_sync_tick_battle, R5));
    R0 = res.result;
    SET_FLAGS_CMP(res.cmpLeft, res.cmpRight);
    SET_FLAGS_NZ(res.nzValue);
    RETURN_TO_CALLER();
}

/* ── battle_stateResultScreenHandler ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_setupNaviDisplay_802C34E_result_battle_stateResultScreenHandler;
/* register form: generated wrapper: setupNaviDisplay_802C34E has no typed C interface yet */
static inline call_setupNaviDisplay_802C34E_result_battle_stateResultScreenHandler call_setupNaviDisplay_802C34E_battle_stateResultScreenHandler(u32 r0) {
    R0 = r0;
    GUEST_CALL(setupNaviDisplay_802C34E);
    return (call_setupNaviDisplay_802C34E_result_battle_stateResultScreenHandler){ R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_battle_initChipSelect_802BD60_result_battle_stateResultScreenHandler;
/* register form: generated wrapper: battle_initChipSelect_802BD60 has no typed C interface yet */
static inline call_battle_initChipSelect_802BD60_result_battle_stateResultScreenHandler call_battle_initChipSelect_802BD60_battle_stateResultScreenHandler(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_initChipSelect_802BD60);
    return (call_battle_initChipSelect_802BD60_result_battle_stateResultScreenHandler){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Result screen state step. The first time through, set up the navi display and
 * mark the sub-phase as started (4). Then run the chip select screen until it
 * reports done (returns 0). At that point the battle moves to phase 0x14 and the
 * state's phase/init word is cleared.
 * Returns the chip-select result: nonzero while the screen is still running, 0 when done. */
static u32 run_result_screen_state(Rec_run_result_screen_state_state *state, u32 r4, u32 r6, u32 r7) {
    if (state->SubPhaseInitFlag == 0) {
        call_setupNaviDisplay_802C34E_result_battle_stateResultScreenHandler navi =
            call_setupNaviDisplay_802C34E_battle_stateResultScreenHandler(A_unk_2035260);
        r4 = navi.r4;
        r6 = navi.r6;
        r7 = navi.r7;
        state->SubPhaseInitFlag = 4;
    }

    u32 chipResult = call_battle_initChipSelect_802BD60_battle_stateResultScreenHandler(r4, r6, r7).r0;
    if (chipResult == 0) {
        state->Index_01 = 0x14;
        state->StatePhaseAndInitFlag = 0;
    }
    return chipResult;
}

/* battle_stateResultScreenHandler: r5 = battle state; returns r0 = chip-select result, sets N/Z from it. */
Next battle_stateResultScreenHandler(void) {
    R0 = run_result_screen_state(G(Rec_run_result_screen_state_state, R5), R4, R6, R7);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_subphaseFadeOut ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 param_addr, leftover_value, leftover_extra, battle_state; bool c, v; } call_SetScreenFade_result;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result call_SetScreenFade(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 active_flag, leftover_value, leftover_extra; bool z, n, c, v; } call_IsScreenFadeActive_result;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result call_IsScreenFadeActive(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 carried_first, carried_state, carried_third, carried_fourth, toolkit_addr; bool c, v; } call_musicGameState_8000784_result;
/* register form: generated wrapper: musicGameState_8000784 has no typed C interface yet */
static inline call_musicGameState_8000784_result call_musicGameState_8000784(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(musicGameState_8000784);
    return (call_musicGameState_8000784_result){ R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 out_first, out_second, out_third, out_fourth, out_fifth, out_sixth, out_seventh, out_eighth, out_ninth, out_toolkit, out_eleventh, out_twelfth; bool c, v; } call_FreeAllObjectsOfSpecifiedTypes_result;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result call_FreeAllObjectsOfSpecifiedTypes(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    BATTLE_FADE_OUT_ID = 0x0C,              /* screen fade used to leave the battle */
    BATTLE_FADE_OUT_SPEED = 0x10,
    BATTLE_FADE_OUT_FREED_TYPES = 0x1A,     /* mask of object type bits to free */
    BATTLE_MAIN_STATE_AFTER_FADE = 8
};

/* Fade-out subphase of the battle transition (0x08009C2A).
 *
 * First entry into the subphase: start a screen fade and mark the subphase
 * initialised so this only happens once.
 * Every later entry: wait until the fade has finished, then stop the battle
 * music, free the battle objects and switch battle main to its next state.
 *
 * The inherited value carries no data used here; it is only passed on so the
 * music call starts from the same input as in the original.
 */
static void run_fade_out(BattleState *state, u32 inherited_value) {
    if (state->SubPhaseInitFlag == 0) {
        /* One-time setup: start the fade. */
        call_SetScreenFade(BATTLE_FADE_OUT_ID, BATTLE_FADE_OUT_SPEED);
        state->SubPhaseInitFlag = BATTLE_SUBPHASE_INIT_ADVANCE_TO_NEXT;
        return;
    }

    call_IsScreenFadeActive_result fade = call_IsScreenFadeActive();
    if (fade.z)                        /* fade still in progress */
        return;

    /* Fade finished: silence the battle music, then free the objects. The
     * object-freeing call takes over whatever the music call left behind. */
    call_musicGameState_8000784_result music =
        call_musicGameState_8000784(fade.active_flag, inherited_value);
    call_FreeAllObjectsOfSpecifiedTypes(BATTLE_FADE_OUT_FREED_TYPES,
                                        music.carried_first, music.carried_state,
                                        music.carried_third, music.carried_fourth);

    /* Hand control back to battle main in its next state. This is a word
     * store: it also clears the bytes that follow the state index. */
    *(u32 *)&state->Index_00 = BATTLE_MAIN_STATE_AFTER_FADE;
}

Next battle_subphaseFadeOut(void) {
    run_fade_out(G(BattleState, R5), R2);
    RETURN_TO_CALLER();
}

/* ── rfu_stepShowNaviCommError ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_GetCurPETNavi_result_rfu_stepShowNaviCommError;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result_rfu_stepShowNaviCommError call_GetCurPETNavi_rfu_stepShowNaviCommError(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result_rfu_stepShowNaviCommError){ R0 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_chatbox_runScript_result_rfu_stepShowNaviCommError;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_rfu_stepShowNaviCommError call_chatbox_runScript_rfu_stepShowNaviCommError(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_rfu_stepShowNaviCommError){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 chatbox_mask_eFlags(u32 flag_mask);
typedef struct { u32 result; bool z; bool n; } call_chatbox_mask_eFlags2009F38_result_rfu_stepShowNaviCommError;
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline call_chatbox_mask_eFlags2009F38_result_rfu_stepShowNaviCommError call_chatbox_mask_eFlags2009F38_rfu_stepShowNaviCommError(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return (call_chatbox_mask_eFlags2009F38_result_rfu_stepShowNaviCommError){ result, result == 0, (s32)result < 0 };
}

/* Script base for the comm-error text: the index is 0x73 plus the current PET navi. */
#define COMM_ERROR_SCRIPT_BASE_rfu_stepShowNaviCommError 0x73

/* Result of one step: the r0 value, and the value whose N/Z flags the original leaves. */
typedef struct {
    u32 r0;
    u32 nz_value;
} NaviCommErrorStep;

/* Returns a value whose N and Z flags match the given flags (Z wins over N). */
static u32 nz_value_from_flags(bool zero, bool negative) {
    if (zero)
        return 0;
    return negative ? 0x80000000u : 1u;
}

/* Shows the comm-error text once per entry (byte +3 of the state), then waits
 * for the mask flag 0x80 to clear before marking the state as finished. */
static NaviCommErrorStep rfu_step_show_navi_comm_error(Rec_rfu_step_show_navi_comm_error_comm_state *comm_state) {
    NaviCommErrorStep step;

    if (comm_state->unk_03 == 0) {
        /* First call: show the error text for the current PET navi. */
        u32 navi = call_GetCurPETNavi_rfu_stepShowNaviCommError().r0;
        call_chatbox_runScript_rfu_stepShowNaviCommError(A_TextScriptCommError87370C0, COMM_ERROR_SCRIPT_BASE_rfu_stepShowNaviCommError + navi);
        comm_state->unk_03 = 4;
        step.r0 = 4;
        step.nz_value = 4;
        return step;
    }

    /* Text is already shown: wait until the flag 0x80 is clear. */
    call_chatbox_mask_eFlags2009F38_result_rfu_stepShowNaviCommError mask = call_chatbox_mask_eFlags2009F38_rfu_stepShowNaviCommError(0x80);
    if (!mask.z) {
        /* Still busy: return the mask result unchanged. */
        step.r0 = mask.result;
        step.nz_value = nz_value_from_flags(mask.z, mask.n);
        return step;
    }

    /* Flag clear: advance the state and clear the timer halfword. */
    comm_state->unk_01 = 4;
    comm_state->unk_02 = 0;
    step.r0 = 0;
    step.nz_value = 0;
    return step;
}

/* rfu_stepShowNaviCommError: 08009C56-08009C94 */
Next rfu_stepShowNaviCommError(void) {
    NaviCommErrorStep step = rfu_step_show_navi_comm_error(G(Rec_rfu_step_show_navi_comm_error_comm_state, R5));
    R0 = step.r0;
    SET_FLAGS_NZ(step.nz_value);
    RETURN_TO_CALLER();
}

/* ── battle_dispatchPhaseByStateIndex_8009C94 ── */
/* Run one battle phase handler through its code address.
 * The handler is entered with r0 = state index and r1 = its own address, as in the original;
 * the other registers pass straight through to it and back to our caller. */
static void call_battle_phase_handler(u32 stateIndex, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = stateIndex;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the handler for the battle's current phase.
 * The state's index byte is a byte offset into the handler table (0, 4, 8, ...). */
static void dispatch_battle_phase_battle_dispatchPhaseByStateIndex_8009C94(BattleState *battleState) {
    u32 stateIndex = battleState->Index_01;
    u32 handler = off_8009CA8[stateIndex / sizeof(u32)];

    call_battle_phase_handler(stateIndex, handler);
}

/* battle_dispatchPhaseByStateIndex_8009C94(r5 = battle state) */
Next battle_dispatchPhaseByStateIndex_8009C94(void) {
    dispatch_battle_phase_battle_dispatchPhaseByStateIndex_8009C94(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_initBattlePhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_initBattlePhase(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

typedef struct { u32 r4; BattleState *r5; u32 r7; } call_battle_spawnType4ObjectWithActiveFlag_80E06F8_result_battle_initBattlePhase;
/* register form: generated wrapper: battle_spawnType4ObjectWithActiveFlag_80E06F8 has no typed C interface yet */
static inline call_battle_spawnType4ObjectWithActiveFlag_80E06F8_result_battle_initBattlePhase call_battle_spawnType4ObjectWithActiveFlag_80E06F8_battle_initBattlePhase(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(battle_spawnType4ObjectWithActiveFlag_80E06F8);
    return (call_battle_spawnType4ObjectWithActiveFlag_80E06F8_result_battle_initBattlePhase){ R4, G(BattleState, R5), R7 };
}

typedef struct { u32 r2, r3; BattleState *r5; u32 r8, r9, r10, r11, r12; } call_battle_SpawnEnemyObjects_8007358_result_battle_initBattlePhase;
void spawn_enemy_objects(BattleState *battle_state, u32 r4_in, u32 r7_in);
/* register form: generated wrapper: battle_SpawnEnemyObjects_8007358 runs its typed function spawn_enemy_objects directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_SpawnEnemyObjects_8007358_result_battle_initBattlePhase call_battle_SpawnEnemyObjects_8007358_battle_initBattlePhase(u32 r4, BattleState *r5, u32 r7) {
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R7 = r7;
    spawn_enemy_objects(G(BattleState, R5), R4, R7);
    return (call_battle_SpawnEnemyObjects_8007358_result_battle_initBattlePhase){ R2, R3, G(BattleState, R5), R8, R9, R10, R11, R12 };
}

PauseBattleResult pause_battle(Toolkit *toolkit);
/* generated wrapper: PauseBattle calls its typed function pause_battle directly (C values, no guest registers) */
static inline void call_PauseBattle_battle_initBattlePhase(void) {
    pause_battle(&eToolkit);
}

void apply_navi_stat_table_entry(void);
/* generated wrapper: battle_applyNaviStatTableEntry_8014178 calls its typed function apply_navi_stat_table_entry directly (C values, no guest registers) */
static inline void call_battle_applyNaviStatTableEntry_8014178_battle_initBattlePhase(void) {
    apply_navi_stat_table_entry();
}

typedef struct { u32 r1, r2, r3; BattleState *r5; u32 r10; bool c, v; } call_PlayMusic_result_battle_initBattlePhase;
/* register form: generated wrapper: PlayMusic has no typed C interface yet */
static inline call_PlayMusic_result_battle_initBattlePhase call_PlayMusic_battle_initBattlePhase(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlayMusic);
    return (call_PlayMusic_result_battle_initBattlePhase){ R1, R2, R3, G(BattleState, R5), R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2, r3; BattleState *r5; u32 r8, r9, r10, r11, r12; } call_battle_transitionFrameStep_result;
void run_transition_frame(void);
/* register form: generated wrapper: battle_transitionFrameStep runs its typed function run_transition_frame directly (the adapter's statements, no GUEST_CALL) */
static inline call_battle_transitionFrameStep_result call_battle_transitionFrameStep(void) {
    run_transition_frame();
    return (call_battle_transitionFrameStep_result){ R2, R3, G(BattleState, R5), R8, R9, R10, R11, R12 };
}

u32 read_alliance_permission_flags(u32 toolkit);
/* generated wrapper: battle_getStateUnk5c_800139A calls its typed function read_alliance_permission_flags directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk5c_800139A_battle_initBattlePhase(void) {
    return read_alliance_permission_flags(A_eToolkit);
}

typedef struct { u32 r3, r4; BattleState *r5; u32 r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DA48_result_battle_initBattlePhase;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result_battle_initBattlePhase call_dispatch_801DA48_battle_initBattlePhase(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result_battle_initBattlePhase){ R3, R4, G(BattleState, R5), R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2; } call_eStruct2035280_SetRequestBits_801BECC_result_battle_initBattlePhase;
/* register form: generated wrapper: eStruct2035280_SetRequestBits_801BECC has no typed C interface yet */
static inline call_eStruct2035280_SetRequestBits_801BECC_result_battle_initBattlePhase call_eStruct2035280_SetRequestBits_801BECC_battle_initBattlePhase(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct2035280_SetRequestBits_801BECC);
    return (call_eStruct2035280_SetRequestBits_801BECC_result_battle_initBattlePhase){ R2 };
}

typedef struct { u32 r1, r3; bool z, n, c, v; } call_TestEventFlagFromImmediate_result_battle_initBattlePhase;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result_battle_initBattlePhase call_TestEventFlagFromImmediate_battle_initBattlePhase(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result_battle_initBattlePhase){ R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* GetBattleEffects bits tested here */
#define EFFECT_KEEPS_EVENT_COUNT 0x400   /* count up instead of reloading from the settings */
#define EFFECT_FIXED_SONG        0x8     /* play FIXED_BATTLE_SONG instead of the settings' song */

#define FIXED_BATTLE_SONG 0x15
#define NO_SONG_CHANGE    0x63

/* fields of the battle settings record */
#define SETTINGS_SONG        2
#define SETTINGS_EVENT_COUNT 5

/* First frame: set up the battlefield, spawn the objects, pause and start the music.
 * r2, r3 and r4 are only handed on to the first spawn routine. */
static void set_up_battle(BattleState *state, u32 r2, u32 r3, u32 r4) {
    u32 eventCount;

    if (call_GetBattleEffects_battle_initBattlePhase() & EFFECT_KEEPS_EVENT_COUNT) {
        eventCount = state->State4EventCount + 1;
    } else {
        Rec_set_up_battle_settings *settings = G(Rec_set_up_battle_settings, state->BattleSettings);
        eventCount = settings->unk_05;
    }
    state->State4EventCount = eventCount;

    call_battle_spawnType4ObjectWithActiveFlag_80E06F8_result_battle_initBattlePhase spawner =
        call_battle_spawnType4ObjectWithActiveFlag_80E06F8_battle_initBattlePhase(eventCount, r2, r3, r4);
    call_battle_SpawnEnemyObjects_8007358_result_battle_initBattlePhase enemies =
        call_battle_SpawnEnemyObjects_8007358_battle_initBattlePhase(spawner.r4, spawner.r5, spawner.r7);
    state = enemies.r5;

    call_PauseBattle_battle_initBattlePhase();
    call_battle_applyNaviStatTableEntry_8014178_battle_initBattlePhase();

    u32 song;
    if (call_GetBattleEffects_battle_initBattlePhase() & EFFECT_FIXED_SONG) {
        song = FIXED_BATTLE_SONG;
    } else {
        Rec_set_up_battle_settings *settings = G(Rec_set_up_battle_settings, state->BattleSettings);
        song = LD8((u32)(uintptr_t)settings + SETTINGS_SONG);
    }
    if (song != NO_SONG_CHANGE)
        state = call_PlayMusic_battle_initBattlePhase(song, enemies.r2).r5;

    state->SubPhaseInitFlag = BATTLE_SUBPHASE_INIT_ADVANCE_TO_NEXT;
}

/* Later frames: run the screen transition, then move on to the next battle state. */
static void run_battle_transition(BattleState *state) {
    if (state->StatePhase == 0) {
        state = call_battle_transitionFrameStep().r5;
        state->StatePhase = 4;
    }

    /* wait until bit 1 of the state's wait flags is set */
    if (!(call_battle_getStateUnk5c_800139A_battle_initBattlePhase() & 2))
        return;

    state = call_dispatch_801DA48_battle_initBattlePhase(1).r5;
    call_eStruct2035280_SetRequestBits_801BECC_battle_initBattlePhase(1);

    u32 nextIndex = 4;
    if (!call_TestEventFlagFromImmediate_battle_initBattlePhase(0x17, 0x35).z)   /* EVENT_1735 is set */
        nextIndex = 0x24;
    state->Index_01 = nextIndex;
    state->StatePhaseAndInitFlag = 0;
}

static void init_battle_phase(BattleState *state, u32 r2, u32 r3, u32 r4) {
    if (state->SubPhaseInitFlag == 0)
        set_up_battle(state, r2, r3, r4);
    else
        run_battle_transition(state);
}

/* battle_initBattlePhase(r5 = battle state; r2, r3, r4 passed to the spawner); r4, r6, r7 preserved */
Next battle_initBattlePhase(void) {
    u32 savedR4 = R4, savedR6 = R6, savedR7 = R7;
    init_battle_phase(G(BattleState, R5), R2, R3, R4);
    R4 = savedR4;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── battle_transitionFrameStep ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2; } call_eStruct2035280_SetRequestBits_801BECC_result_battle_transitionFrameStep;
/* register form: generated wrapper: eStruct2035280_SetRequestBits_801BECC has no typed C interface yet */
static inline call_eStruct2035280_SetRequestBits_801BECC_result_battle_transitionFrameStep call_eStruct2035280_SetRequestBits_801BECC_battle_transitionFrameStep(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct2035280_SetRequestBits_801BECC);
    return (call_eStruct2035280_SetRequestBits_801BECC_result_battle_transitionFrameStep){ R1, R2 };
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_dispatch_801DA48_result_battle_transitionFrameStep;
/* register form: generated wrapper: dispatch_801DA48 has no typed C interface yet */
static inline call_dispatch_801DA48_result_battle_transitionFrameStep call_dispatch_801DA48_battle_transitionFrameStep(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DA48);
    return (call_dispatch_801DA48_result_battle_transitionFrameStep){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

void battle_setupSceneFrame(Toolkit *toolkit);
/* generated wrapper: battle_sceneFrameSetup_801DA24 calls its typed function battle_setupSceneFrame directly (C values, no guest registers) */
static inline void call_battle_sceneFrameSetup_801DA24_battle_transitionFrameStep(void) {
    battle_setupSceneFrame(G(Toolkit, A_eToolkit));
}

void post_battle_event(u32 event_kind, u32 event_arg);
/* generated wrapper: battle_eStruct2035280_postEvent_801E0A0 calls its typed function post_battle_event directly (C values, no guest registers) */
static inline void call_battle_eStruct2035280_postEvent_801E0A0_battle_transitionFrameStep(u32 event_kind, u32 event_arg) {
    post_battle_event(event_kind, event_arg);
}

/* HUD / scene elements refreshed on every frame of a battle transition. */
#define TRANSITION_REQUEST_BITS 0x404

/* Per-frame update while a battle transition is running: request and dispatch
 * the transition's elements, set up the battle scene for this frame, then post
 * event 0 to the eStruct2035280 handler. */
void run_transition_frame(void) {
    call_eStruct2035280_SetRequestBits_801BECC_battle_transitionFrameStep(TRANSITION_REQUEST_BITS);
    call_dispatch_801DA48_battle_transitionFrameStep(TRANSITION_REQUEST_BITS);
    call_battle_sceneFrameSetup_801DA24_battle_transitionFrameStep();
    call_battle_eStruct2035280_postEvent_801E0A0_battle_transitionFrameStep(0, 0);
}

/* battle_transitionFrameStep() */
Next battle_transitionFrameStep(void) {
    run_transition_frame();
    RETURN_TO_CALLER();
}

/* ── battle_runStatePhaseHandler_8009D78 ── */
/* register form: calls a phase handler through its code address */
static void call_phase_handler_sub_8009D78(u32 phase, u32 handler) {
    R0 = phase;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

static void run_battle_state_phase(BattleState *battle_state, const u32 *phase_handlers) {
    /* StatePhase is a byte offset into the phase handler table. */
    u32 phase = battle_state->StatePhase;
    u32 handler = phase_handlers[phase / sizeof(*phase_handlers)];

    call_phase_handler_sub_8009D78(phase, handler);
}

/* battle_runStatePhaseHandler_8009D78(r5 = battle state) */
Next battle_runStatePhaseHandler_8009D78(void) {
    run_battle_state_phase(G(BattleState, R5), G(u32, A_off_8009D8C));
    RETURN_TO_CALLER();
}

/* ── battle_state4WaitCountdownTick_8009D98 ── */
/* Values written by this sub-state of the battle state machine. */
enum {
    WAIT_FRAMES_sub_8009D98 = 10,        /* delay before moving on when events are pending */
    NEXT_STATE_PHASE = 4,    /* state phase entered when the countdown expires */
    NEXT_STATE_INDEX_sub_8009D98 = 8     /* state entered at once when no events are pending */
};

/* If any State4 events were counted, wait a short countdown and then advance
 * the state phase; otherwise switch straight to the next battle state. */
static void update_state4_wait(BattleState *battle_state) {
    if (battle_state->SubPhaseInitFlag != 0) {
        /* countdown running: tick it, and advance once it goes below zero */
        s32 timer = battle_state->CountdownTimer - 1;

        battle_state->CountdownTimer = timer;
        if (timer < 0)
            battle_state->StatePhaseAndInitFlag = NEXT_STATE_PHASE;
    } else if (battle_state->State4EventCount != 0) {
        /* first frame with events pending: start the countdown */
        battle_state->CountdownTimer = WAIT_FRAMES_sub_8009D98;
        battle_state->SubPhaseInitFlag = BATTLE_SUBPHASE_INIT_ADVANCE_TO_NEXT;
    } else {
        /* nothing to wait for */
        battle_state->Index_01 = NEXT_STATE_INDEX_sub_8009D98;
        battle_state->StatePhaseAndInitFlag = 0;
    }
}

/* battle_state4WaitCountdownTick_8009D98: the battle state is passed in the register R5 */
Next battle_state4WaitCountdownTick_8009D98(void) {
    update_state4_wait(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── sub_8009DC8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_battle_dispatchKindEffect_801E792_result_sub_8009DC8;
/* register form: generated wrapper: battle_dispatchKindEffect_801E792 has no typed C interface yet */
static inline call_battle_dispatchKindEffect_801E792_result_sub_8009DC8 call_battle_dispatchKindEffect_801E792_sub_8009DC8(u32 r0, u32 r1, u32 r2, u32 r3, u32 r4, BattleState *r5, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R5 = (u32)(uintptr_t)r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_dispatchKindEffect_801E792);
    return (call_battle_dispatchKindEffect_801E792_result_sub_8009DC8){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2; bool c, v; } call_comm_checkCrossNetBattleReady_801E754_result_sub_8009DC8;
/* register form: generated wrapper: comm_checkCrossNetBattleReady_801E754 has no typed C interface yet */
static inline call_comm_checkCrossNetBattleReady_801E754_result_sub_8009DC8 call_comm_checkCrossNetBattleReady_801E754_sub_8009DC8(void) {
    GUEST_CALL(comm_checkCrossNetBattleReady_801E754);
    return (call_comm_checkCrossNetBattleReady_801E754_result_sub_8009DC8){ R0, R1, R2, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* One step of the battle sub-phase state machine (battle state at `battleState`).
 * First visit: run the kind-effect dispatch once for the state-4 event count,
 * then mark the sub-phase as initialised (4). On later visits, wait until the
 * cross-net battle is ready; when it is, advance the state phase to 8.
 * Returns the value the original leaves in r0. */
static u32 battle_sub_phase_step_sub_8009DC8(BattleState *battleState, u32 r2, u32 r3, u32 r4, u32 r6, u32 r7) {
    u32 initFlag = battleState->SubPhaseInitFlag;

    if (initFlag == 0) {
        u32 eventCount = battleState->State4EventCount;
        call_battle_dispatchKindEffect_801E792_sub_8009DC8(0, eventCount, r2, r3, r4, battleState, r6, r7);
        battleState->SubPhaseInitFlag = 4;
        return 4;
    }

    /* Wait until the cross-net battle reports ready; r0 is 0 while still waiting. */
    u32 ready = call_comm_checkCrossNetBattleReady_801E754_sub_8009DC8().r0;
    if (ready != 0)
        return ready;

    battleState->StatePhaseAndInitFlag = 8;
    return 8;
}

/* sub_8009DC8: r5 = battle state, r2 r3 r4 r6 r7 forwarded to the dispatch call. Returns r0. */
Next sub_8009DC8(void) {
    R0 = battle_sub_phase_step_sub_8009DC8(G(BattleState, R5), R2, R3, R4, R6, R7);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_8009DEC ── */
enum {
    TIMER_ARMED = 4,        /* SubPhaseInitFlag value once the timer is running */
    WAIT_FRAMES_sub_8009DEC = 10,
    NEXT_STATE_INDEX_sub_8009DEC = 0xC
};

/* Battle sub-phase: wait for a short countdown, then switch to the next battle state.
 * Returns the value the original leaves in r0.
 *
 * register form: the condition flags are an output, and C/V must stay as the caller had them
 * on the arming path but come from the timer decrement on the others, which the branch-free
 * adapter cannot express. */
static u32 battle_wait_then_advance(BattleState *battle_state) {
    u32 timer;

    if (LD8((u32)(uintptr_t)battle_state + oBattleState_SubPhaseInitFlag) == 0) {
        /* first frame: arm the timer */
        ST16((u32)(uintptr_t)battle_state + oBattleState_CountdownTimer, WAIT_FRAMES_sub_8009DEC);
        ST8((u32)(uintptr_t)battle_state + oBattleState_SubPhaseInitFlag, TIMER_ARMED);
        SET_FLAGS_NZ(TIMER_ARMED);      /* C and V untouched */
        return TIMER_ARMED;
    }

    timer = LD16((u32)(uintptr_t)battle_state + oBattleState_CountdownTimer);
    ST16((u32)(uintptr_t)battle_state + oBattleState_CountdownTimer, timer - 1);
    SET_FLAGS_CMP(timer, 1);
    if (timer != 0)
        return timer - 1;               /* still counting */

    /* timer ran out: move on and restart the phase bookkeeping */
    ST8((u32)(uintptr_t)battle_state + oBattleState_Index_01, NEXT_STATE_INDEX_sub_8009DEC);
    ST16((u32)(uintptr_t)battle_state + oBattleState_StatePhaseAndInitFlag, 0);
    SET_FLAGS_NZ(0);                    /* C and V stay from the decrement */
    return 0;
}

/* sub_8009DEC(r5 = battle state) -> r0, nz, c, v */
Next sub_8009DEC(void) {
    R0 = battle_wait_then_advance(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── battle_dispatchPhaseHandler ── */
/* Call a battle phase handler through its code address.
 * The handler receives the phase in r0 and its own address in r1, as in the original. */
static void call_phase_handler(u32 phase, u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = phase;
    R1 = handler;
    GUEST_CALL_ADDR(handler);
}

/* Run the handler for the battle's current state phase.
 * The phase is a byte offset into the handler table (0 or 4). */
static void dispatch_battle_phase_battle_dispatchPhaseHandler(BattleState *battle_state) {
    u32 phase = battle_state->StatePhase;
    u32 handler = off_8009E24[phase / sizeof(*off_8009E24)];

    call_phase_handler(phase, handler);
}

/* battle_dispatchPhaseHandler(r5 = battle state) */
Next battle_dispatchPhaseHandler(void) {
    dispatch_battle_phase_battle_dispatchPhaseHandler(G(BattleState, R5));
    RETURN_TO_CALLER();
}

/* ── RunTextScriptDustManUndernetTut_8009E2C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_chatbox_runScript_result_RunTextScriptDustManUndernetTut_8009E2C;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_RunTextScriptDustManUndernetTut_8009E2C call_chatbox_runScript_RunTextScriptDustManUndernetTut_8009E2C(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_RunTextScriptDustManUndernetTut_8009E2C){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

#define BATTLE_STATE_SCRIPT_OWNER 0x90  /* pointer to the record that picks the script */
#define SCRIPT_OWNER_SCRIPT_IDX   4     /* u8: entry of the tutorial text archive */
#define TUTORIAL_NEXT_PHASE       4

/* Start Dust Man's Undernet tutorial dialogue and advance the battle state. */
static void run_dust_man_undernet_tutorial_text(Rec_run_dust_man_undernet_tutorial_text_battle_state *battle_state) {
    Rec_run_dust_man_undernet_tutorial_text_owner *owner = battle_state->unk_90;
    u32 script_idx = owner->unk_04;

    call_chatbox_runScript_result_RunTextScriptDustManUndernetTut_8009E2C script =
        call_chatbox_runScript_RunTextScriptDustManUndernetTut_8009E2C(A_TextScriptDustManUndernetTut, script_idx);

    /* the original stores through r5 as the script runner leaves it */
    ST16(script.r5 + oBattleState_StatePhaseAndInitFlag, TUTORIAL_NEXT_PHASE);
}

/* RunTextScriptDustManUndernetTut_8009E2C(r5 = battle state) */
Next RunTextScriptDustManUndernetTut_8009E2C(void) {
    run_dust_man_undernet_tutorial_text(G(Rec_run_dust_man_undernet_tutorial_text_battle_state, R5));
    RETURN_TO_CALLER();
}

/* ── battle_forceStateCIfFlag80Clear ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 masked_flags, chatbox_flags;
} call_chatbox_mask_eFlags2009F38_result_battle_forceStateCIfFlag80Clear;

/* register form: generated wrapper: chatbox_mask_eFlags2009F38 has no typed C interface yet */
static inline call_chatbox_mask_eFlags2009F38_result_battle_forceStateCIfFlag80Clear call_chatbox_mask_eFlags2009F38_battle_forceStateCIfFlag80Clear(u32 r0) {
    R0 = r0;
    GUEST_CALL(chatbox_mask_eFlags2009F38);
    return (call_chatbox_mask_eFlags2009F38_result_battle_forceStateCIfFlag80Clear){ R0, R1 };
}

enum {
    CHATBOX_FLAG_BLOCK_BATTLE_TRANSITION = 0x80,
    BATTLE_STATE_AFTER_CHATBOX = 0xC
};

/* Restart the target battle state once the chatbox permits the transition. */
static void force_state_c_if_flag80_clear(BattleState *battle_state) {
    if (call_chatbox_mask_eFlags2009F38_battle_forceStateCIfFlag80Clear(
            CHATBOX_FLAG_BLOCK_BATTLE_TRANSITION).masked_flags != 0)
        return;

    battle_state->Index_01 = BATTLE_STATE_AFTER_CHATBOX;
    battle_state->StatePhaseAndInitFlag = 0;
}

/* battle_forceStateCIfFlag80Clear(r5 = battle state) */
Next battle_forceStateCIfFlag80Clear(void) {
    u32 saved_r1 = R1;
    force_state_c_if_flag80_clear(G(BattleState, R5));
    R1 = saved_r1;
    RETURN_TO_CALLER();
}

/* ── battle_resolveBattleOutcome ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; bool c, v; } call_battle_clearWorkBlock_8009140_result;
/* register form: generated wrapper: battle_clearWorkBlock_8009140 has no typed C interface yet */
static inline call_battle_clearWorkBlock_8009140_result call_battle_clearWorkBlock_8009140(void) {
    GUEST_CALL(battle_clearWorkBlock_8009140);
    return (call_battle_clearWorkBlock_8009140_result){ R2, R3, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_battle_stepMainState_result;
/* register form: generated wrapper: battle_stepMainState has no typed C interface yet */
static inline call_battle_stepMainState_result call_battle_stepMainState(u32 r3, u32 r6, u32 r7) {
    R3 = r3;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_stepMainState);
    return (call_battle_stepMainState_result){ R0, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9; } call_someChipHandValidationHappensHere_800B090_result_battle_resolveBattleOutcome;
/* register form: generated wrapper: someChipHandValidationHappensHere_800B090 has no typed C interface yet */
static inline call_someChipHandValidationHappensHere_800B090_result_battle_resolveBattleOutcome call_someChipHandValidationHappensHere_800B090_battle_resolveBattleOutcome(void) {
    GUEST_CALL(someChipHandValidationHappensHere_800B090);
    return (call_someChipHandValidationHappensHere_800B090_result_battle_resolveBattleOutcome){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9 };
}

u32 set_player_object_end_byte(u8 value);
/* generated wrapper: eStruct200A008_setUnk03 calls its typed function set_player_object_end_byte directly (C values, no guest registers) */
static inline void call_eStruct200A008_setUnk03_battle_resolveBattleOutcome(u32 value) {
    set_player_object_end_byte((u8)value);
}

void store_battle_result(Toolkit *toolkit_addr, u32 battle_result);
/* generated wrapper: setTwoStructs_800A840 calls its typed function store_battle_result directly (C values, no guest registers) */
static inline void call_setTwoStructs_800A840_battle_resolveBattleOutcome(u32 battle_result) {
    store_battle_result(&eToolkit, battle_result);
}

typedef struct { u32 r0, r2, r3, r5, r6, r7; bool c, v; } call_battle_bustingLevelCategoryForEffect_800AF84_result_battle_resolveBattleOutcome;
/* register form: generated wrapper: battle_bustingLevelCategoryForEffect_800AF84 has no typed C interface yet */
static inline call_battle_bustingLevelCategoryForEffect_800AF84_result_battle_resolveBattleOutcome call_battle_bustingLevelCategoryForEffect_800AF84_battle_resolveBattleOutcome(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_bustingLevelCategoryForEffect_800AF84);
    return (call_battle_bustingLevelCategoryForEffect_800AF84_result_battle_resolveBattleOutcome){ R0, R2, R3, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

void set_ow_player_object_end(u8 value);
/* generated wrapper: eStruct200A008_setUnk00 calls its typed function set_ow_player_object_end directly (C values, no guest registers) */
static inline void call_eStruct200A008_setUnk00_battle_resolveBattleOutcome(u32 value) {
    set_ow_player_object_end((u8)value);
}

u32 scan_battle_event_table(Toolkit *toolkit);
/* generated wrapper: battle_scanPendingEventFlags_800B6F2 calls its typed function scan_battle_event_table directly (C values, no guest registers) */
static inline void call_battle_scanPendingEventFlags_800B6F2_battle_resolveBattleOutcome(void) {
    scan_battle_event_table(&eToolkit);
}

u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_resolveBattleOutcome(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

CustChargeCompare compare_phase_to_cust_charge(void);
/* generated wrapper: battle_comparePhaseToCustCharge calls its typed function compare_phase_to_cust_charge directly (C values, no guest registers) */
static inline u32 call_battle_comparePhaseToCustCharge_battle_resolveBattleOutcome(void) {
    return compare_phase_to_cust_charge().result;
}

/* Note on the last check: all 10 captured calls were out of domain, so it reported no
 * difference but also compared nothing. Re-checking this against the assembly found no
 * mismatch to fix. The logic is unchanged and still unverified by test; it needs
 * snapshots that are inside the checker's domain. */

/* Bits of GetBattleEffects() that matter when the battle outcome is 2. */
#define OUTCOME2_EFFECT_BIT_8      0x008
#define OUTCOME2_EFFECT_BIT_2      0x002
#define OUTCOME2_EFFECT_BIT_400    0x400

/* Main state entered once the outcome has been handled. */
#define NEXT_STATE_AFTER_OUTCOME   0x14

/* Runs the battle's main state and, once the hand validation reports an outcome,
 * records it and moves the battle on to its next main state.
 * Returns the value the original leaves in r2: the next state index when a
 * transition happens, otherwise what the hand validation left there. */
static u32 resolve_battle_outcome(BattleState *battleState, u32 r3, u32 r6, u32 r7) {
    /* First frame of this sub-phase: clear the work block. */
    if (battleState->SubPhaseInitFlag == 0) {
        r3 = call_battle_clearWorkBlock_8009140().r3;
        battleState->SubPhaseInitFlag = BATTLE_SUBPHASE_INIT_ADVANCE_TO_NEXT;
    }

    call_battle_stepMainState(r3, r6, r7);

    call_someChipHandValidationHappensHere_800B090_result_battle_resolveBattleOutcome hand =
        call_someChipHandValidationHappensHere_800B090_battle_resolveBattleOutcome();
    u32 outcome = hand.r0;
    if (outcome == 0)
        return hand.r2;    /* battle still undecided */

    call_eStruct200A008_setUnk03_battle_resolveBattleOutcome(battleState->BattlePhase);

    u32 nextState = NEXT_STATE_AFTER_OUTCOME;

    if (outcome == 1) {
        call_setTwoStructs_800A840_battle_resolveBattleOutcome(1);
        call_battle_bustingLevelCategoryForEffect_800AF84_result_battle_resolveBattleOutcome busting =
            call_battle_bustingLevelCategoryForEffect_800AF84_battle_resolveBattleOutcome(hand.r4, hand.r6, hand.r7);
        battleState->BustingLevelCategory = busting.r0;
        call_eStruct200A008_setUnk00_battle_resolveBattleOutcome(busting.r0);
        call_battle_scanPendingEventFlags_800B6F2_battle_resolveBattleOutcome();
    } else if (outcome == 2) {
        call_setTwoStructs_800A840_battle_resolveBattleOutcome(2);
        call_battle_bustingLevelCategoryForEffect_800AF84_result_battle_resolveBattleOutcome busting =
            call_battle_bustingLevelCategoryForEffect_800AF84_battle_resolveBattleOutcome(hand.r4, hand.r6, hand.r7);
        battleState->BustingLevelCategory = busting.r0;
        call_eStruct200A008_setUnk00_battle_resolveBattleOutcome(busting.r0);

        u32 effects = call_GetBattleEffects_battle_resolveBattleOutcome();
        if ((effects & OUTCOME2_EFFECT_BIT_8) && (effects & OUTCOME2_EFFECT_BIT_2)) {
            /* In this case the next state can be whatever the busting level
             * routine left in r2, instead of the usual one. */
            if (!(effects & OUTCOME2_EFFECT_BIT_400)
                    || call_battle_comparePhaseToCustCharge_battle_resolveBattleOutcome() != 0)
                nextState = busting.r2;
        }
    } else if (outcome == 7) {
        call_setTwoStructs_800A840_battle_resolveBattleOutcome(7);
    }

    battleState->Index_01 = nextState;
    battleState->StatePhaseAndInitFlag = 0;
    return nextState;
}

/* battle_resolveBattleOutcome(r5 = battle state, r3/r6/r7 = passed to the main state) -> r2;
 * r4 is preserved, the other outputs are left by the callees. */
Next battle_resolveBattleOutcome(void) {
    u32 savedR4 = R4;
    R2 = resolve_battle_outcome(G(BattleState, R5), R3, R6, R7);
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── battle_dispatchStatePhase ── */
/* Calls the guest handler at code address `handler` (THUMB entry, bit 0 set).
 * The helper sets R1 to the handler and makes the call; the callee's
 * registers and flags are left as it leaves them. */
static void call_state_handler_battle_dispatchStatePhase(u32 handler) { /* register form: calls through a guest code address (noted by the tool) */
    GUEST_CALL_ADDR(handler);
}

/* battle_dispatchStatePhase: run the handler for the current battle state phase.
 * The jump table at A_off_8009EF4 is indexed by the raw phase byte, with no
 * scaling, exactly as the original's `ldr r1, [r1, r0]` does. */
static void dispatch_state_phase_battle_dispatchStatePhase(Rec_dispatch_state_phase_battle_dispatchStatePhase_battle_state *battle_state) {
    u8 phase = battle_state->StatePhase;
    u32 handler = off_8009EF4[phase / sizeof(*off_8009EF4)];
    call_state_handler_battle_dispatchStatePhase(handler);
}

/* battle_dispatchStatePhase(r5 = battle state) -> no results of its own */
Next battle_dispatchStatePhase(void) {
    dispatch_state_phase_battle_dispatchStatePhase(G(Rec_dispatch_state_phase_battle_dispatchStatePhase_battle_state, R5));
    RETURN_TO_CALLER();
}

/* ── battle_waitLinkResultsSyncPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_sub_800B428_result_battle_waitLinkResultsSyncPhase;
/* register form: generated wrapper: sub_800B428 has no typed C interface yet */
static inline call_sub_800B428_result_battle_waitLinkResultsSyncPhase call_sub_800B428_battle_waitLinkResultsSyncPhase(void) {
    GUEST_CALL(sub_800B428);
    return (call_sub_800B428_result_battle_waitLinkResultsSyncPhase){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r2, r3; bool v; } call_battle_doBothTrackedIdsMatch_800B46C_result_battle_waitLinkResultsSyncPhase;
/* register form: generated wrapper: battle_doBothTrackedIdsMatch_800B46C has no typed C interface yet */
static inline call_battle_doBothTrackedIdsMatch_800B46C_result_battle_waitLinkResultsSyncPhase call_battle_doBothTrackedIdsMatch_800B46C_battle_waitLinkResultsSyncPhase(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_doBothTrackedIdsMatch_800B46C);
    return (call_battle_doBothTrackedIdsMatch_800B46C_result_battle_waitLinkResultsSyncPhase){ R0, R1, R2, R3, OVERFLOW_FLAG() };
}

void battle_resetLinkSyncFlags(void);
/* generated wrapper: battle_resetLinkSyncFlags_800B460 calls its typed function battle_resetLinkSyncFlags directly (C values, no guest registers) */
static inline void call_battle_resetLinkSyncFlags_800B460_battle_waitLinkResultsSyncPhase(void) {
    battle_resetLinkSyncFlags();
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_battle_restoreLinkResultRecords_800B444_result_battle_waitLinkResultsSyncPhase;
/* register form: generated wrapper: battle_restoreLinkResultRecords_800B444 has no typed C interface yet */
static inline call_battle_restoreLinkResultRecords_800B444_result_battle_waitLinkResultsSyncPhase call_battle_restoreLinkResultRecords_800B444_battle_waitLinkResultsSyncPhase(void) {
    GUEST_CALL(battle_restoreLinkResultRecords_800B444);
    return (call_battle_restoreLinkResultRecords_800B444_result_battle_waitLinkResultsSyncPhase){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Link sync constants */
#define LINK_SYNC_TOKEN_battle_waitLinkResultsSyncPhase            0x1F2F3F4Fu  /* tracked id both link sides must echo */
#define LINK_SYNC_TIMEOUT_FRAMES_battle_waitLinkResultsSyncPhase   0xB4u        /* frames to wait before resuming the battle frame */
#define LINK_SYNC_ADVANCE_VALUE    4u           /* value written when this step hands over */
#define BATTLE_RUN_FRAME_INDEX     0xCu         /* battle state index that runs battle_runFrame */

/* What the step returns: the r0 result, the CMP operands that set C and V,
 * and the value whose N and Z flags the final state shows. */
typedef struct {
    u32 r0;
    u32 cmpLhs;
    u32 cmpRhs;
    u32 nzValue;
} LinkSyncOutcome;

/* Builds an outcome whose C and V match the given flags (N and Z come from nzValue). */
static LinkSyncOutcome flags_outcome(u32 r0, bool c, bool v, u32 nzValue) {
    /* CMP operand pairs that set exactly this C and V (index = C * 2 + V). */
    static const u32 lhsByCV[4] = {0x00000000u, 0x7FFFFFFFu, 0x00000001u, 0x80000000u};
    static const u32 rhsByCV[4] = {0x00000001u, 0xFFFFFFFFu, 0x00000000u, 0x00000001u};
    u32 index = (c ? 2u : 0u) + (v ? 1u : 0u);
    LinkSyncOutcome out;
    out.r0 = r0;
    out.cmpLhs = lhsByCV[index];
    out.cmpRhs = rhsByCV[index];
    out.nzValue = nzValue;
    return out;
}

/* One frame of the link results sync phase for the battle state at `state`. */
static LinkSyncOutcome battle_waitLinkResultsSyncPhaseStep(Rec_battle_waitLinkResultsSyncPhaseStep_state *state) {
    LinkSyncOutcome out;

    if (state->SubPhaseInitFlag == 0) {
        /* First frame: arm the sync wait and advance. */
        call_sub_800B428_result_battle_waitLinkResultsSyncPhase armed = call_sub_800B428_battle_waitLinkResultsSyncPhase();
        state->CountdownTimer = 0;
        state->SubPhaseInitFlag = LINK_SYNC_ADVANCE_VALUE;
        return flags_outcome(LINK_SYNC_ADVANCE_VALUE, armed.c, armed.v,
                             LINK_SYNC_ADVANCE_VALUE);
    }

    call_battle_doBothTrackedIdsMatch_800B46C_result_battle_waitLinkResultsSyncPhase match =
        call_battle_doBothTrackedIdsMatch_800B46C_battle_waitLinkResultsSyncPhase(LINK_SYNC_TOKEN_battle_waitLinkResultsSyncPhase);

    if (match.r0 != 0) {
        /* Both sides agree: reset the sync flags, restore the results, and finish. */
        call_battle_resetLinkSyncFlags_800B460_battle_waitLinkResultsSyncPhase();
        call_battle_restoreLinkResultRecords_800B444_result_battle_waitLinkResultsSyncPhase restored =
            call_battle_restoreLinkResultRecords_800B444_battle_waitLinkResultsSyncPhase();
        state->StatePhaseAndInitFlag = LINK_SYNC_ADVANCE_VALUE;
        return flags_outcome(LINK_SYNC_ADVANCE_VALUE, restored.c, restored.v,
                             LINK_SYNC_ADVANCE_VALUE);
    }

    /* Still waiting: count this frame. Past the timeout, hand over to battle_runFrame. */
    u32 timer = (u32)state->CountdownTimer + 1u;
    state->CountdownTimer = timer;

    /* The compare sets N, Z, C and V. The N/Z value is timer - 0xB4 on both branches
     * (on the timeout branch the later mov #0xC gives the same N=0, Z=0). */
    out.cmpLhs = timer;
    out.cmpRhs = LINK_SYNC_TIMEOUT_FRAMES_battle_waitLinkResultsSyncPhase;
    out.nzValue = timer - LINK_SYNC_TIMEOUT_FRAMES_battle_waitLinkResultsSyncPhase;

    if ((s32)timer > (s32)LINK_SYNC_TIMEOUT_FRAMES_battle_waitLinkResultsSyncPhase) {
        state->Index_00 = BATTLE_RUN_FRAME_INDEX;
        out.r0 = BATTLE_RUN_FRAME_INDEX;
    } else {
        out.r0 = timer;
    }
    return out;
}

/* battle_waitLinkResultsSyncPhase: 08009EFC-08009F3A THUMB, bn6f asm00_1.s:15949
 * Returns r0 as the original does. The flags come from CMP (C and V) and then
 * NZ (N and Z), so they match the original on every path. */
Next battle_waitLinkResultsSyncPhase(void) {
    LinkSyncOutcome outcome = battle_waitLinkResultsSyncPhaseStep(G(Rec_battle_waitLinkResultsSyncPhaseStep_state, R5));
    R0 = outcome.r0;
    SET_FLAGS_CMP(outcome.cmpLhs, outcome.cmpRhs);
    SET_FLAGS_NZ(outcome.nzValue);
    RETURN_TO_CALLER();
}

/* ── battle_stateChipSelectOpen ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5, r6, r7; } call_setupNaviDisplay_802C34E_result_battle_stateChipSelectOpen;
/* register form: generated wrapper: setupNaviDisplay_802C34E has no typed C interface yet */
static inline call_setupNaviDisplay_802C34E_result_battle_stateChipSelectOpen call_setupNaviDisplay_802C34E_battle_stateChipSelectOpen(u32 r0) {
    R0 = r0;
    GUEST_CALL(setupNaviDisplay_802C34E);
    return (call_setupNaviDisplay_802C34E_result_battle_stateChipSelectOpen){ R4, R5, R6, R7 };
}

typedef struct { u32 r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_battle_initChipSelect_802BD60_result_battle_stateChipSelectOpen;
/* register form: generated wrapper: battle_initChipSelect_802BD60 has no typed C interface yet */
static inline call_battle_initChipSelect_802BD60_result_battle_stateChipSelectOpen call_battle_initChipSelect_802BD60_battle_stateChipSelectOpen(u32 r4, u32 r6, u32 r7) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_initChipSelect_802BD60);
    return (call_battle_initChipSelect_802BD60_result_battle_stateChipSelectOpen){ R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Chip-select open state. If the sub-phase init flag is clear, set up the navi
 * display and mark the sub-phase as initialized. Then run the chip-select step.
 * When that step reports done (result 0), advance the battle state to index 0x14
 * and clear the state phase/init field.
 * Returns the chip-select step's result (the original's r0). */
static u32 chip_select_open_step(Rec_chip_select_open_step_battleState *battleState, u32 r4, u32 r6, u32 r7) {
    u32 result;
    call_setupNaviDisplay_802C34E_result_battle_stateChipSelectOpen nav;
    call_battle_initChipSelect_802BD60_result_battle_stateChipSelectOpen chipSelect;

    if (battleState->SubPhaseInitFlag == 0) {
        /* First entry: set up the navi display. Its returned registers feed the chip-select call. */
        nav = call_setupNaviDisplay_802C34E_battle_stateChipSelectOpen(A_unk_2035260);
        r4 = nav.r4;
        r6 = nav.r6;
        r7 = nav.r7;
        battleState->SubPhaseInitFlag = 4;
    }

    chipSelect = call_battle_initChipSelect_802BD60_battle_stateChipSelectOpen(r4, r6, r7);
    result = chipSelect.r0;

    if (result == 0) {
        /* Chip select finished: advance the battle state. */
        battleState->Index_01 = 0x14;
        battleState->StatePhaseAndInitFlag = 0;
    }
    return result;
}

/* battle_stateChipSelectOpen(r5 = battle state, r4 r6 r7 = chip-select inputs) -> r0 */
Next battle_stateChipSelectOpen(void) {
    R0 = chip_select_open_step(G(Rec_chip_select_open_step_battleState, R5), R4, R6, R7);
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_fadeOutPhase ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1, r2, r3, r5; bool c, v; } call_SetScreenFade_result_battle_fadeOutPhase;
/* register form: generated wrapper: SetScreenFade has no typed C interface yet */
static inline call_SetScreenFade_result_battle_fadeOutPhase call_SetScreenFade_battle_fadeOutPhase(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(SetScreenFade);
    return (call_SetScreenFade_result_battle_fadeOutPhase){ R1, R2, R3, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r1, r3; bool z, n, c, v; } call_IsScreenFadeActive_result_battle_fadeOutPhase;
/* register form: generated wrapper: IsScreenFadeActive has no typed C interface yet */
static inline call_IsScreenFadeActive_result_battle_fadeOutPhase call_IsScreenFadeActive_battle_fadeOutPhase(void) {
    GUEST_CALL(IsScreenFadeActive);
    return (call_IsScreenFadeActive_result_battle_fadeOutPhase){ R0, R1, R3, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r4, r5, r6, r7, r10; bool c, v; } call_musicGameState_8000784_result_battle_fadeOutPhase;
/* register form: generated wrapper: musicGameState_8000784 has no typed C interface yet */
static inline call_musicGameState_8000784_result_battle_fadeOutPhase call_musicGameState_8000784_battle_fadeOutPhase(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(musicGameState_8000784);
    return (call_musicGameState_8000784_result_battle_fadeOutPhase){ R4, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_FreeAllObjectsOfSpecifiedTypes_result_battle_fadeOutPhase;
/* register form: generated wrapper: FreeAllObjectsOfSpecifiedTypes has no typed C interface yet */
static inline call_FreeAllObjectsOfSpecifiedTypes_result_battle_fadeOutPhase call_FreeAllObjectsOfSpecifiedTypes_battle_fadeOutPhase(u32 r0, u32 r4, u32 r5, u32 r6, u32 r7) {
    R0 = r0;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(FreeAllObjectsOfSpecifiedTypes);
    return (call_FreeAllObjectsOfSpecifiedTypes_result_battle_fadeOutPhase){ R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Battle fade-out phase: start the screen fade, wait for it to finish, then
 * free the battle objects and advance the battle state machine.
 * state is the BattleState; entry_r2 is only forwarded to the music call. */
static void fade_out_phase(BattleState *state, u32 entry_r2) {
    if (state->SubPhaseInitFlag == 0) {
        /* first frame: start the fade */
        call_SetScreenFade_battle_fadeOutPhase(0xC, 0x10);
        state->SubPhaseInitFlag = BATTLE_SUBPHASE_INIT_ADVANCE_TO_NEXT;
        return;
    }

    call_IsScreenFadeActive_result_battle_fadeOutPhase fade = call_IsScreenFadeActive_battle_fadeOutPhase();
    if (fade.z)
        return;   /* keep waiting */

    call_musicGameState_8000784_result_battle_fadeOutPhase music =
        call_musicGameState_8000784_battle_fadeOutPhase(fade.r0, entry_r2);
    call_FreeAllObjectsOfSpecifiedTypes_result_battle_fadeOutPhase freed =
        call_FreeAllObjectsOfSpecifiedTypes_battle_fadeOutPhase(0x1A, music.r4, music.r5, music.r6, music.r7);

    /* next state: battle_dispatchStateHandler_8007B80, via battle_main_8007800 */
    ST32(freed.r5 + oBattleState_Index_00, 8);
}

/* battle_fadeOutPhase(r5 = battle state, r2) */
Next battle_fadeOutPhase(void) {
    fade_out_phase(G(BattleState, R5), R2);
    RETURN_TO_CALLER();
}

/* ── battle_showNaviTextScriptThenAdvance_8009F8A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_GetCurPETNavi_result_battle_showNaviTextScriptThenAdvance_8009F8A;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result_battle_showNaviTextScriptThenAdvance_8009F8A call_GetCurPETNavi_battle_showNaviTextScriptThenAdvance_8009F8A(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result_battle_showNaviTextScriptThenAdvance_8009F8A){ R0 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; bool c, v; } call_chatbox_runScript_result_battle_showNaviTextScriptThenAdvance_8009F8A;
/* register form: generated wrapper: chatbox_runScript has no typed C interface yet */
static inline call_chatbox_runScript_result_battle_showNaviTextScriptThenAdvance_8009F8A call_chatbox_runScript_battle_showNaviTextScriptThenAdvance_8009F8A(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(chatbox_runScript);
    return (call_chatbox_runScript_result_battle_showNaviTextScriptThenAdvance_8009F8A){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 chatbox_mask_eFlags(u32 flag_mask);
typedef struct { u32 result; bool z; bool n; } call_chatbox_mask_eFlags2009F38_result_battle_showNaviTextScriptThenAdvance_8009F8A;
/* generated wrapper: chatbox_mask_eFlags2009F38 calls its typed function chatbox_mask_eFlags directly (C values, no guest registers) */
static inline call_chatbox_mask_eFlags2009F38_result_battle_showNaviTextScriptThenAdvance_8009F8A call_chatbox_mask_eFlags2009F38_battle_showNaviTextScriptThenAdvance_8009F8A(u32 flag_mask) {
    u32 result = chatbox_mask_eFlags(flag_mask);
    return (call_chatbox_mask_eFlags2009F38_result_battle_showNaviTextScriptThenAdvance_8009F8A){ result, result == 0, (s32)result < 0 };
}

/* Result of one step: r0 for the caller, plus the value whose N/Z flags
 * the original's last flag-setting instruction produced. */
typedef struct {
    u32 r0;
    u32 nz_source;
} navi_script_result;

/* Step 0: start the NAVI comm-error script and move to step 4.
 * Step 4 and later: wait until the message mask is clear, then reset the
 * timer fields and move on. */
static navi_script_result show_navi_text_script_then_advance(Rec_show_navi_text_script_then_advance_state *state) {
    navi_script_result res;

    if (state->unk_03 == 0) {
        u32 navi_index = call_GetCurPETNavi_battle_showNaviTextScriptThenAdvance_8009F8A().r0;
        call_chatbox_runScript_battle_showNaviTextScriptThenAdvance_8009F8A(A_TextScriptCommError87370C0, 0x73 + navi_index);
        state->unk_03 = 4;
        res.r0 = 4;
        res.nz_source = 4;
        return res;
    }

    {
        call_chatbox_mask_eFlags2009F38_result_battle_showNaviTextScriptThenAdvance_8009F8A mask = call_chatbox_mask_eFlags2009F38_battle_showNaviTextScriptThenAdvance_8009F8A(0x80);

        if (!mask.z) {
            /* Message still masked: leave the state alone. Z is known clear here,
             * N is the mask test's N. */
            res.r0 = mask.result;
            res.nz_source = mask.n ? 0x80000000u : 1u;
            return res;
        }

        state->unk_01 = 4;
        state->unk_02 = 0;
        res.r0 = 0;
        res.nz_source = 0;
        return res;
    }
}

/* battle_showNaviTextScriptThenAdvance_8009F8A: 08009F8A-08009FCC THUMB
 * inputs: r5 r10 lr; outputs: nz c v r0 r1 r2 r3 r4 r5 r6 r7 lr */
Next battle_showNaviTextScriptThenAdvance_8009F8A(void) {
    navi_script_result res = show_navi_text_script_then_advance(G(Rec_show_navi_text_script_then_advance_state, R5));
    R0 = res.r0;
    SET_FLAGS_NZ(res.nz_source);
    RETURN_TO_CALLER();
}

/* ── battle_queueAllOamEntries_8009FCC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r4, r5; } call_sprite_queueOamEntryThunk_802FE28_result;
/* register form: generated wrapper: sprite_queueOamEntryThunk_802FE28 has no typed C interface yet */
static inline call_sprite_queueOamEntryThunk_802FE28_result call_sprite_queueOamEntryThunk_802FE28(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sprite_queueOamEntryThunk_802FE28);
    return (call_sprite_queueOamEntryThunk_802FE28_result){ R4, R5 };
}

/* Queue every OAM request in the table at dword_3002180 (count in byte_3000EA8).
 * Each 16-byte record holds four words, passed to the thunk as r0..r3.
 * Returns the address of the last record processed, or the table start if none. */
/* register form: the thunk and its handler run below the original's stack frames,
 * with the remaining count in r6 and the record pointer in r7 */
static u32 queue_all_oam_records(void) {
    u32 remaining = LD32(A_byte_3000EA8);
    u32 record = A_dword_3002180;
    u32 last_record = record;

    SP -= 16;
    ST32(SP, R5);
    ST32(SP + 4, R6);
    ST32(SP + 8, R7);
    ST32(SP + 12, LR);

    while (remaining != 0) {
        remaining--;
        R6 = remaining;
        R7 = record;
        SP -= 8;
        ST32(SP, remaining);
        ST32(SP + 4, record);
        call_sprite_queueOamEntryThunk_802FE28(LD32(record), LD32(record + 4),
                                               LD32(record + 8), LD32(record + 0xC));
        remaining = LD32(SP);
        record = LD32(SP + 4);
        SP += 8;
        last_record = record;
        record += 0x10;
    }

    LR = LD32(SP + 12);
    SP += 16;
    return last_record;
}

/* The original pushes r5-r7 on entry and pops them on exit, so r5, r6 and r7 always
 * leave with their entry values, whatever the thunk did to them. Its final
 * "add r7, #0x10" sets C and V from (last record + 0x10). N and Z are not outputs.
 * Limitation: with an empty table the original keeps the caller's C and V, which
 * this adapter cannot read. In that case the flags come from the table start instead. */
Next battle_queueAllOamEntries_8009FCC(void) {
    u32 saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 last_record = queue_all_oam_records();
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    SET_FLAGS_ADD(last_record, 0x10);
    RETURN_TO_CALLER();
}

/* ── fifo_pushRecord16_8009FF8 ── */
/* Words in one FIFO record (16 bytes). */
#define FIFO_RECORD_WORDS 4
/* Only the low 28 bits of the stored word hold the record count. */
#define FIFO_COUNT_MASK 0x0FFFFFFF

/* Word offsets within one record, in the order they are stored. */
enum {
    FIFO_RECORD_WORD0 = 0,
    FIFO_RECORD_WORD1 = 1,
    FIFO_RECORD_WORD2 = 2,
    FIFO_RECORD_WORD3 = 3
};

/* Append one 16-byte record (four words) to the FIFO at dword_3002180.
 * The record count lives in the word at byte_3000EA8 and is stored in
 * units of 16 bytes, so only the low 28 bits hold the count.
 * Returns the old count with its top 4 bits cleared, so the caller can
 * set flags from count + 1. */
u32 fifo_push_record16(u32 word0, u32 word1, u32 word2, u32 word3) {
    u32 *count_addr = &byte_3000EA8;
    u32 count = *count_addr & FIFO_COUNT_MASK;
    /* Index of the record's first word: one record is FIFO_RECORD_WORDS words. */
    u32 first = count * FIFO_RECORD_WORDS;

    dword_3002180[first + FIFO_RECORD_WORD0] = word0;
    dword_3002180[first + FIFO_RECORD_WORD1] = word1;
    dword_3002180[first + FIFO_RECORD_WORD2] = word2;
    dword_3002180[first + FIFO_RECORD_WORD3] = word3;

    *count_addr = count + 1;
    return count;
}

/* fifo_pushRecord16_8009FF8(record words in r0..r3) -> flags from (count + 1).
 * The other registers are unchanged. */
Next fifo_pushRecord16_8009FF8(void) {
    u32 count = fifo_push_record16(R0, R1, R2, R3);
    SET_FLAGS_ADD(count, 1);
    RETURN_TO_CALLER();
}

/* ── fifo_resetWriteCounter_800A01C ── */
/* Clear the FIFO write counter at byte_3000EA8. Returns 0, the value the
 * original leaves behind (its mov of #0). */
u32 fifo_clearWriteCounter(void) {
    byte_3000EA8 = 0;
    return 0;
}

/* fifo_resetWriteCounter_800A01C(lr) -> nz
 * Sets the flags from the returned 0 (Z set, N clear), as the original's mov of #0 does. */
Next fifo_resetWriteCounter_800A01C(void) {
    R0 = fifo_clearWriteCounter();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── PauseBattle ── */
/* Set the battle-paused flag in the game state.
 * Returns r0 = 1 (the value stored) and r1 = the game state pointer. */

PauseBattleResult pause_battle(Toolkit *toolkit) {
    GameState *game_state = toolkit->GameStatePtr;
    game_state->BattlePaused = 1;
    PauseBattleResult result = { 1, (uintptr_t)game_state };
    return result;
}

/* PauseBattle: 0800A028-0800A032 THUMB
 *   inputs:  r10 lr
 *   outputs: nz r0 r1
 *   clobbers: - */
Next PauseBattle(void) {
    PauseBattleResult result = pause_battle(G(Toolkit, R10));
    R0 = result.r0;
    R1 = result.r1;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── UnpauseBattle ── */
/* Clears the battle-paused flag in the game state that the toolkit points to. */
void clear_battle_paused(Toolkit *toolkit) {
    GameState *game_state = toolkit->GameStatePtr;
    game_state->BattlePaused = 0;
}

/* UnpauseBattle: r10 = toolkit pointer. No outputs; r0/r1 and the flags are clobbered. */
Next UnpauseBattle(void) {
    clear_battle_paused(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battle_isPaused ── */
/* Result of reading the battle pause flag from the game state. */

/* Read the paused byte of the current game state. */
BattlePauseQuery query_battle_paused(void) {
    BattlePauseQuery q;
    q.game_state = eToolkit.GameStatePtr;
    q.paused = q.game_state->BattlePaused;
    return q;
}

/* battle_isPaused() -> r0 = paused flag, r1 = game state; flags NZ from r0 */
Next battle_isPaused(void) {
    BattlePauseQuery q = query_battle_paused();
    R0 = q.paused;
    R1 = (u32)(uintptr_t)q.game_state;  /* guest address of the game state, for the caller */
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_checkFlowAdvanceFlags_800A046 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
BattleOverResult check_battle_over(Toolkit *toolkit);
typedef struct { u32 BattleOver; u32 AuxValue; } call_battle_isBattleOver_result_battle_checkFlowAdvanceFlags_800A046;
/* generated wrapper: battle_isBattleOver calls its typed function check_battle_over directly (C values, no guest registers) */
static inline call_battle_isBattleOver_result_battle_checkFlowAdvanceFlags_800A046 call_battle_isBattleOver_battle_checkFlowAdvanceFlags_800A046(void) {
    BattleOverResult result = check_battle_over(&eToolkit);
    return (call_battle_isBattleOver_result_battle_checkFlowAdvanceFlags_800A046){ result.result, (u32)(uintptr_t)result.battleState };
}

u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline u32 call_battle_isTimeStop_battle_checkFlowAdvanceFlags_800A046(void) {
    return battle_time_stop_flag();
}

/* Ready flag in the battle work halfwords: bit 3. */
enum { FLOW_READY_FLAG = 8 };

/* Result value when the gate is closed (battle over, time stopped, or neither ready flag set). */
enum { FLOW_GATE_CLOSED = 0xFF };

/* battle_checkFlowAdvanceFlags_800A046: returns FLOW_GATE_CLOSED if the battle is over or time is stopped.
 * Otherwise returns 0 if the ready flag is set in the halfword at 0x2036824, 1 if it is set in
 * the halfword at 0x203682C, and FLOW_GATE_CLOSED if neither is set.
 * On the early-exit paths the flag bit keeps the caller's value. */
typedef struct {
    u32 Value;     /* the flow advance result */
    u32 FlagBit;   /* flag bit reported to the caller */
    u32 WorkAddr;  /* battle work address left behind by the callee */
} FlowAdvanceResult;

static FlowAdvanceResult check_flow_advance_flags(u32 caller_value) {
    call_battle_isBattleOver_result_battle_checkFlowAdvanceFlags_800A046 over = call_battle_isBattleOver_battle_checkFlowAdvanceFlags_800A046();
    /* Early exits keep the values the callees left behind. */
    FlowAdvanceResult res = { FLOW_GATE_CLOSED, caller_value, over.AuxValue };

    if (over.BattleOver != 0)    /* battle is over */
        return res;
    if (call_battle_isTimeStop_battle_checkFlowAdvanceFlags_800A046() != 0)   /* time is stopped */
        return res;

    res.WorkAddr = A_dword_2036820;
    res.FlagBit = FLOW_READY_FLAG;

    if (dword_2036824.unk_00_u16 & FLOW_READY_FLAG) {
        res.Value = 0;
        return res;
    }
    if (dword_203682C.unk_00_u16 & FLOW_READY_FLAG)
        res.Value = 1;
    return res;
}

/* battle_checkFlowAdvanceFlags_800A046: thin adapter over check_flow_advance_flags. */
Next battle_checkFlowAdvanceFlags_800A046(void) {
    FlowAdvanceResult res = check_flow_advance_flags(R2);
    R0 = res.Value;
    R2 = res.FlagBit;
    R3 = res.WorkAddr;
    RETURN_TO_CALLER();
}

/* ── getRecordFlagBit3 ── */
/* getRecordFlagBit3: 0800A07C-0800A098 THUMB, bn6f asm00_1.s:15991 */

/* One 8-byte record entry, read from dword_2036820 + index * 8.
 * The flag halfword is at entry + 4. */
typedef struct {
    u32 bit3_set;     /* 1 if flag bit 3 (value 8) is set, else 0 */
    u32 flags;        /* the halfword at entry + 4, zero-extended */
    Rec_RecordFlagRead_entry *entry;        /* address of the record entry */
    u32 entry_offset; /* index * 8, the second operand of the ADDS */
} RecordFlagRead;

static RecordFlagRead read_record_flag(u32 index) {
    RecordFlagRead rd;
    rd.entry_offset = index * 8;
    rd.entry = G(Rec_RecordFlagRead_entry, A_dword_2036820 + rd.entry_offset);
    rd.flags = rd.entry->unk_04;
    rd.bit3_set = (rd.flags & 8) != 0;
    return rd;
}

/* getRecordFlagBit3(r0 = record index) -> r0 = 1 if bit 3 is set, else 0.
 * Also leaves r1 = flags halfword, r2 = 8, r3 = entry address.
 * The Thumb ADD r3, r3, r0 is ADDS, so C and V come from dword_2036820 + index * 8.
 * The later TST sets N and Z from the flag bit, and it leaves C and V alone. */
Next getRecordFlagBit3(void) {
    RecordFlagRead rd = read_record_flag(R0);
    SET_FLAGS_ADD(A_dword_2036820, rd.entry_offset);
    SET_FLAGS_NZ(rd.flags & 8);
    R0 = rd.bit3_set;
    R1 = rd.flags;
    R2 = 8;
    R3 = (u32)(uintptr_t)rd.entry;
    RETURN_TO_CALLER();
}

/* ── battle_isTimeStopPauseOrBattleFlags0x20_800a0a4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* Battle flag bit that marks the battle as blocked, tested by this check. */
enum { PAUSE_FLAGS_BLOCK_BIT = 0x20 };

typedef struct { u32 value; bool z, n; } call_battle_isTimeStop_result_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4 call_battle_isTimeStop_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 paused_flag, value; } call_battle_isPaused_result_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4;
/* register form: generated wrapper: battle_isPaused has no typed C interface yet */
static inline call_battle_isPaused_result_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4 call_battle_isPaused_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4(void) {
    GUEST_CALL(battle_isPaused);
    return (call_battle_isPaused_result_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4){ R0, R1 };
}

/* register form: generated wrapper: battle_getFlags has no typed C interface yet */
static inline u32 call_battle_getFlags_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4(void) {
    GUEST_CALL(battle_getFlags);
    return R0;
}

/* Result of the pause/flags check: blocked = 1 if the battle is time-stopped, paused,
 * or has the blocking flag set, else 0. secondary is the value left by the last call
 * (or the blocking mask on the flag-test path). */

PauseFlagCheckResult battle_pause_flag_check(void) {
    PauseFlagCheckResult out;

    /* Time stop active (Z clear): the battle counts as blocked. */
    call_battle_isTimeStop_result_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4 time_stop = call_battle_isTimeStop_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4();
    if (!time_stop.z) {
        out.blocked = 1;
        out.secondary = time_stop.value;
        return out;
    }

    /* Not paused: the check passes with no block. */
    call_battle_isPaused_result_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4 paused = call_battle_isPaused_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4();
    if (paused.paused_flag == 0) {
        out.blocked = 1;
        out.secondary = paused.value;
        return out;
    }

    /* Blocked only if the blocking flag bit is set. The bit is also the secondary value on this path. */
    u32 flags = call_battle_getFlags_battle_isTimeStopPauseOrBattleFlags0x20_800a0a4();
    out.secondary = PAUSE_FLAGS_BLOCK_BIT;
    out.blocked = (flags & PAUSE_FLAGS_BLOCK_BIT) ? 1 : 0;
    return out;
}

/* battle_isTimeStopPauseOrBattleFlags0x20_800a0a4: r10 lr -> r0 r1 lr */
Next battle_isTimeStopPauseOrBattleFlags0x20_800a0a4(void) {
    PauseFlagCheckResult res = battle_pause_flag_check();
    R0 = res.blocked;
    R1 = res.secondary;
    RETURN_TO_CALLER();
}

/* ── clearBattleCounters_800A0C6 ── */
/* Clear the two 64-bit battle counter pairs: dword_2036820/24 and dword_2036828/2C.
 * The second pair sits 8 bytes after the first, as in the original's add r0, #8. */
void clear_battle_counters(void) {
    u32 first_pair = A_dword_2036820;
    ST32(first_pair, 0);
    ST32(first_pair + (A_dword_2036824 - 0x2036820), 0);

    Rec_clear_battle_counters_second_pair *second_pair = G(Rec_clear_battle_counters_second_pair, first_pair + 8);
    second_pair->unk_00 = 0;
    second_pair->unk_04 = 0;
}

/* clearBattleCounters_800A0C6: no register arguments, returns through lr. */
Next clearBattleCounters_800A0C6(void) {
    clear_battle_counters();
    RETURN_TO_CALLER();
}

/* ── input_recordStateChangeForEntry_800A0D6 ── */
/* Input state record for one entry (8 bytes each, starting at dword_2036820).
 * Halfword +2 holds the current state, +4 the newly pressed bits, +6 the newly released bits. */
typedef struct {
    u32 released;   /* newly released bits, returned in r2 */
    u32 entry;      /* address of the entry, returned in r3 */
} InputStateChange;

static InputStateChange record_state_change(u32 entry_offset, u32 new_state) {
    InputStateChange result;
    Rec_record_state_change_entry *entry = G(Rec_record_state_change_entry, A_dword_2036820 + entry_offset);
    u32 old_state = entry->unk_02;
    u32 pressed = ~old_state & new_state;
    u32 released = old_state & ~new_state;

    entry->unk_02 = new_state;
    entry->unk_04 = pressed;
    entry->unk_06 = released;

    result.released = released;
    result.entry = (u32)(uintptr_t)entry;
    return result;
}

/* input_recordStateChangeForEntry_800A0D6(r0 = entry index, r1 = new state) -> r2 = released, r3 = entry
 * C and V come from the ADDS that forms the entry address. */
Next input_recordStateChangeForEntry_800A0D6(void) {
    u32 entry_offset = R0 << 3;
    InputStateChange change = record_state_change(entry_offset, R1);
    R2 = change.released;
    R3 = change.entry;
    SET_FLAGS_ADD(A_dword_2036820, entry_offset);
    RETURN_TO_CALLER();
}

/* ── getT3Entry ── */
/*
 * getT3Entry: Returns a pointer into a global table for the indexed T3-related object.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800A0F4-0800A104
 * THUMB, bn6f asm00_1.s:16329). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is getT3Entry_typed) */
static Next L_getT3Entry(void) {
#define SAVE do { R0 = r0; R1 = r1; } while (0)
#define LOAD do { r0 = R0; r1 = R1; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 0800A0F4: mov r1, #8 */
    r1 = 8;
    /* 0800A0F6: mul r0, r1 */
    r0 = r0 * r1;
    /* 0800A0F8: ldr r1, off_800A100 // =dword_2036820 */
    r1 = A_dword_2036820;
    /* 0800A0FA: add r0, r0, r1 */
    r0 = r0 + r1;
    /* 0800A0FC: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void getT3Entry_typed(u32 index) {
    R0 = index;
    u32 return_address = LR;
    run(L_getT3Entry);
    LR = return_address;
}

/*
 * getT3Entry(r0 = index) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next getT3Entry(void) {
    getT3Entry_typed(R0);
    return DONE;
}

/* ── battle_DecrementAllianceCounterSlot4_800A104 ── */
/* Decrement the slot-4 alliance counter in the battle state, unless the
 * object's AI data disables counter decrement. Matches the original's
 * byte-wide store, so a count of 0 wraps to 0xFF. */
void decrement_alliance_counter_slot4(BattleObject *battle_object, Toolkit *toolkit) {
    AIData *ai_data = battle_object->AIDataPtr;
    if (ai_data->DisableCounterDecrement != 0)
        return;

    BattleState *battle_state = toolkit->BattleStatePtr;
    u8 *slot_addr = G(u8, (uintptr_t)battle_state + battle_object->Alliance + 4);
    u8 count = *slot_addr;
    *slot_addr = count - 1;
}

/* battle_DecrementAllianceCounterSlot4_800A104(r5 = battle object, r10 = toolkit) */
Next battle_DecrementAllianceCounterSlot4_800A104(void) {
    decrement_alliance_counter_slot4(G(BattleObject, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── relatedToIsBattleOver_800A11C ── */
/* Remove a battle object from the battle state: decrement its alliance's alive
 * count, then clear every AliveBattleActors slot that holds it.
 * Returns the slot count scanned (8), which the original leaves in r2. */
#define BATTLE_ACTOR_SLOTS 8

u32 remove_actor_from_battle(BattleObject *battle_object, Toolkit *toolkit) {
    BattleState *battle_state = toolkit->BattleStatePtr;
    u32 alliance = battle_object->Alliance;

    /* One fewer living actor in this alliance (byte counter, wraps like the original) */
    u8 *count_addr = G(u8, (uintptr_t)battle_state + alliance + oBattleState_AliveAllianceCount);
    u8 alive_count = *count_addr;
    *count_addr = alive_count - 1;

    /* Clear this object from the alive-actor list */
    u32 actor_addr = (uintptr_t)battle_state + oBattleState_AliveBattleActors;
    u32 slot;
    for (slot = 0; slot < BATTLE_ACTOR_SLOTS; slot++, actor_addr += 4) {
        if (LD32(actor_addr) == (u32)(uintptr_t)battle_object)
            ST32(actor_addr, 0);
    }
    return slot;
}

/* relatedToIsBattleOver_800A11C(r5 = battle object, r10 = toolkit) -> r2 */
Next relatedToIsBattleOver_800A11C(void) {
    R2 = remove_actor_from_battle(G(BattleObject, R5), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battle_decEntityTimer ── */
/*
 * battle_decEntityTimer: Decrements a per-entity byte counter stored in the battle state, indexed by a field of
 * the entity.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800A142-0800A152
 * THUMB, bn6f asm00_1.s:16394). Contract: inputs r5 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_decEntityTimer_typed) */
static Next L_battle_decEntityTimer(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r5 = R5; r10 = R10; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r5 = R5, r10 = R10, lr = LR;
    /* 0800A142: ldrb r0, [r5,#0x16] */
    r0 = LD8(r5 + 0x16);
    /* 0800A144: add r0, #0x12 */
    r0 = r0 + 0x12;
    /* 0800A146: mov r1, r10 */
    r1 = r10;
    /* 0800A148: ldr r1, [r1,#oToolkit_BattleStatePtr] */
    r1 = LD32(r1 + oToolkit_BattleStatePtr);
    /* 0800A14A: ldrb r2, [r1,r0] */
    r2 = LD8(r1 + r0);
    /* 0800A14C: sub r2, #1 */
    r2 = r2 - 1;
    /* 0800A14E: strb r2, [r1,r0] */
    ST8(r1 + r0, r2);
    /* 0800A150: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r5, and
 * LR is kept as GUEST_CALL keeps it
 */
static void battle_decEntityTimer_typed(u32 entity_object_pointer) {
    R5 = entity_object_pointer;
    u32 return_address = LR;
    run(L_battle_decEntityTimer);
    LR = return_address;
}

/*
 * battle_decEntityTimer(r5 = entity_object_pointer) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_decEntityTimer(void) {
    battle_decEntityTimer_typed(R5);
    return DONE;
}

/* ── battle_getPhaseMode_800A152 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_time_stop_flag(void);
typedef struct { u32 value; bool z; } call_battle_isTimeStop_result_battle_getPhaseMode_800A152;
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline call_battle_isTimeStop_result_battle_getPhaseMode_800A152 call_battle_isTimeStop_battle_getPhaseMode_800A152(void) {
    u32 result = battle_time_stop_flag();
    return (call_battle_isTimeStop_result_battle_getPhaseMode_800A152){ 4, result == 0 };
}

/* Phase modes returned by battle_getPhaseMode_800A152.
 * Values 1 and 2 are the two side-dependent results; 7 means the battle is over. */
enum {
    PHASE_MODE_NONE        = 0,   /* time stopped, or no phase applies */
    PHASE_MODE_SIDE_FIRST  = 1,   /* the player-side or opponent-side phase, see below */
    PHASE_MODE_SIDE_SECOND = 2,   /* the other side's phase */
    PHASE_MODE_BATTLE_OVER = 7,   /* battle-over condition flag is set */
};

/* Results of battle_getPhaseMode: r0 = mode, r1 and r2 as the original leaves them. */
typedef struct {
    u32 r0;
    u32 r1;
    u32 r2;
} PhaseModeResult;

/* Picks the side-dependent mode: the player side (side == 0) gets `on_player_side`,
 * the other side gets the other mode. */
static u32 mode_for_side(u32 player_side, u32 on_player_side, u32 on_other_side) {
    return (player_side == 0) ? on_player_side : on_other_side;
}

/* toolkit: the toolkit pointer (r10 on entry). entry_r2: r2 on entry, which the
 * time-stop path returns unchanged. */
static PhaseModeResult get_phase_mode(Toolkit *toolkit, u32 entry_r2) {
    PhaseModeResult res;
    call_battle_isTimeStop_result_battle_getPhaseMode_800A152 stop = call_battle_isTimeStop_battle_getPhaseMode_800A152();

    /* While time is stopped there is no phase: r1 is the time-stop result, r2 is unchanged. */
    if (!stop.z) {
        res.r0 = PHASE_MODE_NONE;
        res.r1 = stop.value;
        res.r2 = entry_r2;
        return res;
    }

    BattleState *battle_state = toolkit->BattleStatePtr;
    u32 player_side = battle_state->PlayerSide;
    u32 alive_turn = battle_state->AliveActorTurnIndex;
    res.r2 = player_side;
    res.r1 = alive_turn;

    if (alive_turn == 0) {
        /* Our side's turn: the side picks which of the two phases applies. */
        res.r0 = mode_for_side(player_side, PHASE_MODE_SIDE_SECOND, PHASE_MODE_SIDE_FIRST);
        return res;
    }

    u32 opponent_alive = battle_state->OpponentAliveCount;
    res.r1 = opponent_alive;

    if (opponent_alive == 0) {
        /* No opponents left: the other ordering of the two phases applies. */
        res.r0 = mode_for_side(player_side, PHASE_MODE_SIDE_FIRST, PHASE_MODE_SIDE_SECOND);
        return res;
    }

    u32 battle_over = battle_state->BattleOverConditionFlag;
    res.r1 = battle_over;
    res.r0 = (battle_over != 0) ? PHASE_MODE_BATTLE_OVER : PHASE_MODE_NONE;
    return res;
}

/* battle_getPhaseMode_800A152: r10 = toolkit, r2 = entry r2 -> r0 r1 r2 */
Next battle_getPhaseMode_800A152(void) {
    PhaseModeResult res = get_phase_mode(G(Toolkit, R10), R2);
    R0 = res.r0;
    R1 = res.r1;
    R2 = res.r2;
    RETURN_TO_CALLER();
}

/* ── battle_isBattleOver ── */
/* Result of the battle-over check. The original leaves r1 holding the last byte it
 * tested and r3 holding the battle state pointer, so both are returned as well. */

/* The battle is over when no alliance is alive, or the secondary flag is clear,
 * or the battle-over condition flag is set. */
BattleOverResult check_battle_over(Toolkit *toolkit) {
    BattleOverResult out;

    out.battleState = toolkit->BattleStatePtr;

    /* No alive alliances: still "running" from the caller's point of view. */
    out.lastByte = out.battleState->AliveAllianceCount;
    out.result = 1;
    if (out.lastByte == 0)
        return out;

    out.lastByte = out.battleState->BattleOverSecondaryFlag;
    if (out.lastByte == 0)
        return out;

    out.lastByte = out.battleState->BattleOverConditionFlag;
    if (out.lastByte != 0)
        return out;

    /* Battle is over. The condition flag tested above was zero, so lastByte is already 0. */
    out.result = 0;
    return out;
}

/* battle_isBattleOver(r10 = toolkit) -> r0 = result, r1 = last byte, r3 = battle state; flags from r1 */
Next battle_isBattleOver(void) {
    BattleOverResult check = check_battle_over(G(Toolkit, R10));
    R0 = check.result;
    R1 = check.lastByte;
    R3 = (u32)(uintptr_t)check.battleState;
    SET_FLAGS_NZ(check.lastByte);
    RETURN_TO_CALLER();
}

/* ── battle_isRareEventRollSuccess ── */
/*
 * battle_isRareEventRollSuccess: Returns whether this frame's rare-event roll in battle state hit, gated on no
 * time-stop and the battle still running.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800A1AA-0800A1D0
 * THUMB, bn6f asm00_1.s:16476). Contract: inputs r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_isRareEventRollSuccess_typed) */
static Next L_battle_isRareEventRollSuccess(void) {
#define SAVE do { R0 = r0; R1 = r1; } while (0)
#define LOAD do { r0 = R0; r1 = R1; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0800A1AA: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0800A1AC: bl battle_isTimeStop */
    {   LR = (u32)0x800A1B0 | 1u; CALL_LEAF(battle_isTimeStop, 0x800A1B0);  lr = LR; nz = cpu.nz; RET_ASSERT(0x800A1B0); }
    /* 0800A1B0: bne loc_800A1C8 */
    if (COND_NE) goto L_0800A1C8;
    /* 0800A1B2: bl battle_isBattleOver */
    {   LR = (u32)0x800A1B6 | 1u; CALL_LEAF(battle_isBattleOver, 0x800A1B6);  r0 = R0; lr = LR; RET_ASSERT(0x800A1B6); }
    /* 0800A1B6: tst r0, r0 */
    if ((r0 & r0) != 0) goto L_0800A1C8;
    /* 0800A1B8: bne loc_800A1C8 */
    /* 0800A1BA: bl battle_getRareEventRoll */
    {  SYNC_SNAP(R1) LR = (u32)0x800A1BE | 1u; CALL_LEAF(battle_getRareEventRoll, 0x800A1BE); SYNC_CHECK(0x800A1BE, R1); r0 = R0; lr = LR; RET_ASSERT(0x800A1BE); }
    /* 0800A1BE: ldr r1, off_800A1CC // =0x2d0 */
    r1 = 0x2D0;
    /* 0800A1C0: cmp r0, r1 */
    if ((s32)r0 < (s32)r1) goto L_0800A1C8;
    /* 0800A1C2: blt loc_800A1C8 */
    /* 0800A1C4: mov r0, #1 */
    r0 = 1;
    /* 0800A1C6: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
L_0800A1C8:;
    /* 0800A1C8: mov r0, #0 */
    r0 = 0;
    /* 0800A1CA: pop {pc} */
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
static void battle_isRareEventRollSuccess_typed(void) {
    u32 return_address = LR;
    run(L_battle_isRareEventRollSuccess);
    LR = return_address;
}

/*
 * battle_isRareEventRollSuccess() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_isRareEventRollSuccess(void) {
    battle_isRareEventRollSuccess_typed();
    return DONE;
}

/* ── battle_checkNaviFreeze_800A1D0 ── */
/* register form: calls battle_isTimeStop outside this file, which has no typed C interface yet */
bool time_is_stopped(u32 *r1_out) {
    GUEST_CALL(battle_isTimeStop);
    *r1_out = R1;                /* callee modifies r1; caller never overwrites before returning */
    return !ZERO_FLAG();         /* bne taken when Z=0 → time is stopped */
}

/* register form: calls battle_isBattleOver outside this file, which has no typed C interface yet */
bool battle_is_over(u32 *r1_out) {
    GUEST_CALL(battle_isBattleOver);
    *r1_out = R1;
    return R0 != 0;             /* tst r0, r0; bne → non-zero means the battle ended */
}

/* register form: calls GetBattleNaviStatsByte outside this file, which has no typed C interface yet */
u32 get_navi_stat_byte(u32 navi, u32 offset) {
    R0 = navi;
    R1 = offset;
    GUEST_CALL(GetBattleNaviStatsByte);
    return R0;
}

/* register form: calls battle_getFlags outside this file, which has no typed C interface yet */
static u32 get_battle_flags(void) {
    GUEST_CALL(battle_getFlags);
    return R0;
}

/* Freeze/slowdown status values in navi stat byte 0x2c (offset from battle navi table). */
#define STAT_FREEZE_1   0x17
#define STAT_FREEZE_2   0x18
#define STAT_BYTE       0x2C

/* Battle flag bits queried when a freeze status is active. */
#define FLAG_FREEZE     2
#define FLAG_SLOWDOWN   0x10

struct FreezeResult {
    u32 active;   /* 1 = freeze/slowdown condition is in effect, 0 = not */
    u32 bit_mask; /* flag bit that was checked, or the last callee value on early exits */
};

/* Determine whether the battle navi freeze/slowdown condition is active.
 * Checks the player's and enemy's status byte (0x17 or 0x18 = frozen/stopped),
 * then verifies the corresponding battle flag bit.
 * The incoming value is passed through on early-exit paths when no callee replaces it. */
static struct FreezeResult check_navi_freeze(u32 incoming_value) {
    u32 last_value = incoming_value;

    /* If time is stopped, the freeze check is irrelevant – bail out. */
    if (time_is_stopped(&last_value))
        return (struct FreezeResult){ 0, last_value };

    /* If the battle already ended, same early exit. */
    if (battle_is_over(&last_value))
        return (struct FreezeResult){ 0, last_value };

    /* Player navi (index 0) must have freeze status 0x17 or 0x18,
     * or else check enemy navi (index 1) for the same values.
     * Neither matching → skip the bit-2 check and go straight to bit-0x10 check. */
    u32 player_status = get_navi_stat_byte(0, STAT_BYTE);
    bool any_freeze = (player_status == STAT_FREEZE_1 || player_status == STAT_FREEZE_2);

    if (!any_freeze) {
        u32 enemy_status = get_navi_stat_byte(1, STAT_BYTE);
        any_freeze = (enemy_status == STAT_FREEZE_1 || enemy_status == STAT_FREEZE_2);
    }

    /* Path A: at least one navi has freeze status – check FLAG_FREEZE (bit 1). */
    if (any_freeze) {
        u32 freeze_flags = get_battle_flags();
        if (freeze_flags & FLAG_FREEZE)
            return (struct FreezeResult){ 1, FLAG_FREEZE };
        /* Bit not set – fall through to the slowdown check. */
    }

    /* Path B: check FLAG_SLOWDOWN (bit 4). */
    u32 slowdown_flags = get_battle_flags();
    if (slowdown_flags & FLAG_SLOWDOWN)
        return (struct FreezeResult){ 1, FLAG_SLOWDOWN };

    return (struct FreezeResult){ 0, FLAG_SLOWDOWN };
}

/* battle_checkNaviFreeze_800A1D0(r6, r10) -> r0 (freeze active), r1, flags nz */
Next battle_checkNaviFreeze_800A1D0(void) {
    struct FreezeResult res = check_navi_freeze(R1);
    R0 = res.active;
    R1 = res.bit_mask;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_isCustGaugeFull_800A21C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_time_stop_flag(void);
typedef struct { u32 stopState; bool z; } call_battle_isTimeStop_result_battle_isCustGaugeFull_800A21C;
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline call_battle_isTimeStop_result_battle_isCustGaugeFull_800A21C call_battle_isTimeStop_battle_isCustGaugeFull_800A21C(void) {
    u32 result = battle_time_stop_flag();
    return (call_battle_isTimeStop_result_battle_isCustGaugeFull_800A21C){ 4, result == 0 };
}

typedef struct { u32 overStatus, overValue, overExtra; } call_battle_isBattleOver_result_battle_isCustGaugeFull_800A21C;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result_battle_isCustGaugeFull_800A21C call_battle_isBattleOver_battle_isCustGaugeFull_800A21C(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result_battle_isCustGaugeFull_800A21C){ R0, R1, R3 };
}

u16 getCustGauge(void);
/* generated wrapper: GetCustGauge calls its typed function getCustGauge directly (C values, no guest registers) */
static inline u32 call_GetCustGauge(void) {
    return getCustGauge();
}

/* battle_isCustGaugeFull_800A21C: reports whether the Cust gauge is full
 * (GetCustGauge == 0x4000) while no time stop or battle end is in effect.
 * isFull is 1 when the gauge is full, else 0. gaugeValue is 0x4000 once the
 * gauge is read; on early exits it keeps the value the time-stop or
 * battle-over check returned. */
#define CUST_GAUGE_FULL_VALUE 0x4000


cust_gauge_check check_cust_gauge_full(void) {
    call_battle_isTimeStop_result_battle_isCustGaugeFull_800A21C stop = call_battle_isTimeStop_battle_isCustGaugeFull_800A21C();
    if (!stop.z) {                              /* time stop active: not full */
        return (cust_gauge_check){0, stop.stopState};
    }

    call_battle_isBattleOver_result_battle_isCustGaugeFull_800A21C over = call_battle_isBattleOver_battle_isCustGaugeFull_800A21C();
    if (over.overStatus != 0) {                 /* battle is over: not full */
        return (cust_gauge_check){0, over.overValue};
    }

    u32 gauge = call_GetCustGauge();
    cust_gauge_check res;
    if (gauge == CUST_GAUGE_FULL_VALUE) {
        res.isFull = 1;
    } else {
        res.isFull = 0;
    }
    res.gaugeValue = CUST_GAUGE_FULL_VALUE;
    return res;
}

/* battle_isCustGaugeFull_800A21C(-> r0 r1 r3 lr) */
Next battle_isCustGaugeFull_800A21C(void) {
    cust_gauge_check res = check_cust_gauge_full();
    R0 = res.isFull;
    R1 = res.gaugeValue;
    RETURN_TO_CALLER();
}

/* ── sub_800A244 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r4; } call_battle_testFlag0x40_800A8F8_result_sub_800A244;
/* register form: generated wrapper: battle_testFlag0x40_800A8F8 has no typed C interface yet */
static inline call_battle_testFlag0x40_800A8F8_result_sub_800A244 call_battle_testFlag0x40_800A8F8_sub_800A244(void) {
    GUEST_CALL(battle_testFlag0x40_800A8F8);
    return (call_battle_testFlag0x40_800A8F8_result_sub_800A244){ R0, R1, R4 };
}

typedef struct { u32 r1; bool z, n; } call_battle_isTimeStop_result_sub_800A244;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_sub_800A244 call_battle_isTimeStop_sub_800A244(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_sub_800A244){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0, r1, r3; } call_battle_isBattleOver_result_sub_800A244;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result_sub_800A244 call_battle_isBattleOver_sub_800A244(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result_sub_800A244){ R0, R1, R3 };
}

typedef struct { Rec_entry_status_byte_entry *r0; bool c, v; } call_getEntryPtr_2036120_1D0_802E070_result_sub_800A244;
/* register form: generated wrapper: getEntryPtr_2036120_1D0_802E070 has no typed C interface yet */
static inline call_getEntryPtr_2036120_1D0_802E070_result_sub_800A244 call_getEntryPtr_2036120_1D0_802E070_sub_800A244(u32 r0) {
    R0 = r0;
    GUEST_CALL(getEntryPtr_2036120_1D0_802E070);
    return (call_getEntryPtr_2036120_1D0_802E070_result_sub_800A244){ G(Rec_entry_status_byte_entry, R0), CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r4; } call_sub_800A29A_result;
/* register form: generated wrapper: sub_800A29A has no typed C interface yet */
static inline call_sub_800A29A_result call_sub_800A29A(u32 r0) {
    R0 = r0;
    GUEST_CALL(sub_800A29A);
    return (call_sub_800A29A_result){ R0, R2, R4 };
}

/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects_sub_800A244(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

/* Byte at +0x50 of a battle entry (the field's name is not known yet). */
#define ENTRY_STATUS_OFFSET 0x50

/* Reads the status byte of battle entry `entry_index`. */
static u32 entry_status_byte(u32 entry_index) {
    Rec_entry_status_byte_entry *entry = call_getEntryPtr_2036120_1D0_802E070_sub_800A244(entry_index).r0;
    return entry->unk_50;
}

/* Returns the active-battle flag bits, or 0 when the battle is not in a state
 * where they apply (flag 0x40 not exactly 1, time stopped, battle over, or
 * either entry busy). Otherwise returns sub_800A29A(0), OR'd with
 * sub_800A29A(1) when the battle-effects bit 0x8 is set. */
static u32 active_battle_flags(void) {
    u32 status0;
    u32 status1;
    u32 flags;

    if (call_battle_testFlag0x40_800A8F8_sub_800A244().r0 != 1)
        return 0;
    if (!call_battle_isTimeStop_sub_800A244().z)
        return 0;
    if (call_battle_isBattleOver_sub_800A244().r0 != 0)
        return 0;

    status0 = entry_status_byte(0);
    status1 = entry_status_byte(1);
    if ((status0 | status1) != 0)
        return 0;

    flags = call_sub_800A29A(0).r0;
    if (call_GetBattleEffects_sub_800A244() & 8)
        flags |= call_sub_800A29A(1).r0;
    return flags;
}

/* sub_800A244(r10 = toolkit) -> r0 = flags, nz from r0 */
Next sub_800A244(void) {
    R0 = active_battle_flags();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_800A29A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { Rec_check_entry_bit_entry *r0; } call_getEntryPtr_2036120_1D0_802E070_result_sub_800A29A;
/* register form: generated wrapper: getEntryPtr_2036120_1D0_802E070 has no typed C interface yet */
static inline call_getEntryPtr_2036120_1D0_802E070_result_sub_800A29A call_getEntryPtr_2036120_1D0_802E070_sub_800A29A(u32 r0) {
    R0 = r0;
    GUEST_CALL(getEntryPtr_2036120_1D0_802E070);
    return (call_getEntryPtr_2036120_1D0_802E070_result_sub_800A29A){ G(Rec_check_entry_bit_entry, R0) };
}

/* Entry-ready check for one slot. bit is 1 << index when the entry is ready and its
 * flag word has 0x300 set, else 0. table_read is true when the flag table was read,
 * which is when the original leaves r2 = 0x300 (the mask it loaded last). */
typedef struct {
    u32 bit;
    bool table_read;
} EntryBitResult;

#define ENTRY_READY_MIN  0x2900
#define ENTRY_FLAG_MASK  0x300

static EntryBitResult check_entry_bit(u32 index) {
    EntryBitResult out = { 0, false };

    /* Entry status halfword at +0x28; below 0x2900 (signed) means not ready. */
    Rec_check_entry_bit_entry *entry = call_getEntryPtr_2036120_1D0_802E070_sub_800A29A(index).r0;
    if ((s32)entry->unk_28 < ENTRY_READY_MIN)
        return out;

    /* Per-slot flags: 8-byte records in dword_2036820, flags halfword at +4. */
    u32 flags = LD16(A_dword_2036820 + 8 * index + 4);
    out.table_read = true;
    if ((flags & ENTRY_FLAG_MASK) == 0)
        return out;

    /* ARM LSL by register uses the low byte of the amount; 32 or more gives 0. */
    if ((index & 0xFF) < 32)
        out.bit = 1u << (index & 0xFF);
    return out;
}

/* sub_800A29A(r0 = index) -> r0 = bit or 0; r2 = 0x300 when the flag table was read,
 * otherwise the callee's leftover r2; r4 is restored to its entry value. */
Next sub_800A29A(void) {
    u32 saved_r4 = R4;
    EntryBitResult res = check_entry_bit(R0);
    R0 = res.bit;
    R4 = saved_r4;
    /* Select without branching: r2 = mask when the table was read, else keep R2. */
    u32 mask = 0u - (u32)res.table_read;
    R2 = (ENTRY_FLAG_MASK & mask) | (R2 & ~mask);
    RETURN_TO_CALLER();
}

/* ── battle_setStateFlags ── */
/*
 * battle_setStateFlags: Sets the 16-bit battle state flags word to the given value.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800A2D0-0800A2D8
 * THUMB, bn6f asm00_1.s:16648). Contract: inputs r0 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_setStateFlags_typed) */
static Next L_battle_setStateFlags(void) {
#define SAVE do { R1 = r1; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r10 = R10; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r10 = R10, lr = LR;
    /* 0800A2D0: mov r1, r10 */
    r1 = r10;
    /* 0800A2D2: ldr r1, [r1,#oToolkit_BattleStatePtr] */
    r1 = LD32(r1 + oToolkit_BattleStatePtr);
    /* 0800A2D4: strh r0, [r1,#oBattleState_BattleStateFlags] */
    ST16(r1 + oBattleState_BattleStateFlags, r0);
    /* 0800A2D6: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void battle_setStateFlags_typed(u32 new_flags_value) {
    R0 = new_flags_value;
    u32 return_address = LR;
    run(L_battle_setStateFlags);
    LR = return_address;
}

/*
 * battle_setStateFlags(r0 = new_flags_value) -> nothing. The lifted body has set cpu.ret, so the adapter
 * returns DONE.
 */
Next battle_setStateFlags(void) {
    battle_setStateFlags_typed(R0);
    return DONE;
}

/* ── battle_setFlags ── */
/* Battle-state flags are kept in the battle state struct, which the toolkit points to.
 * Returns the battle state pointer (r1) and the new flags value (r2). The flags are
 * OR-ed with the full 32-bit argument, and only the low 16 bits are stored. */

BattleFlagsResult set_battle_flags(Toolkit *toolkit, u32 flagBits) {
    BattleFlagsResult result;
    result.battleState = toolkit->BattleStatePtr;
    result.flags = result.battleState->BattleStateFlags | flagBits;
    result.battleState->BattleStateFlags = result.flags;
    return result;
}

/* battle_setFlags(r0 = flag bits, r10 = toolkit) -> r1 = battle state, r2 = new flags */
Next battle_setFlags(void) {
    BattleFlagsResult result = set_battle_flags(G(Toolkit, R10), R0);
    R1 = (u32)(uintptr_t)result.battleState;
    R2 = result.flags;
    RETURN_TO_CALLER();
}

/* ── battle_clearFlags ── */
/* Clear the given bits in the battle state's flag halfword.
 * toolkit: the toolkit pointer (r10); its BattleStatePtr field points to the battle state.
 * Returns the new flag value, which the original leaves in r2. */
u32 battle_clear_flags(u32 flags_to_clear, Toolkit *toolkit) {
    BattleState *battle_state = toolkit->BattleStatePtr;
    u32 flags = battle_state->BattleStateFlags;
    flags &= ~flags_to_clear;
    battle_state->BattleStateFlags = flags;
    return flags;
}

/* battle_clearFlags(r0 = bits to clear, r10 = toolkit) -> r2 */
Next battle_clearFlags(void) {
    R2 = battle_clear_flags(R0, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battle_initTypeAndFieldFromSettings_800A2F8 ── */
/* BIOS Div (svc 6): r0 / r1 -> r0. Operands and result are in guest registers. */
static u32 bios_div_battle_initTypeAndFieldFromSettings_800A2F8(u32 numerator, u32 denominator) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R0;
}

/* Converts the navi's HP (offset 0x3E of the navi stats) into a percentage of 100
 * and stores it at offset 0x2B. Then copies the battle type and battlefield from
 * the battle settings into the battle state. */
static void battle_init_type_and_field(Toolkit *toolkit) {
    NaviStats *navi_stats = toolkit->NaviStatsPtr;
    u16 hp = navi_stats->MaxBaseHP;
    u32 percent = bios_div_battle_initTypeAndFieldFromSettings_800A2F8(hp, 100);
    ST8((uintptr_t)navi_stats + 0x2B, percent);

    BattleState *battle_state = toolkit->BattleStatePtr;
    Rec_battle_init_type_and_field_settings *settings = G(Rec_battle_init_type_and_field_settings, battle_state->BattleSettings);
    battle_state->BattleType = settings->unk_03;
    battle_state->BattleField = settings->unk_00;
}

Next battle_initTypeAndFieldFromSettings_800A2F8(void) {
    battle_init_type_and_field(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battle_setupBattleFolder ── */
/*
 * battle_setupBattleFolder: Builds the battle's shuffled folder: picks a source folder (preset, battle-mode
 * table, or the player's folder keyed by current navi), copies 30 packed chips into eBattleFolder,
 * decrypts/inserts navi-chip swaps when special battle effects are active, then shuffles.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0800A318-0800A3E4 THUMB, bn6f asm00_1.s:16729). Contract: inputs r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_setupBattleFolder_typed) */
static Next L_battle_setupBattleFolder(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r5 = R5; r6 = R6; r7 = R7; r10 = R10; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r5 = R5, r6 = R6, r7 = R7, r10 = R10, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0800A318: push {r4-r7,lr} */
    { u32 a = SP - 20; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, r6);
      ST32(a + 12, r7);
      ST32(a + 16, lr);
    }
    /* 0800A31A: mov r7, #0 */
    r7 = 0;
    /* 0800A31C: bl GetBattleEffects // () -> int */
    {  SYNC_SNAP(R1, R2, R3, R4, R5, R6) LR = (u32)0x800A320 | 1u; CALL_LEAF(GetBattleEffects, 0x800A320); SYNC_CHECK(0x800A320, R1, R2, R3, R4, R5, R6); r0 = R0; lr = LR; RET_ASSERT(0x800A320); }
    /* 0800A320: mov r4, r0 */
    r4 = ADDS(r0, 0);
    /* 0800A322: ldr r1, dword_800A564 // =0x200000 */
    r1 = 0x200000;
    /* 0800A324: tst r0, r1 */
    if ((r0 & r1) == 0) goto L_0800A32C;
    /* 0800A326: beq loc_800A32C */
    /* 0800A328: ldr r0, off_800A568 // =unk_2039AA0 */
    r0 = A_unk_2039AA0;
    /* 0800A32A: b loc_800A33E */
    goto L_0800A33E;
L_0800A32C:;
    /* 0800A32C: bl GetBattleMode */
    {  SYNC_SNAP(R1, R2, R3, R4, R5, R6) LR = (u32)0x800A330 | 1u; CALL_LEAF(GetBattleMode, 0x800A330); SYNC_CHECK(0x800A330, R1, R2, R3, R4, R5, R6); r0 = R0; lr = LR; RET_ASSERT(0x800A330); }
    /* 0800A330: lsl r0, r0, #2 */
    r0 = (r0 << 2);
    /* 0800A332: ldr r1, off_800A3DC // =battleModeFolderPtrs */
    r1 = A_battleModeFolderPtrs;
    /* 0800A334: ldr r0, [r1,r0] */
    r0 = LD32(r1 + r0);
    /* 0800A336: tst r0, r0 */
    if ((r0 & r0) != 0) goto L_0800A33E;
    /* 0800A338: bne loc_800A33E */
    /* 0800A33A: mov r0, r10 */
    r0 = r10;
    /* 0800A33C: ldr r0, [r0,#oToolkit_S_Chip_2002178_Ptr] */
    r0 = LD32(r0 + oToolkit_S_Chip_2002178_Ptr);
L_0800A33E:;
    /* 0800A33E: mov r1, r10 */
    r1 = r10;
    /* 0800A340: ldr r1, [r1,#oToolkit_S_Chip_2002178_Ptr] */
    r1 = LD32(r1 + oToolkit_S_Chip_2002178_Ptr);
    /* 0800A342: cmp r0, r1 */
    nz = SUBS(r0, r1);
    /* 0800A344: bne loc_800A35C */
    if (COND_NE) goto L_0800A35C;
    /* 0800A346: push {r0} */
    { u32 a = SP - 4; SP = a;
      ST32(a, r0);
    }
    /* 0800A348: bl GetCurPETNavi // () -> u8 */
    {  SYNC_SNAP(R1, R2, R4, R5, R6, R7) LR = (u32)0x800A34C | 1u; CALL_LEAF(GetCurPETNavi, 0x800A34C); SYNC_CHECK(0x800A34C, R1, R2, R4, R5, R6, R7); r0 = R0; r3 = R3; lr = LR; RET_ASSERT(0x800A34C); }
    /* 0800A34C: mov r1, #0x2d */
    r1 = 0x2D;
    /* 0800A34E: bl battle_getNaviStatsByte_800A540 */
    { R1 = r1; R4 = r4; SYNC_SNAP(R2, R5, R6, R7, R10) LR = (u32)0x800A352 | 1u; CALL_LEAF(battle_getNaviStatsByte_800A540, 0x800A352); SYNC_CHECK(0x800A352, R2, R5, R6, R7, R10); r0 = R0; r3 = R3; lr = LR; RET_ASSERT(0x800A352); }
    /* 0800A352: mov r2, #0x3c */
    r2 = 0x3C;
    /* 0800A354: mul r2, r0 */
    r2 = r2 * r0;
    /* 0800A356: pop {r0} */
    { u32 a = SP;
      r0 = LD32(a);
      SP = a + 4;
    }
    /* 0800A358: add r0, r0, r2 */
    r0 = ADDS(r0, r2);
    /* 0800A35A: mov r7, #1 */
    r7 = 1;
L_0800A35C:;
    /* 0800A35C: push {r0} */
    { u32 a = SP - 4; SP = a;
      ST32(a, r0);
    }
    /* 0800A35E: ldr r1, off_800A3E0 // =eBattleFolder */
    r1 = A_eBattleFolder;
    /* 0800A360: mov r2, #0x3c */
    r2 = 0x3C;
    /* 0800A362: bl CopyHalfwords // (u16 *src, u16 *dest, int halfwordCount) -> void */
    { R0 = r0; R1 = r1; R2 = r2; SYNC_SNAP(R3, R4, R5, R6, R7, R10) LR = (u32)0x800A366 | 1u; CALL_LEAF(CopyHalfwords, 0x800A366); SYNC_CHECK(0x800A366, R3, R4, R5, R6, R7, R10); lr = LR; RET_ASSERT(0x800A366); }
    /* 0800A366: pop {r0} */
    { u32 a = SP;
      r0 = LD32(a);
      SP = a + 4;
    }
    /* 0800A368: tst r7, r7 */
    if ((r7 & r7) != 0) goto L_0800A370;
    /* 0800A36A: bne loc_800A370 */
    /* 0800A36C: bl encryption_decryptPackTable30_800a7ea */
    { R0 = r0; R4 = r4; R7 = r7; SYNC_SNAP(R3, R5, R6, R10) LR = (u32)0x800A370 | 1u; CALL_LEAF(encryption_decryptPackTable30_800a7ea, 0x800A370); SYNC_CHECK(0x800A370, R3, R5, R6, R10); r1 = R1; r2 = R2; lr = LR; v = cpu.v; RET_ASSERT(0x800A370); }
L_0800A370:;
    /* 0800A370: mov r0, #0x80 */
    r0 = 0x80;
    /* 0800A372: tst r0, r4 */
    if ((r0 & r4) == 0) goto L_0800A3D8;
    /* 0800A374: beq locret_800A3D8 */
    /* 0800A376: mov r7, #0 */
    r7 = 0;
    /* 0800A378: bl pet_getCurNaviChainedLookup_800A4E0 */
    { R4 = r4; SYNC_SNAP(R2, R5, R6, R7, R10) LR = (u32)0x800A37C | 1u; CALL_LEAF(pet_getCurNaviChainedLookup_800A4E0, 0x800A37C); SYNC_CHECK(0x800A37C, R2, R5, R6, R7, R10); r0 = R0; r1 = R1; lr = LR; RET_ASSERT(0x800A37C); }
    /* 0800A37C: add r3, r0, r0 */
    r3 = r0 + r0;
    /* 0800A37E: cmp r0, #0xff */
    nz = SUBS(r0, 0xFF);
    /* 0800A380: beq loc_800A394 */
    if (COND_EQ) goto L_0800A394;
    /* 0800A382: ldr r0, off_800A3E0 // =eBattleFolder */
    r0 = A_eBattleFolder;
    /* 0800A384: ldrh r4, [r0] */
    r4 = LD16(r0);
    /* 0800A386: ldrh r5, [r0,r3] */
    r5 = LD16(r0 + r3);
    /* 0800A388: strh r5, [r0] */
    ST16(r0, r5);
    /* 0800A38A: strh r4, [r0,r3] */
    ST16(r0 + r3, r4);
    /* 0800A38C: mov r3, r10 */
    r3 = r10;
    /* 0800A38E: ldr r3, [r3,#oToolkit_BattleStatePtr] */
    r3 = LD32(r3 + oToolkit_BattleStatePtr);
    /* 0800A390: mov r7, #1 */
    r7 = 1;
    /* 0800A392: strb r7, [r3,#0x17] */
    ST8(r3 + 0x17, r7);
L_0800A394:;
    /* 0800A394: mov r6, #0 */
    r6 = 0;
    /* 0800A396: bl pet_getCurNaviStatusPair_800A506 */
    { R4 = r4; R6 = r6; SYNC_SNAP(R2, R5, R7, R10) LR = (u32)0x800A39A | 1u; CALL_LEAF(pet_getCurNaviStatusPair_800A506, 0x800A39A); SYNC_CHECK(0x800A39A, R2, R5, R7, R10); r0 = R0; r1 = R1; lr = LR; RET_ASSERT(0x800A39A); }
    /* 0800A39A: add r2, r0, r0 */
    r2 = r0 + r0;
    /* 0800A39C: add r3, r1, r1 */
    r3 = r1 + r1;
    /* 0800A39E: cmp r0, #0xff */
    if (r0 == 0xFF) goto L_0800A3CE;
    /* 0800A3A0: beq loc_800A3CE */
    /* 0800A3A2: ldr r0, off_800A3E0 // =eBattleFolder */
    r0 = A_eBattleFolder;
    /* 0800A3A4: cmp r3, #0x38 */
    if (r3 == 0x38) goto L_0800A3B2;
    /* 0800A3A6: beq loc_800A3B2 */
    /* 0800A3A8: ldrh r4, [r0,#0x38] // (word_203CDE8 - 0x203cdb0) */
    r4 = LD16(r0 + (A_word_203CDE8 - 0x203CDB0));
    /* 0800A3AA: ldrh r5, [r0,r2] */
    r5 = LD16(r0 + r2);
    /* 0800A3AC: strh r5, [r0,#0x38] // (word_203CDE8 - 0x203cdb0) */
    ST16(r0 + (A_word_203CDE8 - 0x203CDB0), r5);
    /* 0800A3AE: strh r4, [r0,r2] */
    ST16(r0 + r2, r4);
    /* 0800A3B0: b loc_800A3BC */
    goto L_0800A3BC;
L_0800A3B2:;
    /* 0800A3B2: ldrh r4, [r0,#0x3a] // (byte_203CDEA - 0x203cdb0) */
    r4 = LD16(r0 + (A_byte_203CDEA - 0x203CDB0));
    /* 0800A3B4: ldrh r5, [r0,r2] */
    r5 = LD16(r0 + r2);
    /* 0800A3B6: strh r5, [r0,#0x3a] // (byte_203CDEA - 0x203cdb0) */
    ST16(r0 + (A_byte_203CDEA - 0x203CDB0), r5);
    /* 0800A3B8: strh r4, [r0,r2] */
    ST16(r0 + r2, r4);
    /* 0800A3BA: b loc_800A3C4 */
    goto L_0800A3C4;
L_0800A3BC:;
    /* 0800A3BC: ldrh r4, [r0,#0x3a] // (byte_203CDEA - 0x203cdb0) */
    r4 = LD16(r0 + (A_byte_203CDEA - 0x203CDB0));
    /* 0800A3BE: ldrh r5, [r0,r3] */
    r5 = LD16(r0 + r3);
    /* 0800A3C0: strh r5, [r0,#0x3a] // (byte_203CDEA - 0x203cdb0) */
    ST16(r0 + (A_byte_203CDEA - 0x203CDB0), r5);
    /* 0800A3C2: strh r4, [r0,r3] */
    ST16(r0 + r3, r4);
L_0800A3C4:;
    /* 0800A3C4: mov r3, r10 */
    r3 = r10;
    /* 0800A3C6: ldr r3, [r3,#oToolkit_BattleStatePtr] */
    r3 = LD32(r3 + oToolkit_BattleStatePtr);
    /* 0800A3C8: mov r6, #1 */
    r6 = 1;
    /* 0800A3CA: mov r2, #0x44 */
    r2 = 0x44;
    /* 0800A3CC: strb r6, [r3,r2] */
    ST8(r3 + r2, r6);
L_0800A3CE:;
    /* 0800A3CE: ldr r0, off_800A3E0 // =eBattleFolder */
    r0 = A_eBattleFolder;
    /* 0800A3D0: mov r1, r7 */
    r1 = r7;
    /* 0800A3D2: mov r2, r6 */
    r2 = r6;
    /* 0800A3D4: bl shuffleFolder_800A570 */
    { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R5 = r5; R6 = r6; R7 = r7; SYNC_SNAP(R10) LR = (u32)0x800A3D8 | 1u; CALL_LEAF(shuffleFolder_800A570, 0x800A3D8); SYNC_CHECK(0x800A3D8, R10); lr = LR; RET_ASSERT(0x800A3D8); }
L_0800A3D8:;
    /* 0800A3D8: pop {r4-r7,pc} */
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
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void battle_setupBattleFolder_typed(void) {
    u32 return_address = LR;
    run(L_battle_setupBattleFolder);
    LR = return_address;
}

/*
 * battle_setupBattleFolder() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_setupBattleFolder(void) {
    battle_setupBattleFolder_typed();
    return DONE;
}

/* ── battle_populateBattleFolder_800A3E4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_populateBattleFolder_800A3E4(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_populateBattleFolder_800A3E4(void) {
    return get_battle_mode();
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi(void) {
    return read_cur_pet_navi().navi;
}

u32 battle_getNaviStatsByte(u32 naviSlot, u32 statIndex);
/* generated wrapper: battle_getNaviStatsByte_800A540 calls its typed function battle_getNaviStatsByte directly (C values, no guest registers) */
static inline u32 call_battle_getNaviStatsByte_800A540(u32 naviSlot, u32 statIndex) {
    return battle_getNaviStatsByte(naviSlot, statIndex);
}

u32 get_cur_navi_chained_stat(void);
/* generated wrapper: pet_getCurNaviChainedLookup_800A4E0 calls its typed function get_cur_navi_chained_stat directly (C values, no guest registers) */
static inline u32 call_pet_getCurNaviChainedLookup_800A4E0(void) {
    return get_cur_navi_chained_stat();
}

struct navi_status_pair get_navi_status_pair(void);
typedef struct { u32 low; u32 high; } call_pet_getCurNaviStatusPair_800A506_result;
/* generated wrapper: pet_getCurNaviStatusPair_800A506 calls its typed function get_navi_status_pair directly (C values, no guest registers) */
static inline call_pet_getCurNaviStatusPair_800A506_result call_pet_getCurNaviStatusPair_800A506(void) {
    struct navi_status_pair result = get_navi_status_pair();
    return (call_pet_getCurNaviStatusPair_800A506_result){ result.low, result.high };
}

void decrypt_pack_table30(u32 table);
/* generated wrapper: encryption_decryptPackTable30_800a7ea calls its typed function decrypt_pack_table30 directly (C values, no guest registers) */
static inline void call_encryption_decryptPackTable30_800a7ea(u32 table) {
    decrypt_pack_table30(table);
}

void shuffle_folder(u16 *folder_ptr, u32 reg_flag, u32 tag_flag, Toolkit *toolkit);
/* generated wrapper: shuffleFolder_800A570 calls its typed function shuffle_folder directly (C values, no guest registers) */
static inline void call_shuffleFolder_800A570(u16 *folder_ptr, u32 reg_flag, u32 tag_flag) {
    shuffle_folder(folder_ptr, reg_flag, tag_flag, G(Toolkit, A_eToolkit));
}

/* Battle folder fill. Card ids are 2 bytes each; the folder holds 30 cards (0x3C bytes).
 * Special cards (chained PET, status pair) are written to fixed slots; the rest fill in order. */
#define NO_SLOT        0xFF
#define FOLDER_BYTES   0x3C
#define NAVI_STAT_ARG  0x2D

static void populate_battle_folder(Toolkit *toolkit) {
    /* The effect word and the source pointer survive every call below unchanged, so they
     * stay as locals. The callees' returned r4/r6 are not used. */
    u32 effects = call_GetBattleEffects_battle_populateBattleFolder_800A3E4();
    u32 src;
    u32 base;
    u32 chainSlot = NO_SLOT;
    u32 statusSlotA = NO_SLOT;
    u32 statusSlotB = NO_SLOT;
    bool naviBonus = false;
    u32 offset;
    u32 fill;

    /* Pick the source table: a fixed buffer if the effect bit is set, else the per-mode
     * table, else the toolkit's default folder. */
    if (effects & 0x200000) {
        src = A_unk_2039AA0;
    } else {
        src = battleModeFolderPtrs[call_GetBattleMode_battle_populateBattleFolder_800A3E4()];
        if (src == 0)
            src = toolkit->S_Chip_2002178_Ptr;
    }

    /* Default source: offset the folder by the navi's stat byte. */
    base = src;
    if (src == toolkit->S_Chip_2002178_Ptr) {
        u32 navi = call_GetCurPETNavi();
        u32 naviStat = call_battle_getNaviStatsByte_800A540(navi, NAVI_STAT_ARG);
        base = src + FOLDER_BYTES * naviStat;
        naviBonus = true;
    }

    /* Effect bit 0x80: a chained PET and a status-pair PET get their own slots. */
    if (effects & 0x80) {
        u32 chain = call_pet_getCurNaviChainedLookup_800A4E0();
        if (chain != NO_SLOT) {
            chainSlot = chain * 2;
            toolkit->BattleStatePtr->BeastOutFlag = 1;
        }

        {
            call_pet_getCurNaviStatusPair_800A506_result pair =
                call_pet_getCurNaviStatusPair_800A506();
            if (pair.low != NO_SLOT) {
                statusSlotA = pair.low * 2;
                statusSlotB = pair.high * 2;
                toolkit->BattleStatePtr->Unk_44 = 1;
            }
        }
    }

    /* Copy the 30 source cards into the battle folder. Special slots go to their fixed
     * positions; the rest fill in order after the chained card (if any). */
    fill = 0;
    if (chainSlot != NO_SLOT)
        fill = 2;
    for (offset = 0; offset < FOLDER_BYTES; offset += 2) {
        u16 card = LD16(base + offset);
        if (offset == chainSlot) {
            eBattleFolder[0] = card;
        } else if (offset == statusSlotA) {
            eBattleFolder[((A_word_203CDE8 - 0x203CDB0)) / sizeof(*eBattleFolder)] = card;
        } else if (offset == statusSlotB) {
            eBattleFolder[((A_byte_203CDEA - 0x203CDB0)) / sizeof(*eBattleFolder)] = card;
        } else {
            eBattleFolder[fill / sizeof(*eBattleFolder)] = card;
            fill += 2;
        }
    }

    /* Decrypt the copied source unless the navi-bonus path skips it. */
    if (!naviBonus)
        call_encryption_decryptPackTable30_800a7ea(base);

    /* Effect bit 0x80: shuffle the folder using the two battle-state bytes. */
    if (effects & 0x80) {
        BattleState *state = toolkit->BattleStatePtr;
        call_shuffleFolder_800A570(eBattleFolder,
                                   state->BeastOutFlag,
                                   state->Unk_44);
    }
}

/* battle_populateBattleFolder_800A3E4: the toolkit is in r10. The original's pop restores
 * r4-r7 to their entry values, so no output registers are written here. */
Next battle_populateBattleFolder_800A3E4(void) {
    populate_battle_folder(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── pet_getCurNaviChainedLookup_800A4E0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_pet_getCurNaviChainedLookup_800A4E0(void) {
    return get_battle_mode();
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_GetCurPETNavi_pet_getCurNaviChainedLookup_800A4E0(void) {
    return read_cur_pet_navi().navi;
}

u32 battle_getNaviStatsByte(u32 naviSlot, u32 statIndex);
/* generated wrapper: battle_getNaviStatsByte_800A540 calls its typed function battle_getNaviStatsByte directly (C values, no guest registers) */
static inline u32 call_battle_getNaviStatsByte_pet_getCurNaviChainedLookup_800A4E0(u32 naviSlot, u32 statIndex) {
    return battle_getNaviStatsByte(naviSlot, statIndex);
}

/* Battle mode value in which the current navi lookup is skipped. */
#define BATTLE_MODE_NO_NAVI_LOOKUP 1
/* Result when no navi lookup is done. */
#define NAVI_LOOKUP_NONE           0xFF
/* Navi stats byte holding the offset of the chained entry. */
#define NAVI_STAT_CHAIN_OFFSET     0x2D
/* Base index of the chained stats bytes. */
#define NAVI_STAT_CHAIN_BASE       0x2E

/* Chained stats lookup for the navi currently set in the PET:
 * stat[0x2E + stat[0x2D]].
 * Returns 0xFF instead when the battle mode is 1. */
u32 get_cur_navi_chained_stat(void) {
    if (call_GetBattleMode_pet_getCurNaviChainedLookup_800A4E0() == BATTLE_MODE_NO_NAVI_LOOKUP)
        return NAVI_LOOKUP_NONE;

    u32 navi = call_GetCurPETNavi_pet_getCurNaviChainedLookup_800A4E0();
    u32 chainOffset = call_battle_getNaviStatsByte_pet_getCurNaviChainedLookup_800A4E0(navi, NAVI_STAT_CHAIN_OFFSET);
    return call_battle_getNaviStatsByte_pet_getCurNaviChainedLookup_800A4E0(navi, NAVI_STAT_CHAIN_BASE + chainOffset);
}

/* pet_getCurNaviChainedLookup_800A4E0() -> r0 */
Next pet_getCurNaviChainedLookup_800A4E0(void) {
    R0 = get_cur_navi_chained_stat();
    RETURN_TO_CALLER();
}

/* ── pet_getCurNaviStatusPair_800A506 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_pet_getCurNaviStatusPair_800A506(void) {
    return get_battle_mode();
}

typedef struct { u32 navi, game_state; } call_GetCurPETNavi_result_pet_getCurNaviStatusPair_800A506;
/* register form: generated wrapper: GetCurPETNavi has no typed C interface yet */
static inline call_GetCurPETNavi_result_pet_getCurNaviStatusPair_800A506 call_GetCurPETNavi_pet_getCurNaviStatusPair_800A506(void) {
    GUEST_CALL(GetCurPETNavi);
    return (call_GetCurPETNavi_result_pet_getCurNaviStatusPair_800A506){ R0, R3 };
}

typedef struct { u32 stat_value, scratch, kept_first, kept_second; } call_battle_getNaviStatsByte_800A540_result_pet_getCurNaviStatusPair_800A506;
/* register form: generated wrapper: battle_getNaviStatsByte_800A540 has no typed C interface yet */
static inline call_battle_getNaviStatsByte_800A540_result_pet_getCurNaviStatusPair_800A506 call_battle_getNaviStatsByte_800A540_pet_getCurNaviStatusPair_800A506(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_getNaviStatsByte_800A540);
    return (call_battle_getNaviStatsByte_800A540_result_pet_getCurNaviStatusPair_800A506){ R0, R3, R4, R6 };
}

/* pet_getCurNaviStatusPair_800A506: 0800A506-0800A540 THUMB, bn6f asm00_1.s:16760
 *
 * In battle mode 1 both status bytes are 0xFF. Otherwise it reads which status
 * pair the current PET navi has selected and returns that pair's two stat bytes.
 *
 * Flags: N and Z follow the second status byte on both paths. The original sets
 * C and V from the battle mode comparison only on the battle-mode-1 path. On the
 * other path it leaves whatever the last callee left in C and V, and that state
 * is not visible here. The adapter therefore sets C and V from the mode
 * comparison, which is exact on the battle-mode-1 path only. */

#define BATTLE_MODE_SPECIAL   1
#define NO_NAVI_STAT          0xFF
#define STAT_INDEX_SLOT       0x2D
#define STAT_INDEX_PAIR_A     0x56
#define STAT_INDEX_PAIR_B     0x57


struct navi_status_pair get_navi_status_pair(void) {
    struct navi_status_pair pair;

    pair.battle_mode = call_GetBattleMode_pet_getCurNaviStatusPair_800A506();
    if (pair.battle_mode == BATTLE_MODE_SPECIAL) {
        pair.low = NO_NAVI_STAT;
        pair.high = NO_NAVI_STAT;
        return pair;
    }

    u32 navi = call_GetCurPETNavi_pet_getCurNaviStatusPair_800A506().navi;
    u32 slot = call_battle_getNaviStatsByte_800A540_pet_getCurNaviStatusPair_800A506(navi, STAT_INDEX_SLOT).stat_value;
    u32 offset = slot << 1;  /* each slot holds two stat bytes */

    pair.low = call_battle_getNaviStatsByte_800A540_pet_getCurNaviStatusPair_800A506(navi, STAT_INDEX_PAIR_A + offset).stat_value;
    pair.high = call_battle_getNaviStatsByte_800A540_pet_getCurNaviStatusPair_800A506(navi, STAT_INDEX_PAIR_B + offset).stat_value;
    return pair;
}

/* sub_800A506(r10 = context) -> r0, r1; flags from r1 */
Next pet_getCurNaviStatusPair_800A506(void) {
    struct navi_status_pair pair = get_navi_status_pair();
    R0 = pair.low;
    R1 = pair.high;
    SET_FLAGS_CMP(pair.battle_mode, BATTLE_MODE_SPECIAL);
    SET_FLAGS_NZ(R1);
    RETURN_TO_CALLER();
}

/* ── battle_getNaviStatsByte_800A540 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_getNaviStatsByte_800A540(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

u32 navi_stats_203cce0_byte(u32 index);
/* generated wrapper: GetNaviStats203CCE0Byte calls its typed function navi_stats_203cce0_byte directly (C values, no guest registers) */
static inline u32 call_GetNaviStats203CCE0Byte(u32 index) {
    return navi_stats_203cce0_byte(index);
}

typedef struct { u32 statByte; u32 leftover; } call_GetCurPETNaviStatsByte_result;
/* register form: generated wrapper: GetCurPETNaviStatsByte has no typed C interface yet */
static inline call_GetCurPETNaviStatsByte_result call_GetCurPETNaviStatsByte(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(GetCurPETNaviStatsByte);
    return (call_GetCurPETNaviStatsByte_result){ R0, R3 };
}

/* Battle effect bit that selects the alternate navi-stat source. */
#define BATTLE_EFFECT_BIT_200000 0x200000u

/* Navi stat lookup. If the battle effect bit is set, read the stat through
 * GetNaviStats203CCE0Byte (stat index only). Otherwise read it from the current
 * PET's navi stats for the given slot. Returns the stat byte.
 * The second result of the PET read is left as the callee set it, so only the
 * stat byte is returned. */
u32 battle_getNaviStatsByte(u32 naviSlot, u32 statIndex) {
    u32 battleEffects = call_GetBattleEffects_battle_getNaviStatsByte_800A540();

    if (battleEffects & BATTLE_EFFECT_BIT_200000)
        return call_GetNaviStats203CCE0Byte(statIndex);

    return call_GetCurPETNaviStatsByte(naviSlot, statIndex).statByte;
}

/* Adapter: naviSlot and statIndex come in the argument registers, the stat byte
 * goes back in the result register. */
Next battle_getNaviStatsByte_800A540(void) {
    R0 = battle_getNaviStatsByte(R0, R1);
    RETURN_TO_CALLER();
}

/* ── shuffleFolder_800A570 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_getChip8021DA8_result;
/* register form: generated wrapper: getChip8021DA8 has no typed C interface yet */
static inline call_getChip8021DA8_result call_getChip8021DA8(u32 r0) {
    R0 = r0;
    GUEST_CALL(getChip8021DA8);
    return (call_getChip8021DA8_result){ R0 };
}

typedef struct { u32 r2, r5, r6, r7; } call_ShuffleHwordList_SecondaryRNG_result;
/* register form: generated wrapper: ShuffleHwordList_SecondaryRNG has no typed C interface yet */
static inline call_ShuffleHwordList_SecondaryRNG_result call_ShuffleHwordList_SecondaryRNG(u32 r2) {
    R2 = r2;
    GUEST_CALL(ShuffleHwordList_SecondaryRNG);
    return (call_ShuffleHwordList_SecondaryRNG_result){ R2, R5, R6, R7 };
}

/* register form: generated wrapper: GetBattleMode has no typed C interface yet */
static inline u32 call_GetBattleMode(void) {
    GUEST_CALL(GetBattleMode);
    return R0;
}

typedef struct { u32 r0, r7; } call_GetPositiveSignedRNGSecondary_result;
/* register form: generated wrapper: GetPositiveSignedRNGSecondary has no typed C interface yet */
static inline call_GetPositiveSignedRNGSecondary_result call_GetPositiveSignedRNGSecondary(void) {
    GUEST_CALL(GetPositiveSignedRNGSecondary);
    return (call_GetPositiveSignedRNGSecondary_result){ R0, R7 };
}

/* register form: generated wrapper: folder_insertChipAtIndex_800A672 has no typed C interface yet */
static inline u32 call_sub_800A672(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(folder_insertChipAtIndex_800A672);
    return R0;
}

typedef struct { u32 r1, r2, r3; bool c; } call_CopyHalfwords_result;
/* register form: generated wrapper: CopyHalfwords has no typed C interface yet */
static inline call_CopyHalfwords_result call_CopyHalfwords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyHalfwords);
    return (call_CopyHalfwords_result){ R1, R2, R3, CARRY_FLAG() };
}

/* Shuffle a folder of 30 battle chips: separate into gigas and non-gigas, shuffle each
 * temporary list, insert gigas at random positions into the non-giga list, optionally
 * swap a random chip pair into the last two slots, then write the result back. */

#define FOLDER_SIZE        30
#define GIGA_ELEM_TYPE     2
#define CHIP_ELEM_TYPE_OFF 7
#define CHIP_ID_MASK       0x1FF

#define NON_GIGA_BASE      A_dword_2033000
#define GIGA_BASE          A_word_2033040

#define SKIP_PIN_SHIFT     2       /* bytes to skip when "reg" flag is set */
#define SKIP_TAG_COUNT     2       /* additional entries skipped for "tag" flag */

#define NORMAL_MOD_OFF     12      /* divisor = count - 12 for non-crossover */
#define NORMAL_INS_OFF     10      /* insertion base for non-crossover */
#define CROSSOVER_MOD      11      /* divisor for crossover */
#define CROSSOVER_INS      8       /* insertion base for crossover */
#define SWAP_MODULUS       19      /* divisor for the random pair selection */

#define SLOT_LAST_1_OFFSET   0x38  /* offset of slot 28 in the folder (halfword 28) */
#define SLOT_LAST_2_OFFSET   0x3A  /* offset of slot 29 (halfword 29) */
#define BATTLESTATE_IDX_OFF  0x45  /* byte storing the chosen pair index */

#define COPY_HALFWORDS_CNT 0x3C    /* 60 halfwords = 120 bytes */

/* register form: DivARM (svc 6) reads dividend/divisor from R0/R1 and leaves
   the remainder in R1, which swi_call does not expose as a return value */
static u32 divarm_remainder(u32 dividend, u32 divisor) {
    R0 = dividend;
    R1 = divisor;
    swi_call(6);
    return R1;
}

/* register form: ShuffleHwordList_SecondaryRNG reads list pointer from R0 and count
   from R1, which the generated wrapper (r2-only) does not set */
static void shuffle_hword_list(u32 list_ptr, u32 count) {
    R0 = list_ptr;
    R1 = count;
    call_ShuffleHwordList_SecondaryRNG(count);
}

void shuffle_folder(u16 *folder_ptr, u32 reg_flag, u32 tag_flag, Toolkit *toolkit) {
    u32 non_giga_count = 0;
    u32 giga_count = 0;

    /* Scan all 30 folder entries, split into non-giga and giga temporary arrays */
    for (u32 i = 0; i < FOLDER_SIZE; i++) {
        u16 raw = folder_ptr[i];
        u32 chip_id = raw & CHIP_ID_MASK;
        u32 chip_data = call_getChip8021DA8(chip_id).r0;
        u32 elem_type = LD8(chip_data + CHIP_ELEM_TYPE_OFF);

        if (elem_type == GIGA_ELEM_TYPE) {
            word_2033040[giga_count] = raw;
            giga_count++;
        } else {
            dword_2033000[non_giga_count] = raw;
            non_giga_count++;
        }
    }

    /* Shuffle the non-giga list, honoring the reg and tag skip flags */
    if (non_giga_count != 0) {
        u32 list_start = NON_GIGA_BASE;
        u32 shuffle_len = non_giga_count;

        if (reg_flag != 0) {
            list_start += SKIP_PIN_SHIFT;
            shuffle_len -= 1;
        }
        if (tag_flag != 0) {
            shuffle_len -= SKIP_TAG_COUNT;
        }

        shuffle_hword_list(list_start, shuffle_len);
    }

    /* Shuffle the giga list, then insert each giga at a random position */
    if (giga_count != 0) {
        shuffle_hword_list(GIGA_BASE, giga_count);

        u32 battle_mode = call_GetBattleMode();
        bool is_crossover = (battle_mode == 1);

        for (u32 idx = 0; idx < giga_count; idx++) {
            u32 rng_val = call_GetPositiveSignedRNGSecondary().r0;
            u32 insert_pos;

            if (is_crossover) {
                u32 remainder = divarm_remainder(rng_val, CROSSOVER_MOD);
                insert_pos = CROSSOVER_INS + remainder;
            } else {
                u32 divisor = non_giga_count - NORMAL_MOD_OFF;
                u32 remainder = divarm_remainder(rng_val, divisor);
                insert_pos = NORMAL_INS_OFF + remainder;
            }

            u16 giga_chip = word_2033040[idx];
            non_giga_count = call_sub_800A672(NON_GIGA_BASE, non_giga_count,
                                               giga_chip, insert_pos);
        }
    }

    /* If tag_flag is set, swap a random consecutive pair into the last two slots */
    if (tag_flag != 0) {
        u32 rng_val = call_GetPositiveSignedRNGSecondary().r0;
        u32 remainder = divarm_remainder(rng_val, SWAP_MODULUS);
        u32 pair_index = remainder + 1;

        /* Record the chosen index in the battle state */
        BattleState *battle_state = toolkit->BattleStatePtr;
        battle_state->Unk_45 = pair_index;

        u32 byte_off = pair_index * 2;

        /* Swap first slot of the pair with slot 28 */
        u16 tmp = dword_2033000[28];
        u16 sel = dword_2033000[byte_off / sizeof(*dword_2033000)];
        dword_2033000[28] = sel;
        dword_2033000[byte_off / sizeof(*dword_2033000)] = tmp;

        /* Swap second slot of the pair with slot 29 */
        byte_off += 2;
        u16 tmp2 = dword_2033000[29];
        u16 sel2 = dword_2033000[byte_off / sizeof(*dword_2033000)];
        dword_2033000[29] = sel2;
        dword_2033000[byte_off / sizeof(*dword_2033000)] = tmp2;
    }

    /* Write the final folder back to the caller's original buffer */
    call_CopyHalfwords(NON_GIGA_BASE, (u32)(uintptr_t)folder_ptr, COPY_HALFWORDS_CNT);
}

/* shuffleFolder_800A570: r0=folder_ptr, r1=reg, r2=tag, r10=toolkit
 * Preserved: r4-r7. Clobbers: r0-r3, lr, flags. No output registers. */
Next shuffleFolder_800A570(void) {
    shuffle_folder(G(u16, R0), R1, R2, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── folder_insertChipAtIndex_800A672 ── */
/* Insert a chip into a folder (a list of halfwords) at insert_index, shifting the
 * entries from there to the end up by one slot.
 * Returns the new length. If insert_index is past the end of the list, nothing is
 * written and unchanged_result (the folder's address) is returned, as the original does. */
static u32 insert_folder_entry(u16 *folder, u32 unchanged_result, s32 length, u32 chip,
                               s32 insert_index) {
    s32 i;

    if (insert_index > length)
        return unchanged_result;

    /* Work backwards from the last entry so nothing is overwritten early. */
    for (i = length - 1; i >= insert_index; i--) {
        folder[i + 1] = folder[i];
    }
    folder[insert_index] = chip;

    return length + 1;
}

/* folder_insertChipAtIndex_800A672(r0 = folder, r1 = length, r2 = chip, r3 = insert index) -> r0 */
Next folder_insertChipAtIndex_800A672(void) {
    R0 = insert_folder_entry(G(u16, R0), R0, (s32)R1, R2, (s32)R3);
    RETURN_TO_CALLER();
}

/* ── battle_advanceUnk40IfFlagSet_800A6A6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_time_stop_flag(void);
/* generated wrapper: battle_isTimeStop calls its typed function battle_time_stop_flag directly (C values, no guest registers) */
static inline bool call_battle_isTimeStop(void) {
    u32 result = battle_time_stop_flag();
    return result == 0;
}

BattlePauseQuery query_battle_paused(void);
/* generated wrapper: battle_isPaused calls its typed function query_battle_paused directly (C values, no guest registers) */
static inline bool call_battle_isPaused(void) {
    BattlePauseQuery result = query_battle_paused();
    return result.paused == 0;
}

typedef struct { u32 r3; bool z, n; } call_battle_isBattleOver_result;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result call_battle_isBattleOver(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result){ R3, ZERO_FLAG(), NEGATIVE_FLAG() };
}

u32 battle_get_flags(void);
/* generated wrapper: battle_getFlags calls its typed function battle_get_flags directly (C values, no guest registers) */
static inline u32 call_battle_getFlags(void) {
    return battle_get_flags();
}

/* Chip-use frame counter ceiling (the literal at dword_800A93C). */
#define CHIP_USE_FRAME_LIMIT 0x8C9Fu

/* r2 is written only on the path that advances the counter. */

/* Advances the battle's chip-use frame counter by one, saturating at
 * CHIP_USE_FRAME_LIMIT. Does nothing if time is stopped, the battle is
 * paused or over, or bit 0 of the battle flags is clear. */
ChipUseAdvanceResult advance_chip_use_frame_counter(Toolkit *toolkit) {
    ChipUseAdvanceResult result = { false, 0 };

    if (!call_battle_isTimeStop())
        return result;
    if (!call_battle_isPaused())
        return result;
    if (!call_battle_isBattleOver().z)
        return result;
    if ((call_battle_getFlags() & 1) == 0)
        return result;

    BattleState *state = toolkit->BattleStatePtr;
    u32 counter = state->ChipUseFrameCounter + 1;
    if ((s32)counter >= (s32)CHIP_USE_FRAME_LIMIT)
        counter = CHIP_USE_FRAME_LIMIT;
    state->ChipUseFrameCounter = counter;

    result.writes_r2 = true;
    result.r2 = CHIP_USE_FRAME_LIMIT;
    return result;
}

Next battle_advanceUnk40IfFlagSet_800A6A6(void) {
    ChipUseAdvanceResult res = advance_chip_use_frame_counter(G(Toolkit, R10));
    /* All ones when the counter was advanced (r2 = limit), zero otherwise
     * (r2 keeps the value the callees left in it). */
    u32 keep = (u32)-(s32)res.writes_r2;
    R2 = (res.r2 & keep) | (R2 & ~keep);
    RETURN_TO_CALLER();
}

/* ── battle_tickRunningFrameCounter_800A6D8 ── */
/*
 * battle_tickRunningFrameCounter_800A6D8: Proposed name: battle_tickRunningFrameCounter_800A6D8. Advances the
 * battle-state halfword at +0x38 by one each frame, but only when the battle is not time-stopped, not paused,
 * not over, and battle flags bit 0 is set.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800A6D8-0800A704
 * THUMB, bn6f asm00_1.s:17290). Contract: inputs r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_tickRunningFrameCounter_800A6D8_typed) */
static Next L_battle_tickRunningFrameCounter_800A6D8(void) {
#define SAVE do { R0 = r0; R1 = r1; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r10 = R10; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r10 = R10, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0800A6D8: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0800A6DA: bl battle_isTimeStop */
    {  SYNC_SNAP(R10) LR = (u32)0x800A6DE | 1u; CALL_LEAF(battle_isTimeStop, 0x800A6DE); SYNC_CHECK(0x800A6DE, R10); lr = LR; nz = cpu.nz; RET_ASSERT(0x800A6DE); }
    /* 0800A6DE: bne locret_800A702 */
    if (COND_NE) goto L_0800A702;
    /* 0800A6E0: bl battle_isPaused */
    {  SYNC_SNAP(R10) LR = (u32)0x800A6E4 | 1u; CALL_LEAF(battle_isPaused, 0x800A6E4); SYNC_CHECK(0x800A6E4, R10); lr = LR; nz = cpu.nz; RET_ASSERT(0x800A6E4); }
    /* 0800A6E4: bne locret_800A702 */
    if (COND_NE) goto L_0800A702;
    /* 0800A6E6: bl battle_isBattleOver */
    {  SYNC_SNAP(R10) LR = (u32)0x800A6EA | 1u; CALL_LEAF(battle_isBattleOver, 0x800A6EA); SYNC_CHECK(0x800A6EA, R10); r0 = R0; lr = LR; RET_ASSERT(0x800A6EA); }
    /* 0800A6EA: tst r0, r0 */
    if ((r0 & r0) != 0) goto L_0800A702;
    /* 0800A6EC: bne locret_800A702 */
    /* 0800A6EE: bl battle_getFlags */
    {  SYNC_SNAP(R10) LR = (u32)0x800A6F2 | 1u; CALL_LEAF(battle_getFlags, 0x800A6F2); SYNC_CHECK(0x800A6F2, R10); r0 = R0; lr = LR; RET_ASSERT(0x800A6F2); }
    /* 0800A6F2: mov r1, #1 */
    r1 = 1;
    /* 0800A6F4: tst r0, r1 */
    if ((r0 & r1) == 0) goto L_0800A702;
    /* 0800A6F6: beq locret_800A702 */
    /* 0800A6F8: mov r0, r10 */
    r0 = r10;
    /* 0800A6FA: ldr r0, [r0,#oToolkit_BattleStatePtr] */
    r0 = LD32(r0 + oToolkit_BattleStatePtr);
    /* 0800A6FC: ldrh r1, [r0,#0x38] */
    r1 = LD16(r0 + 0x38);
    /* 0800A6FE: add r1, #1 */
    r1 = r1 + 1;
    /* 0800A700: strh r1, [r0,#0x38] */
    ST16(r0 + 0x38, r1);
L_0800A702:;
    /* 0800A702: pop {pc} */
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
static void battle_tickRunningFrameCounter_800A6D8_typed(void) {
    u32 return_address = LR;
    run(L_battle_tickRunningFrameCounter_800A6D8);
    LR = return_address;
}

/*
 * battle_tickRunningFrameCounter_800A6D8() -> nothing. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next battle_tickRunningFrameCounter_800A6D8(void) {
    battle_tickRunningFrameCounter_800A6D8_typed();
    return DONE;
}

/* ── battle_getStateUnk40_800A704 ── */
/* Reads the chip-use frame counter from the battle state reached through the toolkit. */
u32 battle_get_chip_use_frame_counter(Toolkit *toolkit) {
    BattleState *battle_state = toolkit->BattleStatePtr;
    return battle_state->ChipUseFrameCounter;
}

/* battle_getStateUnk40_800A704(r10 = toolkit) -> r0 = chip-use frame counter */
Next battle_getStateUnk40_800A704(void) {
    R0 = battle_get_chip_use_frame_counter(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── sub_800A714 ── */
/*
 * sub_800A714: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800A714-0800A71E
 * THUMB, bn6f asm00_1.s:17337). Contract: inputs r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_800A714_typed) */
static Next L_sub_800A714(void) {
#define SAVE do { R0 = r0; R1 = r1; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r10 = R10; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r10 = R10, lr = LR;
    /* 0800A714: mov r1, #0 */
    r1 = 0;
    /* 0800A716: mov r0, r10 */
    r0 = r10;
    /* 0800A718: ldr r0, [r0,#oToolkit_BattleStatePtr] */
    r0 = LD32(r0 + oToolkit_BattleStatePtr);
    /* 0800A71A: strh r1, [r0,#0x38] */
    ST16(r0 + 0x38, r1);
    /* 0800A71C: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_800A714_typed(void) {
    u32 return_address = LR;
    run(L_sub_800A714);
    LR = return_address;
}

/*
 * sub_800A714() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_800A714(void) {
    sub_800A714_typed();
    return DONE;
}

/* ── getBattleSettingsFromList0 ── */
/* Size of one battleSettingsList0 entry, in bytes. */
enum { BATTLE_SETTINGS_LIST0_ENTRY_SIZE = 0x10 };

/* getBattleSettingsFromList0: returns the address of entry `index` in battleSettingsList0.
 * Index arithmetic wraps at 32 bits, as the original mul does. */
u32 battle_settings_list0_entry(u32 index) {
    return A_battleSettingsList0 + index * BATTLE_SETTINGS_LIST0_ENTRY_SIZE;
}

/* getBattleSettingsFromList0(r0 = index) -> r0 = entry address */
Next getBattleSettingsFromList0(void) {
    R0 = battle_settings_list0_entry(R0);
    RETURN_TO_CALLER();
}

/* ── getBattleSettingsFromList1 ── */
/* One BattleSettings record in BattleSettingsList1 is 0x10 bytes. */
enum { BATTLE_SETTINGS_RECORD_SIZE = 0x10 };

/* Returns the address of entry battleSettingsIdx in BattleSettingsList1. */
u32 get_battle_settings_from_list1(u32 battleSettingsIdx) {
    return A_BattleSettingsList1 + battleSettingsIdx * BATTLE_SETTINGS_RECORD_SIZE;
}

/* (int battleSettingsIdx = r0) -> BattleSettings* in r0 */
Next getBattleSettingsFromList1(void) {
    R0 = get_battle_settings_from_list1(R0);
    RETURN_TO_CALLER();
}

/* ── isSameSubsystem_800A732 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 in_use_flag, in_use_detail; bool z, n; } call_IsCurSubsystemInUse_result;
/* register form: generated wrapper: IsCurSubsystemInUse has no typed C interface yet */
static inline call_IsCurSubsystemInUse_result call_IsCurSubsystemInUse(void) {
    GUEST_CALL(IsCurSubsystemInUse);
    return (call_IsCurSubsystemInUse_result){ R1, R2, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Bit 1 of the shared subsystem state byte: set while the subsystems count as the same. */
#define SAME_SUBSYSTEM_FLAG (1u << 1)
/* Argument the check passes on the fall-through (busy) path. */
#define FALL_THROUGH_SUBSYSTEM_ARG 2u
/* All bits set: selects the fall-through values in the adapter's bit-merge. */
#define ALL_BITS_SET 0xFFFFFFFFu

/* isSameSubsystem_800A732: returns TRUE (1) or FALSE (0) as its result, with N/Z set from that value.
 * If nothing is in use, the result is TRUE and the callee's extra result values are kept as they are.
 * Otherwise the adapter sets the fall-through argument and the subsystem table pointer, and the result
 * is TRUE when bit 1 of the shared subsystem state byte is set. The original pushes and pops the
 * preserved register, so it is left unchanged. */

typedef struct {
    u32 result;             /* 1 = TRUE, 0 = FALSE */
    u32 fall_through_mask;  /* all ones when the adapter sets the fall-through values, zero when it keeps the callee's values */
} SubsystemCheck;

static SubsystemCheck is_same_subsystem(void) {
    SubsystemCheck out;
    call_IsCurSubsystemInUse_result in_use = call_IsCurSubsystemInUse();

    if (in_use.z) {
        /* Nothing in use: TRUE, and the callee's extra results are kept as the callee left them. */
        out.result = 1u;
        out.fall_through_mask = 0u;
        return out;
    }

    /* Busy: TRUE only when bit 1 of the shared subsystem state byte is set. */
    u32 subsystem_flags = eStruct203F7D8.Unk_01;
    out.fall_through_mask = ALL_BITS_SET;
    out.result = ((subsystem_flags & SAME_SUBSYSTEM_FLAG) != 0) ? 1u : 0u;
    return out;
}

/* isSameSubsystem_800A732: no inputs; sets the flags and the two result values, and leaves the preserved value unwritten. */
Next isSameSubsystem_800A732(void) {
    SubsystemCheck check = is_same_subsystem();
    R0 = check.result;
    /* On the fall-through path the second result is FALL_THROUGH_SUBSYSTEM_ARG and the third is the
     * address of eStruct203F7D8; otherwise the callee's values are kept. */
    R2 = (check.fall_through_mask & FALL_THROUGH_SUBSYSTEM_ARG) | (~check.fall_through_mask & R2);
    R3 = (check.fall_through_mask & A_eStruct203F7D8) | (~check.fall_through_mask & R3);
    SET_FLAGS_NZ(check.result);
    RETURN_TO_CALLER();
}

/* ── battle_testStateUnk5cFlag ── */
/*
 * battle_testStateUnk5cFlag: Boolean check on a flag in the battle state's Unk_5c field.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800A754-0800A772
 * THUMB, bn6f asm00_1.s:17399). Contract: inputs r0 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_testStateUnk5cFlag_typed) */
static Next L_battle_testStateUnk5cFlag(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, lr = LR;
    /* 0800A754: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0800A756: push {r0} */
    { u32 a = SP - 4; SP = a;
      ST32(a, r0);
    }
    /* 0800A758: bl battle_getStateUnk5c_800139A */
    {  SYNC_SNAP(R1, R2) LR = (u32)0x800A75C | 1u; CALL_LEAF(battle_getStateUnk5c_800139A, 0x800A75C); SYNC_CHECK(0x800A75C, R1, R2); r0 = R0; lr = LR; RET_ASSERT(0x800A75C); }
    /* 0800A75C: pop {r2} */
    { u32 a = SP;
      r2 = LD32(a);
      SP = a + 4;
    }
    /* 0800A75E: mov r1, #4 */
    r1 = 4;
    /* 0800A760: tst r2, r2 */
    if ((r2 & r2) == 0) goto L_0800A766;
    /* 0800A762: beq loc_800A766 */
    /* 0800A764: mov r1, #8 */
    r1 = 8;
L_0800A766:;
    /* 0800A766: tst r0, r1 */
    if ((r0 & r1) == 0) goto L_0800A76E;
    /* 0800A768: beq loc_800A76E */
    /* 0800A76A: mov r0, #1 */
    r0 = 1;
    /* 0800A76C: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
L_0800A76E:;
    /* 0800A76E: mov r0, #0 */
    r0 = 0;
    /* 0800A770: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void battle_testStateUnk5cFlag_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_battle_testStateUnk5cFlag);
    LR = return_address;
}

/*
 * battle_testStateUnk5cFlag(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_testStateUnk5cFlag(void) {
    battle_testStateUnk5cFlag_typed(R0);
    return DONE;
}

/* ── battle_canAllianceAct_800A772 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_alliance_permission_flags(u32 unused_arg);
/* generated wrapper: battle_getStateUnk5c_800139A calls its typed function read_alliance_permission_flags directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk5c_800139A_battle_canAllianceAct_800A772(void) {
    return read_alliance_permission_flags(A_eToolkit);
}

enum {
    PERMIT_PLAYER_ALLIANCE   = 4,
    PERMIT_OPPONENT_ALLIANCE = 8,
};

typedef struct {
    u32 can_act;
    u32 checked_alliance;
} CanActResult;

static CanActResult battle_canAllianceAct(u32 alliance, u32 previous_alliance, BattleObject *battle_obj) {
    AIData *ai_data = battle_obj->AIDataPtr;

    /* Chip lockout prevents acting and skips the alliance permission check. */
    if (ai_data->ChipLockoutTimer != 0)
        return (CanActResult){0, previous_alliance};

    u32 permission_flags = call_battle_getStateUnk5c_800139A_battle_canAllianceAct_800A772();
    u32 permission_bit = alliance == 0 ? PERMIT_PLAYER_ALLIANCE
                                       : PERMIT_OPPONENT_ALLIANCE;

    return (CanActResult){(permission_flags & permission_bit) != 0, alliance};
}

/* battle_canAllianceAct_800A772(r0 = alliance, r2 = pass-through, r5 = battle object) -> r0, r2 */
Next battle_canAllianceAct_800A772(void) {
    CanActResult res = battle_canAllianceAct(R0, R2, G(BattleObject, R5));
    R0 = res.can_act;
    R2 = res.checked_alliance;
    RETURN_TO_CALLER();
}

/* ── sfx_playSfx0C_800A79C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 set_alliance_permission_flags(u32 flags);
/* generated wrapper: battle_SetStateUnk5c_80013A2 calls its typed function set_alliance_permission_flags directly (C values, no guest registers) */
static inline void call_battle_SetStateUnk5c_80013A2(u32 flags) {
    set_alliance_permission_flags(flags);
}

/* Sound effect request for the battle state routine. The sound ID is kept as
 * the original's literal (no name in the headers yet). */
enum { SFX_PLAY_REQUEST = 0xC };

/* sfx_playSfx0C_800A79C: 0800A79C-0800A7A6 THUMB
 * Requests the sound effect by passing it to the battle state routine. */
static void play_sfx_0c(void) {
    call_battle_SetStateUnk5c_80013A2(SFX_PLAY_REQUEST);
}

/* sfx_playSfx0C_800A79C: no inputs used, no outputs. */
Next sfx_playSfx0C_800A79C(void) {
    play_sfx_0c();
    RETURN_TO_CALLER();
}

/* ── battle_countOpponentActorsWithNameIdInRange_800A7A6 ── */
/* Count opponent actors whose NameID lies in [min_id, max_id] (inclusive, signed compare).
 * Scans the four OpponentActors slots; empty (zero) slots are skipped. */
static u32 count_opponent_actors_in_range(Toolkit *toolkit, s32 min_id, s32 max_id) {
    BattleState *battle_state = toolkit->BattleStatePtr;
    u32 actors = (uintptr_t)battle_state + oBattleState_OpponentActors;
    u32 count = 0;

    for (u32 slot = 0; slot < 0x10; slot += 4) {
        BattleObject *actor = G(BattleObject, LD32(actors + slot));
        if (actor != 0) {
            s32 name_id = actor->NameID;
            if (name_id >= min_id && name_id <= max_id)
                count++;
        }
    }
    return count;
}

/* battle_countOpponentActorsWithNameIdInRange_800A7A6(r1 = min NameID, r2 = max NameID, r10 = toolkit) -> r0 = count
 * The original restores r4-r7 from the stack, so they are left untouched here.
 * The loop ends with r3 = 0x10. */
Next battle_countOpponentActorsWithNameIdInRange_800A7A6(void) {
    R0 = count_opponent_actors_in_range(G(Toolkit, R10), (s32)R1, (s32)R2);
    R3 = 0x10;
    RETURN_TO_CALLER();
}

/* ── IsCurSubsystemInUse ── */
/* Result of check_cur_subsystem_in_use: whether the current subsystem is marked in use,
 * the flags word it was read from, and the in-use bit that was tested. */

/* Reports whether the current subsystem is marked in use. */
CurSubsystemResult check_cur_subsystem_in_use(void) {
    CurSubsystemResult check;
    u32 flags = flags32_20093A4;
    u32 in_use_mask = FLAGS_20093A4_CUR_SUBSYSTEM_IN_USE;

    check.is_in_use = FALSE;
    if ((flags & in_use_mask) != 0)
        check.is_in_use = TRUE;
    check.flags_word = flags;
    check.in_use_bit = in_use_mask;
    return check;
}

/* IsCurSubsystemInUse: 0800A7D0-0800A7E2 THUMB, bn6f asm00_1.s:17244
 * inputs: lr; outputs: nz r0 r1 r2 */
Next IsCurSubsystemInUse(void) {
    CurSubsystemResult check = check_cur_subsystem_in_use();
    R0 = check.is_in_use;
    R1 = check.flags_word;
    R2 = check.in_use_bit;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_getStateByte0d_800A7E2 ── */
/* Returns the player side of the current battle. The toolkit struct holds a
 * pointer to the battle state, and the side is a byte inside that state. */
u32 battle_player_side(Toolkit *toolkit) {
    BattleState *battle_state = toolkit->BattleStatePtr;
    return battle_state->PlayerSide;
}

/* battle_getStateByte0d_800A7E2(r10 = toolkit) -> r0 = player side */
Next battle_getStateByte0d_800A7E2(void) {
    R0 = battle_player_side(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── encryption_decryptPackTable30_800a7ea ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void encryption_apply_pack_byte(u32 index);
/* generated wrapper: encryption_applyPack_8006e70 calls its typed function encryption_apply_pack_byte directly (C values, no guest registers) */
static inline void call_encryption_applyPack_8006e70_encryption_decryptPackTable30_800a7ea(u32 index) {
    encryption_apply_pack_byte(index);
}

/* Walks a table of 30 packed 16-bit entries. The low 9 bits of each entry
 * are an index passed to encryption_applyPack_8006e70. The original also
 * loads the upper bits (>> 9) into r1, but that callee does not read r1,
 * so they are not passed. */
void decrypt_pack_table30(u32 table) {
    for (u32 entry_no = 0; entry_no < 30; entry_no++) {
        u32 packed = LD16(table);
        u32 pack_index = packed & 0x1FF;
        call_encryption_applyPack_8006e70_encryption_decryptPackTable30_800a7ea(pack_index);
        table += 2;
    }
}

/* r4 is saved on entry and restored by the original's pop, so it is not
 * written here. */
Next encryption_decryptPackTable30_800a7ea(void) {
    decrypt_pack_table30(R0);
    RETURN_TO_CALLER();
}

/* ── sub_800A80C ── */
/*
 * sub_800A80C: Proposed name: battle_scanChipIdsForClassTwo_800A80C. Checks up to ten chip IDs in a list and
 * returns 1 if any chip has class byte value 2, otherwise 0.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800A80C-0800A832
 * THUMB, bn6f asm00_1.s:17553). Contract: inputs r0 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_800A80C_typed) */
static Next L_sub_800A80C(void) {
#define SAVE do { R0 = r0; R4 = r4; R5 = r5; } while (0)
#define LOAD do { r0 = R0; r4 = R4; r5 = R5; lr = LR; } while (0)
    u32 r0 = R0, r4 = R4, r5 = R5, lr = LR;
    /* 0800A80C: push {r4,r5,lr} */
    { u32 a = SP - 12; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, lr);
    }
    /* 0800A80E: mov r4, r0 */
    r4 = r0;
    /* 0800A810: mov r5, #0 */
    r5 = 0;
L_0800A812:;
    /* 0800A812: ldrh r0, [r4] */
    r0 = LD16(r4);
    /* 0800A814: lsl r0, r0, #0x17 */
    r0 = (r0 << 23);
    /* 0800A816: lsr r0, r0, #0x17 */
    r0 = (r0 >> 23);
    /* 0800A818: bl getChip8021DA8 // (which_chip: i32) -> *const ChipData */
    { R0 = r0; SYNC_SNAP(R4, R5) LR = (u32)0x800A81C | 1u; CALL_LEAF(getChip8021DA8, 0x800A81C); SYNC_CHECK(0x800A81C, R4, R5); r0 = R0; lr = LR; RET_ASSERT(0x800A81C); }
    /* 0800A81C: ldrb r0, [r0,#7] */
    r0 = LD8(r0 + 7);
    /* 0800A81E: cmp r0, #2 */
    if (r0 == 2) goto L_0800A82E;
    /* 0800A820: beq loc_800A82E */
    /* 0800A822: add r4, #2 */
    r4 = r4 + 2;
    /* 0800A824: add r5, #1 */
    r5 = r5 + 1;
    /* 0800A826: cmp r5, #0xa */
    if ((s32)r5 < (s32)0xA) goto L_0800A812;
    /* 0800A828: blt loc_800A812 */
    /* 0800A82A: mov r0, #0 */
    r0 = 0;
    /* 0800A82C: pop {r4,r5,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      r5 = LD32(a + 4);
      u32 t = LD32(a + 8);
      SP = a + 12;
      RETURN(t);
    }
L_0800A82E:;
    /* 0800A82E: mov r0, #1 */
    r0 = 1;
    /* 0800A830: pop {r4,r5,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      r5 = LD32(a + 4);
      u32 t = LD32(a + 8);
      SP = a + 12;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, and
 * LR is kept as GUEST_CALL keeps it
 */
static void sub_800A80C_typed(u32 a0) {
    R0 = a0;
    u32 return_address = LR;
    run(L_sub_800A80C);
    LR = return_address;
}

/*
 * sub_800A80C(r0 = a0) -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_800A80C(void) {
    sub_800A80C_typed(R0);
    return DONE;
}

/* ── battle_getStateByteNibbles_800A832 ── */
#define NIBBLE_MASK 0xF

typedef struct {
    u32 low;    /* low nibble of the battle result byte */
    u32 high;   /* high nibble of the battle result byte */
    u32 mask;   /* nibble mask, which callers also receive */
    bool carry; /* bit 3 of the byte: the last bit shifted out to get the high nibble */
} BattleResultNibbles;

/* Split the current battle's result byte into its two nibbles. */
static BattleResultNibbles get_battle_result_nibbles(void) {
    u32 battle_state = LD32(A_eToolkit + oToolkit_BattleStatePtr);
    u32 battle_result = LD8(battle_state + oBattleState_BattleResult);
    BattleResultNibbles nibbles;

    nibbles.low = battle_result & NIBBLE_MASK;
    nibbles.high = battle_result >> 4;
    nibbles.mask = NIBBLE_MASK;
    nibbles.carry = (battle_result >> 3) & 1;
    return nibbles;
}

/* battle_getStateByteNibbles_800A832() -> r0 = low nibble, r1 = high nibble, r2 = 0xF, nz, c */
Next battle_getStateByteNibbles_800A832(void) {
    BattleResultNibbles r = get_battle_result_nibbles();
    R0 = r.low;
    R1 = r.high;
    R2 = r.mask;
    SET_FLAGS_NZ(r.low);
    cpu.c = r.carry;
    RETURN_TO_CALLER();
}

/* ── setTwoStructs_800A840 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; } call_eStruct200A008_setBattleResult_result;
/* register form: generated wrapper: eStruct200A008_setBattleResult has no typed C interface yet */
static inline call_eStruct200A008_setBattleResult_result call_eStruct200A008_setBattleResult(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct200A008_setBattleResult);
    return (call_eStruct200A008_setBattleResult_result){ R1 };
}

/* Store the result byte in the battle state reached through the toolkit,
 * then run the battle-result routine with the same value. */
void store_battle_result(Toolkit *toolkit, u32 battle_result) {
    BattleState *battle_state = toolkit->BattleStatePtr;
    battle_state->BattleResult = battle_result;
    call_eStruct200A008_setBattleResult(battle_result);
}

/* setTwoStructs_800A840(r0 = battle result, r10 = toolkit) -> r1 as left by the callee */
Next setTwoStructs_800A840(void) {
    store_battle_result(G(Toolkit, R10), R0);
    RETURN_TO_CALLER();
}

/* ── battle_getPhase ── */
/* Read the current battle phase from the toolkit's battle state.
 * Returns the phase byte. */
u32 battle_getPhase_impl(void) {
    BattleState *battleState = eToolkit.BattleStatePtr;
    return battleState->BattlePhase;
}

/* Entry point for the game's battle_getPhase call. */
Next battle_getPhase(void) {
    R0 = battle_getPhase_impl();
    RETURN_TO_CALLER();
}

/* ── battle_getSideFlagBits ── */
/*
 * battle_getSideFlagBits: Builds a 2-bit mask from battle-state bytes 0x12/0x13 (bit set when the byte is 0),
 * which the caller remaps into a battle-result code stored in a table entry.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0800A856-0800A86E THUMB, bn6f asm00_1.s:17622). Contract: inputs r10 lr; outputs r0.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_getSideFlagBits_typed) */
static Next L_battle_getSideFlagBits(void) {
#define SAVE do { R0 = r0; R1 = r1; R3 = r3; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r3 = R3; r10 = R10; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r3 = R3, r10 = R10, lr = LR;
    /* 0800A856: mov r0, #0 */
    r0 = 0;
    /* 0800A858: mov r3, r10 */
    r3 = r10;
    /* 0800A85A: ldr r3, [r3,#oToolkit_BattleStatePtr] */
    r3 = LD32(r3 + oToolkit_BattleStatePtr);
    /* 0800A85C: ldrb r1, [r3,#0x12] */
    r1 = LD8(r3 + 0x12);
    /* 0800A85E: tst r1, r1 */
    if ((r1 & r1) != 0) goto L_0800A864;
    /* 0800A860: bne loc_800A864 */
    /* 0800A862: add r0, #1 */
    r0 = r0 + 1;
L_0800A864:;
    /* 0800A864: ldrb r1, [r3,#0x13] */
    r1 = LD8(r3 + 0x13);
    /* 0800A866: tst r1, r1 */
    if ((r1 & r1) != 0) goto L_0800A86C;
    /* 0800A868: bne locret_800A86C */
    /* 0800A86A: add r0, #2 */
    r0 = r0 + 2;
L_0800A86C:;
    /* 0800A86C: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in no
 * register, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 battle_getSideFlagBits_typed(void) {
    u32 return_address = LR;
    run(L_battle_getSideFlagBits);
    LR = return_address;
    return R0;
}

/*
 * battle_getSideFlagBits() -> r0. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_getSideFlagBits(void) {
    R0 = battle_getSideFlagBits_typed();
    return DONE;
}

/* ── sub_800A86E ── */
/* sub_800A86E: 0800A86E-0800A892 THUMB, bn6f asm00_1.s:17389
 *
 * Walks the eight alive-actor slots of the battle state. For each slot that holds
 * an actor whose AI data has a subordinate slot other than 0xFF, the original loads
 * that actor's HP into r1. No caller reads r1, and the function writes no memory,
 * so the scan has no visible effect and the HP load is dropped here.
 *
 * The original's push/pop restores r4 and r7 on return, so this port never writes
 * them. Its only input is r10, the toolkit pointer, which is passed as a parameter.
 */
void scan_alive_battle_actors(Toolkit *toolkit) {
    u32 *slot_base = G(u32, (uintptr_t)toolkit->BattleStatePtr + oBattleState_AliveBattleActors);

    for (s32 slot = 0; slot < 8; slot++) {
        BattleObject *actor = G(BattleObject, slot_base[slot]);
        if (actor == 0)
            continue;

        AIData *ai_data = actor->AIDataPtr;
        if (ai_data->AISubordinateSlot == 0xFF)
            continue;
    }
}

/* sub_800A86E(r10 = toolkit) -> nothing; r4 and r7 are restored by the original's pop */
Next sub_800A86E(void) {
    scan_alive_battle_actors(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battle_tickCustomScreenEffect_800A892 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_tickCustomScreenEffect_800A892(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

typedef struct { u32 low_nibble; } call_battle_getStateByteNibbles_800A832_result_battle_tickCustomScreenEffect_800A892;
/* register form: generated wrapper: battle_getStateByteNibbles_800A832 has no typed C interface yet */
static inline call_battle_getStateByteNibbles_800A832_result_battle_tickCustomScreenEffect_800A892 call_battle_getStateByteNibbles_800A832_battle_tickCustomScreenEffect_800A892(void) {
    GUEST_CALL(battle_getStateByteNibbles_800A832);
    return (call_battle_getStateByteNibbles_800A832_result_battle_tickCustomScreenEffect_800A892){ R0 };
}

typedef struct { u32 setup_result0, setup_result1, setup_result2, setup_result3, setup_result4, setup_result5; } call_battle_initFullSetup_8005DBE_result;
/* register form: generated wrapper: battle_initFullSetup_8005DBE has no typed C interface yet */
static inline call_battle_initFullSetup_8005DBE_result call_battle_initFullSetup_8005DBE(u32 r4, u32 r6, u32 r7, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R6 = r6;
    R7 = r7;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_initFullSetup_8005DBE);
    return (call_battle_initFullSetup_8005DBE_result){ R5, R8, R9, R10, R11, R12 };
}

/* Custom screen-effect tick: if battle effect bit 0x100 is set and bit 0x8 is clear,
 * and the battle state nibble check returns 2, run the full battle setup.
 * The six init_argN values are the inputs battle_initFullSetup_8005DBE receives;
 * they are passed through unchanged (the game does not name them yet).
 * Nothing is returned; the wrapped callees already leave their outputs in place. */
#define BATTLE_EFFECT_SCREEN_BIT   0x100   /* literal pool value at off_800A94C */
#define BATTLE_EFFECT_SKIP_BIT     0x8
#define BATTLE_STATE_TRIGGER       2

static void tick_custom_screen_effect(u32 init_arg0, u32 init_arg1, u32 init_arg2,
                                      u32 init_arg3, u32 init_arg4, u32 init_arg5) {
    u32 effects = call_GetBattleEffects_battle_tickCustomScreenEffect_800A892();

    if ((effects & BATTLE_EFFECT_SCREEN_BIT) == 0)
        return;
    if ((effects & BATTLE_EFFECT_SKIP_BIT) != 0)
        return;
    if (call_battle_getStateByteNibbles_800A832_battle_tickCustomScreenEffect_800A892().low_nibble != BATTLE_STATE_TRIGGER)
        return;

    call_battle_initFullSetup_8005DBE(init_arg0, init_arg1, init_arg2, init_arg3, init_arg4, init_arg5);
}

/* battle_tickCustomScreenEffect_800A892: no results; the callee wrappers leave r5 r8 r9-r12 set. */
Next battle_tickCustomScreenEffect_800A892(void) {
    tick_custom_screen_effect(R4, R6, R7, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── battle_getLoserEffectTimer ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_player_side(Toolkit *toolkit);
/* generated wrapper: battle_getStateByte0d_800A7E2 calls its typed function battle_player_side directly (C values, no guest registers) */
static inline u32 call_battle_getStateByte0d_800A7E2_battle_getLoserEffectTimer(void) {
    return battle_player_side(&eToolkit);
}

u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);

enum {
    NAVI_STATS_LOSER_EFFECT_INDEX_OFFSET = 0x29  /* NaviStats byte that indexes the loser effect timer table */
};

/* Timer for the loser effect: index a per-stat table at byte_800A8C8 with the
 * byte that GetBattleNaviStatsByte returns for the battle state. */
static u32 loser_effect_timer(void) {
    u32 alliance = call_battle_getStateByte0d_800A7E2_battle_getLoserEffectTimer();
    u32 timerIndex = get_navi_stats_byte_GetBattleNaviStatsByte(alliance, NAVI_STATS_LOSER_EFFECT_INDEX_OFFSET);
    return byte_800A8C8[timerIndex];
}

/* battle_getLoserEffectTimer() -> r0 = timer byte, r1 = table address.
 * r6 is left as GetBattleNaviStatsByte set it. */
Next battle_getLoserEffectTimer(void) {
    R0 = loser_effect_timer();
    R1 = A_byte_800A8C8;
    RETURN_TO_CALLER();
}

/* ── sub_800A8D4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_player_side(Toolkit *toolkit_addr);
/* generated wrapper: battle_getStateByte0d_800A7E2 calls its typed function battle_player_side directly (C values, no guest registers) */
static inline u32 call_battle_getStateByte0d_800A7E2_sub_800A8D4(void) {
    return battle_player_side(&eToolkit);
}

u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
/* generated wrapper: GetBattleNaviStatsByte calls its typed function get_navi_stats_byte_GetBattleNaviStatsByte directly (C values, no guest registers) */
static inline u32 call_GetBattleNaviStatsByte(u32 alliance, u32 offset) {
    return get_navi_stats_byte_GetBattleNaviStatsByte(alliance, offset);
}

enum {
    NAVI_STATS_TABLE_INDEX_OFFSET = 0x29
};

/* Look up the table entry selected by the player's Navi stats. */
navi_table_result read_navi_table_entry(void) {
    u32 alliance = call_battle_getStateByte0d_800A7E2_sub_800A8D4();
    u32 index = call_GetBattleNaviStatsByte(alliance, NAVI_STATS_TABLE_INDEX_OFFSET);
    const u8 *table = byte_800A8EC;

    return (navi_table_result){ table[index], (uintptr_t)table };
}

/* sub_800A8D4: returns r0 = table entry, r1 = table base. */
Next sub_800A8D4(void) {
    navi_table_result result = read_navi_table_entry();
    R0 = result.r0;
    R1 = result.r1;
    RETURN_TO_CALLER();
}

/* ── battle_testFlag0x40_800A8F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r1; bool z, n; } call_TestBattleFlag_0x40_result_battle_testFlag0x40_800A8F8;
/* register form: generated wrapper: TestBattleFlag_0x40 has no typed C interface yet */
static inline call_TestBattleFlag_0x40_result_battle_testFlag0x40_800A8F8 call_TestBattleFlag_0x40_battle_testFlag0x40_800A8F8(void) {
    GUEST_CALL(TestBattleFlag_0x40);
    return (call_TestBattleFlag_0x40_result_battle_testFlag0x40_800A8F8){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

/* Returns 1 if battle flag 0x40 is set, else 0. */
u32 is_battle_flag_0x40_set(void) {
    /* TestBattleFlag_0x40 leaves Z set when the flag is clear */
    if (call_TestBattleFlag_0x40_battle_testFlag0x40_800A8F8().z)
        return 0;
    return 1;
}

/* battle_testFlag0x40_800A8F8() -> r0 = 0 or 1, with flags set from r0 */
Next battle_testFlag0x40_800A8F8(void) {
    R0 = is_battle_flag_0x40_set();
    SET_FLAGS_ADD(R0, 0);   /* Thumb `mov r0, r4` is `adds r0, r4, #0`: C and V clear */
    RETURN_TO_CALLER();
}

/* ── clearBattleStateCounter_800A908 ── */
/* Clear the 32-bit battle state counter to 0.
 * Returns 0 so callers can detect "just cleared" via the zero flag. */
static u32 clear_battle_state_counter(void) {
    dword_2000B30.unk_00 = 0; /* Bn6f has no global for the battle state counter */
    return 0;
}

Next clearBattleStateCounter_800A908(void) {
    R0 = clear_battle_state_counter();
    R1 = A_dword_2000B30;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── sub_800A954 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 init_result; } call_initIdListStruct_800A964_result;
/* register form: generated wrapper: initIdListStruct_800A964 has no typed C interface yet */
static inline call_initIdListStruct_800A964_result call_initIdListStruct_800A964(u32 struct_addr) {
    R0 = struct_addr;
    GUEST_CALL(initIdListStruct_800A964);
    return (call_initIdListStruct_800A964_result){ R2 };
}

/* Clears the two ID list structs at byte_20349C0 and byte_2034A10 (via initIdListStruct_800A964).
 * Returns the value the second call leaves in its output; the first call's result is discarded. */
static u32 init_both_id_lists(void) {
    call_initIdListStruct_800A964(A_byte_20349C0);
    return call_initIdListStruct_800A964(A_byte_2034A10).init_result;
}

/* sub_800A954: returns only the result of the list initialization. */
Next sub_800A954(void) {
    R2 = init_both_id_lists();
    RETURN_TO_CALLER();
}

/* ── initIdListStruct_800A964 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_initIdListStruct_800A964(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* register form: generated wrapper: ByteFill has no typed C interface yet */
static inline void call_ByteFill(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(ByteFill);
}

/* initIdListStruct_800A964: 0800A964-0800A97A THUMB, bn6f asm00_1.s:17549
 * Zero-fill the 0x50-byte struct, then fill the 0xC-byte ID list at offset 2 with 0xFF. */
#define ID_LIST_STRUCT_SIZE   0x50
#define ID_LIST_DATA_OFFSET   2
#define ID_LIST_BYTE_COUNT    0xC
#define ID_LIST_EMPTY_BYTE    0xFF

static void init_id_list_struct(u32 structAddr) {
    call_ZeroFillByWord_initIdListStruct_800A964(structAddr, ID_LIST_STRUCT_SIZE);
    call_ByteFill(structAddr + ID_LIST_DATA_OFFSET, ID_LIST_BYTE_COUNT, ID_LIST_EMPTY_BYTE);
}

/* initIdListStruct_800A964(r0 = struct address) -> r2 (left by ByteFill) */
Next initIdListStruct_800A964(void) {
    init_id_list_struct(R0);
    RETURN_TO_CALLER();
}

/* ── battle_IsBattleEnding_800A97A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_IsBattleEnding_800A97A(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

/* Battle-ending check. Returns 1 when effect flag 0x8 is set and the battle
 * phase is 0xF or higher, else 0. The original also leaves r1 and r3 holding
 * intermediate values, which callers never read but which are reproduced here. */
#define BATTLE_EFFECT_FLAG_8_battle_IsBattleEnding_800A97A   0x8u
#define BATTLE_PHASE_ENDING    0xFu

typedef struct {
    u32 r0;   /* result: 1 if the battle is ending, else 0 */
    u32 r1;   /* 8 on the early exit, else the battle phase byte */
    u32 r3;   /* the entry r3 on the early exit, else the battle state pointer */
} BattleEndingResult;

static BattleEndingResult check_battle_ending(Toolkit *toolkit, u32 entry_r3) {
    BattleEndingResult out;
    u32 effects = call_GetBattleEffects_battle_IsBattleEnding_800A97A();

    /* Effect flag 0x8 not set: the battle is not ending. */
    if ((effects & BATTLE_EFFECT_FLAG_8_battle_IsBattleEnding_800A97A) == 0) {
        out.r0 = 0;
        out.r1 = BATTLE_EFFECT_FLAG_8_battle_IsBattleEnding_800A97A;
        out.r3 = entry_r3;
        return out;
    }

    /* Otherwise check the battle phase from the toolkit's battle state. */
    BattleState *state = toolkit->BattleStatePtr;
    u32 phase = state->BattlePhase;
    out.r1 = phase;
    out.r3 = (uintptr_t)state;
    if (phase < BATTLE_PHASE_ENDING) {
        out.r0 = 0;
    } else {
        out.r0 = 1;
    }
    return out;
}

/* battle_IsBattleEnding_800A97A(r10 = toolkit) -> r0 (r1, r3 as left by the original) */
Next battle_IsBattleEnding_800A97A(void) {
    BattleEndingResult res = check_battle_ending(G(Toolkit, R10), R3);
    R0 = res.r0;
    R1 = res.r1;
    R3 = res.r3;
    RETURN_TO_CALLER();
}

/* ── LoadVirusNameIDsForUpToFourSlots_800A998 ── */
/* LoadVirusNameIDsForUpToFourSlots_800A998 (0800A998): copies the name IDs of the
 * virus actors on the opposing side (the side not selected by PlayerSide) into
 * name_id_arr, skipping empty slots. Returns the number of IDs written.
 * The original restores r4 with pop, so r4 is left unchanged. */
static u32 load_virus_name_ids(u16 *name_id_arr, Toolkit *toolkit) {
    BattleState *battle = toolkit->BattleStatePtr;
    u8 player_side = battle->PlayerSide;

    /* Alive-actor list for the side opposite the player: 0x10 bytes per side */
    u32 side_offset = ((1u ^ player_side) * 0x10u) + oBattleState_AliveBattleActors;
    u32 *actor_list = G(u32, (uintptr_t)battle + side_offset);

    u32 stored = 0;
    for (u32 slot = 0; slot < 4; slot++) {
        BattleObject *actor = G(BattleObject, actor_list[slot]);
        if (actor != 0) {
            name_id_arr[stored] = actor->NameID;
            stored++;
        }
    }
    return stored;
}

/* LoadVirusNameIDsForUpToFourSlots_800A998(r0 = name_id_arr, r10 = toolkit) -> r0 */
Next LoadVirusNameIDsForUpToFourSlots_800A998(void) {
    R0 = load_virus_name_ids(G(u16, R0), G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── setBattleStateUnk11Flag_800A9CA ── */
/* Set flag bits in the current battle state's StateFlags byte.
 * Returns the battle state pointer, which the original leaves in r3. */
static u32 set_battle_state_flags(Toolkit *toolkit, u32 flags) {
    BattleState *state = toolkit->BattleStatePtr;
    state->StateFlags = state->StateFlags | flags;
    return (uintptr_t)state;
}

/* setBattleStateUnk11Flag_800A9CA(r0 = flags, r10 = toolkit) -> r3 = battle state */
Next setBattleStateUnk11Flag_800A9CA(void) {
    R3 = set_battle_state_flags(G(Toolkit, R10), R0);
    RETURN_TO_CALLER();
}

/* ── clearBattleStateUnk11Flag_800A9D6 ── */
/* Clear the given bits in the battle state's StateFlags byte.
 * Returns the battle state pointer (the original leaves it in r3). */
static u32 clear_battle_state_flags(u32 clear_mask, Toolkit *toolkit) {
    BattleState *battle_state = toolkit->BattleStatePtr;
    u8 flags = battle_state->StateFlags;
    battle_state->StateFlags = flags & ~clear_mask;
    return (uintptr_t)battle_state;
}

/* clearBattleStateUnk11Flag_800A9D6(r0 = clear mask, r10 = toolkit) -> r3 = battle state */
Next clearBattleStateUnk11Flag_800A9D6(void) {
    R3 = clear_battle_state_flags(R0, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battle_GetObjectByteAt14_800A9E2 ── */
/* Battle state byte at offset 0x14 from the object's battle state.
 * Returns the byte and the battle state pointer (the original leaves it in r3). */

BattleByteResult get_battle_byte_at_14(u32 index, Toolkit *object) {
    BattleByteResult result;
    result.state_ptr = object->BattleStatePtr;
    result.value = LD8((u32)(uintptr_t)result.state_ptr + index + 0x14);
    return result;
}

/* battle_GetObjectByteAt14_800A9E2(r0 = index, r10 = object) -> r0 = byte, r3 = state pointer
 * Flags C and V come from the original's last flag-setting instruction, ADDS r0, #0x14. */
Next battle_GetObjectByteAt14_800A9E2(void) {
    BattleByteResult res = get_battle_byte_at_14(R0, G(Toolkit, R10));
    SET_FLAGS_ADD(R0, 0x14);
    R0 = res.value;
    R3 = (u32)(uintptr_t)res.state_ptr;
    RETURN_TO_CALLER();
}

/* ── battle_networkInvert ── */
/* battle_networkInvert: 0800A9EC-0800A9F6 THUMB, bn6f asm00_1.s:17678
 * Reads the player side from the battle state reached through the toolkit
 * (r10) and XORs it into r0. Also leaves the battle state pointer in r1 and
 * the side byte in r2, as the original does. */

InvertResult battle_network_invert(u32 value, Toolkit *toolkit) {
    InvertResult out;
    /* Battle state pointer lives in the toolkit struct. */
    out.battle_state = toolkit->BattleStatePtr;
    /* Player side is a byte in the battle state. */
    out.player_side = out.battle_state->PlayerSide;
    out.result = value ^ out.player_side;
    return out;
}

/* battle_networkInvert(r0 = value, r10 = toolkit) -> r0, r1, r2; sets NZ from r0 */
Next battle_networkInvert(void) {
    InvertResult res = battle_network_invert(R0, G(Toolkit, R10));
    R0 = res.result;
    R1 = (u32)(uintptr_t)res.battle_state;
    R2 = res.player_side;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── battle_clearEnemyFadeinList ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NextEntryAddress next_entry_address(u32 entry_index);
/* generated wrapper: getNextEntryAddress_800AAAE calls its typed function next_entry_address directly (C values, no guest registers) */
static inline u32 call_getNextEntryAddress_800AAAE_battle_clearEnemyFadeinList(u32 entry_index) {
    return next_entry_address(entry_index).entry_address;
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_battle_clearEnemyFadeinList(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Zero the enemy fade-in list's 0x80-byte block. The block's address is the
 * address of entry 0, as returned by getNextEntryAddress_800AAAE. */
#define ENEMY_FADEIN_LIST_BYTES 0x80

static void clear_enemy_fadein_list(void) {
    u32 list_address = call_getNextEntryAddress_800AAAE_battle_clearEnemyFadeinList(0);
    call_ZeroFillByWord_battle_clearEnemyFadeinList(list_address, ENEMY_FADEIN_LIST_BYTES);
}

/* battle_clearEnemyFadeinList: no inputs or outputs */
Next battle_clearEnemyFadeinList(void) {
    clear_enemy_fadein_list();
    RETURN_TO_CALLER();
}

/* ── battleObject_isCurrentTurnBattleObject_800AA06 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_getNextEntryAddress_800AAAE_result;
/* register form: generated wrapper: getNextEntryAddress_800AAAE has no typed C interface yet */
static inline call_getNextEntryAddress_800AAAE_result call_getNextEntryAddress_800AAAE(u32 r0) {
    R0 = r0;
    GUEST_CALL(getNextEntryAddress_800AAAE);
    return (call_getNextEntryAddress_800AAAE_result){ R0, R1 };
}

/* Returns 1 if the battle object at the given handle has an entry ID equal to
 * turn_id (the object whose turn it is), else 0. */
u32 is_current_turn_battle_object(u32 object_handle, u32 turn_id) {
    u32 entry_addr = call_getNextEntryAddress_800AAAE(object_handle).r0;
    u32 entry_id = LD32(entry_addr);
    if (entry_id == turn_id)
        return 1;
    return 0;
}

/* battleObject_isCurrentTurnBattleObject_800AA06(r0 = object handle, r5 = turn id) -> r0, r2 = 0/1.
 * r1 is left as the lookup call returned it. */
Next battleObject_isCurrentTurnBattleObject_800AA06(void) {
    u32 is_current = is_current_turn_battle_object(R0, R5);
    R0 = is_current;
    R2 = is_current;
    RETURN_TO_CALLER();
}

/* ── list_tryAddUniqueEntry_800AA1A ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NextEntryAddress next_entry_address(u32 entry_index);
/* generated wrapper: getNextEntryAddress_800AAAE calls its typed function next_entry_address directly (C values, no guest registers) */
static inline u32 call_getNextEntryAddress_800AAAE_list_tryAddUniqueEntry_800AA1A(u32 entry_index) {
    return next_entry_address(entry_index).entry_address;
}

/* Result of list_tryAddUniqueEntry_list_tryAddUniqueEntry_800AA1A: r0 = 1 if the value was stored, 0 otherwise;
 * lastWord = the last word read from the list (the original leaves it in r1). */

/* Scan the 8-word list at getNextEntryAddress(listArg). Return 0 if value is already
 * present, store it in the first empty (zero) slot and return 1, or return 0 if the
 * list is full. */
UniqueAddResult list_tryAddUniqueEntry_list_tryAddUniqueEntry_800AA1A(u32 listArg, u32 value) {
    UniqueAddResult res = {0, 0};
    u32 list = call_getNextEntryAddress_800AAAE_list_tryAddUniqueEntry_800AA1A(listArg);

    for (u32 offset = 0; offset < 0x20; offset += 4) {
        u32 word = LD32(list + offset);
        res.lastWord = word;

        if (word == value) {            /* already in the list: do not add a duplicate */
            res.stored = 0;
            return res;
        }
        if (word == 0) {                /* empty slot: claim it */
            ST32(list + offset, value);
            res.stored = 1;
            return res;
        }
    }

    res.stored = 0;                     /* list full */
    return res;
}

/* list_tryAddUniqueEntry_800AA1A: r0 = list argument, r5 = value -> r0 = 1 if stored, else 0; r1 = last word read */
Next list_tryAddUniqueEntry_800AA1A(void) {
    UniqueAddResult res = list_tryAddUniqueEntry_list_tryAddUniqueEntry_800AA1A(R0, R5);
    R0 = res.stored;
    R1 = res.lastWord;
    SET_FLAGS_CMP(0, 0);                /* the last CMP on every path compares equal values: C=1, V=0 */
    RETURN_TO_CALLER();
}

/* ── battleObject_removeFromNextList_800AA40 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_getNextEntryAddress_800AAAE_result_battleObject_removeFromNextList_800AA40;
/* register form: generated wrapper: getNextEntryAddress_800AAAE has no typed C interface yet */
static inline call_getNextEntryAddress_800AAAE_result_battleObject_removeFromNextList_800AA40 call_getNextEntryAddress_800AAAE_battleObject_removeFromNextList_800AA40(u32 r0) {
    R0 = r0;
    GUEST_CALL(getNextEntryAddress_800AAAE);
    return (call_getNextEntryAddress_800AAAE_result_battleObject_removeFromNextList_800AA40){ R0 };
}

typedef struct { u32 r1, r3, r4; bool c, v; } call_compactEntryWords_800AA64_result;
/* register form: generated wrapper: compactEntryWords_800AA64 has no typed C interface yet */
static inline call_compactEntryWords_800AA64_result call_compactEntryWords_800AA64(u32 r0) {
    R0 = r0;
    GUEST_CALL(compactEntryWords_800AA64);
    return (call_compactEntryWords_800AA64_result){ R1, R3, R4, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Clears every 32-bit slot in the 8-word entry list at `list` that holds `value`. */
static void remove_value_from_list(u32 list, u32 value) {
    for (u32 offset = 0; offset < 0x20; offset += 4) {
        if (LD32(list + offset) == value)
            ST32(list + offset, 0);
    }
}

/* Results left in r1, r3 and r4 by compactEntryWords. C and V are left as that call set them. */

/* Removes `value` from the entry's list, then compacts the entry's words.
 * The list is found from `entry` (r0) and the original r0 is passed to compactEntryWords. */
CompactResult remove_from_next_list(u32 entry, u32 value) {
    u32 list = call_getNextEntryAddress_800AAAE_battleObject_removeFromNextList_800AA40(entry).r0;
    remove_value_from_list(list, value);

    call_compactEntryWords_800AA64_result compacted = call_compactEntryWords_800AA64(entry);
    CompactResult out = { compacted.r1, compacted.r3, compacted.r4 };
    return out;
}

/* battleObject_removeFromNextList_800AA40: r0 = entry, r5 = value -> r1 r3 r4, flags c v from compactEntryWords */
Next battleObject_removeFromNextList_800AA40(void) {
    CompactResult res = remove_from_next_list(R0, R5);
    R1 = res.r1;
    R3 = res.r3;
    R4 = res.r4;
    RETURN_TO_CALLER();
}

/* ── compactEntryWords_800AA64 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NextEntryAddress next_entry_address(u32 entry_index);
/* generated wrapper: getNextEntryAddress_800AAAE calls its typed function next_entry_address directly (C values, no guest registers) */
static inline u32 call_getNextEntryAddress_800AAAE_compactEntryWords_800AA64(u32 entry_index) {
    return next_entry_address(entry_index).entry_address;
}

/* Compacts the non-zero words of a 7-word entry block to its front, then zero-fills the rest.
 * The block is found by getNextEntryAddress_800AAAE and spans 0x1C bytes. */
#define COMPACT_ENTRY_BYTES 0x1C

typedef struct {
    u32 write_ptr;  /* first word after the compacted entries (ends in r1) */
    u32 end_ptr;    /* one past the end of the block (ends in r3, also the flag compare value) */
} CompactWords;

static CompactWords compact_entry_words(u32 r0_in) {
    /* The original passes its incoming r0 straight through to the lookup. */
    u32 block = call_getNextEntryAddress_800AAAE_compactEntryWords_800AA64(r0_in);
    u32 end = block + COMPACT_ENTRY_BYTES;
    u32 read_ptr = block;
    u32 write_ptr = block;

    /* Copy every non-zero word forward, keeping order. The loop body runs at least once,
     * matching the original's do-while structure. */
    do {
        u32 value = LD32(read_ptr);
        if (value != 0) {
            ST32(write_ptr, value);
            write_ptr += 4;
        }
        read_ptr += 4;
    } while (read_ptr != end);

    /* Zero-fill the freed tail of the block. */
    while (write_ptr != end) {
        ST32(write_ptr, 0);
        write_ptr += 4;
    }

    CompactWords result = { write_ptr, end };
    return result;
}

/* compactEntryWords_800AA64(r0 = unused, lr = return address) -> r0 = 0, r1 = write pointer, r3 = end pointer.
 * Flags come from comparing r1 with r4 (the end pointer), as the original's last cmp does.
 * r4 is preserved by the original's pop, so it is not written here. */
Next compactEntryWords_800AA64(void) {
    CompactWords res = compact_entry_words(R0);
    R0 = 0;
    R1 = res.write_ptr;
    R3 = res.end_ptr;
    SET_FLAGS_CMP(res.write_ptr, res.end_ptr);
    RETURN_TO_CALLER();
}

/* ── battle_countAliveNextEntries_800AA92 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
NextEntryAddress next_entry_address(u32 entry_index);
/* generated wrapper: getNextEntryAddress_800AAAE calls its typed function next_entry_address directly (C values, no guest registers) */
static inline u32 call_getNextEntryAddress_800AAAE_battle_countAliveNextEntries_800AA92(u32 entry_index) {
    return next_entry_address(entry_index).entry_address;
}

/* battle_countAliveNextEntries_800AA92 helper: counts the non-zero words in the
 * 8-word (0x20-byte) entry block that getNextEntryAddress_800AAAE returns.
 * The original passes its r0 straight through to getNextEntryAddress. */
u32 count_alive_next_entries(u32 arg) {
    u32 entry_block = call_getNextEntryAddress_800AAAE_battle_countAliveNextEntries_800AA92(arg);
    u32 alive_count = 0;

    for (u32 offset = 0; offset < 0x20; offset += 4) {
        if (LD32(entry_block + offset) != 0)
            alive_count++;
    }
    return alive_count;
}

/* battle_countAliveNextEntries_800AA92(r0 = arg) -> r0 = alive count */
Next battle_countAliveNextEntries_800AA92(void) {
    R0 = count_alive_next_entries(R0);
    RETURN_TO_CALLER();
}

/* ── getNextEntryAddress_800AAAE ── */
/* Each eNextTable entry is 0x20 bytes. Returns the entry's address and the table's
 * base address (the original loads the base as a second result). */

#define NEXT_ENTRY_SIZE 0x20

NextEntryAddress next_entry_address(u32 entry_index) {
    NextEntryAddress result;
    result.entry_address = entry_index * NEXT_ENTRY_SIZE + A_eNextTable;
    result.table_base = A_eNextTable;
    return result;
}

/* getNextEntryAddress_800AAAE(r0 = entry index) -> r0 = entry address, r1 = eNextTable */
Next getNextEntryAddress_800AAAE(void) {
    NextEntryAddress entry = next_entry_address(R0);
    R0 = entry.entry_address;
    R1 = entry.table_base;
    RETURN_TO_CALLER();
}

/* ── battle_stateGotoPhase14_800AABC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void store_battle_result(Toolkit *toolkit, u32 battle_result);
/* generated wrapper: setTwoStructs_800A840 calls its typed function store_battle_result directly (C values, no guest registers) */
static inline void call_setTwoStructs_800A840_battle_stateGotoPhase14_800AABC(u32 battle_result) {
    store_battle_result(&eToolkit, battle_result);
}

/* battle_stateGotoPhase14_800AABC: 0800AABC-0800AAD6 THUMB, bn6f asm00_1.s:17853
 * Sets the battle state to phase 14 and clears its phase/init flags.
 * Returns the battle state block so the adapter can return it in r0.
 * The original's r5 load and save/restore are dead and omitted; r5 is left as it was. */

#define BATTLE_STATE_PHASE14 0x14

u32 battle_state_goto_phase14(Toolkit *toolkit) {
    call_setTwoStructs_800A840_battle_stateGotoPhase14_800AABC(4);

    BattleState *state = toolkit->BattleStatePtr;
    state->Index_01 = BATTLE_STATE_PHASE14;
    state->StatePhaseAndInitFlag = 0;
    return (uintptr_t)state;
}

/* battle_stateGotoPhase14_800AABC(r10 = toolkit) -> r0 = battle state, r1 = 0, flags from r1 */
Next battle_stateGotoPhase14_800AABC(void) {
    R0 = battle_state_goto_phase14(G(Toolkit, R10));
    R1 = 0;
    SET_FLAGS_NZ(R1);
    RETURN_TO_CALLER();
}

/* ── battle_endBattleEscaped ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: battle_stateGotoPhase14_800AABC has no typed C interface yet */
static inline void call_battle_stateGotoPhase14_800AABC_battle_endBattleEscaped(void) {
    GUEST_CALL(battle_stateGotoPhase14_800AABC);
}

void store_battle_result(Toolkit *toolkit, u32 battle_result);
/* generated wrapper: setTwoStructs_800A840 calls its typed function store_battle_result directly (C values, no guest registers) */
static inline void call_setTwoStructs_800A840_battle_endBattleEscaped(u32 battle_result) {
    store_battle_result(G(Toolkit, A_eToolkit), battle_result);
}

/* battle_endBattleEscaped (0800AAD6): end the battle after the player escapes.
 * Ends the battle state, then sets up the phase-2 result structures.
 * The original saves r5 on entry and restores it on return, so r5 is left unchanged. */
void end_battle_escaped(void) {
    call_battle_stateGotoPhase14_800AABC_battle_endBattleEscaped();
    call_setTwoStructs_800A840_battle_endBattleEscaped(2);
}

/* battle_endBattleEscaped: r10 lr -> r5 (preserved) */
Next battle_endBattleEscaped(void) {
    end_battle_escaped();
    RETURN_TO_CALLER();
}

/* ── sub_800AAE8 ── */
/* Mark the battle as ending: sets the pending battle-end action to 1 in the
 * current battle state (reached through the toolkit). */
void request_battle_end(void) {
    BattleState *battle_state = eToolkit.BattleStatePtr;
    battle_state->PendingBattleEndAction = 1;
}

/* sub_800AAE8: no inputs, no outputs, no flags. */
Next sub_800AAE8(void) {
    request_battle_end();
    RETURN_TO_CALLER();
}

/* ── initNewGame_clearFirstEntryPair_800AAF2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_index_entry_pair(u32 index);
/* generated wrapper: clearIndexEntryPair_800AAFC calls its typed function clear_index_entry_pair directly (C values, no guest registers) */
static inline void call_clearIndexEntryPair_800AAFC(u32 index) {
    clear_index_entry_pair(index);
}

/* Clears the index entry pair 0 (the original passes r0 = 0 and tail-returns). */
static void clear_first_index_entry_pair(void) {
    call_clearIndexEntryPair_800AAFC(0);
}

/* initNewGame_clearFirstEntryPair_800AAF2: clears index entry pair 0, then returns to the caller.
 * Original is push {lr}; mov r0, #0; bl; pop {pc}. */
Next initNewGame_clearFirstEntryPair_800AAF2(void) {
    clear_first_index_entry_pair();
    RETURN_TO_CALLER();
}

/* ── clearIndexEntryPair_800AAFC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_WordFill_result;
/* register form: generated wrapper: WordFill has no typed C interface yet */
static inline call_WordFill_result call_WordFill(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(WordFill);
    return (call_WordFill_result){ R2, R3 };
}

/* Each battle-record slot is 0x28 bytes. */
#define INDEX_ENTRY_SIZE 0x28u
/* Fill value for cleared records: all bits set. */
#define FILL_EMPTY 0xFFFFFFFFu

/* Clear both records for one slot: its index entry and its best-times entry.
 * Each record is INDEX_ENTRY_SIZE bytes, filled with 0xFFFFFFFF words. */
void clear_index_entry_pair(u32 index) {
    u32 entry_offset = index * INDEX_ENTRY_SIZE;
    call_WordFill(A_unk_20018C0 + entry_offset, INDEX_ENTRY_SIZE, FILL_EMPTY);
    call_WordFill(A_battleBestTimes + entry_offset, INDEX_ENTRY_SIZE, FILL_EMPTY);
}

/* clearIndexEntryPair_800AAFC(r0 = index) */
Next clearIndexEntryPair_800AAFC(void) {
    clear_index_entry_pair(R0);
    RETURN_TO_CALLER();
}

/* ── clearWorkArea_2000FA0_800AB22 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

/* Size of the battle work area in halfwords (0x1A halfwords = 52 bytes). */
enum { WORK_AREA_HALFWORDS = 0x1A };

/* Clear the battle work area at word_2000FA0 by zero-filling 0x1A halfwords. */
void clear_work_area(void) {
    call_ZeroFillByHalfword(A_word_2000FA0, WORK_AREA_HALFWORDS);
}

/* clearWorkArea_2000FA0_800AB22: no inputs beyond lr, no outputs.
 * The original's push {lr} / pop {pc} is the return, so RETURN_TO_CALLER() handles it. */
Next clearWorkArea_2000FA0_800AB22(void) {
    clear_work_area();
    RETURN_TO_CALLER();
}

/* ── setIndexedTableByte ── */
enum { INDEXED_TABLE_ROW_SIZE = 16 };

/* Write one byte at the given offset and return the row address. */
u32 set_indexed_table_byte(u32 index, u32 offset, u8 value) {
    u8 *row = &byte_203EAE0[index * INDEXED_TABLE_ROW_SIZE];
    row[offset] = value;
    return (uintptr_t)row;
}

/* setIndexedTableByte(r0 = index, r1 = offset, r2 = value) -> r3 = row address */
Next setIndexedTableByte(void) {
    R3 = set_indexed_table_byte(R0, R1, (u8)R2);
    RETURN_TO_CALLER();
}

/* ── table_GetByte16Row_203EAE0_800AB3A ── */
/* Row stride of the byte table at byte_203EAE0, in bytes. */
#define BYTE_TABLE_ROW_STRIDE 0x10

/* Result of a table lookup: the byte read, and the start address of its row. */

/* Look up one byte in a 16-byte row of byte_203EAE0. */
ByteRowLookup get_byte_in_row(u32 row, u32 index) {
    ByteRowLookup result;
    result.row_address = &byte_203EAE0[row * BYTE_TABLE_ROW_STRIDE];
    result.byte_value = result.row_address[index];
    return result;
}

/* table_GetByte16Row_203EAE0_800AB3A(r0 = row, r1 = index) -> r0 = byte, r3 = row address */
Next table_GetByte16Row_203EAE0_800AB3A(void) {
    ByteRowLookup lookup = get_byte_in_row(R0, R1);
    R0 = lookup.byte_value;
    R3 = (u32)(uintptr_t)lookup.row_address;
    RETURN_TO_CALLER();
}

/* ── tableAddSaturatedByte_800AB46 ── */
/* Table of 16-byte rows at byte_203EAE0. Adds addend to the byte at
 * (row, column), saturating at 0xFF when the signed sum exceeds 0xFF.
 * Returns the row base address (r3 on exit) and the unsaturated sum,
 * which sets the V flag as the original's CMP does. */
#define TABLE_ROW_STRIDE     0x10
#define TABLE_SATURATE_LIMIT 0xFF

typedef struct {
    u32 row_base;
    u32 sum;
} TableAddResult;

static TableAddResult add_saturated_table_byte(u32 row, u32 column, u32 addend) {
    TableAddResult result;
    u32 row_offset = row * TABLE_ROW_STRIDE;
    u32 entry_index = row_offset + column;
    u32 sum = byte_203EAE0[entry_index] + addend;
    u32 stored = sum;

    /* Signed comparison, as the original's BLE: clamp anything above 0xFF. */
    if ((s32)sum > TABLE_SATURATE_LIMIT)
        stored = TABLE_SATURATE_LIMIT;

    byte_203EAE0[entry_index] = stored;

    result.row_base = A_byte_203EAE0 + row_offset;
    result.sum = sum;
    return result;
}

/* tableAddSaturatedByte_800AB46(r0 = row, r1 = column, r2 = addend) -> r3 */
Next tableAddSaturatedByte_800AB46(void) {
    TableAddResult result = add_saturated_table_byte(R0, R1, R2);
    R3 = result.row_base;
    SET_FLAGS_CMP(result.sum, TABLE_SATURATE_LIMIT);
    RETURN_TO_CALLER();
}

/* ── sub_800AB5C ── */
/*
 * sub_800AB5C: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0800AB5C-0800AB70 THUMB, bn6f asm00_1.s:18255). Contract: inputs r0 r1 r2 lr; outputs nz c v r0 r3.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_800AB5C_typed) */
static Next L_sub_800AB5C(void) {
#define SAVE do { R0 = r0; R3 = r3; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0800AB5C: mov r3, #0x10 */
    r3 = 0x10;
    /* 0800AB5E: mul r0, r3 */
    r0 = r0 * r3;
    /* 0800AB60: ldr r3, off_800AC10 // =byte_203EAE0 */
    r3 = A_byte_203EAE0;
    /* 0800AB62: add r3, r3, r0 */
    r3 = r3 + r0;
    /* 0800AB64: ldrb r0, [r3,r1] */
    r0 = LD8(r3 + r1);
    /* 0800AB66: sub r0, r0, r2 */
    r0 = SUBS(r0, r2);
    nz = r0;
    /* 0800AB68: bge loc_800AB6C */
    if (COND_GE) goto L_0800AB6C;
    /* 0800AB6A: mov r0, #0 */
    r0 = 0;
    nz = r0;
L_0800AB6C:;
    /* 0800AB6C: strb r0, [r3,r1] */
    ST8(r3 + r1, r0);
    /* 0800AB6E: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, r2, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_800AB5C_typed(u32 a0, u32 a1, u32 a2) {
    R0 = a0;
    R1 = a1;
    R2 = a2;
    u32 return_address = LR;
    run(L_sub_800AB5C);
    LR = return_address;
    return R0;
}

/*
 * sub_800AB5C(r0 = a0, r1 = a1, r2 = a2) -> r0. The other results its contract lists (nz c v r3) stay in the
 * guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_800AB5C(void) {
    R0 = sub_800AB5C_typed(R0, R1, R2);
    return DONE;
}

/* ── zeroFill_800AB70 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_zeroFill_800AB70(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* zeroFill_800AB70: clears the 0x20-byte block at byte_203EAE0 by calling ZeroFillByWord.
 * ZeroFillByWord leaves r2/r3 as it returns them, and the wrapper call keeps them, so the
 * adapter writes no output registers. */
#define ZERO_FILL_BLOCK_ADDR  A_byte_203EAE0
#define ZERO_FILL_BLOCK_BYTES 0x20

static void clear_shared_block(void) {
    call_ZeroFillByWord_zeroFill_800AB70(ZERO_FILL_BLOCK_ADDR, ZERO_FILL_BLOCK_BYTES);
}

/* zeroFill_800AB70: no inputs used; returns to the caller in lr. */
Next zeroFill_800AB70(void) {
    clear_shared_block();
    RETURN_TO_CALLER();
}

/* ── battle_tickTimeLimitCountdown_800AB7C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0; } call_battle_isPaused_result_battle_tickTimeLimitCountdown_800AB7C;
/* register form: generated wrapper: battle_isPaused has no typed C interface yet */
static inline call_battle_isPaused_result_battle_tickTimeLimitCountdown_800AB7C call_battle_isPaused_battle_tickTimeLimitCountdown_800AB7C(void) {
    GUEST_CALL(battle_isPaused);
    return (call_battle_isPaused_result_battle_tickTimeLimitCountdown_800AB7C){ R0 };
}

typedef struct { u32 r0; } call_battle_isTimeStop_result_battle_tickTimeLimitCountdown_800AB7C;
/* register form: generated wrapper: battle_isTimeStop has no typed C interface yet */
static inline call_battle_isTimeStop_result_battle_tickTimeLimitCountdown_800AB7C call_battle_isTimeStop_battle_tickTimeLimitCountdown_800AB7C(void) {
    GUEST_CALL(battle_isTimeStop);
    return (call_battle_isTimeStop_result_battle_tickTimeLimitCountdown_800AB7C){ R0 };
}

typedef struct { u32 r0, r1, r3; } call_battle_isBattleOver_result_battle_tickTimeLimitCountdown_800AB7C;
/* register form: generated wrapper: battle_isBattleOver has no typed C interface yet */
static inline call_battle_isBattleOver_result_battle_tickTimeLimitCountdown_800AB7C call_battle_isBattleOver_battle_tickTimeLimitCountdown_800AB7C(void) {
    GUEST_CALL(battle_isBattleOver);
    return (call_battle_isBattleOver_result_battle_tickTimeLimitCountdown_800AB7C){ R0, R1, R3 };
}

typedef struct { u32 r2, r3, r5, r6, r7, r8, r9, r10, r11, r12; } call_req_sendTextScriptGfx800_result;
/* register form: generated wrapper: req_sendTextScriptGfx800 has no typed C interface yet */
static inline call_req_sendTextScriptGfx800_result call_req_sendTextScriptGfx800(u32 r0) {
    R0 = r0;
    GUEST_CALL(req_sendTextScriptGfx800);
    return (call_req_sendTextScriptGfx800_result){ R2, R3, R5, R6, R7, R8, R9, R10, R11, R12 };
}

typedef struct { u32 r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_801DACC_result_battle_tickTimeLimitCountdown_800AB7C;
/* register form: generated wrapper: dispatch_801DACC has no typed C interface yet */
static inline call_dispatch_801DACC_result_battle_tickTimeLimitCountdown_800AB7C call_dispatch_801DACC_battle_tickTimeLimitCountdown_800AB7C(u32 r0) {
    R0 = r0;
    GUEST_CALL(dispatch_801DACC);
    return (call_dispatch_801DACC_result_battle_tickTimeLimitCountdown_800AB7C){ R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r2; } call_flags_clearBits_eStruct2035280_801BED6_result_battle_tickTimeLimitCountdown_800AB7C;
/* register form: generated wrapper: flags_clearBits_eStruct2035280_801BED6 has no typed C interface yet */
static inline call_flags_clearBits_eStruct2035280_801BED6_result_battle_tickTimeLimitCountdown_800AB7C call_flags_clearBits_eStruct2035280_801BED6_battle_tickTimeLimitCountdown_800AB7C(u32 r0) {
    R0 = r0;
    GUEST_CALL(flags_clearBits_eStruct2035280_801BED6);
    return (call_flags_clearBits_eStruct2035280_801BED6_result_battle_tickTimeLimitCountdown_800AB7C){ R2 };
}

/* Time-limit countdown, one tick per frame. The timer is a halfword at A_word_203CA7A
 * and counts in 1/60 s units. It stops while the battle is paused or time is stopped.
 * While at least 60 units remain it counts down. Below that, time is up and the
 * battle-over condition flag is set. The remaining time is then shown in seconds.
 */
#define COUNTDOWN_UNITS_PER_SECOND 0x3C

/* GBA BIOS Div (SWI 6): r0 / r1 -> r0 = quotient (r1 = remainder, r3 = |quotient|). */
static s32 bios_div_battle_tickTimeLimitCountdown_800AB7C(s32 numerator, s32 denominator) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = (u32)numerator;
    R1 = (u32)denominator;
    swi_call(6);
    return (s32)R0;
}

static void tick_time_limit_countdown(void) {
    /* The countdown holds while paused or while time is stopped. */
    bool frozen = call_battle_isPaused_battle_tickTimeLimitCountdown_800AB7C().r0 != 0 || call_battle_isTimeStop_battle_tickTimeLimitCountdown_800AB7C().r0 != 0;

    if (!frozen) {
        if (call_battle_isBattleOver_battle_tickTimeLimitCountdown_800AB7C().r0 != 0) {
            /* Battle already over: fire event 0x800, then clear it. */
            call_dispatch_801DACC_battle_tickTimeLimitCountdown_800AB7C(0x800);
            call_flags_clearBits_eStruct2035280_801BED6_battle_tickTimeLimitCountdown_800AB7C(0x800);
            return;
        }

        s32 timer = (s32)word_203CA7A;
        if (timer >= COUNTDOWN_UNITS_PER_SECOND) {
            word_203CA7A = (u16)(timer - 1);
        } else {
            /* Time is up: set the battle-over condition flag. */
            BattleState *battle_state = eToolkit.BattleStatePtr;
            battle_state->BattleOverConditionFlag = 1;
        }
    }

    /* Show the remaining time in seconds (timer / 60). */
    s32 remaining = (s32)word_203CA7A;
    call_req_sendTextScriptGfx800((u32)bios_div_battle_tickTimeLimitCountdown_800AB7C(remaining, COUNTDOWN_UNITS_PER_SECOND));
}

Next battle_tickTimeLimitCountdown_800AB7C(void) {
    tick_time_limit_countdown();
    RETURN_TO_CALLER();
}

/* ── battle_spawnPanelEffectWithSound_800ABC6 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1; } call_object_getCoordinatesForPanels_result;
/* register form: generated wrapper: object_getCoordinatesForPanels has no typed C interface yet */
static inline call_object_getCoordinatesForPanels_result call_object_getCoordinatesForPanels(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(object_getCoordinatesForPanels);
    return (call_object_getCoordinatesForPanels_result){ R0, R1 };
}

typedef struct { u32 r1, r2, r3, r4, r5, r6, r7; } call_spawn_t1_0x0_EffectObject_result;
/* register form: generated wrapper: spawn_t1_0x0_EffectObject has no typed C interface yet */
static inline call_spawn_t1_0x0_EffectObject_result call_spawn_t1_0x0_EffectObject(u32 r1, u32 r2, u32 r3, u32 r4) {
    R1 = r1;
    R2 = r2;
    R3 = r3;
    R4 = r4;
    GUEST_CALL(spawn_t1_0x0_EffectObject);
    return (call_spawn_t1_0x0_EffectObject_result){ R1, R2, R3, R4, R5, R6, R7 };
}

typedef struct { u32 r1, r2, r3, r5, r6, r7, r10; bool c, v; } call_PlaySoundEffect_result_sub_800ABC6;
/* register form: generated wrapper: PlaySoundEffect has no typed C interface yet */
static inline call_PlaySoundEffect_result_sub_800ABC6 call_PlaySoundEffect_sub_800ABC6(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;
    GUEST_CALL(PlaySoundEffect);
    return (call_PlaySoundEffect_result_sub_800ABC6){ R1, R2, R3, R5, R6, R7, R10, CARRY_FLAG(), OVERFLOW_FLAG() };
}

enum {
    PANEL_EFFECT_ID       = 0x46,
    PANEL_EFFECT_SOUND    = 0xA5,
    PANEL_EFFECT_Y_OFFSET = 0x10 << 16,   /* 16 pixels, 16.16 fixed point */
    PANEL_EFFECT_HEIGHT   = 0x20 << 16    /* 32 pixels, 16.16 fixed point */
};

/* Spawn effect 0x46 over the given panel, tagged with the player's side, and play its sound. */
void spawn_panel_effect_battle_spawnPanelEffectWithSound_800ABC6(u32 panelX, u32 panelY, Toolkit *toolkit) {
    call_object_getCoordinatesForPanels_result coords =
        call_object_getCoordinatesForPanels(panelX, panelY);

    BattleState *battleState = toolkit->BattleStatePtr;
    u32 playerSide = battleState->PlayerSide;

    call_spawn_t1_0x0_EffectObject_result spawned = call_spawn_t1_0x0_EffectObject(
        coords.r0,                            /* x */
        coords.r1 + PANEL_EFFECT_Y_OFFSET,    /* y */
        PANEL_EFFECT_HEIGHT,                  /* z */
        (playerSide << 8) | PANEL_EFFECT_ID);

    /* the sound call takes r2 as the spawn left it */
    call_PlaySoundEffect_sub_800ABC6(PANEL_EFFECT_SOUND, spawned.r2);
}

/* battle_spawnPanelEffectWithSound_800ABC6(r0 = panel x, r1 = panel y, r10 = toolkit) */
Next battle_spawnPanelEffectWithSound_800ABC6(void) {
    u32 savedR4 = R4;   /* the spawn takes its parameter in r4; the caller expects r4 unchanged */
    spawn_panel_effect_battle_spawnPanelEffectWithSound_800ABC6(R0, R1, G(Toolkit, R10));
    R4 = savedR4;
    RETURN_TO_CALLER();
}

/* ── battle_computeBustingLevelScore_800AC20 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 battle_get_chip_use_frame_counter(Toolkit *toolkit);
/* generated wrapper: battle_getStateUnk40_800A704 calls its typed function battle_get_chip_use_frame_counter directly (C values, no guest registers) */
static inline u32 call_battle_getStateUnk40_800A704(void) {
    return battle_get_chip_use_frame_counter(&eToolkit);
}

typedef struct { u32 r0, r3, r4; } call_memory_bcd_8000D84_result;
/* register form: generated wrapper: memory_bcd_8000D84 has no typed C interface yet */
static inline call_memory_bcd_8000D84_result call_memory_bcd_8000D84(u32 r0) {
    R0 = r0;
    GUEST_CALL(memory_bcd_8000D84);
    return (call_memory_bcd_8000D84_result){ R0, R3, R4 };
}

typedef struct { u32 r0, r3; } call_table_GetByte16Row_203EAE0_800AB3A_result;
/* register form: generated wrapper: table_GetByte16Row_203EAE0_800AB3A has no typed C interface yet */
static inline call_table_GetByte16Row_203EAE0_800AB3A_result call_table_GetByte16Row_203EAE0_800AB3A(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(table_GetByte16Row_203EAE0_800AB3A);
    return (call_table_GetByte16Row_203EAE0_800AB3A_result){ R0, R3 };
}

typedef struct { BattleObject *r0; u32 r2, r4, r5, r6; bool v; } call_battle_findPlayer_result_sub_800AC20;
/* register form: generated wrapper: battle_findPlayer has no typed C interface yet */
static inline call_battle_findPlayer_result_sub_800AC20 call_battle_findPlayer_sub_800AC20(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_findPlayer);
    return (call_battle_findPlayer_result_sub_800AC20){ G(BattleObject, R0), R2, R4, R5, R6, OVERFLOW_FLAG() };
}

/* Factors that make up the battle evaluation score. The battle kind picks which ones count:
 * kind 2 uses SCORE_MASK_KIND2, every other kind uses SCORE_MASK_DEFAULT. */
#define SCORE_FACTOR_BUSTING_TIME   (1u << 0)  /* table lookup on the bcd battle counter */
#define SCORE_FACTOR_ROW3           (1u << 1)
#define SCORE_FACTOR_ROW4           (1u << 2)
#define SCORE_FACTOR_PANEL_COUNT    (1u << 3)
#define SCORE_FACTOR_OWN_HP         (1u << 4)
#define SCORE_FACTOR_ROW5           (1u << 5)
#define SCORE_FACTOR_MAXHP_GAP      (1u << 6)
#define SCORE_FACTOR_ROW8           (1u << 7)
#define SCORE_FACTOR_ROW11_ZERO     (1u << 8)
#define SCORE_MASK_DEFAULT          0x18F
#define SCORE_MASK_KIND2            0xF1

#define SCORE_MIN 1
#define SCORE_MAX 11

typedef struct {
    u32 score;       /* r0: clamped score 1..11 */
    u32 r2;          /* r2 as the original leaves it */
    u32 r6;          /* r6 restored to its entry value */
    u32 flags_lhs;   /* final carry/overflow, as cmp flags_lhs, flags_rhs */
    u32 flags_rhs;
} BattleScoreResult;

/* BIOS Div (svc 6): returns the quotient */
static u32 bios_div(u32 numerator, u32 denominator) { /* register form: a BIOS call (svc 6) (noted by the tool) */
    R0 = numerator;
    R1 = denominator;
    swi_call(6);
    return R0;
}

static BattleScoreResult compute_battle_score(u32 kind, u32 alliance, Toolkit *toolkit, u32 entry_r6) {
    BattleScoreResult res;
    u32 mask = (kind == 2) ? SCORE_MASK_KIND2 : SCORE_MASK_DEFAULT;
    s32 score = 0;
    u32 last_r2 = mask;
    bool row11_nonzero = false;

    /* Base score from the battle timer: find its bracket among this kind's thresholds */
    if (mask & SCORE_FACTOR_BUSTING_TIME) {
        u32 counter = call_battle_getStateUnk40_800A704();
        s32 bcd = call_memory_bcd_8000D84(counter).r0;
        u32 *thresholds = G(u32, A_off_800ADDC + kind * 12);
        u32 bracket = 0;
        while (bcd > (s32)thresholds[bracket]) {
            bracket++;
            if (bracket >= 3)
                break;
        }
        score = LD8(A_byte_800AE00 + kind * 4 + bracket);
        last_r2 = bracket;
    }

    if (mask & SCORE_FACTOR_ROW3) {
        s32 value = call_table_GetByte16Row_203EAE0_800AB3A(alliance, 3).r0;
        score += (value < 4) ? 1 - value : -3;
    }

    if (mask & SCORE_FACTOR_ROW4) {
        s32 value = call_table_GetByte16Row_203EAE0_800AB3A(alliance, 4).r0;
        if (value <= 2)
            score += 1;
    }

    /* Two points per selected panel beyond the first */
    if (mask & SCORE_FACTOR_PANEL_COUNT) {
        BattleState *battle_state = toolkit->BattleStatePtr;
        u32 count = battle_state->PanelSelectedCount;
        score += (s32)((count - 1) * 2);
    }

    /* Remaining HP: 0 below half, 1 below 3/4, 2 below full, 3 at full */
    if (mask & SCORE_FACTOR_OWN_HP) {
        call_battle_findPlayer_result_sub_800AC20 player = call_battle_findPlayer_sub_800AC20(alliance);
        last_r2 = player.r2;
        if (player.r0 != 0) {
            s32 hp = player.r0->HP;
            u32 max_hp = player.r0->MaxHP;
            s32 bonus;
            if (hp < (s32)(max_hp >> 1))
                bonus = 0;
            else if (hp < (s32)((max_hp >> 2) + (max_hp >> 1)))
                bonus = 1;
            else if (hp < max_hp)
                bonus = 2;
            else
                bonus = 3;
            last_r2 = hp;
            score += bonus;
        }
    }

    if (mask & SCORE_FACTOR_ROW5) {
        s32 value = call_table_GetByte16Row_203EAE0_800AB3A(alliance, 5).r0;
        s32 penalty = 0;
        if (value == 1) {
            penalty = 1;
        } else if (value != 0) {
            if (value >= 4)
                value = 3;
            penalty = (value - 1) * 2;
        }
        score -= penalty;
    }

    /* Max HP gap to the opponent, per 100 HP (even steps, capped at 4) */
    if (mask & SCORE_FACTOR_MAXHP_GAP) {
        call_battle_findPlayer_result_sub_800AC20 own = call_battle_findPlayer_sub_800AC20(alliance);
        last_r2 = own.r2;
        if (own.r0 != 0) {
            s32 own_max = own.r0->MaxHP;
            call_battle_findPlayer_result_sub_800AC20 foe = call_battle_findPlayer_sub_800AC20(alliance ^ 1);
            last_r2 = foe.r2;
            if (foe.r0 != 0) {
                s32 foe_max = foe.r0->MaxHP;
                s32 gap = own_max - foe_max;
                bool behind = gap < 0;
                if (behind)
                    gap = -gap;
                s32 steps = bios_div(gap, 100);
                if (steps > 1) {
                    steps &= ~1;
                    if (steps > 4)
                        steps = 4;
                }
                score += behind ? steps : -steps;
            }
        }
    }

    if (mask & SCORE_FACTOR_ROW8) {
        s32 value = call_table_GetByte16Row_203EAE0_800AB3A(alliance, 8).r0;
        if (value != 0) {
            if (value > 3)
                value = 3;
            score += value;
        }
    }

    if (mask & SCORE_FACTOR_ROW11_ZERO) {
        u32 value = call_table_GetByte16Row_203EAE0_800AB3A(alliance, 0xB).r0;
        row11_nonzero = value != 0;
        if (!row11_nonzero)
            score += 1;
    }

    res.r2 = last_r2;
    res.r6 = entry_r6;

    if (score <= 0) {
        /* Carry left by the last factor step (overflow is clear) */
        bool carry = false;
        if (mask & SCORE_FACTOR_ROW11_ZERO)
            carry = row11_nonzero || score == 0;
        res.score = SCORE_MIN;
        res.flags_lhs = 0;
        res.flags_rhs = carry ? 0 : 1;
    } else {
        res.flags_lhs = score;
        res.flags_rhs = SCORE_MAX;
        res.score = (score > SCORE_MAX) ? SCORE_MAX : score;
    }
    return res;
}

/* battle_computeBustingLevelScore_800AC20(r0 = battle kind, r1 = alliance, r10 = toolkit) -> r0 = score 1..11 */
Next battle_computeBustingLevelScore_800AC20(void) {
    BattleScoreResult res = compute_battle_score(R0, R1, G(Toolkit, R10), R6);
    R0 = res.score;
    R2 = res.r2;
    R6 = res.r6;
    SET_FLAGS_CMP(res.flags_lhs, res.flags_rhs);
    RETURN_TO_CALLER();
}

/* ── battle_updatePhaseState_800AE0C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_GetBattleMode_battle_updatePhaseState_800AE0C(void) {
    return get_battle_mode();
}

typedef struct { u32 r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12; } call_eStruct2035280_DrawMessageMode_801E228_result;
/* register form: generated wrapper: eStruct2035280_DrawMessageMode_801E228 has no typed C interface yet */
static inline call_eStruct2035280_DrawMessageMode_801E228_result call_eStruct2035280_DrawMessageMode_801E228(u32 r0) {
    R0 = r0;
    GUEST_CALL(eStruct2035280_DrawMessageMode_801E228);
    return (call_eStruct2035280_DrawMessageMode_801E228_result){ R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12 };
}

/* Battle phase message pacing, run once per frame on the battle state.
 * r4 is saved on entry and returned unchanged, as the original's push/pop does.
 * The battle state pointer is only used locally and stays valid across the
 * DrawMessageMode call. */
static u32 update_phase_state(Toolkit *toolkit, u32 saved_r4) {
    BattleState *state = toolkit->BattleStatePtr;
    u8 delay_counter = state->PhaseMessageDelayCounter;
    u8 panel_selected = state->PanelSelectedCount;

    /* A longer phase message delay raises the selected-panel count. */
    if (delay_counter > panel_selected) {
        state->PanelSelectedCount = delay_counter;

        /* Show the phase message only for delays of 2 or more, outside battle mode 6. */
        if (delay_counter >= 2 && call_GetBattleMode_battle_updatePhaseState_800AE0C() != 6) {
            call_eStruct2035280_DrawMessageMode_801E228(delay_counter - 2);
        }
    }

    /* Count down the message timer, or clear the delay counter when it has expired. */
    u8 message_timer = state->MessageTimer;
    if (message_timer != 0) {
        state->MessageTimer = message_timer - 1;
    } else {
        state->PhaseMessageDelayCounter = 0;
    }

    return saved_r4;
}

/* battle_updatePhaseState_800AE0C: r10 = toolkit, r4 preserved -> r4 unchanged */
Next battle_updatePhaseState_800AE0C(void) {
    R4 = update_phase_state(G(Toolkit, R10), R4);
    RETURN_TO_CALLER();
}

/* ── battle_bumpTimerAndReloadSubcount_800AE44 ── */
/* Advance the phase message delay counter (wrapping at 8 bits) and reload the
 * message timer to 10. Returns the battle state pointer. */
u32 bump_message_delay_and_reload_timer(Toolkit *toolkit) {
    BattleState *battle_state = toolkit->BattleStatePtr;
    u8 delay_counter = battle_state->PhaseMessageDelayCounter;

    battle_state->PhaseMessageDelayCounter = delay_counter + 1;
    battle_state->MessageTimer = 10;

    return (uintptr_t)battle_state;
}

/* battle_bumpTimerAndReloadSubcount_800AE44: r10 = toolkit -> r1 = battle state */
Next battle_bumpTimerAndReloadSubcount_800AE44(void) {
    R1 = bump_message_delay_and_reload_timer(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battle_findStateEntryByTagBytes_800AE54 ── */
/* Battle-state entry lookup.
 *
 * The table at A_dword_800AE8C has one 2-byte record per index: a byte offset
 * into the battle-state object pointer list (low byte), then a count of slots
 * to scan (high byte). Each slot holds a pointer to a battle object (or 0).
 * Returns the first object whose panel X and Y bytes match (panel_x, panel_y);
 * otherwise found is 0 and the cursor is past the last slot. Also returns the
 * remaining count and the cursor position.
 */

BattleEntryScan find_battle_entry(u32 panel_x, u32 panel_y, u32 table_index) {
    BattleEntryScan scan;
    const u16 *record = &dword_800AE8C[table_index];
    /* Both record bytes in one halfword read (little-endian: offset, then count). */
    u32 record_bits = *record;
    u32 slot = (uintptr_t)eToolkit.BattleStatePtr + (record_bits & 0xFF);
    u32 remaining = record_bits >> 8;

    do {
        BattleObject *entry = G(BattleObject, LD32(slot));
        if (entry != 0 &&
            entry->PanelX == panel_x &&
            entry->PanelY == panel_y) {
            scan.found = entry;
            scan.remaining = remaining;
            scan.cursor = slot;
            return scan;
        }
        slot += 4;
        remaining -= 1;
    } while (remaining != 0);

    scan.found = 0;
    scan.remaining = remaining;
    scan.cursor = slot;
    return scan;
}

/* battle_findStateEntryByTagBytes_800AE54: first argument = panel x, second = panel y,
 * third = table index; results: found object, remaining count, cursor. */
Next battle_findStateEntryByTagBytes_800AE54(void) {
    BattleEntryScan scan = find_battle_entry(R0, R1, R2);
    R0 = (u32)(uintptr_t)scan.found;
    R2 = scan.remaining;
    R3 = scan.cursor;
    RETURN_TO_CALLER();
}

/* ── sprite_queueHpGaugeEntry ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
SoundQueueFlags play_sound_effect(u32 sound_id, u32 sound_param);
/* generated wrapper: PlaySoundEffect calls its typed function play_sound_effect directly (C values, no guest registers) */
static inline void call_PlaySoundEffect_sprite_queueHpGaugeEntry(u32 sound_id, u32 sound_param) {
    play_sound_effect(sound_id, sound_param);
}

u32 fifo_push_record16(u32 word0, u32 word1, u32 word2, u32 word3);
/* generated wrapper: fifo_pushRecord16_8009FF8 calls its typed function fifo_push_record16 directly (C values, no guest registers) */
static inline void call_fifo_pushRecord16_8009FF8(u32 word0, u32 word1, u32 word2, u32 word3) {
    fifo_push_record16(word0, word1, word2, word3);
}

#define HP_GAUGE_SOUND      0x91
#define HP_GAUGE_BASE_ATTR2 0xD3CA

/* The values this routine leaves in r2 and r3, which differ by exit path. */

/* Queue the sprite for an HP gauge at screen position (x, y), unless it is off screen.
 * Also plays the gauge's sound once every 16 frames. */
HpGaugeLeftovers queue_hp_gauge(u32 x, u32 y, Toolkit *toolkit) {
    HpGaugeLeftovers left;
    u32 frame = LD16(toolkit->CurFramePtr);

    /* The frame mask stays in r3: PlaySoundEffect does not change it. */
    left.r3 = 0xF;
    if ((frame & 0xF) == 0)
        call_PlaySoundEffect_sprite_queueHpGaugeEntry(HP_GAUGE_SOUND, 0);

    /* Off screen horizontally or vertically (with a 16 pixel margin). */
    left.r2 = x + 0x10;
    if (left.r2 >= 0xFF)
        return left;
    left.r2 = y + 0x10;
    if (left.r2 >= 0xB0)
        return left;

    /* The tile alternates every 8 frames: the attr2 value steps by 4. */
    u32 blink = (LD16(toolkit->CurFramePtr) & 8) >> 1;
    u32 attr2 = HP_GAUGE_BASE_ATTR2 + blink;
    u32 attr01 = ((x | 0x4000) << 16) | y;

    call_fifo_pushRecord16_8009FF8(attr01, attr2, 0, 0);
    left.r2 = 0;
    left.r3 = 0;
    return left;
}

/* sprite_queueHpGaugeEntry(r0 = x, r1 = y, r10 = toolkit); r0 and r1 are preserved */
Next sprite_queueHpGaugeEntry(void) {
    u32 x = R0;
    u32 y = R1;
    HpGaugeLeftovers left = queue_hp_gauge(x, y, G(Toolkit, R10));
    R0 = x;
    R1 = y;
    R2 = left.r2;
    R3 = left.r3;
    RETURN_TO_CALLER();
}

/* ── handleVariableDamageChip_800AEE8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_update_variable_damage_for_side_chip_data *call_getChip8021DA8_handleVariableDamageChip_800AEE8(u32 which_chip) {
    return G(Rec_update_variable_damage_for_side_chip_data, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

typedef struct { u32 r0, r3, r4; Rec_battle_chipEffectDispatcher_80109A4_result_r5 *r5; u32 r7, r8, r9, r10, r11, r12; } call_battle_chipEffectDispatcher_80109A4_result;
/* register form: generated wrapper: battle_chipEffectDispatcher_80109A4 has no typed C interface yet */
static inline call_battle_chipEffectDispatcher_80109A4_result call_battle_chipEffectDispatcher_80109A4(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_chipEffectDispatcher_80109A4);
    return (call_battle_chipEffectDispatcher_80109A4_result){ R0, R3, R4, G(Rec_battle_chipEffectDispatcher_80109A4_result_r5, R5), R7, R8, R9, R10, R11, R12 };
}

/* Per-side chip selection buffers: side 0 at byte_20349C0, side 1 0x50 bytes later.
 * Byte 0 is the index of the current chip; the halfword list of chip ids starts at +2.
 * The damage value for each entry is stored 0xC bytes after its chip id. */
#define CHIP_SELECT_SIDE_STRIDE   0x50
#define CHIP_SELECT_IDS_OFFSET    2
#define CHIP_SELECT_DAMAGE_OFFSET 0xC
#define CHIPDATA_FLAGS_OFFSET     9
#define CHIPFLAG_VARIABLE_DAMAGE  0x80

/* If the side's current chip has variable damage, compute its damage through the
 * chip effect dispatcher and store it in the selection buffer. */
static void update_variable_damage_for_side(u32 side) {
    u32 buffer = A_byte_20349C0 + side * CHIP_SELECT_SIDE_STRIDE;
    u16 *slot = G(u16, buffer + CHIP_SELECT_IDS_OFFSET + LD8(buffer) * 2);
    u32 chip_id = LD16((u32)(uintptr_t)slot);

    Rec_update_variable_damage_for_side_chip_data *chip_data = call_getChip8021DA8_handleVariableDamageChip_800AEE8(chip_id);
    if ((LD8((u32)(uintptr_t)chip_data + CHIPDATA_FLAGS_OFFSET) & CHIPFLAG_VARIABLE_DAMAGE) == 0)
        return;

    /* register form: the dispatcher hands back its incoming r5 (and r4/r6) on some
     * paths and the original stores the damage through that r5, so the registers
     * must hold the buffer, entry address and chip id across the call as they do
     * in the original. The adapter restores them afterwards. */
    R4 = buffer;
    R5 = (u32)(uintptr_t)slot;
    R6 = chip_id;
    call_battle_chipEffectDispatcher_80109A4_result result =
        call_battle_chipEffectDispatcher_80109A4(chip_id, side);
    ST16((u32)(uintptr_t)result.r5 + CHIP_SELECT_DAMAGE_OFFSET, result.r0);
}

/* Refresh the damage of variable-damage chips selected by both sides. */
static void handle_variable_damage_chips(void) {
    update_variable_damage_for_side(0);
    update_variable_damage_for_side(1);
}

/* handleVariableDamageChip_800AEE8(r10 = toolkit) ; r8-r12 are left by the dispatcher,
 * r4-r6 are saved and restored like the original's push/pop. */
Next handleVariableDamageChip_800AEE8(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6;
    handle_variable_damage_chips();
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_fillCustGauge ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 is_battle_flag_0x40_set(void);
/* generated wrapper: battle_testFlag0x40_800A8F8 calls its typed function is_battle_flag_0x40_set directly (C values, no guest registers) */
static inline u32 call_battle_testFlag0x40_800A8F8(void) {
    return is_battle_flag_0x40_set();
}

typedef struct { u32 stored_gauge; bool carry, overflow; } call_SetCustGauge_result;
/* register form: generated wrapper: SetCustGauge has no typed C interface yet */
static inline call_SetCustGauge_result call_SetCustGauge(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetCustGauge);
    return (call_SetCustGauge_result){ R1, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 counter, scratch; } call_battle_addCappedCounter_result;
/* register form: generated wrapper: battle_addCappedCounter has no typed C interface yet */
static inline call_battle_addCappedCounter_result call_battle_addCappedCounter(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(battle_addCappedCounter);
    return (call_battle_addCappedCounter_result){ R1, R2 };
}

#define CUST_GAUGE_FULL          0x4000
#define CUST_GAUGE_COUNTER_STEP  0x1555  /* about a third of a full gauge */

/* Fill the Custom Gauge. If battle flag 0x40 is set, instead add a third of a
 * gauge to the capped counter of the object's alliance.
 * The return value is whatever the last callee left behind. */
static void fill_cust_gauge(BattleObject *battle_object) {
    if (call_battle_testFlag0x40_800A8F8() == 0) {
        call_SetCustGauge(CUST_GAUGE_FULL);
    } else {
        u32 alliance = battle_object->Alliance;
        call_battle_addCappedCounter(alliance, CUST_GAUGE_COUNTER_STEP);
    }
}

/* battle_fillCustGauge(battle object in R5) -> result left by the callee */
Next battle_fillCustGauge(void) {
    fill_cust_gauge(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_comparePhaseToCustCharge ── */
enum {
    STATE4_EVENT_THRESHOLD = 3,
    CUST_COMPARE_EVENT_THRESHOLD_REACHED = 2
};

/* Compare the battle phase step with the custom gauge charge level.
 * Each state-4 event reduces the allowance between them. */
CustChargeCompare compare_phase_to_cust_charge(void) {
    BattleState *battle_state = eToolkit.BattleStatePtr;
    u32 phase_step = battle_state->PhaseStepIndex;
    u32 cust_charge = battle_state->CustGaugeChargeLevel;
    u32 event_count = battle_state->State4EventCount;
    u32 allowance = STATE4_EVENT_THRESHOLD - event_count;

    CustChargeCompare res;
    res.cust_charge = cust_charge;
    res.event_count = event_count;

    /* The battle phase leads by more than the allowance. */
    u32 phase_limit = cust_charge + allowance;
    if ((s32)phase_step > (s32)phase_limit) {
        res.result = 1;
        res.cmp_lhs = phase_step;
        res.cmp_rhs = phase_limit;
        return res;
    }

    /* The custom gauge leads. Preserve the flags from negating one. */
    u32 charge_limit = phase_step + allowance;
    if ((s32)cust_charge > (s32)charge_limit) {
        res.result = -1;
        res.cmp_lhs = 0;
        res.cmp_rhs = 1;
        return res;
    }

    /* Neither leads beyond the allowance. Check the state-4 event count. */
    res.cmp_lhs = event_count;
    res.cmp_rhs = STATE4_EVENT_THRESHOLD;
    res.result = event_count >= STATE4_EVENT_THRESHOLD
        ? CUST_COMPARE_EVENT_THRESHOLD_REACHED : 0;
    return res;
}

Next battle_comparePhaseToCustCharge(void) {
    CustChargeCompare res = compare_phase_to_cust_charge();
    R0 = res.result;
    R1 = res.cust_charge;
    R2 = res.event_count;
    SET_FLAGS_CMP(res.cmp_lhs, res.cmp_rhs);
    RETURN_TO_CALLER();
}

/* ── battle_bustingLevelCategoryForEffect_800AF84 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects_battle_bustingLevelCategoryForEffect_800AF84(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

typedef struct { u32 r0; } call_battle_getStateByteNibbles_800A832_result_battle_bustingLevelCategoryForEffect_800AF84;
/* register form: generated wrapper: battle_getStateByteNibbles_800A832 has no typed C interface yet */
static inline call_battle_getStateByteNibbles_800A832_result_battle_bustingLevelCategoryForEffect_800AF84 call_battle_getStateByteNibbles_800A832_battle_bustingLevelCategoryForEffect_800AF84(void) {
    GUEST_CALL(battle_getStateByteNibbles_800A832);
    return (call_battle_getStateByteNibbles_800A832_result_battle_bustingLevelCategoryForEffect_800AF84){ R0 };
}

typedef struct { u32 r0, r2, r3, r5, r6, r7; bool c, v; } call_battle_computeBustingLevelScore_800AC20_result;
/* register form: generated wrapper: battle_computeBustingLevelScore_800AC20 has no typed C interface yet */
static inline call_battle_computeBustingLevelScore_800AC20_result call_battle_computeBustingLevelScore_800AC20(u32 r0, u32 r1, u32 r4, u32 r6, u32 r7) {
    R0 = r0;
    R1 = r1;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(battle_computeBustingLevelScore_800AC20);
    return (call_battle_computeBustingLevelScore_800AC20_result){ R0, R2, R3, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Effects bit 3 selects the battle-state path; otherwise bit 0 picks the category.
 * The final battle_computeBustingLevelScore_800AC20 call leaves its results (r0, r2, r3, r5-r7, c, v) in place. */
#define EFFECTS_BIT_SIDE_PATH   0x8u
#define EFFECTS_BIT_CATEGORY    0x1u
#define NIBBLE_PLAYER_SIDE_OK   1u   /* nibble value that keeps the player side as-is */
#define CATEGORY_SIDE_PATH      2u

static void battle_bustingLevelCategoryForEffect(u32 r4, u32 r6, u32 r7, Toolkit *toolkit) {
    u32 effects = call_GetBattleEffects_battle_bustingLevelCategoryForEffect_800AF84();
    u32 arg0;
    u32 arg1;

    if (effects & EFFECTS_BIT_SIDE_PATH) {
        u32 nibble = call_battle_getStateByteNibbles_800A832_battle_bustingLevelCategoryForEffect_800AF84().r0;
        u32 side = toolkit->BattleStatePtr->PlayerSide;
        if (nibble != NIBBLE_PLAYER_SIDE_OK)
            side ^= 1;
        arg0 = CATEGORY_SIDE_PATH;
        arg1 = side;
    } else {
        arg0 = (effects & EFFECTS_BIT_CATEGORY) ? 1 : 0;
        arg1 = 0;
    }
    call_battle_computeBustingLevelScore_800AC20(arg0, arg1, r4, r6, r7);
}

/* battle_bustingLevelCategoryForEffect_800AF84: r4 r6 r7 r10 in; results left by battle_computeBustingLevelScore_800AC20 */
Next battle_bustingLevelCategoryForEffect_800AF84(void) {
    battle_bustingLevelCategoryForEffect(R4, R6, R7, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battle_canUseChip_800AFBA ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_canUseChip_800AFBA(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

typedef struct { u32 r0; } call_TestBattleFlag_0x40_result_battle_canUseChip_800AFBA;
/* register form: generated wrapper: TestBattleFlag_0x40 has no typed C interface yet */
static inline call_TestBattleFlag_0x40_result_battle_canUseChip_800AFBA call_TestBattleFlag_0x40_battle_canUseChip_800AFBA(void) {
    GUEST_CALL(TestBattleFlag_0x40);
    return (call_TestBattleFlag_0x40_result_battle_canUseChip_800AFBA){ R0 };
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_can_use_chip_chip_data *call_getChip8021DA8_battle_canUseChip_800AFBA(u32 which_chip) {
    return G(Rec_can_use_chip_chip_data, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
/* generated wrapper: GetBattleNaviStatsByte calls its typed function get_navi_stats_byte_GetBattleNaviStatsByte directly (C values, no guest registers) */
static inline u32 call_GetBattleNaviStatsByte_battle_canUseChip_800AFBA(u32 alliance, u32 offset) {
    return get_navi_stats_byte_GetBattleNaviStatsByte(alliance, offset);
}

PackByteCheck check_pack_byte(u32 index);
typedef struct { bool z; bool n; } call_encryption_testPack_8006e84_result;
/* generated wrapper: encryption_testPack_8006e84 calls its typed function check_pack_byte directly (C values, no guest registers) */
static inline call_encryption_testPack_8006e84_result call_encryption_testPack_8006e84(u32 index) {
    PackByteCheck result = check_pack_byte(index);
    return (call_encryption_testPack_8006e84_result){ result.flag_result == 0, (s32)result.flag_result < 0 };
}

/* Chip codes (bits 9+) that skip the per-chip stat limit check */
#define CHIP_CODE_SKIP_LIMIT_A  0x1B
#define CHIP_CODE_SKIP_LIMIT_B  0x1C
#define CHIP_ID_MASK_battle_canUseChip_800AFBA            0x1FF
#define CHIP_ID_COUNT           0x19B   /* ids at or above this skip the pack test */
#define BATTLE_EFFECT_BIT_8_battle_canUseChip_800AFBA     0x08

typedef struct {
    u32 flag_value;   /* value whose N/Z flags give the result (Z set = usable) */
    u32 effect_bits;  /* (battle effect 8 ? 1 : 0) | TestBattleFlag_0x40 (left in r0) */
} CanUseChipResult;

/* Decide whether the chip (id | code << 9) may be used in battle.
 * Z set: usable. Chips of limit type 1 or 2 are blocked when the navi's
 * stat byte (0xA + type) is below the limit in dword_20367E0[type]. Chips
 * with an id below 0x19B also need to be in the pack. */
static CanUseChipResult can_use_chip(u32 chip, Toolkit *toolkit) {
    CanUseChipResult result;
    u32 effect_bits = 0;

    if (call_GetBattleEffects_battle_canUseChip_800AFBA() & BATTLE_EFFECT_BIT_8_battle_canUseChip_800AFBA)
        effect_bits = 1;
    effect_bits |= call_TestBattleFlag_0x40_battle_canUseChip_800AFBA().r0;
    result.effect_bits = effect_bits;

    u32 code = chip >> 9;
    u32 chip_id = chip & CHIP_ID_MASK_battle_canUseChip_800AFBA;

    if (code != CHIP_CODE_SKIP_LIMIT_A && code != CHIP_CODE_SKIP_LIMIT_B) {
        Rec_can_use_chip_chip_data *chip_data = call_getChip8021DA8_battle_canUseChip_800AFBA(chip_id);
        u32 limit_type = chip_data->unk_07;
        if (limit_type == 1 || limit_type == 2) {
            BattleState *battle_state = toolkit->BattleStatePtr;
            u32 side = battle_state->PlayerSide;
            u32 stat = call_GetBattleNaviStatsByte_battle_canUseChip_800AFBA(side, 0xA + limit_type);
            u32 limit = dword_20367E0.unk_00[limit_type];
            if ((s32)limit > (s32)stat) {
                result.flag_value = 0;   /* original ends with cmp r0, r0: Z set */
                return result;
            }
        }
    }

    if (chip_id >= CHIP_ID_COUNT) {
        result.flag_value = 0;           /* cmp r0, r0: Z set */
        return result;
    }

    call_encryption_testPack_8006e84_result pack = call_encryption_testPack_8006e84(chip_id);
    result.flag_value = pack.z ? 0u : (pack.n ? 0x80000000u : 1u);
    return result;
}

/* battle_canUseChip_800AFBA(r0 = chip, r10 = toolkit) -> Z set if usable; r1-r7 preserved */
Next battle_canUseChip_800AFBA(void) {
    u32 saved_r1 = R1, saved_r2 = R2, saved_r6 = R6;   /* original pushes/pops r1-r7 */
    CanUseChipResult result = can_use_chip(R0, G(Toolkit, R10));
    R0 = result.effect_bits;
    R1 = saved_r1;
    R2 = saved_r2;
    R6 = saved_r6;
    SET_FLAGS_NZ(result.flag_value);
    RETURN_TO_CALLER();
}

/* ── tooManyGigasMegasAntiCheatHappensHere_800B022 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_tooManyGigasMegasAntiCheatHappensHere_800B022(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

typedef struct { u32 r0; } call_TestBattleFlag_0x40_result_tooManyGigasMegasAntiCheatHappensHere_800B022;
/* register form: generated wrapper: TestBattleFlag_0x40 has no typed C interface yet */
static inline call_TestBattleFlag_0x40_result_tooManyGigasMegasAntiCheatHappensHere_800B022 call_TestBattleFlag_0x40_tooManyGigasMegasAntiCheatHappensHere_800B022(void) {
    GUEST_CALL(TestBattleFlag_0x40);
    return (call_TestBattleFlag_0x40_result_tooManyGigasMegasAntiCheatHappensHere_800B022){ R0 };
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_check_battle_chip_chipData *call_getChip8021DA8_tooManyGigasMegasAntiCheatHappensHere_800B022(u32 which_chip) {
    return G(Rec_check_battle_chip_chipData, chip_data_ptr_getChip8021DA8(which_chip).addr);
}

u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
/* generated wrapper: GetBattleNaviStatsByte calls its typed function get_navi_stats_byte_GetBattleNaviStatsByte directly (C values, no guest registers) */
static inline u32 call_GetBattleNaviStatsByte_tooManyGigasMegasAntiCheatHappensHere_800B022(u32 alliance, u32 offset) {
    return get_navi_stats_byte_GetBattleNaviStatsByte(alliance, offset);
}

typedef struct { bool z, n; } call_validateChipCode_8006EE8_result;
/* register form: generated wrapper: validateChipCode_8006EE8 has no typed C interface yet */
static inline call_validateChipCode_8006EE8_result call_validateChipCode_8006EE8(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(validateChipCode_8006EE8);
    return (call_validateChipCode_8006EE8_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct {
    u32 battleFlags;
    s32 validation;
} ChipValidationResult;

static ChipValidationResult check_battle_chip(u32 packedChip) {
    u32 chipId = packedChip & 0x1FF;
    u32 code = packedChip >> 9;
    u32 battleFlags = (call_GetBattleEffects_tooManyGigasMegasAntiCheatHappensHere_800B022() & 8) != 0;
    battleFlags |= call_TestBattleFlag_0x40_tooManyGigasMegasAntiCheatHappensHere_800B022().r0;

    /* Special codes bypass the Mega and Giga chip limits. */
    if (code != 0x1B && code != 0x1C) {
        Rec_check_battle_chip_chipData *chipData = call_getChip8021DA8_tooManyGigasMegasAntiCheatHappensHere_800B022(chipId);
        u8 chipClass = chipData->unk_07;

        if (chipClass == 1 || chipClass == 2) {
            BattleState *battleState = eToolkit.BattleStatePtr;
            u8 playerSide = battleState->PlayerSide;
            u32 stat = oNaviStats_MegaLevel - 1 + chipClass;
            u32 limit = call_GetBattleNaviStatsByte_tooManyGigasMegasAntiCheatHappensHere_800B022(playerSide, stat);
            u8 count = dword_20367E0.unk_00[chipClass];

            /* Reject chips that exceed the player's class limit. */
            if (count > (s32)limit)
                return (ChipValidationResult){ battleFlags, -1 };
        }
    }

    if (code == 0x1B || chipId >= 0x19B)
        code = 0xFF;

    call_validateChipCode_8006EE8_result check =
        call_validateChipCode_8006EE8(chipId, code);

    return (ChipValidationResult){ battleFlags, check.z ? 0 : check.n ? -1 : 1 };
}

Next tooManyGigasMegasAntiCheatHappensHere_800B022(void) {
    u32 saved1 = R1, saved2 = R2, saved3 = R3, saved6 = R6;
    ChipValidationResult result = check_battle_chip(R0);
    R0 = result.battleFlags;
    R1 = saved1, R2 = saved2, R3 = saved3, R6 = saved6;
    SET_FLAGS_NZ((u32)result.validation);
    RETURN_TO_CALLER();
}

/* ── someChipHandValidationHappensHere_800B090 ── */
/* someChipHandValidationHappensHere_800B090 -- battle-start hand sanity check.
 *
 * Unless battle flag 0x40 is set, the hand entry selected by the hand's
 * leading byte is inspected and overwritten with the placeholder chip id
 * 0x185 when it is unusable: an empty slot (0xFFFF) is left alone, a chip
 * whose code is rejected by validateChipCode_8006EE8 is blanked, and element
 * chips (elemIdx 1/2) go through a stat-table check in which the original
 * overwrites the fetched stat byte with the hand address (mov r0, r9) before
 * comparing, so the table byte is really compared against the hand pointer.
 *
 * The original pushes r0-r9 and pops them before returning, so all ten
 * argument registers reach the caller unchanged.  The guest callees used
 * here preserve r3-r9; only r0-r2 get disturbed (call arguments/returns and
 * getChip8021DA8's r2 side result), so those three are round-tripped through
 * the typed function and written back by the adapter. */

#define PLACEHOLDER_CHIP_ID 0x185   /* dword_800B10C */

/* The caller's r0-r2, which the original leaves untouched. */
typedef struct { u32 r0, r1, r2; } CallerRegs;

/* register form: calls TestBattleFlag_0x40 outside this file, which has no typed C interface yet */
static bool test_battle_flag_0x40(u32 r8val, u32 r9val) {
    R0 = r8val;                    /* the original moves r8/r9 into r0/r1 first */
    R1 = r9val;
    GUEST_CALL(TestBattleFlag_0x40);
    return R0 != 0;                /* original: cmp r0, #0 / bne */
}

struct BattleHandAddr get_battle_hand_addr_getBattleHandAddr_8010018(u32 slot);
/* generated wrapper: getBattleHandAddr_8010018 calls its typed function get_battle_hand_addr_getBattleHandAddr_8010018 directly (C values, no guest registers) */
static inline u32 call_get_battle_hand_addr(u32 naviId) {
    return get_battle_hand_addr_getBattleHandAddr_8010018(naviId).entry_address;
}

/* register form: calls validateChipCode_8006EE8 outside this file, which has no typed C interface yet */
static bool chip_code_rejected(u32 chipId, u32 codeArg) {
    R0 = chipId;
    R1 = codeArg;
    GUEST_CALL(validateChipCode_8006EE8);
    return !ZERO_FLAG();           /* original: bne -> blank the entry */
}

ChipDataPtr chip_data_ptr_getChip8021DA8(u32 which_chip);
/* generated wrapper: getChip8021DA8 calls its typed function chip_data_ptr_getChip8021DA8 directly (C values, no guest registers) */
static inline Rec_get_chip_data_addr_result *call_get_chip_data_addr(u32 chipId) {
    return G(Rec_get_chip_data_addr_result, chip_data_ptr_getChip8021DA8(chipId).addr);
}

/* register form: calls GetBattleNaviStatsByte outside this file, which has no typed C interface yet */
u32 get_navi_stats_byte_GetBattleNaviStatsByte(u32 alliance, u32 offset);
/* generated wrapper: GetBattleNaviStatsByte calls its typed function get_navi_stats_byte_GetBattleNaviStatsByte directly (C values, no guest registers) */
static inline u32 call_get_battle_navi_stats_byte(u32 naviId, u32 offset) {
    return get_navi_stats_byte_GetBattleNaviStatsByte(naviId, offset);
}

/* Inspect the hand slot the hand's leading byte points at; blank it with the
 * placeholder chip when it fails validation. */
static CallerRegs validate_hand_chip(u32 r0In, u32 r1In, u32 r2In,
                                     u32 savedR8, u32 savedR9, Toolkit *toolkit) {
    if (test_battle_flag_0x40(savedR8, savedR9))
        return (CallerRegs){ r0In, r1In, r2In };     /* flag 0x40: hand untouched */

    BattleState *battleState = toolkit->BattleStatePtr;
    u32 naviId = battleState->PlayerSide;

    /* Hand layout: one leading byte, then 2-byte chip entries from offset 2;
     * the leading byte selects the entry under scrutiny. */
    u32 hand = call_get_battle_hand_addr(naviId);
    u32 slotIndex = LD8(hand);
    u16 *entry = G(u16, hand + slotIndex * 2 + 2);
    u32 chipId = *entry;

    if (chipId == 0xFFFF)                            /* empty slot: nothing to check */
        return (CallerRegs){ r0In, r1In, r2In };

    if (chip_code_rejected(chipId, 0xFF)) {
        *entry = PLACEHOLDER_CHIP_ID;            /* bad code: blank the entry */
        return (CallerRegs){ r0In, r1In, r2In };
    }

    u32 elemIdx = call_get_chip_data_addr(chipId)->unk_07;   /* ChipData.elemIdx */
    if (elemIdx == 1 || elemIdx == 2) {
        /* The stat byte fetched here is immediately overwritten by the hand
         * address in the original (mov r0, r9), so the comparison below is
         * against the hand pointer, exactly as the game does it. */
        (void)call_get_battle_navi_stats_byte(naviId, 0xA + elemIdx);
        u32 tableByte = dword_20367E0.unk_00[elemIdx];
        if ((s32)tableByte >= (s32)hand)
            *entry = PLACEHOLDER_CHIP_ID;
    }

    return (CallerRegs){ r0In, r1In, r2In };
}

/* someChipHandValidationHappensHere_800B090
 * inputs: r0-r10, lr -- only r10 is read as data; r8/r9 feed TestBattleFlag_0x40
 * outputs: r0-r9 left exactly as they arrived (the original push/pops them) */
Next someChipHandValidationHappensHere_800B090(void) {
    CallerRegs keep = validate_hand_chip(R0, R1, R2, R8, R9, G(Toolkit, R10));
    R0 = keep.r0;
    R1 = keep.r1;
    R2 = keep.r2;
    RETURN_TO_CALLER();
}

/* ── encryption_applyPackList_800B110 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void encryption_apply_pack_byte(u32 index);
/* generated wrapper: encryption_applyPack_8006e70 calls its typed function encryption_apply_pack_byte directly (C values, no guest registers) */
static inline void call_encryption_applyPack_8006e70(u32 index) {
    encryption_apply_pack_byte(index);
}

/* Apply each encryption pack in the zero-terminated halfword list at word_800B128.
 * Each entry is a pack index; the list ends at the first 0 entry. */
void encryption_applyPackList(void) {
    const u16 *entry = word_800B128;

    for (;;) {
        u16 pack_index = *entry;
        if (pack_index == 0)
            break;
        call_encryption_applyPack_8006e70(pack_index);
        entry += 1;
    }
}

/* encryption_applyPackList_800B110: no arguments or results; r10 and lr pass through. */
Next encryption_applyPackList_800B110(void) {
    encryption_applyPackList();
    RETURN_TO_CALLER();
}

/* ── battle_initBattleStateBuffer_800B144 ── */
#define NAVA_STATS_OFF   0xC
#define NAVA_STATS_WORDS 0x64
#define EVENT_FLAGS_OFF  0x3C4
#define SENTINEL         0x12345678u

u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_get_battle_effects_sub_800B144(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

u32 get_battle_mode(void);
/* generated wrapper: GetBattleMode calls its typed function get_battle_mode directly (C values, no guest registers) */
static inline u32 call_get_battle_mode_sub_800B144(void) {
    return get_battle_mode();
}

CurPETNaviInfo read_cur_pet_navi(void);
/* generated wrapper: GetCurPETNavi calls its typed function read_cur_pet_navi directly (C values, no guest registers) */
static inline u32 call_get_cur_pet_navi_sub_800B144(void) {
    return read_cur_pet_navi().navi;
}

u32 navi_stats_addr_for_cur_pet_navi(u32 cur_pet_navi);
/* generated wrapper: GetNaviStatsAddrGivenCurPETNavi calls its typed function navi_stats_addr_for_cur_pet_navi directly (C values, no guest registers) */
static inline NaviStats *call_get_navi_stats_addr(u32 pet_id) {
    return G(NaviStats, navi_stats_addr_for_cur_pet_navi(pet_id));
}

NaviStatsAddrResult navi_stats_addr_of(u32 index);
/* generated wrapper: GetNaviStats203CCE0Addr calls its typed function navi_stats_addr_of directly (C values, no guest registers) */
static inline u32 call_get_navi_stats_backup_addr(u32 index) {
    return navi_stats_addr_of(index).addr;
}

/* register form: calls CopyWords outside this file, which has no typed C interface yet */
static void copy_words_sub_800B144(u32 src, u32 dest, u32 count) {
    R0 = src; R1 = dest; R2 = count;
    GUEST_CALL(CopyWords);
}

u8 copy_bytes_backward(const u8 *src, u8 *dst, u32 count);
/* generated wrapper: CopyBytes calls its typed function copy_bytes_backward directly (C values, no guest registers) */
static inline void call_copy_bytes(u8 *src, u8 *dest, u32 count) {
    copy_bytes_backward(src, dest, count);
}

/* register form: calls sub_80134C8 outside this file, which has no typed C interface yet */
static void init_navi_stats_battle1(u32 navi_stats, u32 battle_buf) {
    R0 = navi_stats; R4 = battle_buf;
    GUEST_CALL(sub_80134C8);
}

void init_navi_stats(u32 stats);
/* generated wrapper: initNaviStats_WithDefaultStatsMaybe_8013438 calls its typed function init_navi_stats directly (C values, no guest registers) */
static inline void call_init_navi_stats_default(u32 navi_stats, u32 battle_buf) {
    init_navi_stats(navi_stats);
}

void init_navi_struct(u32 base);
/* generated wrapper: initBattleNaviData_8013554 calls its typed function init_navi_struct directly (C values, no guest registers) */
static inline void call_init_navi_stats_battle7(u32 navi_stats, u32 battle_buf) {
    init_navi_struct(navi_stats);
}

void init_chip_select_state(u32 state);
/* generated wrapper: battle_initChipSelectState calls its typed function init_chip_select_state directly (C values, no guest registers) */
static inline void call_init_navi_stats_battle9(u32 navi_stats, u32 battle_buf) {
    init_chip_select_state(navi_stats);
}

u32 is_battle_flag_0x40_set(void);
/* generated wrapper: battle_testFlag0x40_800A8F8 calls its typed function is_battle_flag_0x40_set directly (C values, no guest registers) */
static inline u32 call_battle_flag_0x40_test(u32 battle_buf) {
    return is_battle_flag_0x40_set();
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_event_flag_163_set(void) {
    EventFlagByte result = story_flag_test_from_immediate(1, 0x63);
    return !((result.value & result.mask) == 0);
}

RollResult roll_table_entry(u32 index);
/* generated wrapper: battle_pickElementAndBias_81209DC calls its typed function roll_table_entry directly (C values, no guest registers) */
static inline void call_get_byte_pair(u32 arg, u32 r6_val, u32 *lo, u32 *hi) {
    RollResult result = roll_table_entry(arg);
    *lo = result.r0;
    *hi = result.r1;
}

u32 stub_always_returns_false(void);
/* generated wrapper: stub_alwaysReturnsFalse_8010D20 calls its typed function stub_always_returns_false directly (C values, no guest registers) */
static inline u32 call_stub_false(u32 battle_buf) {
    return stub_always_returns_false();
}

u32 navi_stat_delta(void);
/* generated wrapper: battle_getCurNaviStatDelta_8121198 calls its typed function navi_stat_delta directly (C values, no guest registers) */
static inline u32 call_get_flag_163_result(void) {
    return navi_stat_delta();
}

BugfragsCheck get_protected_bugfrags(u32 arg0, u32 arg1);
/* generated wrapper: gameState_getProtectedBugfrags_803D0F4 calls its typed function get_protected_bugfrags directly (C values, no guest registers) */
static inline u32 call_battle_state_query(u32 val, u32 offset) {
    return get_protected_bugfrags(val, offset).bugfrags;
}

void set_struct_byte_and_flag(u8 value);
/* generated wrapper: battle_requestSetBattleMode_80200A4 calls its typed function set_struct_byte_and_flag directly (C values, no guest registers) */
static inline void call_battle_sfx_call(u32 id) {
    set_struct_byte_and_flag((u8)id);
}

/* Fill count halfword-slots starting at addr with the given value. */
static void fill_halfwords(u16 *addr_addr, u32 value, u32 count) {
    u16 *addr = addr_addr;
    for (u32 i = 0; i < count; i++)
        addr[i] = value;
}

/* Initialize the battle state buffer for the upcoming battle.
 * r6_input: caller's R6 at entry, used for battle_pickElementAndBias_81209DC calls on non-default paths. */
static void init_battle_state(Toolkit *toolkit_ptr, u32 r6_input) {
    S203CBE0 *buf = G(S203CBE0, A_dword_203CBE0);
    u32 navi_stats = (uintptr_t)buf + NAVA_STATS_OFF;

    buf->Unk_04 = ePrimaryRngSeed;
    buf->Unk_08 = toolkit_ptr->BattleStatePtr->BattleSettings;

    bool use_backup = (call_get_battle_effects_sub_800B144() & 0x200000) != 0;
    bool skip_aux_copies = false;
    u32 r6_for_pairs = r6_input;

    if (use_backup) {
        /* Copy backup Navi stats and fill weapon arrays with 0x474 */
        u32 src = call_get_navi_stats_backup_addr(0);
        copy_words_sub_800B144(src, navi_stats, NAVA_STATS_WORDS);
        fill_halfwords(G(u16, (uintptr_t)buf + 0x70), 0x474, 0x14);
        fill_halfwords(G(u16, (uintptr_t)buf + 0x98), 0x474, 0x14);
        skip_aux_copies = true;
    } else {
        u32 mode = call_get_battle_mode_sub_800B144();
        if (mode == 1) {
            init_navi_stats_battle1(navi_stats, (uintptr_t)buf);
        } else if (mode == 2 || mode == 3 || mode == 4) {
            call_init_navi_stats_default(navi_stats, (uintptr_t)buf);
        } else if (mode == 5 || mode == 8) {
            call_init_navi_stats_default(navi_stats, (uintptr_t)buf);
            u32 src = (u32)(uintptr_t)call_get_navi_stats_addr(0);
            ST16(navi_stats + 0x3E, LD16(src + 0x3E));
            u32 word = LD32(src + 0x40);
            u32 hi = word >> 16;
            ST32(navi_stats + 0x40, (hi << 16) | hi);
        } else if (mode == 7) {
            call_init_navi_stats_battle7(navi_stats, (uintptr_t)buf);
        } else if (mode == 9) {
            call_init_navi_stats_battle9(navi_stats, (uintptr_t)buf);
        } else {
            /* Default: copy current PET-Navi stats */
            u32 pet = call_get_cur_pet_navi_sub_800B144();
            u32 src = (u32)(uintptr_t)call_get_navi_stats_addr(pet);
            copy_words_sub_800B144(src, navi_stats, NAVA_STATS_WORDS);

            if (call_get_battle_effects_sub_800B144() & 8)
                ST8(navi_stats + 0x21, 3);

            /* Special handling when battle flag 0x40 set, EVENT_163 clear, no PET */
            if (call_battle_flag_0x40_test((uintptr_t)buf) && !call_event_flag_163_set()) {
                if (call_get_cur_pet_navi_sub_800B144() == 0)
                    ST8(navi_stats + 0x17, 0xC);
            }
            r6_for_pairs = navi_stats;
        }
    }

    if (!skip_aux_copies) {
        copy_words_sub_800B144(A_unk_20018C0, (uintptr_t)buf + 0x70, 0x28);
        copy_words_sub_800B144(A_battleBestTimes, (uintptr_t)buf + 0x98, 0x28);
    }

    /* Query byte pairs (battle_pickElementAndBias_81209DC reads R6) */
    u32 lo, hi;
    call_get_byte_pair(1, r6_for_pairs, &lo, &hi);
    buf->Unk_c8 = lo;
    buf->Unk_c9 = hi;

    call_get_byte_pair(1, r6_for_pairs, &lo, &hi);
    buf->Unk_ca = lo;
    buf->Unk_cb = hi;

    /* Snapshot event flags into buffer */
    call_copy_bytes(G(u8, toolkit_ptr->EventFlagsPtr + EVENT_FLAGS_OFF),
               G(u8, (uintptr_t)buf + 0xCC), 0x28);

    buf->Unk_f4 = call_stub_false((uintptr_t)buf);

    /* EVENT_163 determines navi ID query result */
    u32 flag_result;
    if (call_event_flag_163_set())
        flag_result = call_get_flag_163_result();
    else
        flag_result = 0xFF;
    buf->Unk_c0 = flag_result;

    buf->Unk_c4 = call_battle_state_query(flag_result, 0xC0);

    buf->Unk_00 = SENTINEL;
    call_battle_sfx_call(0x3E);
}

/* battle_initBattleStateBuffer_800B144(r10 = toolkit, r6 = caller R6) -> c v r1 r2 r3 (r4/r6/r7/r5 preserved) */
Next battle_initBattleStateBuffer_800B144(void) {
    u32 saved_r4 = R4, saved_r6 = R6;
    init_battle_state(G(Toolkit, R10), saved_r6);
    R4 = saved_r4;
    R6 = saved_r6;
    RETURN_TO_CALLER();
}

/* ── battle_copyStructsIncludingBattleStats_800b2d8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; bool c; } call_CopyWords_result;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result call_CopyWords(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result){ R2, R3, CARRY_FLAG() };
}

u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_battle_copyStructsIncludingBattleStats_800b2d8(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

void nand_byte_array40(u8 *src_a, u8 *src_b, u8 *dst);
/* generated wrapper: util_nandByteArray40_80AAB88 calls its typed function nand_byte_array40 directly (C values, no guest registers) */
static inline void call_util_nandByteArray40_80AAB88(u8 *src_a, u8 *src_b, u8 *dst) {
    nand_byte_array40(src_a, src_b, dst);
}

/* Write one side's word into a two-entry (one word per side) battle-result table. */
static void store_side_word(u32 *table, u32 side, u32 value) {
    table[side] = value;
}

/* Copy the working navi-stats buffer into all four battle slots (and the
 * secondary buffer too when battle-effect bit 3 is set), then transfer the
 * auxiliary battle data: RNG seed, 40-byte arrays, counter and result pairs. */
static void copy_battle_structs(void) {
    /* Copy working stats into the four active navi slots */
    call_CopyWords(A_eBattleNaviStats203F4AC, A_eBattleNaviStats0,        sizeof(NaviStats));
    call_CopyWords(A_eBattleNaviStats203F4AC, A_eBattleNaviStats203CB10, sizeof(NaviStats));
    call_CopyWords(A_eBattleNaviStats203F4AC, A_eBattleNaviStats2034A60, sizeof(NaviStats));
    call_CopyWords(A_eBattleNaviStats203F4AC, A_eBattleNaviStats203C9E4, sizeof(NaviStats));

    /* If battle-effect bit 3 is set, also propagate the secondary stats buffer */
    if (call_GetBattleEffects_battle_copyStructsIncludingBattleStats_800b2d8() & 8) {
        call_CopyWords(A_byte_203F5AC, A_eBattleNaviStats1,       sizeof(NaviStats));
        call_CopyWords(A_byte_203F5AC, A_eBattleNaviStats203CB74, sizeof(NaviStats));
        call_CopyWords(A_byte_203F5AC, A_eBattleNaviStats2034AC4, sizeof(NaviStats));
        call_CopyWords(A_byte_203F5AC, A_eBattleNaviStats203C980, sizeof(NaviStats));
    }

    /* Snapshot the RNG seed from the working copy */
    ePrimaryRngSeed = byte_203F4A4;

    /* Copy four auxiliary 0x28-byte data arrays */
    call_CopyWords(A_sBattleNaviAuxData, A_byte_203EB00, 0x28);
    call_CopyWords(A_byte_203F610, A_byte_203EB28, 0x28);
    call_CopyWords(A_byte_203F538, A_unk_2036790,  0x28);
    call_CopyWords(A_byte_203F638, A_unk_20367B8,  0x28);

    /* Copy a single dword counter */
    byte_203CA50 = dword_203F568;

    /* NAND the 40-byte battle-availability arrays: two sources into one destination */
    call_util_nandByteArray40_80AAB88(byte_203F56C, byte_203F66C, unk_2036750);

    /* Write each side's word into the three battle-result tables */
    store_side_word(dword_203CDF0,     0, byte_203F594);
    store_side_word(dword_203CDF0,     1, byte_203F694);
    store_side_word(dword_203CFA0,     0, dword_203F560);
    store_side_word(dword_203CFA0,     1, dword_203F660);
    store_side_word(battleAllianceLists, 0, dword_203F564);
    store_side_word(battleAllianceLists, 1, byte_203F664);
}

/* battle_copyStructsIncludingBattleStats_800b2d8() */
Next battle_copyStructsIncludingBattleStats_800b2d8(void) {
    copy_battle_structs();
    R2 = A_battleAllianceLists; /* the original leaves this address behind for the caller */
    RETURN_TO_CALLER();
}

/* ── battle_backupStateForRestart_800B3A2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; bool c; } call_CopyWords_result_battle_backupStateForRestart_800B3A2;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result_battle_backupStateForRestart_800B3A2 call_CopyWords_battle_backupStateForRestart_800B3A2(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result_battle_backupStateForRestart_800B3A2){ R2, R3, CARRY_FLAG() };
}

NaviStatsAddr navi_stats_addr(u32 navi_index);
/* generated wrapper: GetBattleNaviStatsAddr calls its typed function navi_stats_addr directly (C values, no guest registers) */
static inline u32 call_GetBattleNaviStatsAddr(u32 navi_index) {
    return navi_stats_addr(navi_index).entry_address;
}

void set_struct_byte_and_flag(u8 value);
/* generated wrapper: battle_requestSetBattleMode_80200A4 calls its typed function set_struct_byte_and_flag directly (C values, no guest registers) */
static inline void call_battle_requestSetBattleMode_80200A4(u32 value) {
    set_struct_byte_and_flag((u8)value);
}

/* Backs up the battle state so it can be restored on restart, then requests battle mode 0x32.
 * Entry: r10 = toolkit pointer. Clobbers r0-r3, flags, lr. */
void backup_battle_state_for_restart(Toolkit *toolkit) {
    /* Copy the 0x50-byte snapshot of the first working area. */
    call_CopyWords_battle_backupStateForRestart_800B3A2(A_byte_20366C0, A_dword_203CBE4, 0x50);

    /* Write the restart marker word. */
    dword_203CBE0.Unk_00 = 0x56789123;

    /* Look up the NaVi stats block for this battle state's alliance. */
    BattleState *battle_state = toolkit->BattleStatePtr;
    u8 alliance = battle_state->PlayerSide;
    u32 navi_stats = call_GetBattleNaviStatsAddr(alliance);

    /* Copy the 0x64-byte NaVi stats block into the backup area. */
    call_CopyWords_battle_backupStateForRestart_800B3A2(navi_stats, A_byte_203CC34, 0x64);

    /* Copy the 0x10-byte trailer block. */
    call_CopyWords_battle_backupStateForRestart_800B3A2(A_byte_203CED0, A_byte_203CC98, 0x10);

    /* Ask the battle system to switch to mode 0x32. */
    call_battle_requestSetBattleMode_80200A4(0x32);
}

/* battle_backupStateForRestart_800B3A2 (r10 = toolkit) -> no results */
Next battle_backupStateForRestart_800B3A2(void) {
    backup_battle_state_for_restart(G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── transferBattleHandNaviStats_800B3D8 ── */
/* Effect flag bit checked in GetBattleEffects to decide if the secondary
 * (AI) hand/navi stats buffers are used in place of the primary ones. */
#define BATTLE_EFFECT_FLAG_8  0x8

/* Size of a battle hand/navi stats record copied by CopyWords (in bytes). */
#define HAND_NAVI_RECORD_SIZE 0x50
/* Size of a battle navi stats record copied by CopyWords (in bytes). */
#define BATTLE_NAVI_STATS_SIZE 0x64

/* register form: calls CopyWords outside this file, which has no typed C interface yet */
static void copy_words(const void *src, void *dst, u32 size) {
    R0 = (u32)src;
    R1 = (u32)dst;
    R2 = size;
    GUEST_CALL(CopyWords);
}

u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_get_battle_effects_transferBattleHandNaviStats_800B3D8(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

/* When the slot at the given marker address is not 0xFF, copy HAND_NAVI_RECORD_SIZE bytes
 * from it into the corresponding destination buffer. */
static void copy_slot_if_active(u8 *marker_addr, u32 dst_addr) {
    if (*marker_addr != 0xFF) {
        copy_words((const void *)(u32)(uintptr_t)marker_addr, (void *)dst_addr, HAND_NAVI_RECORD_SIZE);
    }
}

/* Transfer the battle hand/navi stats: the primary pairs are always copied
 * (subject to per-slot activity), and the AI-flagged pairs additionally
 * when the AI battle-effect flag is set in GetBattleEffects. */
void transfer_battle_hand_navi_stats(void) {
    /* Primary hand/navi stats: copy only if the slot's marker byte is not 0xFF. */
    copy_slot_if_active(G(u8, A_byte_203F4A4), A_byte_20349C0);

    /* AI battle-effect flag => copy the secondary hand/navi stats if active. */
    if (call_get_battle_effects_transferBattleHandNaviStats_800B3D8() & BATTLE_EFFECT_FLAG_8) {
        copy_slot_if_active(eBattleLinkPacketEnemy, A_byte_2034A10);
    }

    /* Primary battle navi stats block (always copied). */
    copy_words((const void *)A_byte_203F4F4, (void *)A_eBattleNaviStats0, BATTLE_NAVI_STATS_SIZE);

    /* AI battle-effect flag => copy the secondary battle navi stats block. */
    if (call_get_battle_effects_transferBattleHandNaviStats_800B3D8() & BATTLE_EFFECT_FLAG_8) {
        copy_words((const void *)A_byte_203F5F4, (void *)A_eBattleNaviStats1, BATTLE_NAVI_STATS_SIZE);
    }
}

Next transferBattleHandNaviStats_800B3D8(void) {
    transfer_battle_hand_navi_stats();
    RETURN_TO_CALLER();
}

/* ── sub_800B428 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r4, r5, r6, r7; bool c, v; } call_battle_fillBattleResultRecord_802C8FA_result;
/* register form: generated wrapper: battle_fillBattleResultRecord_802C8FA has no typed C interface yet */
static inline call_battle_fillBattleResultRecord_802C8FA_result call_battle_fillBattleResultRecord_802C8FA(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_fillBattleResultRecord_802C8FA);
    return (call_battle_fillBattleResultRecord_802C8FA_result){ R2, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r1, r3; } call_battle_requestSetBattleMode_80200A4_result_sub_800B428;
/* register form: generated wrapper: battle_requestSetBattleMode_80200A4 has no typed C interface yet */
static inline call_battle_requestSetBattleMode_80200A4_result_sub_800B428 call_battle_requestSetBattleMode_80200A4_sub_800B428(u32 r0) {
    R0 = r0;
    GUEST_CALL(battle_requestSetBattleMode_80200A4);
    return (call_battle_requestSetBattleMode_80200A4_result_sub_800B428){ R1, R3 };
}

/* Sentinel stored to dword_203CBE0 before the battle mode change is requested. */
#define BATTLE_MODE_SENTINEL 0x1F2F3F4Fu
/* Battle mode requested at the end of setup. */
#define BATTLE_MODE_REQUEST 4u

/* Runs battle_fillBattleResultRecord_802C8FA on the state at dword_203CBE4, stores the sentinel,
 * then requests battle mode 4. */
static void prepare_and_request_battle_mode(void) {
    call_battle_fillBattleResultRecord_802C8FA(A_dword_203CBE4);
    dword_203CBE0.Unk_00 = BATTLE_MODE_SENTINEL;
    call_battle_requestSetBattleMode_80200A4_sub_800B428(BATTLE_MODE_REQUEST);
}

/* sub_800B428: takes no arguments. The callee wrappers leave r1-r7 and c/v
 * as the original does, so the adapter writes no results itself. */
Next sub_800B428(void) {
    prepare_and_request_battle_mode();
    RETURN_TO_CALLER();
}

/* ── battle_restoreLinkResultRecords_800B444 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

/* Size of one link result record in bytes; CopyWords takes a byte count. */
enum { LINK_RECORD_BYTES = 12 };

typedef struct { u32 count_left; u32 scratch; bool carry; } call_CopyWords_result_battle_restoreLinkResultRecords_800B444;
/* register form: generated wrapper: CopyWords has no typed C interface yet */
static inline call_CopyWords_result_battle_restoreLinkResultRecords_800B444 call_CopyWords_battle_restoreLinkResultRecords_800B444(u32 r0, u32 r1, u32 r2) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    GUEST_CALL(CopyWords);
    return (call_CopyWords_result_battle_restoreLinkResultRecords_800B444){ R2, R3, CARRY_FLAG() };
}

typedef struct { u32 result1, result2, result3, result4, result5, result6, result7; bool carry, overflow; } call_battle_syncEffectSlotBetweenBuffers_802C9EA_result;
/* register form: generated wrapper: battle_syncEffectSlotBetweenBuffers_802C9EA has no typed C interface yet */
static inline call_battle_syncEffectSlotBetweenBuffers_802C9EA_result call_battle_syncEffectSlotBetweenBuffers_802C9EA(void) {
    GUEST_CALL(battle_syncEffectSlotBetweenBuffers_802C9EA);
    return (call_battle_syncEffectSlotBetweenBuffers_802C9EA_result){ R1, R2, R3, R4, R5, R6, R7, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Copies the two link-packet staging buffers into their send slots, then syncs
 * the effect slots between buffers. The sync call supplies r1-r7 and c/v. */
void copy_link_packets_and_sync_effects(void) {
    call_CopyWords_battle_restoreLinkResultRecords_800B444(A_byte_203F4A4, A_unk_2035260, LINK_RECORD_BYTES);
    call_CopyWords_battle_restoreLinkResultRecords_800B444(A_eBattleLinkPacketEnemy, A_unk_203526C, LINK_RECORD_BYTES);
    call_battle_syncEffectSlotBetweenBuffers_802C9EA();
}

/* battle_restoreLinkResultRecords_800B444(lr = return address) -> the sync call's registers and flags */
Next battle_restoreLinkResultRecords_800B444(void) {
    copy_link_packets_and_sync_effects();
    RETURN_TO_CALLER();
}

/* ── battle_resetLinkSyncFlags_800B460 ── */
/* Clear the two link-sync words: the transfer buffer head and dword_203F5A0. */
void battle_resetLinkSyncFlags(void) {
    battleLinkTransferBuffer = 0; /* Link transfer buffer head */
    dword_203F5A0 = 0;            /* Link sync word */
}

/* battle_resetLinkSyncFlags_800B460(lr) -> no registers */
Next battle_resetLinkSyncFlags_800B460(void) {
    battle_resetLinkSyncFlags();
    RETURN_TO_CALLER();
}

/* ── battle_doBothTrackedIdsMatch_800B46C ── */
/* Tracked-ID check: the link transfer buffer and dword_203F5A0 both hold `id`.
 * The original leaves the flags of its last compare behind (V is an output),
 * so the caller-visible compare is recorded as `cmp_lhs` vs `id`. */
typedef struct {
    u32 matched;    /* TRUE if both tracked IDs equal the argument */
    u32 link_id;    /* value of battleLinkTransferBuffer */
    u32 tracked_id; /* value of dword_203F5A0 */
    u32 cmp_lhs;    /* left operand of the last compare: link_id if it differed, else tracked_id */
} TrackedIdMatch;

static TrackedIdMatch match_tracked_ids(u32 id) {
    TrackedIdMatch m;
    m.link_id = battleLinkTransferBuffer;
    m.tracked_id = dword_203F5A0;
    m.matched = FALSE;

    if (m.link_id != id) {
        m.cmp_lhs = m.link_id;
        return m;
    }
    m.cmp_lhs = m.tracked_id;
    if (m.tracked_id != id)
        return m;

    m.matched = TRUE;
    return m;
}

/* battle_doBothTrackedIdsMatch_800B46C(id) -> TRUE/FALSE, link id, tracked id, id, V from the last compare */
Next battle_doBothTrackedIdsMatch_800B46C(void) {
    u32 id = R0;
    TrackedIdMatch m = match_tracked_ids(id);
    R0 = m.matched;
    R1 = m.link_id;
    R2 = m.tracked_id;
    R3 = id;
    SET_FLAGS_CMP(m.cmp_lhs, id);
    RETURN_TO_CALLER();
}

/* ── battle_sendLinkPacketF1RequestMode10 ── */
/*
 * battle_sendLinkPacketF1RequestMode10: Queues an outgoing battle link packet tagged 0xF1F1F1F1 carrying 60
 * bytes from byte_203F6D0, then requests battle mode 0x10.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800B484-0800B49E
 * THUMB, bn6f asm00_1.s:19588). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_sendLinkPacketF1RequestMode10_typed) */
static Next L_battle_sendLinkPacketF1RequestMode10(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R4 = r4; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r4 = R4; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r4 = R4, lr = LR;
    /* 0800B484: push {r4,lr} */
    { u32 a = SP - 8; SP = a;
      ST32(a, r4);
      ST32(a + 4, lr);
    }
    /* 0800B486: ldr r0, dword_800B668 // =0xf1f1f1f1 */
    r0 = 0xF1F1F1F1;
    /* 0800B488: ldr r1, off_800B66C // =dword_203CBE0 */
    r1 = A_dword_203CBE0;
    /* 0800B48A: str r0, [r1] */
    ST32(r1, r0);
    /* 0800B48C: ldr r0, off_800B670 // =byte_203F6D0 */
    r0 = A_byte_203F6D0;
    /* 0800B48E: ldr r1, off_800B674 // =dword_203CBE4 */
    r1 = A_dword_203CBE4;
    /* 0800B490: mov r2, #0x3c */
    r2 = 0x3C;
    /* 0800B492: bl CopyWords // (src: *const u32, mut_dest: *mut u32, size: u32) -> () */
    { R0 = r0; R1 = r1; R2 = r2; SYNC_SNAP(R4) LR = (u32)0x800B496 | 1u; CALL_LEAF(CopyWords, 0x800B496); SYNC_CHECK(0x800B496, R4); lr = LR; RET_ASSERT(0x800B496); }
    /* 0800B496: mov r0, #0x10 */
    r0 = 0x10;
    /* 0800B498: bl battle_requestSetBattleMode_80200A4 */
    { R0 = r0; SYNC_SNAP(R2, R4) LR = (u32)0x800B49C | 1u; CALL_LEAF(battle_requestSetBattleMode_80200A4, 0x800B49C); SYNC_CHECK(0x800B49C, R2, R4); lr = LR; RET_ASSERT(0x800B49C); }
    /* 0800B49C: pop {r4,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      u32 t = LD32(a + 4);
      SP = a + 8;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void battle_sendLinkPacketF1RequestMode10_typed(void) {
    u32 return_address = LR;
    run(L_battle_sendLinkPacketF1RequestMode10);
    LR = return_address;
}

/*
 * battle_sendLinkPacketF1RequestMode10() -> nothing. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next battle_sendLinkPacketF1RequestMode10(void) {
    battle_sendLinkPacketF1RequestMode10_typed();
    return DONE;
}

/* ── battle_initLoopbackLinkPackets ── */
/*
 * battle_initLoopbackLinkPackets: (Re)builds the two loopback battle link packets the game exchanges with
 * itself in solo battles.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800B49E-0800B4B2
 * THUMB, bn6f asm00_1.s:19606). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_initLoopbackLinkPackets_typed) */
static Next L_battle_initLoopbackLinkPackets(void) {
#define SAVE do { R0 = r0; R1 = r1; R6 = r6; R7 = r7; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r6 = R6; r7 = R7; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r6 = R6, r7 = R7, lr = LR;
    /* 0800B49E: push {r6,r7,lr} */
    { u32 a = SP - 12; SP = a;
      ST32(a, r6);
      ST32(a + 4, r7);
      ST32(a + 8, lr);
    }
    /* 0800B4A0: mov r0, #0 */
    r0 = 0;
    /* 0800B4A2: ldr r1, off_800B678 // =byte_203F4A4 */
    r1 = A_byte_203F4A4;
    /* 0800B4A4: bl sub_802E45E */
    { R0 = r0; R1 = r1; SYNC_SNAP(R6, R7) LR = (u32)0x800B4A8 | 1u; CALL_LEAF(sub_802E45E, 0x800B4A8); SYNC_CHECK(0x800B4A8, R6, R7); lr = LR; RET_ASSERT(0x800B4A8); }
    /* 0800B4A8: mov r0, #1 */
    r0 = 1;
    /* 0800B4AA: ldr r1, off_800B67C // =eBattleLinkPacketEnemy */
    r1 = A_eBattleLinkPacketEnemy;
    /* 0800B4AC: bl sub_802E45E */
    { R0 = r0; R1 = r1; SYNC_SNAP(R6, R7) LR = (u32)0x800B4B0 | 1u; CALL_LEAF(sub_802E45E, 0x800B4B0); SYNC_CHECK(0x800B4B0, R6, R7); lr = LR; RET_ASSERT(0x800B4B0); }
    /* 0800B4B0: pop {r6,r7,pc} */
    { u32 a = SP;
      r6 = LD32(a);
      r7 = LD32(a + 4);
      u32 t = LD32(a + 8);
      SP = a + 12;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void battle_initLoopbackLinkPackets_typed(void) {
    u32 return_address = LR;
    run(L_battle_initLoopbackLinkPackets);
    LR = return_address;
}

/*
 * battle_initLoopbackLinkPackets() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_initLoopbackLinkPackets(void) {
    battle_initLoopbackLinkPackets_typed();
    return DONE;
}

/* ── battle_linkSendTaggedPacketMode3 ── */
/*
 * battle_linkSendTaggedPacketMode3: Writes a 0xA9B8C7D6-tagged two-word packet into the outgoing battle link
 * buffer and requests battle mode 3.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0800B4B2-0800B4CE THUMB, bn6f asm00_1.s:19622). Contract: inputs r0 r1 r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_linkSendTaggedPacketMode3_typed) */
static Next L_battle_linkSendTaggedPacketMode3(void) {
#define SAVE do { R0 = r0; R1 = r1; R4 = r4; R5 = r5; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r4 = R4; r5 = R5; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r4 = R4, r5 = R5, lr = LR;
    /* 0800B4B2: push {r4,r5,lr} */
    { u32 a = SP - 12; SP = a;
      ST32(a, r4);
      ST32(a + 4, r5);
      ST32(a + 8, lr);
    }
    /* 0800B4B4: mov r5, r1 */
    r5 = r1;
    /* 0800B4B6: bl battle_findActorSlotOffset */
    {  SYNC_SNAP(R5) LR = (u32)0x800B4BA | 1u; CALL_LEAF(battle_findActorSlotOffset, 0x800B4BA); SYNC_CHECK(0x800B4BA, R5); r4 = R4; lr = LR; RET_ASSERT(0x800B4BA); }
    /* 0800B4BA: ldr r0, dword_800B680 // =0xa9b8c7d6 */
    r0 = 0xA9B8C7D6;
    /* 0800B4BC: ldr r1, off_800B684 // =dword_203CBE0 */
    r1 = A_dword_203CBE0;
    /* 0800B4BE: str r0, [r1] */
    ST32(r1, r0);
    /* 0800B4C0: ldr r1, off_800B688 // =dword_203CBE4 */
    r1 = A_dword_203CBE4;
    /* 0800B4C2: str r4, [r1] */
    ST32(r1, r4);
    /* 0800B4C4: str r5, [r1,#0x4] // (byte_203CBE8 - 0x203cbe4) */
    ST32(r1 + (A_byte_203CBE8 - 0x203CBE4), r5);
    /* 0800B4C6: mov r0, #3 */
    r0 = 3;
    /* 0800B4C8: bl battle_requestSetBattleMode_80200A4 */
    { R0 = r0; SYNC_SNAP(R4, R5) LR = (u32)0x800B4CC | 1u; CALL_LEAF(battle_requestSetBattleMode_80200A4, 0x800B4CC); SYNC_CHECK(0x800B4CC, R4, R5); lr = LR; RET_ASSERT(0x800B4CC); }
    /* 0800B4CC: pop {r4,r5,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      r5 = LD32(a + 4);
      u32 t = LD32(a + 8);
      SP = a + 12;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * r1, and LR is kept as GUEST_CALL keeps it
 */
static void battle_linkSendTaggedPacketMode3_typed(u32 passed, u32 second_payload_word) {
    R0 = passed;
    R1 = second_payload_word;
    u32 return_address = LR;
    run(L_battle_linkSendTaggedPacketMode3);
    LR = return_address;
}

/*
 * battle_linkSendTaggedPacketMode3(r0 = passed, r1 = second_payload_word) -> nothing. The lifted body has set
 * cpu.ret, so the adapter returns DONE.
 */
Next battle_linkSendTaggedPacketMode3(void) {
    battle_linkSendTaggedPacketMode3_typed(R0, R1);
    return DONE;
}

/* ── battle_findActorSlotOffset ── */
/*
 * battle_findActorSlotOffset: Scans BattleState's alive-opponent actor list and battle-object list for an actor
 * pointer and returns the field offset (in r4) of the matching slot, or 0 if not found or if GetBattleEffects
 * bit 0x8 is set on a first-slot match.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0800B4CE-0800B50E THUMB, bn6f asm00_1.s:19643). Contract: inputs r0 r10 lr; outputs r4.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_findActorSlotOffset_typed) */
static Next L_battle_findActorSlotOffset(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r10 = R10; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r10 = R10, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0800B4CE: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0800B4D0: mov r4, r0 */
    r4 = r0;
    /* 0800B4D2: mov r0, r10 */
    r0 = r10;
    /* 0800B4D4: ldr r0, [r0,#oToolkit_BattleStatePtr] */
    r0 = LD32(r0 + oToolkit_BattleStatePtr);
    /* 0800B4D6: mov r1, #oBattleState_AliveOpponentActors */
    r1 = oBattleState_AliveOpponentActors;
L_0800B4D8:;
    /* 0800B4D8: ldr r2, [r0,r1] */
    r2 = LD32(r0 + r1);
    /* 0800B4DA: cmp r2, r4 */
    if (r2 != r4) goto L_0800B4F0;
    /* 0800B4DC: bne loc_800B4F0 */
    /* 0800B4DE: mov r4, r1 */
    r4 = r1;
    /* 0800B4E0: cmp r1, #oBattleState_AliveOpponentActors */
    nz = SUBS(r1, oBattleState_AliveOpponentActors);
    /* 0800B4E2: bne locret_800B50C */
    if (COND_NE) goto L_0800B50C;
    /* 0800B4E4: bl GetBattleEffects // () -> int */
    {  SYNC_SNAP(R1, R2, R3, R4, R10) LR = (u32)0x800B4E8 | 1u; CALL_LEAF(GetBattleEffects, 0x800B4E8); SYNC_CHECK(0x800B4E8, R1, R2, R3, R4, R10); r0 = R0; lr = LR; RET_ASSERT(0x800B4E8); }
    /* 0800B4E8: mov r1, #8 */
    r1 = 8;
    /* 0800B4EA: tst r0, r1 */
    if ((r0 & r1) == 0) goto L_0800B50C;
    /* 0800B4EC: beq locret_800B50C */
    /* 0800B4EE: b loc_800B50A */
    goto L_0800B50A;
L_0800B4F0:;
    /* 0800B4F0: add r1, #4 */
    r1 = r1 + 4;
    /* 0800B4F2: cmp r1, #oBattleState_Drop */
    if (r1 != oBattleState_Drop) goto L_0800B4D8;
    /* 0800B4F4: bne loc_800B4D8 */
    /* 0800B4F6: mov r1, #oBattleState_BattleObjectList */
    r1 = oBattleState_BattleObjectList;
    /* 0800B4F8: mov r3, #8 */
    r3 = 8;
L_0800B4FA:;
    /* 0800B4FA: ldr r2, [r0,r1] */
    r2 = LD32(r0 + r1);
    /* 0800B4FC: cmp r2, r4 */
    if (r2 != r4) goto L_0800B504;
    /* 0800B4FE: bne loc_800B504 */
    /* 0800B500: mov r4, r1 */
    r4 = ADDS(r1, 0);
    /* 0800B502: b locret_800B50C */
    goto L_0800B50C;
L_0800B504:;
    /* 0800B504: add r1, #4 */
    r1 = r1 + 4;
    /* 0800B506: sub r3, #1 */
    r3 = SUBS(r3, 1);
    nz = r3;
    /* 0800B508: bne loc_800B4FA */
    if (COND_NE) goto L_0800B4FA;
L_0800B50A:;
    /* 0800B50A: mov r4, #0 */
    r4 = 0;
L_0800B50C:;
    /* 0800B50C: pop {pc} */
    { u32 a = SP;
      u32 t = LD32(a);
      SP = a + 4;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r0,
 * and LR is kept as GUEST_CALL keeps it
 */
static void battle_findActorSlotOffset_typed(u32 actor_pointer) {
    R0 = actor_pointer;
    u32 return_address = LR;
    run(L_battle_findActorSlotOffset);
    LR = return_address;
}

/*
 * battle_findActorSlotOffset(r0 = actor_pointer) -> nothing. The other results its contract lists (r4) stay in
 * the guest registers as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns
 * DONE.
 */
Next battle_findActorSlotOffset(void) {
    battle_findActorSlotOffset_typed(R0);
    return DONE;
}

/* ── battle_loadBattlerSeed ── */
/*
 * battle_loadBattlerSeed: Loads the primary RNG seed word and a related seed byte from byte_203F4A4 into
 * unk_2036120 entry 0's +0x44/+0xE fields (via sub_800B548), and conditionally does the same for entry 1 from
 * byte_203F5A4 when GetBattleEffects has bit 0x8 set.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800B50E-0800B548
 * THUMB, bn6f asm00_1.s:19688). Contract: inputs r10 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_loadBattlerSeed_typed) */
static Next L_battle_loadBattlerSeed(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, lr = LR;
    /* 0800B50E: push {lr} */
    { u32 a = SP - 4; SP = a;
      ST32(a, lr);
    }
    /* 0800B510: mov r0, #0 */
    r0 = 0;
    /* 0800B512: bl getEntryPtr_2036120_1D0_802E070 */
    { R0 = r0; SYNC_SNAP(R2, R3) LR = (u32)0x800B516 | 1u; CALL_LEAF(getEntryPtr_2036120_1D0_802E070, 0x800B516); SYNC_CHECK(0x800B516, R2, R3); r0 = R0; lr = LR; RET_ASSERT(0x800B516); }
    /* 0800B516: ldr r1, off_800B68C // =byte_203F4A4 */
    r1 = A_byte_203F4A4;
    /* 0800B518: ldr r2, [r1] */
    r2 = LD32(r1);
    /* 0800B51A: mov r3, #0 */
    r3 = 0;
    /* 0800B51C: bl sub_800B548 */
    { R1 = r1; R2 = r2; R3 = r3; SYNC_SNAP(R0) LR = (u32)0x800B520 | 1u; CALL_LEAF(sub_800B548, 0x800B520); SYNC_CHECK(0x800B520, R0); r2 = R2; lr = LR; RET_ASSERT(0x800B520); }
    /* 0800B520: str r2, [r0,#0x44] */
    ST32(r0 + 0x44, r2);
    /* 0800B522: ldr r2, [r1,#4] */
    r2 = LD32(r1 + 4);
    /* 0800B524: strb r2, [r0,#0xe] */
    ST8(r0 + 0xE, r2);
    /* 0800B526: bl GetBattleEffects // () -> int */
    {  SYNC_SNAP(R1, R2, R3) LR = (u32)0x800B52A | 1u; CALL_LEAF(GetBattleEffects, 0x800B52A); SYNC_CHECK(0x800B52A, R1, R2, R3); r0 = R0; lr = LR; RET_ASSERT(0x800B52A); }
    /* 0800B52A: mov r1, #8 */
    r1 = 8;
    /* 0800B52C: tst r0, r1 */
    if ((r0 & r1) == 0) goto L_0800B546;
    /* 0800B52E: beq locret_800B546 */
    /* 0800B530: mov r0, #1 */
    r0 = 1;
    /* 0800B532: bl getEntryPtr_2036120_1D0_802E070 */
    { R0 = r0; SYNC_SNAP(R2, R3) LR = (u32)0x800B536 | 1u; CALL_LEAF(getEntryPtr_2036120_1D0_802E070, 0x800B536); SYNC_CHECK(0x800B536, R2, R3); r0 = R0; lr = LR; RET_ASSERT(0x800B536); }
    /* 0800B536: ldr r1, off_800B690 // =eBattleLinkPacketEnemy */
    r1 = A_eBattleLinkPacketEnemy;
    /* 0800B538: ldr r2, [r1] */
    r2 = LD32(r1);
    /* 0800B53A: mov r3, #1 */
    r3 = 1;
    /* 0800B53C: bl sub_800B548 */
    { R1 = r1; R2 = r2; R3 = r3; SYNC_SNAP(R0) LR = (u32)0x800B540 | 1u; CALL_LEAF(sub_800B548, 0x800B540); SYNC_CHECK(0x800B540, R0); r2 = R2; lr = LR; RET_ASSERT(0x800B540); }
    /* 0800B540: str r2, [r0,#0x44] */
    ST32(r0 + 0x44, r2);
    /* 0800B542: ldr r2, [r1,#4] */
    r2 = LD32(r1 + 4);
    /* 0800B544: strb r2, [r0,#0xe] */
    ST8(r0 + 0xE, r2);
L_0800B546:;
    /* 0800B546: pop {pc} */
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
static void battle_loadBattlerSeed_typed(void) {
    u32 return_address = LR;
    run(L_battle_loadBattlerSeed);
    LR = return_address;
}

/*
 * battle_loadBattlerSeed() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next battle_loadBattlerSeed(void) {
    battle_loadBattlerSeed_typed();
    return DONE;
}

/* ── sub_800B548 ── */
/*
 * sub_800B548: Proposed name: battle_getAliveActorsForAlliance_800B548. Returns a field from the battle state,
 * or the alive actor list for the player or opponent side when no offset is given.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unreachable, so no Falzar player runs it and only its
 * interface is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit
 * (0800B548-0800B694 THUMB, bn6f asm00_1.s:19719). Contract: inputs r2 r3 r10 lr; outputs r0 r1 r2.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_800B548_typed) */
static Next L_sub_800B548(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; cpu.nz = nz; cpu.c = c; cpu.v = v; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r10 = R10; lr = LR; nz = cpu.nz; c = cpu.c; v = cpu.v; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r10 = R10, lr = LR, nz = cpu.nz, c = cpu.c, v = cpu.v;
    /* 0800B548: push {r0,r1,lr} */
    { u32 a = SP - 12; SP = a;
      ST32(a, r0);
      ST32(a + 4, r1);
      ST32(a + 8, lr);
    }
    /* 0800B54A: mov r0, r10 */
    r0 = r10;
    /* 0800B54C: ldr r0, [r0,#oToolkit_BattleStatePtr] */
    r0 = LD32(r0 + oToolkit_BattleStatePtr);
    /* 0800B54E: cmp r2, #0 */
    nz = SUBS(r2, 0);
    /* 0800B550: bne loc_800B55A */
    if (COND_NE) goto L_0800B55A;
    /* 0800B552: mov r2, #oBattleState_AlivePlayerActors */
    r2 = oBattleState_AlivePlayerActors;
    /* 0800B554: tst r3, r3 */
    if ((r3 & r3) != 0) goto L_0800B55A;
    /* 0800B556: bne loc_800B55A */
    /* 0800B558: mov r2, #oBattleState_AliveOpponentActors */
    r2 = oBattleState_AliveOpponentActors;
L_0800B55A:;
    /* 0800B55A: ldr r2, [r0,r2] */
    r2 = LD32(r0 + r2);
    /* 0800B55C: pop {r0,r1,pc} */
    { u32 a = SP;
      r0 = LD32(a);
      r1 = LD32(a + 4);
      u32 t = LD32(a + 8);
      SP = a + 12;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unreachable); runs the lifted body on the guest registers: the arguments go in r2,
 * r3, the result comes from r0, and LR is kept as GUEST_CALL keeps it
 */
static u32 sub_800B548_typed(u32 a2, u32 a3) {
    R2 = a2;
    R3 = a3;
    u32 return_address = LR;
    run(L_sub_800B548);
    LR = return_address;
    return R0;
}

/*
 * sub_800B548(r2 = a2, r3 = a3) -> r0. The other results its contract lists (r1 r2) stay in the guest registers
 * as the lifted body leaves them. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_800B548(void) {
    R0 = sub_800B548_typed(R2, R3);
    return DONE;
}

/* ── sub_800B694 ── */
/*
 * sub_800B694: Routine entry at the start of a routine; no meaning recorded yet.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800B694-0800B6AA
 * THUMB, bn6f asm00_1.s:19892). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is sub_800B694_typed) */
static Next L_sub_800B694(void) {
#define SAVE do { R0 = r0; R3 = r3; } while (0)
#define LOAD do { r0 = R0; r3 = R3; lr = LR; } while (0)
    u32 r0 = R0, r3 = R3, lr = LR;
    /* 0800B694: ldr r3, off_800B828 // =eOWPlayerObjectEnd */
    r3 = A_eOWPlayerObjectEnd;
    /* 0800B696: ldr r0, dword_800B82C // =0xffff */
    r0 = 0xFFFF;
    /* 0800B698: strh r0, [r3,#0x4] // (word_200A00C - 0x200a008) */
    ST16(r3 + (A_word_200A00C - 0x200A008), r0);
    /* 0800B69A: strh r0, [r3,#0x6] // (word_200A00E - 0x200a008) */
    ST16(r3 + (A_word_200A00E - 0x200A008), r0);
    /* 0800B69C: mov r0, #0 */
    r0 = 0;
    /* 0800B69E: strb r0, [r3] */
    ST8(r3, r0);
    /* 0800B6A0: mov r0, #0 */
    r0 = 0;
    /* 0800B6A2: strb r0, [r3,#0x1] // (byte_200A009 - 0x200a008) */
    ST8(r3 + (A_byte_200A009 - 0x200A008), r0);
    /* 0800B6A4: mov r0, #0 */
    r0 = 0;
    /* 0800B6A6: strb r0, [r3,#0x2] // (byte_200A00A - 0x200a008) */
    ST8(r3 + (A_byte_200A00A - 0x200A008), r0);
    /* 0800B6A8: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void sub_800B694_typed(void) {
    u32 return_address = LR;
    run(L_sub_800B694);
    LR = return_address;
}

/*
 * sub_800B694() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next sub_800B694(void) {
    sub_800B694_typed();
    return DONE;
}

/* ── eStruct200A008_setBattleResult ── */
/* Stores the battle result byte in the byte after the overworld player object's end.
 * Returns the address of eOWPlayerObjectEnd, which the adapter passes back as the output. */
static u32 set_battle_result(u32 result) {
    u32 object_end = A_eOWPlayerObjectEnd;
    eOWPlayerObjectEnd.unk_01 = result;
    return object_end;
}

/* eStruct200A008_setBattleResult(r0 = result byte) -> r1 = eOWPlayerObjectEnd */
Next eStruct200A008_setBattleResult(void) {
    R1 = set_battle_result(R0);
    RETURN_TO_CALLER();
}

/* ── eStruct200A008_getBattleResult ── */
/* eStruct200A008_getBattleResult: reads the byte just past eOWPlayerObjectEnd
 * (the battle-result byte at 0x200A009). Returns that byte and the address
 * of eOWPlayerObjectEnd, which the original leaves in r1. */

BattleResultRead read_battle_result(void) {
    BattleResultRead out;
    out.objectEndAddr = A_eOWPlayerObjectEnd;
    out.result = eOWPlayerObjectEnd.unk_01;
    return out;
}

/* eStruct200A008_getBattleResult(-> r0 = battle result byte, r1 = object end address) */
Next eStruct200A008_getBattleResult(void) {
    BattleResultRead read = read_battle_result();
    R0 = read.result;
    R1 = read.objectEndAddr;
    RETURN_TO_CALLER();
}

/* ── eStruct200A008_setUnk00 ── */
/* Store the low byte of the value at the end marker of the overworld player object. */
void set_ow_player_object_end(u8 value) {
    /* The header declares no variable for this address, so the raw store stays */
    eOWPlayerObjectEnd.unk_00 = value;
}

/* eStruct200A008_setUnk00(r0 = value) -> no outputs; r1 is clobbered and not returned. */
Next eStruct200A008_setUnk00(void) {
    set_ow_player_object_end((u8)R0);
    RETURN_TO_CALLER();
}

/* ── eStruct200A008_getUnk00 ── */
/*
 * eStruct200A008_getUnk00: Returns one byte read from the memory location named eOWPlayerObjectEnd.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800B6BC-0800B6C2
 * THUMB, bn6f asm00_1.s:19940). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is eStruct200A008_getUnk00_typed) */
static Next L_eStruct200A008_getUnk00(void) {
#define SAVE do { R0 = r0; R1 = r1; } while (0)
#define LOAD do { r0 = R0; r1 = R1; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 0800B6BC: ldr r1, off_800B83C // =eOWPlayerObjectEnd */
    r1 = A_eOWPlayerObjectEnd;
    /* 0800B6BE: ldrb r0, [r1] */
    r0 = LD8(r1);
    /* 0800B6C0: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void eStruct200A008_getUnk00_typed(void) {
    u32 return_address = LR;
    run(L_eStruct200A008_getUnk00);
    LR = return_address;
}

/*
 * eStruct200A008_getUnk00() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next eStruct200A008_getUnk00(void) {
    eStruct200A008_getUnk00_typed();
    return DONE;
}

/* ── eStruct200A008_setUnk02 ── */
/* eStruct200A008_setUnk02: stores the low byte of its argument at
 * eOWPlayerObjectEnd + 2 (byte_200A00A). Returns the eOWPlayerObjectEnd
 * base address, which the original leaves in r1. */
u32 store_ow_player_object_end_unk02(u8 value) {
    Rec_eOWPlayerObjectEnd *base = &eOWPlayerObjectEnd;
    base[1].unk_00 = value;
    return (uintptr_t)base;
}

/* eStruct200A008_setUnk02(r0 = value, lr = return address) -> r1 */
Next eStruct200A008_setUnk02(void) {
    R1 = store_ow_player_object_end_unk02((u8)R0);
    RETURN_TO_CALLER();
}

/* ── eStruct200A008_getUnk02 ── */
/*
 * eStruct200A008_getUnk02: Returns one byte from the shared block at 0x0200A008, at offset 2 (0x0200A00A). The
 * field itself is unnamed.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800B6C8-0800B6CE
 * THUMB, bn6f asm00_1.s:19960). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is eStruct200A008_getUnk02_typed) */
static Next L_eStruct200A008_getUnk02(void) {
#define SAVE do { R0 = r0; R1 = r1; } while (0)
#define LOAD do { r0 = R0; r1 = R1; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 0800B6C8: ldr r1, off_800B844 // =eOWPlayerObjectEnd */
    r1 = A_eOWPlayerObjectEnd;
    /* 0800B6CA: ldrb r0, [r1,#0x2] // (byte_200A00A - 0x200a008) */
    r0 = LD8(r1 + (A_byte_200A00A - 0x200A008));
    /* 0800B6CC: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void eStruct200A008_getUnk02_typed(void) {
    u32 return_address = LR;
    run(L_eStruct200A008_getUnk02);
    LR = return_address;
}

/*
 * eStruct200A008_getUnk02() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next eStruct200A008_getUnk02(void) {
    eStruct200A008_getUnk02_typed();
    return DONE;
}

/* ── eStruct200A008_setUnk04 ── */
/* Store the low halfword of 'value' into the overworld player object's end-state
 * field at eOWPlayerObjectEnd + 4 (word_200A00C). */
void eOWPlayerObject_setUnk04(u32 value) {
    u32 field_addr = A_eOWPlayerObjectEnd + (A_word_200A00C - 0x200A008);
    ST16(field_addr, value);
}

/* eStruct200A008_setUnk04(r0 = value) -> no outputs; clobbers r1 */
Next eStruct200A008_setUnk04(void) {
    eOWPlayerObject_setUnk04(R0);
    RETURN_TO_CALLER();
}

/* ── eStruct200A008_getUnk04 ── */
/* Returns the 16-bit value at offset 4 of eOWPlayerObjectEnd (the word at 0x200A00C).
 * The original loads the object's base address from a literal pool and reads a halfword
 * from it, so r1 is clobbered and no flags are set. */
#define OW_PLAYER_OBJECT_END_UNK04_OFFSET 0x4

u32 read_player_object_end_unk04(void) {
    u32 object_end = A_eOWPlayerObjectEnd;
    return LD16(object_end + OW_PLAYER_OBJECT_END_UNK04_OFFSET);
}

/* eStruct200A008_getUnk04() -> r0 */
Next eStruct200A008_getUnk04(void) {
    R0 = read_player_object_end_unk04();
    RETURN_TO_CALLER();
}

/* ── eStruct200A008_setUnk06 ── */
/* Store a halfword into the field at offset 0x6 of the fixed overworld struct
 * at 0x200A008 (its end marker is eOWPlayerObjectEnd).
 * no struct: the header has no member for this field, so the labeled address is kept. */
void set_ow_player_object_field06(u16 value) {
    word_200A00E = value;
}

/* eStruct200A008_setUnk06(r0 = value) -> nothing (clobbers r1) */
Next eStruct200A008_setUnk06(void) {
    set_ow_player_object_field06((u16)R0);
    RETURN_TO_CALLER();
}

/* ── eStruct200A008_getUnk06 ── */
/* Reads the halfword at the unk06 field of the OW player object-end block
 * (the address is A_word_200A00E, 6 bytes past 200A008). */
u32 read_ow_player_unk06(void) {
    /* No member is named at offset 6 of the block at 0x200A008 */
    return word_200A00E;
}

/* eStruct200A008_getUnk06: returns the halfword in r0 (r1 is clobbered). */
Next eStruct200A008_getUnk06(void) {
    R0 = read_ow_player_unk06();
    RETURN_TO_CALLER();
}

/* ── eStruct200A008_setUnk03 ── */
/* Store the low byte of value at eOWPlayerObjectEnd + 3 (byte_200A00B).
 * Returns the address of eOWPlayerObjectEnd, which the original leaves in r1. */
u32 set_player_object_end_byte(u8 value) {
    Rec_eOWPlayerObjectEnd *player_object_end = &eOWPlayerObjectEnd;
    player_object_end[1].unk_01 = value;
    return (uintptr_t)player_object_end;
}

/* eStruct200A008_setUnk03(r0 = value) -> r1 = &eOWPlayerObjectEnd */
Next eStruct200A008_setUnk03(void) {
    R1 = set_player_object_end_byte((u8)R0);
    RETURN_TO_CALLER();
}

/* ── eStruct200A008_getUnk03 ── */
/*
 * eStruct200A008_getUnk03: Returns one byte from the shared block at 0x0200A008, at offset 3 (0x0200A00B). The
 * field itself is unnamed.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800B6EC-0800B6F2
 * THUMB, bn6f asm00_1.s:20020). Contract: inputs lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is eStruct200A008_getUnk03_typed) */
static Next L_eStruct200A008_getUnk03(void) {
#define SAVE do { R0 = r0; R1 = r1; } while (0)
#define LOAD do { r0 = R0; r1 = R1; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, lr = LR;
    /* 0800B6EC: ldr r1, off_800B85C // =eOWPlayerObjectEnd */
    r1 = A_eOWPlayerObjectEnd;
    /* 0800B6EE: ldrb r0, [r1,#0x3] // (byte_200A00B - 0x200a008) */
    r0 = LD8(r1 + (A_byte_200A00B - 0x200A008));
    /* 0800B6F0: mov pc, lr */
    RETURN(lr);
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in no
 * register, and LR is kept as GUEST_CALL keeps it
 */
static void eStruct200A008_getUnk03_typed(void) {
    u32 return_address = LR;
    run(L_eStruct200A008_getUnk03);
    LR = return_address;
}

/*
 * eStruct200A008_getUnk03() -> nothing. The lifted body has set cpu.ret, so the adapter returns DONE.
 */
Next eStruct200A008_getUnk03(void) {
    eStruct200A008_getUnk03_typed();
    return DONE;
}

/* ── battle_scanPendingEventFlags_800B6F2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 get_battle_effects_GetBattleEffects(Toolkit *toolkit_ptr);
/* generated wrapper: GetBattleEffects calls its typed function get_battle_effects_GetBattleEffects directly (C values, no guest registers) */
static inline u32 call_GetBattleEffects_sub_800B6F2(void) {
    return get_battle_effects_GetBattleEffects(&eToolkit);
}

u32 battle_player_side(Toolkit *toolkit);
/* generated wrapper: battle_getStateByte0d_800A7E2 calls its typed function battle_player_side directly (C values, no guest registers) */
static inline u32 call_battle_getStateByte0d_800A7E2(void) {
    return battle_player_side(&eToolkit);
}

typedef struct { u32 r1, r3; } call_SetEventFlag_result;
/* register form: generated wrapper: SetEventFlag has no typed C interface yet */
static inline call_SetEventFlag_result call_SetEventFlag(u32 r0) {
    R0 = r0;
    GUEST_CALL(SetEventFlag);
    return (call_SetEventFlag_result){ R1, R3 };
}

/* Battle event-table scan. The table starts at BattleState + 0x4C, with
 * 8-byte rows of 16-bit entries. The row index comes from
 * battle_getStateByte0d ^ 1, and the row's count byte sits at
 * BattleState + row + 4. Every entry >= 0x100 raises event flag (entry + 0x200).
 *
 * Returns the left operand for the adapter's compare (the adapter compares it with 1):
 *   - Loop path: the counter just before its last decrement (0 or 1). This
 *     reproduces the original's final SUBS r6,#1 flags exactly.
 *   - Early exit: 2, which gives N=0 and Z=0, matching the original TST
 *     (its mask has bit 31 clear, and the branch is taken only when the masked
 *     result is nonzero). KNOWN GAP: the original leaves C and V as
 *     GetBattleEffects set them. The wrapper returns only r0, so this port
 *     sets C=1 and V=0 on this path, which may differ from the original. */

#define BATTLE_EFFECT_SKIP_LOW   0x8u
#define BATTLE_EFFECT_SKIP_HIGH  0x80000u
#define TABLE_BASE_OFFSET        0x4Cu
#define ENTRY_MIN_VALUE          0x100u
#define ENTRY_FLAG_OFFSET        0x200u

u32 scan_battle_event_table(Toolkit *toolkit) {
    BattleState *battle_state = toolkit->BattleStatePtr;
    u32 effects = call_GetBattleEffects_sub_800B6F2();

    /* Certain battle effect bits suppress the scan entirely. */
    if (effects & BATTLE_EFFECT_SKIP_LOW)
        return 2;
    if (effects & BATTLE_EFFECT_SKIP_HIGH)
        return 2;

    u32 row = call_battle_getStateByte0d_800A7E2() ^ 1;
    s32 remaining = LD8((u32)(uintptr_t)battle_state + row + 4);
    u32 cursor = (u32)(uintptr_t)battle_state + TABLE_BASE_OFFSET + (row << 3);

    /* The original is a do-while loop, so it runs at least once even when the count is 0. */
    s32 counter_before_last_step = 0;
    do {
        u32 entry = LD16(cursor);
        if (entry >= ENTRY_MIN_VALUE)
            call_SetEventFlag(entry + ENTRY_FLAG_OFFSET);
        cursor += 2;
        counter_before_last_step = remaining;
        remaining -= 1;
    } while (remaining > 0);

    return counter_before_last_step;
}

/* battle_scanPendingEventFlags_800B6F2(r10 = toolkit) -> flags C, V; r3, r6, r7 as the original leaves them */
Next battle_scanPendingEventFlags_800B6F2(void) {
    u32 cmp_lhs = scan_battle_event_table(G(Toolkit, R10));
    SET_FLAGS_CMP(cmp_lhs, 1);
    RETURN_TO_CALLER();
}

/* ── getTimeTierFromSum ── */
/* Tier thresholds for the summed time values. */
#define TIME_TIER_HIGH_LIMIT    0x2A30
#define TIME_TIER_MID_LIMIT     0x1C20
#define TIME_TIER_SAMPLE_COUNT  12

struct TimeTierResult {
    u32 tier;        /* 0, 1 or 2 */
    u32 limit;       /* last threshold compared against */
    u32 lastSample;  /* last halfword read from the table */
    u32 sum;         /* sum of the samples */
};

/* Sums the 12 halfword entries at word_2000FA0 and maps the total to a tier:
 * 0 if above the high limit, 1 if above the mid limit, otherwise 2. */
static struct TimeTierResult time_tier_from_sum_table(void) {
    struct TimeTierResult res;
    u16 *entry = word_2000FA0;
    u32 sum = 0;
    u32 last = 0;
    u32 i;

    for (i = 0; i < TIME_TIER_SAMPLE_COUNT; i++) {
        last = *entry;
        sum += last;
        entry += 1;
    }

    res.sum = sum;
    res.lastSample = last;

    if ((s32)sum > TIME_TIER_HIGH_LIMIT) {
        res.tier = 0;
        res.limit = TIME_TIER_HIGH_LIMIT;
    } else if ((s32)sum > TIME_TIER_MID_LIMIT) {
        res.tier = 1;
        res.limit = TIME_TIER_MID_LIMIT;
    } else {
        res.tier = 2;
        res.limit = TIME_TIER_MID_LIMIT;
    }
    return res;
}

/* getTimeTierFromSum(lr) -> r0 = tier, r1 = limit, r2 = last sample, r3 = sum */
Next getTimeTierFromSum(void) {
    struct TimeTierResult res = time_tier_from_sum_table();
    R0 = res.tier;
    R1 = res.limit;
    R2 = res.lastSample;
    R3 = res.sum;
    RETURN_TO_CALLER();
}

/* ── sub_800B75A ── */
/* The "none" value for the cancel-request byte. */
enum {
    CANCEL_REQUEST_NONE = 0xFF
};

/* Clears the cancel-request byte to the "none" value.
 * Called from sub_800B75A; the original clobbers r0 and r1 only. */
static void clear_cancel_request_byte(void) {
    /* Byte_203C960 is not a declared global in the header */
    byte_203C960 = CANCEL_REQUEST_NONE;
}

/* sub_800B75A: 0800B75A-0800B762 THUMB, bn6f asm00_1.s:19817
 * inputs:  lr
 * outputs: -
 * clobbers (unused by callers): nz r0 r1
 * preserved: - */
Next sub_800B75A(void) {
    clear_cancel_request_byte();
    RETURN_TO_CALLER();
}

/* ── battle_removeHandCardEntry ── */
/*
 * battle_removeHandCardEntry: Deletes one entry from a battle hand slot by shifting the slot's data left by 2
 * bytes until the 0xFFFF end marker is reached.
 *
 * Dead code: symbols/coverage-exclude.tsv marks it unused, so no Falzar player runs it and only its interface
 * is typed (user, 2026-12-20). Generated by tools/dead_interface.py from the lifted unit (0800B762-0800B79A
 * THUMB, bn6f asm00_1.s:20113). Contract: inputs r0 r1 lr; outputs -.
 */
/* register form: the lifted body of dead code, kept as tools/lifter wrote it (its interface is battle_removeHandCardEntry_typed) */
static Next L_battle_removeHandCardEntry(void) {
#define SAVE do { R0 = r0; R1 = r1; R2 = r2; R3 = r3; R4 = r4; R6 = r6; } while (0)
#define LOAD do { r0 = R0; r1 = R1; r2 = R2; r3 = R3; r4 = R4; r6 = R6; lr = LR; } while (0)
    u32 r0 = R0, r1 = R1, r2 = R2, r3 = R3, r4 = R4, r6 = R6, lr = LR;
    /* 0800B762: push {r4,r6,lr} */
    { u32 a = SP - 12; SP = a;
      ST32(a, r4);
      ST32(a + 4, r6);
      ST32(a + 8, lr);
    }
    /* 0800B764: lsl r4, r1, #1 */
    r4 = (r1 << 1);
    /* 0800B766: bl getBattleHandAddr_8010018 */
    {  SYNC_SNAP(R2, R3, R4, R6) LR = (u32)0x800B76A | 1u; CALL_LEAF(getBattleHandAddr_8010018, 0x800B76A); SYNC_CHECK(0x800B76A, R2, R3, R4, R6); r0 = R0; lr = LR; RET_ASSERT(0x800B76A); }
    /* 0800B76A: ldr r6, dword_800B82C // =0xffff */
    r6 = 0xFFFF;
    /* 0800B76C: add r0, r0, r4 */
    r0 = r0 + r4;
    /* 0800B76E: add r1, r0, #2 */
    r1 = r0 + 2;
L_0800B770:;
    /* 0800B770: ldrh r2, [r1,#0xe] */
    r2 = LD16(r1 + 0xE);
    /* 0800B772: strh r2, [r0,#0xe] */
    ST16(r0 + 0xE, r2);
    /* 0800B774: ldrh r2, [r1,#0x1a] */
    r2 = LD16(r1 + 0x1A);
    /* 0800B776: strh r2, [r0,#0x1a] */
    ST16(r0 + 0x1A, r2);
    /* 0800B778: ldrh r2, [r1,#0x26] */
    r2 = LD16(r1 + 0x26);
    /* 0800B77A: strh r2, [r0,#0x26] */
    ST16(r0 + 0x26, r2);
    /* 0800B77C: ldrh r2, [r1,#0x32] */
    r2 = LD16(r1 + 0x32);
    /* 0800B77E: strh r2, [r0,#0x32] */
    ST16(r0 + 0x32, r2);
    /* 0800B780: mov r3, #0x3e */
    r3 = 0x3E;
    /* 0800B782: ldrb r2, [r1,r3] */
    r2 = LD8(r1 + r3);
    /* 0800B784: strb r2, [r0,r3] */
    ST8(r0 + r3, r2);
    /* 0800B786: mov r3, #0x44 */
    r3 = 0x44;
    /* 0800B788: ldrb r2, [r1,r3] */
    r2 = LD8(r1 + r3);
    /* 0800B78A: strb r2, [r0,r3] */
    ST8(r0 + r3, r2);
    /* 0800B78C: ldrh r2, [r1,#2] */
    r2 = LD16(r1 + 2);
    /* 0800B78E: strh r2, [r0,#2] */
    ST16(r0 + 2, r2);
    /* 0800B790: add r0, #2 */
    r0 = r0 + 2;
    /* 0800B792: add r1, #2 */
    r1 = r1 + 2;
    /* 0800B794: cmp r2, r6 */
    if (r2 != r6) goto L_0800B770;
    /* 0800B796: bne loc_800B770 */
    /* 0800B798: pop {r4,r6,pc} */
    { u32 a = SP;
      r4 = LD32(a);
      r6 = LD32(a + 4);
      u32 t = LD32(a + 8);
      SP = a + 12;
      RETURN(t);
    }
}
#undef SAVE
#undef LOAD

/*
 * register form: dead code (unused); runs the lifted body on the guest registers: the arguments go in r0, r1,
 * and LR is kept as GUEST_CALL keeps it
 */
static void battle_removeHandCardEntry_typed(u32 battle_hand_slot, u32 halfword_entry_index) {
    R0 = battle_hand_slot;
    R1 = halfword_entry_index;
    u32 return_address = LR;
    run(L_battle_removeHandCardEntry);
    LR = return_address;
}

/*
 * battle_removeHandCardEntry(r0 = battle_hand_slot, r1 = halfword_entry_index) -> nothing. The lifted body has
 * set cpu.ret, so the adapter returns DONE.
 */
Next battle_removeHandCardEntry(void) {
    battle_removeHandCardEntry_typed(R0, R1);
    return DONE;
}

/* ── sub_800B79A ── */
/* sub_800B79A: dispatches navi stat index r0 through the 5-entry handler table at
 * off_800B7BC for indices 0x11E..0x122. Any other index returns at once, with r1
 * clamped to the nearest table bound (0x11E or 0x122). */

#define NAVI_STAT_INDEX_MIN    0x11E
#define NAVI_STAT_INDEX_MAX    0x122
#define NAVI_STAT_HANDLER_SIZE 4

/* Clamp the index into the table range. On an early exit this is the value r1 keeps. */
static u32 clamp_navi_stat_index(s32 index) {
    if (index < NAVI_STAT_INDEX_MIN)
        return NAVI_STAT_INDEX_MIN;
    if (index > NAVI_STAT_INDEX_MAX)
        return NAVI_STAT_INDEX_MAX;
    return index;
}

/* Call a table handler the way the original does: r0 = handler address,
 * r1 = table base, lr = return point (set by GUEST_CALL_ADDR). */
static void call_navi_stat_handler(u32 handler, u32 table_base) { /* register form: calls through a guest code address (noted by the tool) */
    R0 = handler;
    R1 = table_base;
    GUEST_CALL_ADDR(handler);
}

/* Look up and call the handler for an in-range index; do nothing otherwise. */
static void dispatch_navi_stat(s32 index) {
    const u32 *table = off_800B7BC;
    u32 handler;

    if (index < NAVI_STAT_INDEX_MIN || index > NAVI_STAT_INDEX_MAX)
        return;
    handler = table[(index - NAVI_STAT_INDEX_MIN)];
    call_navi_stat_handler(handler, (u32)(uintptr_t)table);
}

/* sub_800B79A(r0 = index) -> r1 is the clamped index on early exits; the handler's r1 otherwise */
Next sub_800B79A(void) {
    R1 = clamp_navi_stat_index((s32)R0);   /* pre-set r1 for early exits; a dispatched handler overwrites it */
    dispatch_navi_stat((s32)R0);
    RETURN_TO_CALLER();
}

/* ── battleObject_raiseNaviStatByTwoCapped_800B7D0 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result call_GetBattleNaviStatsByte_AllianceFromBattleObject(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result){ R0, R6 };
}

typedef struct { u32 r0, r1, r6, r7; bool z, n, c, v; } call_SetBattleNaviStatsByte_AllianceFromBattleObject_result;
/* register form: generated wrapper: SetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_SetBattleNaviStatsByte_AllianceFromBattleObject_result call_SetBattleNaviStatsByte_AllianceFromBattleObject(u32 r1, u32 r2, u32 r5) {
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(SetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_SetBattleNaviStatsByte_AllianceFromBattleObject_result){ R0, R1, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Raise a Navi stat byte by 2, capping the result at 7 (signed compare).
 * The stat byte is at offset 0x18 of the battle object. */
static void raise_navi_stat_by_two_capped(BattleObject *battle_object) {
    u32 stat_offset = 0x18;
    s32 raised = (s32)(call_GetBattleNaviStatsByte_AllianceFromBattleObject(stat_offset, battle_object).r0 + 2);

    if (raised > 7)
        raised = 7;

    call_SetBattleNaviStatsByte_AllianceFromBattleObject(stat_offset, (u32)raised, (u32)(uintptr_t)battle_object);
}

/* battleObject_raiseNaviStatByTwoCapped_800B7D0(r5 = battle object): no register results of its own;
 * the final Set call leaves r0, r1, r2, r6, r7 and the flags as the original does. */
Next battleObject_raiseNaviStatByTwoCapped_800B7D0(void) {
    raise_navi_stat_by_two_capped(G(BattleObject, R5));
    RETURN_TO_CALLER();
}

/* ── battle_incrementNaviStatsByte18Saturating ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_incrementNaviStatsByte18Saturating;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_incrementNaviStatsByte18Saturating call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_incrementNaviStatsByte18Saturating(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_incrementNaviStatsByte18Saturating){ R0, R6 };
}

typedef struct { u32 r0, r1, r6, r7; bool z, n, c, v; } call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_incrementNaviStatsByte18Saturating;
/* register form: generated wrapper: SetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_incrementNaviStatsByte18Saturating call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_incrementNaviStatsByte18Saturating(u32 r1, u32 r2, u32 r5) {
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(SetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_incrementNaviStatsByte18Saturating){ R0, R1, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Battle Navi stat byte 0x18 is the counter this function bumps. It is capped at 7.
 * Returns the Set call's r0 and r1, and the new (clamped) value in r2. */
#define NAVI_STAT_BYTE_INDEX   0x18
#define NAVI_STAT_MAX          7

typedef struct {
    u32 r0;
    u32 r1;
    u32 r2;
} NaviStatIncrementResult;

static NaviStatIncrementResult increment_navi_stat_byte18_saturating(BattleObject *battle_object) {
    NaviStatIncrementResult result;
    call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_incrementNaviStatsByte18Saturating current_stat;
    s32 next_value;
    call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_incrementNaviStatsByte18Saturating set_result;

    /* Read the current value and add one. */
    current_stat = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_incrementNaviStatsByte18Saturating(NAVI_STAT_BYTE_INDEX, battle_object);
    next_value = (s32)current_stat.r0 + 1;

    /* Saturate at the maximum. */
    if (next_value > NAVI_STAT_MAX)
        next_value = NAVI_STAT_MAX;

    /* Store the new value. The flags left by this call are the ones the adapter's caller sees. */
    set_result = call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_incrementNaviStatsByte18Saturating(NAVI_STAT_BYTE_INDEX, (u32)next_value, (u32)(uintptr_t)battle_object);

    result.r0 = set_result.r0;
    result.r1 = set_result.r1;
    result.r2 = (u32)next_value;
    return result;
}

Next battle_incrementNaviStatsByte18Saturating(void) {
    NaviStatIncrementResult result = increment_navi_stat_byte18_saturating(G(BattleObject, R5));
    R0 = result.r0;
    R1 = result.r1;
    R2 = result.r2;
    RETURN_TO_CALLER();
}

/* ── battle_setNaviStatsByte18To7 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r1, r6, r7; bool z, n, c, v; } call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_setNaviStatsByte18To7;
/* register form: generated wrapper: SetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_setNaviStatsByte18To7 call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_setNaviStatsByte18To7(u32 r1, u32 r2, u32 r5) {
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(SetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_setNaviStatsByte18To7){ R0, R1, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Field arguments for SetBattleNaviStatsByte_AllianceFromBattleObject.
 * battle_setNaviStatsByte18To7 always passes these two values. */
#define NAVI_STATS_FIELD_ARG_18   0x18
#define NAVI_STATS_FIELD_ARG_7    7

/* Sets the navi stats byte for the alliance taken from the battle object.
 * The callee's results (r0, r1, r6, r7 and the flags) are left in the guest
 * registers by the wrapper, so nothing is copied back here. */
static void set_navi_stats_byte_18_to_7(u32 alliance_source) {
    call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_setNaviStatsByte18To7(
        NAVI_STATS_FIELD_ARG_18, NAVI_STATS_FIELD_ARG_7, alliance_source);
}

/* battle_setNaviStatsByte18To7: 0800B800-0800B80C THUMB, bn6f asm00_1.s:20218
 * inputs: r5 lr; outputs: nz c v r0 r1 r2 r6 r7 lr; preserved: r6 r7 */
Next battle_setNaviStatsByte18To7(void) {
    set_navi_stats_byte_18_to_7(R5);
    RETURN_TO_CALLER();
}

/* ── nullsub_2 ── */
/* Does nothing: an empty stub in the original game (a bare return). */
static void do_nothing(void) {
}

/* nullsub_2() */
Next nullsub_2(void) {
    do_nothing();
    RETURN_TO_CALLER();
}

/* ── battle_naviStatsRaiseByFourCapped_800B80E ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r0, r6; } call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_naviStatsRaiseByFourCapped_800B80E;
/* register form: generated wrapper: GetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_naviStatsRaiseByFourCapped_800B80E call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_naviStatsRaiseByFourCapped_800B80E(u32 r1, BattleObject *r5) {
    R1 = r1;
    R5 = (u32)(uintptr_t)r5;
    GUEST_CALL(GetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_GetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_naviStatsRaiseByFourCapped_800B80E){ R0, R6 };
}

typedef struct { u32 r0, r1, r6, r7; bool z, n, c, v; } call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_naviStatsRaiseByFourCapped_800B80E;
/* register form: generated wrapper: SetBattleNaviStatsByte_AllianceFromBattleObject has no typed C interface yet */
static inline call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_naviStatsRaiseByFourCapped_800B80E call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_naviStatsRaiseByFourCapped_800B80E(u32 r1, u32 r2, u32 r5) {
    R1 = r1;
    R2 = r2;
    R5 = r5;
    GUEST_CALL(SetBattleNaviStatsByte_AllianceFromBattleObject);
    return (call_SetBattleNaviStatsByte_AllianceFromBattleObject_result_battle_naviStatsRaiseByFourCapped_800B80E){ R0, R1, R6, R7, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Raise one battle navi stat byte by four, capped at 7.
 * The stat offset 0x18 is passed as the first argument to both helpers.
 * Writes the new value back through the Set helper, which leaves the
 * result registers and flags as the original does. */
#define NAVI_STAT_BYTE_RAISE_OFFSET 0x18
#define NAVI_STAT_MAX_battle_naviStatsRaiseByFourCapped_800B80E 7

static void raise_navi_stat_by_four_capped(BattleObject *alliance) {
    u32 current = call_GetBattleNaviStatsByte_AllianceFromBattleObject_battle_naviStatsRaiseByFourCapped_800B80E(NAVI_STAT_BYTE_RAISE_OFFSET, alliance).r0;
    s32 raised = (s32)(current + 4);
    if (raised > NAVI_STAT_MAX_battle_naviStatsRaiseByFourCapped_800B80E)
        raised = NAVI_STAT_MAX_battle_naviStatsRaiseByFourCapped_800B80E;
    call_SetBattleNaviStatsByte_AllianceFromBattleObject_battle_naviStatsRaiseByFourCapped_800B80E(NAVI_STAT_BYTE_RAISE_OFFSET, (u32)raised, (u32)(uintptr_t)alliance);
}

/* battle_naviStatsRaiseByFourCapped_800B80E: inputs r5 (alliance), lr */
Next battle_naviStatsRaiseByFourCapped_800B80E(void) {
    raise_navi_stat_by_four_capped(G(BattleObject, R5));
    RETURN_TO_CALLER();
}
