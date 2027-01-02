/*
 * net/link_cable_state.c
 * The state of a cable link, and in its middle the press-start animation of the title screen.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── setLinkStateFields_803DCD8 ── */
/* Store the three link-state fields used by the link code.
 * Offsets into eLinkState: +0x1C word, +0xA halfword, +0xE halfword. */
void store_link_state_fields(u32 word_1C, u16 half_0A, u16 half_0E) {
    eLinkState.Unk_1c = word_1C;
    eLinkState.LinkModeId = half_0A;
    eLinkState.Unk_0e = half_0E;
}

/* setLinkStateFields_803DCD8(r0 = word, r1 = halfword, r2 = halfword): no results; r4-r7 preserved. */
Next setLinkStateFields_803DCD8(void) {
    store_link_state_fields(R0, (u16)R1, (u16)R2);
    RETURN_TO_CALLER();
}

/* ── link_initStateFromRecord_803DCE8 ── */
/* Parts of eLinkState that the header struct leaves as padding; layout as this function uses it. */
typedef struct {
    u8 pad_00;
    u8 unk_01;
    u8 Mode;
    u8 Setting;
    u8 pad_04[4];
    u8 unk_08;
    u8 pad_09[7];
    u16 unk_10;
    u16 unk_12;
    u16 unk_14;
    u16 unk_16;
    u16 unk_18;
    u8 pad_1A[6];
    u32 unk_20;
    u32 ClearBytes;
    u8 pad_28[0x10];
    u8 *FirstBuffer;
    u8 *SecondBuffer;
} LinkStateGaps;

void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_zero_fill_by_byte(void *dst, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(G(u8, (u32)dst), num_bytes);
}

/* Initialise eLinkState from one record of off_803DC78.
 * The record supplies the block source, the two buffers and the starting state;
 * clear_bytes bytes of each buffer are then zeroed. */
void camera_init_sub_803DCE8(u32 clear_bytes, u32 record_index, u32 setting, u32 mode) {
    LinkStateGaps *link = (LinkStateGaps *)&eLinkState;

    link->unk_20 = clear_bytes;
    link->ClearBytes = clear_bytes;
    link->Setting = setting;
    link->Mode = mode;

    {
        const Rec_off_803DC78 *record = &off_803DC78[record_index];
        u8 state;

        eLinkState.BlockSourcePtr = (LinkSyncRecord *)record->unk_00;
        link->FirstBuffer = record->unk_04;
        link->SecondBuffer = record->unk_08;
        state = record->unk_0C;
        eLinkState.State = state;
        link->unk_01 = state;
    }

    eLinkState.Unk_05 = 0;
    link->unk_08 = 0;
    link->unk_18 = 0;

    /* all bits set in each of these four halfwords */
    link->unk_10 = -1;
    link->unk_12 = -1;
    link->unk_14 = -1;
    link->unk_16 = -1;

    call_zero_fill_by_byte(link->FirstBuffer, link->ClearBytes);
    call_zero_fill_by_byte(link->SecondBuffer, link->ClearBytes);
}

Next link_initStateFromRecord_803DCE8(void) {
    camera_init_sub_803DCE8(R0, R1, R2, R3);
    RETURN_TO_CALLER();
}

/* ── link_getModeSelector_803DD30 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
JumpOffsetResult read_jump_offset00(void);
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline u32 call_eStruct200BC30_getJumpOffset00_link_getModeSelector_803DD30(void) {
    return read_jump_offset00().offset_byte;
}

/* Jump-offset values that select a fixed mode, and the mask that keeps the
 * two low bits of the stored selector. */
enum {
    JUMP_OFFSET_SELECTS_MODE_0 = 4,
    JUMP_OFFSET_SELECTS_MODE_1 = 8,
    LINK_MODE_SELECTOR_MASK = 3,
};

/* Chooses the link mode selector from the jump offset. Offset 4 gives 0 and
 * offset 8 gives 1. Any other offset, including 0, uses the low two bits of
 * eLinkState.Unk_48. */
u32 select_link_mode(void) {
    u32 jumpOffset = call_eStruct200BC30_getJumpOffset00_link_getModeSelector_803DD30();

    if (jumpOffset == JUMP_OFFSET_SELECTS_MODE_0) {
        return 0;
    }
    if (jumpOffset == JUMP_OFFSET_SELECTS_MODE_1) {
        return 1;
    }
    return eLinkState.Unk_48 & LINK_MODE_SELECTOR_MASK;
}

/* link_getModeSelector_803DD30: -> r0 (selector), nz from r0 */
Next link_getModeSelector_803DD30(void) {
    R0 = select_link_mode();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── link_checkModeByteOrStateBits_803DD60 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
JumpOffsetResult read_jump_offset00(void);
/* generated wrapper: eStruct200BC30_getJumpOffset00 calls its typed function read_jump_offset00 directly (C values, no guest registers) */
static inline u32 call_eStruct200BC30_getJumpOffset00_sub_803DD60(void) {
    return read_jump_offset00().offset_byte;
}

enum {
    MODE_BYTE_ALWAYS_CLEAR = 4, /* mode byte that answers "no" without looking at the link state */
    MODE_BYTE_ALWAYS_SET = 8,   /* mode byte that answers "yes" without looking at the link state */
    LINK_STATE_CHECK_BITS = 3   /* low two bits of the link state word */
};

/* The yes/no answer of the check, and the value it was decided with: the mode
 * byte, or the tested bit mask when the link state was consulted. */

/* Decide from the mode byte of the record at 0x200BC30; for any other mode
 * byte (including 0), answer from the link state bits. */
ModeCheckResult check_mode_or_link_state(void) {
    ModeCheckResult result;
    u32 mode_byte = call_eStruct200BC30_getJumpOffset00_sub_803DD60();
    result.is_set = 0;
    result.decided_by = mode_byte;

    if (mode_byte == MODE_BYTE_ALWAYS_CLEAR) {
        return result;
    }
    if (mode_byte == MODE_BYTE_ALWAYS_SET) {
        result.is_set = 1;
        return result;
    }

    result.decided_by = LINK_STATE_CHECK_BITS;
    result.is_set = (eLinkState.Unk_48 & LINK_STATE_CHECK_BITS) != 0;
    return result;
}

Next link_checkModeByteOrStateBits_803DD60(void) {
    ModeCheckResult result = check_mode_or_link_state();
    R0 = result.is_set;
    RETURN_TO_CALLER();
}

/* ── init_linkState ── */
/* Initial values of the link state; their individual meanings are not known from this code. */
enum { LINK_INITIAL_UNK_00 = 8, LINK_INITIAL_UNK_01 = 8, LINK_INITIAL_UNK_0C = 0x10 };

/* Layout of the link state as this function uses it, covering bytes the header leaves as padding. */
typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 pad_02[6];
    u8 unk_08;
    u8 pad_09[3];
    u16 unk_0c;
} LinkStateResetFields;

/* Restore the initial link state. */
static void reset_link_state(void) {
    LinkStateResetFields *fields = (LinkStateResetFields *)&eLinkState;

    eLinkState.State = LINK_INITIAL_UNK_00;
    fields->unk_01 = LINK_INITIAL_UNK_01;
    fields->unk_0c = LINK_INITIAL_UNK_0C;
    fields->unk_08 = 0;
}

Next init_linkState(void) {
    reset_link_state();
    RETURN_TO_CALLER();
}

/* ── initLinkState ── */
/* Link state block, layout as this function uses it (the fields that are padding in LinkState). */
typedef struct {
    u8 pad_00[1];
    u8 unk_01;
    u8 pad_02[6];
    u8 unk_08;
    u8 pad_09[3];
    u16 unk_0C;
} LinkStateInitFields;

/* Starting values of the link state block. */
enum { LINK_STATE_INITIAL_UNK_00 = 0x10, LINK_STATE_INITIAL_UNK_01 = 0x0C, LINK_STATE_INITIAL_UNK_0C = 0x10 };

/* Reset the link state block: set the bytes at +0x0 and +0x1 and the halfword
 * at +0xC to their starting values, and clear the byte at +0x8. */
void init_link_state(void) {
    LinkStateInitFields *fields = (LinkStateInitFields *)&eLinkState;

    eLinkState.State = LINK_STATE_INITIAL_UNK_00;
    fields->unk_01 = LINK_STATE_INITIAL_UNK_01;
    fields->unk_0C = LINK_STATE_INITIAL_UNK_0C;
    fields->unk_08 = 0;
}

/* initLinkState: 0803DDA4. */
Next initLinkState(void) {
    init_link_state();
    RETURN_TO_CALLER();
}

/* ── link_setByte0To8AndHalfwordCTo0x10_803DDC0 ── */
/* eLinkState, layout as this function uses it: the halfword lies in a gap of LinkState. */
typedef struct {
    u8 Unk_00;
    u8 pad_01[0xB];
    u16 unk_0C;
} LinkStateRecord;

enum {
    LINK_ENTERED_STATE = 8,          /* written to the first byte of the link state */
    LINK_ENTERED_STATE_UNK_0C = 0x10 /* starting value of the halfword that goes with that state */
};

/* Put the link state into its new state and set the accompanying halfword. */
static void enter_link_state_8(void) {
    eLinkState.State = LINK_ENTERED_STATE;
    ((LinkStateRecord *)&eLinkState)->unk_0C = LINK_ENTERED_STATE_UNK_0C;
}

Next link_setByte0To8AndHalfwordCTo0x10_803DDC0(void) {
    enter_link_state_8();
    RETURN_TO_CALLER();
}

/* ── sub_803DDD4 ── */
enum {
    LINK_UNK_0E_LOW_LIMIT = 2 /* first value of eLinkState.Unk_0e outside the low range */
};

/* True while the halfword at offset 0xE of the link state is still in its low range. */
static bool is_link_state_below_two(void) {
    return eLinkState.Unk_0e < LINK_UNK_0E_LOW_LIMIT;
}

Next sub_803DDD4(void) {
    R0 = is_link_state_below_two();
    R1 = R0;
    RETURN_TO_CALLER();
}

/* ── link_checkState8AndHalfCBySlotMask_803DDEC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 link_slot_mask_from_flags(u32 flags);
/* generated wrapper: rfu_getLinkSlotMask calls its typed function link_slot_mask_from_flags directly (C values, no guest registers) */
static inline u32 call_rfu_getLinkSlotMask_sub_803DDEC(u32 flags) {
    return link_slot_mask_from_flags(flags);
}

/* eLinkState bytes the header leaves as padding, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x1];
    u8 unk_01;
    u8 pad_02[0xA];
    u16 counter;
} LinkCounterRecord;

enum {
    LINK_STATE_COUNTING = 8,          /* value both state bytes must hold for the counter to be checked */
    LINK_COUNTER_LIMIT = 8,           /* with connected slots, the counter must stay below this */
    LINK_SLOT_BITS_sub_803DDEC = 0x7F /* bits of the connected-slot mask that are considered */
};

/* Check the link counter against the limit for the active RFU slots.
 * Returns 0 if both state bytes match and the counter is in range, else 1. */
static u32 check_link_counter(void) {
    LinkCounterRecord *link = (LinkCounterRecord *)&eLinkState;

    if (link->unk_01 != LINK_STATE_COUNTING || eLinkState.State != LINK_STATE_COUNTING) {
        return 1;
    }

    u32 slotMask = call_rfu_getLinkSlotMask_sub_803DDEC(eLinkState.Unk_48) & LINK_SLOT_BITS_sub_803DDEC;
    u16 counter = link->counter;

    /* with no slot connected, only a zero counter passes */
    if (slotMask != 0) {
        return counter >= LINK_COUNTER_LIMIT;
    }

    return counter != 0;
}

Next link_checkState8AndHalfCBySlotMask_803DDEC(void) {
    u32 savedR4 = R4, savedR7 = R7;
    R0 = check_link_counter();
    R4 = savedR4;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── rfu_isLinkBusy ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 link_slot_mask_from_flags(u32 flags);
/* generated wrapper: rfu_getLinkSlotMask calls its typed function link_slot_mask_from_flags directly (C values, no guest registers) */
static inline u32 call_rfu_getLinkSlotMask(u32 flags) {
    return link_slot_mask_from_flags(flags);
}

/* eLinkState fields in the gaps of LinkState, layout as this function uses it */
typedef struct {
    u8 pad_00[0x1];
    u8 Phase;
    u8 pad_02[0xA];
    u16 QueueCount;
} LinkBusyFields;

enum { LINK_PHASE_ACTIVE = 0x0C, LINK_MODE_ACTIVE = 0x10, LINK_SLOT_BITS = 0x7F, LINK_QUEUE_LIMIT = 8 };

/* Is the wireless link unable to take more work? Returns 1 if busy, 0 if free.
 * The link only counts as free in the active mode and phase:
 *  - with a linked slot, while fewer than LINK_QUEUE_LIMIT entries are queued;
 *  - with no linked slot, only when the queue is empty.
 * *slot_bits receives the linked slot bits if they were looked up, and is
 * otherwise left unchanged. */
u32 link_is_busy(u32 *slot_bits) {
    LinkBusyFields *link = (LinkBusyFields *)&eLinkState;
    u32 queued;

    if (link->Phase != LINK_PHASE_ACTIVE) {
        return 1;
    }
    if (eLinkState.State != LINK_MODE_ACTIVE) {
        return 1;
    }

    *slot_bits = call_rfu_getLinkSlotMask(eLinkState.Unk_48) & LINK_SLOT_BITS;
    queued = link->QueueCount;

    if (*slot_bits != 0) {
        return queued < LINK_QUEUE_LIMIT ? 0 : 1;
    }
    return queued == 0 ? 0 : 1;
}

Next rfu_isLinkBusy(void) {
    u32 slot_bits = R1;
    R0 = link_is_busy(&slot_bits);
    RETURN_TO_CALLER();
}

/* ── setFlag_200A284_803DE5C ── */
/* Sets the 32-bit flag word at unk_200A284 to 1. The original's push/pop of the
 * return address is replaced by the adapter's RETURN_TO_CALLER(). */
void set_unk_200A284_to_one(void) {
    /* Bare EWRAM flag word, no bn6f global */
    unk_200A284 = 1;
}

/* setFlag_200A284_803DE5C: no register inputs or outputs. */
Next setFlag_200A284_803DE5C(void) {
    set_unk_200A284_to_one();
    RETURN_TO_CALLER();
}

/* ── clearWord200A284_803DE68 ── */
static void clear_state_200A284(void) {
    unk_200A284 = 0;
}

Next clearWord200A284_803DE68(void) {
    clear_state_200A284();
    RETURN_TO_CALLER();
}

/* ── battle_pollSIOLinkIfActive_803DE72 ── */
void poll_sio_control(void);

/* Poll the serial link when a link session has registered its state at unk_200A284.
 * Returns that address, 0 without a session. */
static u32 poll_link_if_active(void) {
    u32 session = unk_200A284;

    if (session != 0) {
        poll_sio_control();
    }
    return session;
}

Next battle_pollSIOLinkIfActive_803DE72(void) {
    R0 = poll_link_if_active();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── eLinkState_ResetForNewUse_803DE88 ── */
void zero_fill_halfwords(u32 dest, u32 size);

/* Clear lengths in bytes for each work buffer. */
enum {
    LINK_STATE_CLEAR_LENGTH = 0x58,
    SIDE_BUFFER_A_CLEAR_LENGTH = 0x10,
    SIDE_BUFFER_B_CLEAR_LENGTH = 0x40,
};

/* Clears three work buffers for a fresh link session, then stores the caller's
 * state pointer in eLinkState.Unk_58. The fills run first, in the original order. */
void reset_link_state_for_new_use(u32 state_ptr) {
    zero_fill_halfwords(A_eLinkState, LINK_STATE_CLEAR_LENGTH);
    zero_fill_halfwords(A_byte_200DD10, SIDE_BUFFER_A_CLEAR_LENGTH);
    zero_fill_halfwords(A_unk_2009480, SIDE_BUFFER_B_CLEAR_LENGTH);
    eLinkState.Unk_58 = state_ptr;
}

/* eLinkState_ResetForNewUse_803DE88(r0 = state pointer) -> nothing.
 * c and v end as the last buffer fill leaves them in the original. */
Next eLinkState_ResetForNewUse_803DE88(void) {
    reset_link_state_for_new_use(R0);
    RETURN_TO_CALLER();
}

/* ── link_initAndResetKeepRegs_803DEAC ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void link_init_and_reset(void);
/* generated wrapper: link_initAndReset_8144240 calls its typed function link_init_and_reset directly (C values, no guest registers) */
static inline void call_link_initAndReset_8144240(void) {
    link_init_and_reset();
}

/* Reset the link state, then return to the caller.
 * The original pushes and pops r4-r7 around the call, so the
 * adapter restores them after the call. */
void link_reset_and_return(void) {
    call_link_initAndReset_8144240();
}

/* link_initAndResetKeepRegs_803DEAC(lr = return address) -> r4-r7 unchanged, returns to lr */
Next link_initAndResetKeepRegs_803DEAC(void) {
    u32 r4 = R4, r5 = R5, r6 = R6, r7 = R7;
    link_reset_and_return();
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    RETURN_TO_CALLER();
}

/* ── battle_updateLinkState_803DEB4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r0, r1, r2, r3, r4, r5, r6;
    Rec_update_link_state_link *r7;
    u32 r8, r9, r10, r11, r12;
} call_link_stateMachineRunStep_8144250_result;
/* register form: generated wrapper: link_stateMachineRunStep_8144250 has no typed C interface yet */
static inline call_link_stateMachineRunStep_8144250_result call_link_stateMachineRunStep_8144250(u8 *r0, u32 r1,
                                                                                                 u16 *r2, u32 r4,
                                                                                                 u32 r5, u32 r6,
                                                                                                 u32 r7) {
    R0 = (u32)(uintptr_t)r0;
    R1 = r1;
    R2 = (u32)(uintptr_t)r2;
    R4 = r4;
    R5 = r5;
    R6 = r6;
    R7 = r7;
    GUEST_CALL(link_stateMachineRunStep_8144250);
    return (call_link_stateMachineRunStep_8144250_result){
        R0, R1, R2, R3, R4, R5, R6, G(Rec_update_link_state_link, R7), R8, R9, R10, R11, R12};
}

u32 timer_is_enabled(void);
/* generated wrapper: timer_IsEnabled_8144CE0 calls its typed function timer_is_enabled directly (C values, no guest registers) */
static inline u32 call_timer_IsEnabled_8144CE0(void) {
    return timer_is_enabled();
}

typedef struct {
    u32 r3;
    bool z, n, v;
} call_TestEventFlagFromImmediate_result;
/* register form: generated wrapper: TestEventFlagFromImmediate has no typed C interface yet */
static inline call_TestEventFlagFromImmediate_result call_TestEventFlagFromImmediate(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(TestEventFlagFromImmediate);
    return (call_TestEventFlagFromImmediate_result){R3, ZERO_FLAG(), NEGATIVE_FLAG(), OVERFLOW_FLAG()};
}

typedef struct {
    u32 r0, r1, r2, r3, r4, r8, r9, r10, r11, r12;
} call_sub_803E018_result;
/* register form: generated wrapper: link_runStateHandlerAndGetSlotCode_803E018 has no typed C interface yet */
static inline call_sub_803E018_result call_sub_803E018(u32 r0, u32 r2, u32 r4, u32 r6, u32 r7, u32 r8, u32 r9, u32 r11,
                                                       u32 r12) {
    R0 = r0;
    R2 = r2;
    R4 = r4;
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(link_runStateHandlerAndGetSlotCode_803E018);
    return (call_sub_803E018_result){R0, R1, R2, R3, R4, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r0, r1, r2, r6, r10;
} call_sub_803E200_result;
/* register form: generated wrapper: battle_linkStateDispatch_803E200 has no typed C interface yet */
static inline call_sub_803E200_result call_sub_803E200(u32 r2, u32 r3, u32 r4, u32 r7, u32 r8, u32 r9, u32 r11,
                                                       u32 r12) {
    R2 = r2;
    R3 = r3;
    R4 = r4;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_linkStateDispatch_803E200);
    return (call_sub_803E200_result){R0, R1, R2, R6, R10};
}

/* Result of one link-battle update. */

/* Fields of the received link word */
#define LINK_MSG_LOW_BITS    0x3
#define LINK_MSG_STATE_MASK  0x1C
#define LINK_MSG_STATE_SHIFT 2
#define LINK_MSG_FLAG_20     0x20
#define LINK_MSG_FLAG_40     0x40
#define LINK_MSG_FLAG_200000 0x200000

/* The generated wrapper's placeholder return address is translated back to the address following the
 * original call. */
#define WRAPPER_RETURN_ADDRESS    0xFFFFFFF1u
#define STATE_STEP_RETURN_ADDRESS 0x0803DEC5u

/* Run one step of the link state machine during a battle and work out the
 * resulting link status (1 by default; 4, 8 or 0x20 for special outcomes). */
static LinkUpdateResult_battle_updateLinkState_803DEB4 run_link_step(u32 r4, u32 r5) {
    LinkUpdateResult_battle_updateLinkState_803DEB4 result;
    call_link_stateMachineRunStep_8144250_result step = call_link_stateMachineRunStep_8144250(
        G(u8, A_eLinkState + 6), A_byte_200DD10, unk_2009480, r4, r5, 1, A_eLinkState);
    Rec_update_link_state_link *link = step.r7;
    u32 message = step.r0;
    u32 status = step.r6;

    result.r1 = step.r1 == WRAPPER_RETURN_ADDRESS ? STATE_STEP_RETURN_ADDRESS : step.r1;
    result.sound_param = step.r2;
    link->unk_48 = message;

    if (call_timer_IsEnabled_8144CE0() == 5) {
        result.status = 4;
        return result;
    }

    u32 timer_state = call_timer_IsEnabled_8144CE0();
    if (timer_state == 1) {
        /* with the event flag set, count down before raising the byte at +6 */
        bool flag_set = !call_TestEventFlagFromImmediate(EVENT_172F >> 8, EVENT_172F & 0xFF).z;
        u32 countdown = flag_set ? link->unk_0C : 0;
        if (countdown != 0) {
            link->unk_0C = countdown - 1;
        } else {
            link->unk_06 = 1;
        }
    } else if (timer_state == 2) {
        result.sound_param = link->unk_07;
        if (result.sound_param == 2) {
            link->unk_07 = 0xFF;
        } else {
            link->unk_07 = timer_state;
            link->unk_06 = 1;
        }
    }

    u32 low_bits = message & LINK_MSG_LOW_BITS;
    u32 state = (message & LINK_MSG_STATE_MASK) >> LINK_MSG_STATE_SHIFT;
    link->unk_04 = state;

    bool run_handler;
    if (message & LINK_MSG_FLAG_20) {
        result.r1 = LINK_MSG_FLAG_40;
        run_handler = state >= 2 && (message & LINK_MSG_FLAG_40) != 0;
        if (!run_handler) {
            result.r1 = LINK_MSG_FLAG_200000;
            if (message & LINK_MSG_FLAG_200000) {
                status = 4;
            }
        }
    } else {
        result.r1 = LINK_MSG_FLAG_40;
        run_handler = (message & LINK_MSG_FLAG_40) != 0;
    }

    if (run_handler) {
        result.r1 = low_bits;
        call_sub_803E018_result handled = call_sub_803E018(message, state, step.r4, step.r6, (u32)(uintptr_t)link,
                                                           step.r8, step.r9, step.r11, step.r12);
        status = handled.r0;
        result.r1 = handled.r1;
        result.sound_param = handled.r2;

        if (status == 2) {
            call_sub_803E200_result check = call_sub_803E200(handled.r2, handled.r3, handled.r4, state, handled.r8,
                                                             handled.r9, handled.r11, handled.r12);
            result.r1 = check.r1;
            result.sound_param = check.r2;
            if (check.r0 == 2) {
                status = 0x20;
            } else if (check.r0 == 0x20) {
                status = 4;
            } else if (check.r0 != 0) {
                status = 8;
            }
        }
    }

    if (status == 4) {
        /* status stays 4 whatever the byte at +5 holds */
        result.r1 = eLinkState.Unk_05;
    }

    result.status = status;
    return result;
}

/* register form: the guest calls of the step change r4 to r7, which the original keeps */
LinkUpdateResult_battle_updateLinkState_803DEB4 update_link_state_battle_updateLinkState_803DEB4(u32 r4, u32 r5) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7; /* the guest calls leave these different */
    LinkUpdateResult_battle_updateLinkState_803DEB4 result = run_link_step(r4, r5);
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    return result;
}

Next battle_updateLinkState_803DEB4(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    LinkUpdateResult_battle_updateLinkState_803DEB4 result = update_link_state_battle_updateLinkState_803DEB4(R4, R5);
    R0 = result.status;
    R2 = result.sound_param;
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── rfu_getLinkSlotMask ── */
/* Link-slot bits of the slot mask: bit N of the mask is link slot N. */
enum {
    LINK_SLOT_0_MASK = 0x01,
    LINK_SLOT_1_MASK = 0x02,
    LINK_SLOT_2_MASK = 0x04,
    LINK_SLOT_3_MASK = 0x08,
    LINK_SLOT_4_MASK = 0x10,
    LINK_SLOT_5_MASK = 0x20,
    LINK_SLOT_6_MASK = 0x40,
    LINK_SLOT_7_MASK = 0x80,
};

/* Map the link-slot bits of a flag word to the slot mask the link code expects.
 * Bits 16..21 and 22 and bit 8 of the input each set one slot bit in the result. */
u32 link_slot_mask_from_flags(u32 flags) {
    u32 mask = 0;

    if (flags & (1u << 8)) {
        mask |= LINK_SLOT_7_MASK;
    }
    if (flags & (1u << 22)) {
        mask |= LINK_SLOT_6_MASK;
    }
    if (flags & (1u << 17)) {
        mask |= LINK_SLOT_1_MASK;
    }
    if (flags & (1u << 16)) {
        mask |= LINK_SLOT_0_MASK;
    }
    if (flags & (1u << 18)) {
        mask |= LINK_SLOT_2_MASK;
    }
    if (flags & (1u << 19)) {
        mask |= LINK_SLOT_3_MASK;
    }
    if (flags & (1u << 20)) {
        mask |= LINK_SLOT_4_MASK;
    }
    if (flags & (1u << 21)) {
        mask |= LINK_SLOT_5_MASK;
    }

    return mask;
}

/* rfu_getLinkSlotMask(r0 = flags) -> r0 = slot mask.
 * The original preserves r4..r7 (its pop restores them), so only r0 is written. */
Next rfu_getLinkSlotMask(void) {
    R0 = link_slot_mask_from_flags(R0);
    RETURN_TO_CALLER();
}

/* ── link_runStateHandlerAndGetSlotCode_803E018 ── */
u32 update_link_state_ho_803E114(u32 caller_r9);
SlotHalfwordResult slot_halfword_for_mode(u32 slot);

u32 link_slot_mask_from_flags(u32 flags);
/* generated wrapper: rfu_getLinkSlotMask calls its typed function link_slot_mask_from_flags directly (C values, no guest registers) */
static inline u32 call_rfu_getLinkSlotMask_sub_803E018(u32 flags) {
    return link_slot_mask_from_flags(flags);
}

u32 debounce_input_value(u32 input, Rec_debounce_input_value_state *state);
/* generated wrapper: t3_debounceInputValue calls its typed function debounce_input_value directly (C values, no guest registers) */
static inline u32 call_t3_debounceInputValue(u32 input, Rec_debounce_input_value_state *state) {
    return debounce_input_value(input, state);
}

enum {
    LOW_SLOTS_MASK = 0x7F, /* link slot mask bits 0-6 */
    HIGH_SLOT_BIT = 0x80,  /* link slot mask bit 7 */
    SLOT_CODE_NO_SLOTS = 2,
    SLOT_CODE_LOW_SLOTS = 4,
    SLOT_CODE_HIGH_SLOT = 8,
    QUERIED_HALFWORD_SLOT = 4 /* slot whose half-word is read when no slot bit is set */
};

/* Runs the current link state handler, then picks the slot code from the RFU
 * link slot mask. The handler's result is handed back through link_state_result. */
SlotModeResult probe_slot_mode(u32 rfu_status, u32 handler_context, Rec_debounce_input_value_state *debounce_state,
                               u32 *link_state_result) {
    *link_state_result = update_link_state_ho_803E114(handler_context);

    u32 slot_mask = call_rfu_getLinkSlotMask_sub_803E018(rfu_status);

    u32 low_slots = slot_mask & LOW_SLOTS_MASK;
    if (low_slots != 0) {
        return (SlotModeResult){SLOT_CODE_LOW_SLOTS, low_slots};
    }

    u32 high_slot = slot_mask & HIGH_SLOT_BIT;
    if (high_slot != 0) {
        return (SlotModeResult){SLOT_CODE_HIGH_SLOT, high_slot};
    }

    /* No slot bits: query the slot half-word. */
    SlotHalfwordResult halfword = slot_halfword_for_mode(QUERIED_HALFWORD_SLOT);
    if (halfword.not_found != 0) {
        return (SlotModeResult){SLOT_CODE_NO_SLOTS, halfword.not_found};
    }

    /* The half-word was found: debounce it as an input value. */
    u32 debounced = call_t3_debounceInputValue(halfword.value, debounce_state);
    return (SlotModeResult){SLOT_CODE_NO_SLOTS, debounced};
}

Next link_runStateHandlerAndGetSlotCode_803E018(void) {
    u32 link_state_result;
    SlotModeResult res = probe_slot_mode(R0, R9, G(Rec_debounce_input_value_state, R7), &link_state_result);
    R0 = res.mode;
    R3 = link_state_result;
    RETURN_TO_CALLER();
}

/* ── ho_803E114 ── */
/* register form: the handler is reached through a jump-table address, takes its
 * work-area and state pointers in r5/r7, and may trash r4-r9, which this
 * dispatcher must hand back to its caller unchanged. */
static void call_link_state_handler(u32 handler) {
    u32 saved_r4 = R4;
    u32 saved_r5 = R5;
    u32 saved_r6 = R6;
    u32 saved_r7 = R7;
    u32 saved_r8 = R8;
    u32 saved_r9 = R9;

    R0 = handler;
    R1 = A_jt_803E138;
    R3 = saved_r9;
    R5 = A_byte_200DD10;
    R7 = A_eLinkState;
    GUEST_CALL_ADDR(handler);

    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    R8 = saved_r8;
    R9 = saved_r9;
}

/* Run the handler for the current link state.
 * Returns the caller's r9, which the original leaves behind in r3. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
u32 update_link_state_ho_803E114(u32 caller_r9) {
    u32 kept_r9 = R9;
    /* the guest calls below take these registers from here */
    R9 = caller_r9;
    /* The first byte of eLinkState is a byte offset into the handler table. */
    u32 state_offset = eLinkState.State;
    u32 handler = jt_803E138[state_offset / sizeof(*jt_803E138)];

    call_link_state_handler(handler);
    u32 closed_result = caller_r9;
    R9 = kept_r9;
    return closed_result;
}

Next ho_803E114(void) {
    R3 = update_link_state_ho_803E114(R9);
    RETURN_TO_CALLER();
}

/* ── link_copyFieldsToRecord60_803E154 ── */
/* Record type tag stored at offset 0 of a link record (halfword 0x60). */
enum { LINK_RECORD_TYPE = 0x60 };

/* Copies four fields from the source record into the destination record, then writes the link record
 * type tag at offset 0. */
void copy_record_fields(Rec_copy_record_fields_dst *dst, Rec_copy_record_fields_src *src) {
    dst->unk_04 = src->unk_1C;
    dst->unk_02 = src->unk_0A;
    dst->unk_0C = src->unk_44;
    dst->unk_08 = src->unk_20;
    dst->unk_00 = LINK_RECORD_TYPE;
}

Next link_copyFieldsToRecord60_803E154(void) {
    copy_record_fields(G(Rec_copy_record_fields_dst, R5), G(Rec_copy_record_fields_src, R7));
    RETURN_TO_CALLER();
}

/* ── link_dispatchCopyByStateByte2_803E16C ── */
BlockCopy copy_block_16(u16 *dst, LinkState *obj);
u32 copy_eight_halfwords(LinkState *base, u16 *dst);

/* Entries of the handler table, by the link state's type byte. */
enum {
    TYPE_BLOCK_COPY_LOW = 0,
    TYPE_HALFWORD_COPY_A = 1,
    TYPE_HALFWORD_COPY_B = 2,
    TYPE_HALFWORD_COPY_C = 3,
    TYPE_HALFWORD_COPY_D = 4,
    TYPE_BLOCK_COPY_HIGH = 5,
    LINK_COPY_SIZE_BYTES = 16
};

/* Start of the link state, layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 pad_01[1];
    u8 copyType;
} LinkCopyTypeRecord;

/* Copy the link state's 16-byte block to dst with the handler for its type byte.
 * Types 0 and 5 use one copy routine, types 1-4 the other.
 * Returns what the chosen handler leaves as its second result. */
u32 run_type_handler_sub_803E16C(LinkState *link, u16 *dst, u32 unhandled_result) {
    u32 result = unhandled_result;

    switch (((LinkCopyTypeRecord *)link)->copyType) {
    case TYPE_BLOCK_COPY_LOW:
    case TYPE_BLOCK_COPY_HIGH:
        copy_block_16(dst, link);
        result = LINK_COPY_SIZE_BYTES;
        break;
    case TYPE_HALFWORD_COPY_A:
    case TYPE_HALFWORD_COPY_B:
    case TYPE_HALFWORD_COPY_C:
    case TYPE_HALFWORD_COPY_D:
        result = copy_eight_halfwords(link, dst);
        break;
    default:
        break; /* past the table: out of domain */
    }
    return result;
}

/* link_dispatchCopyByStateByte2_803E16C(r7 = link state, r5 = destination buffer) -> r2 as the handler leaves it */
Next link_dispatchCopyByStateByte2_803E16C(void) {
    R2 = run_type_handler_sub_803E16C(G(LinkState, R7), G(u16, R5), R2);
    RETURN_TO_CALLER();
}

/* ── link_copy16BytesFromPtr34_803E198 ── */
/* link_copy16BytesFromPtr34_803E198: copies the link state's 16-byte source block, halfword by halfword, to dst. */
#define BLOCK_COPY_BYTES     0x10
#define BLOCK_COPY_HALFWORDS (BLOCK_COPY_BYTES / sizeof(u16))

BlockCopy copy_block_16(u16 *dst, LinkState *obj) {
    BlockCopy result;
    u16 *dest = dst;
    u16 *source;
    u32 i;

    result.source = (u16 *)obj->BlockSourcePtr;
    source = result.source;
    result.last_halfword = 0;
    for (i = 0; i < BLOCK_COPY_HALFWORDS; i++) {
        result.last_halfword = source[i];
        dest[i] = result.last_halfword;
    }
    return result;
}

Next link_copy16BytesFromPtr34_803E198(void) {
    copy_block_16(G(u16, R5), G(LinkState, R7));
    R2 = BLOCK_COPY_BYTES;
    RETURN_TO_CALLER();
}

/* ── link_copy16BytesFromPtr34_803E1AC ── */
/* Copies eight halfwords (0x10 bytes) from the link state's block source buffer to dst. */

enum { BLOCK_HALFWORDS = 8 };

/* Returns the number of bytes copied. */
u32 copy_eight_halfwords(LinkState *base, u16 *dst) {
    const u16 *src = ((u16 *)base->BlockSourcePtr);
    u16 *out = dst;
    u32 count = 0;

    /* Always runs at least once; the length is fixed. */
    do {
        out[count] = src[count];
        count++;
    } while (count < BLOCK_HALFWORDS);

    return count * sizeof(u16);
}

Next link_copy16BytesFromPtr34_803E1AC(void) {
    u32 res = copy_eight_halfwords(G(LinkState, R7), G(u16, R5));
    R2 = res;
    RETURN_TO_CALLER();
}

/* ── linkState_write0x62Record_803E1C0 ── */
enum {
    LINK_ENTRY_TYPE = 0x62 /* type halfword heading the entry built from the link state */
};

/* Copy the link state's parameters into the entry, then set the entry's type. */
void init_entry_62(Rec_init_entry_62_entry *entry, LinkState *source) {
    entry->unk_02 = source->LinkModeId;
    entry->unk_04 = source->Unk_1c;
    entry->unk_00 = LINK_ENTRY_TYPE;
}

Next linkState_write0x62Record_803E1C0(void) {
    init_entry_62(G(Rec_init_entry_62_entry, R5), G(LinkState, R7));
    RETURN_TO_CALLER();
}

/* ── linkState_write62At8_803E1D0 ── */
/* Tag written at dst+8 by linkState_write62At8_803E1D0. */
enum { LINK_STATE_RECORD_TAG = 0x62 };

/* Copies a 16-bit field from src+0xA to dst+2 and a 32-bit field from src+0x1C to dst+4, then writes
 * the record tag to dst+8. */
void copy_entry_fields(Rec_copy_entry_fields_dst *dst, LinkState *src) {
    dst->unk_02 = src->LinkModeId;
    dst->unk_04 = src->Unk_1c;
    dst->unk_08 = LINK_STATE_RECORD_TAG;
}

Next linkState_write62At8_803E1D0(void) {
    copy_entry_fields(G(Rec_copy_entry_fields_dst, R5), G(LinkState, R7));
    RETURN_TO_CALLER();
}

/* ── linkState_countdownAndClearBuffer_803E1E0 ── */
enum {
    LINK_STATE_COUNTDOWN_DONE = 4, /* link state entered when the countdown expires */
    CLEARED_HALFWORDS = 8          /* length of the buffer that is zeroed each call */
};

/* Tick the link countdown, advancing the link state when it expires, then clear the buffer.
 * Returns the number of bytes cleared. */
u32 tick_countdown_and_clear(u16 *buffer, LinkState *state) {
    if (--state->StateCountdown == 0) {
        state->State = LINK_STATE_COUNTDOWN_DONE;
    }

    u32 index;
    for (index = 0; index < CLEARED_HALFWORDS; index++) {
        buffer[index] = 0;
    }
    return index * sizeof(*buffer);
}

Next linkState_countdownAndClearBuffer_803E1E0(void) {
    R2 = tick_countdown_and_clear(G(u16, R5), G(LinkState, R7));
    RETURN_TO_CALLER();
}

/* ── battle_linkStateDispatch_803E200 ── */
/* battle_linkStateDispatch_803E200: flag the link state active, then call the handler table entry
 * selected by the state byte. The original indexes the table with the raw byte
 * (ldr r0, [r1, r0]), not byte * 4, so the port reads LD32(table + index) too.
 * r4-r7 and lr are restored after the handler returns, as the original's pop does. */

#define LINK_STATE_INDEX_OFF 0x1 /* eLinkState+0x1: handler table index (eCamera.unk_51) */

/* register form: the handler is entered with r1 = handler table, r5 = unk_2009480
 * and r6 = eLinkState, as the original sets them. r4 and r7 reach the handler
 * unchanged. Afterwards r4-r7 and lr are written back to their entry values,
 * because the original's pop restores them. */
static u32 call_link_state_handler_sub_803E200(u32 handler, u32 return_lr, u32 entry_r4, u32 entry_r5, u32 entry_r6) {
    R1 = A_off_803E21C;
    R5 = A_unk_2009480;
    R6 = A_eLinkState;
    GUEST_CALL_ADDR(handler);
    R4 = entry_r4;
    R5 = entry_r5;
    R6 = entry_r6;
    LR = return_lr;
    return R0;
}

/* Set the active flag, pick the handler by the state byte, and call it.
 * Returns the handler's R0. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
u32 dispatch_link_state(u32 return_lr, u32 entry_r4, u32 entry_r5, u32 entry_r6, u32 entry_r7) {
    u32 kept_r7 = R7;
    /* the guest calls below take these registers from here */
    R7 = entry_r7;
    eLinkState.Unk_05 = 1;
    u32 index = LD8(A_eLinkState + LINK_STATE_INDEX_OFF);
    u32 handler = off_803E21C[index / sizeof(*off_803E21C)];
    u32 closed_result = call_link_state_handler_sub_803E200(handler, return_lr, entry_r4, entry_r5, entry_r6);
    R7 = kept_r7;
    return closed_result;
}

/* battle_linkStateDispatch_803E200(): no arguments; outputs are the handler's registers, left in place. */
Next battle_linkStateDispatch_803E200(void) {
    R0 = dispatch_link_state(LR, R4, R5, R6, R7);
    RETURN_TO_CALLER();
}

/* ── battle_linkStateSubDispatch_803E234 ── */

/* register form: the handler is reached through a code address and must receive the
 * guest state the original sets up: r0 = handler, r1 = table, N/Z from the scaled index,
 * C cleared by the index shift and V as it was on entry. A handler may leave any of
 * these untouched and so pass them back to our caller. */
static void call_handler_sub_803E234(u32 handler, u32 table, u32 table_offset) {
    u32 overflow = OVERFLOW_FLAG() ? 1 : 0;

    R0 = handler;
    R1 = table;
    /* This addition never carries and reproduces the old V: 0 + 0, or 0x7FFFFFFF + 1. */
    SET_FLAGS_ADD(overflow * 0x7FFFFFFFu, overflow);
    SET_FLAGS_NZ(table_offset);
    GUEST_CALL_ADDR(handler);
}

/* Run the handler selected by the record's index byte. */
static void dispatch_by_index(Rec_dispatch_by_index_record *record) {
    u32 table_offset = record->unk_02 * 4;
    u32 handler = off_803E248[table_offset / sizeof(*off_803E248)];

    call_handler_sub_803E234(handler, A_off_803E248, table_offset);
}

/* battle_linkStateSubDispatch_803E234(r6 = record); all results are whatever the chosen handler leaves behind. */
Next battle_linkStateSubDispatch_803E234(void) {
    dispatch_by_index(G(Rec_dispatch_by_index_record, R6));
    RETURN_TO_CALLER();
}

/* ── battle_linkStateReturnZero_803E260 ── */
/* battle_linkStateReturnZero_803E260: returns 0 to its caller. */
u32 return_zero(void) {
    return 0;
}

/* battle_linkStateReturnZero_803E260(lr) -> r0 = 0 */
Next battle_linkStateReturnZero_803E260(void) {
    R0 = return_zero();
    RETURN_TO_CALLER();
}

/* ── link_dispatchRecordCheck_803E268 ── */
LinkHandshakeResult check_link_handshake(Rec_check_link_handshake_destination *destination,
                                         const LinkHandshakePackets *packets, LinkState *linkState, u32 playerCount);
RecordCheck check_link_record(const u16 *record, u32 column_count, LinkState *link);

/* The state byte is a byte offset into the two-entry handler table. */
enum { STATE_CHECK_STAGE0 = 0, STATE_CHECK_STAGE4 = 4 };

/* Run the link record check for the current state and return its result.
 * An unknown state (outside the table) keeps the given remaining and maskOrStride. */
LinkHandshakeResult run_current_state(const LinkHandshakePackets *packets, LinkState *linkState, u32 playerCount,
                                      u32 remaining, u32 maskOrStride) {
    LinkHandshakeResult result = {0, remaining, maskOrStride};

    switch (byte_200F361) {
    case STATE_CHECK_STAGE0:
        result = check_link_handshake((Rec_check_link_handshake_destination *)&eStruct200F360, packets, linkState,
                                      playerCount);
        break;
    case STATE_CHECK_STAGE4: {
        RecordCheck check = check_link_record((const u16 *)packets, playerCount, linkState);
        result.status = check.status;
        result.remaining = check.columns_left;
        result.maskOrStride = check.row_step_or_mask;
        break;
    }
    default: /* out of domain: the table has only two entries */
        break;
    }
    return result;
}

Next link_dispatchRecordCheck_803E268(void) {
    u32 saved4 = R4, saved5 = R5, saved6 = R6, saved7 = R7;
    LinkHandshakeResult result = run_current_state(G(LinkHandshakePackets, R5), G(LinkState, R6), R7, R2, R3);
    R0 = result.status;
    R2 = result.remaining;
    R3 = result.maskOrStride;
    R4 = saved4, R5 = saved5, R6 = saved6, R7 = saved7;
    RETURN_TO_CALLER();
}

/* ── link_checkRecordStage0_803E288 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
LinkStateByteCompare read_link_state_bytes(void);
typedef struct {
    u32 b;
    u32 base;
    bool z;
    bool n;
    bool v;
} call_link_compareStateBytes_result;
/* generated wrapper: link_compareStateBytes calls its typed function read_link_state_bytes directly (C values, no guest registers) */
static inline call_link_compareStateBytes_result call_link_compareStateBytes(void) {
    LinkStateByteCompare result = read_link_state_bytes();
    return (call_link_compareStateBytes_result){
        result.b, result.base, (u32)result.a == (u32)result.b, (s32)((u32)result.a - (u32)result.b) < 0,
        ((((u32)result.a ^ (u32)result.b) & ((u32)result.a ^ ((u32)result.a - (u32)result.b))) >> 31) != 0};
}

u32 link_reset_state_and_init(Rec_init_link_state_link_initState_obj *linkState);
/* generated wrapper: link_resetStateAndInit_803E89C calls its typed function link_reset_state_and_init directly (C values, no guest registers) */
static inline u32 call_link_resetStateAndInit_803E89C_sub_803E288(void) {
    return link_reset_state_and_init(G(Rec_init_link_state_link_initState_obj, A_eLinkState));
}

enum {
    PACKET_ROW_BYTES = 8,
    LINK_COMMAND_HANDSHAKE = 0x60,
    LINK_COMMAND_RESET = 0x62,
    LINK_STATE_AFTER_RESET_REQUEST = 8,
    HANDSHAKE_FIRST_PLAYER_BIT = 0x2000,
    HANDSHAKE_SECOND_PLAYER_BIT = 0x1000,
    ALTERNATE_GAME_ID = 0x4252424A
};

/* Check the players' handshake packets; status is 0 on success or after a reset request, else 1. */
LinkHandshakeResult check_link_handshake(Rec_check_link_handshake_destination *destination,
                                         const LinkHandshakePackets *packets, LinkState *linkState, u32 playerCount) {
    call_link_compareStateBytes_result comparison = call_link_compareStateBytes();

    /* Fail at once if the first link state byte compares greater than the second. */
    if (!comparison.z && comparison.n == comparison.v) {
        return (LinkHandshakeResult){1, comparison.base, PACKET_ROW_BYTES};
    }

    /* Every player must send the handshake command; a reset request restarts the link. */
    s32 remaining = playerCount;
    u32 column = 0;
    do {
        u16 command = packets->Command[column];
        if (command == LINK_COMMAND_RESET) {
            linkState->State = LINK_STATE_AFTER_RESET_REQUEST;
            call_link_resetStateAndInit_803E89C_sub_803E288();
            return (LinkHandshakeResult){0, remaining, PACKET_ROW_BYTES};
        }
        if (command != LINK_COMMAND_HANDSHAKE) {
            return (LinkHandshakeResult){1, remaining, PACKET_ROW_BYTES};
        }
        column++;
    } while (remaining-- > 1);

    /* Validate the player-specific handshake bits. */
    u16 handshake;
    remaining = playerCount;
    column = 0;
    do {
        handshake = packets->Handshake[column];
        u32 playerBits = dword_803E344[column] & handshake;
        if (playerBits != HANDSHAKE_FIRST_PLAYER_BIT && playerBits != HANDSHAKE_SECOND_PLAYER_BIT) {
            return (LinkHandshakeResult){1, remaining, playerBits};
        }
        column++;
    } while (remaining-- > 1);

    /* Keep the last player's handshake halfword. */
    destination->unk_04 = handshake;

    /* Each player's game ID is split across the low and high rows. */
    remaining = playerCount;
    column = 0;
    do {
        u32 gameId = packets->GameIdLow[column];
        u32 gameIdHigh = packets->GameIdHigh[column];
        gameId |= gameIdHigh << 16;
        if (gameId != linkState->Unk_1c && gameId != ALTERNATE_GAME_ID) {
            return (LinkHandshakeResult){1, remaining, PACKET_ROW_BYTES};
        }
        column++;
    } while (remaining-- > 1);

    linkState->Unk_0e = 1;
    return (LinkHandshakeResult){0, remaining, PACKET_ROW_BYTES};
}

Next link_checkRecordStage0_803E288(void) {
    LinkHandshakeResult result = check_link_handshake(G(Rec_check_link_handshake_destination, R4),
                                                      G(LinkHandshakePackets, R5), G(LinkState, R6), R7);
    R0 = result.status;
    R2 = result.remaining;
    R3 = result.maskOrStride;
    RETURN_TO_CALLER();
}

/* ── link_checkRecordStage4_803E34C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 link_reset_state_and_init(Rec_init_link_state_link_initState_obj *linkState);
typedef struct {
    u32 result;
    u32 value;
    bool c;
    bool v;
} call_link_resetStateAndInit_803E89C_result_sub_803E34C;
/* generated wrapper: link_resetStateAndInit_803E89C calls its typed function link_reset_state_and_init directly (C values, no guest registers) */
static inline call_link_resetStateAndInit_803E89C_result_sub_803E34C call_link_resetStateAndInit_803E89C_sub_803E34C(
    void) {
    u32 result = link_reset_state_and_init(G(Rec_init_link_state_link_initState_obj, A_eLinkState));
    return (call_link_resetStateAndInit_803E89C_result_sub_803E34C){result, A_eLinkState, false, false};
}

/* link_checkRecordStage4_803E34C: 0803E34C-0803E40C THUMB, bn6f asm03_1_1.s:11405
 * Checks a received record, a table of halfword columns in rows 8 bytes apart, against the
 * link state block. Returns 0 on success or after a reset marker, and 1 when a check fails.
 *
 * Known gap: the original's bl to link_resetStateAndInit leaves its own return address
 * (0x0803E3FD) as the link address on the reset path, but the function then pops the saved
 * entry address and returns there. This port reports the entry address for that path. */

enum {
    ROW_BYTES = 8, /* distance between two rows of the record */
    ROW_HALFWORDS = ROW_BYTES / 2,

    MARKER_ROW = 0,
    FLAG_ROW = 1,
    KEY_ROW = 2,          /* rows 2 and 3 hold the low and high key halves */
    FIRST_SAVED_ROW = 4,  /* rows 4 and 5 */
    SECOND_SAVED_ROW = 6, /* rows 6 and 7 */
    SAVED_COLUMN = 1,

    MARK_NORMAL = 0x60,          /* per-column marker that lets the scan continue */
    MARK_RESET = 0x62,           /* marker that resets the link */
    REQUIRED_FLAG_BITS = 0x1010, /* each flag entry needs at least one of these bits */
    MATCH_WORD = 0x4252424A,     /* key accepted in place of the link's own */

    LINK_STATE_RESET_link_checkRecordStage4_803E34C = 8,
    LINK_STATE_STEP_link_checkRecordStage4_803E34C = 4,
    RECORD_PASSED_MARK = 2,

    CHECK_PASSED = 0,
    CHECK_FAILED = 1
};

/* The halfwords of one column in two adjacent rows form a 32-bit value, low half first. */
static u32 read_column_word(const u16 *upper) {
    return upper[0] | (upper[ROW_HALFWORDS] << 16);
}

RecordCheck check_link_record(const u16 *record, u32 column_count, LinkState *link) {
    const u16 *column;
    u32 remaining, key, second_word, state;

    /* Pass 1: each marker must be MARK_NORMAL; MARK_RESET resets the link. */
    column = record;
    remaining = column_count;
    do {
        u32 mark = column[MARKER_ROW * ROW_HALFWORDS];
        if (mark == MARK_RESET) {
            link->State = LINK_STATE_RESET_link_checkRecordStage4_803E34C;
            call_link_resetStateAndInit_803E89C_sub_803E34C();
            return (RecordCheck){CHECK_PASSED, remaining, ROW_BYTES};
        }
        if (mark != MARK_NORMAL) {
            return (RecordCheck){CHECK_FAILED, remaining, ROW_BYTES};
        }
        column++;
    } while ((s32)remaining-- > 1);

    /* Pass 2: each entry of the flag row must have a required bit. */
    column = record;
    remaining = column_count;
    do {
        if ((column[FLAG_ROW * ROW_HALFWORDS] & REQUIRED_FLAG_BITS) == 0) {
            return (RecordCheck){CHECK_FAILED, remaining, REQUIRED_FLAG_BITS};
        }
        column++;
    } while ((s32)remaining-- > 1);

    /* Pass 3: each key word must equal the link's word or MATCH_WORD. */
    column = record;
    remaining = column_count;
    do {
        key = read_column_word(&column[KEY_ROW * ROW_HALFWORDS]);
        if (key != link->Unk_1c && key != MATCH_WORD) {
            return (RecordCheck){CHECK_FAILED, remaining, ROW_BYTES};
        }
        column++;
    } while ((s32)remaining-- > 1);

    /* Success: keep two words of the record, advance the link state and mark it passed. */
    column = &record[SAVED_COLUMN];
    ((Rec_sync_battle_object_obj *)link)->unk_20 = read_column_word(&column[FIRST_SAVED_ROW * ROW_HALFWORDS]);
    second_word = read_column_word(&column[SECOND_SAVED_ROW * ROW_HALFWORDS]);
    link->Unk_40 = second_word;
    state = ((Rec_sync_battle_object_obj *)link)->unk_01 + LINK_STATE_STEP_link_checkRecordStage4_803E34C;
    ((Rec_sync_battle_object_obj *)link)->unk_01 = state;
    link->State = state;
    link->Unk_0e = RECORD_PASSED_MARK;

    return (RecordCheck){CHECK_PASSED, remaining, ROW_BYTES};
}

/* link_checkRecordStage4_803E34C(r5 = record, r6 = link state, r7 = column count) -> r0, r2, r3 */
Next link_checkRecordStage4_803E34C(void) {
    RecordCheck check = check_link_record(G(u16, R5), R7, G(LinkState, R6));
    R0 = check.status;
    R2 = check.columns_left;
    R3 = check.row_step_or_mask;
    RETURN_TO_CALLER();
}

/* ── link_dispatchByByte1_803E40C ── */
/* register form: calls a code address read from a table, so the target is only known at run time.
 * Sets the registers the original sets before its `mov lr, pc; bx r0`. The original pushes r4 on
 * entry and pops it on return, so the caller's r4 is saved here and written back after the call. */
static void call_status_handler(u32 handler, u32 table_base, u32 struct_ptr) {
    u32 saved_r4 = R4;
    R0 = handler;
    R1 = table_base;
    R4 = struct_ptr;
    GUEST_CALL_ADDR(handler);
    R4 = saved_r4;
}

/* Calls the handler selected by byte_200F361: the table at off_803E424 is indexed by the
 * raw byte (not scaled by 4), as the original's `ldr r0, [r1, r0]` does. */
void call_selected_handler_link_dispatchByByte1_803E40C(void) {
    u32 index = LD8(A_byte_200F361);
    u32 handler = LD32(A_off_803E424 + index);
    call_status_handler(handler, A_off_803E424, A_eStruct200F360);
}

/* link_dispatchByByte1_803E40C: 0803E40C-0803E428 THUMB, bn6f asm03_1_1.s:11514
 *   inputs:  nz c v r2 r3 r5 r6 r7 r8 r9 r10 r11 r12 lr
 *   outputs: nz c v r0 r1 r2 r3 r4 r5 r6 r7 r8 r9 r10 r11 r12 lr
 *   clobbers: -
 *   preserved: r4 r5 r6 r7 */
Next link_dispatchByByte1_803E40C(void) {
    call_selected_handler_link_dispatchByByte1_803E40C();
    RETURN_TO_CALLER();
}

/* ── link_checkSlotDataAndAdvance_803E428 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TimerEnableRead read_timer_enable_flag(u8 index);
typedef struct {
    u32 flag_value;
    u32 table_address;
} call_battle_getTimerEnableFlag_result_sub_803E428;
/* generated wrapper: battle_getTimerEnableFlag calls its typed function read_timer_enable_flag directly (C values, no guest registers) */
static inline call_battle_getTimerEnableFlag_result_sub_803E428 call_battle_getTimerEnableFlag_sub_803E428(u32 index) {
    TimerEnableRead result = read_timer_enable_flag((u8)index);
    return (call_battle_getTimerEnableFlag_result_sub_803E428){result.flag_value, result.table_address};
}

u32 slot_timer_enabled(u32 slot);
/* generated wrapper: link_isSlotTimerEnabled_803E78C calls its typed function slot_timer_enabled directly (C values, no guest registers) */
static inline bool call_link_isSlotTimerEnabled_803E78C_sub_803E428(u32 slot) {
    u32 result = slot_timer_enabled(slot);
    return result == 0;
}

u32 scan_enabled_slots(u32 base);

u32 link_reset_state_and_init(Rec_init_link_state_link_initState_obj *linkState);
typedef struct {
    u32 result;
    LinkState *value;
} call_link_resetStateAndInit_803E89C_result_sub_803E428;
/* generated wrapper: link_resetStateAndInit_803E89C calls its typed function link_reset_state_and_init directly (C values, no guest registers) */
static inline call_link_resetStateAndInit_803E89C_result_sub_803E428 call_link_resetStateAndInit_803E89C_sub_803E428(
    void) {
    u32 result = link_reset_state_and_init(G(Rec_init_link_state_link_initState_obj, A_eLinkState));
    return (call_link_resetStateAndInit_803E89C_result_sub_803E428){result, &eLinkState};
}

/* Check the link data received from every player slot and, if consistent, latch it.
 * The buffer holds rows of one u16 per slot. */
enum {
    LINK_CHECK_OK = 0,
    LINK_CHECK_NOT_READY = 1,
    LINK_CHECK_DESYNC = 2,

    LINK_ROW_SLOTS = 4,
    LINK_ROW_BYTES = LINK_ROW_SLOTS * sizeof(u16),

    ROW_COMMAND = 0,
    ROW_MODE_ID = 1,
    ROW_WORD_LOW = 2,
    ROW_WORD_HIGH = 3,
    ROW_FIRST_LATCH_LOW = 4,
    ROW_FIRST_LATCH_HIGH = 5,
    ROW_SECOND_LATCH_LOW = 6,
    ROW_SECOND_LATCH_HIGH = 7,

    REQUIRED_READY_SLOTS = 2,
    COMMAND_DATA = 0x60,
    COMMAND_RESET = 0x62,
    LINK_STATE_RESET = 8,
    LINK_STATE_STEP = 4,
    LINK_LATCHED_UNK_0E = 2
};

/* layout as this function uses it */

/* layout as this function uses it: the gap of LinkState that starts at its pad_20 */
typedef struct {
    u32 FirstLatchedWord;
    u8 pad_04[0xC];
    u32 unk_10;
} LinkLatchGap;

static LinkCheckResult_sub_803E428 link_check_result(u32 status, u32 detail, u32 slot, u32 compared) {
    LinkCheckResult_sub_803E428 result = {status, detail, slot, compared};
    return result;
}

LinkCheckResult_sub_803E428 link_check_received_data(u32 bufferAddress, const LinkReceiveBuffer *buffer,
                                                     LinkState *linkState, u32 slotCount, u32 entrySlot) {
    u32 slot = 0;
    u32 readyCount = 0;
    u32 timerTableAddress;
    u32 rowOffset;
    bool resetRequested = false;

    /* every slot must have a nonzero timer flag, and exactly two must be 1 */
    do {
        call_battle_getTimerEnableFlag_result_sub_803E428 timer = call_battle_getTimerEnableFlag_sub_803E428(slot);
        timerTableAddress = timer.table_address;
        if (timer.flag_value == 1) {
            readyCount++;
        }
        if (timer.flag_value == 0) {
            return link_check_result(LINK_CHECK_NOT_READY, timerTableAddress, entrySlot, LINK_ROW_BYTES);
        }
        slot++;
    } while ((s32)slot < (s32)slotCount);

    if (readyCount != REQUIRED_READY_SLOTS) {
        return link_check_result(LINK_CHECK_NOT_READY, timerTableAddress, entrySlot, LINK_ROW_BYTES);
    }

    /* command row: each enabled slot sends the data command, or the reset command to request a reset */
    slot = 0;
    rowOffset = ROW_COMMAND * LINK_ROW_BYTES;
    do {
        if (!call_link_isSlotTimerEnabled_803E78C_sub_803E428(slot + 1)) {
            u32 command = buffer->rows[ROW_COMMAND][slot];
            if (command == COMMAND_RESET) {
                resetRequested = true;
                break;
            }
            if (command != COMMAND_DATA) {
                return link_check_result(LINK_CHECK_NOT_READY, rowOffset, slot, LINK_ROW_BYTES);
            }
        }
        slot++;
    } while ((s32)slot < (s32)slotCount);

    if (resetRequested) {
        /* reset the link, then carry on with the mode id check from this slot */
        call_link_resetStateAndInit_803E89C_result_sub_803E428 reset;
        linkState->State = LINK_STATE_RESET;
        reset = call_link_resetStateAndInit_803E89C_sub_803E428();
        rowOffset = reset.result;
        linkState = reset.value;
    } else {
        /* word rows: each enabled slot's word must match ours */
        slot = 0;
        rowOffset = ROW_WORD_LOW * LINK_ROW_BYTES;
        do {
            if (!call_link_isSlotTimerEnabled_803E78C_sub_803E428(slot + 1)) {
                u32 low = buffer->rows[ROW_WORD_LOW][slot];
                u32 high = buffer->rows[ROW_WORD_HIGH][slot];
                u32 received = low | (high << 16);
                if (received != linkState->Unk_1c) {
                    return link_check_result(LINK_CHECK_NOT_READY, rowOffset, slot, LINK_ROW_BYTES);
                }
            }
            slot++;
        } while ((s32)slot < (s32)slotCount);

        slot = 0;
        rowOffset = ROW_MODE_ID * LINK_ROW_BYTES;
    }

    /* mode id row: each enabled slot's halfword must match ours */
    do {
        if (!call_link_isSlotTimerEnabled_803E78C_sub_803E428(slot + 1)) {
            /* counted in halfwords from the start of the buffer, so it may run into later rows */
            u32 index = rowOffset / sizeof(u16) + slot;
            u32 received = buffer->rows[index / LINK_ROW_SLOTS][index % LINK_ROW_SLOTS];
            u32 expected = linkState->LinkModeId;
            if (received != expected) {
                return link_check_result(LINK_CHECK_DESYNC, rowOffset, slot, expected);
            }
        }
        slot++;
    } while ((s32)slot < (s32)slotCount);

    /* latch the two words sent by the other enabled slot */
    LinkLatchGap *latch = (LinkLatchGap *)linkState->pad_20;
    u32 column = (scan_enabled_slots(bufferAddress) - bufferAddress) / sizeof(u16);
    u32 low = buffer->rows[ROW_FIRST_LATCH_LOW][column];
    u32 high = buffer->rows[ROW_FIRST_LATCH_HIGH][column];
    latch->FirstLatchedWord = low | (high << 16);

    column = (scan_enabled_slots(bufferAddress) - bufferAddress) / sizeof(u16);
    low = buffer->rows[ROW_SECOND_LATCH_LOW][column];
    high = buffer->rows[ROW_SECOND_LATCH_HIGH][column];
    linkState->Unk_40 = low | (high << 16);

    /* advance the state */
    Rec_init_link_state_link_initState_obj *initView = (Rec_init_link_state_link_initState_obj *)linkState;
    u32 nextState = initView->unk_01 + LINK_STATE_STEP;
    initView->unk_01 = nextState;
    linkState->State = nextState;
    linkState->Unk_0e = LINK_LATCHED_UNK_0E;
    *(u16 *)&linkState->Unk_1c = 0; /* only the low halfword is cleared */
    latch->unk_10 = 0;

    return link_check_result(LINK_CHECK_OK, high << 16, slot, LINK_ROW_BYTES);
}

/* link_checkSlotDataAndAdvance_803E428(r5 = receive buffer, r6 = link state, r7 = slot count) -> r0 = status */
Next link_checkSlotDataAndAdvance_803E428(void) {
    u32 entryR6 = R6;
    LinkCheckResult_sub_803E428 result =
        link_check_received_data(R5, G(LinkReceiveBuffer, R5), G(LinkState, R6), R7, R2);
    R0 = result.status;
    R1 = result.r1, R2 = result.r2, R3 = result.r3;
    R6 = entryR6;
    RETURN_TO_CALLER();
}

/* ── link_dispatchByByte1_803E548 ── */
/* Call the handler at `handler` through a code address, as the original's `mov lr, pc; bx r0` does.
 * The handler is entered with r0 = its address, r1 = the table base and r4 = the struct base.
 * register form: the handler reads these registers directly. r4 is restored afterwards because the
 * original's `pop {r4-r7,pc}` gives back the caller's r4. */
static void call_handler_at(u32 handler, u32 table_base, u32 struct_base) {
    u32 saved_r4 = R4;
    R0 = handler;
    R1 = table_base;
    R4 = struct_base;
    GUEST_CALL_ADDR(handler);
    R4 = saved_r4;
}

/* Run the handler selected by the byte at eStruct200F360+1. That byte is used as a raw
 * byte offset into the handler table at off_803E560 (the original's ldr [r1,r0] does not scale it). */
void run_selected_handler_link_dispatchByByte1_803E548(void) {
    u32 selector = LD8(A_eStruct200F360 + 1);
    u32 handler = off_803E560[selector / sizeof(*off_803E560)];
    call_handler_at(handler, A_off_803E560, A_eStruct200F360);
}

/* link_dispatchByByte1_803E548: calls the selected handler and returns to the caller.
 * Outputs are whatever the handler leaves; r4-r7 are restored as the original does on return. */
Next link_dispatchByByte1_803E548(void) {
    run_selected_handler_link_dispatchByByte1_803E548();
    RETURN_TO_CALLER();
}

/* ── link_dispatchStateByte2_803E564 ── */
/* register form: the state handler is called through a table address and receives
 * what the dispatch leaves behind: r0 = its own address, r1 = the table, and the
 * flags of `lsl r0, r0, #2` (N/Z of the offset, C clear, V as on entry). A handler
 * may leave any of these untouched for this function's callers. */
static void call_state_handler_sub_803E564(u32 handler, u32 table, u32 tableOffset) {
    /* Clear C while keeping V: 0x7FFFFFFF + 1 overflows without carry, 0 + 0 does neither. */
    u32 addend = OVERFLOW_FLAG() ? 1 : 0;

    SET_FLAGS_ADD(addend * 0x7FFFFFFF, addend);
    SET_FLAGS_NZ(tableOffset);
    R0 = handler;
    R1 = table;
    GUEST_CALL_ADDR(handler);
}

/* Run the handler for the object's current state (byte at +2). */
static void run_object_state(Rec_run_object_state_object *object) {
    u32 tableOffset = object->unk_02 * 4;
    u32 handler = off_803E578[tableOffset / sizeof(*off_803E578)];

    call_state_handler_sub_803E564(handler, A_off_803E578, tableOffset);
}

/* link_dispatchStateByte2_803E564(r6 = object): all results are whatever the state handler leaves. */
Next link_dispatchStateByte2_803E564(void) {
    run_object_state(G(Rec_run_object_state_object, R6));
    RETURN_TO_CALLER();
}

/* ── link_returnZeroHandler_803E590 ── */
/* Returns 0. The original pushes r4-r7 and lr, sets r0 = 0, then pops r4-r7 and
 * returns through lr, so r4-r7 end unchanged and the only result is r0 = 0. */
static u32 zero_result(void) {
    return 0;
}

Next link_returnZeroHandler_803E590(void) {
    R0 = zero_result();
    RETURN_TO_CALLER();
}

/* ── link_receiveChecksummedBlock_803E598 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void copy_and_checksum_bytes(u8 *dst_base, Rec_copy_and_checksum_bytes_checksum_ptr *checksum_ptr, u8 *src_base,
                             u32 dst_offset);
typedef struct {
    u32 dst_base;
    Rec_copy_and_checksum_bytes_checksum_ptr *checksum_ptr;
    u32 src_base;
    LinkState *link;
    u32 dst_offset;
} call_e_updateChecksumCopy2_result;
/* generated wrapper: e_updateChecksumCopy2 calls its typed function copy_and_checksum_bytes directly (C values, no guest registers) */
static inline call_e_updateChecksumCopy2_result call_e_updateChecksumCopy2(
    u8 *dst_base, Rec_copy_and_checksum_bytes_checksum_ptr *checksum_ptr, u8 *src_base, LinkState *r6, u32 dst_offset) {
    copy_and_checksum_bytes(dst_base, checksum_ptr, src_base, dst_offset);
    return (call_e_updateChecksumCopy2_result){(u32)(uintptr_t)dst_base, checksum_ptr, (u32)(uintptr_t)src_base, r6,
                                               dst_offset};
}

enum {
    PACKET_START_MARKER = 0x61,
    CHUNK_BYTES = 0xE, /* bytes taken from each packet */
    BYTES_PER_COPY = 2,
    SOURCE_STRIDE = 8, /* distance between the byte pairs in a packet */
    BLOCK_DONE_STATUS = 8,
    BLOCK_DONE_UNK_0E = 4,
    CHECKSUM_MISMATCH = 0x20
};

/* layout as this function uses it: an incoming packet */
typedef struct {
    u8 pad_00[2];
    u16 Marker; /* 0x02: start marker of a transfer */
    u8 pad_04[6];
    u8 Data[]; /* 0x0A: first byte pair of the chunk */
} LinkBlockPacket;

/* layout as this function uses it: the block receive fields in gaps of LinkState */
typedef struct {
    u8 pad_00[1];
    u8 Status; /* 0x01 */
    u8 pad_02[0x1E];
    u32 BlockSize; /* 0x20 */
    u8 pad_24[4];
    u32 ReceivedBytes; /* 0x28 */
    u8 pad_2C[0xC];
    u8 *DestBuffer; /* 0x38 */
} LinkBlockFields;

typedef struct {
    u32 status;
    u32 markerOrBuffer;
    u32 stride;
} ReceiveResult;

/* Receive one chunk of a block transfer into the destination buffer and add it to the checksum.
 * The status is CHECKSUM_MISMATCH if the finished transfer fails its checksum, else 0. */
static ReceiveResult receive_transfer_chunk(u32 marker, u32 stride, LinkBlockPacket *packet, LinkState *link) {
    LinkBlockFields *block = (LinkBlockFields *)link;
    Rec_copy_and_checksum_bytes_checksum_ptr *checksum = (Rec_copy_and_checksum_bytes_checksum_ptr *)&eStruct200F360;
    ReceiveResult result;
    u8 *source;
    u32 offset, total, expected, actual;
    s32 remaining;

    result.status = 0;
    result.markerOrBuffer = marker;
    result.stride = stride;

    if (eStruct200F360 != 0) {
        return result;
    }

    if (byte_200F362 == 0) {
        /* wait for the start marker, then reset the checksum and write offset */
        result.markerOrBuffer = packet->Marker;
        if (result.markerOrBuffer != PACKET_START_MARKER) {
            return result;
        }
        byte_200F362 = 1;
        dword_200F368 = 0;
        block->ReceivedBytes = 0;
    }

    u8 *buffer = block->DestBuffer;
    result.markerOrBuffer = (uintptr_t)buffer;
    offset = block->ReceivedBytes;
    source = packet->Data;
    remaining = CHUNK_BYTES;
    do {
        call_e_updateChecksumCopy2(buffer, checksum, source, link, offset);
        source += SOURCE_STRIDE;
        offset += BYTES_PER_COPY;
        remaining -= BYTES_PER_COPY;
    } while (remaining != 0);
    result.stride = SOURCE_STRIDE;

    block->ReceivedBytes = offset;
    total = block->BlockSize;
    if ((s32)offset < (s32)total) {
        return result;
    }

    /* whole transfer received: verify the checksum */
    expected = link->Unk_40;
    actual = dword_200F368;
    block->Status = BLOCK_DONE_STATUS;
    link->Unk_0e = BLOCK_DONE_UNK_0E;
    if (expected != actual) {
        result.status = CHECKSUM_MISMATCH;
    }
    return result;
}

/* link_receiveChecksummedBlock_803E598(r5 = packet, r6 = link state) -> r0, r2, r3 */
Next link_receiveChecksummedBlock_803E598(void) {
    ReceiveResult result = receive_transfer_chunk(R2, R3, G(LinkBlockPacket, R5), G(LinkState, R6));
    R0 = result.status;
    R2 = result.markerOrBuffer;
    R3 = result.stride;
    RETURN_TO_CALLER();
}

/* ── e_updateChecksumCopy2 ── */
/* Copies the two bytes at src_base[0..1] into dst_base[dst_offset..] and adds each
 * byte into the running 32-bit checksum stored at checksum_ptr + 8.
 * The original's first load of [r6,#0x28] and its tst are dead: r0 is overwritten
 * before use, and the struct pointer in r6 is not needed. */
#define CHECKSUM_COPY_BYTES 2

void copy_and_checksum_bytes(u8 *dst_base, Rec_copy_and_checksum_bytes_checksum_ptr *checksum_ptr, u8 *src_base,
                             u32 dst_offset) {
    for (u32 i = 0; i < CHECKSUM_COPY_BYTES; i++) {
        u8 byte = src_base[i];
        dst_base[dst_offset + i] = byte;
        checksum_ptr->unk_08 = checksum_ptr->unk_08 + byte;
    }
}

/* Register-level entry point: the original restores r0-r7 with its pop, so only
 * memory changes are visible to callers. */
Next e_updateChecksumCopy2(void) {
    copy_and_checksum_bytes(G(u8, R2), G(Rec_copy_and_checksum_bytes_checksum_ptr, R4), G(u8, R5), R7);
    RETURN_TO_CALLER();
}

/* ── link_receiveChecksummedBlock_803E628 ── */
u32 scan_enabled_slots(u32 base);
u32 select_link_mode(void);
void copy_and_checksum_bytes(u8 *dst_base, Rec_copy_and_checksum_bytes_checksum_ptr *checksum_ptr, u8 *src_base,
                             u32 dst_offset);

enum {
    TRANSFER_START_COMMAND = 0x61,
    PACKET_HEADER_SIZE = 8,
    PACKET_GROUP_SIZE = 8,
    PACKET_PAYLOAD_SIZE = 14,
    BYTES_PER_COPY_link_receiveChecksummedBlock_803E628 = 2,
    CHECKSUM_ERROR = 0x20,
    STATE_BLOCK_RECEIVED = 8,
    BLOCK_RECEIVED_TIMER = 4
};

/* Block transfer fields that lie in the padding of LinkState; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x1];
    u8 TaskState; /* 0x01 */
    u8 pad_02[0x1E];
    u32 Size; /* 0x20: total bytes to receive */
    u8 pad_24[0x4];
    u32 Received; /* 0x28: bytes received so far */
    u8 pad_2C[0xC];
    u8 *DestMode0;     /* 0x38: destination address when the link mode selector is 0 */
    u8 *DestOtherMode; /* 0x3C: destination address otherwise */
} LinkBlockTransfer;

typedef struct {
    u32 status;
    u32 count_or_checksum; /* payload counter, or the running checksum once the transfer is complete */
    u32 command_or_status; /* the ignored command, or the status */
    u32 source_stride;     /* unchanged if the packet was ignored */
} ReceiveStepResult;

/* Receive one packet of a link data transfer.
 * Returns status 0x20 if the finished transfer fails its checksum, else 0.
 * The previous count and stride are handed back unchanged when the packet is ignored. */
static ReceiveStepResult receive_transfer_packet(u16 *buffer, LinkState *link, u32 previousCount, u32 previousStride) {
    ReceiveStepResult result;
    u32 bufferAddress = (uintptr_t)buffer;
    /* the halfword of the other player's slot within the buffer */
    u16 *packet = buffer + (scan_enabled_slots(bufferAddress) - bufferAddress) / sizeof(u16);
    Rec_copy_and_checksum_bytes_checksum_ptr *checksum = (Rec_copy_and_checksum_bytes_checksum_ptr *)&eStruct200F360;
    LinkBlockTransfer *block = (LinkBlockTransfer *)link;
    u32 offset, status, countOrChecksum;
    u8 *dest, *source;
    s32 bytesLeft;

    if (byte_200F362 == 0) {
        /* Not receiving yet: ignore everything but the start packet. */
        u32 command = *packet;
        if (command != TRANSFER_START_COMMAND) {
            result.status = 0;
            result.count_or_checksum = previousCount;
            result.command_or_status = command;
            result.source_stride = previousStride;
            return result;
        }
        byte_200F362 = 1;
        dword_200F368 = 0; /* running checksum */
        block->Received = 0;
    }

    if (select_link_mode() != 0) {
        dest = block->DestOtherMode;
    } else {
        dest = block->DestMode0;
    }

    offset = block->Received;
    source = (u8 *)packet + PACKET_HEADER_SIZE;

    /* Copy the payload a halfword at a time, updating the checksum. */
    for (bytesLeft = PACKET_PAYLOAD_SIZE; bytesLeft != 0;
         bytesLeft -= BYTES_PER_COPY_link_receiveChecksummedBlock_803E628) {
        copy_and_checksum_bytes(dest, checksum, source, offset);
        source += PACKET_GROUP_SIZE; /* same halfword slot of the next group */
        offset += BYTES_PER_COPY_link_receiveChecksummedBlock_803E628;
    }
    block->Received = offset;

    status = 0;
    countOrChecksum = bytesLeft;
    if ((s32)offset >= (s32)block->Size) {
        /* Transfer complete: verify it and move the task on. */
        u32 expected = link->Unk_40;
        countOrChecksum = checksum->unk_08;
        if (expected != countOrChecksum) {
            status = CHECKSUM_ERROR;
        }
        block->TaskState = STATE_BLOCK_RECEIVED;
        link->Unk_0e = BLOCK_RECEIVED_TIMER;
    }

    result.status = status;
    result.count_or_checksum = countOrChecksum;
    result.command_or_status = status;
    result.source_stride = PACKET_GROUP_SIZE;
    return result;
}

/* link_receiveChecksummedBlock_803E628(r5 = packet buffer, r6 = transfer task) -> r0 = status */
Next link_receiveChecksummedBlock_803E628(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR7 = R7;
    ReceiveStepResult result = receive_transfer_packet(G(u16, R5), G(LinkState, R6), R1, R3);
    R0 = result.status, R1 = result.count_or_checksum;
    R2 = result.command_or_status, R3 = result.source_stride;
    R4 = savedR4, R5 = savedR5, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── link_enterLoc803E6A4_803E69C ── */
/* link_enterLoc803E6A4_803E69C: push {r4-r7,lr}; nop; b loc_803E6A4
 *
 * A tail branch into loc_803E6A4. The push builds the frame that the target pops
 * on return, so the target's return goes straight to the original caller. The nop
 * does nothing and is dropped.
 *
 * Open problems:
 * - loc_803E6A4 has no A_ macro in this port, so its address is written as a literal.
 *   Confirm the Thumb address and bit convention against GUEST_CALL_ADDR.
 * - The branch is made through a call helper, which the checker treats as clobbering
 *   r8-r12. The original's target may change those too, but this port cannot restore
 *   them after a jump that never returns. The checker will likely still flag r8-r12
 *   until loc_803E6A4 is ported and its effects are known.
 * - The frame layout assumes the target pops {r4-r7,pc} exactly as the push left it. */

/* Push r4-r7 and lr onto the guest stack for loc_803E6A4 to pop.
 * register form: the frame is written to the guest stack at SP, so SP is moved directly. */
static void push_tail_frame(u32 r4, u32 r5, u32 r6, u32 r7, u32 lr) {
    SP -= 20;
    ST32(SP, r4);
    ST32(SP + 4, r5);
    ST32(SP + 8, r6);
    ST32(SP + 12, r7);
    ST32(SP + 16, lr);
}

/* Jump to loc_803E6A4 by address. The target returns to the caller through the pushed frame,
 * so control does not come back here.
 * register form: a Thumb tail jump with no C equivalent until loc_803E6A4 is ported. */
static void tail_jump_to_loc_803E6A4(void) {
    GUEST_CALL(loc_803E6A4);
}

/* r4-r8 and lr are inputs. The frame is pushed, then control moves to loc_803E6A4. */
Next link_enterLoc803E6A4_803E69C(void) {
    push_tail_frame(R4, R5, R6, R7, LR);
    tail_jump_to_loc_803E6A4();
    RETURN_TO_CALLER();
}

/* ── link_splitSlotHalfwords_803E6A2 ── */
enum {
    LINK_SLOTS = 4,
};

/* One record of the interleaved source: a halfword for each link slot.
 * Layout as this function uses it. */
typedef struct {
    u16 halfword[LINK_SLOTS];
} LinkSlotRecord;

/* Transfer control, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x20];
    u32 ByteCount; /* bytes to write to each destination */
    u8 pad_24[0x14];
    u16 *FirstDest;
    u16 *SecondDest;
} LinkSlotTransfer;

u32 slot_timer_enabled(u32 slot);

typedef struct {
    u32 secondOffset;  /* byte offset of the second slot within a record */
    u32 lastHalfword;  /* last halfword copied */
    u16 *firstDestEnd; /* end of the first destination buffer */
    u32 lastRemaining; /* byte count before the final subtraction (for C/V) */
} LinkSlotCopyResult;

/* Pick two link slots with an enabled timer, then split their halfwords out of
 * the interleaved source into the two destination buffers of the transfer. */
static LinkSlotCopyResult copy_enabled_link_slots(const LinkSlotRecord *src, LinkSlotTransfer *transfer) {
    LinkSlotCopyResult result;
    u32 firstSlot = 0;
    u32 secondSlot = 0;
    bool foundFirst = false;

    /* The first enabled slot feeds buffer 1; the last of any others feeds buffer 2. */
    for (u32 slot = 0; slot < LINK_SLOTS; slot++) {
        if (slot_timer_enabled(slot + 1) == 0) { /* slot numbers are 1-based */
            continue;
        }
        if (!foundFirst) {
            firstSlot = slot;
            foundFirst = true;
        } else {
            secondSlot = slot;
        }
    }

    u16 *firstDest = transfer->FirstDest;
    u16 *secondDest = transfer->SecondDest;
    u32 remaining = transfer->ByteCount;
    u32 halfword;
    u32 before;

    /* Always copies at least one halfword to each buffer. */
    do {
        *firstDest = src->halfword[firstSlot];
        halfword = src->halfword[secondSlot];
        *secondDest = halfword;
        src++;
        firstDest++;
        secondDest++;
        before = remaining;
        remaining -= sizeof(u16);
    } while ((s32)before > (s32)sizeof(u16));

    result.secondOffset = secondSlot * sizeof(u16);
    result.lastHalfword = halfword;
    result.firstDestEnd = firstDest;
    result.lastRemaining = before;
    return result;
}

/* link_splitSlotHalfwords_803E6A2(r5 = interleaved source, r6 = transfer control) -> r0 = 0 */
Next link_splitSlotHalfwords_803E6A2(void) {
    LinkSlotCopyResult result = copy_enabled_link_slots(G(LinkSlotRecord, R5), G(LinkSlotTransfer, R6));
    R0 = 0;
    R2 = result.lastHalfword;
    R3 = (u32)(uintptr_t)result.firstDestEnd;
    RETURN_TO_CALLER();
}

/* Entry after the push: the jumping function already saved r4-r7 and lr. */
Next loc_803E6A4(void) {
    LinkSlotCopyResult result = copy_enabled_link_slots(G(LinkSlotRecord, R5), G(LinkSlotTransfer, R6));
    R0 = 0;
    R1 = result.secondOffset;
    R2 = result.lastHalfword;
    R3 = (u32)(uintptr_t)result.firstDestEnd;
    SET_FLAGS_CMP(result.lastRemaining, 2);
    SET_FLAGS_NZ(0);
    RETURN_POP_FRAME(1u << 4 | 1u << 5 | 1u << 6 | 1u << 7);
}

/* ── link_waitSlotsMarker62ThenCountdown_803E6F8 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 slot_timer_enabled(u32 slot);
/* generated wrapper: link_isSlotTimerEnabled_803E78C calls its typed function slot_timer_enabled directly (C values, no guest registers) */
static inline bool call_link_isSlotTimerEnabled_803E78C_sub_803E6F8(u32 slot) {
    u32 result = slot_timer_enabled(slot);
    return result == 0;
}

#define SLOT_WAIT_VALUE             0x62 /* an enabled slot must hold this to count as ready */
#define SLOT_VALUE_SIZE             2    /* bytes per slot value (u16) */
#define LINK_SLOT_COUNT_sub_803E6F8 4

/* The part of the link state used by the slot wait, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x8];
    u8 AllReady; /* set once every slot has passed the check */
    u8 pad_09[0x3];
    u16 Timer; /* counts down after all slots are ready */
} LinkSlotWait_sub_803E6F8;

/* Check the link slots (once, until they have all passed), then tick the delay timer.
 * A slot passes if its timer is disabled or its value is SLOT_WAIT_VALUE.
 * The three "left" out-parameters receive what the check loop leaves behind for the
 * caller; they are not touched if the slots had already passed. */
static void wait_for_link_slots(const u16 *values, u32 valuesAddr, LinkState *state, u32 remaining, u32 *leftEntryCount,
                                u32 *leftValueAddr, u32 *leftTableSize) {
    LinkSlotWait_sub_803E6F8 *wait = (LinkSlotWait_sub_803E6F8 *)state;

    if (wait->AllReady == 0) {
        u32 slot = 1;

        *leftTableSize = SLOT_VALUE_SIZE * LINK_SLOT_COUNT_sub_803E6F8;
        *leftEntryCount = LINK_SLOT_COUNT_sub_803E6F8;

        do {
            /* address of this slot's value, left behind for the caller */
            *leftValueAddr = valuesAddr;

            if (!call_link_isSlotTimerEnabled_803E78C_sub_803E6F8(slot)) {
                if (values[slot - 1] != SLOT_WAIT_VALUE) {
                    /* not ready yet: try again next time, without ticking the timer */
                    return;
                }
            }

            slot++;
            valuesAddr += SLOT_VALUE_SIZE;
        } while ((s32)remaining-- > 1);

        wait->AllReady = 1;
    }

    if (wait->Timer != 0) {
        wait->Timer--;
    }
}

Next link_waitSlotsMarker62ThenCountdown_803E6F8(void) {
    wait_for_link_slots(G(u16, R5), R5, G(LinkState, R6), R7, &R1, &R2, &R3);
    R0 = 0;
    RETURN_TO_CALLER();
}

/* ── link_waitSlotsMarker62At20ThenCountdown_803E740 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 slot_timer_enabled(u32 slot);

enum {
    LINK_OFFSET_SCALE = 4, /* factor the marker offset is built with */
    LINK_OFFSET_BASE = 8,  /* scaled by the factor above to give the marker offset */
    LINK_SLOT_DATA = 0x20, /* offset of the checked halfword from the slot data pointer */
    LINK_SLOT_READY = 0x62 /* marker value of a ready slot */
};

typedef struct {
    u32 offsetScale; /* LINK_OFFSET_SCALE once the loop is entered, LINK_SLOT_DATA once a marker was read */
    Rec_LinkSlotWait_checkedData *checkedData; /* slot data of the last slot looked at */
    u32 offsetBase;                            /* LINK_OFFSET_BASE once the loop has been entered */
    u16 *slotData;                             /* advanced by one halfword per slot passed */
    u32 slotsLeft;
    bool carry;    /* of the last comparison made, else as on entry */
    bool overflow; /* of the last comparison made, else as on entry */
} LinkSlotWait;

/* Keep the carry and overflow of the comparison of a with b. */
static void record_compare(LinkSlotWait *result, u32 a, u32 b) {
    result->carry = a >= b;
    result->overflow = (((a ^ b) & (a ^ (a - b))) >> 31) != 0;
}

/* Check the link slots in turn: each one with its slot timer enabled must report ready.
 * Once all have passed, latch that in the state. After that, run down the wait timer.
 * Stops early, without touching the timer, at the first slot that is not ready.
 * The values the slot loop would set are only passed through when it is skipped. */
static LinkSlotWait wait_for_link_slots_sub_803E740(u32 offsetScale, Rec_LinkSlotWait_checkedData *checkedData,
                                                    u32 offsetBase, u16 *slotData,
                                                    Rec_wait_for_link_slots_sub_803E740_state *state, u32 slotsLeft,
                                                    bool carry, bool overflow) {
    LinkSlotWait result = {offsetScale, checkedData, offsetBase, slotData, slotsLeft, carry, overflow};

    if (state->unk_08 == 0) {
        u32 slot = 0;
        bool more;

        result.offsetScale = LINK_OFFSET_SCALE;
        result.offsetBase = LINK_OFFSET_BASE;

        do {
            result.checkedData = (Rec_LinkSlotWait_checkedData *)result.slotData;

            /* slot timers are numbered from 1 */
            if (slot_timer_enabled(slot + 1) != 0) {
                u32 marker = result.checkedData->unk_20;
                result.offsetScale = LINK_SLOT_DATA;
                if (marker != LINK_SLOT_READY) {
                    record_compare(&result, marker, LINK_SLOT_READY);
                    return result;
                }
            }

            slot++;
            result.slotData++;
            more = (s32)result.slotsLeft > 1;
            record_compare(&result, result.slotsLeft, 1);
            result.slotsLeft--;
        } while (more);

        state->unk_08 = 1;
    }

    u32 waitTimer = state->unk_0C;
    if (waitTimer != 0) {
        record_compare(&result, waitTimer, 1);
        state->unk_0C = waitTimer - 1;
    }
    return result;
}

/* link_waitSlotsMarker62At20ThenCountdown_803E740(r5 = slot data, r6 = link state, r7 = slot count) -> r0 = 0, r1-r3, r5, r7, flags */
Next link_waitSlotsMarker62At20ThenCountdown_803E740(void) {
    LinkSlotWait result = wait_for_link_slots_sub_803E740(R1, G(Rec_LinkSlotWait_checkedData, R2), R3, G(u16, R5),
                                                          G(Rec_wait_for_link_slots_sub_803E740_state, R6), R7,
                                                          CARRY_FLAG(), OVERFLOW_FLAG());
    R1 = result.offsetScale, R3 = result.offsetBase;
    R2 = (u32)(uintptr_t)result.checkedData, R5 = (u32)(uintptr_t)result.slotData;
    R7 = result.slotsLeft;
    SET_FLAGS_NZ(R0 = 0);
    cpu.c = result.carry, cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── link_isSlotTimerEnabled_803E78C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
TimerEnableRead read_timer_enable_flag(u8 index);
/* generated wrapper: battle_getTimerEnableFlag calls its typed function read_timer_enable_flag directly (C values, no guest registers) */
static inline u32 call_battle_getTimerEnableFlag(u32 index) {
    return read_timer_enable_flag((u8)index).flag_value;
}

enum { SLOT_TIMER_DISABLED = 2, SLOT_TIMER_UNSET = 0xFF };

/* Link slots are numbered from 1, but timer flags are indexed from 0. */
u32 slot_timer_enabled(u32 slot) {
    u32 timerState = call_battle_getTimerEnableFlag(slot - 1);
    if (timerState == SLOT_TIMER_DISABLED || timerState == SLOT_TIMER_UNSET) {
        return 0;
    }
    return 1;
}

/* Report timer status through the condition flags, preserving all arguments. */
Next link_isSlotTimerEnabled_803E78C(void) {
    u32 entryR0 = R0, entryR1 = R1, entryR2 = R2, entryR3 = R3;
    u32 enabled = slot_timer_enabled(entryR0);
    R0 = entryR0;
    R1 = entryR1;
    R2 = entryR2;
    R3 = entryR3;
    SET_FLAGS_NZ(enabled);
    RETURN_TO_CALLER();
}

/* ── link_getSlotHalfwordByMode ── */
u32 select_link_mode(void);

/* link_getSlotHalfwordByMode: look up a slot's halfword in the link slot table
 * for the current link mode. Modes without an entry report "not found". */

enum {
    SLOT_NOT_FOUND = 0xFF, /* mode table entry of an unsupported mode */
    HALFWORDS_PER_SLOT = 4
};

SlotHalfwordResult slot_halfword_for_mode(u32 slot) {
    u32 mode = select_link_mode();
    u8 byte_offset_in_slot = dword_803E7D4[mode];

    SlotHalfwordResult result;
    if (byte_offset_in_slot == SLOT_NOT_FOUND) {
        result.value = 0;
        result.not_found = 1;
        return result;
    }

    result.value = byte_2009940[slot * HALFWORDS_PER_SLOT + byte_offset_in_slot / sizeof(u16)];
    result.not_found = 0;
    return result;
}

Next link_getSlotHalfwordByMode(void) {
    SlotHalfwordResult result = slot_halfword_for_mode(R0);
    R0 = result.value;
    R1 = result.not_found;
    RETURN_TO_CALLER();
}

/* ── t3_debounceInputValue ── */

#define DEBOUNCE_STABLE_FRAMES 8

/* Feed one raw input sample through the debouncer.
 * Returns the frame count while the input is settling, or the value that
 * the stable slot held before this change (0 when nothing was held before). */
u32 debounce_input_value(u32 input, Rec_debounce_input_value_state *state) {
    u32 frames;

    /* A changed raw value restarts the settle count. */
    if (input != state->unk_14) {
        state->unk_14 = input;
        state->unk_18 = 0;
    }

    frames = state->unk_18;
    if (frames != DEBOUNCE_STABLE_FRAMES) {
        /* Still settling: count this frame and report the count. */
        frames = frames + 1;
        state->unk_18 = frames;
        return frames;
    }

    /* Input has been stable long enough: commit it. */
    if (state->unk_12 == 0) {
        state->unk_16 = input;
        state->unk_10 = input;
        state->unk_12 = input;
        return 0;
    }

    {
        u32 old_stable = state->unk_10;
        state->unk_12 = old_stable;
        state->unk_10 = input;
        state->unk_16 = 0;
        return old_stable;
    }
}

Next t3_debounceInputValue(void) {
    debounce_input_value(R0, G(Rec_debounce_input_value_state, R7));
    RETURN_TO_CALLER();
}

/* ── battle_writeCToR6IfInUseAndState4_803E80C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
CurSubsystemResult check_cur_subsystem_in_use(void);
typedef struct {
    u32 in_use_bit;
    bool z;
} call_IsCurSubsystemInUse_result_sub_803E80C;
/* generated wrapper: IsCurSubsystemInUse calls its typed function check_cur_subsystem_in_use directly (C values, no guest registers) */
static inline call_IsCurSubsystemInUse_result_sub_803E80C call_IsCurSubsystemInUse_sub_803E80C(void) {
    CurSubsystemResult result = check_cur_subsystem_in_use();
    return (call_IsCurSubsystemInUse_result_sub_803E80C){result.in_use_bit, result.is_in_use == 0};
}

enum {
    BATTLE_STATE_INDEX_AWAITING_SUBSYSTEM = 4, /* battle state index at which this check acts */
    DST_STATE_SUBSYSTEM_BUSY = 0xC             /* value written to the caller's state byte */
};

/* If the current subsystem is in use, the battle state index is the awaited one
 * and the returned in-use bit is 0, write the busy state to the byte at dst.
 * Otherwise leave memory alone. */
static void set_state_if_idle(u8 *dst) {
    call_IsCurSubsystemInUse_result_sub_803E80C subsystem = call_IsCurSubsystemInUse_sub_803E80C();
    if (subsystem.z) { /* subsystem not in use: nothing to do */
        return;
    }

    BattleState *battle_state_ptr = eToolkit.BattleStatePtr;
    if (battle_state_ptr->StateIndex != BATTLE_STATE_INDEX_AWAITING_SUBSYSTEM) {
        return;
    }
    if (subsystem.in_use_bit != 0) {
        return;
    }

    *dst = DST_STATE_SUBSYSTEM_BUSY;
}

/* battle_writeCToR6IfInUseAndState4_803E80C(r6 = dst address) -> nothing. The original pushes and pops r0-r7,
 * so the callee's changes to r0-r2 are undone before returning. */
Next battle_writeCToR6IfInUseAndState4_803E80C(void) {
    u32 saved_r0 = R0, saved_r1 = R1, saved_r2 = R2;
    set_state_if_idle(G(u8, R6));
    R0 = saved_r0;
    R1 = saved_r1;
    R2 = saved_r2;
    RETURN_TO_CALLER();
}

/* ── link_setStateFromObjectCoords ── */
/* Coordinates at or below this value do not start a link state. */
enum {
    LINK_COORD_THRESHOLD = 5,
    LINK_TARGET_OFFSET = 8,  /* added to the larger coordinate for the link target */
    LINK_STATE_TARGET = 0xC, /* link state id: target state */
};

/* Set the link state's target from the larger of two coordinates: the object's
 * Element and ContactState bytes, or the incoming coordinate when Element is small.
 * Does nothing if both coordinates are at or below the threshold. */
void set_link_state_from_coords(BattleObject *obj, s32 incoming_coord) {
    s32 first_coord = obj->Element;
    s32 second_coord = incoming_coord;

    if (first_coord <= LINK_COORD_THRESHOLD) {
        second_coord = obj->ContactState;
        if (second_coord <= LINK_COORD_THRESHOLD) {
            return;
        }
    }

    /* Use the larger coordinate, offset, as the link state's target. */
    s32 larger = first_coord;
    if (first_coord < second_coord) {
        larger = second_coord;
    }

    eLinkState.StateCountdown = larger + LINK_TARGET_OFFSET;
    eLinkState.State = LINK_STATE_TARGET;
}

/* Entry: the incoming coordinate and the object come in through the registers. */
Next link_setStateFromObjectCoords(void) {
    set_link_state_from_coords(G(BattleObject, R5), (s32)R2);
    RETURN_TO_CALLER();
}

/* ── eLinkState_setWaitTimeout ── */
/* The wait timeout (eLinkState.Unk_54) is raised to at least
 * max(record->unk_0E, other) + 8, where `other` is record->unk_0F if unk_0E <= 5,
 * or the caller's fallback value otherwise (unk_0F is not loaded on that path).
 * Nothing happens when unk_0E and unk_0F are both <= 5. */
enum {
    WAIT_BYTE_SMALL_MAX = 5, /* both record bytes at or below this: no wait update */
    WAIT_TIMEOUT_MARGIN = 8, /* added on top of the larger value */
    LINK_STATE_WAIT = 0x0C   /* link state entered after setting the timeout */
};

void set_wait_timeout(Rec_set_wait_timeout_record *record, u32 fallback_value) {
    s32 first = record->unk_0E;
    s32 second = fallback_value; /* used as-is when the first byte is not small */

    if (first <= WAIT_BYTE_SMALL_MAX) {
        second = record->unk_0F;
        if (second <= WAIT_BYTE_SMALL_MAX) {
            return; /* both small: nothing to do */
        }
    }

    s32 timeout = first;
    if (first < second) {
        timeout = second;
    }
    timeout += WAIT_TIMEOUT_MARGIN;

    /* Never go below the stored timeout (signed comparison). */
    s32 stored_timeout = eLinkState.StateCountdown;
    if (timeout < stored_timeout) {
        timeout = stored_timeout;
    }

    eLinkState.StateCountdown = timeout;
    eLinkState.State = LINK_STATE_WAIT;
}

/* eLinkState_setWaitTimeout: r5 = link record, r2 = fallback value. r2 is left unchanged. */
Next eLinkState_setWaitTimeout(void) {
    set_wait_timeout(G(Rec_set_wait_timeout_record, R5), R2);
    RETURN_TO_CALLER();
}

/* ── link_initState ── */
enum {
    LINK_STATE_INITIAL = 8,    /* state byte of a freshly set up link object */
    LINK_UNK_0C_INITIAL = 0x10 /* starting value of the halfword at unk_0C */
};

/* Set up a link object's starting state: the state byte and the halfword at unk_0C.
 * Returns the value stored in unk_0C, which the original also hands back. */
u32 init_link_state_link_initState(Rec_init_link_state_link_initState_obj *obj) {
    obj->unk_00 = LINK_STATE_INITIAL;
    obj->unk_0C = LINK_UNK_0C_INITIAL;
    return LINK_UNK_0C_INITIAL;
}

/* link_initState(r0 = object) -> r1 */
Next link_initState(void) {
    R1 = init_link_state_link_initState(G(Rec_init_link_state_link_initState_obj, R0));
    RETURN_TO_CALLER();
}

/* ── link_compareStateBytes ── */
/* Compare two bytes of eLinkState: the byte at 0x04 against the byte at 0x03.
 * The result is returned so the adapter can set the flags from the comparison. */

/* layout as this function uses it: two bytes in a gap of LinkState */
typedef struct {
    u8 pad_00[0x3];
    u8 unk_03;
    u8 unk_04;
} LinkStateComparedBytes;

LinkStateByteCompare read_link_state_bytes(void) {
    const LinkStateComparedBytes *bytes = (const LinkStateComparedBytes *)&eLinkState;
    LinkStateByteCompare cmp;
    cmp.base = A_eLinkState;
    cmp.a = bytes->unk_04;
    cmp.b = bytes->unk_03;
    return cmp;
}

/* link_compareStateBytes: inputs lr; clobbers r0 */
Next link_compareStateBytes(void) {
    LinkStateByteCompare cmp = read_link_state_bytes();
    R2 = cmp.base;
    SET_FLAGS_CMP(cmp.a, cmp.b);
    RETURN_TO_CALLER();
}

/* ── link_resetStateAndInit_803E89C ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 init_link_state_link_initState(Rec_init_link_state_link_initState_obj *obj);
/* generated wrapper: link_initState calls its typed function init_link_state_link_initState directly (C values, no guest registers) */
static inline u32 call_link_initState(Rec_init_link_state_link_initState_obj *obj) {
    return init_link_state_link_initState(obj);
}

#define LINK_STATE_BYTE_01_RESET 8

/* Reset the link state's fields at +0x0E and +0x01, then run the common link
 * state initialisation. Returns what link_initState leaves in r1. */
u32 link_reset_state_and_init(Rec_init_link_state_link_initState_obj *linkState) {
    linkState->unk_0E = 0;
    linkState->unk_01 = LINK_STATE_BYTE_01_RESET;
    return call_link_initState(linkState);
}

/* link_resetStateAndInit_803E89C() -> r1, r6 = eLinkState */
Next link_resetStateAndInit_803E89C(void) {
    R6 = A_eLinkState;
    R1 = link_reset_state_and_init(G(Rec_init_link_state_link_initState_obj, A_eLinkState));
    RETURN_TO_CALLER();
}

/* ── link_findOtherEnabledSlotHalfwordAddr_803E8B4 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 slot_timer_enabled(u32 slot);
/* generated wrapper: link_isSlotTimerEnabled_803E78C calls its typed function slot_timer_enabled directly (C values, no guest registers) */
static inline bool call_link_isSlotTimerEnabled_803E78C_sub_803E8B4(u32 slot) {
    u32 result = slot_timer_enabled(slot);
    return result == 0;
}

u32 select_link_mode(void);
/* generated wrapper: link_getModeSelector_803DD30 calls its typed function select_link_mode directly (C values, no guest registers) */
static inline u32 call_link_getModeSelector_803DD30_sub_803E8B4(void) {
    return select_link_mode();
}

enum { LINK_TIMER_SLOT_COUNT = 4 };

/* Find the halfword for the first enabled slot other than the selected mode. */
u32 scan_enabled_slots(u32 base) {
    for (u32 slot = 1; slot <= LINK_TIMER_SLOT_COUNT; ++slot) {
        /* The timer wrapper returns true when the timer is disabled. */
        if (call_link_isSlotTimerEnabled_803E78C_sub_803E8B4(slot)) {
            continue;
        }

        u32 mode = call_link_getModeSelector_803DD30_sub_803E8B4();
        u32 index = slot - 1;
        if (mode != index) {
            return base + (index << 1);
        }
    }

    return base;
}

/* link_findOtherEnabledSlotHalfwordAddr_803E8B4(r0 = base) -> r0 */
Next link_findOtherEnabledSlotHalfwordAddr_803E8B4(void) {
    R0 = scan_enabled_slots(R0);
    RETURN_TO_CALLER();
}

/* ── get_eLinkStateUnk24 ── */
/* LinkState layout as this function uses it: the word the camera code knows as unk_74. */
typedef struct {
    u8 pad_00[0x24];
    u32 CameraUnk74;
} LinkStateCameraView;

/* Return the value of eLinkState's camera unk_74 field. */
u32 read_eLinkState_CameraUnk74(void) {
    return ((LinkStateCameraView *)&eLinkState)->CameraUnk74;
}

/* get_eLinkStateUnk24(lr) -> r0 */
Next get_eLinkStateUnk24(void) {
    R0 = read_eLinkState_CameraUnk74();
    RETURN_TO_CALLER();
}

/* ── getLinkState ── */
/* Current link-cable connection state (eLinkState is a single byte). */
u8 read_link_state(void) {
    return eLinkState.State;
}

/* getLinkState: 0803E8E4-0803E8F0 THUMB
 * inputs: lr; outputs: r0 = link state byte (zero-extended); no flags. */
Next getLinkState(void) {
    R0 = read_link_state();
    RETURN_TO_CALLER();
}

/* ── sub_returnZero_803E8F0 ── */
/* sub_returnZero_803E8F0: empty stub. The original saves LR, sets r0 = 0, sets flags from
 * that scratch value, and returns. r0 and the flags are clobbers and the caller
 * ignores them, so the typed function has nothing to do. */
static void stub_803E8F0_body(void) {
}

/* sub_returnZero_803E8F0(lr) -> returns to caller */
Next sub_returnZero_803E8F0(void) {
    stub_803E8F0_body();
    RETURN_TO_CALLER();
}

/* ── link_getELinkStateAddress_803E8F8 ── */
/* link_getELinkStateAddress_803E8F8: 0803E8F8-0803E900 THUMB, bn6f asm03_1_1.s:11956
 * Returns the address of the eLinkState struct in r0. Nothing else is touched. */
LinkState *eLinkState_address(void) {
    return &eLinkState;
}

/* link_getELinkStateAddress_803E8F8(lr = return address) -> r0 = &eLinkState */
Next link_getELinkStateAddress_803E8F8(void) {
    R0 = (u32)(uintptr_t)eLinkState_address();
    RETURN_TO_CALLER();
}

/* ── init_eStartScreenAnimationControl200B1A0_1 ── */
void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);

/* Start-screen animation control block, layout as this function uses it. */
typedef struct {
    u8 pad_00[3];
    u8 State;
    u8 pad_04[4];
} StartScreenAnimationControl;

enum { START_SCREEN_ANIMATION_ACTIVE = 0xB4 };

/* Clears the start-screen animation control block, then marks it active.
 * Returns the state it stored, which the adapter uses for the flag update. */
u32 init_start_screen_animation_control(void) {
    StartScreenAnimationControl *control = (StartScreenAnimationControl *)&eStartScreenAnimationControl200B1A0;

    zero_fill_bytes_ZeroFillByByte(&eStartScreenAnimationControl200B1A0, sizeof(StartScreenAnimationControl));
    control->State = START_SCREEN_ANIMATION_ACTIVE;
    return START_SCREEN_ANIMATION_ACTIVE;
}

Next init_eStartScreenAnimationControl200B1A0_1(void) {
    init_start_screen_animation_control();
    RETURN_TO_CALLER();
}

/* ── init_eStartScreenAnimationControl200B1A0_2 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void zero_fill_bytes_ZeroFillByByte(u8 *dst, u32 num_bytes);
/* generated wrapper: ZeroFillByByte calls its typed function zero_fill_bytes_ZeroFillByByte directly (C values, no guest registers) */
static inline void call_ZeroFillByByte_init_eStartScreenAnimationControl200B1A0_2(u8 *dst, u32 num_bytes) {
    zero_fill_bytes_ZeroFillByByte(dst, num_bytes);
}

enum { START_SCREEN_ANIMATION_CONTROL_SIZE = 8, START_SCREEN_ANIMATION_ACTIVE_INDEX = 3 };

/* Reset the start-screen animation controller and mark it active. */
void init_start_screen_animation_control_init_eStartScreenAnimationControl200B1A0_2(void) {
    u8 *state = &eStartScreenAnimationControl200B1A0;

    call_ZeroFillByByte_init_eStartScreenAnimationControl200B1A0_2(state, START_SCREEN_ANIMATION_CONTROL_SIZE);
    state[START_SCREEN_ANIMATION_ACTIVE_INDEX] = 1;
}

/* init_eStartScreenAnimationControl200B1A0_2 (0803E914): no inputs used, no outputs. */
Next init_eStartScreenAnimationControl200B1A0_2(void) {
    init_start_screen_animation_control_init_eStartScreenAnimationControl200B1A0_2();
    RETURN_TO_CALLER();
}

/* ── startScreen_IsTitleAnimationFinished_803E928 ── */
/* State value at which the title animation counts as finished. */
enum { TITLE_ANIMATION_FINISHED_STATE = 2 };

/* Title animation state byte, read from the start screen control block. */
u32 read_title_animation_state(void) {
    /* Start screen animation control state byte */
    return eStartScreenAnimationControl200B1A0;
}

/* startScreen_IsTitleAnimationFinished_803E928: compares the title animation state with the
 * finished state. Sets N/Z as the comparison would. Returns to the caller. */
Next startScreen_IsTitleAnimationFinished_803E928(void) {
    R0 = read_title_animation_state();
    SET_FLAGS_CMP(R0, TITLE_ANIMATION_FINISHED_STATE);
    RETURN_TO_CALLER();
}

/* ── startScreen_TstZero ── */
/* startScreen_TstZero: 0803E930-0803E938 THUMB.
 * Sets r0 to 0 and tests it against itself, so the result is always zero
 * and the Z flag is set. Callers branch on Z after the call. */
u32 start_screen_zero_value(void) {
    return 0;
}

/* startScreen_TstZero() -> nz (r0 is clobbered; set to 0 by the call) */
Next startScreen_TstZero(void) {
    R0 = start_screen_zero_value();
    SET_FLAGS_NZ(R0);
    RETURN_TO_CALLER();
}

/* ── startScreen_AnimatePressStart_803E938 ── */
u32 decrement_press_start_timer(void);
u32 animate_press_start(void);
void run_pending_work_if_flagged(u32 first_context, u32 second_context);

enum {
    PRESS_START_NONBLINKING = 1,
    PRESS_START_BLINKING = 2,
};

/* Per-frame state machine of the "Press Start" prompt. `screen` is only
 * handed on to the pending-work routine. */
void animate_press_start_startScreen_AnimatePressStart_803E938(u32 screen) {
    switch (eStartScreenAnimationControl200B1A0) {
    case PRESS_START_NONBLINKING:
        /* Start blinking when the initial animation finishes. */
        if (animate_press_start() == 0) {
            eStartScreenAnimationControl200B1A0 = PRESS_START_BLINKING;
        }
        break;

    case PRESS_START_BLINKING:
        run_pending_work_if_flagged(A_eStartScreenAnimationControl200B1A0, screen);
        break;

    default:
        /* Wait for the Press Start animation pause to expire. */
        decrement_press_start_timer();
        break;
    }
}

Next startScreen_AnimatePressStart_803E938(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    R4 = A_eStartScreenAnimationControl200B1A0;
    animate_press_start_startScreen_AnimatePressStart_803E938(R5);
    R4 = savedR4;
    R5 = savedR5;
    R6 = savedR6;
    R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── startScreen_DecrementPressStartPauseAnimationTimer ── */
enum { PRESS_START_TIMER_INDEX = 3 };

/* Advance the PRESS START animation when its frame delay expires. */
u32 decrement_press_start_timer(void) {
    u8 *control = &eStartScreenAnimationControl200B1A0;
    u32 remaining = control[PRESS_START_TIMER_INDEX] - 1;
    control[PRESS_START_TIMER_INDEX] = remaining;
    if (remaining == 0) {
        *control = 1;
    }
    return remaining;
}

Next startScreen_DecrementPressStartPauseAnimationTimer(void) {
    decrement_press_start_timer();
    RETURN_TO_CALLER();
}

/* ── startScreen_AnimatePressStart_803E978 ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 start_screen_zero_value(void);
/* generated wrapper: startScreen_TstZero calls its typed function start_screen_zero_value directly (C values, no guest registers) */
static inline bool call_startScreen_TstZero(void) {
    u32 result = start_screen_zero_value();
    return result == 0;
}

typedef struct {
    u32 r0, r2, r5, r6, r7, r8, r9, r10, r11, r12;
} call_startScreen_runJumpTable_813DA94_result;
/* register form: generated wrapper: startScreen_runJumpTable_813DA94 has no typed C interface yet */
static inline call_startScreen_runJumpTable_813DA94_result call_startScreen_runJumpTable_813DA94(void) {
    GUEST_CALL(startScreen_runJumpTable_813DA94);
    return (call_startScreen_runJumpTable_813DA94_result){R0, R2, R5, R6, R7, R8, R9, R10, R11, R12};
}

FlagByteRead read_eS200BC50_flag_byte(void);
typedef struct {
    u32 value;
    bool z;
} call_test0x200bc50_0x5_813D60C_result;
/* generated wrapper: test0x200bc50_0x5_813D60C calls its typed function read_eS200BC50_flag_byte directly (C values, no guest registers) */
static inline call_test0x200bc50_0x5_813D60C_result call_test0x200bc50_0x5_813D60C(void) {
    FlagByteRead result = read_eS200BC50_flag_byte();
    return (call_test0x200bc50_0x5_813D60C_result){result.value, result.value == 0};
}

typedef struct {
    u32 r2, r4, r5, r8, r9, r10, r11, r12;
} call_rfu_REQ_stopMode_result;
/* register form: generated wrapper: rfu_REQ_stopMode has no typed C interface yet */
static inline call_rfu_REQ_stopMode_result call_rfu_REQ_stopMode(u32 r6, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R6 = r6;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(rfu_REQ_stopMode);
    return (call_rfu_REQ_stopMode_result){R2, R4, R5, R8, R9, R10, R11, R12};
}

u32 read_event_byte_200AD04(void);
/* generated wrapper: notZero_eByte200AD04 calls its typed function read_event_byte_200AD04 directly (C values, no guest registers) */
static inline bool call_notZero_eByte200AD04(void) {
    u32 result = read_event_byte_200AD04();
    return result == 0;
}

void clear_word_200AD04(void);
/* generated wrapper: clear_e200AD04 calls its typed function clear_word_200AD04 directly (C values, no guest registers) */
static inline void call_clear_e200AD04_startScreen_AnimatePressStart_803E978(void) {
    clear_word_200AD04();
}

u32 reset_state_for_new_battle(u32 battleType);
/* generated wrapper: battle_resetStateForNewBattle_803F6B0 calls its typed function reset_state_for_new_battle directly (C values, no guest registers) */
static inline void call_battle_resetStateForNewBattle_803F6B0(u32 battleType) {
    reset_state_for_new_battle(battleType);
}

u32 store_second_halfword(u16 value);
/* generated wrapper: startScreen_set200AD06To120_803F50C calls its typed function store_second_halfword directly (C values, no guest registers) */
static inline void call_sub_803F50C(void) {
    store_second_halfword(0x78);
}

typedef struct {
    u32 r2, r3, r6, r7, r10;
    bool z, n;
} call_battle_getLinkStateCode_803F560_result;
/* register form: generated wrapper: battle_getLinkStateCode_803F560 has no typed C interface yet */
static inline call_battle_getLinkStateCode_803F560_result call_battle_getLinkStateCode_803F560(u32 r4, u32 r5, u32 r8,
                                                                                               u32 r9, u32 r11,
                                                                                               u32 r12) {
    R4 = r4;
    R5 = r5;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(battle_getLinkStateCode_803F560);
    return (call_battle_getLinkStateCode_803F560_result){R2, R3, R6, R7, R10, ZERO_FLAG(), NEGATIVE_FLAG()};
}

u32 store_byte_word_200AD04(u8 value);
/* generated wrapper: setByte_200AD04_803F4EC calls its typed function store_byte_word_200AD04 directly (C values, no guest registers) */
static inline void call_setByte_200AD04_803F4EC(u32 value) {
    store_byte_word_200AD04((u8)value);
}

EventFlagByte story_flag_test_from_immediate(u32 high, u32 low);
/* generated wrapper: TestEventFlagFromImmediate calls its typed function story_flag_test_from_immediate directly (C values, no guest registers) */
static inline bool call_TestEventFlagFromImmediate_startScreen_AnimatePressStart_803E978(u32 high, u32 low) {
    EventFlagByte result = story_flag_test_from_immediate(high, low);
    return (result.value & result.mask) == 0;
}

EventFlagByte story_flag_set_from_immediate(u32 high, u32 low);
/* generated wrapper: SetEventFlagFromImmediate calls its typed function story_flag_set_from_immediate directly (C values, no guest registers) */
static inline void call_SetEventFlagFromImmediate_startScreen_AnimatePressStart_803E978(u32 high, u32 low) {
    story_flag_set_from_immediate(high, low);
}

EventFlagByte story_flag_clear_from_immediate(u32 high, u32 low);
/* generated wrapper: ClearEventFlagFromImmediate calls its typed function story_flag_clear_from_immediate directly (C values, no guest registers) */
static inline void call_ClearEventFlagFromImmediate(u32 high, u32 low) {
    story_flag_clear_from_immediate(high, low);
}

/* Offsets into eStartScreenAnimationControl200B1A0 */
#define START_ANIM_LINK_INIT_DONE 1 /* set once the link battle state has been reset */
#define START_ANIM_STOP_FLAG      2 /* set when the wireless check reports 1 */

#define LINK_COUNTDOWN word_200AD06

/* Per-frame link/wireless handling while "PRESS START" is animating.
 * Returns 1 or 0; the caller branches on whether it is zero. */
u32 animate_press_start(void) {
    const u32 control = A_eStartScreenAnimationControl200B1A0;

    if (!call_startScreen_TstZero()) {
        return 1;
    }

    call_startScreen_runJumpTable_813DA94_result jump = call_startScreen_runJumpTable_813DA94();
    u32 r8 = jump.r8, r9 = jump.r9, r11 = jump.r11, r12 = jump.r12;

    if (jump.r0 == 0) {
        call_test0x200bc50_0x5_813D60C_result wireless = call_test0x200bc50_0x5_813D60C();
        if (wireless.z) {
            return 1;
        }

        call_rfu_REQ_stopMode_result stop = call_rfu_REQ_stopMode(jump.r6, jump.r7, r8, r9, r11, r12);
        if (wireless.value == 1) {
            ST8(control + START_ANIM_STOP_FLAG, 1);
            return 0;
        }
        r8 = stop.r8;
        r9 = stop.r9;
        r11 = stop.r11;
        r12 = stop.r12;
    }

    /* first time through with nothing pending: reset the link battle state */
    if (call_notZero_eByte200AD04() && LD8(control + START_ANIM_LINK_INIT_DONE) == 0) {
        ST8(control + START_ANIM_LINK_INIT_DONE, 1);
        call_clear_e200AD04_startScreen_AnimatePressStart_803E978();
        call_battle_resetStateForNewBattle_803F6B0(0);
        call_sub_803F50C();
        return 1;
    }

    u32 link_ready = 1;
    if (!call_battle_getLinkStateCode_803F560(link_ready, control, r8, r9, r11, r12).z) {
        /* link state code is nonzero: wait out the countdown first */
        u32 countdown = LINK_COUNTDOWN;
        link_ready = 0;
        if (countdown != 0) {
            LINK_COUNTDOWN = countdown - 1;
            return 1;
        }
    }

    call_setByte_200AD04_803F4EC(link_ready);

    /* EVENT_1E3 set: set EVENT_7A and clear EVENT_7B */
    if (link_ready && !call_TestEventFlagFromImmediate_startScreen_AnimatePressStart_803E978(1, 0xE3)) {
        call_SetEventFlagFromImmediate_startScreen_AnimatePressStart_803E978(0, 0x7A);
        call_ClearEventFlagFromImmediate(0, EVENT_FLAG_PRESS_START_BLINK);
    }
    return 0;
}

/* startScreen_AnimatePressStart_803E978() -> nz; r4-r7 are preserved */
Next startScreen_AnimatePressStart_803E978(void) {
    u32 saved_r4 = R4, saved_r5 = R5, saved_r6 = R6, saved_r7 = R7;
    SET_FLAGS_NZ(animate_press_start());
    R4 = saved_r4;
    R5 = saved_r5;
    R6 = saved_r6;
    R7 = saved_r7;
    RETURN_TO_CALLER();
}
