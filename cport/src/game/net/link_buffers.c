/*
 * net/link_buffers.c
 * The send and receive buffers of the link and the results kept from them.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── runPendingWorkIfFlagged_803EA1C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_event_byte_200AD04(void);
/* generated wrapper: notZero_eByte200AD04 calls its typed function read_event_byte_200AD04 directly (C values, no guest registers) */
static inline bool call_notZero_eByte200AD04_runPendingWorkIfFlagged_803EA1C(void) {
    u32 result = read_event_byte_200AD04();
    return result == 0;
}

LinkStateCode probe_link_state(u32 first_context, u32 second_context);

/* Services the pending link-battle work (probes the link state) only when the
 * event byte at 0x200AD04 is non-zero. The link state code is not used here. */
void run_pending_work_if_flagged(u32 first_context, u32 second_context) {
    if (call_notZero_eByte200AD04_runPendingWorkIfFlagged_803EA1C()) {
        return;
    }
    probe_link_state(first_context, second_context);
}

/* runPendingWorkIfFlagged_803EA1C: no results of its own; the caller's values
 * that the link probe may disturb are put back. */
Next runPendingWorkIfFlagged_803EA1C(void) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6, kept_r7 = R7;
    run_pending_work_if_flagged(R4, R5);
    R4 = kept_r4, R5 = kept_r5, R6 = kept_r6, R7 = kept_r7;
    RETURN_TO_CALLER();
}

/* ── net_isLinkConnected_803EA2C ── */
/* eLinkState.Unk_00 holds the link state; this value means the link is fully up. */
enum {
    LINK_STATE_CONNECTED = 0x0C,
};

/* Returns 1 if the link is fully connected, else 0. */
u32 link_is_connected(void) {
    u8 link_state = eLinkState.State;
    if (link_state == LINK_STATE_CONNECTED) {
        return 1;
    }
    return 0;
}

/* net_isLinkConnected_803EA2C(-> return value = 1 if link connected, else 0) */
Next net_isLinkConnected_803EA2C(void) {
    R0 = link_is_connected();
    RETURN_TO_CALLER();
}

/* ── e_getStruct200BC30Byte2 ── */
/* eStruct200BC30, layout as this function uses it: one byte of unknown meaning at offset 0x2. */
typedef struct {
    u8 pad_00[2];
    u8 unk_02;
} Struct200BC30View_e_getStruct200BC30Byte2;

/* Returns the byte at offset 0x2 of the eStruct200BC30 block; its game meaning is not yet known. */
static u8 get_struct200BC30_byte2(void) {
    return ((const Struct200BC30View_e_getStruct200BC30Byte2 *)&eStruct200BC30)->unk_02;
}

/* e_getStruct200BC30Byte2() -> the byte at offset 0x2 of eStruct200BC30. */
Next e_getStruct200BC30Byte2(void) {
    R0 = get_struct200BC30_byte2();
    RETURN_TO_CALLER();
}

/* ── e_setLinkResult ── */
/* eStruct200BC30, layout as this function uses it: the link result/error code is the third byte. */
typedef struct {
    u8 pad_00[2];
    u8 LinkResult;
} LinkResultRecord;

/* Stores the low byte of result as the link result/error code.
 * Returns the address of the record holding it, which the original also leaves for the caller. */
u32 store_link_result(u32 result) {
    ((LinkResultRecord *)&eStruct200BC30)->LinkResult = result;
    return A_eStruct200BC30;
}

Next e_setLinkResult(void) {
    store_link_result(R0);
    RETURN_TO_CALLER();
}

/* ── rfu_shouldRestartWirelessLink ── */
/* Start of eStruct200BC30, layout as this function uses it: the header record has no member at offset 1. */
typedef struct {
    u8 unk_00;
    u8 RestartRequest;
} WirelessLinkState;

/* rfu_shouldRestartWirelessLink: 0803EA50-0803EA58
 * Returns the wireless link's restart-request byte from eStruct200BC30.
 * Non-zero means the wireless link should be restarted. */
u8 rfu_should_restart_wireless_link(void) {
    return ((WirelessLinkState *)&eStruct200BC30)->RestartRequest;
}

/* rfu_shouldRestartWirelessLink(): no arguments; returns the restart flag */
Next rfu_shouldRestartWirelessLink(void) {
    R0 = rfu_should_restart_wireless_link();
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_setByte01 ── */
/* Start of eStruct200BC30, layout as this function uses it: the byte after the first is set at battle entry. */
typedef struct {
    u8 unk_00;
    u8 EntryFlag;
} Struct200BC30Head;

/* Store the battle-entry flag byte in eStruct200BC30; returns the struct's address. */
u32 set_struct_byte_01(u8 value) {
    ((Struct200BC30Head *)&eStruct200BC30)->EntryFlag = value;
    return A_eStruct200BC30;
}

Next eStruct200BC30_setByte01(void) {
    set_struct_byte_01((u8)R0);
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_getJumpOffset00 ── */
/* eStruct200BC30_getJumpOffset00: reads the first byte of the jump-offset record at eStruct200BC30.
 * Returns the byte and the record's address. */

JumpOffsetResult read_jump_offset00(void) {
    JumpOffsetResult result;
    result.table_base = A_eStruct200BC30;
    result.offset_byte = eStruct200BC30.unk_00;
    return result;
}

/* eStruct200BC30_getJumpOffset00( -> r0 = offset byte) */
Next eStruct200BC30_getJumpOffset00(void) {
    JumpOffsetResult result = read_jump_offset00();
    R0 = result.offset_byte;
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_getJumpOffset00_pushpop ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
JumpOffsetResult read_jump_offset00(void);
typedef struct {
    u32 jump_offset;
    u32 aux_value;
} call_eStruct200BC30_getJumpOffset00_result;
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline call_eStruct200BC30_getJumpOffset00_result call_eStruct200BC30_getJumpOffset00(void) {
    JumpOffsetResult result = read_jump_offset00();
    return (call_eStruct200BC30_getJumpOffset00_result){result.offset_byte, result.table_base};
}

/* eStruct200BC30_getJumpOffset00_pushpop: calls eStruct200BC30_getJumpOffset00 and
 * returns to our caller. The original saves the return address, makes the call, then
 * restores the saved address as the return target, so the callee's return address
 * must not leak back to our caller. */
typedef struct {
    u32 jump_offset;
    u32 return_address; /* return address restored after the call */
} JumpOffsetPushPopResult;

static JumpOffsetPushPopResult eStruct200BC30_jump_offset_pushpop(u32 return_address) {
    call_eStruct200BC30_getJumpOffset00_result jump = call_eStruct200BC30_getJumpOffset00();
    JumpOffsetPushPopResult result = {jump.jump_offset, return_address};
    return result;
}

/* eStruct200BC30_getJumpOffset00_pushpop: inputs lr */
Next eStruct200BC30_getJumpOffset00_pushpop(void) {
    JumpOffsetPushPopResult result = eStruct200BC30_jump_offset_pushpop(LR);
    R0 = result.jump_offset;
    LR = result.return_address;
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_setJumpOffset00 ── */
/* Store the low byte of value into the eStruct200BC30 jump-offset byte. */
void eStruct200BC30_store_jump_offset00(u8 offset) {
    eStruct200BC30.unk_00 = offset;
}

/* eStruct200BC30_setJumpOffset00(r0 = offset). Takes no results; r1 is clobbered. */
Next eStruct200BC30_setJumpOffset00(void) {
    eStruct200BC30_store_jump_offset00((u8)R0);
    RETURN_TO_CALLER();
}

/* ── link_dispatchModeHandlerByByte_803EA78 ── */
void init_battle_scratch_state(void);
u32 clear_state_and_set_byte01(void);
u32 reset_battle_scratch_state(void);

/* Mode byte values: byte offsets into the handler table. */
enum {
    MODE_INIT_SCRATCH = 0,
    MODE_CLEAR_STATE = 4,
    MODE_RESET_SCRATCH = 8,
};

/* Run the handler selected by the mode byte of eStruct200BC30. */
void mode_dispatch(void) {
    switch (eStruct200BC30.unk_00) {
    case MODE_INIT_SCRATCH:
        init_battle_scratch_state();
        break;
    case MODE_CLEAR_STATE:
        clear_state_and_set_byte01();
        break;
    case MODE_RESET_SCRATCH:
        reset_battle_scratch_state();
        break;
    default:
        break; /* past the handler table: never happens */
    }
}

/* link_dispatchModeHandlerByByte_803EA78() -> r8, r9, r10, r11, r12 */
Next link_dispatchModeHandlerByByte_803EA78(void) {
    u32 return_addr = LR;
    mode_dispatch();
    LR = return_addr;
    RETURN_TO_CALLER();
}

/* ── battle_resetScratchBuffersAndState_803EA98 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void clear_scratch_buffers(void);
/* generated wrapper: battle_clearScratchBuffers_803EFCC calls its typed function clear_scratch_buffers directly (C values, no guest registers) */
static inline void call_battle_clearScratchBuffers_803EFCC(void) {
    clear_scratch_buffers();
}

void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword_sub_803EA98(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

/* Clear the battle scratch buffers, zero-fill the 0x20-halfword struct at
 * eStruct200F360, then store 0xA6C0 into dword_200F444. */
#define SCRATCH_STRUCT_HALFWORDS 0x20u
#define DWORD_200F444_INIT_VALUE 0xA6C0u

void init_battle_scratch_state(void) {
    call_battle_clearScratchBuffers_803EFCC();
    call_ZeroFillByHalfword_sub_803EA98(A_eStruct200F360, SCRATCH_STRUCT_HALFWORDS);
    /* Dword_200F444 has no declared global in the header */
    dword_200F444 = DWORD_200F444_INIT_VALUE;
}

/* battle_resetScratchBuffersAndState_803EA98: no arguments, no results. */
Next battle_resetScratchBuffersAndState_803EA98(void) {
    init_battle_scratch_state();
    RETURN_TO_CALLER();
}

/* ── link_clearStateAndSetByte1_803EABC ── */
void zero_fill_shared_state_block(void);
void clear_scratch_buffers(void);
u32 set_struct_byte_01(u8 value);

/* Clear the shared state block and the battle scratch buffers, then set byte 1 of eStruct200BC30 to 1.
 * Returns that same 1. */
u32 clear_state_and_set_byte01(void) {
    zero_fill_shared_state_block();
    clear_scratch_buffers();
    set_struct_byte_01(1);
    return 1;
}

/* link_clearStateAndSetByte1_803EABC(lr) -> returns to the caller's lr (the original's push {lr} / pop {pc}). */
Next link_clearStateAndSetByte1_803EABC(void) {
    u32 return_addr = LR; /* saved on entry, as push {lr} does */
    clear_state_and_set_byte01();
    LR = return_addr; /* restore the return address */
    RETURN_TO_CALLER();
}

/* ── link_clearBuffersAndSetByte1_803EAD0 ── */
void zero_fill_shared_state_block(void);
void clear_scratch_buffers(void);
u32 set_struct_byte_01(u8 value);

enum { STRUCT_200BC30_BYTE_01_SET = 1 }; /* value of byte 01 of eStruct200BC30 after the reset */

/* Clears the shared state block and the scratch buffers, then sets byte 01 of eStruct200BC30.
 * Returns what that last setter returns. */
u32 reset_battle_scratch_state(void) {
    zero_fill_shared_state_block();
    clear_scratch_buffers();
    return set_struct_byte_01(STRUCT_200BC30_BYTE_01_SET);
}

/* link_clearBuffersAndSetByte1_803EAD0: reset the battle scratch state. */
Next link_clearBuffersAndSetByte1_803EAD0(void) {
    reset_battle_scratch_state();
    RETURN_TO_CALLER();
}

/* ── link_dispatchModeHandler_803EAE4 ── */
/* link_dispatchModeHandler_803EAE4: runs one frame of the link in the mode that the first byte of eStruct200BC30 holds, and
 * returns what its handler gives. The callers compare the status with 1, 2 and 4. */

/* the handlers of off_803EAF8 (typed functions, called directly) */
LinkFrameResult update_link_state_and_dispatch(u32 handler_value, u32 handler_record);
LinkFrameResult tick_link_variant_a(Rec_link_tick_state *link);
LinkFrameResult tick_link_variant_b(Rec_link_tick_state *link);

/* Selectors of off_803EAF8 (a byte offset; the ROM words, in order: 0x0803eb05, 0x0803eb15, 0x0803eb61). */
enum {
    RUN_LINK_UPDATE_STATE_AND_DISPATCH = 0,
    RUN_LINK_TICK_RFU_AND_RUN_STEP_VARIANT_A = 4,
    RUN_LINK_TICK_RFU_AND_RUN_STEP_VARIANT_B = 8,
};

LinkFrameResult link_dispatch_mode_handler(void) {
    LinkFrameResult frame = {0, 0};

    switch (eStruct200BC30.unk_00) {
    case RUN_LINK_UPDATE_STATE_AND_DISPATCH:
        frame = update_link_state_and_dispatch(0, 0);
        break;
    case RUN_LINK_TICK_RFU_AND_RUN_STEP_VARIANT_A:
        frame = tick_link_variant_a((Rec_link_tick_state *)&eStruct200BC30);
        break;
    case RUN_LINK_TICK_RFU_AND_RUN_STEP_VARIANT_B:
        frame = tick_link_variant_b((Rec_link_tick_state *)&eStruct200BC30);
        break;
    default: /* out of domain: byte offset 12 or more, or not a multiple of 4 would jump through the code that follows the table */
        break;
    }
    return frame;
}

Next link_dispatchModeHandler_803EAE4(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    LinkFrameResult frame = link_dispatch_mode_handler();
    R0 = frame.status;
    R2 = frame.sound_param;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── link_updateStateAndDispatch_803EB04 ── */
LinkUpdateResult_battle_updateLinkState_803DEB4 update_link_state_battle_updateLinkState_803DEB4(u32 r4, u32 r5);
DispatchResult_e_dispatchStateHandler dispatch_state_handler_e_dispatchStateHandler(u32 arg);

/* The link status that means the state handler must also run. */
enum { LINK_STATUS_NEEDS_DISPATCH = 2 };

/* link_updateStateAndDispatch_803EB04: updates the link state and, when the status asks for it, runs the state handler,
 * which can replace the status. The two values go on to the handlers. */
LinkFrameResult update_link_state_and_dispatch(u32 handler_value, u32 handler_record) {
    LinkUpdateResult_battle_updateLinkState_803DEB4 update =
        update_link_state_battle_updateLinkState_803DEB4(handler_value, handler_record);
    LinkFrameResult frame = {update.status, update.sound_param};

    if (frame.status == LINK_STATUS_NEEDS_DISPATCH) {
        frame.status = dispatch_state_handler_e_dispatchStateHandler(frame.status).value;
    }
    return frame;
}

Next link_updateStateAndDispatch_803EB04(void) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6, kept_r7 = R7;
    LinkFrameResult frame = update_link_state_and_dispatch(R4, R5);
    R4 = kept_r4, R5 = kept_r5, R6 = kept_r6, R7 = kept_r7;
    R0 = frame.status;
    R2 = frame.sound_param;
    RETURN_TO_CALLER();
}

/* ── link_tickRfuAndRunStepVariantA_803EB14 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 status;
    u32 running;
} call_dispatch_803C620_result_sub_803EB14;
/* register form: generated wrapper: dispatch_803C620 has no typed C interface yet */
static inline call_dispatch_803C620_result_sub_803EB14 call_dispatch_803C620_sub_803EB14(void) {
    GUEST_CALL(dispatch_803C620);
    return (call_dispatch_803C620_result_sub_803EB14){R0, R1};
}

/* register form: generated wrapper: rfu_callSub8146F90WithFixedArgs_8146E78 has no typed C interface yet */
static inline void call_rfu_callSub8146F90WithFixedArgs_8146E78(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7; /* the original keeps them; the typed code below does not */
    GUEST_CALL(rfu_callSub8146F90WithFixedArgs_8146E78);
    R4 = r4, R5 = r5, R6 = r6, R7 = r7;
}

/* register form: generated wrapper: rfu_linkStateMachineTick_8148884 has no typed C interface yet */
static inline u32 call_rfu_linkStateMachineTick_8148884(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7; /* the original keeps them; the typed code below does not */
    GUEST_CALL(rfu_linkStateMachineTick_8148884);
    R4 = r4, R5 = r5, R6 = r6, R7 = r7;
    return R2;
}

/* register form: generated wrapper: eStruct200BC30_runStep has no typed C interface yet */
static inline u32 call_eStruct200BC30_runStep(void) {
    GUEST_CALL(eStruct200BC30_runStep);
    return R0;
}

CounterScan find_counter_at_limit(void);

enum {
    LINK_STATUS_STOPPED = 4, /* returned when a stop code was stored, and after a state handler that gave a status */
    STATE_HANDLER_STORED_CODE = 2, /* state handler status: the stop code is left as it is */
    STOP_CODE_STATE_HANDLER = 2,
    COUNTER_LIMIT_FRAMES = 360,  /* what the counters are compared with; the original leaves it in r2 */
    STOP_CODE_COUNTER_LIMIT = 8, /* one of the four link counters has reached its limit */
};

/* Run the state handler of the wireless link. Returns LINK_STATUS_STOPPED when it is no longer running and gave a
 * status, else 0. */
u32 run_link_state_handler_checked(Rec_link_tick_state *link) {
    call_dispatch_803C620_result_sub_803EB14 handled = call_dispatch_803C620_sub_803EB14();

    if (handled.running != 0 || handled.status == 0) {
        return 0;
    }
    if (handled.status != STATE_HANDLER_STORED_CODE) {
        link->StopCode = STOP_CODE_STATE_HANDLER;
    }
    return LINK_STATUS_STOPPED;
}

/* Run the current link step and return its status; when a link counter has reached its limit, the link stops instead. */
LinkFrameResult run_link_step_checked(Rec_link_tick_state *link) {
    LinkFrameResult frame = {call_eStruct200BC30_runStep(), COUNTER_LIMIT_FRAMES};

    if (find_counter_at_limit().reached) {
        link->StopCode = STOP_CODE_COUNTER_LIMIT;
        frame.status = LINK_STATUS_STOPPED;
    }
    return frame;
}

/* link_tickRfuAndRunStepVariantA_803EB14: one frame of the wireless link. */
LinkFrameResult tick_link_variant_a(Rec_link_tick_state *link) {
    u32 status = run_link_state_handler_checked(link);

    if (link->unk_01 == 0) {
        call_rfu_callSub8146F90WithFixedArgs_8146E78();
    } else {
        u32 left_over = call_rfu_linkStateMachineTick_8148884();
        if (status == LINK_STATUS_STOPPED) {
            return (LinkFrameResult){status, left_over};
        }
    }
    return run_link_step_checked(link);
}

Next link_tickRfuAndRunStepVariantA_803EB14(void) {
    LinkFrameResult frame = tick_link_variant_a(G(Rec_link_tick_state, R5));
    R0 = frame.status;
    R2 = frame.sound_param;
    RETURN_TO_CALLER();
}

/* ── link_tickRfuAndRunStepVariantB_803EB60 ── */
/* register form: generated wrapper: rfu_tickLinkStateWithBuffers_8147B3C has no typed C interface yet */
static inline void call_rfu_tickLinkStateWithBuffers_8147B3C(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7; /* the original keeps them; the typed code below does not */
    GUEST_CALL(rfu_tickLinkStateWithBuffers_8147B3C);
    R4 = r4, R5 = r5, R6 = r6, R7 = r7;
}

/* register form: generated wrapper: rfu_tickLinkStepStates_8148FC0 has no typed C interface yet */
static inline u32 call_rfu_tickLinkStepStates_8148FC0(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7; /* the original keeps them; the typed code below does not */
    GUEST_CALL(rfu_tickLinkStepStates_8148FC0);
    R4 = r4, R5 = r5, R6 = r6, R7 = r7;
    return R2;
}

u32 run_link_state_handler_checked(Rec_link_tick_state *link);
LinkFrameResult run_link_step_checked(Rec_link_tick_state *link);

/* link_tickRfuAndRunStepVariantB_803EB60: one frame of the wireless link, with the other pair of receive routines. */
LinkFrameResult tick_link_variant_b(Rec_link_tick_state *link) {
    u32 stopped = run_link_state_handler_checked(link);

    if (link->unk_01 == 0) {
        call_rfu_tickLinkStateWithBuffers_8147B3C();
    } else {
        u32 left_over = call_rfu_tickLinkStepStates_8148FC0();
        if (stopped != 0) {
            return (LinkFrameResult){stopped, left_over};
        }
    }
    return run_link_step_checked(link);
}

Next link_tickRfuAndRunStepVariantB_803EB60(void) {
    LinkFrameResult frame = tick_link_variant_b(G(Rec_link_tick_state, R5));
    R0 = frame.status;
    R2 = frame.sound_param;
    RETURN_TO_CALLER();
}

/* ── clearStruct200BC30_803EBAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_clearStruct200BC30_803EBAC(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Size in bytes of the eStruct200BC30 work struct. */
enum { ESTRUCT200BC30_SIZE = 0x20 };

/* Zero the 0x20-byte eStruct200BC30 block. ZeroFillByWord leaves r2 and r3 as they are
 * after the call, so the adapter below has nothing more to write. */
void clear_eStruct200BC30(void) {
    call_ZeroFillByWord_clearStruct200BC30_803EBAC(A_eStruct200BC30, ESTRUCT200BC30_SIZE);
}

/* clearStruct200BC30_803EBAC(lr) */
Next clearStruct200BC30_803EBAC(void) {
    clear_eStruct200BC30();
    RETURN_TO_CALLER();
}

/* ── sub_803EBB8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_ZeroFillByByte(u8 *dst, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(dst, num_bytes);
}

/* Length in bytes of the block cleared inside eStruct200BC30. */
enum {
    ESTRUCT200BC30_CLEAR_SIZE = 0x20,
};

/* Layout of eStruct200BC30 as this function uses it: a 32-byte block at offset 0x02. */
typedef struct {
    u8 pad_00[2];
    u8 Block[ESTRUCT200BC30_CLEAR_SIZE];
} ClearEStruct200BC30Record;

/* Zero the 32-byte block of eStruct200BC30. */
void clear_eStruct200BC30_block(void) {
    ClearEStruct200BC30Record *record = (ClearEStruct200BC30Record *)&eStruct200BC30;

    call_ZeroFillByByte(record->Block, ESTRUCT200BC30_CLEAR_SIZE);
}

/* sub_803EBB8: no inputs used, no outputs; returns to the caller. */
Next sub_803EBB8(void) {
    clear_eStruct200BC30_block();
    RETURN_TO_CALLER();
}

/* ── resetAndInitStruct200BC30_803EBC8 ── */
/* Size in bytes of the eStruct200BC30 state block cleared on reset. */
enum { ESTRUCT200BC30_SIZE_resetAndInitStruct200BC30_803EBC8 = 0x20 };

/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void store_link_state_34(LinkSyncRecord *value);
/* generated wrapper: linkState_setWord34_803EF84 calls its typed function store_link_state_34 directly (C values, no guest registers) */
static inline void call_sub_803EF84(u32 value) {
    store_link_state_34(G(LinkSyncRecord, value));
}

void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_resetAndInitStruct200BC30_803EBC8(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

void zero_fill_after_setup(void);
/* generated wrapper: link_clearBuffer_803EF60 calls its typed function zero_fill_after_setup directly (C values, no guest registers) */
static inline void call_sub_803EF60(void) {
    zero_fill_after_setup();
}

/* Reset the eStruct200BC30 block: clear its 0x20 bytes, after first running
 * linkState_setWord34_803EF84 on dword_200B1B0 and then link_clearBuffer_803EF60. */
void reset_and_init_struct200BC30(void) {
    call_sub_803EF84(A_dword_200B1B0);
    call_ZeroFillByWord_resetAndInitStruct200BC30_803EBC8(A_eStruct200BC30,
                                                          ESTRUCT200BC30_SIZE_resetAndInitStruct200BC30_803EBC8);
    call_sub_803EF60();
}

/* resetAndInitStruct200BC30_803EBC8: no inputs beyond LR, no outputs. */
Next resetAndInitStruct200BC30_803EBC8(void) {
    reset_and_init_struct200BC30();
    RETURN_TO_CALLER();
}

/* ── e_setJumpOffset ── */
/* Store the jump offset (low byte of the argument) in eStruct200BC30. */
u32 store_jump_offset(u8 offset) {
    eStruct200BC30_JumpOffset05 = offset;
    return A_eStruct200BC30;
}

Next e_setJumpOffset(void) {
    store_jump_offset((u8)R0);
    RETURN_TO_CALLER();
}

/* ── e_getJumpOffset05 ── */
/* Returns the jump offset byte (offset 5) of the eStruct200BC30 block, zero-extended. */
static u32 get_jump_offset_05(void) {
    return eStruct200BC30_JumpOffset05;
}

/* e_getJumpOffset05(void) -> r0 = jump offset 05 */
Next e_getJumpOffset05(void) {
    R0 = get_jump_offset_05();
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_getRef ── */
/* eStruct200BC30_getRef: returns the address of the eStruct200BC30 object. */
Rec_eStruct200BC30 *eStruct200BC30_address(void) {
    return &eStruct200BC30;
}

/* eStruct200BC30_getRef() -> r0 = &eStruct200BC30 */
Next eStruct200BC30_getRef(void) {
    R0 = (u32)(uintptr_t)eStruct200BC30_address();
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_runStep ── */
/* eStruct200BC30_runStep (0803EBFC): run the handler for the current step of the
 * eStruct200BC30 link sequence and return the handler's result (nonzero means the
 * step has finished). */

u32 rfu_service_recv_queue(Rec_rfu_service_recv_queue_entry *entry, u32 *rfu_state);
u32 link_state_step_sub_803EC54(void);

/* Byte offsets into the two-entry step handler table, as kept in JumpOffset05. */
enum { STEP_SERVICE_RECV_QUEUE = 0, STEP_QUEUE_TRANSFER_BUFFER = 4 };

/* rfu_state receives the RFU state from the receive-queue step; the transfer
 * buffer step does not write it. */
static u32 run_step_handler(u32 *rfu_state) {
    u32 step_result = 0;

    switch (eStruct200BC30_JumpOffset05) {
    case STEP_SERVICE_RECV_QUEUE: {
        u32 queue_rfu_state;
        step_result = rfu_service_recv_queue((Rec_rfu_service_recv_queue_entry *)&eStruct200BC30, &queue_rfu_state);
        *rfu_state = queue_rfu_state;
        break;
    }
    case STEP_QUEUE_TRANSFER_BUFFER:
        step_result = link_state_step_sub_803EC54();
        break;
    default: /* past the handler table: out of domain */
        break;
    }
    return step_result;
}

/* eStruct200BC30_runStep(void) */
Next eStruct200BC30_runStep(void) {
    u32 entry_r4 = R4, entry_r5 = R5, entry_r6 = R6, entry_r7 = R7;
    R5 = A_eStruct200BC30;
    R0 = run_step_handler(&R3);
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    R7 = entry_r7;
    RETURN_TO_CALLER();
}

/* ── link_queue0xfePacketIfStatus0x10_803EC1C ── */
u32 test_rfu_status_flags(u32 mask, u32 *status, u32 *state);

u32 check_entry_pair_empty(void);
/* generated wrapper: rfu_checkEntryPairEmpty calls its typed function check_entry_pair_empty directly (C values, no guest registers) */
static inline u32 call_rfu_checkEntryPairEmpty(void) {
    return check_entry_pair_empty();
}

u32 recv_queue_fill_state(void);

LinkSyncRecord *read_link_state_word_34(void);
/* generated wrapper: link_getBufferPtr_803EF7C calls its typed function read_link_state_word_34 directly (C values, no guest registers) */
static inline u32 call_sub_803EF7C_sub_803EC1C(void) {
    return (u32)(uintptr_t)read_link_state_word_34();
}

void copy_into_ring_slot(u32 src, u32 size);
/* generated wrapper: copyIntoRingSlot calls its typed function copy_into_ring_slot directly (C values, no guest registers) */
static inline void call_copyIntoRingSlot_sub_803EC1C(u32 src, u32 size) {
    copy_into_ring_slot(src, size);
}

/* Status flag polled before servicing the receive queue. */
#define RFU_STATUS_FLAG_RECV 0x10
/* Value stored in the entry's state byte when the entry pair is empty. */
#define RFU_ENTRY_STATE_PAIR_EMPTY 4
/* Marker halfword written at the start of the link buffer. */
#define RFU_SLOT_MARKER 0xFE
/* Number of bytes copied from the link buffer into the ring slot. */
#define RFU_RING_COPY_LEN 0x10
/* Result the routine always returns. */
#define RFU_SERVICE_RESULT 1

/* Service the RFU receive queue for one entry. Always returns RFU_SERVICE_RESULT.
 * Does nothing when the receive status flag is clear.
 * rfu_state receives the state from the status test, or the receive queue's fill state
 * when the queue is serviced. */
u32 rfu_service_recv_queue(Rec_rfu_service_recv_queue_entry *entry, u32 *rfu_state) {
    u32 status;

    if (!test_rfu_status_flags(RFU_STATUS_FLAG_RECV, &status, rfu_state)) {
        return RFU_SERVICE_RESULT;
    }

    /* Mark the entry when the entry pair has no pending data. */
    if (call_rfu_checkEntryPairEmpty() == 0) {
        entry->unk_05 = RFU_ENTRY_STATE_PAIR_EMPTY;
    }

    *rfu_state = recv_queue_fill_state();

    /* Write the marker into the link buffer, then copy that buffer into a ring slot. */
    u16 *marker = (u16 *)read_link_state_word_34();
    *marker = RFU_SLOT_MARKER;

    u32 copy_source = call_sub_803EF7C_sub_803EC1C();
    call_copyIntoRingSlot_sub_803EC1C(copy_source, RFU_RING_COPY_LEN);

    return RFU_SERVICE_RESULT;
}

Next link_queue0xfePacketIfStatus0x10_803EC1C(void) {
    u32 rfu_state;
    R0 = rfu_service_recv_queue(G(Rec_rfu_service_recv_queue_entry, R5), &rfu_state);
    R3 = rfu_state;
    RETURN_TO_CALLER();
}

/* ── link_buildAndQueueTransferBuffer_803EC54 ── */
u32 classify_link_diff(void);
u32 read_eLinkState_CameraUnk74(void);
LinkSyncRecord *get_link_state_unk38(void);
CopyWordsFlags read_ring_slot(u32 dest, u32 size);
void set_byte_200AC27_flag(void);
RingCheck check_ring_state(u32 sequence_matches, u32 check_offset);
JumpOffsetResult read_jump_offset00(void);
u32 recv_queue_fill_state(void);
LinkSyncRecord *read_link_state_word_34(void);
u32 uses_second_packet_counter(void);
void copy_into_ring_slot(u32 src, u32 size);

enum {
    LINK_DIFF_BEHIND = 2,
    TRANSFER_STATUS_READ = 2, /* a received packet was taken from the ring */
    TRANSFER_STATUS_BEHIND = 8,
    TRANSFER_STATUS_NO_NEW_PACKET = 0x10,
    RING_GAP = 2, /* states of the ring */
    RING_SEND_STEP = 4,
    RECV_QUEUE_EMPTY = 0,
    RECV_QUEUE_BACKLOG = 2,
    PACKET_BYTES = 0x10,
    PACKET_MARK = 0xFC
};

/* Whether the last packet has to be sent once more, because the other side missed one. */
static bool resend_last_packet(void) {
    RingCheck ring = check_ring_state(0, 0);

    return ring.state == RING_GAP &&
           (ring.sequence_matches != 0) == (read_jump_offset00().offset_byte == RING_SEND_STEP);
}

/* Number the next packet, with one of two counters. */
static void number_packet(Rec_record_outgoing_entry_state *link) {
    u8 *packet = (u8 *)read_link_state_word_34();

    packet[1] = uses_second_packet_counter() ? ++link->unk_08 : ++link->unk_07;
    packet[0] = PACKET_MARK;
}

/* One step of the exchange: take the received packet, then put a packet into the ring to send, a new one or the last one
 * again. Returns the TRANSFER_STATUS bits. */
u32 link_state_step_sub_803EC54(void) {
    Rec_record_outgoing_entry_state *link = (Rec_record_outgoing_entry_state *)&eStruct200BC30;
    u32 status = TRANSFER_STATUS_BEHIND;
    u32 diff = classify_link_diff();

    link->LinkDiff = diff;
    if (diff != LINK_DIFF_BEHIND) {
        status = TRANSFER_STATUS_READ;
        u32 size = read_eLinkState_CameraUnk74();
        read_ring_slot((uintptr_t)get_link_state_unk38(), size);
        set_byte_200AC27_flag();
    }

    if (resend_last_packet()) {
        status |= TRANSFER_STATUS_NO_NEW_PACKET;
    } else {
        u32 received = recv_queue_fill_state();
        if (received != RECV_QUEUE_BACKLOG && (received != RECV_QUEUE_EMPTY || link->LinkDiff == 1)) {
            return status | TRANSFER_STATUS_NO_NEW_PACKET;
        }
        number_packet(link);
    }
    copy_into_ring_slot((uintptr_t)read_link_state_word_34(), PACKET_BYTES);
    return status;
}

/* link_buildAndQueueTransferBuffer_803EC54(r5 = eStruct200BC30) -> r0 = status */
Next link_buildAndQueueTransferBuffer_803EC54(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R0 = link_state_step_sub_803EC54();
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── rfu_queueMarkedBlockToRing_803ECFC ── */
LinkSyncRecord *read_link_state_word_34(void);
void copy_into_ring_slot(u32 src, u32 size);

enum {
    QUEUED_BLOCK_MARKER = 0xFE, /* first halfword of a block that is being queued */
    LINK_BLOCK_SIZE = 0x10      /* bytes of the block copied into the send ring */
};

/* The link send block, layout as this function uses it: a marker halfword at the start of 16 bytes. */
typedef struct {
    u16 Marker;
    u8 pad_02[14];
} LinkSendBlock;

/* Mark the link send block as queued, then copy it into the current slot of the send ring.
 * The function computes no result of its own; its callers do not use the returned struct. */
call_copyIntoRingSlot_result queue_marked_block_to_ring(void) {
    LinkSendBlock *markedBlock = (LinkSendBlock *)read_link_state_word_34();
    markedBlock->Marker = QUEUED_BLOCK_MARKER;

    /* the block pointer is read again for the copy */
    u8 *ringBlock = (u8 *)read_link_state_word_34();
    copy_into_ring_slot((uintptr_t)ringBlock, LINK_BLOCK_SIZE);

    return (call_copyIntoRingSlot_result){0};
}

/* rfu_queueMarkedBlockToRing_803ECFC: no register inputs beyond lr. */
Next rfu_queueMarkedBlockToRing_803ECFC(void) {
    queue_marked_block_to_ring();
    RETURN_TO_CALLER();
}

/* ── e_dispatchStateHandler ── */
/* Byte offset into the handler table; it is also the current link state (0 = check state). */
#define STATE_OFFSET (A_eStruct200BC30_JumpOffset05 - A_eStruct200BC30)

/* register form: the handler is reached through a jump table and runs with r5 = the link
 * state struct and r7 = the dispatcher's argument; r4-r7 are kept for our caller. */
static u32 call_state_handler_e_dispatchStateHandler(u32 handler, u32 offset, u32 arg) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    u32 status;

    R0 = handler;
    R1 = offset;
    R5 = A_eStruct200BC30;
    R7 = arg;
    GUEST_CALL_ADDR(handler);
    status = R0;

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    return status;
}

/* Run the handler for the current link state (check state table, or sync inputs).
 * Passes `arg` back, except that a handler status of 4 is returned when the state
 * is (back) at 0 afterwards. */
DispatchResult_e_dispatchStateHandler dispatch_state_handler_e_dispatchStateHandler(u32 arg) {
    u32 offset = LD8(A_eStruct200BC30 + STATE_OFFSET);
    u32 handler = off_803ED40[offset / sizeof(*off_803ED40)];
    u32 status = call_state_handler_e_dispatchStateHandler(handler, offset, arg);
    DispatchResult_e_dispatchStateHandler result;

    result.state = LD8(A_eStruct200BC30 + STATE_OFFSET);
    result.value = arg;
    if (result.state == 0 && status == 4) {
        result.value = status;
    }
    return result;
}

Next e_dispatchStateHandler(void) {
    DispatchResult_e_dispatchStateHandler result = dispatch_state_handler_e_dispatchStateHandler(R0);
    R0 = result.value;
    RETURN_TO_CALLER();
}

/* ── e_checkLinkStateTable ── */
TimerEnableRead read_timer_enable_flag(u8 index);
u32 slot_timer_enabled(u32 slot);
u32 scan_enabled_slots(u32 base);
u32 store_jump_offset(u8 offset);
u32 link_reset_state_and_init(Rec_init_link_state_link_initState_obj *linkState);
u32 store_link_result(u32 result);

enum {
    LINK_ROW_SIZE = 8, /* bytes in one row of the link table */
    OPTIONS_ROW = 1,
    SYNC_WORD_ROW = 2,
    MODE_WORD_ROW = 4,
    DATA_WORD_ROW = 6,
    TIMER_ENABLED = 1,
    REQUIRED_TIMERS = 2,
    LINK_READY = 0x60,
    LINK_RESET = 0x62,
    LINK_STATE_RESTART = 8,
    LINK_STATE_STEP_e_checkLinkStateTable = 4,
    RESTRICTED_MODE_WORD = 0x800,
    RESTRICTED_OPTION_FLAG = 0x1000,
    LINK_SUBMENU = 0x0C,
    CHECK_PASSED_UNK_0E = 2,
    PASSED_JUMP_OFFSET = 4,
    LINK_RESULT_CHECK_FAILED = 2,
    CHECK_PASSED_e_checkLinkStateTable = 2,
    CHECK_FAILED_e_checkLinkStateTable = 4,
    ROW_SIZE_LOCAL_OFFSET = 0x10, /* row size among the stack locals */
    FRAME_LOCALS_SIZE = 0x14
};

/* The link state's fields that the header leaves as gaps; layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 Phase;
    u8 pad_02[0x2];
    u8 SlotCount;
    u8 pad_05[0x1B];
    u32 ModeWord;
    u8 pad_24[0xC];
    u32 PendingValue;
} LinkTableFields;

/* The check's status, the slot it stopped at and the table's row stride. */
typedef struct {
    u32 status;
    u32 slot;
    u32 rowStride;
} LinkTableCheckResult;

static u16 read_link_half(const u16 *cursor, u32 offset) {
    return *(const u16 *)((const u8 *)cursor + offset);
}

/* Each slot's 32-bit value spans two consecutive rows. */
static u32 read_link_word(const u16 *cursor, u32 offset, u32 stride) {
    u32 low = read_link_half(cursor, offset);
    u32 high = read_link_half(cursor, offset + stride);
    return low | (high << 16);
}

/* The table column of the other enabled player. */
static const u16 *find_player_column(u16 *table) {
    u32 base = (uintptr_t)table;
    u32 columnOffset = scan_enabled_slots(base) - base;
    return (const u16 *)((const u8 *)table + columnOffset);
}

/* Record the failed check as the link result. */
static LinkTableCheckResult reject_link_state(u32 slot, u32 stride) {
    store_link_result(LINK_RESULT_CHECK_FAILED);
    return (LinkTableCheckResult){CHECK_FAILED_e_checkLinkStateTable, slot, stride};
}

/* Validate every enabled slot's table entries, then take over the other player's words. */
static LinkTableCheckResult check_link_slots(u16 *cursor, u16 *table, LinkState *state, u32 count, u32 offset,
                                             u32 stride, u32 rowSize, const u8 *submenu) {
    u32 slot = 0;
    bool reset = false;

    /* Check the ready status of every enabled slot. */
    do {
        if (slot_timer_enabled(slot + 1) != 0) {
            u32 status = read_link_half(cursor, offset);
            if (status == LINK_RESET) {
                state->State = LINK_STATE_RESTART;
                offset = link_reset_state_and_init((Rec_init_link_state_link_initState_obj *)&eLinkState);
                state = &eLinkState;
                reset = true;
                break;
            }
            if (status != LINK_READY) {
                return reject_link_state(slot, stride);
            }
        }
        ++cursor;
        ++slot;
    } while ((s32)slot < (s32)count);

    /* A reset resumes the comparison at the current slot. */
    if (!reset) {
        cursor = table;
        offset = SYNC_WORD_ROW * rowSize;
        stride = rowSize;
        slot = 0;
    }

    /* Every enabled slot must hold the expected sync word. */
    do {
        if (slot_timer_enabled(slot + 1) != 0) {
            u32 received = read_link_word(cursor, offset, stride);
            if (received != state->Unk_1c) {
                return reject_link_state(slot, stride);
            }
        }
        ++cursor;
        ++slot;
    } while ((s32)slot < (s32)count);

    /* Read the other player's mode word and options and check submenu restrictions. */
    const u16 *player = find_player_column(table);
    u32 modeWord = read_link_word(player, MODE_WORD_ROW * rowSize, rowSize);
    LinkTableFields *fields = (LinkTableFields *)state;
    fields->ModeWord = modeWord;

    if (modeWord == RESTRICTED_MODE_WORD && *submenu != LINK_SUBMENU) {
        return reject_link_state(slot, rowSize);
    }

    player = find_player_column(table);
    u32 options = read_link_half(player, OPTIONS_ROW * rowSize);
    if ((options & RESTRICTED_OPTION_FLAG) && *submenu != LINK_SUBMENU) {
        return reject_link_state(slot, rowSize);
    }

    player = find_player_column(table);
    state->Unk_40 = read_link_word(player, DATA_WORD_ROW * rowSize, rowSize);

    /* Advance the link state and clear the pending value. */
    u8 nextPhase = fields->Phase + LINK_STATE_STEP_e_checkLinkStateTable;
    fields->Phase = nextPhase;
    state->State = nextPhase;
    state->Unk_0e = CHECK_PASSED_UNK_0E;
    fields->PendingValue = 0;

    store_jump_offset(PASSED_JUMP_OFFSET);
    return (LinkTableCheckResult){CHECK_PASSED_e_checkLinkStateTable, slot, rowSize};
}

/* Check the link table once exactly two link timers are enabled.
 * A failure before the table walk reports the slot value it was given. */
LinkTableCheckResult check_link_state_table(u32 reportedSlot, const u8 *submenu) {
    u32 count = ((LinkTableFields *)&eLinkState)->SlotCount;
    u32 enabled = 0;
    u32 slot = 0;

    /* Exactly two timers must be enabled, with no empty slots. */
    do {
        u32 timer = read_timer_enable_flag(slot).flag_value;
        if (timer == 0) {
            return reject_link_state(reportedSlot, LINK_ROW_SIZE);
        }
        if (timer == TIMER_ENABLED) {
            ++enabled;
        }
        ++slot;
    } while (slot < count);

    if (enabled != REQUIRED_TIMERS) {
        return reject_link_state(reportedSlot, LINK_ROW_SIZE);
    }

    return check_link_slots(unk_2009480, unk_2009480, &eLinkState, count, 0, LINK_ROW_SIZE, LINK_ROW_SIZE, submenu);
}

Next e_checkLinkStateTable(void) {
    u32 savedA = R4, savedB = R5, savedC = R6, savedD = R7;
    LinkTableCheckResult check = check_link_state_table(R2, G(u8, A_sSubmenu));
    R0 = check.status;
    R2 = check.slot;
    R3 = check.rowStride;
    R4 = savedA, R5 = savedB, R6 = savedC, R7 = savedD;
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* Entry into the slot walk, with the function's stack locals still in place. */
/* register form: this entry inherits the function's guest stack frame. It reads the saved row size
 * from the locals at SP, discards them and pops the saved registers with RETURN_POP_FRAME;
 * a typed C function has no access to that frame. */
Next loc_803ED90(void) {
    LinkTableCheckResult check = check_link_slots(G(u16, R4), G(u16, R5), G(LinkState, R6), R7, R1, R3,
                                                  LD32(SP + ROW_SIZE_LOCAL_OFFSET), G(u8, A_sSubmenu));
    SP += FRAME_LOCALS_SIZE;
    R0 = check.status;
    R1 = check.status == CHECK_PASSED_e_checkLinkStateTable ? DATA_WORD_ROW * LINK_ROW_SIZE
                                                            : R1; /* offset of the last row read */
    R2 = check.slot;
    R3 = check.rowStride;
    SET_FLAGS_NZ(R0);
    RETURN_POP_FRAME(0xF0);
}

/* ── link_syncInputs ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 slot_timer_enabled(u32 slot);
/* generated wrapper: link_isSlotTimerEnabled_803E78C calls its typed function slot_timer_enabled directly (C values, no guest registers) */
static inline bool call_link_isSlotTimerEnabled_803E78C(u32 slot) {
    u32 result = slot_timer_enabled(slot);
    return result == 0;
}

void set_link_state_from_coords(BattleObject *obj, s32 incoming_coord);
/* generated wrapper: link_setStateFromObjectCoords calls its typed function set_link_state_from_coords directly (C values, no guest registers) */
static inline u32 call_link_setStateFromObjectCoords(u32 r2, BattleObject *obj) {
    set_link_state_from_coords(obj, (s32)r2);
    return r2;
}

void set_wait_timeout(Rec_set_wait_timeout_record *record, u32 entry_r2);
/* generated wrapper: eLinkState_setWaitTimeout calls its typed function set_wait_timeout directly (C values, no guest registers) */
static inline u32 call_eLinkState_setWaitTimeout(u32 entry_r2, Rec_set_wait_timeout_record *record) {
    set_wait_timeout(record, entry_r2);
    return entry_r2;
}

LinkSyncRecord *read_link_state_word_34(void);
/* generated wrapper: link_getBufferPtr_803EF7C calls its typed function read_link_state_word_34 directly (C values, no guest registers) */
static inline u8 *call_sub_803EF7C_link_syncInputs(void) {
    return (u8 *)read_link_state_word_34();
}

u32 read_link_state_byte(void);
/* generated wrapper: link_getByte200F440_8144D18 calls its typed function read_link_state_byte directly (C values, no guest registers) */
static inline u32 call_sub_8144D18(void) {
    return read_link_state_byte();
}

u32 read_link_state_byte_sub_8144D24(void);
/* generated wrapper: link_getByte200F448_8144D24 calls its typed function read_link_state_byte_sub_8144D24 directly (C values, no guest registers) */
static inline u32 call_sub_8144D24(void) {
    return read_link_state_byte_sub_8144D24();
}

Rec_eStruct200BC30 *eStruct200BC30_address(void);
/* generated wrapper: eStruct200BC30_getRef calls its typed function eStruct200BC30_address directly (C values, no guest registers) */
static inline Rec_eStruct200BC30 *call_eStruct200BC30_getRef(void) {
    return eStruct200BC30_address();
}

enum {
    LINK_SLOT_COUNT_link_syncInputs = 4, /* one halfword per slot in each received frame */
    LINK_HALFWORD_BYTES = 2,             /* stream bytes each player gets per frame */
    LINK_HEADER_MASK = 0xFC              /* a first byte of 0xFC..0xFF marks a command */
};

/* eLinkState, layout as this function uses it */
typedef struct {
    u8 pad_00[0x20];
    s32 StreamSize; /* bytes to unpack into each player's buffer */
    u8 pad_24[0x14];
    u16 *FirstBuffer;  /* first active player's data */
    u16 *SecondBuffer; /* second active player's data */
} LinkStreamState;

/* outgoing packet, layout as this function uses it */
typedef struct {
    u8 HeldButtons; /* high byte of the held joypad bits */
    u8 Sequence;
    u8 pad_02[0xC];
    u8 unk_0E;
    u8 unk_0F;
} LinkPacket;

/* eStruct200BC30, layout as this function uses it */
typedef struct {
    u8 pad_00[7];
    u8 PacketSequence;
} LinkSequenceRecord;

/* Split the received link data into the two active players' buffers, handle
 * any command header in them, then fill in this frame's outgoing packet. */
LinkSyncOutput link_sync_inputs(void) {
    LinkSyncOutput result;
    u32 firstColumn = 0;
    u32 secondColumn = 0;
    bool foundFirst = false;

    /* Find which halfword of each received frame belongs to each active player. */
    for (u32 slot = 0; slot < LINK_SLOT_COUNT_link_syncInputs; slot++) {
        if (call_link_isSlotTimerEnabled_803E78C(slot + 1)) {
            continue;
        }
        if (!foundFirst) {
            firstColumn = slot;
            foundFirst = true;
        } else {
            secondColumn = slot;
        }
    }

    LinkStreamState *link = (LinkStreamState *)&eLinkState;
    u16 *first = link->FirstBuffer;
    u16 *second = link->SecondBuffer;
    s32 remaining = link->StreamSize;
    u16 *frame = unk_2009480;
    u32 halfword;
    bool more;

    /* De-interleave the received frames (always at least one halfword each). */
    do {
        *first = frame[firstColumn];
        halfword = frame[secondColumn];
        *second = halfword;
        frame += LINK_SLOT_COUNT_link_syncInputs;
        first++;
        second++;
        more = remaining > LINK_HALFWORD_BYTES;
        remaining -= LINK_HALFWORD_BYTES;
    } while (more);

    result.lastReceived = halfword;
    result.firstEnd = first;

    /* Handle a command header at the start of either buffer. */
    const u8 *header = (const u8 *)link->FirstBuffer;
    if ((*header & LINK_HEADER_MASK) == LINK_HEADER_MASK) {
        BattleObject *data = (BattleObject *)link->FirstBuffer;
        result.lastReceived = call_link_setStateFromObjectCoords(result.lastReceived, data);
    }

    header = (const u8 *)link->SecondBuffer;
    if ((*header & LINK_HEADER_MASK) == LINK_HEADER_MASK) {
        Rec_set_wait_timeout_record *data = (Rec_set_wait_timeout_record *)link->SecondBuffer;
        result.lastReceived = call_eLinkState_setWaitTimeout(result.lastReceived, data);
    }

    /* Build the outgoing packet: held buttons (high byte), sequence, status. */

    LinkPacket *packet = (LinkPacket *)call_sub_803EF7C_link_syncInputs();
    packet->unk_0E = call_sub_8144D18();
    packet->unk_0F = call_sub_8144D24();

    LinkSequenceRecord *record = (LinkSequenceRecord *)call_eStruct200BC30_getRef();
    Joypad *joypad = eToolkit.JoypadPtr;
    packet->HeldButtons = joypad->Held >> 8;

    u32 sequence = record->PacketSequence + 1;
    record->PacketSequence = sequence;
    packet->Sequence = sequence;

    result.sequence = sequence;
    return result;
}

Next link_syncInputs(void) {
    LinkSyncOutput result = link_sync_inputs();
    R0 = result.sequence;
    R2 = result.lastReceived;
    R3 = (u32)(uintptr_t)result.firstEnd;
    RETURN_TO_CALLER();
}

/* ── e_setFlagBits ── */
enum {
    FLAG_BITS_OFFSET = 0xD /* position of the flag byte from the start of eStruct200BC30 */
};

/* Layout as this function uses it: the flag byte lies past the last field of the header's record. */
typedef struct {
    u8 pad_00[FLAG_BITS_OFFSET];
    u8 FlagBits;
} SetFlagBitsRecord;

/* OR the given bits into the flag byte. Only the low byte is stored. */
void set_flag_bits_e_setFlagBits(u32 bits) {
    SetFlagBitsRecord *block = (SetFlagBitsRecord *)&eStruct200BC30;
    block->FlagBits |= bits;
}

/* e_setFlagBits: sets the given bits in the flag byte. No results, flags, or other registers change. */
Next e_setFlagBits(void) {
    set_flag_bits_e_setFlagBits(R0);
    RETURN_TO_CALLER();
}

/* ── eStruct200BC30_getByte0D_803EF54 ── */
/* eStruct200BC30, layout as this function uses it: only the byte at offset 0x0D is read. */
typedef struct {
    u8 pad_00[0x0D];
    u8 unk_0D;
} Struct200BC30View;

/* Returns the byte at offset 0x0D of eStruct200BC30. The game's meaning for this field is not known yet. */
static u8 read_eStruct200BC30_byte_0D(void) {
    return ((const Struct200BC30View *)&eStruct200BC30)->unk_0D;
}

/* eStruct200BC30_getByte0D_803EF54: returns byte_200BC3D and also leaves the address of eStruct200BC30 behind. */
Next eStruct200BC30_getByte0D_803EF54(void) {
    R0 = read_eStruct200BC30_byte_0D();
    R1 = A_eStruct200BC30;
    RETURN_TO_CALLER();
}

/* ── link_clearBuffer_803EF60 ── */
/* Byte size of the link state buffer that gets cleared. */
enum { STATE_BUFFER_BYTES = 0x100 };

LinkSyncRecord *read_link_state_word_34(void);
void zero_fill_by_eight_words(u32 dest, u32 size);

/* Clear the link buffer whose address is held in the link state. */
void zero_fill_after_setup(void) {
    u32 state_buffer = (uintptr_t)read_link_state_word_34();
    zero_fill_by_eight_words(state_buffer, STATE_BUFFER_BYTES);
}

Next link_clearBuffer_803EF60(void) {
    zero_fill_after_setup();
    RETURN_TO_CALLER();
}

/* ── get_eLinkStateUnk38 ── */
/* get_eLinkStateUnk38 (0803EF74): the two records received from the players, back to back. */
LinkSyncRecord *get_link_state_unk38(void) {
    return eLinkState.ReceivedRecordsPtr;
}

/* get_eLinkStateUnk38() -> r0 */
Next get_eLinkStateUnk38(void) {
    R0 = (u32)(uintptr_t)get_link_state_unk38();
    RETURN_TO_CALLER();
}

/* ── link_getBufferPtr_803EF7C ── */
/* Returns the 32-bit word at offset 0x34 of the link state (eLinkState.Unk_34).
 * The symbols database labels it the camera's "end" value (eCamera.unk_84). */
LinkSyncRecord *read_link_state_word_34(void) {
    return eLinkState.BlockSourcePtr;
}

/* link_getBufferPtr_803EF7C(lr) -> r0 = eLinkState.Unk_34 */
Next link_getBufferPtr_803EF7C(void) {
    R0 = (u32)(uintptr_t)read_link_state_word_34();
    RETURN_TO_CALLER();
}

/* ── linkState_setWord34_803EF84 ── */
/* Store the value in eLinkState.Unk_34 (eCamera.unk_84 in the camera view of the same address). */
void store_link_state_34(LinkSyncRecord *value) {
    eLinkState.BlockSourcePtr = value;
}

/* linkState_setWord34_803EF84(r0 = value) -> nothing; r1 is clobbered (scratch, as in the original). */
Next linkState_setWord34_803EF84(void) {
    store_link_state_34(G(LinkSyncRecord, R0));
    RETURN_TO_CALLER();
}

/* ── sub_803EF90_clearWord200F380_803EF90 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord_sub_803EF90(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Zero the one-word block at unk_200F380.
 * Called as a plain void routine; the caller sees no results. */
static void clear_unk_200F380_word(void) {
    call_ZeroFillByWord_sub_803EF90(A_unk_200F380, sizeof(u32));
}

/* sub_803EF90_clearWord200F380_803EF90(void): no inputs or outputs beyond the return address. */
Next sub_803EF90_clearWord200F380_803EF90(void) {
    clear_unk_200F380_word();
    RETURN_TO_CALLER();
}

/* ── checkAnyCounterReached360 ── */
enum { COUNTER_COUNT = 4, COUNTER_LIMIT = 360 };

/* Scan the four counters, stopping at the first one that has reached 360. */
CounterScan find_counter_at_limit(void) {
    CounterScan scan;
    u32 index;

    scan.reached = 0;
    for (index = 0; index < COUNTER_COUNT; index++) {
        scan.last_address = A_word_2010420 + index * sizeof(word_2010420[0]);
        if (word_2010420[index] >= COUNTER_LIMIT) {
            scan.reached = 1;
            break;
        }
    }
    return scan;
}

Next checkAnyCounterReached360(void) {
    CounterScan scan = find_counter_at_limit();
    R2 = COUNTER_LIMIT;
    SET_FLAGS_ADD(scan.reached, 0); /* N/Z from the result, C and V clear */
    RETURN_TO_CALLER();
}

/* ── battle_clearScratchBuffers_803EFCC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_by_word(u32 dest, u32 size);
/* generated wrapper: ZeroFillByWord calls its typed function zero_fill_by_word directly (C values, no guest registers) */
static inline void call_ZeroFillByWord(u32 dest, u32 size) {
    zero_fill_by_word(dest, size);
}

/* Zero-fill the four scratch buffers (byte_200AC20 and unk_2009AC0 for 0x20 and
 * 0x40 bytes, byte_200BC70 and word_200A010 for 0x200 bytes each).
 * The last ZeroFillByWord call leaves r2, r3, C and V behind, as the original does. */
void clear_scratch_buffers(void) {
    call_ZeroFillByWord(A_byte_200AC20, ZERO_FILL_SMALL_BUFFER);
    call_ZeroFillByWord(A_unk_2009AC0, ZERO_FILL_MEDIUM_SCRATCH_BUFFER);
    call_ZeroFillByWord(A_byte_200BC70, ZERO_FILL_LARGE_SCRATCH_BUFFER);
    call_ZeroFillByWord(A_word_200A010, ZERO_FILL_LARGE_SCRATCH_BUFFER);
}

/* battle_clearScratchBuffers_803EFCC: no arguments; returns with the flags and
 * r2/r3 left by the final ZeroFillByWord call. */
Next battle_clearScratchBuffers_803EFCC(void) {
    clear_scratch_buffers();
    RETURN_TO_CALLER();
}

/* ── link_setByte200AC27_803EFFC ── */
/* Set the byte at 0x0200AC27 to 1 (the original goes through the 0x0200AC20 base in a literal pool). */
void set_byte_200AC27_flag(void) {
    byte_200AC27 = 1;
}

/* link_setByte200AC27_803EFFC: no inputs or outputs; the original only clobbers r0 and r1. */
Next link_setByte200AC27_803EFFC(void) {
    set_byte_200AC27_flag();
    RETURN_TO_CALLER();
}

/* ── testByte200AC27_803F004 ── */
/* Returns the status byte at byte_200AC27 (the byte at offset 7 from byte_200AC20).
 * Callers test it for zero. */
static u32 read_status_byte_200AC27(void) {
    return byte_200AC27;
}

/* testByte200AC27_803F004(): sets the N/Z flags from the status byte at byte_200AC27, as the original's
 * TST r0, r0 does. r0 is the byte, and r1 is left holding a scratch pointer (clobbered). */
Next testByte200AC27_803F004(void) {
    R0 = read_status_byte_200AC27();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── copyIntoRingSlot ── */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);

/* Ring buffer of 8 slots, 0x40 bytes each, starting at unk_2009AC0.
 * byte_200AC20 holds the index of the next slot to fill. */
#define RING_BASE       A_unk_2009AC0
#define RING_NEXT_INDEX byte_200AC20
#define RING_SLOT_BYTES 0x40u
#define RING_SLOT_COUNT 8u

/* Copy `size` bytes from `src` into the next ring slot, then advance the slot index. */
void copy_into_ring_slot(u32 src, u32 size) {
    u32 slot = RING_NEXT_INDEX.unk_00;
    u32 dest = RING_BASE + slot * RING_SLOT_BYTES;

    copy_words_CopyWords(src, dest, size);

    RING_NEXT_INDEX.unk_00 = (slot + 1) & (RING_SLOT_COUNT - 1);
}

/* copyIntoRingSlot(r0 = src, r1 = size) */
Next copyIntoRingSlot(void) {
    copy_into_ring_slot(R0, R1);
    RETURN_TO_CALLER();
}

/* ── rfu_queuePushEntry ── */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);

/* The RFU queue header is byte_200AC20: unk_00 is the head index, unk_02 the tail index.
 * The queue's slots start at unk_2009AC0. */
enum {
    RFU_QUEUE_ENTRY_SIZE = 0x40,
};

/* Returns 1 and copies nothing when the head and tail indices are equal. Otherwise copies
 * `size` bytes from the slot at the tail index into the caller's block and returns 0. */
u32 rfu_queue_push_entry(u32 block, u32 size) {
    u32 head = byte_200AC20.unk_00;
    u32 tail = byte_200AC20.unk_02;

    if (head == tail) {
        return 1;
    }

    u32 slot = A_unk_2009AC0 + RFU_QUEUE_ENTRY_SIZE * tail;
    copy_words_CopyWords(slot, block, size);
    return 0;
}

/* rfu_queuePushEntry: r0 = caller's block, r1 = size -> r0 = result.
 * r3 is left holding the queue header address on both paths, as in the original;
 * it is written after the call because the copy does not preserve it. */
Next rfu_queuePushEntry(void) {
    R0 = rfu_queue_push_entry(R0, R1);
    R3 = A_byte_200AC20;
    RETURN_TO_CALLER();
}

/* ── rfu_advanceTickCounter ── */
/* Advance the RFU tick counter, a 3-bit value (0..7) kept in byte 2 of the
 * RFU state block at byte_200AC20. The counter wraps back to 0 after 7. */
#define RFU_TICK_COUNTER_ADDR byte_200AC22
#define RFU_TICK_COUNTER_MASK 7

void advance_tick_counter(void) {
    u8 tick = RFU_TICK_COUNTER_ADDR;
    tick = (tick + 1) & RFU_TICK_COUNTER_MASK;
    RFU_TICK_COUNTER_ADDR = tick;
}

/* rfu_advanceTickCounter: 0803F05C-0803F06C THUMB, bn6f asm03_1_1.s:13661.
 * No inputs or outputs; r0, r1 and the flags are clobbered; r5 is preserved. */
Next rfu_advanceTickCounter(void) {
    advance_tick_counter();
    RETURN_TO_CALLER();
}

/* ── rfu_getRecvQueueFillState ── */
/* Receive-queue ring indices at byte_200AC20 (head) and byte_200AC22 (tail).
 * The ring has 8 slots. Returns one of the RECV_FILL_* states below. */
enum {
    RECV_FILL_BELOW_TWO = 0,    /* head - tail (mod 8) is 0 or 1 */
    RECV_FILL_AT_LEAST_TWO = 1, /* head - tail (mod 8) is 2 or more */
    RECV_FILL_INDICES_EQUAL = 2 /* head == tail */
};

#define RECV_QUEUE_SLOTS           8
#define RECV_QUEUE_BACKLOG_ENTRIES 2 /* pending entries that count as a backlog */

u32 recv_queue_fill_state(void) {
    s32 pending = byte_200AC20.unk_00 - byte_200AC22;

    if (pending == 0) {
        return RECV_FILL_INDICES_EQUAL;
    }
    if (pending < 0) {
        pending += RECV_QUEUE_SLOTS; /* wrap around the ring */
    }
    return pending >= RECV_QUEUE_BACKLOG_ENTRIES ? RECV_FILL_AT_LEAST_TWO : RECV_FILL_BELOW_TWO;
}

/* rfu_getRecvQueueFillState(lr) -> r1 = r3 = fill state; r5 is restored by the original's pop. */
Next rfu_getRecvQueueFillState(void) {
    u32 state = recv_queue_fill_state();
    R1 = state;
    R3 = state;
    RETURN_TO_CALLER();
}

/* ── decByte200AC22Mod8_803F090 ── */
/* decByte200AC22Mod8_803F090: 0803F090-0803F0A4 THUMB, bn6f asm03_1_1.s:13704.
 * Steps the 3-bit ring index at byte_200AC22 back by one, wrapping from 0 to 7. */
enum { RING_INDEX_MASK = 7 };

static void step_back_ring_index(void) {
    byte_200AC22 = (byte_200AC22 - 1) & RING_INDEX_MASK;
}

/* decByte200AC22Mod8_803F090: inputs lr, outputs none, clobbers nz c v r0 r1 r2, preserves r5. */
Next decByte200AC22Mod8_803F090(void) {
    step_back_ring_index();
    RETURN_TO_CALLER();
}

/* ── copyAdvanceAnimTileFrame ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_flag_bits_e_setFlagBits(u32 bits);
/* generated wrapper: e_setFlagBits calls its typed function set_flag_bits_e_setFlagBits directly (C values, no guest registers) */
static inline void call_e_setFlagBits(u32 bits) {
    set_flag_bits_e_setFlagBits(bits);
}

CopyByEightWordsResult copy_by_eight_words_CopyByEightWords(u32 src, u32 dest, u32 size, u32 saved_r3);

enum {
    ANIM_TILE_FRAME_BYTES = 0x40, /* spacing of the frames in the ring */
    ANIM_TILE_FRAME_COUNT = 8     /* frames in the ring (a power of two) */
};

/* layout as this function uses it: the start of the tile data being copied */

/* Copy animation tile data into the current frame of the ring at dest_base,
 * then advance the frame index (wrapping) and count the copy.
 * If either of the two checked source bytes is zero, set flag bit 1 first. */
void copy_advance_anim_tile_frame(AnimTileSource *src, u32 size, Rec_copy_advance_anim_tile_frame_state *state,
                                  u32 dest_base) {
    if (src->unk_00 == 0 || src->unk_0C == 0) {
        call_e_setFlagBits(1);
    }

    /* Read the current frame index before the copy, as the original does. */
    u8 frame = state->unk_03;
    u32 dest = dest_base + ANIM_TILE_FRAME_BYTES * frame;
    copy_by_eight_words_CopyByEightWords((uintptr_t)src, dest, size, dest_base);

    state->unk_03 = (frame + 1) & (ANIM_TILE_FRAME_COUNT - 1);
    state->unk_08++;
}

/* copyAdvanceAnimTileFrame(r0 = src, r1 = size, r2 = state, r3 = dest base)
 * r3 still holds the dest base on return; r6 and r7 are left as they were on entry. */
Next copyAdvanceAnimTileFrame(void) {
    u32 dest_base = R3;
    copy_advance_anim_tile_frame(G(AnimTileSource, R0), R1, G(Rec_copy_advance_anim_tile_frame_state, R2), dest_base);
    R3 = dest_base;
    RETURN_TO_CALLER();
}

/* ── queue_pushRingEntry ── */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);

#define RING_SLOT_COUNT_queue_pushRingEntry 8
#define RING_BLOCK_BYTES                    0xC

/* Write both 12-byte blocks into the ring slot at the write index, then advance the index. */
void push_ring_entry(u32 first_block, u32 second_block) {
    u32 index = byte_200AC23;
    u32 slot = (uintptr_t)&byte_200BC70[index];

    copy_words_CopyWords(first_block, slot, RING_BLOCK_BYTES);
    /* the second block follows the first one in the slot */
    copy_words_CopyWords(second_block, slot + RING_BLOCK_BYTES, RING_BLOCK_BYTES);

    byte_200AC23 = (index + 1) & (RING_SLOT_COUNT_queue_pushRingEntry - 1);
}

/* queue_pushRingEntry: r0 = first block source, r1 = second block source.
 * r5 and r7 are pushed and popped by the original, so they are left unchanged.
 * The copy routine does not keep r3, which the original preserves, so it is restored here. */
Next queue_pushRingEntry(void) {
    u32 saved_r3 = R3;
    push_ring_entry(R0, R1);
    R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── link_readRingSlotAndAdvance_803F118 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CopyWordsFlags copy_words_CopyWords(u32 src, u32 dest, u32 size);
/* generated wrapper: CopyWords calls its typed function copy_words_CopyWords directly (C values, no guest registers) */
static inline CopyWordsFlags call_CopyWords_sub_803F118(u32 src, u32 dest, u32 size) {
    return copy_words_CopyWords(src, dest, size);
}

enum {
    RING_SLOT_COUNT_sub_803F118 = 8,
    RING_SLOT_SIZE = 0x40,
    SLOT_SECOND_PART = 0xC, /* offset of the second block within a slot */
    DEST_SECOND_PART = 0x10 /* offset of the second block within the destination */
};

/* Copy the current slot of the 8-entry ring at byte_200BC70 out to dest (two
 * blocks of `size` bytes each), then advance the ring's read index. */
CopyWordsFlags read_ring_slot(u32 dest, u32 size) {
    u32 index = byte_200AC21;
    call_CopyWords_sub_803F118(A_byte_200BC70 + index * RING_SLOT_SIZE, dest, size);

    /* The original reloads the index before the second copy. */
    index = byte_200AC21;
    CopyWordsFlags result = call_CopyWords_sub_803F118(A_byte_200BC70 + index * RING_SLOT_SIZE + SLOT_SECOND_PART,
                                                       dest + DEST_SECOND_PART, size);

    byte_200AC21 = (index + 1) & (RING_SLOT_COUNT_sub_803F118 - 1);
    return result;
}

/* link_readRingSlotAndAdvance_803F118(r0 = destination, r1 = size of each block)
 * r2/r3 are left as the last CopyWords leaves them; r5/r7 are unchanged. */
Next link_readRingSlotAndAdvance_803F118(void) {
    u32 size = R1, saved_r3 = R3;
    read_ring_slot(R0, size);
    R2 = size, R3 = saved_r3;
    RETURN_TO_CALLER();
}

/* ── get_eLinkDiffState ── */
enum {
    LINK_DIFF_EQUAL = 2,    /* status: the two bytes match */
    LINK_DIFF_WRAP = 8,     /* added to a negative difference to wrap it around */
    LINK_DIFF_LARGE_MIN = 6 /* smallest wrapped difference that gives status 1 */
};

/* Classify the link difficulty from the two bytes at 0x0200AC21 and 0x0200AC23.
 * Returns 2 when the bytes are equal, 1 when the adjusted difference is at least 6, else 0. */
u32 classify_link_diff(void) {
    s32 diff = byte_200AC23 - byte_200AC21;
    s32 adjusted;

    if (diff == 0) {
        return LINK_DIFF_EQUAL;
    }
    if (diff > 0) {
        adjusted = diff;
    } else {
        adjusted = diff + LINK_DIFF_WRAP;
    }

    return adjusted >= LINK_DIFF_LARGE_MIN ? 1 : 0;
}

/* get_eLinkDiffState: 0803F158-0803F17C THUMB, bn6f asm03_1_1.s:13829
 * The status is returned twice over, as the original leaves it. */
Next get_eLinkDiffState(void) {
    R3 = classify_link_diff();
    R1 = R3;
    RETURN_TO_CALLER();
}

/* ── link_compareWithPreviousSlot_803F17C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 compare_record_fields(u8 *current, u8 *previous);
typedef struct {
    u32 result;
    u32 value;
} call_sub_803F1C0_result;
/* generated wrapper: link_getSequenceByteFlags_803F1C0 calls its typed function compare_record_fields directly (C values, no guest registers) */
static inline call_sub_803F1C0_result call_sub_803F1C0(u8 *previous, u32 current) {
    u32 result = compare_record_fields(G(u8, current), previous);
    return (call_sub_803F1C0_result){result, 13};
}

/* Scan result: the comparison result, plus the scan offset or the comparison's second value. */

#define SCAN_END_TAG    0x00 /* a zero tag ends the scan */
#define SCAN_SKIP_TAG   0xFE /* a 0xFE tag means "skip this entry" */
#define SCAN_STRIDE     12   /* entries are 12 bytes apart */
#define SCAN_DEFAULT_R0 0x20 /* result when nothing is handed out */
#define SCAN_SLOT_BYTES 0x40 /* size of one slot in the pool */
#define SCAN_SLOT_MASK  7    /* the slot number wraps within 0..7 */

/* Look at the 12-byte entries starting at base. A zero tag ends the list. A
 * 0xFE tag skips to the next entry, and if the second entry is also skipped
 * the default is returned. Otherwise compare the entries at base with the
 * slot picked from the current index byte (link_getSequenceByteFlags_803F1C0). */
ScanResult_sub_803F17C scan_entries_and_call(u8 *base) {
    u32 offset = 0;

    for (;;) {
        u8 tag = base[offset];
        if (tag == SCAN_END_TAG) {
            return (ScanResult_sub_803F17C){SCAN_DEFAULT_R0, offset};
        }
        if (tag != SCAN_SKIP_TAG) {
            break;
        }
        offset += SCAN_STRIDE;
        if (offset > SCAN_STRIDE) {
            return (ScanResult_sub_803F17C){SCAN_DEFAULT_R0, offset};
        }
    }

    /* Slot = (current index - 1) wrapped to 0..7. */
    u32 current = unk_200AC30.unk_03;
    u32 slot = (current - 1) & SCAN_SLOT_MASK;
    u32 slot_addr = A_word_200A010 + slot * SCAN_SLOT_BYTES;

    call_sub_803F1C0_result called = call_sub_803F1C0(base, slot_addr);
    return (ScanResult_sub_803F17C){called.result, called.value};
}

/* link_compareWithPreviousSlot_803F17C(r0 = base) -> r0 = result, r2 = scan offset or callee r2 */
Next link_compareWithPreviousSlot_803F17C(void) {
    ScanResult_sub_803F17C result = scan_entries_and_call(G(u8, R0));
    R0 = result.r0;
    R2 = result.r2;
    RETURN_TO_CALLER();
}

/* ── link_getSequenceByteFlags_803F1C0 ── */
/* Layout as this function uses it: a buffer holds two entries, each with a
 * counter byte. */
typedef struct {
    u8 unk_00;
    u8 Counter;
    u8 pad_02[0xA];
} LinkEntry;

enum {
    COUNTER_JUMPED_FLAG = 1,         /* shifted left by the entry number */
    COUNTER_UNCHANGED_FLAG = 1 << 2, /* shifted left by the entry number */
    NEW_COUNTERS_DIFFER_FLAG = 1 << 4
};

/* Flag for how one entry's counter moved between the old and new buffer:
 * none if it advanced by one (mod 256), the "unchanged" flag if it stayed the
 * same, else the "jumped" flag. */
static u32 field_change_bits(u8 old_counter, u8 new_counter, u32 index) {
    u8 expected_counter = old_counter + 1;
    if (new_counter == expected_counter) {
        return 0;
    }
    if (new_counter == old_counter) {
        return COUNTER_UNCHANGED_FLAG << index;
    }
    return COUNTER_JUMPED_FLAG << index;
}

/* Compare the counters of both entries in the old and new buffers, and also
 * flag when the two new counters differ from each other. */
u32 compare_record_fields(u8 *old_buffer, u8 *new_buffer) {
    LinkEntry *old_entries = (LinkEntry *)old_buffer;
    LinkEntry *new_entries = (LinkEntry *)new_buffer;
    u32 flags = 0;
    flags |= field_change_bits(old_entries[0].Counter, new_entries[0].Counter, 0);
    flags |= field_change_bits(old_entries[1].Counter, new_entries[1].Counter, 1);
    if (new_entries[0].Counter != new_entries[1].Counter) {
        flags |= NEW_COUNTERS_DIFFER_FLAG;
    }
    return flags;
}

/* link_getSequenceByteFlags_803F1C0(r0 = new buffer, r1 = old buffer) -> r0 = flags, r2 = 13 */
Next link_getSequenceByteFlags_803F1C0(void) {
    R0 = compare_record_fields(G(u8, R1), G(u8, R0));
    R2 = 13;
    RETURN_TO_CALLER();
}

/* ── compareEntryBytesWithWrap_803F214 ── */
/* Results of comparing two ring entries' sequence bytes, and the low-byte limit under
 * which a negative difference still counts as ahead (the sequence wrapped around). */
enum { SEQ_SAME = 0, SEQ_AHEAD = 1, SEQ_BEHIND = 2, SEQ_WRAP_LIMIT = 7 };

/* Compares one sequence byte of each ring entry, returning SEQ_SAME if the values are equal,
 * SEQ_AHEAD if the difference is positive, and for a negative difference SEQ_AHEAD when its
 * low byte is below the wrap limit, else SEQ_BEHIND. When `swapped` is nonzero, the fields are
 * taken from the opposite entries (entry B offset 13 against entry A offset 1, instead of
 * B offset 1 against A offset 13). */
u32 compare_record_bytes(u8 *recA, Rec_compare_record_bytes_recB *recB, u32 swapped) {
    /* the first entry has the same layout as the second */
    Rec_compare_record_bytes_recB *entryA = (Rec_compare_record_bytes_recB *)recA;
    s32 diff;

    if (swapped != 0) {
        diff = recB->unk_0D - entryA->unk_01;
    } else {
        diff = recB->unk_01 - entryA->unk_0D;
    }

    if (diff == 0) {
        return SEQ_SAME;
    }
    if (diff > 0) {
        return SEQ_AHEAD;
    }
    if ((diff & 0xFF) < SEQ_WRAP_LIMIT) {
        return SEQ_AHEAD;
    }
    return SEQ_BEHIND;
}

/* compareEntryBytesWithWrap_803F214(r0 = recA, r1 = recB, r2 = swapped flag) -> r0.
 * Only r0 is written; r4-r7 are restored by the original's pop and are left alone. */
Next compareEntryBytesWithWrap_803F214(void) {
    R0 = compare_record_bytes(G(u8, R0), G(Rec_compare_record_bytes_recB, R1), R2);
    RETURN_TO_CALLER();
}

/* ── rfu_stepRingEntryMatch_803F26C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 advance_entry_cursor(Rec_advance_entry_cursor_entry *entry);
/* generated wrapper: ring_findSlotWithSuccessorByte_803F460 calls its typed function advance_entry_cursor directly (C values, no guest registers) */
static inline u32 call_sub_803F460(Rec_advance_entry_cursor_entry *entry) {
    return advance_entry_cursor(entry);
}

u32 compare_record_fields(u8 *current, u8 *previous);
/* generated wrapper: link_getSequenceByteFlags_803F1C0 calls its typed function compare_record_fields directly (C values, no guest registers) */
static inline u32 call_sub_803F1C0_sub_803F26C(u8 *previous, u8 *current) {
    return compare_record_fields(current, previous);
}

u32 compare_record_bytes(u8 *recA, Rec_compare_record_bytes_recB *recB, u32 swapped);
/* generated wrapper: compareEntryBytesWithWrap_803F214 calls its typed function compare_record_bytes directly (C values, no guest registers) */
static inline u32 call_sub_803F214(u8 *recA, Rec_compare_record_bytes_recB *recB, u32 swapped) {
    return compare_record_bytes(recA, recB, swapped);
}

void push_ring_entry(u32 first_block, u32 second_block);
/* generated wrapper: queue_pushRingEntry calls its typed function push_ring_entry directly (C values, no guest registers) */
static inline void call_queue_pushRingEntry(u32 first_block, u32 second_block) {
    push_ring_entry(first_block, second_block);
}

void test_and_clear_work_flag(void);
/* generated wrapper: testAndClearWorkFlag calls its typed function test_and_clear_work_flag directly (C values, no guest registers) */
static inline void call_testAndClearWorkFlag_sub_803F26C(void) {
    test_and_clear_work_flag();
}

#define RING_SLOTS 8

/* Result bits of the sequence byte comparison. */
enum { FIRST_SEQUENCE_DIFFERS = 1 << 0, FIRST_SEQUENCE_EQUAL = 1 << 2, SECOND_SEQUENCE_EQUAL = 1 << 3 };

/* Check the incoming packet against the ring slot awaiting it.
 * - On the first call, just start the read index at the current write index.
 * - If the packet is accepted for the read slot, queue a payload copy and advance the read index.
 * - Otherwise, the write index may be stepped back one slot. */
void process_incoming_packet(RingEntry *packet) {
    if (byte_200AC34[0] == 0) {
        byte_200AC35 = byte_200AC33;
        byte_200AC34[0] = 1;
        return;
    }

    if (call_sub_803F460((Rec_advance_entry_cursor_entry *)&unk_200AC30) != 0) {
        return;
    }

    RingEntry *ring = word_200A010;
    RingEntry *slot = &ring[byte_200AC35];
    u32 other_index = (byte_200AC23 - 1) & (RING_SLOTS - 1);

    /* The first sequence byte's result selects which way the payload is copied. */
    u32 from_packet = 0;
    if (call_sub_803F1C0_sub_803F26C((u8 *)slot, (u8 *)&byte_200BC70[other_index]) &
        (FIRST_SEQUENCE_DIFFERS | FIRST_SEQUENCE_EQUAL)) {
        from_packet = 1;
    }

    if (call_sub_803F214((u8 *)packet, (Rec_compare_record_bytes_recB *)slot, from_packet) == 0) {
        if (from_packet) {
            call_queue_pushRingEntry((uintptr_t)packet, (uintptr_t)&slot->PayloadStart);
        } else {
            call_queue_pushRingEntry((uintptr_t)slot, (uintptr_t)&packet->PayloadStart);
        }

        if (packet->HeaderSequence == packet->PayloadSequence) {
            call_testAndClearWorkFlag_sub_803F26C();
        }

        byte_200AC35 = (byte_200AC35 + 1) & (RING_SLOTS - 1);
    } else {
        u32 previous = (byte_200AC33 - 1) & (RING_SLOTS - 1);
        u32 flags = call_sub_803F1C0_sub_803F26C((u8 *)&ring[previous], (u8 *)packet);

        if ((flags & (FIRST_SEQUENCE_EQUAL | SECOND_SEQUENCE_EQUAL)) ==
            (FIRST_SEQUENCE_EQUAL | SECOND_SEQUENCE_EQUAL)) {
            byte_200AC33 = previous;
        }
    }
}

/* rfu_stepRingEntryMatch_803F26C(r0 = incoming packet); r4-r7 are preserved */
Next rfu_stepRingEntryMatch_803F26C(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    process_incoming_packet(G(RingEntry, R0));
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── testAndClearWorkFlag ── */
/* Clears the work flag byte at 0x0200AC34 if it is set; leaves it alone otherwise. */
void test_and_clear_work_flag(void) {
    u8 *flag_addr = byte_200AC34;
    if (*flag_addr != 0) {
        *flag_addr = 0;
    }
}

/* testAndClearWorkFlag (0803F324): no register inputs beyond lr, no outputs. */
Next testAndClearWorkFlag(void) {
    test_and_clear_work_flag();
    RETURN_TO_CALLER();
}

/* ── rfu_prepareLinkState ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
ScanResult_sub_803F17C scan_entries_and_call(u8 *base);
typedef struct {
    u32 status;
    u32 leftover;
} call_sub_803F17C_result;
/* generated wrapper: sub_803F17C calls its typed function scan_entries_and_call directly (C values, no guest registers) */
static inline call_sub_803F17C_result call_sub_803F17C(u8 *base) {
    ScanResult_sub_803F17C result = scan_entries_and_call(base);
    return (call_sub_803F17C_result){result.r0, result.r2};
}

void copy_advance_anim_tile_frame(AnimTileSource *src, u32 size, Rec_copy_advance_anim_tile_frame_state *state,
                                  u32 dest_base);

void test_and_clear_work_flag(void);
/* generated wrapper: testAndClearWorkFlag calls its typed function test_and_clear_work_flag directly (C values, no guest registers) */
static inline void call_testAndClearWorkFlag(void) {
    test_and_clear_work_flag();
}

void process_incoming_packet(RingEntry *packet);

void set_flag_bits_e_setFlagBits(u32 bits);
/* generated wrapper: e_setFlagBits calls its typed function set_flag_bits_e_setFlagBits directly (C values, no guest registers) */
static inline void call_e_setFlagBits_rfu_prepareLinkState(u32 bits) {
    set_flag_bits_e_setFlagBits(bits);
}

#define LINK_STATUS_RESYNC_MASK 0x1C /* these status bits process the incoming packet before the copy */
#define LINK_STATUS_FLAG_MASK   0x03 /* these status bits raise flag bit 1 before the copy */
#define LINK_FLAG_BITS          2

/* Copy the current frame of the main link buffer. */
static void copy_main_link_frame(u8 *packet, u32 size) {
    copy_advance_anim_tile_frame((AnimTileSource *)packet, size, (Rec_copy_advance_anim_tile_frame_state *)&unk_200AC30,
                                 A_word_200A010);
}

/* Check the link status and copy this frame's link data accordingly. */
void prepare_link_state(u8 *arg0, u32 arg1) {
    call_sub_803F17C_result link = call_sub_803F17C(arg0);

    if (link.status == 0) {
        /* Clean status: copy both buffer pairs, then clear the work flag. */
        copy_advance_anim_tile_frame((AnimTileSource *)arg0, arg1,
                                     (Rec_copy_advance_anim_tile_frame_state *)&byte_200AC20, A_byte_200BC70);
        copy_main_link_frame(arg0, arg1);
        call_testAndClearWorkFlag();
        return;
    }

    if (link.status & LINK_STATUS_RESYNC_MASK) {
        process_incoming_packet((RingEntry *)arg0);
    } else if (link.status & LINK_STATUS_FLAG_MASK) {
        call_e_setFlagBits_rfu_prepareLinkState(LINK_FLAG_BITS);
    }

    copy_main_link_frame(arg0, arg1);
}

/* rfu_prepareLinkState(r0, r1); r4-r7 are left as the caller had them */
Next rfu_prepareLinkState(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    prepare_link_state(G(u8, R0), R1);
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── rfu_checkEntryPairEmpty ── */
/* Entry table layout: 0x40 bytes per table index, with 12-byte entries.
 * An unused entry holds the 16-bit value 0xFE. */
#define RFU_ENTRY_EMPTY_VALUE 0xFE
#define RFU_ENTRY_PAIR_SIZE   2

/* One entry of a block, layout as this function uses it. */
typedef struct {
    u16 Value;
    u8 pad_02[10];
} RfuPairEntry;

/* One 0x40-byte block of the table; only its first two entries are checked here. */
typedef struct {
    RfuPairEntry Entries[RFU_ENTRY_PAIR_SIZE];
    u8 pad_18[0x28];
} RfuEntryBlock;

/* Checks the first two entries of the table selected by the byte at byte_200AC33.
 * Returns 0 if both entries are empty, otherwise 1. */
u32 check_entry_pair_empty(void) {
    const RfuEntryBlock *block = &((const RfuEntryBlock *)word_200A010)[byte_200AC33];

    for (u32 i = 0; i < RFU_ENTRY_PAIR_SIZE; i++) {
        if (block->Entries[i].Value != RFU_ENTRY_EMPTY_VALUE) {
            return 1;
        }
    }
    return 0;
}

/* rfu_checkEntryPairEmpty: result is 0 if the entry pair is empty, else 1. */
Next rfu_checkEntryPairEmpty(void) {
    R0 = check_entry_pair_empty();
    RETURN_TO_CALLER();
}

/* ── link_getRingState_803F3D8 ── */
/* Ring of 8 records (0x40 bytes each) starting at 0x200A010, directly after the
 * halfword word_200A00E. The control block unk_200AC30 holds an enable flag
 * and the write and read indices. */
enum {
    RING_STATE_DISABLED = 0,
    RING_STATE_NORMAL = 1, /* few records pending, or newest check gap is 1 */
    RING_STATE_GAP = 2,    /* newest record's check gap is not 1 */
    RING_COUNT = 8,
    RING_INDEX_MASK_link_getRingState_803F3D8 = RING_COUNT - 1,
    RING_MIN_PENDING = 3, /* records must pile up this far before checking */
    REC_CHECK_OFS = 0xD   /* offset of a record's check byte */
};

/* One ring record; layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 seq; /* sequence byte */
    u8 pad_02[11];
    u8 check; /* at REC_CHECK_OFS */
    u8 pad_0E[50];
} RingRecord;

/* State: 0 = ring disabled; 1 = enabled but fewer than 3 pending records,
 * or the newest record's check gap is 1; 2 = otherwise.
 * The sequence-match flag and check offset are returned as passed in on the
 * early exits. */
RingCheck check_ring_state(u32 sequence_matches, u32 check_offset) {
    Rec_unk_200AC30 *ctrl = &unk_200AC30;
    /* the records follow word_200A00E in memory */
    const RingRecord *ring = (const RingRecord *)(&word_200A00E + 1);
    u32 write_idx, read_idx, prev_idx;
    const RingRecord *oldest, *newest;
    s32 pending, gap;
    u8 expected_seq;

    if (ctrl->unk_04 == 0) {
        return (RingCheck){RING_STATE_DISABLED, sequence_matches, check_offset};
    }

    /* Number of pending records = (write - read) modulo the ring size. */
    write_idx = ctrl->unk_03;
    read_idx = ctrl->unk_05;
    pending = write_idx - read_idx;
    if (pending < 0) {
        pending += RING_COUNT;
    }
    if (pending < RING_MIN_PENDING) {
        return (RingCheck){RING_STATE_NORMAL, sequence_matches, check_offset};
    }

    /* Compare the oldest record's sequence byte with the successor of the
     * sequence byte in the slot named by the latest-slot counter. */
    oldest = &ring[read_idx];
    prev_idx = (byte_200AC21 - 1) & RING_INDEX_MASK_link_getRingState_803F3D8;
    expected_seq = byte_200BC70[prev_idx].unk_01 + 1;
    sequence_matches = expected_seq == oldest->seq;

    /* Check the most recently written record: the gap between its two bytes. */
    check_offset = REC_CHECK_OFS;
    newest = &ring[(write_idx - 1) & RING_INDEX_MASK_link_getRingState_803F3D8];
    gap = newest->seq - newest->check;
    if (gap < 0) {
        gap = -gap;
    }
    return (RingCheck){gap == 1 ? RING_STATE_NORMAL : RING_STATE_GAP, sequence_matches, check_offset};
}

Next link_getRingState_803F3D8(void) {
    RingCheck result = check_ring_state(R2, R3);
    R0 = result.state;
    R2 = result.sequence_matches;
    R3 = result.check_offset;
    RETURN_TO_CALLER();
}

/* ── ring_findSlotWithSuccessorByte_803F460 ── */
enum {
    RING_SLOTS_ring_findSlotWithSuccessorByte_803F460 = 8 /* slots in the entry ring, a power of two */
};

/* Search the entry ring from the cursor slot for an entry whose byte 1 or byte 0xD is one
 * more (with 8-bit wrap-around) than the same byte of the reference entry. The reference
 * entry is the one before the index held in byte_200AC20.unk_03.
 * Returns 0 with the cursor left on the matching slot, or 1 when the next slot would be
 * the limit slot (the cursor then stays on the last slot checked). */
u32 advance_entry_cursor(Rec_advance_entry_cursor_entry *entry) {
    /* The ring entries have the same layout as the reference entries. */
    /* word_200A010 has no typed global yet */
    const Rec_byte_200BC70 *ring = (Rec_byte_200BC70 *)word_200A010;

    for (;;) {
        u32 cursor = entry->unk_05;
        const Rec_byte_200BC70 *slot = &ring[cursor];

        u32 ref_index = (byte_200AC20.unk_03 - 1) & (RING_SLOTS_ring_findSlotWithSuccessorByte_803F460 - 1);
        const Rec_byte_200BC70 *ref = &byte_200BC70[ref_index];

        if (slot->unk_01 == (u8)(ref->unk_01 + 1)) {
            return 0;
        }
        if (slot->unk_0D == (u8)(ref->unk_0D + 1)) {
            return 0;
        }

        /* Step the cursor forward within the ring; stop at the limit. */
        u32 next_cursor = (cursor + 1) & (RING_SLOTS_ring_findSlotWithSuccessorByte_803F460 - 1);
        if (next_cursor == entry->unk_03) {
            return 1;
        }
        entry->unk_05 = next_cursor;
    }
}

Next ring_findSlotWithSuccessorByte_803F460(void) {
    R0 = advance_entry_cursor(G(Rec_advance_entry_cursor_entry, R5));
    RETURN_TO_CALLER();
}

/* ── clear_e200AD04 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_ZeroFillByByte_clear_e200AD04(u8 *dst, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(dst, num_bytes);
}

/* Size of the field being cleared, in bytes. */
enum { WORD_SIZE_BYTES = 4 };

/* Zero the 4-byte word at word_200AD04 by filling it with zero bytes.
 * The ZeroFillByByte wrapper leaves its loop cursor as the original does, so nothing is returned. */
void clear_word_200AD04(void) {
    call_ZeroFillByByte_clear_e200AD04(&word_200AD04, WORD_SIZE_BYTES);
}

/* clear_e200AD04() -> () ; r2 is left by the ZeroFillByByte call */
Next clear_e200AD04(void) {
    clear_word_200AD04();
    RETURN_TO_CALLER();
}

/* ── sub_803F4D4 ── */
/* Returns 1 when either of the two flag bytes at word_200AD04 is zero, else 0.
 * Byte 1 is checked first; byte 0 is read only when byte 1 is nonzero. */
static u32 flag_pair_has_clear_byte(void) {
    u8 *base = &word_200AD04;
    if (base[1] == 0) {
        return 1;
    }
    if (*base == 0) {
        return 1;
    }
    return 0;
}

/* sub_803F4D4: r2 = 1 if a flag byte is clear, else 0. Clobbers r0-r2 only. */
Next sub_803F4D4(void) {
    R2 = flag_pair_has_clear_byte();
    RETURN_TO_CALLER();
}

/* ── setByte_200AD04_803F4EC ── */
/* Store the low byte of the value into the global byte variable word_200AD04.
 * Returns the address written, which the original leaves in the output register. */
u32 store_byte_word_200AD04(u8 value) {
    word_200AD04 = value; /* Single global byte in IWRAM */
    return A_word_200AD04;
}

Next setByte_200AD04_803F4EC(void) {
    store_byte_word_200AD04((u8)R0);
    RETURN_TO_CALLER();
}

/* ── setByte200AD05_803F4F4 ── */
/* setByte200AD05_803F4F4: set the byte at 0x200AD05 (word 0x200AD04 + 1) to 1. */
static void set_byte_200AD05_flag(void) {
    byte_200AD05 = 1;
}

/* setByte200AD05_803F4F4: no inputs or outputs beyond the return address. */
Next setByte200AD05_803F4F4(void) {
    set_byte_200AD05_flag();
    RETURN_TO_CALLER();
}

/* ── setHalfword200AD06To180_803F500 ── */
/* Frames the timer is set to: 3 seconds at 60 fps. */
enum { TIMER_RESET_FRAMES = 180 };

/* Sets the timer halfword at word_200AD06 (word_200AD04 + 2) to 3 seconds.
 * Takes no arguments and returns nothing. */
void reset_timer_to_180_frames(void) {
    /* The header declares no variable or member for this timer halfword */
    word_200AD06 = TIMER_RESET_FRAMES;
}

/* setHalfword200AD06To180_803F500: no inputs or outputs; clobbers the flags and two scratch registers. */
Next setHalfword200AD06To180_803F500(void) {
    reset_timer_to_180_frames();
    RETURN_TO_CALLER();
}

/* ── startScreen_set200AD06To120_803F50C ── */
/* Values the two entry points put in the start screen's halfword. */
enum { START_SCREEN_MAIN_ENTRY_VALUE = 0x78, START_SCREEN_SECOND_ENTRY_VALUE = 0xF0 };

/* The start screen's word at word_200AD04, layout as this function uses it. */
typedef struct {
    u8 pad_00[2];
    u16 unk_02;
} StartScreenWord;

/* Stores value in the second halfword of the start screen's word and returns the word's address. */
u32 store_second_halfword(u16 value) {
    ((StartScreenWord *)&word_200AD04)->unk_02 = value;
    return A_word_200AD04;
}

/* startScreen_set200AD06To120_803F50C: stores 120 into the second halfword of word_200AD04. */
Next startScreen_set200AD06To120_803F50C(void) {
    store_second_halfword(START_SCREEN_MAIN_ENTRY_VALUE);
    RETURN_TO_CALLER();
}

/* loc_803F512: the second entry point, which stores 240 there instead and also
 * hands the word's address back to the caller. */
Next loc_803F512(void) {
    R1 = store_second_halfword(START_SCREEN_SECOND_ENTRY_VALUE);
    RETURN_TO_CALLER();
}

/* ── notZero_eByte200AD04 ── */
/* Returns the byte at word_200AD04 (the caller branches on it being zero or not). */
u32 read_event_byte_200AD04(void) {
    return word_200AD04; /* Event/state byte at 0x200AD04 */
}

/* notZero_eByte200AD04: leaves the address of word_200AD04 in R1, the byte there in R0,
 * and sets the N/Z flags from that byte. */
Next notZero_eByte200AD04(void) {
    R0 = read_event_byte_200AD04();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── tickCountdownGate_803F530 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 read_event_byte_200AD04(void);
/* generated wrapper: notZero_eByte200AD04 calls its typed function read_event_byte_200AD04 directly (C values, no guest registers) */
static inline bool call_notZero_eByte200AD04_tickCountdownGate_803F530(void) {
    u32 result = read_event_byte_200AD04();
    return result == 0;
}

LinkStateCode probe_link_state(u32 first_context, u32 second_context);
u32 store_byte_word_200AD04(u8 value);
/* generated wrapper: setByte_200AD04_803F4EC calls its typed function store_byte_word_200AD04 directly (C values, no guest registers) */
static inline void call_setByte_200AD04_803F4EC_tickCountdownGate_803F530(u32 value) {
    store_byte_word_200AD04((u8)value);
}

enum { LINK_GATE_CONTEXT = 1 }; /* link context asked about, and the gate byte kept while the link is down */

/* tickCountdownGate_803F530 (0x0803F530): decrements a countdown while the
 * link state is non-zero. Returns the value the original's final test
 * examines (0 sets Z, nonzero sets N/NZ). */
u32 tick_countdown_gate(u32 second_context) {
    /* Nothing to do while the gate byte at 200AD04 is zero. */
    if (call_notZero_eByte200AD04_tickCountdownGate_803F530()) {
        return 0;
    }

    if (probe_link_state(LINK_GATE_CONTEXT, second_context).code == 0) {
        /* A link slot dropped out: the gate stays open. */
        call_setByte_200AD04_803F4EC_tickCountdownGate_803F530(LINK_GATE_CONTEXT);
        return 0;
    }

    /* Otherwise count the halfword at 200AD06 down by one. */
    /* Gate countdown halfword */
    u32 remaining = word_200AD06 - 1;
    word_200AD06 = remaining;
    if (remaining != 0) {
        return 1; /* Still counting. */
    }

    /* Countdown finished: clear the gate byte. */
    call_setByte_200AD04_803F4EC_tickCountdownGate_803F530(0);
    return 0;
}

/* Thin adapter: the original pops r4 and r6 on return, so they are restored
 * to their entry values after the calls. The flags come from the typed
 * function's result. */
Next tickCountdownGate_803F530(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    u32 flags = tick_countdown_gate(R5);
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    SET_FLAGS_NZ(flags);
    RETURN_TO_CALLER();
}

/* ── battle_getLinkStateCode_803F560 ── */
LinkUpdateResult_battle_updateLinkState_803DEB4 update_link_state_battle_updateLinkState_803DEB4(u32 r4, u32 r5);
u32 choose_bre5_tag_block(u32 index, u32 matchHighByteOnly, u32 *compareMask);
TimerEnableRead read_timer_enable_flag(u8 index);

enum {
    LINK_STATUS_POLL = 2,        /* link status: poll the link partner */
    LINK_STATUS_KEEP = 4,        /* link status: keep the link state */
    LINK_SLOT_COUNT = 4,         /* number of link slots scanned */
    LINK_SLOT_DROP_STATE = 2,    /* slot state that drops the code to 0 */
    LINK_CODE_KEEP = 0xFF,       /* state code: keep the current link state */
    LINK_CODE_OTHER_MODE = 0x80, /* state code: any link status other than poll or keep */
    LINK_CODE_DROPPED = 0,       /* state code: a link slot dropped out */
    LINK_POLL_NO_DATA = 0xFF     /* partner poll result: no data arrived */
};

/* Work out a link state code. The link's status decides first: poll asks the link partner, keep keeps the state, any
 * other status has its own code. When the partner has sent data, the code drops to 0 if slot 1 or 3 is in the drop
 * state. The two contexts are only handed on to the link update. */
LinkStateCode probe_link_state(u32 first_context, u32 second_context) {
    LinkUpdateResult_battle_updateLinkState_803DEB4 update =
        update_link_state_battle_updateLinkState_803DEB4(first_context, second_context);
    if (update.status == LINK_STATUS_KEEP) {
        return (LinkStateCode){LINK_CODE_KEEP, update.sound_param};
    }
    if (update.status != LINK_STATUS_POLL) {
        return (LinkStateCode){LINK_CODE_OTHER_MODE, update.sound_param};
    }

    u32 compare_mask = update.sound_param;
    if (choose_bre5_tag_block(0, true, &compare_mask) == LINK_POLL_NO_DATA) {
        return (LinkStateCode){LINK_CODE_KEEP, compare_mask};
    }

    u32 code = LINK_CODE_KEEP;
    for (u32 slot = 0; slot < LINK_SLOT_COUNT; slot++) {
        /* slots 1 and 3 are the odd slots */
        if (read_timer_enable_flag(slot).flag_value == LINK_SLOT_DROP_STATE && (slot & 1)) {
            code = LINK_CODE_DROPPED;
        }
    }
    return (LinkStateCode){code, compare_mask};
}

/* battle_getLinkStateCode_803F560(r4, r5 = contexts of the link update) -> r0 = link state code, r2, nz */
Next battle_getLinkStateCode_803F560(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    LinkStateCode link = probe_link_state(R4, R5);
    R0 = link.code;
    R2 = link.sound_or_compare_mask;
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    SET_FLAGS_ADD(link.code, 0);
    RETURN_TO_CALLER();
}

/* ── sub_803F5B0 ── */
enum {
    LATCH_FLAG_ACTIVE = 0x08,  /* latch is live */
    LATCH_FLAG_PENDING = 0x10, /* selection changed, update still pending */
    SELECTION_TIMER = 30,      /* frames to arm the timer with */
    CODE_TABLE_COUNT = 13,     /* table entries that are scanned */
    CODE_BASE = 0x127          /* table entry minus this gives the selection */
};

/* If the latch is live and not already pending, find its code in the table.
 * A new selection is stored, the pending flag is set and the timer is armed.
 * As used here: BoxY is the flag byte, flags_3E the selection index, the halfword
 * at Und_3C the timer and the low halfword of MugshotColorFilter_40 the code. */
static void update_selection_from_code(Chatbox *chatbox) {
    if (!(chatbox->BoxY & LATCH_FLAG_ACTIVE)) {
        return;
    }
    if (chatbox->BoxY & LATCH_FLAG_PENDING) {
        return;
    }

    u16 code = *(u16 *)&chatbox->MugshotColorFilter_40;
    for (u32 i = 0; i < CODE_TABLE_COUNT; i++) {
        u16 entry = byte_803F5FC[i];
        if (entry != code) {
            continue;
        }

        u32 selection = entry - CODE_BASE;
        if (selection == chatbox->flags_3E) {
            return; /* unchanged: nothing to do */
        }

        chatbox->flags_3E = selection;
        chatbox->BoxY |= LATCH_FLAG_PENDING;
        *(u16 *)&chatbox->Und_3C = SELECTION_TIMER;
        return;
    }
    /* Code not in the table: nothing changes. */
}

Next sub_803F5B0(void) {
    update_selection_from_code(G(Chatbox, R5));
    RETURN_TO_CALLER();
}

/* ── copy_storeHalfwordRecord ── */
/* copy_storeHalfwordRecord: 0803F618-0803F62C THUMB, bn6f asm03_1_1.s:14602
 *
 * Stores the low halfword of value at A_byte_2009940 + 2*index + 8*stride_count
 * (index = r1, stride_count = r2). The original saves r0-r7 and lr on entry and
 * pops them on return, so r4 and r5 end up with their entry values. The adapter
 * therefore writes no output registers, even though the contract lists r4 and r5.
 */

/* One record is 4 halfwords, so each stride unit is 8 bytes. */
enum { RECORD_STRIDE_BYTES = 8 };

void store_halfword_record(u32 value, u32 index, u32 stride_count) {
    u32 record_stride = RECORD_STRIDE_BYTES; /* 8 bytes per stride unit */
    u32 offset = (index << 1) + stride_count * record_stride;
    byte_2009940[offset / sizeof(*byte_2009940)] = value;
}

Next copy_storeHalfwordRecord(void) {
    store_halfword_record(R0, R1, R2);
    RETURN_TO_CALLER();
}

/* ── sub_803F62C ── */
enum {
    FLAG_BYTES_COUNT = 4,
};

/* Layout as this function uses it: four flag bytes starting at 0x0D of whatever record the caller passes. */
typedef struct {
    u8 pad_00[0x0D];
    u8 Flags_0D[FLAG_BYTES_COUNT];
} FlagBytesRecord;

/* Count how many of the record's four flag bytes equal 1.
 * Returns the count, which callers don't read. */
static u32 count_set_flag_bytes(FlagBytesRecord *record) {
    u32 count = 0;
    for (u32 i = 0; i < FLAG_BYTES_COUNT; i++) {
        if (record->Flags_0D[i] == 1) {
            count++;
        }
    }
    return count;
}

/* sub_803F62C(r5 = record) -> no outputs */
Next sub_803F62C(void) {
    (void)count_set_flag_bytes(G(FlagBytesRecord, R5));
    RETURN_TO_CALLER();
}

/* ── link_checkSlotWordsForA6C0_803F644 ── */
LinkSlotWords read_link_slot_words(void);

/* link_checkSlotWordsForA6C0_803F644: reads the four link slot words and checks
 * each against the sentinel 0xA6C0. The check stops at the first match, so the
 * returned value is the sentinel if any slot held it, else the last slot's word.
 * The words themselves are handed back through `words`. */
#define LINK_SLOT_SENTINEL 0xA6C0

u32 last_compared_result(LinkSlotWords *words) {
    *words = read_link_slot_words();
    if (words->Slot0 == LINK_SLOT_SENTINEL) {
        return words->Slot0;
    }
    if (words->Slot1 == LINK_SLOT_SENTINEL) {
        return words->Slot1;
    }
    if (words->Slot2 == LINK_SLOT_SENTINEL) {
        return words->Slot2;
    }
    return words->Slot3;
}

/* link_checkSlotWordsForA6C0_803F644: returns to the caller with the four slot
 * words, with Z set if any of them equals 0xA6C0, else with flags from comparing
 * the last slot's word against it. */
Next link_checkSlotWordsForA6C0_803F644(void) {
    LinkSlotWords words;
    u32 last = last_compared_result(&words);
    R2 = words.Slot2;
    SET_FLAGS_CMP(last, LINK_SLOT_SENTINEL);
    RETURN_TO_CALLER();
}

/* ── sub_803F664_readFourHalfwords2009940_803F664 ── */
/* The four consecutive link slot halfwords at 0x02009940; layout as this function uses it. */

/* Returns a copy of all four link slot words, read in slot order. */
LinkSlotWords read_link_slot_words(void) {
    const LinkSlotWords *slots = (const LinkSlotWords *)byte_2009940;
    LinkSlotWords words;
    words.Slot0 = slots->Slot0;
    words.Slot1 = slots->Slot1;
    words.Slot2 = slots->Slot2;
    words.Slot3 = slots->Slot3;
    return words;
}

/* sub_803F664_readFourHalfwords2009940_803F664(void) -> r0, r1, r2, r3 */
Next sub_803F664_readFourHalfwords2009940_803F664(void) {
    LinkSlotWords words = read_link_slot_words();
    R0 = words.Slot0;
    R1 = words.Slot1;
    R2 = words.Slot2;
    R3 = words.Slot3;
    RETURN_TO_CALLER();
}

/* ── rfu_countPlayersByStatus ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TimerEnableRead read_timer_enable_flag(u8 index);
/* generated wrapper: battle_getTimerEnableFlag calls its typed function read_timer_enable_flag directly (C values, no guest registers) */
static inline u32 call_battle_getTimerEnableFlag_rfu_countPlayersByStatus(u32 index) {
    return read_timer_enable_flag((u8)index).flag_value;
}

/* Status values returned by battle_getTimerEnableFlag that rfu_countPlayersByStatus counts. */
enum {
    PLAYER_STATUS_COUNTED_AS_FIRST = 1,
    PLAYER_STATUS_COUNTED_AS_SECOND = 2,
};

/* Per-status player counts for rfu_countPlayersByStatus.
 * count_status1: slots whose battle_getTimerEnableFlag returned PLAYER_STATUS_COUNTED_AS_FIRST.
 * count_status2: slots whose battle_getTimerEnableFlag returned PLAYER_STATUS_COUNTED_AS_SECOND. */
/* Bits 2..4 of eLinkState.Unk_48 hold the number of player slots. */
#define LINK_PLAYER_COUNT_MASK 0x1C

PlayerStatusCounts count_players_by_status(void) {
    PlayerStatusCounts counts = {0, 0};
    u32 link_flags = eLinkState.Unk_48;
    u32 player_count = (link_flags & LINK_PLAYER_COUNT_MASK) >> 2;

    for (u32 slot = 0; slot < player_count; slot++) {
        u32 status = call_battle_getTimerEnableFlag_rfu_countPlayersByStatus(slot);
        if (status == PLAYER_STATUS_COUNTED_AS_SECOND) {
            counts.count_status2++;
        } else if (status == PLAYER_STATUS_COUNTED_AS_FIRST) {
            counts.count_status1++;
        }
    }
    return counts;
}

/* rfu_countPlayersByStatus: r0 = count_status1, r1 = count_status2.
 * r4-r6 are restored by the original's pop, so the adapter leaves them alone. */
Next rfu_countPlayersByStatus(void) {
    PlayerStatusCounts counts = count_players_by_status();
    R0 = counts.count_status1;
    R1 = counts.count_status2;
    RETURN_TO_CALLER();
}

/* ── battle_resetStateForNewBattle_803F6B0 ── */
void zero_fill_halfwords(u32 dest, u32 size);
void install_link_interrupts(void);
void reset_link_state_for_new_use(u32 state_ptr);
void link_reset_and_return(void);
void camera_init_sub_803DCE8(u32 clear_bytes, u32 record_index, u32 setting, u32 mode);
void init_record(u16 value8, u16 value6, u16 type_param);
EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);

enum {
    BATTLE_LINK_BLOCK_SIZE = 0x20, /* bytes of eStruct200F360 that are cleared */
    /* arguments of the link set-up */
    LINK_CLEAR_BYTES = 0x10,
    LINK_RECORD_INDEX = 2,
    LINK_SETTING = 4,
    LINK_MODE = 4,
    LINK_START_COUNTDOWN_FRAMES = 0x3C,
    FLAG_BANK_LINK_COUNTDOWN = EVENT_172F >> 8,
    FLAG_INDEX_LINK_COUNTDOWN = EVENT_172F & 0xFF
};

/* The link state's countdown, in a gap of LinkState; layout as this function uses it. */
typedef struct {
    u8 pad_00[0xC];
    u16 Countdown;
} LinkStateCountdown;

/* Reset the battle and link state ahead of a new battle.
 * battleType selects the word of dword_803F734 that goes into the tag block; that word is returned. */
u32 reset_state_for_new_battle(u32 battleType) {
    zero_fill_halfwords((uintptr_t)&eStruct200F360, BATTLE_LINK_BLOCK_SIZE);

    install_link_interrupts();
    reset_link_state_for_new_use(0);
    link_reset_and_return();
    camera_init_sub_803DCE8(LINK_CLEAR_BYTES, LINK_RECORD_INDEX, LINK_SETTING, LINK_MODE);

    u32 tag_word = dword_803F734[battleType];
    init_record(0, 0, tag_word);

    ((LinkStateCountdown *)&eLinkState)->Countdown = LINK_START_COUNTDOWN_FRAMES;
    story_flag_set_from_immediate(FLAG_BANK_LINK_COUNTDOWN, FLAG_INDEX_LINK_COUNTDOWN);
    return tag_word;
}

/* battle_resetStateForNewBattle_803F6B0(r0 = battle type) -> r2 */
Next battle_resetStateForNewBattle_803F6B0(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    R2 = reset_state_for_new_battle(R0);
    R4 = saved_r4, R5 = saved_r5, R6 = saved_r6, R7 = saved_r7;
    RETURN_TO_CALLER();
}

/* ── link_resetStateAndSetFlag172F_803F6F4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_halfwords(u32 dest, u32 size);
/* generated wrapper: ZeroFillByHalfword calls its typed function zero_fill_halfwords directly (C values, no guest registers) */
static inline void call_ZeroFillByHalfword_sub_803F6F4(u32 dest, u32 size) {
    zero_fill_halfwords(dest, size);
}

void reset_link_state_for_new_use(u32 state_ptr);
/* generated wrapper: eLinkState_ResetForNewUse_803DE88 calls its typed function reset_link_state_for_new_use directly (C values, no guest registers) */
static inline void call_eLinkState_ResetForNewUse_803DE88_sub_803F6F4(u32 state_ptr) {
    reset_link_state_for_new_use(state_ptr);
}

void camera_init_sub_803DCE8(u32 ptr, u32 layout_ix, u32 r2, u32 r3);
/* generated wrapper: link_initStateFromRecord_803DCE8 calls its typed function camera_init_sub_803DCE8 directly (C values, no guest registers) */
static inline void call_sub_803DCE8_sub_803F6F4(u32 ptr, u32 layout_ix, u32 r2, u32 r3) {
    camera_init_sub_803DCE8(ptr, layout_ix, r2, r3);
}

void init_record(u16 value8, u16 value6, u16 value4);
/* generated wrapper: battle_writeTagBlock200B1B0_813DBC0 calls its typed function init_record directly (C values, no guest registers) */
static inline void call_sub_813DBC0_sub_803F6F4(u32 value8, u32 value6, u32 value4) {
    init_record((u16)value8, (u16)value6, (u16)value4);
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_sub_803F6F4(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

enum {
    LINK_BUFFER_SIZE = 0x20,     /* bytes cleared at eStruct200F360 */
    LINK_INIT_CLEAR_SIZE = 0x10, /* bytes cleared at each address of the init record */
    LINK_INIT_RECORD = 2,        /* init record used for this reset */
    LINK_INIT_THIRD_ARG = 4,
    LINK_INIT_FOURTH_ARG = 4,
    LINK_TIMER_FRAMES = 0x3C
};

/* layout as this function uses it: the link timer inside eLinkState */
typedef struct {
    u8 pad_00[0xC];
    u16 Timer;
} LinkStateTimerRecord;

/* Resets the link state for one slot: clears the link buffer, resets the link
 * state, sets up the link parameters, then starts the link timer and sets EVENT_172F. */
static void reset_link_slot(u32 slot_index) {
    call_ZeroFillByHalfword_sub_803F6F4(A_eStruct200F360, LINK_BUFFER_SIZE);
    call_eLinkState_ResetForNewUse_803DE88_sub_803F6F4(0);
    call_sub_803DCE8_sub_803F6F4(LINK_INIT_CLEAR_SIZE, LINK_INIT_RECORD, LINK_INIT_THIRD_ARG, LINK_INIT_FOURTH_ARG);

    /* Write the tag block with this slot's table entry. */
    u32 table_entry = dword_803F734[slot_index];
    call_sub_813DBC0_sub_803F6F4(0, 0, table_entry);

    ((LinkStateTimerRecord *)&eLinkState)->Timer = LINK_TIMER_FRAMES;

    call_SetEventFlagFromImmediate_sub_803F6F4(EVENT_172F >> 8, EVENT_172F & 0xFF);
}

/* Thin adapter: the argument is the slot index. */
Next link_resetStateAndSetFlag172F_803F6F4(void) {
    reset_link_slot(R0);
    RETURN_TO_CALLER();
}

/* ── link_getSlotState_803F740 ── */
/* Table byte that marks a link slot as empty. */
enum { EMPTY_SLOT_ENTRY = 0xFF };

/* The two link-state halfwords, seen from the start of the camera block; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x60];
    u16 unk_60;
    u8 pad_62[4];
    u16 unk_66;
} CameraLinkRecord;

u32 select_link_mode(void);

/* Look up the table byte for the current link mode.
 * An empty slot gives value 0 with the empty mark set, and leaves the second value as it was passed in.
 * Otherwise both values are read from the link state.
 * The shared result type is filled in member order: value, empty mark, second value, table byte. */
ModeLookupResult lookup_slot_state(u32 previous_second_value) {
    u8 entry = byte_803F774[select_link_mode()];

    if (entry == EMPTY_SLOT_ENTRY) {
        return (ModeLookupResult){0, 1, previous_second_value, entry};
    }

    const CameraLinkRecord *link = (const CameraLinkRecord *)&eCamera;
    u16 second_value = link->unk_60;
    u16 value = link->unk_66;

    return (ModeLookupResult){value, 0, second_value, entry};
}

/* Query a link-player slot's state. The slot index does not affect the result. */
ModeLookupResult mode_table_lookup(void) {
    return lookup_slot_state(0);
}

/* link_getSlotState_803F740(r0 = link index) -> r0, r1, r2 */
Next link_getSlotState_803F740(void) {
    ModeLookupResult res = lookup_slot_state(R2);
    R0 = res.state;
    R1 = res.is_empty;
    R2 = res.partner_slot_value;
    RETURN_TO_CALLER();
}

/* ── enterLoc803F7A2WithR4Zero_803F798 ── */
/* Entry into the loop shared with loc_803F7A2, starting at index 0.
 *
 * register form: loc_803F7A2 is the rest of this function's body. It runs on the
 * frame pushed here (r1-r7, lr) and pops that frame itself when it finishes, so
 * the frame must be on the guest stack and the start index must be in r4. */
void start_at_first_index(void) {
    SP -= 32;
    ST32(SP, R1);
    ST32(SP + 4, R2);
    ST32(SP + 8, R3);
    ST32(SP + 12, R4);
    ST32(SP + 16, R5);
    ST32(SP + 20, R6);
    ST32(SP + 24, R7);
    ST32(SP + 28, LR);

    R4 = 0; /* start index */
    GUEST_CALL(loc_803F7A2);
}

/* enterLoc803F7A2WithR4Zero_803F798: results and flags are those left by loc_803F7A2 */
Next enterLoc803F7A2WithR4Zero_803F798(void) {
    start_at_first_index();
    RETURN_TO_CALLER();
}
