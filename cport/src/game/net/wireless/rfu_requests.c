/*
 * net/wireless/rfu_requests.c
 * The adapter library: requests and callbacks for reset, search, connect and slots.
 *
 * The functions are in the order of the original's addresses. Each part starts at its `── NAME ──` line and
 * holds what it needs. tools/layout.py puts every function here by tools/layout.tsv.
 */
#include "game.h"
#include "runtime.h"

/* ── rfu_initializeAPI ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_init(u32 owner, u32 *link_slot, u32 mode);
/* generated wrapper: STWI_init_all calls its typed function stwi_init directly (C values, no guest registers) */
static inline void call_STWI_init_all(u32 owner, u32 *link_slot, u32 mode) {
    stwi_init(owner, link_slot, mode);
}

void clear_rfu_api_variables(void);
/* generated wrapper: rfu_STC_clearAPIVariables calls its typed function clear_rfu_api_variables directly (C values, no guest registers) */
static inline void call_rfu_STC_clearAPIVariables(void) {
    clear_rfu_api_variables();
}

/* librfu (GBA Wireless Adapter) work-area setup. */
enum {
    RFU_SLOT_COUNT_rfu_initializeAPI = 4,

    RFU_SIZE_WITH_INTR = 0xE64, /* work area size if the interrupt code is copied into it */
    RFU_SIZE_WITHOUT_INTR = 0x504,

    /* layout of the fixed state */
    RFU_FAST_COPY_POINTER_OFFSET = 4,
    RFU_FAST_COPY_CODE_HALFWORDS = 0x6A,

    RFU_ADDRESS_REGION_MASK = 0x0F000000,
    RFU_EWRAM_REGION = 0x02000000,
    RFU_WORD_ALIGN_MASK = 3,
    RFU_THUMB_BIT = 1,

    RFU_INIT_OK = 0,
    RFU_INIT_ERR_SIZE = 1,
    RFU_INIT_ERR_ADDRESS = 2
};

/* Fixed state, layout as this function uses it. */
typedef struct {
    u8 pad_00[RFU_FAST_COPY_POINTER_OFFSET];
    u32 fastCopyFunction;                           /* Thumb pointer to the code below */
    u16 fastCopyCode[RFU_FAST_COPY_CODE_HALFWORDS]; /* RAM copy of rfu_STC_fastCopy */
    u32 stwiBuffer;                                 /* address of the STWI driver's buffer */
} RfuInitFixedArea;

/* Returns the status plus the two leftover values the original also hands back.
 * fastCopyRoutine is the code of rfu_STC_fastCopy. */
RfuInitResult rfu_initialize(RfuWorkArea *workArea, u32 sizeArg, u32 *interruptTable, u32 copyInterruptArg,
                             const u16 *fastCopyRoutine) {
    u32 workAddress = (uintptr_t)workArea;
    u32 size = (u16)sizeArg;
    u32 copyInterrupt = (u8)copyInterruptArg;
    u32 requiredSize, slot, stwiBuffer;
    RfuInitFixedArea *fixedArea;
    u16 *dest;
    u16 halfwords;

    /* The work area must be word-aligned, and not in EWRAM if interrupt code goes in it. */
    if (((workAddress & RFU_ADDRESS_REGION_MASK) == RFU_EWRAM_REGION && copyInterrupt != 0) ||
        (workAddress & RFU_WORD_ALIGN_MASK) != 0) {
        return (RfuInitResult){RFU_INIT_ERR_ADDRESS, size, copyInterruptArg << 24};
    }

    requiredSize = copyInterrupt != 0 ? RFU_SIZE_WITH_INTR : RFU_SIZE_WITHOUT_INTR;
    if (size < requiredSize) {
        return (RfuInitResult){RFU_INIT_ERR_SIZE, size, requiredSize};
    }

    /* Carve the work area into its parts and record their addresses. */
    dword_2010CC0 = (RfuLinkStatus *)workArea->linkStatus;
    dword_2010CC4 = (RfuStaticState *)workArea->staticState;
    dword_2010CC8 = (RfuFixedState *)workArea->fixedState;
    rfuConnectionSlots[0] = workArea->slotStatus;
    off_2010CA0[0] = (RfuSlotState *)workArea->niData;
    for (slot = 1; slot < RFU_SLOT_COUNT_rfu_initializeAPI; slot++) {
        rfuConnectionSlots[slot] = rfuConnectionSlots[slot - 1] + 1;
        off_2010CA0[slot] = off_2010CA0[slot - 1] + 1;
    }

    /* The low-level (STWI) driver's buffer follows the last slot's data. */
    stwiBuffer = dword_2010CAC + sizeof(Rec_rfu_initialize_niData);
    ((RfuInitFixedArea *)dword_2010CC8)->stwiBuffer = stwiBuffer;
    call_STWI_init_all(stwiBuffer, interruptTable, copyInterrupt);
    call_rfu_STC_clearAPIVariables();

    for (slot = 0; slot < RFU_SLOT_COUNT_rfu_initializeAPI; slot++) {
        Rec_set_recv_buffer_conn *slotStatus = rfuConnectionSlots[slot];
        Rec_rfu_initialize_niData *niData;

        slotStatus->unk_68 = 0;
        slotStatus->unk_6C = 0;
        niData = (Rec_rfu_initialize_niData *)off_2010CA0[slot];
        niData->unk_14 = 0;
        niData->unk_18 = 0;
    }

    /* Copy the Thumb routine rfu_STC_fastCopy into RAM (it ends where the next function begins). */
    dest = ((RfuInitFixedArea *)dword_2010CC8)->fastCopyCode;
    halfwords = ((A_rfu_REQ_changeMasterSlave + RFU_THUMB_BIT) - (A_rfu_STC_fastCopy + RFU_THUMB_BIT)) >> 1;
    while (halfwords-- != 0) {
        *dest++ = *fastCopyRoutine++;
    }

    /* Store a Thumb function pointer to the RAM copy. */
    fixedArea = (RfuInitFixedArea *)dword_2010CC8;
    fixedArea->fastCopyFunction = (uintptr_t)fixedArea->fastCopyCode + RFU_THUMB_BIT;

    /* The exhausted copy counter has wrapped around and is one of the leftover values. */
    return (RfuInitResult){RFU_INIT_OK, A_dword_2010CC8, halfwords};
}

/* rfu_initializeAPI(r0 = work area, r1 = its size, r2 = interrupt table, r3 = copy interrupt flag)
 * -> r0 = status */
Next rfu_initializeAPI(void) {
    R12 = R2;
    RfuInitResult result =
        rfu_initialize(G(RfuWorkArea, R0), R1, G(u32, R12), R3, G(u16, (A_rfu_STC_fastCopy + RFU_THUMB_BIT) & ~1u));
    R0 = result.status;
    R2 = result.size_or_state_address;
    R3 = result.required_size;
    RETURN_TO_CALLER();
}

/* ── rfu_STC_clearAPIVariables ── */
u32 rfu_clear_all_slots_rfu_clearAllSlot(void);

/* Wireless-adapter library state, layout as this function uses it. */
typedef struct {
    u8 flags;
    u8 pad_01[5];
    u8 nowWatchInterval;
    u8 pad_07[2];
    u8 SCStartFlag;
    u8 pad_0A[8];
    u16 cidBackup[4];
    u8 pad_1A[14];
} RfuStaticRecord;

/* Wireless-adapter link status, layout as this function uses it. */
typedef struct {
    u8 parentChild;
    u8 pad_01[8];
    u8 watchInterval;
    u8 pad_0A[170];
} RfuLinkStatusRecord;

enum {
    RFU_FLAG_KEPT_ON_RESET = 0x08, /* the only state flag that survives a reset */
    RFU_DEFAULT_WATCH_INTERVAL = 4,
    RFU_PARENT_CHILD_NEUTRAL = 0xFF, /* neither parent nor child */
    RFU_CID_BACKUP_COUNT = 4
};

/* rfu_STC_clearAPIVariables: reset the wireless-adapter API state.
 *
 * Runs with interrupts disabled (IME saved and restored). Wipes the library
 * state block (only one flag bit survives) and the link status block, re-seeds
 * their header fields, releases every slot, then clears the four backed-up
 * connection ids. */
void clear_rfu_api_variables(void) {
    u16 saved_ime = REG_IME;
    REG_IME = 0;

    /* Library state: clear the whole block, but keep one flag. */
    RfuStaticRecord *state = (RfuStaticRecord *)dword_2010CC4;
    u8 kept_flag = state->flags & RFU_FLAG_KEPT_ON_RESET;
    const u16 zero = 0;
    bios_cpu_set(&zero, (uintptr_t)state, BIOS_FIXED_SOURCE | (sizeof(RfuStaticRecord) / sizeof(u16)));
    ((RfuStaticRecord *)dword_2010CC4)->flags = kept_flag;

    /* Link status: clear the whole block, then re-seed the header fields. */
    RfuLinkStatusRecord *link_status = (RfuLinkStatusRecord *)dword_2010CC0;
    bios_cpu_set(&zero, (uintptr_t)link_status, BIOS_FIXED_SOURCE | (sizeof(RfuLinkStatusRecord) / sizeof(u16)));
    ((RfuLinkStatusRecord *)dword_2010CC0)->watchInterval = RFU_DEFAULT_WATCH_INTERVAL;
    ((RfuStaticRecord *)dword_2010CC4)->nowWatchInterval = 0;
    (dword_2010CC0)->parentChild = RFU_PARENT_CHILD_NEUTRAL;

    rfu_clear_all_slots_rfu_clearAllSlot();

    ((RfuStaticRecord *)dword_2010CC4)->SCStartFlag = 0;
    /* The state pointer is re-read every iteration, as the original does. */
    for (u32 i = 0; i < RFU_CID_BACKUP_COUNT; i++) {
        ((RfuStaticRecord *)dword_2010CC4)->cidBackup[i] = 0;
    }

    REG_IME = saved_ime;
}

/* rfu_STC_clearAPIVariables() -> r2, r3
 * Takes no arguments. r2 and r3 are the leftovers of the original's zeroing loop
 * (the counter ended at 4, the fill value was 0); r4-r8 were only saved/restored,
 * and everything else the function leaves behind is memory side effects. */
Next rfu_STC_clearAPIVariables(void) {
    clear_rfu_api_variables();
    R2 = 4;
    R3 = 0;
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_PARENT_resumeRetransmitAndChange ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_PARENT_resumeRetransmitAndChange(u32 callback) {
    stwi_set_callback(callback);
}

u32 request_resume_retransmit_and_change(u32 sending_flag, u32 callback_value_a, u32 callback_value_b,
                                         u32 callback_value_c, u32 callback_value_d, u32 callback_value_e);

/* Parent side of the RFU link: point the STWI callback at the STC REQ handler
 * (the +1 sets the Thumb bit), then send ResumeRetransmitAndChange REQ.
 * The carried values are not used here; they are handed on to the send routine.
 * sending_flag is set from the last send_resume_retransmit_and_change_req call; it stays as it is when there is none. */
void send_resume_retransmit_and_change(u32 *sending_flag) {
    call_STWI_set_Callback_M_rfu_REQ_PARENT_resumeRetransmitAndChange(A_rfu_STC_REQ_callback + 1);
    *sending_flag = request_resume_retransmit_and_change(*sending_flag, 0, 0, 0, 0, 0);
}

/* rfu_REQ_PARENT_resumeRetransmitAndChange (0x081493E4): no flags or outputs to set. */
Next rfu_REQ_PARENT_resumeRetransmitAndChange(void) {
    send_resume_retransmit_and_change(&R3);
    RETURN_TO_CALLER();
}

/* ── rfu_UNI_PARENT_getDRAC_ACK ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
Rec_read_drac_ack_recv *rfu_get_stwi_recv_buffer(void);
/* generated wrapper: rfu_getSTWIRecvBuffer calls its typed function rfu_get_stwi_recv_buffer directly (C values, no guest registers) */
static inline Rec_read_drac_ack_recv *call_rfu_getSTWIRecvBuffer(void) {
    return rfu_get_stwi_recv_buffer();
}

enum {
    DRAC_STATE_READY = 1,
    DRAC_STATUS_NOT_READY = 0x300,
    DRAC_STATUS_BAD_CMD = 0x10,
    DRAC_CMD_DATA_READY_AND_CHANGE = 0x28,
    DRAC_CMD_RESUME_RETRANSMIT_AND_CHANGE = 0x36
};

/* Wireless link state layout as used by the parent DRAC ACK reader. */
typedef struct {
    u8 State;
    u8 pad_01[1];
    u8 Ack;
} DracLinkState;

/* Clear the caller's ACK byte, then read the ACK from a valid wireless reply.
 * Returns zero on success or an error code for the link state or command. */
u32 read_drac_ack(u8 *out_ptr) {
    *out_ptr = 0;

    if (((DracLinkState *)dword_2010CC0)->State != DRAC_STATE_READY) {
        return DRAC_STATUS_NOT_READY;
    }

    Rec_read_drac_ack_recv *recv = call_rfu_getSTWIRecvBuffer();
    u8 command = recv->unk_00;

    if (command != DRAC_CMD_DATA_READY_AND_CHANGE && command != DRAC_CMD_RESUME_RETRANSMIT_AND_CHANGE) {
        return DRAC_STATUS_BAD_CMD;
    }

    /* Replies without payload data use the ACK from the link state. */
    if (recv->unk_01 == 0) {
        *out_ptr = ((DracLinkState *)dword_2010CC0)->Ack;
    } else {
        *out_ptr = recv->unk_04;
    }

    return 0;
}

Next rfu_UNI_PARENT_getDRAC_ACK(void) {
    R0 = read_drac_ack(G(u8, R0));
    RETURN_TO_CALLER();
}

/* ── rfu_setTimerInterrupt ── */
u32 stwi_init_timer(u32 *handler_slot, u8 timer_index);

/* Set up the hardware timer used by the wireless adapter library's interrupt.
 * The low byte of the timer word selects the timer; the first argument is the
 * slot that receives the library's timer interrupt handler. */
void init_timer_interrupt(u32 *timer_arg, u32 timer_word) {
    stwi_init_timer(timer_arg, timer_word);
}

/* rfu_setTimerInterrupt(r0 = timer word, r1 = handler slot) -> r3 = IME address, as STWI_init_timer leaves it */
Next rfu_setTimerInterrupt(void) {
    init_timer_interrupt(G(u32, R1), R0);
    R3 = A_InterruptMasterEnableRegister;
    RETURN_TO_CALLER();
}

/* ── rfu_getSTWIRecvBuffer ── */
/* Return the current wireless receive buffer: follow the RFU state pointer
 * stored in dword_2010CC8, then read the state block's receive-buffer pointer. */
Rec_read_drac_ack_recv *rfu_get_stwi_recv_buffer(void) {

    RfuFixedState *rfu_state = dword_2010CC8;

    return rfu_state->recvBuffer;
}

/* rfu_getSTWIRecvBuffer(void) -> r0 */
Next rfu_getSTWIRecvBuffer(void) {
    R0 = (u32)(uintptr_t)rfu_get_stwi_recv_buffer();
    RETURN_TO_CALLER();
}

/* ── rfu_setMSCCallback ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_stwi_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_S calls its typed function set_stwi_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_S_rfu_setMSCCallback(u32 callback) {
    set_stwi_callback(callback);
}

/* Register the MSC (multi-system communication) callback with the STWI library.
 * The original tail-calls STWI_set_Callback_S and returns to the caller. */
void set_msc_callback(u32 callback) {
    call_STWI_set_Callback_S_rfu_setMSCCallback(callback);
}

/* rfu_setMSCCallback(r0 = callback) */
Next rfu_setMSCCallback(void) {
    set_msc_callback(R0);
    RETURN_TO_CALLER();
}

/* ── rfu_setREQCallback ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void set_rfu_req_callback_bit(bool enable);
/* generated wrapper: rfu_enableREQCallback calls its typed function set_rfu_req_callback_bit directly (C values, no guest registers) */
static inline void call_rfu_enableREQCallback(u32 r0) {
    set_rfu_req_callback_bit((r0 << 24) != 0);
}

/* Stores the REQ callback in the wireless work area, then enables REQ callbacks
 * if one was given and disables them if it is null. */
void set_rfu_req_callback(u32 callback) {

    *(u32 *)dword_2010CC8 = callback;
    call_rfu_enableREQCallback(callback != 0);
}

/* rfu_setREQCallback: inputs r0; outputs c v (from rfu_enableREQCallback) */
Next rfu_setREQCallback(void) {
    set_rfu_req_callback(R0);
    RETURN_TO_CALLER();
}

/* ── rfu_enableREQCallback ── */
/* Set or clear bit 3 of the byte that the RFU REQ control flag pointer
 * (dword_2010CC4) refers to, enabling or disabling the REQ callback. */
#define RFU_REQ_CALLBACK_BIT 0x08

void set_rfu_req_callback_bit(bool enable) {
    u8 *req_flags = (u8 *)dword_2010CC4;
    u8 flags = *req_flags;

    if (enable) {
        flags |= RFU_REQ_CALLBACK_BIT;
    } else {
        flags &= ~RFU_REQ_CALLBACK_BIT;
    }

    *req_flags = flags;
}

/* rfu_enableREQCallback(r0 = enable) : the low byte of r0 selects the mode. */
Next rfu_enableREQCallback(void) {
    u32 shifted = R0 << 24;
    set_rfu_req_callback_bit(shifted != 0);
    RETURN_TO_CALLER();
}

/* ── rfu_STC_REQ_callback ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_STC_REQ_callback(u32 callback) {
    stwi_set_callback(callback);
}

typedef struct {
    u32 r1, r3, r6, r7, r8, r9, r10, r11, r12;
    bool z, n, c, v;
} call_rfu_callFuncByPtr_814DA68_result_rfu_STC_REQ_callback;
/* register form: generated wrapper: rfu_callFuncByPtr_814DA68 has no typed C interface yet */
static inline call_rfu_callFuncByPtr_814DA68_result_rfu_STC_REQ_callback
call_rfu_callFuncByPtr_814DA68_rfu_STC_REQ_callback(u32 r1, u32 r2) {
    R1 = r1;
    R2 = r2;
    GUEST_CALL(rfu_callFuncByPtr_814DA68);
    return (call_rfu_callFuncByPtr_814DA68_result_rfu_STC_REQ_callback){
        R1, R3, R6, R7, R8, R9, R10, R11, R12, ZERO_FLAG(), NEGATIVE_FLAG(), CARRY_FLAG(), OVERFLOW_FLAG()};
}

/* register form: the handler reached through rfu_callFuncByPtr_814DA68 receives the request id in r0
 * (and the flags of `mov r1, r4`), which the generated wrapper has no parameters for. */
static void set_req_handler_entry_state(u32 reqId, u32 reqResult) {
    R0 = reqId;
    SET_FLAGS_ADD(reqResult, 0);
}

/* RFU library callback for a finished request: reinstall the default callback, record the
 * request result and, if bit 3 of the work area's status byte is set, forward both to the
 * registered handler. */
RfuReqCallbackResult handle_rfu_request_done(u8 reqId, u16 reqResult) {
    RfuReqCallbackResult result;

    call_STWI_set_Callback_M_rfu_STC_REQ_callback(A_rfu_CB_defaultCallback + 1);

    u32 rfuWork = LD32(A_dword_2010CC4);
    ST16(rfuWork + 0x1C, reqResult);

    u8 status = LD8(rfuWork);
    if (status & 8) {
        u32 handler = LD32(LD32(A_dword_2010CC8));

        set_req_handler_entry_state(reqId, reqResult);
        call_rfu_callFuncByPtr_814DA68_result_rfu_STC_REQ_callback call =
            call_rfu_callFuncByPtr_814DA68_rfu_STC_REQ_callback(reqResult, handler);

        result.r1 = call.r1;
        result.flagsNZ = call.n ? 0x80000000u : (call.z ? 0u : 1u);
        result.carry = call.c;
        result.overflow = call.v;
    } else {
        /* flags of `cmp r0, #0` with r0 == 0 */
        result.r1 = status;
        result.flagsNZ = 0;
        result.carry = true;
        result.overflow = false;
    }
    return result;
}

/* rfu_STC_REQ_callback(r0 = request id, r1 = request result) */
Next rfu_STC_REQ_callback(void) {
    u32 returnAddress = LR;
    RfuReqCallbackResult r = handle_rfu_request_done((u8)R0, (u16)R1);
    R0 = returnAddress; /* the original's `pop {r0}; bx r0` leaves the return address in r0 */
    R1 = r.r1;
    SET_FLAGS_NZ(r.flagsNZ);
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── rfu_CB_defaultCallback ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r3, r6, r7, r8, r9, r10, r11, r12;
} call_rfu_callFuncByPtr_814DA68_result_rfu_CB_defaultCallback;
/* register form: generated wrapper: rfu_callFuncByPtr_814DA68 has no typed C interface yet */
static inline call_rfu_callFuncByPtr_814DA68_result_rfu_CB_defaultCallback
call_rfu_callFuncByPtr_814DA68_rfu_CB_defaultCallback(u32 r1, u32 r2) {
    R1 = r1;
    R2 = r2;
    GUEST_CALL(rfu_callFuncByPtr_814DA68);
    return (call_rfu_callFuncByPtr_814DA68_result_rfu_CB_defaultCallback){R3, R6, R7, R8, R9, R10, R11, R12};
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r12;
} call_rfu_STC_removeLinkData_result_rfu_CB_defaultCallback;
/* register form: generated wrapper: rfu_STC_removeLinkData has no typed C interface yet */
static inline call_rfu_STC_removeLinkData_result_rfu_CB_defaultCallback
call_rfu_STC_removeLinkData_rfu_CB_defaultCallback(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_removeLinkData);
    return (call_rfu_STC_removeLinkData_result_rfu_CB_defaultCallback){R2, R3, R4, R5, R6, R7, R8, R12};
}

/* Result of rfu_default_callback: values the adapter must write back to the
 * registers, plus the operands of the final CMP that sets N/Z/C/V. */
typedef struct {
    u32 r1;    /* r1 on exit */
    u32 r3;    /* r3 on exit (a callee's value if one was called last) */
    u32 cmp_a; /* flags on exit are those of CMP cmp_a, cmp_b */
    u32 cmp_b;
} RfuDefaultCallbackResult;

/* Default RFU callback. Event 0xFF is the link-data sweep: if the status
 * byte has bit 3 set it notifies the registered handler, then removes the
 * link data for every slot flagged in the two mask bytes and marks the
 * event handled. Any other event is ignored. */
static RfuDefaultCallbackResult rfu_default_callback(u8 event, u16 param) {
    RfuDefaultCallbackResult res;
    u32 last_r3 = param; /* r3 as left by the most recent callee */

    if (event != 0xFF) {
        /* Not our event: hand the inputs back unchanged. */
        res.r1 = (u32)param << 16;
        res.r3 = param;
        res.cmp_a = event; /* CMP event, 0xFF */
        res.cmp_b = 0xFF;
        return res;
    }

    /* Status byte bit 3: tell the handler about the sweep. */
    u8 status = LD8((u32)(uintptr_t)dword_2010CC4);
    if (status & 8) {
        call_rfu_callFuncByPtr_814DA68_result_rfu_CB_defaultCallback notify =
            call_rfu_callFuncByPtr_814DA68_rfu_CB_defaultCallback(param, LD32((u32)(uintptr_t)dword_2010CC8));
        last_r3 = notify.r3;
    }

    /* Two mask bytes: bit n set means slot n has link data to remove. */
    Rec_rfu_default_callback_table *table = (Rec_rfu_default_callback_table *)dword_2010CC0;
    u32 mask = (u32)table->unk_02 | table->unk_03;

    for (u32 slot = 0; slot <= 3; slot++) {
        if ((mask >> slot) & 1) {
            call_rfu_STC_removeLinkData_result_rfu_CB_defaultCallback removed =
                call_rfu_STC_removeLinkData_rfu_CB_defaultCallback(slot, 1);
            last_r3 = removed.r3;
        }
    }

    /* Mark the event handled by writing 0xFF to the pointed-to byte. */
    u32 handled = (u32)(uintptr_t)dword_2010CC0;
    ST8(handled, 0xFF);

    res.r1 = handled;
    res.r3 = last_r3;
    res.cmp_a = 4; /* the loop ends with CMP 4, 3: N=0 Z=0 C=1 V=0 */
    res.cmp_b = 3;
    return res;
}

/* rfu_CB_defaultCallback(r0 = event, r1 = param) */
Next rfu_CB_defaultCallback(void) {
    RfuDefaultCallbackResult res = rfu_default_callback((u8)R0, (u16)R1);
    R1 = res.r1;
    R3 = res.r3;
    R0 = LR; /* the original pops the return address into r0 before bx r0 */
    SET_FLAGS_CMP(res.cmp_a, res.cmp_b);
    RETURN_TO_CALLER();
}

/* ── rfu_waitREQComplete ── */
/* rfu_waitREQComplete: 08149568-0814957C THUMB, bn6f libs.s:11809
 *
 * Waits for the RFU command to finish (STWI_poll_CommandEnd), then returns the
 * 16-bit request status of the RFU state block pointed to by dword_2010CC4.
 * The caller's return address is handed back as well, as the original does.
 */

CommandEndPoll poll_command_end(void);

enum {
    COMMAND_STATE_BUSY = 1 /* the command-state byte while a command is still running */
};

/* RFU state block, layout as this function uses it */
typedef struct {
    u8 pad_00[0x1C];
    u16 reqStatus;
} RfuStateBlock;

/* The wait's result, plus what the final command poll saw. */

RfuWaitOutcome wait_for_request(u32 return_addr) {
    RfuWaitOutcome outcome;

    outcome.poll = poll_command_end(); /* wait for the RFU command to end */

    outcome.wait.status = dword_2010CC4->reqStatus;
    outcome.wait.return_addr = return_addr;
    return outcome;
}

RfuWaitResult rfu_wait_req_complete(u32 return_addr) {
    return wait_for_request(return_addr).wait;
}

/* rfu_waitREQComplete(lr = return address) -> r0 = status, r1 = return address;
 * r2, r3 and the flags are as the command poll leaves them */
Next rfu_waitREQComplete(void) {
    RfuWaitOutcome outcome = wait_for_request(LR);
    R0 = outcome.wait.status;
    R1 = outcome.wait.return_addr;
    R2 = outcome.poll.state_addr;
    R3 = A_pSTWIWork;
    SET_FLAGS_CMP(outcome.poll.state_value, COMMAND_STATE_BUSY);
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_RFUStatus ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_RFUStatus(u32 callback) {
    stwi_set_callback(callback);
}

void send_system_status_req(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);

/* Callback installed before a System Status request: the Thumb entry of
 * rfu_STC_REQ_callback (the +1 sets the Thumb bit). */
#define RFU_STATUS_CALLBACK (A_rfu_STC_REQ_callback + 1)

/* Install the status callback, then send the System Status request,
 * forwarding the values this function was entered with. */
void request_rfu_status(u32 forwarded_a, u32 forwarded_b, u32 forwarded_c, u32 forwarded_d, u32 forwarded_e) {
    call_STWI_set_Callback_M_rfu_REQ_RFUStatus(RFU_STATUS_CALLBACK);
    send_system_status_req(forwarded_a, forwarded_b, forwarded_c, forwarded_d, forwarded_e);
}

/* rfu_REQ_RFUStatus (0814957C): r7 r8 r9 r11 r12 -> request sent; r6, r8-r12 as left by the request. */
Next rfu_REQ_RFUStatus(void) {
    request_rfu_status(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_getRFUStatus ── */
/* rfu_getRFUStatus: 08149590-081495CC THUMB, bn6f libs.s:11840
 *
 * Reads the RFU link status into the byte at status_out. If the RFU is not in
 * the ready state, writes nothing. Otherwise waits for the command end; on
 * success it stores the status byte from the RFU state block, and on failure it
 * stores the failure marker.
 *
 * Callers also see the command-state address left by the poll, which keeps its
 * entry value when no poll is made. */

enum { RFU_READY_STATE = 0x93, RFU_STATUS_FAILED = 0xFF };

CommandEndPoll poll_command_end(void);

/* The RFU state block is reached through the pointer at dword_2010CC8 + 0xDC. */
static Rec_rfu_state_block_result *rfu_state_block(void) {
    Rec_rfu_state_block_rfu *rfu = (Rec_rfu_state_block_rfu *)dword_2010CC8;
    return rfu->unk_DC;
}

u32 rfu_get_status(u8 *status_out, u32 command_state_addr) {
    if (rfu_state_block()->unk_00 != RFU_READY_STATE) {
        return command_state_addr;
    }

    CommandEndPoll poll = poll_command_end();

    /* Only the low 16 bits of the poll result matter. */
    if ((u16)poll.result == 0) {
        *status_out = rfu_state_block()->unk_07;
    } else {
        *status_out = RFU_STATUS_FAILED;
    }

    return poll.state_addr;
}

Next rfu_getRFUStatus(void) {
    /* The original pops its entry return address into r1 and returns through it. */
    u32 return_address = LR;
    R2 = rfu_get_status(G(u8, R0), R2);
    R1 = return_address;
    RETURN_TO_CALLER();
}

/* ── rfu_MBOOT_CHILD_inheritanceLinkStatus ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* rfu_MBOOT_CHILD_inheritanceLinkStatus (0x081495CC): check the link-status
 * string and checksum in IWRAM, then, if both match, run the CpuSet copy and
 * set bit 7 of the link-status byte. Results are not returned in registers
 * (the original clobbers r0 and sets no flags for callers). */

#define INHERIT_CHECK_IWRAM_BASE 0x03000000u /* start of the checksummed IWRAM block */
#define INHERIT_CHECK_HALFWORDS  0x5Au       /* 90 halfwords = 180 bytes summed */
#define INHERIT_CHECK_MODE       0x5Au       /* SWI_CpuSet mode/count argument */

/* Compare the NUL-terminated string in ROM at `rom` with the bytes at `ram`.
 * The string is compared up to, but not including, its terminating zero. */
static bool inherit_string_matches(u32 rom, u32 ram) {
    u8 expected = LD8(rom);
    while (expected != 0) {
        if (expected != LD8(ram)) {
            return false;
        }
        rom++;
        ram++;
        expected = LD8(rom);
    }
    return true;
}

/* 16-bit additive checksum over the fixed IWRAM block. */
static u16 inherit_iwram_checksum(void) {
    u16 sum = 0;
    u16 *addr = unk_3000000;
    for (u32 i = 0; i < INHERIT_CHECK_HALFWORDS; i++) {
        sum = (u16)(sum + (u32)*addr);
        addr += 1;
    }
    return sum;
}

static void inherit_link_status_check(void) {
    /* The name string in ROM must match the RAM copy. */
    if (!inherit_string_matches(A_byte_81C03D8, A_byte_30000F0)) {
        return;
    }

    /* The checksum must match the value stored in IWRAM. */
    if (inherit_iwram_checksum() != byte_30000FA) {
        return;
    }

    /* Copy the block with CpuSet, then mark the link status as set. */
    bios_cpu_set((const void *)(uintptr_t)INHERIT_CHECK_IWRAM_BASE, (u32)(uintptr_t)dword_2010CC0, INHERIT_CHECK_MODE);

    u8 *status_ptr = (u8 *)dword_2010CC4;
    *status_ptr = *status_ptr | 0x80;
}

Next rfu_MBOOT_CHILD_inheritanceLinkStatus(void) {
    inherit_link_status_check();
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_stopMode ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
RfuReqCallbackResult handle_rfu_request_done(u8 reqId, u16 reqResult);
/* generated wrapper: rfu_STC_REQ_callback calls its typed function handle_rfu_request_done directly (C values, no guest registers) */
static inline void call_rfu_STC_REQ_callback_rfu_REQ_stopMode(u32 reqId, u32 reqResult) {
    handle_rfu_request_done((u8)reqId, (u16)reqResult);
}

void rfu_soft_reset(void);
/* generated wrapper: AgbRFU_SoftReset calls its typed function rfu_soft_reset directly (C values, no guest registers) */
static inline void call_AgbRFU_SoftReset_rfu_REQ_stopMode(void) {
    rfu_soft_reset();
}

typedef struct {
    u32 r4, r5, r6, r7, r8;
} call_rfu_STC_clearAPIVariables_result_rfu_REQ_stopMode;
/* register form: generated wrapper: rfu_STC_clearAPIVariables has no typed C interface yet */
static inline call_rfu_STC_clearAPIVariables_result_rfu_REQ_stopMode call_rfu_STC_clearAPIVariables_rfu_REQ_stopMode(
    void) {
    GUEST_CALL(rfu_STC_clearAPIVariables);
    return (call_rfu_STC_clearAPIVariables_result_rfu_REQ_stopMode){R4, R5, R6, R7, R8};
}

typedef struct {
    u32 r0, r3, r4, r5, r7, r8, r12;
} call_AgbRFU_checkID_result_rfu_REQ_stopMode;
/* register form: generated wrapper: AgbRFU_checkID has no typed C interface yet */
static inline call_AgbRFU_checkID_result_rfu_REQ_stopMode call_AgbRFU_checkID_rfu_REQ_stopMode(u32 r0, u32 r6) {
    R0 = r0;
    R6 = r6;
    GUEST_CALL(AgbRFU_checkID);
    return (call_AgbRFU_checkID_result_rfu_REQ_stopMode){R0, R3, R4, R5, R7, R8, R12};
}

void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_stopMode(u32 callback) {
    stwi_set_callback(callback);
}

/* register form: generated wrapper: STWI_send_StopModeREQ has no typed C interface yet */
static inline void call_STWI_send_StopModeREQ(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_StopModeREQ);
}

enum {
    REQ_STOP_MODE = 0x3D,           /* request command id reported to the request callback */
    STOP_MODE_ERR_IME_DISABLED = 6, /* request result: interrupts are master-disabled */
    ADAPTER_ID = 0x8001,            /* AgbRFU_checkID result when the wireless adapter answers */
    ADAPTER_ID_CHECK_TRIES = 8,
    SIO_MODE_MULTIPLAYER = 0x2000,
    oSTWIWork_TimerSelect = 0x0A,
    oSTWIWork_Error = 0x12,
};

#define TIMER_START_1024_CYCLES 0x830000   /* reload 0, control: enable, 1/1024 prescaler */
#define TIMER_WAIT_LIMIT        0x105FFFFu /* compared against the counter shifted up by 16 */

RfuReqCallbackResult handle_rfu_request_done(u8 reqId, u16 reqResult);
/* generated wrapper: rfu_STC_REQ_callback calls its typed function handle_rfu_request_done directly (C values, no guest registers) */
static inline void call_report_request_with_r2(u32 request, u32 result) {
    handle_rfu_request_done((u8)request, (u16)result);
}

/* Busy-wait on the hardware timer the wireless library reserves for itself. */
static void wait_on_rfu_timer(void) {
    u32 timer = A_Timer0Counter_Reload + (LD8(LD32(A_pSTWIWork) + oSTWIWork_TimerSelect) << 2);

    ST32(timer, 0);
    ST32(timer, TIMER_START_1024_CYCLES);
    while ((LD32(timer) << 16) <= TIMER_WAIT_LIMIT) {
    }
    ST32(timer, 0);
}

/* Ask the wireless adapter to enter stop mode. r9 and r11 are only handed on to
 * the STWI request sender. */
void request_stop_mode(u32 r9, u32 r11) {
    if (LD16(A_InterruptMasterEnableRegister) == 0) {
        /* The request cannot complete without interrupts: report the failure. */
        call_rfu_STC_REQ_callback_rfu_REQ_stopMode(REQ_STOP_MODE, STOP_MODE_ERR_IME_DISABLED);
        ST16(LD32(A_pSTWIWork) + oSTWIWork_Error, STOP_MODE_ERR_IME_DISABLED);
        return;
    }

    call_AgbRFU_SoftReset_rfu_REQ_stopMode();
    call_rfu_STC_clearAPIVariables_result_rfu_REQ_stopMode cleared = call_rfu_STC_clearAPIVariables_rfu_REQ_stopMode();
    call_AgbRFU_checkID_result_rfu_REQ_stopMode id =
        call_AgbRFU_checkID_rfu_REQ_stopMode(ADAPTER_ID_CHECK_TRIES, cleared.r6);

    if (id.r0 != ADAPTER_ID) {
        /* No adapter: put the serial port back in multiplayer mode and report success. */
        ST16(A_SIOControlRegister, SIO_MODE_MULTIPLAYER);
        call_report_request_with_r2(REQ_STOP_MODE, 0);
        return;
    }

    wait_on_rfu_timer();
    call_STWI_set_Callback_M_rfu_REQ_stopMode(A_rfu_CB_stopMode + 1);
    call_STWI_send_StopModeREQ(id.r7, id.r8, r9, r11, id.r12);
}

Next rfu_REQ_stopMode(void) {
    request_stop_mode(R9, R11);
    RETURN_TO_CALLER();
}

/* ── rfu_CB_stopMode ── */
RfuReqCallbackResult handle_rfu_request_done(u8 reqId, u16 reqResult);

enum {
    STOP_MODE_SIOCNT = 0x2000 /* serial control value that stops the link */
};

/* rfu_CB_stopMode: when the request result is zero, write the stop value to
 * the serial control register. Then always pass the request on to the RFU
 * STC request callback. */
static RfuReqCallbackResult rfu_CB_stop_mode(u32 mode, u32 value) {
    if (value == 0) {
        REG_SIOCNT = STOP_MODE_SIOCNT;
    }
    return handle_rfu_request_done(mode, value);
}

/* rfu_CB_stopMode(r0 = mode, r1 = value). The original leaves r2 = value and
 * r3 = mode before calling the callback, so the adapter sets them before the
 * call. Returns to the address saved in LR on entry. */
Next rfu_CB_stopMode(void) {
    u32 return_address = LR;
    RfuReqCallbackResult result = rfu_CB_stop_mode(R3 = R0 & 0xFF, R2 = R1 & 0xFFFF);
    R0 = return_address;
    R1 = result.r1;
    SET_FLAGS_NZ(result.flagsNZ);
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── rfu_REQBN_softReset_and_checkID ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void rfu_soft_reset(void);
/* generated wrapper: AgbRFU_SoftReset calls its typed function rfu_soft_reset directly (C values, no guest registers) */
static inline void call_AgbRFU_SoftReset(void) {
    rfu_soft_reset();
}

typedef struct {
    u32 r4, r5, r6, r7, r8;
} call_rfu_STC_clearAPIVariables_result_rfu_REQBN_softReset_and_checkID;
/* register form: generated wrapper: rfu_STC_clearAPIVariables has no typed C interface yet */
static inline call_rfu_STC_clearAPIVariables_result_rfu_REQBN_softReset_and_checkID
call_rfu_STC_clearAPIVariables_rfu_REQBN_softReset_and_checkID(void) {
    GUEST_CALL(rfu_STC_clearAPIVariables);
    return (call_rfu_STC_clearAPIVariables_result_rfu_REQBN_softReset_and_checkID){R4, R5, R6, R7, R8};
}

u32 check_wireless_adapter_id(u8 max_msec, u32 id);
typedef struct {
    u32 result;
    u32 value;
} call_AgbRFU_checkID_result;
/* generated wrapper: AgbRFU_checkID calls its typed function check_wireless_adapter_id directly (C values, no guest registers) */
static inline call_AgbRFU_checkID_result call_AgbRFU_checkID(u32 max_msec, u32 id) {
    u32 result = check_wireless_adapter_id((u8)max_msec, id);
    return (call_AgbRFU_checkID_result){result, 0};
}

/* Note on the failed check: the only captured call was "out of domain", so nothing
 * was compared. It reported no compile error or behaviour difference, and a review
 * against the assembly found none, so the logic is unchanged. This function is
 * still UNVERIFIED by test: it needs a comparable snapshot or a manual review. */

#define RFU_ID_CHECK_TIMEOUT 0x1E   /* argument given to AgbRFU_checkID */
#define SIO_MULTIPLAYER_MODE 0x2000 /* SIOCNT value written when the ID check returns 0 */

/* Soft-reset the wireless adapter, clear the library's state and check the adapter's ID.
 * If the check returns 0, the serial port is put into multiplayer mode.
 * r2 and r3 are only passed through when interrupts are disabled. */
RfuResetResult soft_reset_and_check_id(u32 r2, u32 r3) {
    RfuResetResult result;

    /* Refuse to run with the interrupt master enable off. */
    if (REG_IME == 0) {
        result.status = -1;
        result.r2 = r2;
        result.r3 = r3;
        return result;
    }

    call_AgbRFU_SoftReset();
    call_rfu_STC_clearAPIVariables_result_rfu_REQBN_softReset_and_checkID cleared =
        call_rfu_STC_clearAPIVariables_rfu_REQBN_softReset_and_checkID();
    call_AgbRFU_checkID_result check = call_AgbRFU_checkID(RFU_ID_CHECK_TIMEOUT, cleared.r6);

    result.status = check.result;
    result.r2 = check.result;
    result.r3 = check.value;

    if (check.result == 0) {
        REG_SIOCNT = SIO_MULTIPLAYER_MODE;
        result.r3 = SIO_MULTIPLAYER_MODE; /* the original leaves the value in r3 */
    }
    return result;
}

/* rfu_REQBN_softReset_and_checkID() -> r0 (r2, r3 also written) */
Next rfu_REQBN_softReset_and_checkID(void) {
    RfuResetResult result = soft_reset_and_check_id(R2, R3);
    R0 = result.status;
    R2 = result.r2;
    R3 = result.r3;
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_reset ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_reset(u32 callback) {
    stwi_set_callback(callback);
}

void stwi_send_reset_request(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);

/* Reset the RFU link: point the STWI callback at rfu_CB_reset (Thumb bit set),
 * then send the reset request. The caller's values are handed on to the
 * request unchanged. */
void send_rfu_reset_request(u32 passthrough_a, u32 passthrough_b, u32 passthrough_c, u32 passthrough_d,
                            u32 passthrough_e) {
    call_STWI_set_Callback_M_rfu_REQ_reset(A_rfu_CB_reset + 1);
    stwi_send_reset_request(passthrough_a, passthrough_b, passthrough_c, passthrough_d, passthrough_e);
}

/* rfu_REQ_reset: 08149754-08149768 THUMB, bn6f libs.s:12104 */
Next rfu_REQ_reset(void) {
    send_rfu_reset_request(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_CB_reset ── */
void clear_rfu_api_variables(void);
RfuReqCallbackResult handle_rfu_request_done(u8 reqId, u16 reqResult);

enum {
    /* what the API clear leaves in the two scratch values the dispatcher may pass through */
    CLEAR_LEFTOVER_SIZE = 4,
    CLEAR_LEFTOVER_VALUE = 0,
};

/* Wireless adapter "reset" command finished: if it succeeded, clear the RFU
 * library's state, then pass the command and result on to the game's callback.
 * The clear's two leftover values are stored before the callback runs, so that a
 * dispatched handler can still replace them. Returns what the dispatcher leaves. */
static RfuReqCallbackResult rfu_reset_complete(u8 req_command, u16 req_result, u32 *leftover_size,
                                               u32 *leftover_value) {
    if (req_result == 0) {
        clear_rfu_api_variables();
        *leftover_size = CLEAR_LEFTOVER_SIZE;
        *leftover_value = CLEAR_LEFTOVER_VALUE;
    }

    return handle_rfu_request_done(req_command, req_result);
}

/* rfu_CB_reset(r0 = request command, r1 = request result)
 * r0 ends as the caller's return address (pop {r0}; bx r0). */
Next rfu_CB_reset(void) {
    u32 returnAddress = LR;
    RfuReqCallbackResult r = rfu_reset_complete((u8)R0, (u16)R1, &R2, &R3);
    R0 = returnAddress;
    R1 = r.r1;
    SET_FLAGS_NZ(r.flagsNZ);
    cpu.c = r.carry;
    cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_configSystem ── */
/* Frames per second times 10: divided by the MC timer to get the watch interval. */
#define RFU_MC_TIMER_DIVIDEND 600

enum {
    RFU_AVAIL_SLOT_MASK = 3,      /* available-slot bits of the system config word */
    RFU_SYSTEM_CONFIG_BITS = 0x3C /* bits always set in the system config word */
};

/* The part of the rfu fixed state written here; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x1A];
    u16 watchInterval;
} RfuReqConfigSystemRecord;

void stwi_set_callback(u32 callback);
void send_system_config_req(u16 config_word, u8 config_byte1, u8 config_byte2, u32 pass_a, u32 pass_b, u32 pass_c,
                            u32 pass_d, u32 pass_e, u32 pass_f);

/* Send the wireless adapter's system configuration request, then derive the
 * watch interval from the MC timer (1 if the timer is 0).
 * The command words are handed on unchanged to the request sender. */
void rfu_req_config_system(u32 availSlotFlag, u32 maxMFrame, u32 mcTimer, u32 commandWordA, u32 commandWordB,
                           u32 commandWordC, u32 commandWordD, u32 commandWordE, u32 commandWordF) {
    u8 frames = maxMFrame;
    u8 timer = mcTimer;

    stwi_set_callback(A_rfu_STC_REQ_callback + 1);
    send_system_config_req((availSlotFlag & RFU_AVAIL_SLOT_MASK) | RFU_SYSTEM_CONFIG_BITS, frames, timer, commandWordA,
                           commandWordB, commandWordC, commandWordD, commandWordE, commandWordF);

    if (timer == 0) {
        (dword_2010CC4)->watchInterval = 1;
    } else {
        /* Keep interrupts off around the BIOS division. */
        u16 savedIme = REG_IME;
        REG_IME = 0;
        u32 interval = bios_divide(RFU_MC_TIMER_DIVIDEND, timer).quotient;
        (dword_2010CC4)->watchInterval = interval;
        REG_IME = savedIme;
    }
}

/* rfu_REQ_configSystem(r0 = available slot flags, r1 = max MFrame, r2 = MC timer) */
Next rfu_REQ_configSystem(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6;
    rfu_req_config_system(R0, R1, R2, R3, R7, R8, R9, R11, R12);
    R4 = savedR4, R5 = savedR5, R6 = savedR6;
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_configGameData ── */
enum {
    GAME_NAME_LENGTH_rfu_REQ_configGameData = 13, /* game name bytes copied into the block */
    CHECKSUM_LENGTH = 8,                          /* leading bytes of each name that are summed */
    SERIAL_NO_HIGH_SHIFT = 8,                     /* position of the serial number's high byte */
    SERIAL_NO_MBOOT_FLAG = 0x80                   /* set in the high byte for a multiboot game */
};

/* The 16-byte game configuration block; layout as this function uses it. */
typedef struct {
    u8 serialNoLow;
    u8 serialNoHigh;
    u8 gameName[GAME_NAME_LENGTH_rfu_REQ_configGameData];
    u8 checksum;
} GameNameBlock_rfu_REQ_configGameData;

void stwi_set_callback(u32 callback);
void send_game_config_req(GameNameBlock *game, u8 *userName, u32 callbackContextA, u32 callbackContextB,
                          u32 callbackContextC, u32 callbackContextD, u32 callbackContextE, u32 callback);

/* Game-config request: build the block, register the reply callback and send it.
 * The checksum is the inverted 8-bit sum of the first bytes of the user name and
 * the game name. A multiboot game gets its flag bit set and the last byte of the
 * game name cleared. */
static void send_game_config_request(GameNameBlock_rfu_REQ_configGameData *block, u8 mbootFlag, u16 serialNo,
                                     u8 *gameName, u8 *userName, u32 callbackContextC, u32 callbackContextD,
                                     u32 callbackContextE, u32 callback) {
    u8 serialNoHigh = serialNo >> SERIAL_NO_HIGH_SHIFT;
    u8 checksum = 0;
    u32 i;

    block->serialNoLow = serialNo;
    if (mbootFlag != 0) {
        serialNoHigh |= SERIAL_NO_MBOOT_FLAG;
    }
    block->serialNoHigh = serialNoHigh;

    for (i = 0; i < GAME_NAME_LENGTH_rfu_REQ_configGameData; i++) {
        block->gameName[i] = gameName[i];
    }

    for (i = 0; i < CHECKSUM_LENGTH; i++) {
        checksum += userName[i];
        checksum += gameName[i];
    }
    block->checksum = ~checksum;
    if (mbootFlag != 0) {
        block->gameName[GAME_NAME_LENGTH_rfu_REQ_configGameData - 1] = 0;
    }

    stwi_set_callback(callback);
    send_game_config_req((GameNameBlock *)block, userName, checksum, (uintptr_t)userName, callbackContextC,
                         callbackContextD, callbackContextE, callback);
}

/* rfu_REQ_configGameData(r0 = flag, r1 = serial number, r2 = game name, r3 = user name) */
Next rfu_REQ_configGameData(void) {
    u32 savedR4 = R4, savedR5 = R5, savedR6 = R6, savedR7 = R7;
    SP = SP - 0x10;                    /* request block lives at SP; the callee reads it from guest memory */
    R12 = A_rfu_CB_configGameData + 1; /* Thumb entry of the callback, left in r12 */
    send_game_config_request(G(GameNameBlock_rfu_REQ_configGameData, SP), (u8)R0, (u16)R1, G(u8, R2), G(u8, R3), R8, R9,
                             R11, R12);
    SP = SP + 0x10;
    R4 = savedR4, R5 = savedR5, R6 = savedR6, R7 = savedR7;
    RETURN_TO_CALLER();
}

/* ── rfu_CB_configGameData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* register form: generated wrapper: rfu_STC_REQ_callback has no typed C interface yet */
static inline void call_rfu_STC_REQ_callback_rfu_CB_configGameData(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_REQ_callback);
}

/* Offsets inside the RFU state block (pointed to by A_dword_2010CC0). */
#define RFU_STATE_STATUS_WORD 0x98 /* 16-bit status word from the config packet */
#define RFU_STATE_FLAG_BYTE   0x97 /* 1 if the status word's bit 15 was set, else 0 */
#define RFU_STATE_BLOCK_A     0x9A /* 13 bytes copied from the packet */
#define RFU_STATE_BLOCK_B     0xA9 /* 8 bytes copied from the packet */
#define RFU_STATUS_FLAG_BIT   0x8000

/* Offsets inside the received config packet (pointed to by pSTWIWork + 0x24). */
#define PACKET_STATUS_LO 4
#define PACKET_STATUS_HI 5
#define PACKET_BLOCK_A   6 /* 13 bytes */

/* Copy the game-data fields of the received config packet into the RFU state.
 * The packet's bit-15 flag moves into its own byte, and the status word is
 * stored with that bit cleared.
 * register form: the copy loops leave r2 = 8 and r3 = &(u32)(uintptr_t)dword_2010CC0 behind,
 * and the RFU callback passes them through unchanged (its wrapper only takes
 * r0/r1), so they must hold these values when the callback is called. */
static void store_game_data_from_packet(void) {
    Rec_store_game_data_from_packet_packet *packet =
        G(Rec_store_game_data_from_packet_packet, LD32(LD32(A_pSTWIWork) + 0x24));
    u8 *rfu_state = G(u8, LD32(A_dword_2010CC0));
    u16 *status_addr = G(u16, (u32)(uintptr_t)rfu_state + RFU_STATE_STATUS_WORD);
    u16 status;
    u32 src;
    u32 i;

    /* The original first stores the low byte as a halfword, then the full word. */
    ST16((u32)(uintptr_t)status_addr, LD8((u32)(uintptr_t)packet + PACKET_STATUS_LO));
    status =
        (u16)(LD8((u32)(uintptr_t)packet + PACKET_STATUS_LO) | (LD8((u32)(uintptr_t)packet + PACKET_STATUS_HI) << 8));
    ST16((u32)(uintptr_t)status_addr, status);

    if (status & RFU_STATUS_FLAG_BIT) {
        status ^= RFU_STATUS_FLAG_BIT;
        ST16((u32)(uintptr_t)status_addr, status);
        ST8((u32)(uintptr_t)rfu_state + RFU_STATE_FLAG_BYTE, 1);
    } else {
        ST8((u32)(uintptr_t)rfu_state + RFU_STATE_FLAG_BYTE, 0);
    }

    /* 13 bytes from packet offset 6, then skip one byte. */
    src = (u32)(uintptr_t)packet + PACKET_BLOCK_A;
    for (i = 0; i < 13; i++) {
        u8 value = LD8(src);
        ST8((u32)(uintptr_t)rfu_state + RFU_STATE_BLOCK_A + i, value);
        src++;
    }
    src++;

    /* 8 bytes from packet offset 20. */
    for (i = 0; i < 8; i++) {
        u8 value = LD8(src);
        ST8((u32)(uintptr_t)rfu_state + RFU_STATE_BLOCK_B + i, value);
        src++;
    }

    /* Leftover loop state, see the note above. */
    R2 = 8;
    R3 = A_dword_2010CC0;
}

/* Store the config data only when mode is 0; then always forward the request
 * to the RFU callback.
 * register form: the original sets r12 to the request before anything else,
 * and the callback sees it as a pass-through register (not a wrapper argument). */
static void configure_game_data(u8 request, u16 mode) {
    R12 = request;
    if (mode == 0) {
        store_game_data_from_packet();
    }
    call_rfu_STC_REQ_callback_rfu_CB_configGameData((u32)request, (u32)mode);
}

/* rfu_CB_configGameData(r0 = request, r1 = mode) */
Next rfu_CB_configGameData(void) {
    u32 return_address = LR; /* saved on entry; the original pops it into r0 on exit */
    configure_game_data((u8)R0, (u16)R1);
    R0 = return_address;
    RETURN_TO_CALLER();
}

/* ── rfu_CB_startSearchChild ── */
RfuReqCallbackResult handle_rfu_request_done(u8 reqId, u16 reqResult);

/* Reply callback for "start searching for a child": a zero (successful) status sets a flag byte in the
 * link state object, then the command and status go on to the general REQ callback. */
static RfuReqCallbackResult start_search_child(u32 req_id, u32 req_result) {
    if (req_result == 0) {
        Rec_start_search_child_object *link_state = (Rec_start_search_child_object *)dword_2010CC4;
        link_state->unk_09 = 1;
    }
    return handle_rfu_request_done(req_id, req_result);
}

/* rfu_CB_startSearchChild(r0 = request command, r1 = request status) */
Next rfu_CB_startSearchChild(void) {
    /* The original pops the entry lr into r0 to return through it, so r0 leaves as that address. */
    u32 return_addr = LR;
    /* The original leaves the narrowed status in r2 and the narrowed command in r3 across the call. */
    RfuReqCallbackResult result = start_search_child(R3 = R0 & 0xFF, R2 = R1 & 0xFFFF);
    R0 = return_addr;
    R1 = result.r1;
    SET_FLAGS_NZ(result.flagsNZ);
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── rfu_STC_clearLinkStatus ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 rfu_clear_all_slots_rfu_clearAllSlot(void);
/* generated wrapper: rfu_clearAllSlot calls its typed function rfu_clear_all_slots_rfu_clearAllSlot directly (C values, no guest registers) */
static inline void call_rfu_clearAllSlot(void) {
    rfu_clear_all_slots_rfu_clearAllSlot();
}

/* CpuSet control word: fill, 16-bit units, 0x40 halfwords (0x80 bytes). */
#define CLEAR_LINK_CPUSET_MODE 0x1000040

enum { RFU_SLOT_COUNT_rfu_STC_clearLinkStatus = 4, RFU_PARTNER_DATA_SIZE = 0x80 };

/* Wireless link status, layout as this function uses it. */
typedef struct {
    u8 unk_00;
    u8 connCount;
    u8 connSlotFlag;
    u8 linkLossSlotFlag;
    u8 pad_04[3];
    u8 getNameFlag;
    u8 findParentCount;
    u8 pad_09[1];
    u8 strength[RFU_SLOT_COUNT_rfu_STC_clearLinkStatus];
    u8 pad_0E[6];
    u8 partnerData[RFU_PARTNER_DATA_SIZE];
} ClearLinkStatusRecord;

/* Values the original leaves in r2 and r3 for its callers. */

/* Zero-fill the partner data block of the link status. */
static void clear_link_status_block(void) {
    const u32 zero = 0;
    bios_cpu_set(&zero, (uintptr_t)((ClearLinkStatusRecord *)dword_2010CC0)->partnerData, CLEAR_LINK_CPUSET_MODE);
}

/* Clear all RFU slots and reset the link status counters and per-slot flags.
 * With full_clear set, also wipe the partner data block and the found parent count. */
ClearLinkStatusResult clear_link_status(u8 full_clear) {
    ClearLinkStatusResult result = {A_dword_2010CC0, 0};
    u8 slot;

    call_rfu_clearAllSlot();

    if (full_clear != 0) {
        clear_link_status_block();
        ((ClearLinkStatusRecord *)dword_2010CC0)->findParentCount = 0;
    }

    for (slot = 0; slot < RFU_SLOT_COUNT_rfu_STC_clearLinkStatus; slot++) {
        ((ClearLinkStatusRecord *)dword_2010CC0)->strength[slot] = 0;
    }

    (dword_2010CC0)->connCount = 0;
    ((ClearLinkStatusRecord *)dword_2010CC0)->connSlotFlag = 0;
    ((ClearLinkStatusRecord *)dword_2010CC0)->linkLossSlotFlag = 0;
    ((ClearLinkStatusRecord *)dword_2010CC0)->getNameFlag = 0;

    return result;
}

/* rfu_STC_clearLinkStatus(r0 = full clear flag) -> r2, r3 */
Next rfu_STC_clearLinkStatus(void) {
    ClearLinkStatusResult result = clear_link_status((u8)R0);
    R2 = result.status_ptr_addr;
    R3 = result.zero;
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_pollSearchChild ── */
void stwi_set_callback(u32 callback);
void send_sc_polling_req(u32 reg7, u32 reg8, u32 reg9, u32 reg11, u32 reg12);

/* Point the RFU callback at rfu_CB_pollAndEndSearchChild (Thumb bit set),
 * then send the child-search polling request. The carried values are not used
 * here; they are handed on to the request routine unchanged. */
void rfu_start_poll_search_child(u32 carried_a, u32 carried_b, u32 carried_c, u32 carried_d, u32 carried_e) {
    stwi_set_callback(A_rfu_CB_pollAndEndSearchChild + 1);
    send_sc_polling_req(carried_a, carried_b, carried_c, carried_d, carried_e);
}

/* rfu_REQ_pollSearchChild: no flag outputs. */
Next rfu_REQ_pollSearchChild(void) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6;
    rfu_start_poll_search_child(R7, R8, R9, R11, R12);
    R4 = kept_r4;
    R5 = kept_r5;
    R6 = kept_r6;
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_endSearchChild ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
void send_SC_EndREQ(u32 r7_in, u32 r8_in, u32 r9_in, u32 r11_in, u32 r12_in);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_endSearchChild(u32 callback) {
    stwi_set_callback(callback);
}

/* rfu_REQ_endSearchChild (0x08149A0C): point the STWI callback at the
 * search-child poll routine, then send the end-search request. The carried
 * values are whatever the caller held on entry; they are only handed on to the
 * request sender. */
void end_search_child_request(u32 carried_a, u32 carried_b, u32 carried_c, u32 carried_d, u32 carried_e) {
    call_STWI_set_Callback_M_rfu_REQ_endSearchChild(A_rfu_CB_pollAndEndSearchChild + 1);
    send_SC_EndREQ(carried_a, carried_b, carried_c, carried_d, carried_e);
}

/* Thin adapter: the outputs are left as the callees set them. */
Next rfu_REQ_endSearchChild(void) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6;
    end_search_child_request(R7, R8, R9, R11, R12);
    R4 = kept_r4;
    R5 = kept_r5;
    R6 = kept_r6;
    RETURN_TO_CALLER();
}

/* ── rfu_CB_pollAndEndSearchChild ── */
void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_CB_pollAndEndSearchChild(u32 callback) {
    stwi_set_callback(callback);
}

ChildListRegs read_child_list(u32 entry_r12);
void send_system_status_req(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);
CommandEndPoll poll_command_end(void);
RfuReqCallbackResult handle_rfu_request_done(u8 reqId, u16 reqResult);

enum {
    REQ_POLL_SEARCH_CHILD = 0x1A,
    REQ_END_SEARCH_CHILD = 0x1B,
    LINK_MODE_NEUTRAL_rfu_CB_pollAndEndSearchChild = 0xFF, /* neither parent nor child */
    OWN_ID_OFFSET = 0x94,
    SEARCH_START_FLAG_OFFSET = 9,
    RESPONSE_PACKET_OFFSET = 0xDC,
};

/* Wireless link status, layout as this function uses it */
typedef struct {
    u8 parentChild;
    u8 pad_01[OWN_ID_OFFSET - 1];
    u16 ownId;
} SearchChildLinkStatus;

/* Wireless library static state, layout as this function uses it */
typedef struct {
    u8 pad_00[SEARCH_START_FLAG_OFFSET];
    u8 searchStartFlag;
} SearchChildStaticState;

/* Wireless command work block, layout as this function uses it */
typedef struct {
    u8 pad_00[RESPONSE_PACKET_OFFSET];
    Rec_poll_and_end_search_child_response_packet *responsePacket;
} SearchChildCommandWork;

/* Values the library calls leave behind, which the caller of the callback still sees */
typedef struct {
    u32 first;
    u32 second;
    u32 third;
} SearchChildLeftovers;

/* Rebuild the child list if the request succeeded; otherwise the incoming values stay. */
static SearchChildLeftovers refresh_child_list(u16 result, u32 incoming_first, u32 incoming_second, u32 carried_second,
                                               u32 carried_fifth) {
    SearchChildLeftovers leftovers = {incoming_first, incoming_second, carried_fifth};

    if (result == 0) {
        ChildListRegs list = read_child_list(carried_fifth);

        leftovers.first = list.remaining_or_status_address;
        leftovers.second = carried_second;
        leftovers.third = list.status_address;
    }

    return leftovers;
}

/* Update the parent's own ID in the link status for the "poll" and "end" search requests.
 * The carried values are only passed along to the library call that takes them. */
static SearchChildLeftovers update_search_child_id(u8 request, u32 carried_first, u32 carried_second, u32 carried_third,
                                                   u32 carried_fourth, u32 carried_fifth, u32 incoming_first,
                                                   u32 incoming_second) {
    SearchChildLeftovers leftovers = {incoming_first, incoming_second, carried_fifth};

    if (request == REQ_POLL_SEARCH_CHILD) {
        /* If we don't have our own ID yet, ask the adapter for its system status */
        if (((SearchChildLinkStatus *)dword_2010CC0)->ownId == 0) {
            CommandEndPoll poll;

            call_STWI_set_Callback_M_rfu_CB_pollAndEndSearchChild(A_rfu_CB_defaultCallback + 1);
            send_system_status_req(carried_first, carried_second, carried_third, carried_fourth, carried_fifth);

            poll = poll_command_end();
            leftovers.first = poll.state_addr;
            leftovers.second = A_pSTWIWork;

            if ((u16)poll.result == 0) {
                SearchChildLinkStatus *link_status = (SearchChildLinkStatus *)dword_2010CC0;
                SearchChildCommandWork *command_work = (SearchChildCommandWork *)dword_2010CC8;

                link_status->ownId = command_work->responsePacket->unk_04;
            }
        }
    } else if (request == REQ_END_SEARCH_CHILD) {
        SearchChildLinkStatus *link_status = (SearchChildLinkStatus *)dword_2010CC0;

        /* Forget our ID if we are neither parent nor child */
        if (link_status->parentChild == LINK_MODE_NEUTRAL_rfu_CB_pollAndEndSearchChild) {
            link_status->ownId = 0;
        }

        ((SearchChildStaticState *)dword_2010CC4)->searchStartFlag = 0;
    }

    return leftovers;
}

/* rfu_CB_pollAndEndSearchChild(r0 = request command, r1 = request result):
 * completion callback for the "poll / end search for child" requests; ends by
 * forwarding the result to the game's REQ callback. */
Next rfu_CB_pollAndEndSearchChild(void) {
    u32 return_address = LR, held_value = R6, command = R0, status = R1, held_r7 = R7, held_r8 = R8, held_r9 = R9;
    SearchChildLeftovers leftovers = refresh_child_list((u16)status, R2, R3, R8, R12);

    R2 = leftovers.first, R3 = leftovers.second, R12 = leftovers.third, R7 = held_r7, R8 = held_r8, R9 = held_r9;
    leftovers = update_search_child_id((u8)command, R7, R8, R9, R11, R12, R2, R3);
    RfuReqCallbackResult r =
        (R2 = leftovers.first, R3 = leftovers.second, handle_rfu_request_done((u8)command, (u16)status));
    R0 = return_address, R1 = r.r1, R6 = held_value, cpu.c = r.carry, cpu.v = r.overflow;
    SET_FLAGS_NZ(r.flagsNZ);
    RETURN_TO_CALLER();
}

/* ── rfu_STC_readChildList ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_STC_readChildList(u32 callback) {
    stwi_set_callback(callback);
}

typedef struct {
    u32 r4, r5, r8, r12;
} call_STWI_send_LinkStatusREQ_result;
/* register form: generated wrapper: STWI_send_LinkStatusREQ has no typed C interface yet */
static inline call_STWI_send_LinkStatusREQ_result call_STWI_send_LinkStatusREQ(u32 r7, u32 r8, u32 r12) {
    R7 = r7;
    R8 = r8;
    R12 = r12;
    GUEST_CALL(STWI_send_LinkStatusREQ);
    return (call_STWI_send_LinkStatusREQ_result){R4, R5, R8, R12};
}

CommandEndPoll poll_command_end(void);
typedef struct {
    u32 result;
    u32 state_addr;
} call_STWI_poll_CommandEnd_result_rfu_STC_readChildList;
/* generated wrapper: STWI_poll_CommandEnd calls its typed function poll_command_end directly (C values, no guest registers) */
static inline call_STWI_poll_CommandEnd_result_rfu_STC_readChildList call_STWI_poll_CommandEnd_rfu_STC_readChildList(
    void) {
    CommandEndPoll result = poll_command_end();
    return (call_STWI_poll_CommandEnd_result_rfu_STC_readChildList){result.result, result.state_addr};
}

/* 36 bytes: the original's pushes (32) plus its 4-byte local buffer */
#define CHILD_LIST_FRAME 36

/* Read the RFU child list after a link status request: for each connected child that is
 * neither already listed nor pending, count how long its link status has been present and,
 * once it passes 3, add the child to the link status table.
 *
 * FIXED BUG (docs/ORIGINAL_BUGS.md, 10): when the request fails no child has a link strength. The original then reads the
 * stack buffer it never filled.
 *
 * register form: the 4-byte link-status buffer lives on the guest stack, as in the original, and the callees' frames
 * stay below it. */
ChildListRegs read_child_list(u32 entry_r12) {
    ChildListRegs regs;
    u8 *link_strength;
    u32 entry;
    u32 remaining;

    SP -= CHILD_LIST_FRAME;
    link_strength = G(u8, SP);
    ST32(SP, 0);

    remaining = LD8(LD32(LD32(A_dword_2010CC8) + 0xDC) + 1);
    regs.remaining_or_status_address = remaining;
    regs.status_address = entry_r12;

    if (remaining != 0) {
        /* keep the received packet's second word; the status request overwrites it */
        u32 saved_word = LD32(LD32(LD32(A_dword_2010CC8) + 0xDC) + 4);

        call_STWI_set_Callback_M_rfu_STC_readChildList(A_rfu_CB_defaultCallback + 1);
        call_STWI_send_LinkStatusREQ_result sent = call_STWI_send_LinkStatusREQ(A_eToolkit, remaining, entry_r12);
        remaining = sent.r8;
        regs.status_address = sent.r12;

        call_STWI_poll_CommandEnd_result_rfu_STC_readChildList poll = call_STWI_poll_CommandEnd_rfu_STC_readChildList();
        regs.remaining_or_status_address = poll.state_addr;
        if ((u16)poll.result == 0) {
            u8 *src = G(u8, LD32(LD32(A_dword_2010CC8) + 0xDC) + 4);
            u32 i;
            for (i = 0; i < 4; i++) {
                ST8((u32)(uintptr_t)link_strength + i, LD8((u32)(uintptr_t)src + i));
            }
            regs.remaining_or_status_address = i;
        }

        ST32(LD32(LD32(A_dword_2010CC8) + 0xDC) + 4, saved_word);
    }

    /* child entries are 4 bytes each: u16 id, u8 slot */
    entry = LD32(LD32(A_dword_2010CC8) + 0xDC) + 4;

    while (remaining != 0) {
        u32 slot = LD8(entry + 2);
        regs.remaining_or_status_address = slot;

        if (slot <= 3) {
            Rec_read_child_list_link_status *link_status = G(Rec_read_child_list_link_status, LD32(A_dword_2010CC0));
            if (((LD8((u32)(uintptr_t)link_status + 2) >> slot) & 1) == 0 &&
                ((LD8((u32)(uintptr_t)link_status + 3) >> slot) & 1) == 0) {
                u8 *counter;

                regs.status_address = A_dword_2010CC4;

                if (LD8((u32)(uintptr_t)link_strength + slot) != 0) {
                    counter = G(u8, LD32(A_dword_2010CC4) + 0xE + slot);
                    ST8((u32)(uintptr_t)counter, LD8((u32)(uintptr_t)counter) + 1);
                }

                counter = G(u8, LD32(A_dword_2010CC4) + 0xE + slot);
                if (LD8((u32)(uintptr_t)counter) > 3) {
                    /* the child has been seen long enough: register it */
                    Rec_read_child_list_table *table;
                    u8 *flags;
                    u32 child_offset;
                    u16 *rfu_static;

                    ST8((u32)(uintptr_t)counter, 0);
                    ST8(LD32(A_dword_2010CC0) + 0xA + slot, 0xFF);

                    table = G(Rec_read_child_list_table, LD32(A_dword_2010CC0));
                    ST8((u32)(uintptr_t)table + 2,
                        (1 << slot) | LD8((u32)(uintptr_t)table + 2)); /* connected slot bits */

                    table = G(Rec_read_child_list_table, LD32(A_dword_2010CC0));
                    ST8((u32)(uintptr_t)table + 1, LD8((u32)(uintptr_t)table + 1) + 1); /* child count */

                    child_offset = slot << 5;
                    table = G(Rec_read_child_list_table, LD32(A_dword_2010CC0) + child_offset);
                    ST16((u32)(uintptr_t)table + 0x14, LD16(entry)); /* child id */
                    ST8((u32)(uintptr_t)table + 0x16, slot);

                    ST8(LD32(A_dword_2010CC0), 1);

                    flags = G(u8, LD32(A_dword_2010CC4));
                    ST8((u32)(uintptr_t)flags, LD8((u32)(uintptr_t)flags) & 0x7F);

                    rfu_static = G(u16, LD32(A_dword_2010CC4));
                    ST16((u32)(uintptr_t)rfu_static + 0x12 + (slot << 1),
                         LD16(LD32(A_dword_2010CC0) + child_offset + 0x14));

                    regs.remaining_or_status_address = A_dword_2010CC4;
                }
            }
        }

        remaining = (u8)(remaining - 1);
        entry += 4;
    }

    SP += CHILD_LIST_FRAME;
    return regs;
}

/* rfu_STC_readChildList() -> r2, r3 (= entry r8), r12; r7-r10 are restored */
Next rfu_STC_readChildList(void) {
    u32 entry_r7 = R7, entry_r8 = R8, entry_r9 = R9, entry_r10 = R10;
    ChildListRegs regs = read_child_list(R12);
    R2 = regs.remaining_or_status_address;
    R3 = R8 = entry_r8;
    R7 = entry_r7;
    R9 = entry_r9, R10 = entry_r10;
    R12 = regs.status_address;
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_startSearchParent ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
void send_SP_StartREQ(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_startSearchParent(u32 callback) {
    stwi_set_callback(callback);
}

/* Ask the RFU link layer to start searching for a parent: install the
 * completion callback, then send the StartREQ command. The five carried
 * values are not used here; they are handed on unchanged to the sender. */
void request_start_search_parent(u32 carried_first, u32 carried_second, u32 carried_third, u32 carried_fourth,
                                 u32 carried_fifth) {
    call_STWI_set_Callback_M_rfu_REQ_startSearchParent(A_rfu_CB_startSearchParent + 1);
    send_SP_StartREQ(carried_first, carried_second, carried_third, carried_fourth, carried_fifth);
}

Next rfu_REQ_startSearchParent(void) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6;
    request_start_search_parent(R7, R8, R9, R11, R12);
    R4 = kept_r4;
    R5 = kept_r5;
    R6 = kept_r6;
    RETURN_TO_CALLER();
}

/* ── rfu_CB_startSearchParent ── */
ClearLinkStatusResult clear_link_status(u8 full_clear);
RfuReqCallbackResult handle_rfu_request_done(u8 reqId, u16 reqResult);

/* rfu_CB_startSearchParent: 08149BF8-08149C1C THUMB, bn6f libs.s:12778.
 * Starts a parent-side link search request. A zero request_arg first clears the link status,
 * then the request is passed to the REQ callback, whose second result and flags are returned.
 * The status pointer address and zero left by the clear are stored before the REQ callback runs:
 * a handler it dispatches may replace them, otherwise they stay. Without a clear they are not
 * written. */
static RfuReqCallbackResult start_search_parent(u8 request_type, u16 request_arg, u32 *status_ptr_addr, u32 *zero) {
    if (request_arg == 0) {
        ClearLinkStatusResult cleared = clear_link_status(0);
        *status_ptr_addr = cleared.status_ptr_addr;
        *zero = cleared.zero;
    }
    return handle_rfu_request_done(request_type, request_arg);
}

/* rfu_CB_startSearchParent(r0 = request_type, r1 = request_arg), return address in lr.
 * The original pops the saved return address into r0 and branches through it, so r0 is
 * loaded with the entry lr. The REQ callback's r1 and flags are left as the results; r2 and r3
 * receive what the clear leaves behind. */
Next rfu_CB_startSearchParent(void) {
    u32 return_address = LR;
    RfuReqCallbackResult result = start_search_parent((u8)R0, (u16)R1, &R2, &R3);
    R0 = return_address;
    R1 = result.r1;
    SET_FLAGS_NZ(result.flagsNZ);
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_pollSearchParent ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
void send_sp_polling_request(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_pollSearchParent(u32 callback) {
    stwi_set_callback(callback);
}

/* Point the RFU callback at the parent-search poll handler (Thumb bit set),
 * then send the polling request. The caller's carried values are handed on to
 * the request unchanged. */
void send_search_parent_poll(u32 carried_first, u32 carried_second, u32 carried_third, u32 carried_fourth,
                             u32 carried_fifth) {
    call_STWI_set_Callback_M_rfu_REQ_pollSearchParent(A_rfu_CB_pollSearchParent + 1);
    send_sp_polling_request(carried_first, carried_second, carried_third, carried_fourth, carried_fifth);
}

/* rfu_REQ_pollSearchParent: inputs r7 r8 r9 r10 r11 r12 lr; outputs r5-r12 are left by the callee. */
Next rfu_REQ_pollSearchParent(void) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6;
    send_search_parent_poll(R7, R8, R9, R11, R12);
    R4 = kept_r4;
    R5 = kept_r5;
    R6 = kept_r6;
    RETURN_TO_CALLER();
}

/* ── rfu_CB_pollSearchParent ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r12;
} call_rfu_STC_readParentCandidateList_result;
/* register form: generated wrapper: rfu_STC_readParentCandidateList has no typed C interface yet */
static inline call_rfu_STC_readParentCandidateList_result call_rfu_STC_readParentCandidateList(void) {
    GUEST_CALL(rfu_STC_readParentCandidateList);
    return (call_rfu_STC_readParentCandidateList_result){R2, R3, R4, R5, R6, R7, R8, R12};
}

/* register form: generated wrapper: rfu_STC_REQ_callback has no typed C interface yet */
static inline void call_rfu_STC_REQ_callback_rfu_CB_pollSearchParent(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_REQ_callback);
}

/* rfu_CB_pollSearchParent: 08149C30-08149C54 THUMB, bn6f libs.s:12816
 *
 * Search-poll callback for the RFU (wireless link) parent search. When the
 * search parameter is zero, it first reads the parent candidate list, then
 * always forwards the request to rfu_STC_REQ_callback.
 */
static void poll_search_parent(u8 callback_id, u16 search_param) {
    if (search_param == 0) {
        call_rfu_STC_readParentCandidateList();
    }
    call_rfu_STC_REQ_callback_rfu_CB_pollSearchParent(callback_id, search_param);
}

/* rfu_CB_pollSearchParent(r0 = callback_id, r1 = search_param), returns to the caller.
 * The original pops its saved return address into r0 and branches with bx r0,
 * so r0 is set to the entry lr before returning. r4 and r5 are preserved. */
Next rfu_CB_pollSearchParent(void) {
    u32 return_address = LR;
    poll_search_parent((u8)R0, (u16)R1);
    R0 = return_address;
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_endSearchParent ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_endSearchParent(u32 callback) {
    stwi_set_callback(callback);
}

void send_sp_end_request(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);

/* rfu_REQ_endSearchParent (08149C54): switch the wireless callback to the REQ handler
 * and send the request that ends the parent search. The five caller values are only
 * handed on to the end request. */
void end_search_parent(u32 caller_value_a, u32 caller_value_b, u32 caller_value_c, u32 caller_value_d,
                       u32 caller_value_e) {
    call_STWI_set_Callback_M_rfu_REQ_endSearchParent(A_rfu_STC_REQ_callback + 1);
    send_sp_end_request(caller_value_a, caller_value_b, caller_value_c, caller_value_d, caller_value_e);
}

/* rfu_REQ_endSearchParent: thin adapter for the typed function above. */
Next rfu_REQ_endSearchParent(void) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6;
    u32 return_address = LR;
    end_search_parent(R7, R8, R9, R11, R12);
    LR = return_address;
    R4 = kept_r4;
    R5 = kept_r5;
    R6 = kept_r6;
    RETURN_TO_CALLER();
}

/* ── rfu_STC_readParentCandidateList ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
/* Constants of the RFU parent-candidate scan (bn6f). */
enum {
    CANDIDATE_TABLE_PAD_SIZE = 8, /* bytes before the stored-candidate count */
    CANDIDATE_GAP_SIZE = 11,      /* bytes between the count and the first entry */
    CANDIDATE_MAX_RECORDS = 4,    /* at most four records are examined per frame */
    CANDIDATE_NAME_SIZE = 13,
    CANDIDATE_USER_SIZE = 8,
    CANDIDATE_NAME_GAP_SIZE = 2,
    CANDIDATE_TAIL_SIZE = 3,
    CHECKSUMMED_BYTES = 8,   /* bytes of each block covered by the checksum */
    RECORD_LENGTH_UNITS = 7, /* each record consumes 7 of the frame's length */
    FRAME_HEADER_PAD_SIZE = 2,
    RX_FRAME_PTR_OFFSET = 0xDC,            /* received frame pointer inside the RFU state */
    CANDIDATE_FLAG_ACTIVE = 0x8000,        /* flag bit in the record: stored as the active byte */
    CANDIDATE_FLAG_VALUE_MASK = 0x7FFF,    /* remaining bits kept as the id */
    CPUSET_FIXED_HALFWORD_X64 = 0x1000040, /* CpuSet: fixed source, 16-bit, 64 units */
    FILL_HALFWORD_DEPTH = 28               /* stack space holding the zero halfword used as the fill source */
};

/* One stored parent candidate, layout as this function uses it. */
typedef struct ParentCandidate {
    u16 unk_00;
    u8 unk_02;
    u8 Active;
    u16 Id;
    u8 Name[CANDIDATE_NAME_SIZE];
    u8 pad_13[CANDIDATE_NAME_GAP_SIZE];
    u8 UserData[CANDIDATE_USER_SIZE];
    u8 pad_1D[CANDIDATE_TAIL_SIZE];
} ParentCandidate;

/* The parent candidate list, layout as this function uses it. */
typedef struct ParentCandidateTable {
    u8 pad_00[CANDIDATE_TABLE_PAD_SIZE];
    u8 Count;
    u8 pad_09[CANDIDATE_GAP_SIZE];
    ParentCandidate Entries[CANDIDATE_MAX_RECORDS];
} ParentCandidateTable;

/* One record of the received search data, layout as this function uses it. */
typedef struct ParentBeaconRecord {
    u16 unk_00;
    u8 unk_02;
    u8 pad_03[1];
    u16 Flags;
    u8 Name[CANDIDATE_NAME_SIZE];
    u8 Checksum;
    u8 UserData[CANDIDATE_USER_SIZE];
} ParentBeaconRecord;

/* Received search frame, layout as this function uses it. */
typedef struct ParentSearchFrame {
    u8 unk_00;
    u8 Length;
    u8 pad_02[FRAME_HEADER_PAD_SIZE];
    ParentBeaconRecord Records[CANDIDATE_MAX_RECORDS];
} ParentSearchFrame;

/* RFU state, layout as this function uses it. */
typedef struct ParentSearchState {
    u8 pad_00[RX_FRAME_PTR_OFFSET];
    ParentSearchFrame *RxFrame;
} ParentSearchState;

/* Result of the scan: where the record cursor ends, the saved value handed back on return,
 * and the scratch value left behind (the list global's address if any record was examined). */

/* Checksum of one record: sum (mod 256) of the first 8 bytes of its user data and of its name. */
static u8 record_checksum(const ParentBeaconRecord *record) {
    u8 sum = 0;
    u32 i;
    for (i = 0; i < CHECKSUMMED_BYTES; i++) {
        sum += record->UserData[i] + record->Name[i];
    }
    return sum;
}

/* Append a validated record to the candidate list and bump the count. */
static void store_candidate(ParentCandidateTable *table, const ParentBeaconRecord *record) {
    u32 count = table->Count;
    ParentCandidate *entry = &table->Entries[count];
    u16 flags = record->Flags;
    u32 i;

    entry->unk_00 = record->unk_00;
    entry->unk_02 = record->unk_02;
    entry->Id = flags & CANDIDATE_FLAG_VALUE_MASK;
    if (flags & CANDIDATE_FLAG_ACTIVE) {
        entry->Active = 1;
    } else {
        entry->Active = 0;
    }

    for (i = 0; i < CANDIDATE_NAME_SIZE; i++) {
        entry->Name[i] = record->Name[i];
    }
    for (i = 0; i < CANDIDATE_USER_SIZE; i++) {
        entry->UserData[i] = record->UserData[i];
    }

    table->Count = count + 1;
}

/* Rebuild the parent candidate list from the received search frame. */
static ParentListScan scan_parent_candidate_list(u16 *zero_fill, u32 saved_value, u32 scratch) {
    ParentCandidateTable *table = ((ParentCandidateTable *)dword_2010CC0);
    ParentSearchFrame *frame;
    ParentBeaconRecord *record;
    u32 processed = 0;
    u8 remaining;

    /* Clear the candidate entries (128 bytes) using a zero halfword as the fixed source. */
    *zero_fill = 0;
    bios_cpu_set(zero_fill, (uintptr_t)table->Entries, CPUSET_FIXED_HALFWORD_X64);

    frame = ((ParentSearchState *)dword_2010CC8)->RxFrame;
    remaining = frame->Length;
    record = frame->Records;
    table->Count = 0;

    if (remaining != 0) {
        scratch = A_dword_2010CC0;
        do {
            processed++;
            remaining -= RECORD_LENGTH_UNITS;
            if (record_checksum(record) == (u8)~record->Checksum) {
                store_candidate(table, record);
            }
            record++;
        } while (processed < CANDIDATE_MAX_RECORDS && remaining != 0);
    }

    return (ParentListScan){(uintptr_t)record, saved_value, scratch};
}

/* rfu_STC_readParentCandidateList: 08149C68-08149D78 THUMB */
Next rfu_STC_readParentCandidateList(void) {
    /* register form: the zero halfword lives in the stack frame, so the stack pointer is lowered over the call */
    SP -= FILL_HALFWORD_DEPTH;
    ParentListScan scan = scan_parent_candidate_list(G(u16, SP), R8, R12);
    SP += FILL_HALFWORD_DEPTH;
    R2 = scan.cursor;
    R3 = scan.r3;
    R12 = scan.r12;
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_startConnectParent ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_startConnectParent(u32 callback) {
    stwi_set_callback(callback);
}

void send_cp_start_request(u16 request, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);

RfuReqCallbackResult handle_rfu_request_done(u8 reqId, u16 reqResult);
/* generated wrapper: rfu_STC_REQ_callback calls its typed function handle_rfu_request_done directly (C values, no guest registers) */
static inline void call_rfu_STC_REQ_callback_rfu_REQ_startConnectParent(u32 reqId, u32 reqResult) {
    handle_rfu_request_done((u8)reqId, (u16)reqResult);
}

enum {
    RFU_SLOT_COUNT_rfu_REQ_startConnectParent = 4,
    RFU_SLOT_NOT_FOUND = 4,
    RFU_CALLBACK_CMD = 0x1F, /* request ID reported to the REQ callback */
    RFU_CALLBACK_ARG = 0x100 /* request result: no slot holds the target ID */
};

/* Connect-state block, layout as this function uses it. */
typedef struct {
    u8 pad_00[30]; /* 0x00 */
    u16 TargetId;  /* 0x1E: ID of the parent being connected to */
} RfuConnectState;

/* Return the index of the slot whose ID matches target_id, or RFU_SLOT_NOT_FOUND. */
static u32 find_connect_slot(u16 target_id) {
    Rec_find_connect_slot_slot_table *slot_table = (Rec_find_connect_slot_slot_table *)dword_2010CC0;
    for (u32 slot = 0; slot < RFU_SLOT_COUNT_rfu_REQ_startConnectParent; slot++) {
        if (slot_table[slot].unk_14 == target_id) {
            return slot;
        }
    }
    return RFU_SLOT_NOT_FOUND;
}

/* If the parent is already in a slot, begin the connect request to it.
 * Otherwise report the failure to the REQ callback.
 * The passthrough values are handed on unchanged to the start request. */
void start_connect_parent(u16 target_id, u32 passthrough_a, u32 passthrough_b, u32 passthrough_c, u32 passthrough_d,
                          u32 passthrough_e) {
    if (find_connect_slot(target_id) != RFU_SLOT_NOT_FOUND) {
        ((RfuConnectState *)dword_2010CC4)->TargetId = target_id;
        call_STWI_set_Callback_M_rfu_REQ_startConnectParent(A_rfu_STC_REQ_callback + 1);
        send_cp_start_request(target_id, passthrough_a, passthrough_b, passthrough_c, passthrough_d, passthrough_e);
    } else {
        call_rfu_STC_REQ_callback_rfu_REQ_startConnectParent(RFU_CALLBACK_CMD, RFU_CALLBACK_ARG);
    }
}

/* rfu_REQ_startConnectParent: 08149D78-08149DE0 THUMB, bn6f libs.s:13002
 * inputs:  r0 r7 r8 r9 r10 r11 r12 lr
 * outputs: r5 r6 r7 r8 r9 r10 r11 r12
 * clobbers: nz c v r0 r1 r2 r3 lr
 * preserved: r4 r5 */
Next rfu_REQ_startConnectParent(void) {
    start_connect_parent((u16)R0, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_pollConnectParent ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_pollConnectParent(u32 callback) {
    stwi_set_callback(callback);
}

void send_cp_polling_req(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);

/* Point the STWI callback at the parent-connection poll handler (Thumb bit set),
 * then send a CP polling request. The forwarded values are the caller's own,
 * handed on unchanged to the request. */
void poll_connect_parent_rfu_REQ_pollConnectParent(u32 forwarded_a, u32 forwarded_b, u32 forwarded_c, u32 forwarded_d,
                                                   u32 forwarded_e) {
    call_STWI_set_Callback_M_rfu_REQ_pollConnectParent(A_rfu_CB_pollConnectParent + 1);
    send_cp_polling_req(forwarded_a, forwarded_b, forwarded_c, forwarded_d, forwarded_e);
}

/* rfu_REQ_pollConnectParent: 08149DE0-08149DF4 THUMB
 * inputs: r7 r8 r9 r10 r11 r12 lr; outputs: r5-r12; preserved: r4 r5 r6 */
Next rfu_REQ_pollConnectParent(void) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6;
    poll_connect_parent_rfu_REQ_pollConnectParent(R7, R8, R9, R11, R12);
    R4 = kept_r4;
    R5 = kept_r5;
    R6 = kept_r6;
    RETURN_TO_CALLER();
}

/* ── rfu_CB_pollConnectParent ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
enum {
    POLL_FRAME_SIZE = 0x4C,  /* the original's saved registers plus locals */
    POLL_ZERO_OFFSET = 0x20, /* halfword used as the CpuSet fill source */
    PARENT_SLOTS = 4,
    PARENT_SLOT_SIZE = 0x20,
    PARENT_SLOT_LIST = 0x14,      /* offset of the parent list in the rfu state */
    PARENT_COPY_MODE = 0x10,      /* CpuSet: copy one 32-byte slot */
    PARENT_CLEAR_MODE = 0x1000040 /* CpuSet: fill all four slots */
};

/* register form: the request callback may leave r2 as it found it, so the value the
 * original holds there at the call is visible to our caller; the generated wrapper
 * only sets r0 and r1 */
static void forward_to_request_callback(u32 request, u32 result, u32 r2_at_call) {
    R0 = request;
    R1 = result;
    R2 = r2_at_call;
    GUEST_CALL(rfu_STC_REQ_callback);
}

/* Poll-connect callback: when the request succeeded and the adapter reports the
 * connection as complete, record the new parent in its link slot, then pass the
 * result on to the game's request callback.
 * r2_value tracks what the original leaves in r2 on each path. */
static void poll_connect_parent(u32 request, u32 result, u32 r2_value) {
    /* register form: a temporary slot copy and the fill value live in a guest
     * stack buffer whose address is passed to CpuSet */
    SP -= POLL_FRAME_SIZE;

    if (result == 0) {
        Rec_poll_connect_parent_reply *reply = G(Rec_poll_connect_parent_reply, LD32(LD32(A_dword_2010CC8) + 0xDC));
        u16 parent_id = LD16((u32)(uintptr_t)reply + 4);
        u8 slot = LD8((u32)(uintptr_t)reply + 6);
        u8 status = LD8((u32)(uintptr_t)reply + 7);

        if (status == 0) {
            u8 slot_bit = slot < 8 ? (u8)(1u << slot) : 0;
            u32 state = LD32(A_dword_2010CC0);
            u8 connected = LD8(state + 2);

            r2_value = slot_bit;

            if ((slot_bit & connected) == 0) {
                u8 *link;
                u32 parent_data = 0;
                u32 i;

                /* mark the slot as connected and remember the parent's id */
                ST8(state + 2, slot_bit | connected);
                state = LD32(A_dword_2010CC0);
                ST8(state + 3, LD8(state + 3) & ~slot_bit);
                state = LD32(A_dword_2010CC0);
                ST16(state + 0x94, parent_id);
                ST8(state + 1, LD8(state + 1) + 1);
                ST8(LD32(A_dword_2010CC0), 0);

                link = G(u8, LD32(A_dword_2010CC4));
                ST8((u32)(uintptr_t)link, LD8((u32)(uintptr_t)link) | 0x80);

                /* find the parent we were connecting to in the parent list */
                for (i = 0; i < PARENT_SLOTS; i++) {
                    u16 *entry;

                    state = LD32(A_dword_2010CC0);
                    r2_value = state;
                    entry = G(u16, state + PARENT_SLOT_LIST + i * PARENT_SLOT_SIZE);
                    if (LD16((u32)(uintptr_t)entry) != LD16(LD32(A_dword_2010CC4) + 0x1E)) {
                        continue;
                    }

                    if (LD8(state + 8) != 0) {
                        /* keep a copy of the entry, then clear the whole list */
                        parent_data = SP;
                        bios_cpu_set(entry, parent_data, PARENT_COPY_MODE);
                        ST16(SP + POLL_ZERO_OFFSET, 0);
                        bios_cpu_set((const void *)(uintptr_t)(SP + POLL_ZERO_OFFSET),
                                     LD32(A_dword_2010CC0) + PARENT_SLOT_LIST, PARENT_CLEAR_MODE);
                        ST8(LD32(A_dword_2010CC0) + 8, 0);
                    } else {
                        parent_data = (u32)(uintptr_t)entry;
                    }
                    break;
                }

                if (i < PARENT_SLOTS) {
                    /* move the parent's entry to the slot it was assigned */
                    u32 offset = (u32)slot * PARENT_SLOT_SIZE;

                    bios_cpu_set((const void *)(uintptr_t)parent_data,
                                 LD32(A_dword_2010CC0) + (offset + PARENT_SLOT_LIST), PARENT_COPY_MODE);
                    r2_value = PARENT_COPY_MODE;
                    ST8(LD32(A_dword_2010CC0) + offset + 0x16, slot);
                }
            }
        }
    }

    forward_to_request_callback(request, result, r2_value);

    SP += POLL_FRAME_SIZE;
}

/* rfu_CB_pollConnectParent(r0 = request id, r1 = request result) */
Next rfu_CB_pollConnectParent(void) {
    u32 return_address = LR;

    poll_connect_parent((u8)R0, (u16)R1, R2);
    R0 = return_address; /* the original pops its return address into r0 */
    R3 = R8;             /* and leaves the saved r8 in r3 */
    RETURN_TO_CALLER();
}

/* ── rfu_getConnectParentStatus ── */
/* Result of rfu_getConnectParentStatus: the status code, and the address of the parent link-state
 * record (advanced to the parent bytes when the state is valid). */

enum {
    PARENT_BYTE_NONE = 0xFF, /* default for the first output: no parent info */
    CONNECT_STATE_FIRST_ACCEPTED = 0xA0,
    CONNECT_STATE_ACCEPTED_COUNT = 2, /* accepted states: 0xA0 and 0xA1 */
    CONNECT_STATUS_OK = 0,
    CONNECT_STATUS_BAD_STATE = 0x10
};

/* Parent link-state record, layout as this function uses it. */
typedef struct {
    u8 state;
    u8 pad_01[5];
    u8 parent_bytes[2];
} ConnectStateRecord;

/* Current link object, layout as this function uses it. */
typedef struct {
    u8 pad_00[0xDC];
    ConnectStateRecord *state_record;
} ConnectLinkObject;

/* Reads the parent link state. Writes "none" to out_first first, then, if the state
 * byte is one of the two accepted values, copies the two parent bytes of the state
 * record to out_second and out_first. */
ConnectParentResult get_connect_parent_status(u8 *out_first, u8 *out_second) {
    ConnectParentResult result;
    ConnectLinkObject *link;
    ConnectStateRecord *record;
    u8 state_index;

    *out_first = PARENT_BYTE_NONE;

    link = (ConnectLinkObject *)dword_2010CC8;
    record = link->state_record;
    state_index = record->state - CONNECT_STATE_FIRST_ACCEPTED;

    if (state_index >= CONNECT_STATE_ACCEPTED_COUNT) {
        result.status = CONNECT_STATUS_BAD_STATE;
        result.state_ptr = (uintptr_t)record;
        return result;
    }

    /* Valid state: read the two parent bytes from the record */
    *out_second = record->parent_bytes[0];
    *out_first = record->parent_bytes[1];

    result.status = CONNECT_STATUS_OK;
    result.state_ptr = (uintptr_t)record->parent_bytes;
    return result;
}

Next rfu_getConnectParentStatus(void) {
    ConnectParentResult result = get_connect_parent_status(G(u8, R0), G(u8, R1));
    R0 = result.status;
    R2 = result.state_ptr;
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_endConnectParent ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
void send_CP_EndREQ(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_endConnectParent(u32 callback) {
    stwi_set_callback(callback);
}

enum {
    CONNECT_SLOT_COUNT = 4 /* slots that have a flag byte */
};

/* Link library work area that dword_2010CC8 points to; layout as this function uses it. */
typedef struct {
    u8 pad_00[0xDC];
    Rec_clear_connect_slot_flag_record *ConnectRecord; /* byte 6 of it is the connection's slot */
} ConnectLibWork;

/* Link table that dword_2010CC4 points to; layout as this function uses it. */
typedef struct {
    u8 pad_00[0xA];
    u8 SlotFlags[CONNECT_SLOT_COUNT];
} ConnectLinkTable;

/* Clear the per-slot flag for the current connection record, if its slot is in range. */
static void clear_connect_slot_flag(void) {
    Rec_clear_connect_slot_flag_record *record = ((ConnectLibWork *)dword_2010CC8)->ConnectRecord;

    if (record->unk_06 < CONNECT_SLOT_COUNT) {
        ConnectLinkTable *table = (ConnectLinkTable *)dword_2010CC4;
        table->SlotFlags[record->unk_06] = 0;
    }
}

/* Point the poll callback at rfu_CB_pollConnectParent, send the CP end request,
 * then clear the connection slot flag. The five values are only handed on to the request. */
void end_connect_parent_request(u32 passthrough_a, u32 passthrough_b, u32 passthrough_c, u32 passthrough_d,
                                u32 passthrough_e) {
    call_STWI_set_Callback_M_rfu_REQ_endConnectParent(A_rfu_CB_pollConnectParent + 1);
    send_CP_EndREQ(passthrough_a, passthrough_b, passthrough_c, passthrough_d, passthrough_e);
    clear_connect_slot_flag();
}

/* rfu_REQ_endConnectParent: 08149F48-08149F80 THUMB, bn6f libs.s:13265 */
Next rfu_REQ_endConnectParent(void) {
    end_connect_parent_request(R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_syncVBlank ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r6, r7, r12;
} call_rfu_NI_checkCommFailCounter_result;
/* register form: generated wrapper: rfu_NI_checkCommFailCounter has no typed C interface yet */
static inline call_rfu_NI_checkCommFailCounter_result call_rfu_NI_checkCommFailCounter(void) {
    GUEST_CALL(rfu_NI_checkCommFailCounter);
    return (call_rfu_NI_checkCommFailCounter_result){R6, R7, R12};
}

u32 get_master_slave_status(void);
/* generated wrapper: rfu_getMasterSlave calls its typed function get_master_slave_status directly (C values, no guest registers) */
static inline u32 call_rfu_getMasterSlave(void) {
    return get_master_slave_status();
}

typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r12;
} call_rfu_STC_removeLinkData_result;
/* register form: generated wrapper: rfu_STC_removeLinkData has no typed C interface yet */
static inline call_rfu_STC_removeLinkData_result call_rfu_STC_removeLinkData(u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_removeLinkData);
    return (call_rfu_STC_removeLinkData_result){R2, R3, R4, R5, R6, R7, R8, R12};
}

/* Per-VBlank RFU link sync. Returns 1 when link data was removed, else 0. */

#define RFU_CTRL_IDLE   0xFF /* ctrl+0: idle marker */
#define RFU_FLAG_A      0x02
#define RFU_FLAG_B      0x04
#define RFU_TIMER_RESET 0x168 /* (0xB4 << 1) */
#define RFU_LINK_SLOTS  4

u32 rfu_sync_vblank_body(void) {
    Rec_rfu_sync_vblank_body_ctrl *ctrl;
    Rec_rfu_sync_vblank_body_link *link;
    u32 countdown, master, flags, timer, mask, slot;

    call_rfu_NI_checkCommFailCounter();

    ctrl = (Rec_rfu_sync_vblank_body_ctrl *)dword_2010CC0;
    if (ctrl->unk_00 == RFU_CTRL_IDLE) {
        return 0;
    }

    link = (Rec_rfu_sync_vblank_body_link *)dword_2010CC4;
    countdown = link->unk_06;
    if (countdown != 0) {
        link->unk_06 = countdown - 1;
    }

    master = call_rfu_getMasterSlave() & 0xFF;

    /* Reload: the link pointer is read again after the call, as the original does. */
    link = (Rec_rfu_sync_vblank_body_link *)dword_2010CC4;
    flags = link->unk_00;

    /* Update the flag byte:
     *   A set,   master 0 : unchanged
     *   A set,   master != 0 : clear A and B
     *   A clear, master != 0 : clear A
     *   A clear, master 0 : set A and B, reset timer */
    if (flags & RFU_FLAG_A) {
        if (master != 0) {
            flags &= ~(RFU_FLAG_A | RFU_FLAG_B);
        }
    } else if (master != 0) {
        flags &= ~RFU_FLAG_A;
    } else {
        flags |= RFU_FLAG_A | RFU_FLAG_B;
        link->unk_20 = RFU_TIMER_RESET;
    }
    link->unk_00 = flags;

    if (!(flags & RFU_FLAG_B)) {
        return 0;
    }

    timer = link->unk_20;
    if (timer != 0) {
        link->unk_20 = timer - 1;
        return 0;
    }

    link->unk_00 = flags & ~RFU_FLAG_B;

    ctrl = (Rec_rfu_sync_vblank_body_ctrl *)dword_2010CC0;
    mask = ctrl->unk_03 | ctrl->unk_02;

    for (slot = 0; slot < RFU_LINK_SLOTS; slot++) {
        if ((mask >> slot) & 1) {
            call_rfu_STC_removeLinkData(slot, 1);
        }
    }

    ST8((u32)(uintptr_t)dword_2010CC0, RFU_CTRL_IDLE);
    return 1;
}

Next rfu_syncVBlank(void) {
    R0 = rfu_sync_vblank_body();
    RETURN_TO_CALLER();
}

/* ── rfu_REQBN_watchLink ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
typedef struct {
    u32 r2, r3, r4, r5, r6, r7, r8, r12;
} call_rfu_STC_removeLinkData_result_rfu_REQBN_watchLink;
/* register form: generated wrapper: rfu_STC_removeLinkData has no typed C interface yet */
static inline call_rfu_STC_removeLinkData_result_rfu_REQBN_watchLink call_rfu_STC_removeLinkData_rfu_REQBN_watchLink(
    u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_removeLinkData);
    return (call_rfu_STC_removeLinkData_result_rfu_REQBN_watchLink){R2, R3, R4, R5, R6, R7, R8, R12};
}

void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQBN_watchLink(u32 callback) {
    stwi_set_callback(callback);
}

typedef struct {
    u32 r4, r5, r7, r11, r12;
} call_STWI_send_LinkStatusREQ_result_rfu_REQBN_watchLink;
/* register form: generated wrapper: STWI_send_LinkStatusREQ has no typed C interface yet */
static inline call_STWI_send_LinkStatusREQ_result_rfu_REQBN_watchLink call_STWI_send_LinkStatusREQ_rfu_REQBN_watchLink(
    u32 r7, u32 r8, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_LinkStatusREQ);
    return (call_STWI_send_LinkStatusREQ_result_rfu_REQBN_watchLink){R4, R5, R7, R11, R12};
}

typedef struct {
    u32 r0, r2, r3;
} call_STWI_poll_CommandEnd_result_rfu_REQBN_watchLink;
/* register form: generated wrapper: STWI_poll_CommandEnd has no typed C interface yet */
static inline call_STWI_poll_CommandEnd_result_rfu_REQBN_watchLink call_STWI_poll_CommandEnd_rfu_REQBN_watchLink(void) {
    GUEST_CALL(STWI_poll_CommandEnd);
    return (call_STWI_poll_CommandEnd_result_rfu_REQBN_watchLink){R0, R2, R3};
}

typedef struct {
    u32 r2, r11, r12;
} call_rfu_STC_REQ_callback_result_rfu_REQBN_watchLink;
/* register form: generated wrapper: rfu_STC_REQ_callback has no typed C interface yet */
static inline call_rfu_STC_REQ_callback_result_rfu_REQBN_watchLink call_rfu_STC_REQ_callback_rfu_REQBN_watchLink(
    u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_REQ_callback);
    return (call_rfu_STC_REQ_callback_result_rfu_REQBN_watchLink){R2, R11, R12};
}

typedef struct {
    u32 r4, r5, r6, r7, r10, r11, r12;
} call_STWI_send_SystemStatusREQ_result_rfu_REQBN_watchLink;
/* register form: generated wrapper: STWI_send_SystemStatusREQ has no typed C interface yet */
static inline call_STWI_send_SystemStatusREQ_result_rfu_REQBN_watchLink
call_STWI_send_SystemStatusREQ_rfu_REQBN_watchLink(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_SystemStatusREQ);
    return (call_STWI_send_SystemStatusREQ_result_rfu_REQBN_watchLink){R4, R5, R6, R7, R10, R11, R12};
}

typedef struct {
    u32 r5, r6, r7, r10, r11, r12;
} call_STWI_send_DisconnectREQ_result_rfu_REQBN_watchLink;
/* register form: generated wrapper: STWI_send_DisconnectREQ has no typed C interface yet */
static inline call_STWI_send_DisconnectREQ_result_rfu_REQBN_watchLink call_STWI_send_DisconnectREQ_rfu_REQBN_watchLink(
    u32 r0, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R0 = r0;
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_DisconnectREQ);
    return (call_STWI_send_DisconnectREQ_result_rfu_REQBN_watchLink){R5, R6, R7, R10, R11, R12};
}

typedef struct {
    u32 r5, r6, r7, r10, r11, r12;
} call_STWI_send_SlotStatusREQ_result;
/* register form: generated wrapper: STWI_send_SlotStatusREQ has no typed C interface yet */
static inline call_STWI_send_SlotStatusREQ_result call_STWI_send_SlotStatusREQ(u32 r7, u32 r8, u32 r9, u32 r11,
                                                                               u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_SlotStatusREQ);
    return (call_STWI_send_SlotStatusREQ_result){R5, R6, R7, R10, R11, R12};
}

/* rfu_REQBN_watchLink: check the wireless adapter for lost and recovered links.
 *
 * *lossSlots    receives the slots whose link was lost
 * *lossReason   receives why (1 = noticed here, otherwise reported by the adapter)
 * *recoverSlots receives the slots whose link came back
 */

enum {
    MODE_PARENT = 1,
    MODE_NEUTRAL = 0xFF,

    ID_DISCONNECTED_AND_CHANGE = 0x29, /* request id (low byte): adapter reported a link change */
    ID_CLOCK_SLAVE_DONE = 0x136,       /* request id: clock-slave period finished */

    WATCH_NONE = 0,
    WATCH_PERIODIC = 1, /* the watch interval came round */
    WATCH_REPORTED = 2, /* the adapter reported the loss itself */

    SLOT_COUNT = 4,

    /* link status (dword_2010CC0) */
    LINK_MODE = 0x0,
    LINK_CONN_COUNT_rfu_REQBN_watchLink = 0x1,
    LINK_CONN_SLOTS_rfu_REQBN_watchLink = 0x2,
    LINK_LOSS_SLOTS_rfu_REQBN_watchLink = 0x3,
    LINK_WATCH_INTERVAL = 0x9,
    LINK_STRENGTH = 0xA, /* one byte per slot */

    /* library state (dword_2010CC4) */
    STATE_FLAGS = 0x0,
    STATE_WATCH_TIMER = 0x6,
    STATE_EMERGENCY_COUNT = 0xA, /* one byte per slot */
    STATE_PARTNER_ID = 0x12,     /* one halfword per slot */
    STATE_EMERGENCY_LIMIT = 0x1A,
    STATE_RENEWAL_TIMER = 0x20,

    /* dword_2010CC8 */
    FIXED_RX_PACKET = 0xDC
};

/* values the original leaves behind in r2 and r12 */

WatchLinkRegs watch_link(u32 requestId, u32 lossSlots, u32 lossReason, u32 recoverSlots, u32 r11, u32 r12) {
    WatchLinkRegs regs;
    u32 r7 = A_eToolkit; /* passed along to the STWI requests */
    u32 watch = WATCH_NONE;
    u32 state;
    u32 rxPacket;
    u32 savedWord0, savedWord1;
    u32 commandStatus;
    u32 disconnectSlots;
    u32 slot;

    requestId = (u16)requestId;

    ST8(lossSlots, 0);
    ST8(lossReason, 0);
    ST8(recoverSlots, 0);

    regs.r2 = recoverSlots;
    regs.r12 = r12;

    /* nothing to watch unless connected and we are the clock master */
    if (LD8(LD32(A_dword_2010CC0) + LINK_MODE) == MODE_NEUTRAL) {
        return regs;
    }
    if (LD8(LD32(A_pSTWIWork) + 0x14) == 0) {
        return regs;
    }

    state = LD32(A_dword_2010CC4);
    regs.r2 = state;
    if (LD8(state + STATE_FLAGS) & 4) {
        ST16(state + STATE_RENEWAL_TIMER, 360);
    }

    state = LD32(A_dword_2010CC4);
    if (LD8(state + STATE_WATCH_TIMER) == 0) {
        ST8(state + STATE_WATCH_TIMER, LD8(LD32(A_dword_2010CC0) + LINK_WATCH_INTERVAL));
        watch = WATCH_PERIODIC;
    }

    if ((u8)requestId == ID_DISCONNECTED_AND_CHANGE) {
        u32 reason;

        rxPacket = LD32(LD32(A_dword_2010CC8) + FIXED_RX_PACKET);
        ST8(lossSlots, LD8(rxPacket + 4));
        reason = LD8(rxPacket + 5);
        ST8(lossReason, reason);
        if (reason == 1) {
            ST8(lossSlots, LD8(LD32(A_dword_2010CC0) + LINK_CONN_SLOTS_rfu_REQBN_watchLink));
        }
        watch = WATCH_REPORTED;
    } else {
        if (requestId == ID_CLOCK_SLAVE_DONE) {
            u32 packetSlots, connSlots, i;

            rxPacket = LD32(LD32(A_dword_2010CC8) + FIXED_RX_PACKET);
            packetSlots = LD8(rxPacket + 5);
            connSlots = LD8(LD32(A_dword_2010CC0) + LINK_CONN_SLOTS_rfu_REQBN_watchLink);
            ST8(lossSlots, (packetSlots ^ connSlots) & connSlots);
            ST8(lossReason, 1);

            for (i = 0; i < SLOT_COUNT; i++) {
                regs.r2 = lossSlots;
                if ((LD8(lossSlots) >> i) & 1) {
                    call_rfu_STC_removeLinkData_result_rfu_REQBN_watchLink removed;

                    ST8(LD32(A_dword_2010CC0) + LINK_STRENGTH + i, 0);
                    removed = call_rfu_STC_removeLinkData_rfu_REQBN_watchLink(i, 0);
                    regs.r2 = removed.r2;
                    regs.r12 = removed.r12;
                    r7 = removed.r7;
                }
            }
        }
        if (watch == WATCH_NONE) {
            return regs;
        }
    }

    /* the requests below reuse the receive packet: keep its first two words */
    rxPacket = LD32(LD32(A_dword_2010CC8) + FIXED_RX_PACKET);
    savedWord0 = LD32(rxPacket);
    savedWord1 = LD32(rxPacket + 4);

    /* fetch the signal strength of every slot */
    call_STWI_set_Callback_M_rfu_REQBN_watchLink(A_rfu_CB_defaultCallback + 1);
    {
        call_STWI_send_LinkStatusREQ_result_rfu_REQBN_watchLink sent =
            call_STWI_send_LinkStatusREQ_rfu_REQBN_watchLink(r7, lossSlots, r11, regs.r12);
        r7 = sent.r7;
        r11 = sent.r11;
        regs.r12 = sent.r12;
    }
    commandStatus = (u8)call_STWI_poll_CommandEnd_rfu_REQBN_watchLink().r0;
    if (commandStatus != 0) {
        call_rfu_STC_REQ_callback_result_rfu_REQBN_watchLink callback =
            call_rfu_STC_REQ_callback_rfu_REQBN_watchLink(0x11, commandStatus);
        regs.r2 = callback.r2;
        regs.r12 = callback.r12;
        return regs;
    }
    rxPacket = LD32(LD32(A_dword_2010CC8) + FIXED_RX_PACKET);
    for (slot = 0; slot < SLOT_COUNT; slot++) {
        ST8(LD32(A_dword_2010CC0) + LINK_STRENGTH + slot, LD8(rxPacket + 4 + slot));
    }

    disconnectSlots = 0;
    for (slot = 0; slot < SLOT_COUNT; slot++) {
        u32 slotBit = 1 << slot;
        u32 link;
        u32 mode;
        u32 connSlots;

        /* periodic watch: has a connected slot gone silent? */
        link = LD32(A_dword_2010CC0);
        if (watch == WATCH_PERIODIC && (LD8(link + LINK_CONN_SLOTS_rfu_REQBN_watchLink) & slotBit)) {
            if (LD8(link + LINK_STRENGTH + slot) != 0) {
                ST8(LD32(A_dword_2010CC4) + STATE_EMERGENCY_COUNT + slot, 0);
            } else {
                bool lost = false;

                if (LD8(link + LINK_MODE) == MODE_PARENT) {
                    /* as parent: give the child a few intervals */
                    u32 counter = LD32(A_dword_2010CC4) + STATE_EMERGENCY_COUNT + slot;
                    ST8(counter, LD8(counter) + 1);
                    lost = LD8(LD32(A_dword_2010CC4) + STATE_EMERGENCY_COUNT + slot) > 3;
                } else {
                    /* as child: ask the adapter whether the parent is still there */
                    call_STWI_send_SystemStatusREQ_result_rfu_REQBN_watchLink sent =
                        call_STWI_send_SystemStatusREQ_rfu_REQBN_watchLink(r7, lossSlots, disconnectSlots, r11,
                                                                           regs.r12);
                    r7 = sent.r7;
                    r11 = sent.r11;
                    regs.r12 = sent.r12;

                    if ((u16)call_STWI_poll_CommandEnd_rfu_REQBN_watchLink().r0 == 0) {
                        if (LD8(LD32(LD32(A_dword_2010CC8) + FIXED_RX_PACKET) + 7) == 0) {
                            lost = true;
                        } else {
                            u32 counter = LD32(A_dword_2010CC4) + STATE_EMERGENCY_COUNT + slot;
                            u32 count = LD8(counter) + 1;

                            ST8(counter, count);
                            state = LD32(A_dword_2010CC4);
                            if ((u8)count > LD16(state + STATE_EMERGENCY_LIMIT)) {
                                call_STWI_send_DisconnectREQ_result_rfu_REQBN_watchLink dropped;

                                ST8(state + STATE_EMERGENCY_COUNT + slot, 0);
                                dropped = call_STWI_send_DisconnectREQ_rfu_REQBN_watchLink(
                                    LD8(LD32(A_dword_2010CC0) + LINK_CONN_SLOTS_rfu_REQBN_watchLink), r7, lossSlots,
                                    disconnectSlots, r11, regs.r12);
                                r7 = dropped.r7;
                                r11 = dropped.r11;
                                regs.r12 = dropped.r12;
                                call_STWI_poll_CommandEnd_rfu_REQBN_watchLink();
                                lost = true;
                            }
                        }
                    }
                }
                if (lost) {
                    ST8(lossSlots, LD8(lossSlots) | slotBit);
                    ST8(lossReason, 1);
                }
            }
        }

        /* parent only: see whether a lost slot has recovered */
        link = LD32(A_dword_2010CC0);
        regs.r12 = A_dword_2010CC0;
        mode = LD8(link + LINK_MODE);
        r7 = mode;
        if (mode == MODE_PARENT && LD8(link + LINK_STRENGTH + slot) != 0) {
            u32 strength = LD8(link + LINK_STRENGTH + slot);
            u32 lossFlags = LD8(link + LINK_LOSS_SLOTS_rfu_REQBN_watchLink);

            if (lossFlags & slotBit) {
                if (strength > 10) {
                    /* strong again: move the slot from lost back to connected */
                    ST8(recoverSlots, LD8(recoverSlots) | slotBit);
                    link = LD32(A_dword_2010CC0);
                    ST8(link + LINK_CONN_SLOTS_rfu_REQBN_watchLink,
                        LD8(link + LINK_CONN_SLOTS_rfu_REQBN_watchLink) | slotBit);
                    link = LD32(A_dword_2010CC0);
                    ST8(link + LINK_LOSS_SLOTS_rfu_REQBN_watchLink,
                        LD8(link + LINK_LOSS_SLOTS_rfu_REQBN_watchLink) & ~slotBit);
                    link = LD32(A_dword_2010CC0);
                    ST8(link + LINK_CONN_COUNT_rfu_REQBN_watchLink,
                        LD8(link + LINK_CONN_COUNT_rfu_REQBN_watchLink) + 1);
                    ST8(LD32(A_dword_2010CC4) + STATE_EMERGENCY_COUNT + slot, 0);
                } else {
                    ST8(link + LINK_STRENGTH + slot, 0);
                }
            } else {
                connSlots = LD8(link + LINK_CONN_SLOTS_rfu_REQBN_watchLink);
                if (((connSlots | lossFlags) & slotBit) == 0) {
                    /* signal from a slot we dropped: disconnect it if it is our old partner */
                    u32 entry;
                    u32 remaining;
                    call_STWI_send_SlotStatusREQ_result sent =
                        call_STWI_send_SlotStatusREQ(r7, lossSlots, disconnectSlots, r11, regs.r12);
                    r7 = sent.r7;
                    r11 = sent.r11;
                    regs.r12 = sent.r12;
                    call_STWI_poll_CommandEnd_rfu_REQBN_watchLink();

                    rxPacket = LD32(LD32(A_dword_2010CC8) + FIXED_RX_PACKET);
                    remaining = (u8)(LD8(rxPacket + 1) - 1);
                    for (entry = rxPacket + 8; remaining != 0; entry += 4, remaining = (u8)(remaining - 1)) {
                        u32 partnerId = LD16(entry);

                        if (LD8(entry + 2) == slot &&
                            partnerId == LD16(LD32(A_dword_2010CC4) + STATE_PARTNER_ID + slot * 2)) {
                            disconnectSlots = (u8)(disconnectSlots | slotBit);
                            break;
                        }
                    }
                }
            }
        }

        /* forget the data of slots that were just lost */
        connSlots = LD8(LD32(A_dword_2010CC0) + LINK_CONN_SLOTS_rfu_REQBN_watchLink);
        if (slotBit & LD8(lossSlots) & connSlots) {
            call_rfu_STC_removeLinkData_result_rfu_REQBN_watchLink removed =
                call_rfu_STC_removeLinkData_rfu_REQBN_watchLink(slot, 0);
            r7 = removed.r7;
            regs.r12 = removed.r12;
        }
    }

    if (disconnectSlots != 0) {
        call_STWI_send_DisconnectREQ_result_rfu_REQBN_watchLink dropped =
            call_STWI_send_DisconnectREQ_rfu_REQBN_watchLink(disconnectSlots, r7, lossSlots, disconnectSlots, r11,
                                                             regs.r12);
        regs.r12 = dropped.r12;
        call_STWI_poll_CommandEnd_rfu_REQBN_watchLink();
    }

    /* put the receive packet words back */
    ST32(LD32(LD32(A_dword_2010CC8) + FIXED_RX_PACKET), savedWord0);
    ST32(LD32(LD32(A_dword_2010CC8) + FIXED_RX_PACKET) + 4, savedWord1);
    regs.r2 = savedWord0;
    return regs;
}

/* rfu_REQBN_watchLink(r0 = request id, r1 = loss slots, r2 = loss reason, r3 = recovered slots) */
Next rfu_REQBN_watchLink(void) {
    u32 saved_r7 = R7, saved_r8 = R8, saved_r9 = R9, saved_r10 = R10; /* the original pushes and pops r7, r8, r9, r10 */
    WatchLinkRegs regs = watch_link(R0, R1, R2, R3, R11, R12);
    R2 = regs.r2;
    R12 = regs.r12;
    R7 = saved_r7, R8 = saved_r8, R9 = saved_r9, R10 = saved_r10;
    RETURN_TO_CALLER();
}

/* ── rfu_STC_removeLinkData ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */

enum {
    LINK_SLOT_COUNT_rfu_STC_removeLinkData = 8, /* one bit per link slot in the table's byte masks */
    LINK_ID_BYTE_COUNT = 10,
    RFU_SLOT_DATA_BYTES = 32,
    RFU_STATUS_NO_LINKS = 0xFF,
    RFU_FILL_BUFFER_DEPTH = 28 /* stack frame holding the zero-fill source halfword at its bottom */
};

#define RFU_STATUS_AND_CONNECTED_BYTES 0x00FF00FFu /* status byte and connected mask within the first word */
#define RFU_CPUSET_FILL_ZERO           0x1000010u  /* CpuSet: fixed source, 16 halfword units */

/* RFU link table (its address is kept in dword_2010CC0); layout as this function uses it. */
typedef struct {
    union {
        u32 StatusWord;
        struct {
            u8 Status;
            u8 LinkCount;     /* number of connected links */
            u8 ConnectedMask; /* one bit per link slot: connected */
            u8 PendingMask;   /* one bit per link slot: removal in progress */
        };
    };
    u8 pad_04[3];
    u8 LinkFlags; /* one bit per link slot */
    u8 pad_08[2];
    u8 LinkIdBytes[LINK_ID_BYTE_COUNT]; /* one byte per link slot, indexed by link id */
    u8 SlotData[][RFU_SLOT_DATA_BYTES]; /* data block per link slot */
} RfuLinkTable;

/* What the removal leaves behind for its caller. */
typedef struct {
    u32 last_address;
    u32 saved_value;
    u32 clear_data;
} RfuRemoveLinkResult;

/* Bit for a link id in the table's byte masks; 0 for ids the original's shift drops. */
static u32 link_bit_for(u8 link_id) {
    return (link_id < LINK_SLOT_COUNT_rfu_STC_removeLinkData) ? (1u << link_id) : 0u;
}

/* Second half of the removal: zero the slot's data block, then clear its bits.
 * CpuSet reads its fill source from a zeroed halfword in the stack frame. */
static void clear_link_slot(u8 link_id, u32 link_bit, u16 *fill_buffer, u32 fill_address) {
    RfuLinkTable *table;

    *fill_buffer = 0;
    table = ((RfuLinkTable *)dword_2010CC0);
    bios_cpu_set((const void *)(uintptr_t)fill_address, (uintptr_t)table->SlotData[link_id], RFU_CPUSET_FILL_ZERO);

    table = ((RfuLinkTable *)dword_2010CC0);
    table->PendingMask &= ~link_bit;

    table = ((RfuLinkTable *)dword_2010CC0);
    table->LinkFlags &= ~link_bit;

    table = ((RfuLinkTable *)dword_2010CC0);
    table->LinkIdBytes[link_id] = 0;
}

/* Remove one link (id 0..7) from the RFU link table. When clear_data is non-zero,
 * also wipe its data slot. saved_value is handed back unchanged. */
RfuRemoveLinkResult remove_link_data(u8 link_id, u8 clear_data, u32 saved_value, u16 *fill_buffer, u32 fill_address) {
    u32 link_bit = link_bit_for(link_id);
    RfuLinkTable *table = ((RfuLinkTable *)dword_2010CC0);
    RfuLinkTable *table_address;
    RfuRemoveLinkResult result;

    /* Decrement the link count if this link was connected and the count is non-zero. */
    if ((table->ConnectedMask & link_bit) != 0 && table->LinkCount != 0) {
        table->LinkCount--;
    }

    /* Clear the connected bit and set the pending bit. */
    table = ((RfuLinkTable *)dword_2010CC0);
    table->ConnectedMask &= ~link_bit;

    table_address = (RfuLinkTable *)dword_2010CC0;
    table = table_address;
    table->PendingMask |= link_bit;

    /* Reset the status byte once it and the connected mask are both empty. */
    table = ((RfuLinkTable *)dword_2010CC0);
    if ((table->StatusWord & RFU_STATUS_AND_CONNECTED_BYTES) == 0) {
        table->Status = RFU_STATUS_NO_LINKS;
    }

    if (clear_data != 0) {
        clear_link_slot(link_id, link_bit, fill_buffer, fill_address);
    }

    /* The last address used is the table, except after a slot clear, where it is
     * the address of the table pointer itself. */
    result.last_address = (clear_data != 0) ? A_dword_2010CC0 : (uintptr_t)table_address;
    result.saved_value = saved_value;
    result.clear_data = clear_data;
    return result;
}

/* rfu_STC_removeLinkData: r0 = link id, r1 = clear-data flag. */
Next rfu_STC_removeLinkData(void) {
    SP -= RFU_FILL_BUFFER_DEPTH;
    RfuRemoveLinkResult out = remove_link_data((u8)R0, (u8)R1, R8, G(u16, SP), SP);
    SP += RFU_FILL_BUFFER_DEPTH;
    R2 = out.last_address;
    R3 = out.saved_value;
    R12 = out.clear_data;
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_disconnect ── */
void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_disconnect(u32 callback) {
    stwi_set_callback(callback);
}

CommandEndPoll poll_command_end(void);
/* generated wrapper: STWI_poll_CommandEnd calls its typed function poll_command_end directly (C values, no guest registers) */
static inline u32 call_STWI_poll_CommandEnd_rfu_REQ_disconnect(void) {
    return poll_command_end().result;
}

RfuReqCallbackResult handle_rfu_request_done(u8 reqId, u16 reqResult);
/* generated wrapper: rfu_STC_REQ_callback calls its typed function handle_rfu_request_done directly (C values, no guest registers) */
static inline void call_rfu_STC_REQ_callback_rfu_REQ_disconnect(u32 reqId, u32 reqResult) {
    handle_rfu_request_done((u8)reqId, (u16)reqResult);
}

void handle_disconnect_done(u32 reqCommand, u32 reqResult, u32 r7);
void send_SC_EndREQ(u32 r7_in, u32 r8_in, u32 r9_in, u32 r11_in, u32 r12_in);
void send_disconnect_request(u32 packed_reason, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);

enum {
    LINK_MODE_NEUTRAL = 0xFF,       /* link control: neither parent nor child */
    RFU_FLAG_LINK_EMERGENCY = 0x80, /* RFU state flag that allows a local teardown */
    END_SEARCH_CHILD_REQ_ID = 0x1B,
    DISCONNECT_REQ_ID = 0x30
};

/* Ask the link layer to disconnect the slots in `mask`. While the link is
 * neutral and the emergency flag is set, the disconnect is completed locally,
 * and only for slots in the second slot mask. Otherwise the pending command is
 * ended first, and its result decides whether the disconnect request is sent. */
/* register form: guest calls below still take registers; this function sets them from its parameters (close_interfaces.py) */
void request_disconnect_mask(u8 mask, u32 carried_a, u32 carried_b, u32 carried_c, u32 carried_d, u32 carried_e) {
    /* the guest calls below take these registers from here */
    R7 = carried_a;
    R8 = carried_b;
    Rec_request_disconnect_mask_ctrl *ctrl = (Rec_request_disconnect_mask_ctrl *)dword_2010CC0; /* link-control block */
    Rec_request_disconnect_mask_rfu *rfu = (Rec_request_disconnect_mask_rfu *)dword_2010CC4;    /* RFU state block */

    /* Nothing to do unless one of the requested slots is in use */
    if (((ctrl->unk_02 | ctrl->unk_03) & mask) == 0) {
        return;
    }

    rfu->unk_05 = mask;

    if (ctrl->unk_00 == LINK_MODE_NEUTRAL && (rfu->unk_00 & RFU_FLAG_LINK_EMERGENCY) != 0) {
        /* Run the completion handler directly, with a success result */
        if ((ctrl->unk_03 & mask) != 0) {
            handle_disconnect_done(DISCONNECT_REQ_ID, 0, carried_a);
        }
        return;
    }

    if (rfu->unk_09 != 0) {
        /* A callback is armed: end the current command, then check its result */
        call_STWI_set_Callback_M_rfu_REQ_disconnect(A_rfu_CB_defaultCallback + 1);
        send_SC_EndREQ(carried_a, carried_b, carried_c, carried_d, carried_e);

        u32 pending = call_STWI_poll_CommandEnd_rfu_REQ_disconnect() & 0xFFFF;
        if (pending != 0) {
            call_rfu_STC_REQ_callback_rfu_REQ_disconnect(END_SEARCH_CHILD_REQ_ID, pending);
            return;
        }
    }

    /* Send the disconnect request for the requested slots */
    call_STWI_set_Callback_M_rfu_REQ_disconnect(A_rfu_CB_disconnect + 1);
    send_disconnect_request(mask, carried_a, carried_b, carried_c, carried_d, carried_e);
}

/* rfu_REQ_disconnect(r0 = slot mask, r7..r12 = callback context) */
Next rfu_REQ_disconnect(void) {
    u32 kept_r5 = R5, saved_r9 = R9, saved_r11 = R11;
    u32 entry_r4 = R4; /* the original pops r4 back on return */
    request_disconnect_mask((u8)R0, R7, R8, R9, R11, R12);
    R4 = entry_r4;
    R5 = kept_r5;
    R9 = saved_r9, R11 = saved_r11;
    RETURN_TO_CALLER();
}

/* ── rfu_CB_disconnect ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_CB_disconnect(u32 callback) {
    stwi_set_callback(callback);
}

/* register form: generated wrapper: STWI_send_SystemStatusREQ has no typed C interface yet */
static inline void call_STWI_send_SystemStatusREQ(u32 r7) {
    R7 = r7;
    GUEST_CALL(STWI_send_SystemStatusREQ);
}

typedef struct {
    u32 r0;
} call_STWI_poll_CommandEnd_result;
/* register form: generated wrapper: STWI_poll_CommandEnd has no typed C interface yet */
static inline call_STWI_poll_CommandEnd_result call_STWI_poll_CommandEnd(void) {
    GUEST_CALL(STWI_poll_CommandEnd);
    return (call_STWI_poll_CommandEnd_result){R0};
}

typedef struct {
    u32 r7;
    u32 r8;
    u32 r12;
} call_rfu_STC_removeLinkData_result_rfu_CB_disconnect;
/* register form: generated wrapper: rfu_STC_removeLinkData has no typed C interface yet */
static inline call_rfu_STC_removeLinkData_result_rfu_CB_disconnect call_rfu_STC_removeLinkData_rfu_CB_disconnect(
    u32 r0, u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_removeLinkData);
    return (call_rfu_STC_removeLinkData_result_rfu_CB_disconnect){R7, R8, R12};
}

typedef struct {
    u32 r7;
    u32 r8;
    u32 r9;
    u32 r11;
    u32 r12;
} call_rfu_STC_REQ_callback_result_rfu_CB_disconnect;
/* register form: generated wrapper: rfu_STC_REQ_callback has no typed C interface yet */
static inline call_rfu_STC_REQ_callback_result_rfu_CB_disconnect call_rfu_STC_REQ_callback_rfu_CB_disconnect(u32 r0,
                                                                                                             u32 r1) {
    R0 = r0;
    R1 = r1;
    GUEST_CALL(rfu_STC_REQ_callback);
    return (call_rfu_STC_REQ_callback_result_rfu_CB_disconnect){R7, R8, R9, R11, R12};
}

/* register form: generated wrapper: STWI_send_SC_StartREQ has no typed C interface yet */
static inline void call_STWI_send_SC_StartREQ(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12) {
    R7 = r7;
    R8 = r8;
    R9 = r9;
    R11 = r11;
    R12 = r12;
    GUEST_CALL(STWI_send_SC_StartREQ);
}

#define RFU_REQ_DISCONNECT_FAILED        3    /* request result that may still count as success */
#define RFU_ID_SC_START_REQ              0x19 /* request id reported if restarting the search fails */
#define RFU_MODE_CHILD_rfu_CB_disconnect 0
#define RFU_MODE_NEUTRAL                 0xFF
#define RFU_SLOT_COUNT_rfu_CB_disconnect 4

/* register form: the request callback may leave r3 untouched, and it is an output, so it
 * must hold the static-data pointer's address as in the original. */
static void leave_static_address_in_r3(void) {
    R3 = A_dword_2010CC4;
}

/* register form: likewise r2 holds the link status pointer when the request callback runs. */
static void leave_link_status_in_r2(u32 linkStatus) {
    R2 = linkStatus;
}

/* register form: the flags are an output; on one path they are the ones the last callee
 * leaves (kept in place), on the others those of a compare that found zero. */
static void set_flags_found_zero(void) {
    SET_FLAGS_CMP(0, 0);
}

/* Wireless adapter: completion of a disconnect request. Updates the link bookkeeping,
 * reports the result to the game and restarts the child search if one was pending. */
void handle_disconnect_done(u32 reqCommand, u32 reqResult, u32 r7) {
    u8 command = (u8)reqCommand;
    u16 result = (u16)reqResult;

    /* A child whose request "failed" is still fine if the adapter turns out to be idle. */
    if (result == RFU_REQ_DISCONNECT_FAILED && LD8((u32)(uintptr_t)dword_2010CC0) == RFU_MODE_CHILD_rfu_CB_disconnect) {
        call_STWI_set_Callback_M_rfu_CB_disconnect(A_rfu_CB_defaultCallback + 1);
        call_STWI_send_SystemStatusREQ(r7);
        if ((u16)call_STWI_poll_CommandEnd().r0 == 0 && LD8(LD32((u32)(uintptr_t)dword_2010CC8 + 0xDC) + 7) == 0) {
            result = 0;
        }
    }

    /* Keep only the slots that are still connected or lost, and mirror that mask. */
    Rec_handle_disconnect_done_staticData *staticData = (Rec_handle_disconnect_done_staticData *)dword_2010CC4;
    Rec_handle_disconnect_done_linkStatus *linkStatus = (Rec_handle_disconnect_done_linkStatus *)dword_2010CC0;
    u32 liveSlots = linkStatus->unk_02 | linkStatus->unk_03;
    staticData->unk_05 = liveSlots & staticData->unk_05;
    Rec_handle_disconnect_done_stwiStatus *stwiStatus =
        G(Rec_handle_disconnect_done_stwiStatus, LD32((u32)(uintptr_t)dword_2010CC8 + 0xDC));
    stwiStatus->unk_08 = LD8((u32)(uintptr_t)dword_2010CC4 + 5);

    leave_static_address_in_r3();

    /* On success, drop the link data of every slot left in the mask. */
    if (result == 0) {
        for (u32 slot = 0; slot < RFU_SLOT_COUNT_rfu_CB_disconnect; slot++) {
            if ((1 << slot) & LD8((u32)(uintptr_t)dword_2010CC4 + 5)) {
                call_rfu_STC_removeLinkData_rfu_CB_disconnect(slot, 1);
            }
        }
    }

    /* With no links left, we are neither parent nor child. */
    linkStatus = (Rec_handle_disconnect_done_linkStatus *)dword_2010CC0;
    if ((linkStatus->unk_02 | linkStatus->unk_03) == 0) {
        linkStatus->unk_00 = RFU_MODE_NEUTRAL;
    }

    leave_link_status_in_r2((u32)(uintptr_t)linkStatus);
    call_rfu_STC_REQ_callback_result_rfu_CB_disconnect callback =
        call_rfu_STC_REQ_callback_rfu_CB_disconnect(command, result);

    if (LD8((u32)(uintptr_t)dword_2010CC4 + 9) == 0) {
        set_flags_found_zero();
        return;
    }

    /* Restart the search for children, reporting only a failure. */
    call_STWI_set_Callback_M_rfu_CB_disconnect(A_rfu_CB_defaultCallback + 1);
    call_STWI_send_SC_StartREQ(callback.r7, callback.r8, callback.r9, callback.r11, callback.r12);
    u32 startResult = call_STWI_poll_CommandEnd().r0;
    if (startResult != 0) {
        call_rfu_STC_REQ_callback_rfu_CB_disconnect(RFU_ID_SC_START_REQ, startResult);
    } else {
        set_flags_found_zero();
    }
}

/* rfu_CB_disconnect(r0 = request command, r1 = request result) */
Next rfu_CB_disconnect(void) {
    u32 returnAddress = LR;
    handle_disconnect_done(R0, R1, R7);
    R0 = returnAddress; /* the original pops its return address into r0 */
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_CHILD_startConnectRecovery ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
void stwi_set_callback(u32 callback);
/* generated wrapper: STWI_set_Callback_M calls its typed function stwi_set_callback directly (C values, no guest registers) */
static inline void call_STWI_set_Callback_M_rfu_REQ_CHILD_startConnectRecovery(u32 callback) {
    stwi_set_callback(callback);
}

void send_cpr_start_req(u32 arg0, u32 arg1, u32 arg2, u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);

enum {
    CHILD_SLOT_COUNT = 4,
    OWN_PEER_INDEX = CHILD_SLOT_COUNT /* the record after the child slots */
};

/* One peer of the wireless link; layout as this function uses it. */
typedef struct {
    u16 id;
    u8 pad_02[0x1E];
} RfuPeerRecord;

/* Wireless link status: the child slots, then this unit's own record; layout as this function uses it. */
typedef struct {
    u8 pad_00[0x14];
    RfuPeerRecord peers[CHILD_SLOT_COUNT + 1];
} RfuLinkPeers;

/* Index of the first child slot flagged in slot_mask (bit 0 is slot 0),
 * or CHILD_SLOT_COUNT if none is flagged. */
static u32 find_recovery_slot(u32 slot_mask) {
    if (slot_mask & 1) {
        return 0;
    }
    for (u32 slot = 1; slot < CHILD_SLOT_COUNT; slot++) {
        if ((slot_mask >> slot) & 1) {
            return slot;
        }
    }
    return CHILD_SLOT_COUNT;
}

/* Store the slot mask in the RFU state, register the STC request callback,
 * then send the CPR start request for the chosen slot.
 * The inherited values are handed on unchanged to the start request. */
void start_connect_recovery(u8 slot_mask, u32 inherited_a, u32 inherited_b, u32 inherited_c, u32 inherited_d,
                            u32 inherited_e) {
    Rec_start_connect_recovery_rfu_state *rfu_state = (Rec_start_connect_recovery_rfu_state *)dword_2010CC4;
    rfu_state->unk_05 = slot_mask;

    u32 slot = find_recovery_slot(slot_mask);

    call_STWI_set_Callback_M_rfu_REQ_CHILD_startConnectRecovery(A_rfu_STC_REQ_callback + 1);

    /* With no slot flagged, the chosen record is this unit's own. */
    RfuLinkPeers *link = (RfuLinkPeers *)dword_2010CC0;
    send_cpr_start_req(link->peers[slot].id, link->peers[OWN_PEER_INDEX].id, slot_mask, inherited_a, inherited_b,
                       inherited_c, inherited_d, inherited_e);
}

/* Thin adapter: r0 = slot mask; r7-r12 pass through to the start request. */
Next rfu_REQ_CHILD_startConnectRecovery(void) {
    start_connect_recovery((u8)R0, R7, R8, R9, R11, R12);
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_CHILD_pollConnectRecovery ── */
void stwi_set_callback(u32 callback);
void stwi_send_cpr_polling_req(u32 r7, u32 r8, u32 r9, u32 r11, u32 r12);

/* rfu_REQ_CHILD_pollConnectRecovery: point the RFU callback at the connect-recovery
 * handler, then send the CPR polling request. The carried values are the caller's
 * own, which this function only hands on to the request sender. */
void poll_connect_recovery(u32 carried_first, u32 carried_second, u32 carried_third, u32 carried_fourth,
                           u32 carried_fifth) {
    stwi_set_callback(A_rfu_CB_CHILD_pollConnectRecovery + 1);
    stwi_send_cpr_polling_req(carried_first, carried_second, carried_third, carried_fourth, carried_fifth);
}

/* Thin adapter: the request sender leaves the output registers as they must end up;
 * LR is restored so we return to the caller. */
Next rfu_REQ_CHILD_pollConnectRecovery(void) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6;
    u32 return_address = LR;
    poll_connect_recovery(R7, R8, R9, R11, R12);
    LR = return_address;
    R4 = kept_r4;
    R5 = kept_r5;
    R6 = kept_r6;
    RETURN_TO_CALLER();
}

/* ── rfu_CB_CHILD_pollConnectRecovery ── */
RfuReqCallbackResult handle_rfu_request_done(u8 reqId, u16 reqResult);

enum { RFU_SLOT_COUNT_rfu_CB_CHILD_pollConnectRecovery = 4, RFU_MODE_CHILD = 0 };

/* Move every slot that was being recovered and is marked as lost back to connected.
 * The original also leaves behind the link status address it last read and a zero;
 * both are still there when the game's callback is run. */
static void restore_recovered_slots(u32 *leftLinkStatus, u32 *leftZero) {
    u32 slot;

    dword_2010CC0->parentChild = RFU_MODE_CHILD;
    *leftZero = 0;

    for (slot = 0; slot < RFU_SLOT_COUNT_rfu_CB_CHILD_pollConnectRecovery; slot++) {
        u32 slotBit = 1u << slot;
        RfuLinkStatus *link;
        u32 recovering;

        *leftLinkStatus = (uintptr_t)dword_2010CC0;

        link = dword_2010CC0;

        recovering = dword_2010CC4->recoverySlots;

        if (recovering & slotBit & link->lossSlots) {
            link->connSlots |= slotBit;

            dword_2010CC0->lossSlots &= ~slotBit;

            dword_2010CC0->connCount++;

            dword_2010CC4->lossCounters[slot] = 0;
        }
    }

    dword_2010CC4->recoverySlots = 0;
}

/* Completion callback for the child's "poll connection recovery" wireless adapter request:
 * on success, reconnect the recovered slots, then forward the result to the game's callback. */
static RfuReqCallbackResult child_poll_connect_recovery_done(u8 command, u16 result, u32 *leftLinkStatus,
                                                             u32 *leftZero) {
    if (result == 0) {

        Rec_child_poll_connect_recovery_done_req_buffer *reqBuffer = dword_2010CC8->reqBuffer;

        if (reqBuffer->unk_04 == 0 && dword_2010CC4->recoverySlots != 0) {
            restore_recovered_slots(leftLinkStatus, leftZero);
        }
    }

    return handle_rfu_request_done(command, result);
}

/* rfu_CB_CHILD_pollConnectRecovery(r0 = request command, r1 = request result) */
Next rfu_CB_CHILD_pollConnectRecovery(void) {
    u32 return_address = LR, caller_r8 = R8;
    RfuReqCallbackResult r = child_poll_connect_recovery_done((u8)R0, (u16)R1, &R2, &R12);
    R0 = return_address; /* the epilogue pops the return address into r0 */
    R1 = r.r1;
    R3 = R8 = caller_r8; /* and restores r8 by way of r3 */
    SET_FLAGS_NZ(r.flagsNZ);
    cpu.c = r.carry, cpu.v = r.overflow;
    RETURN_TO_CALLER();
}

/* ── rfu_CHILD_getConnectRecoveryStatus ── */
enum {
    RECOVERY_STATUS_NONE = 0xFF,     /* placed in the output until a status is read */
    LINK_STATE_CODE_BIAS = 0x4D,     /* added to the link's state byte to get its state code */
    RECOVERY_RESULT_BAD_STATE = 0x10 /* the link is not in a recovery state */
};

/* Writes the recovery status to *status_out: RECOVERY_STATUS_NONE first, then the
 * link's status byte when the link's state code is 0 or 1. Returns 0 when that byte
 * was written, or RECOVERY_RESULT_BAD_STATE when the state code is out of range. */
u32 child_get_connect_recovery_status(u8 *status_out) {
    *status_out = RECOVERY_STATUS_NONE;

    RfuFixedState *session = dword_2010CC8;

    Rec_child_get_connect_recovery_status_link *link = session->unk_DC;

    /* The sum wraps to 8 bits before the range check. */
    u8 state_code = link->unk_00 + LINK_STATE_CODE_BIAS;
    if (state_code > 1) {
        return RECOVERY_RESULT_BAD_STATE;
    }

    *status_out = link->unk_04;
    return 0;
}

/* rfu_CHILD_getConnectRecoveryStatus: r0 = status_out pointer -> r0 = result, r2 = status_out */
Next rfu_CHILD_getConnectRecoveryStatus(void) {
    u32 status_out = R0;
    R0 = child_get_connect_recovery_status(G(u8, status_out));
    R2 = status_out;
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_CHILD_endConnectRecovery ── */
void stwi_set_callback(u32 callback);
void send_CPR_EndREQ(u32 arg7, u32 arg8, u32 arg9, u32 arg11, u32 arg12);

/* rfu_REQ_CHILD_endConnectRecovery: point the STWI callback at the child
 * connection-recovery poll routine (the +1 sets the Thumb bit), then send
 * the CPR end request. The values the request takes are the ones this
 * function was entered with, passed on unchanged. */
void end_connect_recovery(u32 arg7, u32 arg8, u32 arg9, u32 arg11, u32 arg12) {
    stwi_set_callback(A_rfu_CB_CHILD_pollConnectRecovery + 1);
    send_CPR_EndREQ(arg7, arg8, arg9, arg11, arg12);
}

Next rfu_REQ_CHILD_endConnectRecovery(void) {
    u32 kept_r4 = R4, kept_r5 = R5, kept_r6 = R6;
    end_connect_recovery(R7, R8, R9, R11, R12);
    R4 = kept_r4;
    R5 = kept_r5;
    R6 = kept_r6;
    RETURN_TO_CALLER();
}

/* ── rfu_REQ_changeMasterSlave ── */
u32 stwi_read_status_field(u32 raw_index);
void stwi_set_callback(u32 callback);
ChangeRequestResult send_ms_change_request(u32 context_a, u32 context_b, u32 context_c, u32 context_d, u32 context_e,
                                           u32 context_f);
RfuReqCallbackResult handle_rfu_request_done(u8 reqId, u16 reqResult);

enum {
    REQUEST_MASTER_SLAVE_CHANGE = 0x27 /* RFU request code of the role change */
};

/* Ask the RFU to switch master/slave role. If the adapter status is 1, install the
 * STC request callback and send the change request. Otherwise call the callback
 * directly with the role change request code and a zero result.
 * The result is laid out as the callback's: the handed-back word, the value whose
 * N/Z are the final flags, carry and overflow.
 * The two words left by the sent request are stored only when it is sent. */
RfuReqCallbackResult request_master_slave_change(u32 context_a, u32 context_b, u32 context_c, u32 context_d,
                                                 u32 context_e, u32 context_f, u32 *left_control, u32 *left_sending) {
    u16 status = stwi_read_status_field(1);
    if (status == 1) {
        stwi_set_callback(A_rfu_STC_REQ_callback + 1);
        ChangeRequestResult sent =
            send_ms_change_request(context_a, context_b, context_c, context_d, context_e, context_f);
        *left_control = sent.left.callback_or_sio_control;
        *left_sending = sent.left.sending_or_callback;
        return (RfuReqCallbackResult){sent.handoff, sent.status, sent.carry, false};
    }
    return handle_rfu_request_done(REQUEST_MASTER_SLAVE_CHANGE, 0);
}

/* The original pops its saved return address into r0 and jumps to it. */
Next rfu_REQ_changeMasterSlave(void) {
    u32 return_address = LR;
    u32 held_r4 = R4, held_r5 = R5, held_r6 = R6;
    RfuReqCallbackResult outcome = request_master_slave_change(R3, R7, R8, R9, R11, R12, &R2, &R3);
    R0 = return_address, R1 = outcome.r1;
    R4 = held_r4, R5 = held_r5, R6 = held_r6;
    SET_FLAGS_NZ(outcome.flagsNZ);
    cpu.c = outcome.carry, cpu.v = outcome.overflow;
    RETURN_TO_CALLER();
}

/* ── rfu_getMasterSlave ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 stwi_read_status_field(u32 raw_index);
/* generated wrapper: STWI_read_status calls its typed function stwi_read_status_field directly (C values, no guest registers) */
static inline u32 call_STWI_read_status_rfu_getMasterSlave(u32 raw_index) {
    return stwi_read_status_field(raw_index);
}

enum {
    STATUS_SELECT_CLOCK_MODE = 1, /* STWI_read_status selector for the master/slave byte */
    CLOCK_SLAVE = 0,
    CLOCK_MASTER = 1,
    CMD_CHANGE_CLOCK = 0x27, /* link commands that hand over the clock */
    CMD_SEND_DATA_AND_CHANGE_CLOCK = 0x25,
    CMD_RESUME_RETRANSMIT_AND_CHANGE_CLOCK = 0x37
};

/* Returns the link's master/slave status byte. A master with a nonzero STWI byte at 0x2C
 * whose active command hands over the clock is already reported as slave. */
u32 get_master_slave_status(void) {
    u32 status = call_STWI_read_status_rfu_getMasterSlave(STATUS_SELECT_CLOCK_MODE) & 0xFF;

    if (status != CLOCK_MASTER) {
        return status;
    }

    STWIWork *stwi = pSTWIWork;
    if (stwi->unk_2C == 0) {
        return status;
    }

    u8 command = stwi->unk_06;
    if (command == CMD_CHANGE_CLOCK || command == CMD_SEND_DATA_AND_CHANGE_CLOCK ||
        command == CMD_RESUME_RETRANSMIT_AND_CHANGE_CLOCK) {
        return CLOCK_SLAVE;
    }

    return status;
}

/* rfu_getMasterSlave: 0814A7F0-0814A828 THUMB, bn6f libs.s:14477
 * inputs: lr   outputs: r0 lr   clobbers: nz c v r1 r2   preserved: - */
Next rfu_getMasterSlave(void) {
    R0 = get_master_slave_status();
    RETURN_TO_CALLER();
}

/* ── rfu_clearAllSlot ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
enum {
    RFU_SLOT_COUNT_rfu_clearAllSlot = 4,
    RFU_SLOT_DATA_HALFWORDS = 0x34,
    RFU_SLOT_LINK_HALFWORDS = 10,
    RFU_FILL_FIXED_SOURCE = 0x1000000, /* CpuSet mode bit: fill from one source halfword */
    RFU_SLOT_CLOSED = 0x10,
    RFU_CLEARED_LINK_TYPE = 0x57
};

/* RFU link state, layout as this function uses it */
typedef struct {
    u8 pad_00[4];
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 pad_07[8];
    u8 unk_0F;
    u8 SlotStatus[RFU_SLOT_COUNT_rfu_clearAllSlot];
} RfuClearLinkState;

/* second RFU record, layout as this function uses it */
typedef struct {
    u8 pad_00[2];
    u8 unk_02;
} RfuClearStaticRecord;

/* rfu_clearAllSlot: zero all four RFU wireless slot buffers, mark each slot
 * closed, reset the link-state control bytes, and restore the saved
 * interrupt master enable.
 * Returns the RFU link state address. */
u32 rfu_clear_all_slots_rfu_clearAllSlot(void) {
    const u32 zero = 0;
    RfuSlotState **link_buffers = off_2010CA0;
    /* Save and disable interrupts for the duration of the clear */
    u16 saved_ime = REG_IME;
    REG_IME = 0;

    for (u32 slot = 0; slot < RFU_SLOT_COUNT_rfu_clearAllSlot; slot++) {
        /* Zero the slot's received-data buffer */
        bios_cpu_set(&zero, (uintptr_t)rfuConnectionSlots[slot], RFU_FILL_FIXED_SOURCE | RFU_SLOT_DATA_HALFWORDS);

        /* Zero the slot's link/destination buffer */
        bios_cpu_set(&zero, (uintptr_t)link_buffers[slot], RFU_FILL_FIXED_SOURCE | RFU_SLOT_LINK_HALFWORDS);

        /* Mark the slot closed */
        ((RfuClearLinkState *)dword_2010CC0)->SlotStatus[slot] = RFU_SLOT_CLOSED;
    }

    /* Reset the RFU link-state control bytes */
    RfuClearLinkState *link_state = (RfuClearLinkState *)dword_2010CC0;
    link_state->unk_0F = RFU_CLEARED_LINK_TYPE;
    ((RfuClearLinkState *)dword_2010CC0)->unk_04 = 0;
    ((RfuClearLinkState *)dword_2010CC0)->unk_05 = 0;
    ((RfuClearLinkState *)dword_2010CC0)->unk_06 = 0;
    ((RfuClearStaticRecord *)dword_2010CC4)->unk_02 = 0;

    /* Restore the saved interrupt master enable */
    REG_IME = saved_ime;

    return (uintptr_t)link_state;
}

Next rfu_clearAllSlot(void) {
    R2 = rfu_clear_all_slots_rfu_clearAllSlot();
    R3 = R8;             /* original code pops saved r8 into r3 */
    SET_FLAGS_CMP(4, 3); /* loop-exit cmp: always r5=4 → C=1,V=0 */
    RETURN_TO_CALLER();
}

/* ── rfu_STC_releaseFrame ── */
/* rfu_STC_releaseFrame: 0814A8C8-0814A934 THUMB, bn6f libs.s:14600 */

enum {
    RFU_CTRL_EXTENDED_MODE = 0x80,           /* bit 7 of the control block's first byte */
    RFU_SLOT_COUNT_rfu_STC_releaseFrame = 4, /* per-slot release counters in extended mode */
    RFU_EXTENDED_STEP = 2,                   /* fixed bump per release in extended mode */
    RFU_LEGACY_STEP = 3                      /* fixed bump per release in legacy mode */
};

/* Control block behind dword_2010CC4, layout as this function uses it. */
typedef struct {
    u8 Flags;
} RfuControlBlock_rfu_STC_releaseFrame;

/* State block behind dword_2010CC0, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x0F];
    u8 LegacyReleaseCounter;
    u8 SlotReleaseCounters[RFU_SLOT_COUNT_rfu_STC_releaseFrame];
} RfuReleaseState;

/* Frame record, layout as this function uses it. */
typedef struct {
    u8 pad_00[0x2E];
    u16 FrameAdvance; /* amount to advance; only the low byte affects the counter */
} RfuFrameRecord;

/* Adds the frame's advance (unless suppressed) and then the fixed step to one counter byte. */
static void bump_release_counter(u8 *counter, const RfuFrameRecord *record, u8 suppress_advance, u8 fixed_step) {
    if (suppress_advance == 0) {
        *counter += record->FrameAdvance;
    }
    *counter += fixed_step;
}

/* Releases one frame. The state block holds either a single counter (legacy mode) or a
 * table of per-slot counters (extended mode, control flag bit 7).
 * Returns the slot index as a byte. */
u32 release_frame(u32 slot_arg, u32 suppress_arg, Rec_set_recv_buffer_conn *frame) {
    u8 slot = slot_arg;
    u8 suppress_advance = suppress_arg;
    RfuReleaseState *state = (RfuReleaseState *)dword_2010CC0;
    const RfuFrameRecord *record = (RfuFrameRecord *)frame;

    if (((const RfuControlBlock_rfu_STC_releaseFrame *)dword_2010CC4)->Flags & RFU_CTRL_EXTENDED_MODE) {
        bump_release_counter(&state->SlotReleaseCounters[slot], record, suppress_advance, RFU_EXTENDED_STEP);
    } else {
        bump_release_counter(&state->LegacyReleaseCounter, record, suppress_advance, RFU_LEGACY_STEP);
    }

    return slot;
}

/* rfu_STC_releaseFrame(r0 = slot, r1 = suppress advance, r2 = frame record) -> r2 = slot */
Next rfu_STC_releaseFrame(void) {
    R2 = release_frame(R0, R1, G(Rec_set_recv_buffer_conn, R2));
    RETURN_TO_CALLER();
}

/* ── rfu_clearSlot ── */
/* generated wrappers of the game functions it calls (tools/abi/gen.py) */
u32 release_frame(u32 slot_arg, u32 suppress_arg, Rec_set_recv_buffer_conn *frame);
/* generated wrapper: rfu_STC_releaseFrame calls its typed function release_frame directly (C values, no guest registers) */
static inline void call_rfu_STC_releaseFrame_rfu_clearSlot(u32 slot_arg, u32 suppress_arg,
                                                           Rec_set_recv_buffer_conn *frame) {
    release_frame(slot_arg, suppress_arg, frame);
}

/* Bits of the clear mask */
enum {
    RFU_CLEAR_SEND_UNI = 1,
    RFU_CLEAR_RECV_UNI = 2,
    RFU_CLEAR_SEND_NI = 4,
    RFU_CLEAR_RECV_NI = 8,
};

enum {
    RFU_OK = 0,
    RFU_ERR_SLOT_NUMBER = 0x400,
    RFU_ERR_CLEAR_MASK = 0x600,
};

/* Clear the communication state (NI and/or UNI, send and/or receive) of one wireless adapter slot,
 * with interrupts disabled. */
RfuClearSlotResult clear_rfu_slot(u32 clearMask, u32 slot, u32 entryR2) {
    const u32 zero = 0;
    RfuClearSlotResult result = {RFU_OK, entryR2, false, false};
    u32 savedIme;
    u32 i, bit;

    clearMask &= 0xFF;
    slot &= 0xFF;
    if (slot > 3) {
        result.status = RFU_ERR_SLOT_NUMBER;
        return result;
    }
    if ((clearMask & 0xF) == 0) {
        result.status = RFU_ERR_CLEAR_MASK;
        return result;
    }

    savedIme = LD16(A_InterruptMasterEnableRegister);
    ST16(A_InterruptMasterEnableRegister, 0);

    result.saved_ime = savedIme;
    result.carry = true;
    result.overflow = false;

    if (clearMask & (RFU_CLEAR_SEND_NI | RFU_CLEAR_RECV_NI)) {
        /* i = 0: the slot's NI send state, i = 1: its NI receive state */
        for (i = 0; i < 2; i++) {
            u32 ni = 0;

            if (i == 0) {
                if (clearMask & RFU_CLEAR_SEND_NI) {
                    Rec_clear_rfu_slot_status *status;
                    u32 connected;

                    ni = LD32(A_rfuConnectionSlots + slot * 4);
                    status = G(Rec_clear_rfu_slot_status, LD32(A_dword_2010CC0));
                    connected = LD8(ni + 0x2C);
                    ST8((u32)(uintptr_t)status + 4, LD8((u32)(uintptr_t)status + 4) & ~connected);
                }
            } else if (clearMask & RFU_CLEAR_RECV_NI) {
                Rec_clear_rfu_slot_status *status;

                ni = LD32(A_rfuConnectionSlots + slot * 4) + 0x34;
                status = G(Rec_clear_rfu_slot_status, LD32(A_dword_2010CC0));
                ST8((u32)(uintptr_t)status + 5, LD8((u32)(uintptr_t)status + 5) & ~(1 << slot));
            }

            if (ni == 0) {
                continue;
            }

            /* an active transfer releases its frame space first */
            if (LD16(ni) & 0x8000) {
                call_rfu_STC_releaseFrame_rfu_clearSlot(slot, i, G(Rec_set_recv_buffer_conn, ni));
                for (bit = 0; bit < 4; bit++) {
                    if ((LD8(ni + 0x2C) >> bit) & 1) {
                        ST16(ni + 2, 0);
                    }
                }
            }
            bios_cpu_set(&zero, ni, 0x100001A);
        }
    }

    if (clearMask & RFU_CLEAR_SEND_UNI) {
        u32 uni = LD32(A_off_2010CA0 + slot * 4);

        /* an active UNI send gives its bytes back to the link's free frame space */
        if (LD16(uni) & 0x8000) {
            Rec_clear_rfu_slot_status *status;

            if ((LD8(LD32(A_dword_2010CC4)) & 0x80) == 0) {
                status = G(Rec_clear_rfu_slot_status, LD32(A_dword_2010CC0));
                ST8((u32)(uintptr_t)status + 0xF, LD8((u32)(uintptr_t)status + 0xF) + 3 + LD8(uni + 4));
            } else {
                u8 *freeSize = G(u8, LD32(A_dword_2010CC0) + 0x10 + slot);

                ST8((u32)(uintptr_t)freeSize, LD8((u32)(uintptr_t)freeSize) + 2 + LD8(uni + 4));
            }
            status = G(Rec_clear_rfu_slot_status, LD32(A_dword_2010CC0));
            ST8((u32)(uintptr_t)status + 6, LD8((u32)(uintptr_t)status + 6) & ~LD8(uni + 3));
        }
        bios_cpu_set(&zero, uni, 0x1000006);
    }

    if (clearMask & RFU_CLEAR_RECV_UNI) {
        u32 uni, recv;

        uni = LD32(A_off_2010CA0 + slot * 4);
        recv = uni + 0xC;
        /* C and V are left over from computing the receive state's address */
        result.carry = recv < uni;
        result.overflow = ((~(uni ^ 0xC) & (uni ^ recv)) >> 31) != 0;
        bios_cpu_set(&zero, recv, 0x1000004);
    }

    ST16(A_InterruptMasterEnableRegister, savedIme);
    return result;
}

/* rfu_clearSlot(r0 = clear mask, r1 = slot number) */
Next rfu_clearSlot(void) {
    u32 returnAddress = LR;
    RfuClearSlotResult result = clear_rfu_slot(R0, R1, R2);
    R1 = returnAddress;
    R2 = result.saved_ime;
    R3 = R8;
    cpu.c = result.carry;
    cpu.v = result.overflow;
    RETURN_TO_CALLER();
}

/* ── rfu_setRecvBuffer ── */
/* rfu_setRecvBuffer: 0814AAF0-0814AB50 THUMB, bn6f libs.s:14905
 * Sets the receive buffer pointer and size for one wireless link slot (0 to 3),
 * either in that slot's connection record or in the second per-slot table,
 * depending on the mode bits. Returns 0 on success, 0x400 for a bad slot
 * index, or 0x600 when neither mode bit is set. */

#define RFU_RECV_OK                0x000
#define RFU_RECV_ERR_BAD_SLOT      0x400 /* 0x80 << 3 */
#define RFU_RECV_ERR_BAD_MODE      0x600 /* 0xC0 << 3 */
#define RFU_RECV_MODE_CONN_SLOT    0x20  /* write into rfuConnectionSlots[slot] */
#define RFU_RECV_MODE_SECOND_TABLE 0x10  /* write into off_2010CA0[slot] */
#define RFU_RECV_MAX_SLOT          3

RfuRecvResult set_recv_buffer(u32 mode_word, u32 slot_word, u32 lo, u32 hi) {
    u32 mode = (u8)mode_word;
    u32 slot = (u8)slot_word;
    RfuRecvResult res;

    /* Both extra results hold the mode byte unless the second-table test replaces the first. */
    res.r2_out = mode;
    res.r3_out = mode;

    if (slot > RFU_RECV_MAX_SLOT) {
        res.status = RFU_RECV_ERR_BAD_SLOT;
        return res;
    }

    if (mode & RFU_RECV_MODE_CONN_SLOT) {

        Rec_set_recv_buffer_conn *conn = rfuConnectionSlots[slot];
        conn->unk_68 = lo;
        conn->unk_6C = hi;
        res.status = RFU_RECV_OK;
        return res;
    }

    /* The tested mode bit is also handed back to the caller. */
    res.r2_out = mode & RFU_RECV_MODE_SECOND_TABLE;
    if (res.r2_out == 0) {
        res.status = RFU_RECV_ERR_BAD_MODE;
        return res;
    }

    {

        RfuSlotState *entry = off_2010CA0[slot];
        entry->unk_14 = lo;
        entry->unk_18 = hi;
    }
    res.status = RFU_RECV_OK;
    return res;
}

Next rfu_setRecvBuffer(void) {
    RfuRecvResult res = set_recv_buffer(R0, R1, R2, R3);
    R0 = res.status;
    R2 = res.r2_out;
    R3 = res.r3_out;
    RETURN_TO_CALLER();
}
