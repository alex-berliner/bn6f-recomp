/*
 * asm01.c: readable functions of bn6f asm01.s, in address order.
 *
 * Laid out by tools/layout.py: a function converted on its own (the model farm) lives in
 * the file of the bn6f source that defines it, a big source in parts (tools/layout.txt).
 * Each function's part starts at its `── NAME ──` line and holds what it needs.
 */
#include "game.h"
#include "runtime.h"

/* ── chatbox_resetPrinterState_801FE00 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; } call_ZeroFillByEightWords_result;
/* register form: generated wrapper: ZeroFillByEightWords has no typed C interface yet */
static inline call_ZeroFillByEightWords_result call_ZeroFillByEightWords(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByEightWords);
    return (call_ZeroFillByEightWords_result){ R2, R3 };
}

/* Reset the chatbox printer state: clear the word at eStruct203F7D8, clear the
 * halfword at eFlags2036782, set the byte at byte_2036784 to 0xFF, then zero-fill
 * the link transfer buffer (0x200 words) and dword_203CBE0 (0x100 words). */
static void reset_printer_state(void) {
    ST32(A_eStruct203F7D8, 0);
    eFlags2036782 = 0;
    byte_2036784 = 0xFF;
    call_ZeroFillByEightWords(A_battleLinkTransferBuffer, 0x200);
    call_ZeroFillByEightWords(A_dword_203CBE0, 0x100);
}

Next chatbox_resetPrinterState_801FE00(void) {
    reset_printer_state();
    RETURN_TO_CALLER();
}

/* ── battle_startOrRestartEffectsOverlay_801FE24 ── */
/* Battle-effects overlay constants used by start_link_session. */
enum {
    EFFECTS_OVERLAY_ID = 0x10,       /* battle-effects overlay number */
    EFFECTS_LAYOUT_RECORD = 2,       /* layout record passed to the camera setup; meaning not yet known */
    EFFECT_BIT_RECONFIGURE = 8,      /* battle effect bit: reconfigure without a link reset */
    EFFECTS_MODE_START = 5,          /* sub_803DCE8 mode: fresh start after a link reset */
};

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: GetBattleEffects has no typed C interface yet */
static inline u32 call_GetBattleEffects(void) {
    GUEST_CALL(GetBattleEffects);
    return R0;
}

typedef struct { u32 state_byte; bool z, n; } call_notZero_eByte200AD04_result;
/* register form: generated wrapper: notZero_eByte200AD04 has no typed C interface yet */
static inline call_notZero_eByte200AD04_result call_notZero_eByte200AD04(void) {
    GUEST_CALL(notZero_eByte200AD04);
    return (call_notZero_eByte200AD04_result){ R1, ZERO_FLAG(), NEGATIVE_FLAG() };
}

void reset_link_state_for_new_use(u32 value);
/* generated wrapper: eLinkState_ResetForNewUse_803DE88 calls its typed function reset_link_state_for_new_use directly (C values, no guest registers) */
static inline void call_eLinkState_ResetForNewUse_803DE88(u32 value) {
    reset_link_state_for_new_use(value);
}

typedef struct { u32 camera_state, buffer_a, buffer_b; } call_sub_803DCE8_result;
/* register form: generated wrapper: sub_803DCE8 has no typed C interface yet */
static inline call_sub_803DCE8_result call_sub_803DCE8(u32 r0, u32 r1, u32 r2, u32 r3) {
    R0 = r0;
    R1 = r1;
    R2 = r2;
    R3 = r3;
    GUEST_CALL(sub_803DCE8);
    return (call_sub_803DCE8_result){ R5, R6, R7 };
}

/* State handed through the session setup: the camera state block and the two buffers. */
typedef struct { u32 camera_state, buffer_a, buffer_b; } SessionState;

/* Sets up the link session. The three values come in unchanged and go back out
 * unchanged when the early return is taken. */
static SessionState start_link_session(u32 camera_state, u32 buffer_a, u32 buffer_b) {
    SessionState out = { camera_state, buffer_a, buffer_b };
    call_sub_803DCE8_result setup;

    if (call_GetBattleEffects() & EFFECT_BIT_RECONFIGURE) {
        /* Reconfigure in place, keeping the link state (restart mode 0). */
        setup = call_sub_803DCE8(EFFECTS_OVERLAY_ID, 0, EFFECTS_LAYOUT_RECORD, 0);
    } else {
        /* Nothing to do unless the link-state check reports a nonzero result. */
        if (call_notZero_eByte200AD04().z)
            return out;
        call_eLinkState_ResetForNewUse_803DE88(0);
        setup = call_sub_803DCE8(EFFECTS_OVERLAY_ID, 0, EFFECTS_LAYOUT_RECORD, EFFECTS_MODE_START);
    }

    /* Mark the session as started, then return the results of the setup call. */
    eStruct203F7D8.Unk_00 = 1;
    out.camera_state = setup.camera_state;
    out.buffer_a = setup.buffer_a;
    out.buffer_b = setup.buffer_b;
    return out;
}

/* battle_startOrRestartEffectsOverlay_801FE24: the three state values in, the same three out. */
Next battle_startOrRestartEffectsOverlay_801FE24(void) {
    SessionState state = start_link_session(R5, R6, R7);
    R5 = state.camera_state;
    R6 = state.buffer_a;
    R7 = state.buffer_b;
    RETURN_TO_CALLER();
}

/* ── battle_getSubstateFinishedFlag_801FE5E ── */
/* battle_getSubstateFinishedFlag_801FE5E: 0801FE5E-0801FE64 THUMB, bn6f asm01.s:66
 * Returns the substate-finished byte and the address of its struct.
 * Flags and other registers are not touched. */
typedef struct {
    u32 struct_addr;   /* address of eStruct203F7D8 */
    u32 finished;      /* zero-extended byte at offset 0 of that struct */
} SubstateFinishedRead;

static SubstateFinishedRead read_substate_finished_flag(void) {
    SubstateFinishedRead read;
    read.struct_addr = A_eStruct203F7D8;
    read.finished = eStruct203F7D8.Unk_00;
    return read;
}

/* battle_getSubstateFinishedFlag_801FE5E: returns the finished flag and the struct address */
Next battle_getSubstateFinishedFlag_801FE5E(void) {
    SubstateFinishedRead read = read_substate_finished_flag();
    R0 = read.finished;
    R3 = read.struct_addr;
    RETURN_TO_CALLER();
}

/* ── battle_clearSubstateFlag_801FE64 ── */
/* Clear the battle substate flag byte. Returns its address, which the original leaves in r1. */
static u32 clear_substate_flag(void) {
    u32 flag_addr = A_eStruct203F7D8;
    ST8(flag_addr, 0);
    return flag_addr;
}

/* battle_clearSubstateFlag_801FE64(lr) -> r1 (r0 clobbered) */
Next battle_clearSubstateFlag_801FE64(void) {
    R1 = clear_substate_flag();
    RETURN_TO_CALLER();
}

/* ── battle_updateCustomGauge_801FE6C ── */
/* Register-form helpers: each calls a game function outside this file which has no typed C
 * interface yet. They put arguments in R0.., call the function, and return the result. */

static bool test_event_flag(u16 flag) {
    /* Register form: calls TestEventFlagFromImmediate outside this file, which has no typed C
     * interface yet. The original loads r0 = 0x17 (section) then r1 = flag as the flag id. */
    R0 = 0x17;
    R1 = flag;
    GUEST_CALL(TestEventFlagFromImmediate);
    return !ZERO_FLAG();          /* Z set => flag is clear */
}

static bool battle_effects_has_8(void) {
    /* Register form: calls GetBattleEffects outside this file, which has no typed C interface
     * yet. Mirrors `GetBattleEffects; mov r1, #8; tst r0, r1`. */
    GUEST_CALL(GetBattleEffects);
    R1 = 8;
    return ((R0 & R1) != 0);
}

static u32 sub_8144D04_call(u32 arg) {
    /* Register form: calls battle_getTimerEnableFlag outside this file, which has no typed C interface yet. */
    R0 = arg;
    GUEST_CALL(battle_getTimerEnableFlag);
    return R0;
}

static u8 sub_803DEB4_call(void) {
    /* Register form: calls battle_updateLinkState_803DEB4 outside this file, which has no typed C interface yet.
     * Returns the chosen step byte (the original stores r0 as a byte). */
    GUEST_CALL(battle_updateLinkState_803DEB4);
    return (u8)R0;
}

static void copy_words(u32 src, u32 dst, u32 size) {
    /* Register form: calls CopyWords outside this file, which has no typed C interface yet. */
    R0 = src;
    R1 = dst;
    R2 = size;
    GUEST_CALL(CopyWords);
}

/* Reads/writes the small struct at eStruct203F7D8 used by this routine. */
static u8  e_state_byte0(void)      { return eStruct203F7D8.Unk_00; }
static u8  e_state_byte1(void)      { return eStruct203F7D8.Unk_01; }
static void e_state_set_byte1(u8 v) { eStruct203F7D8.Unk_01 = v; }

enum {
    E_STEP_DEFAULT = 2,            /* not busy; nothing decided yet */
    E_STEP_BUSY    = 4,            /* a transition step is in flight */
};

/* One step of the bus/deck transition driver. Saves the previous step byte, force-sets the
 * state to E_STEP_DEFAULT, then either kicks off a transition or copies fresh defaults
 * depending on the current day-1 flag and the current battle-effects mask. */
static void do_step(u8 prev_step) {
    e_state_set_byte1(E_STEP_DEFAULT);

    if (e_state_byte0() == 0) {
        /* First-time init: copy the two default 0x10-byte blobs into the per-step buffers. */
        copy_words(A_eStruct2036780, A_unk_20399F0, 0x10);
        copy_words(A_eStruct2036780, A_unk_2039A00, 0x10);
        return;
    }

    if (!test_event_flag(0x172D)) {
        /* Event 0x172D not set: pick a new step based on whether bit 0x8 of the current
         * battle-effects word is clear. When clear, run battle_updateLinkState_803DEB4 to choose the step;
         * when set, restore whatever was saved (the original redundantly reloads the byte). */
        if (battle_effects_has_8()) {
            e_state_set_byte1(prev_step);
            (void)e_state_byte1();                   /* mirrored load after the store */
        } else {
            e_state_set_byte1(sub_803DEB4_call());
        }
        return;
    }

    /* Event 0x172D set path. Restore the previous step first, then check the new value. */
    e_state_set_byte1(prev_step);
    if (e_state_byte1() != E_STEP_DEFAULT)
        return;

    /* Bit 0x8 of the current battle-effects word must be set to enter the questioning
     * sequence below. */
    if (!battle_effects_has_8())
        return;

    /* Two-step handshake with battle_getTimerEnableFlag: ask with arg 0, then with arg 3. If both
     * answer "1" we leave the step alone; otherwise commit step 4 (E_STEP_BUSY). */
    if (sub_8144D04_call(0) == 1 && sub_8144D04_call(3) == 1)
        return;
    e_state_set_byte1(E_STEP_BUSY);
}

Next battle_updateCustomGauge_801FE6C(void) {
    u8 prev_step = e_state_byte1();
    do_step(prev_step);
    RETURN_TO_CALLER();
}

/* ── eStruct203F7D8_getUnk01 ── */
/* eStruct203F7D8_getUnk01: returns the byte at offset 1 of the eStruct203F7D8 block.
 * Returns the byte zero-extended in r0. */
u32 get_eStruct203F7D8_unk01(void) {
    return eStruct203F7D8.Unk_01;
}

/* eStruct203F7D8_getUnk01(lr) -> r0 */
Next eStruct203F7D8_getUnk01(void) {
    R0 = get_eStruct203F7D8_unk01();
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_dispatchStateHandler_801FEEE ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 jumpOffset; } call_eStruct200BC30_getJumpOffset00_result;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result call_eStruct200BC30_getJumpOffset00(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result){ R0 };
}

/* Calls a guest handler through a code address with ctx in r0.
 * Register form: the target is reached by "mov lr, pc; bx r2", so the address
 * must be placed in r2 and the callee's return value is left in r0. */
static u32 dispatch_through_address(u32 handler, u32 ctx) {
    R0 = ctx;
    R2 = handler;
    GUEST_CALL_ADDR(handler);
    return R0;
}

/* Runs the handler for the current state of the 200BC30 record: its first byte is the offset into the
 * handler jump table. The context is passed through. */
void dispatch_state_handler(u32 ctx) {
    u32 jumpOffset = call_eStruct200BC30_getJumpOffset00().jumpOffset;
    u32 handler = off_801FF08[jumpOffset / sizeof(*off_801FF08)]; /* Handler jump table */
    dispatch_through_address(handler, ctx);
}

/* eStruct200BC30_dispatchStateHandler_801FEEE: r0 = context -> handler runs, r0 clobbered */
Next eStruct200BC30_dispatchStateHandler_801FEEE(void) {
    dispatch_state_handler(R0);
    RETURN_TO_CALLER();
}

/* ── battle_exchangeLinkPackets_801FF18 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { u32 r2, r3; bool v; } call_input_recordStateChangeForEntry_800A0D6_result;
/* register form: generated wrapper: input_recordStateChangeForEntry_800A0D6 has no typed C interface yet */
static inline call_input_recordStateChangeForEntry_800A0D6_result call_input_recordStateChangeForEntry_800A0D6(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(input_recordStateChangeForEntry_800A0D6);
    return (call_input_recordStateChangeForEntry_800A0D6_result){ R2, R3, OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r4, r5; bool c, v; } call_link_getSlotState_803F740_result;
/* register form: generated wrapper: link_getSlotState_803F740 has no typed C interface yet */
static inline call_link_getSlotState_803F740_result call_link_getSlotState_803F740(u32 r0, u32 r2) {
    R0 = r0;
    R2 = r2;    /* the callee leaves r2 as it was when the link mode has no slot table */
    GUEST_CALL(link_getSlotState_803F740);
    return (call_link_getSlotState_803F740_result){ R0, R2, R4, R5, CARRY_FLAG(), OVERFLOW_FLAG() };
}

u32 link_is_connected(void);
/* generated wrapper: net_isLinkConnected_803EA2C calls its typed function link_is_connected directly (C values, no guest registers) */
static inline u32 call_net_isLinkConnected_803EA2C(void) {
    return link_is_connected();
}

/* Battle-link per-frame exchange: when the mode is 2, handle both players'
 * received packets, then record our own held buttons, state flags and slot
 * state in the outgoing packet. r2/r3 are left behind by the callees; r2 is
 * the masked state bits (0) when player 1's packet carries none, and
 * link_getSlotState_803F740 keeps it when the link mode has no slot table. */
static void battle_link_exchange(u32 mode, Toolkit *toolkit) {
    u32 linkState, recvBase, battleState, transferBuf, info, held, idx, counter;
    u32 left_r2 = 0;    /* the original's r2 when it calls link_getSlotState_803F740 */

    if (mode != 2)
        return;

    linkState = A_eStruct203F7D8;
    recvBase = A_unk_20399F0;
    battleState = (uintptr_t)toolkit->BattleStatePtr;
    transferBuf = A_battleLinkTransferBuffer;

    /* Packet from player 0 */
    info = LD16(recvBase + 2);
    if (info & 0xFC00) {
        call_input_recordStateChangeForEntry_800A0D6(0, info);
        G(BattleState, battleState)->BackgroundType = LD8(recvBase + 6);
        unk_2036120.unk_2C = LD16(recvBase + 0xC);
        idx = LDS8(recvBase + 4);
        if ((s32)idx >= 0)
            ST32(transferBuf + (idx << 2), LD32(recvBase + 8));
    }

    /* Packet from player 1 */
    recvBase += 0x10;
    transferBuf = A_dword_203F5A0;
    info = LD8(linkState);
    if (info != 0)
        info = LD16(recvBase + 2);
    if (LD8(linkState) == 0 || (info & 0xFC00)) {
        left_r2 = call_input_recordStateChangeForEntry_800A0D6(1, info).r2;
        G(BattleState, battleState)->PendingFieldChange = LD8(recvBase + 6);
        unk_20362F0.unk_2C = LD16(recvBase + 0xC);
        idx = LDS8(recvBase + 4);
        if ((s32)idx >= 0)
            ST32(transferBuf + (idx << 2), LD32(recvBase + 8));
    }

    /* Build our outgoing packet */
    u32 out = A_eStruct2036780;
    held = toolkit->JoypadPtr->Held;
    ST16(out + 2, held);
    ST8(out + 6, G(BattleState, toolkit->BattleStatePtr)->StateFlags);
    {
        call_link_getSlotState_803F740_result slot = call_link_getSlotState_803F740(4, left_r2);
        ST16(out + 0xC, slot.r0);
    }

    if (LD8(linkState + 2) & 1) {
        if (call_net_isLinkConnected_803EA2C() != 0)
            return;
        counter = LDS8(linkState + 3) - 1;
        ST8(linkState + 3, counter);
        if ((s32)counter >= 0) {
            /* Send the next queued word */
            ST8(out + 4, counter);
            ST32(out + 8, LD32(A_dword_203CBE0 + (counter << 2)));
            return;
        }
    }

    /* Nothing queued: clear the pending flag and send "no entry" */
    ST8(linkState + 2, LD8(linkState + 2) & ~1u);
    ST8(out + 4, 0xFF);
}

/* battle_exchangeLinkPackets_801FF18(r0 = mode, r10 = toolkit pointer) -> r2, r3 (left by the callees) */
Next battle_exchangeLinkPackets_801FF18(void) {
    battle_link_exchange(R0, G(Toolkit, R10));
    RETURN_TO_CALLER();
}

/* ── battle_requestSetBattleMode_80200A4 ── */
/* Set the "value" byte of eStruct203F7D8 and OR the "flags" byte with 1.
 * Returns 1 in r1, leaves r3 pointing at eStruct203F7D8. */
static void set_struct_byte_and_flag(u8 value) {
    eStruct203F7D8.Unk_03 = value;
    eStruct203F7D8.Unk_02 = eStruct203F7D8.Unk_02 | 1;
}

Next battle_requestSetBattleMode_80200A4(void) {
    set_struct_byte_and_flag((u8)R0);
    R1 = 1;
    R3 = A_eStruct203F7D8;
    RETURN_TO_CALLER();
}

/* ── eStruct2038160_clearStruct ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: ZeroFillByWord has no typed C interface yet */
static inline void call_ZeroFillByWord(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(ZeroFillByWord);
}

/* Zero-fill the eStruct2038160 block: 4 bytes (one word) at its address. */
static void clear_eStruct2038160(void) {
    call_ZeroFillByWord(A_eStruct2038160, ZERO_FILL_ONE_WORD_FIELD);
}

/* eStruct2038160_clearStruct: no inputs or outputs. */
Next eStruct2038160_clearStruct(void) {
    clear_eStruct2038160();
    RETURN_TO_CALLER();
}

/* ── battleObject_checkTerminateFlagAndDispatch_8020140 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct { bool z, n; } call_test0x200bc50_0x5_813D60C_result;
/* register form: generated wrapper: test0x200bc50_0x5_813D60C has no typed C interface yet */
static inline call_test0x200bc50_0x5_813D60C_result call_test0x200bc50_0x5_813D60C(void) {
    GUEST_CALL(test0x200bc50_0x5_813D60C);
    return (call_test0x200bc50_0x5_813D60C_result){ ZERO_FLAG(), NEGATIVE_FLAG() };
}

typedef struct { u32 r0; } call_eStruct200BC30_getJumpOffset00_result_battleObject_checkTerminateFlagAndDispatch_8020140;
/* register form: generated wrapper: eStruct200BC30_getJumpOffset00 has no typed C interface yet */
static inline call_eStruct200BC30_getJumpOffset00_result_battleObject_checkTerminateFlagAndDispatch_8020140 call_eStruct200BC30_getJumpOffset00_battleObject_checkTerminateFlagAndDispatch_8020140(void) {
    GUEST_CALL(eStruct200BC30_getJumpOffset00);
    return (call_eStruct200BC30_getJumpOffset00_result_battleObject_checkTerminateFlagAndDispatch_8020140){ R0 };
}

typedef struct { u32 r2, r4, r5, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_sub_813D66C_result;
/* register form: generated wrapper: sub_813D66C has no typed C interface yet */
static inline call_sub_813D66C_result call_sub_813D66C(u32 r4, u32 r5, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(sub_813D66C);
    return (call_sub_813D66C_result){ R2, R4, R5, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

typedef struct { u32 r0, r2, r3, r4, r6, r7, r8, r9, r10, r11, r12; bool c, v; } call_dispatch_803C620_result;
/* register form: generated wrapper: dispatch_803C620 has no typed C interface yet */
static inline call_dispatch_803C620_result call_dispatch_803C620(u32 r2, u32 r4, u32 r5, u32 r6, u32 r8, u32 r9, u32 r11, u32 r12) {
    R2 = r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(dispatch_803C620);
    return (call_dispatch_803C620_result){ R0, R2, R3, R4, R6, R7, R8, R9, R10, R11, R12, CARRY_FLAG(), OVERFLOW_FLAG() };
}

/* Value eStruct200BC30_getJumpOffset00 reports while the battle is in its terminate state. */
#define BATTLE_JUMP_OFFSET_TERMINATE 0xC

/* Opaque battle-context registers that sub_813D66C / dispatch_803C620 pass between them. */
typedef struct {
    u32 r4, r5, r6, r8, r9, r11, r12;
} BattleContextRegs;

/* If the battle-terminate flag is set and the battle state is the terminate state,
 * run sub_813D66C, then dispatch_803C620. Store the dispatcher's result in the
 * BattleTerminate01 byte of eStruct2038160.
 * Every other register result is whatever those callees leave behind. */
static void check_terminate_flag_and_dispatch(BattleContextRegs ctx) {
    if (call_test0x200bc50_0x5_813D60C().z)                  /* terminate flag clear */
        return;
    if (call_eStruct200BC30_getJumpOffset00_battleObject_checkTerminateFlagAndDispatch_8020140().r0 != BATTLE_JUMP_OFFSET_TERMINATE)
        return;

    /* sub_813D66C receives r7 = eStruct2038160 */
    call_sub_813D66C_result prep = call_sub_813D66C(ctx.r4, ctx.r5, ctx.r6, A_eStruct2038160,
                                                    ctx.r8, ctx.r9, ctx.r11, ctx.r12);
    call_dispatch_803C620_result result = call_dispatch_803C620(prep.r2, prep.r4, prep.r5, prep.r6,
                                                                prep.r8, prep.r9, prep.r11, prep.r12);
    ST8(A_eStruct2038160_BattleTerminate01, result.r0);
}

/* battleObject_checkTerminateFlagAndDispatch_8020140(battle context in r4-r6, r8-r12) */
Next battleObject_checkTerminateFlagAndDispatch_8020140(void) {
    /* register form: the original pushes and pops r7. The sub_813D66C wrapper loads
     * r7 with eStruct2038160, so the caller's r7 must be put back afterwards. */
    u32 saved_r7 = R7;
    check_terminate_flag_and_dispatch((BattleContextRegs){ R4, R5, R6, R8, R9, R11, R12 });
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── eStruct2038160_getBattleTerminate01 ── */
/* eStruct2038160_getBattleTerminate01: read the BattleTerminate01 flag (byte offset 1)
 * from the global eStruct2038160 struct and return it in r0.
 *   inputs:  lr
 *   outputs: r0
 */
Next eStruct2038160_getBattleTerminate01(void) {
    R0 = LD8(A_eStruct2038160 + (A_eStruct2038160_BattleTerminate01 - 0x2038160));
    RETURN_TO_CALLER();
}
